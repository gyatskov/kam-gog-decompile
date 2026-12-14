import struct, sys, os, json
sys.path.insert(0, os.path.dirname(__file__))
from match import orig_func, normalize
import pefile

LIB = r"C:\tools\vc6_9044\LIB\libcmt.lib"
ZERO = {0x14, 0x06, 0x07, 0x0B}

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

def parse(d):
    machine, nsec, ts, symtab, nsyms, optsize, chars = struct.unpack_from("<HHIIIHH", d, 0)
    if symtab == 0:
        return None
    secs = []
    for i in range(nsec):
        o = 20 + i * 40
        name = d[o:o+8].rstrip(b"\0").decode(errors="replace")
        vsize, va, rawsize, rawptr, relptr, lnptr, nrel, nln, ch = struct.unpack_from("<IIIIIIHHI", d, o+8)
        secs.append({"name": name, "data": d[rawptr:rawptr+rawsize] if rawptr else b"",
                     "relptr": relptr, "nrel": nrel})
    strtab = symtab + nsyms * 18
    syms = []
    p = symtab; i = 0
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
    return secs, syms

pe = pefile.PE(r"orig\KM_TPR.exe")
base = pe.OPTIONAL_HEADER.ImageBase
game = {0x49EF4B: 28, 0x49EF67: 28, 0x49EF83: 24}
want = {"?_ValidateRead@@YAHPBXI@Z", "?_ValidateWrite@@YAHPAXI@Z", "?_ValidateExecute@@YAHPA6GHXZ@Z"}
for m in members(LIB):
    if len(m) < 20 or m[0:2] != b"\x4c\x01":
        continue
    r = parse(m)
    if not r:
        continue
    secs, syms = r
    for s in syms:
        if s["name"] in want and s["sec"] > 0:
            sec = secs[s["sec"] - 1]
            start = s["value"]
            data = sec["data"][start:start + 64]
            relocs = []
            for k in range(sec["nrel"]):
                ro = sec["relptr"] + k * 10
                rva, si, rt = struct.unpack_from("<IIH", m, ro)
                if rva >= start and rt in ZERO:
                    relocs.append(rva - start)
            print(s["name"], "len(sec)", len(sec["data"]), "sec", s["sec"], sec["name"], "data", data.hex())
            # find matching game func by normalized bytes
            for ea, sz in game.items():
                gd, gro = orig_func(pe, ea, sz)
                gn = normalize(gd, gro, ea, sz)
                cn = normalize(data[:sz], relocs, 0, sz)
                print("   vs game %#x: %s" % (ea, "MATCH" if gn == cn and len(data) >= sz else "diff"))
