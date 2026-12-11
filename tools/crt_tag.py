import struct, json, sys, os
sys.path.insert(0, os.path.dirname(__file__))
from match import orig_func, normalize

LIB = r"C:\tools\vc6_9044\LIB\libcmt.lib"
ZERO = {0x14, 0x06, 0x07, 0x0B}

def coff_funcs(d):
    if len(d) < 20:
        return []
    machine, nsec = struct.unpack_from("<HH", d, 0)
    if machine != 0x14C:
        return []
    _, _, _, symtab, nsyms, optsize, _ = struct.unpack_from("<HHIIIHH", d, 0)
    if symtab == 0:
        return []
    secs = []
    for i in range(nsec):
        o = 20 + i * 40
        name = d[o:o+8].rstrip(b"\0").decode(errors="replace")
        vsize, va, rawsize, rawptr, relptr, lnptr, nrel, nln, ch = struct.unpack_from("<IIIIIIHHI", d, o+8)
        data = d[rawptr:rawptr+rawsize] if rawptr else b""
        relocs = []
        for r in range(nrel):
            ro = relptr + r * 10
            rva, symidx, rtype = struct.unpack_from("<IIH", d, ro)
            relocs.append((rva, symidx, rtype))
        secs.append({"name": name, "data": data, "relocs": relocs})
    syms = []
    strtab = symtab + nsyms * 18
    p = symtab
    i = 0
    while i < nsyms:
        nf = d[p:p+8]
        value, sec, typ, sc, naux = struct.unpack_from("<IhHBB", d, p+8)
        if nf[:4] == b"\0\0\0\0":
            off = struct.unpack_from("<I", nf, 4)[0]
            end = d.index(b"\0", strtab + off)
            name = d[strtab+off:end].decode(errors="replace")
        else:
            name = nf.rstrip(b"\0").decode(errors="replace")
        syms.append({"name": name, "value": value, "sec": sec, "sc": sc})
        p += 18 * (1 + naux)
        i += 1 + naux
    text = next((s for s in secs if s["name"] == ".text"), None)
    if text is None:
        return []
    badnames = {".text", ".data", ".bss", ".rdata", ".idata", ".debug$S", ""}
    cand = [s for s in syms if s["sec"] > 0 and s["sec"] - 1 < len(secs)
            and secs[s["sec"]-1]["name"] == ".text" and s["sc"] in (2, 3)
            and s["name"] not in badnames and not s["name"].startswith("$")]
    # prefer external (sc==2) name per value
    byval = {}
    for s in sorted(cand, key=lambda x: 0 if x["sc"] == 2 else 1):
        byval.setdefault(s["value"], s["name"])
    vals = sorted(byval)
    res = []
    for idx, start in enumerate(vals):
        end = vals[idx+1] if idx+1 < len(vals) else len(text["data"])
        data = text["data"][start:end]
        reloc_offs = [rva - start for (rva, si, rt) in text["relocs"] if start <= rva < end and rt in ZERO]
        res.append((byval[start], data, reloc_offs))
    return res

def members(path):
    d = open(path, "rb").read()
    i = 8
    while i + 60 <= len(d):
        hdr = d[i:i+60]
        try:
            size = int(hdr[48:58].decode().strip())
        except ValueError:
            break
        data = d[i+60:i+60+size]
        i += 60 + size
        if i % 2:
            i += 1
        yield data

crt = {}
nobj = 0
nfunc = 0
for m in members(LIB):
    if len(m) < 20 or m[0:2] != b"\x4c\x01":
        continue
    fns = coff_funcs(m)
    if not fns:
        continue
    nobj += 1
    for name, data, ro in fns:
        if not data:
            continue
        norm = normalize(data, ro, 0, len(data))
        crt.setdefault(norm, name)
        nfunc += 1
print("libcmt objects with .text:", nobj, "functions indexed:", nfunc, "unique norms:", len(crt))

funcs = json.load(open(r"build\functions.json"))
rep = json.load(open(r"build\match_report.json"))
matched = {int(r["orig"], 16) for r in rep if r.get("status") == "MATCH"}
import pefile
def kind(data):
    if len(data) == 5 and data[0:1] == b"\xe9":
        return "thunk5"
    if len(data) == 6 and data[0:2] == b"\xff\x25":
        return "imp6"
    if len(data) < 7:
        return "stub"
    return "real"

pe = pefile.PE(r"orig\KM_TPR.exe")
cats = {}
crt_reals = []
for f in funcs:
    ea = f["ea"]
    if ea in matched:
        continue
    data, ro = orig_func(pe, ea, f["size"])
    k = kind(data)
    cats[k] = cats.get(k, 0) + 1
    if k == "real":
        norm = normalize(data, ro, ea, f["size"])
        if norm in crt:
            crt_reals.append((ea, f["size"], crt[norm]))
print("\nremaining categories:", cats)
print("REAL remaining game funcs (excluding thunks/stubs):", cats.get("real", 0))
print("of which byte-identical to libcmt (CRT):", len(crt_reals))
print("=> remaining hand-match game candidates:", cats.get("real", 0) - len(crt_reals))
for ea, size, sym in sorted(crt_reals)[:30]:
    print("  CRT 0x%X [%d] <- %s" % (ea, size, sym))
json.dump([{"orig": hex(ea), "sym": sym, "size": size} for ea, size, sym in sorted(crt_reals)],
          open(r"build\crt_tags.json", "w"), indent=0)
