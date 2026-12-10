import struct, sys

def members(data):
    assert data[:8] == b"!<arch>\n"
    pos = 8
    while pos < len(data):
        hdr = data[pos:pos+60]
        if len(hdr) < 60: break
        name = hdr[0:16].decode(errors="replace").strip()
        size = int(hdr[48:58].decode().strip())
        body = data[pos+60:pos+60+size]
        yield name, body
        pos += 60 + size + (size & 1)

def comp_ids(body):
    if len(body) < 20: return []
    machine, nsec, ts, symtab, nsyms, optsize, chars = struct.unpack_from("<HHIIIHH", body, 0)
    if symtab == 0 or nsyms == 0: return []
    out = []
    p = symtab
    strtab = symtab + nsyms*18
    i = 0
    while i < nsyms:
        if p+18 > len(body): break
        namefield = body[p:p+8]
        value, sec, typ, sclass, naux = struct.unpack_from("<IhHBB", body, p+8)
        if namefield[:4] == b"\0\0\0\0":
            off = struct.unpack_from("<I", namefield, 4)[0]
            end = body.index(b"\0", strtab+off)
            name = body[strtab+off:end].decode(errors="replace")
        else:
            name = namefield.rstrip(b"\0").decode(errors="replace")
        if name == "@comp.id":
            out.append((value, sec, sclass))
        p += 18*(1+naux)
        i += 1+naux
    return out

path = sys.argv[1]
data = open(path, "rb").read()
seen = {}
n = 0
dbg = []
for name, body in members(data):
    if len(dbg) < 6: dbg.append((name, len(body)))
    if name in ("/", "//"):
        continue
    ids = comp_ids(body)
    for v, sec, sc in ids:
        key = f"{v:08x} (prod={v>>16}, build={v&0xffff})"
        seen[key] = seen.get(key, 0) + 1
    n += 1
    if n >= 400: break
print(f"{path}: scanned {n} object members; first members: {dbg}")
for k, c in sorted(seen.items(), key=lambda x:-x[1]):
    print(f"  {k}: {c}")
