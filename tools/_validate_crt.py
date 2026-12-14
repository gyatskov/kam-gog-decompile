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

def coff_syms(d):
    if len(d) < 20 or d[0:2] != b"\x4c\x01":
        return []
    machine, nsec, ts, symtab, nsyms, optsize, chars = struct.unpack_from("<HHIIIHH", d, 0)
    if symtab == 0:
        return []
    strtab = symtab + nsyms * 18
    out = []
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
        out.append({"name": name, "value": value, "sec": sec, "sc": sc, "type": typ})
        p += 18 * (1 + naux)
        i += 1 + naux
    return out

for m in members(LIB):
    syms = coff_syms(m)
    names = [s["name"] for s in syms if "Validate" in s["name"]]
    if names:
        print("member has:", names)
        for s in syms:
            if "Validate" in s["name"]:
                print("   ", s["name"], "sec", s["sec"], "sc", s["sc"], "value", s["value"])
