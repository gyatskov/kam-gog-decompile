import struct, sys, os
sys.path.insert(0, os.path.dirname(__file__))
from match import orig_func, normalize
import pefile

LIB = r"C:\tools\vc6_9044\LIB\libcmt.lib"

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

for mi, m in enumerate(members(LIB)):
    if len(m) < 20 or m[0:2] != b"\x4c\x01":
        continue
    r = parse(m)
    if not r:
        continue
    secs, syms = r
    vs = [s for s in syms if "Validate" in s["name"]]
    if not vs:
        continue
    print("member", mi, "nsec", len(secs), "secs", [(i+1, s["name"], len(s["data"])) for i, s in enumerate(secs)])
    for s in vs:
        print("   sym", s["name"], "sec", s["sec"], "val", s["value"], "sc", s["sc"])
