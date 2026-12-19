import struct, sys, json
import pefile
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ORIG = r"orig\KM_TPR.exe"
md = Cs(CS_ARCH_X86, CS_MODE_32)

I386_REL32 = 0x14
I386_DIR32 = 0x06
I386_DIR32NB = 0x07
I386_SECREL = 0x0B
ZERO_TYPES = {I386_REL32, I386_DIR32, I386_DIR32NB, I386_SECREL}

def parse_obj(path):
    d = open(path, "rb").read()
    machine, nsec, ts, symtab, nsyms, optsize, chars = struct.unpack_from("<HHIIIHH", d, 0)
    secs = []
    for i in range(nsec):
        o = 20 + i*40
        name = d[o:o+8].rstrip(b"\0").decode(errors="replace")
        vsize, va, rawsize, rawptr, relptr, lnptr, nrel, nln, ch = struct.unpack_from("<IIIIIIHHI", d, o+8)
        data = d[rawptr:rawptr+rawsize] if rawptr else b""
        relocs = []
        for r in range(nrel):
            ro = relptr + r*10
            rva, symidx, rtype = struct.unpack_from("<IIH", d, ro)
            relocs.append((rva, symidx, rtype))
        secs.append({"name": name, "data": data, "relocs": relocs, "chars": ch})
    syms = []
    strtab = symtab + nsyms*18
    p = symtab
    i = 0
    while i < nsyms:
        nf = d[p:p+8]
        value, sec, typ, sc, naux = struct.unpack_from("<IhHBB", d, p+8)
        if nf[:4] == b"\0\0\0\0":
            off = struct.unpack_from("<I", nf, 4)[0]
            end = d.index(b"\0", strtab+off)
            name = d[strtab+off:end].decode(errors="replace")
        else:
            name = nf.rstrip(b"\0").decode(errors="replace")
        syms.append({"name": name, "value": value, "sec": sec, "type": typ, "sc": sc})
        p += 18*(1+naux)
        i += 1+naux
    return secs, syms

def obj_func(secs, syms, symname):
    target = next((s for s in syms if s["name"] == symname and s["sec"] > 0 and s["sc"] == 2), None)
    if target is None:
        return None
    sec = secs[target["sec"]-1]
    funcs = sorted([s for s in syms if s["sec"] == target["sec"] and s["sc"] == 2],
                   key=lambda x: x["value"])
    start = target["value"]
    idx = funcs.index(target)
    end = funcs[idx+1]["value"] if idx+1 < len(funcs) else len(sec["data"])
    tables = sorted(s["value"] for s in syms
                    if s["sec"] == target["sec"] and s["sc"] == 3
                    and s["name"].startswith("$L") and start < s["value"] < end)
    for candidate in tables:
        body = sec["data"][start:candidate]
        insns = list(md.disasm(body, 0))
        if insns and insns[-1].address + insns[-1].size == len(body) \
                and insns[-1].mnemonic.startswith("ret"):
            end = candidate
            break
    data = sec["data"][start:end]
    reloc_offs = [rva - start for (rva, si, rt) in sec["relocs"]
                  if start <= rva < end and rt in ZERO_TYPES]
    return data, reloc_offs, start

def orig_func(pe, addr, size):
    rva = addr - pe.OPTIONAL_HEADER.ImageBase
    off = pe.get_offset_from_rva(rva)
    data = pe.get_data(off, size)
    reloc_offs = []
    if hasattr(pe, "DIRECTORY_ENTRY_BASERELOC"):
        for block in pe.DIRECTORY_ENTRY_BASERELOC:
            for e in block.entries:
                if e.type == 3 and rva <= e.rva < rva + size:
                    reloc_offs.append(e.rva - rva)
    return data, reloc_offs

def normalize(data, reloc_offs, base_va, size):
    b = bytearray(data)
    zero = set()
    for ro in reloc_offs:
        for k in range(4):
            if ro+k < len(b): zero.add(ro+k)
    for ins in md.disasm(bytes(data), base_va):
        if ins.mnemonic in ("call", "jmp") and ins.bytes[0] in (0xE8, 0xE9):
            tgt = ins.address + ins.size + struct.unpack_from("<i", ins.bytes, 1)[0]
            if ins.bytes[0] == 0xE8 or not (base_va <= tgt < base_va + size):
                for k in range(1, 5):
                    o = ins.address - base_va + k
                    if o < len(b): zero.add(o)
    for o in zero:
        b[o] = 0
    return bytes(b)

def main():
    objpath = sys.argv[1]
    ann = json.load(open(sys.argv[2]))
    sizes = {f["ea"]: f["size"] for f in json.load(open(r"build\functions.json"))}
    pe = pefile.PE(ORIG)
    secs, syms = parse_obj(objpath)
    results = []
    for entry in ann:
        addr = int(entry["orig"], 16) if isinstance(entry["orig"], str) else entry["orig"]
        sym = entry["sym"]
        size = sizes.get(addr)
        of = obj_func(secs, syms, sym)
        if of is None:
            print(f"{addr:#010x} {sym}: SYMBOL NOT FOUND IN OBJ")
            results.append({"orig": hex(addr), "sym": sym, "match": None, "error": "no symbol"})
            continue
        odata, orelocs, ostart = of
        gdata, grelocs = orig_func(pe, addr, size)
        if len(odata) != size:
            print(f"{addr:#010x} {sym}: SIZE MISMATCH obj={len(odata)} orig={size}")
        on = normalize(odata, orelocs, 0, len(odata))
        gn = normalize(gdata, grelocs, addr, size)
        n = min(len(on), len(gn))
        same = sum(1 for i in range(n) if on[i] == gn[i])
        pct = 100.0*same/size if size else 0
        status = "MATCH" if (len(odata) == size and on == gn) else "DIFF"
        print(f"{addr:#010x} {sym}: {status} {pct:.1f}% ({same}/{size})")
        if status == "DIFF":
            for i in range(n):
                if on[i] != gn[i]:
                    print(f"    first diff @+{i:#x}: orig={gn[i]:02x} obj={on[i]:02x}")
                    print(f"    orig: {gn[max(0,i-4):i+8].hex()}")
                    print(f"    obj : {on[max(0,i-4):i+8].hex()}")
                    break
        results.append({"orig": hex(addr), "sym": sym, "match": pct, "status": status})
    report_path = r"build\match_report.json"
    try:
        prev = {r["orig"]: r for r in json.load(open(report_path))}
    except Exception:
        prev = {}
    for r in results:
        prev[r["orig"]] = r
    merged = sorted(prev.values(), key=lambda r: int(r["orig"], 16))
    json.dump(merged, open(report_path, "w"), indent=1)
    ok = sum(1 for r in results if r.get("status") == "MATCH")
    total_ok = sum(1 for r in merged if r.get("status") == "MATCH")
    print(f"\n{ok}/{len(results)} matched this run; cumulative {total_ok}/{len(merged)}")

if __name__ == "__main__":
    main()
