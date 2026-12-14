import pefile, struct, sys
pe = pefile.PE(r"orig\KM_TPR.exe")
base = pe.OPTIONAL_HEADER.ImageBase
for a in sys.argv[1:]:
    ea = int(a, 0)
    import json
    funcs = {f["ea"]: f["size"] for f in json.load(open(r"build\functions.json"))}
    sz = funcs[ea]
    d = pe.get_data(pe.get_offset_from_rva(ea - base), sz)
    tg = [ea + i + 5 + struct.unpack_from("<i", d, i + 1)[0] for i in range(len(d) - 4) if d[i] == 0xE8]
    print(hex(ea), "calls:", [hex(t) for t in tg])
