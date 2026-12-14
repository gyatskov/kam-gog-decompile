import pefile, json
pe = pefile.PE(r"orig\KM_TPR.exe")
base = pe.OPTIONAL_HEADER.ImageBase
fs = json.load(open(r"build\functions.json"))
# find xor r,r (33 modrm where modrm=C0|r<<3|r) and later inc r within 16 bytes
hits = []
for f in fs:
    ea, sz = f["ea"], f["size"]
    if sz < 8: continue
    d = pe.get_data(pe.get_offset_from_rva(ea - base), sz)
    for i in range(len(d) - 2):
        if d[i] == 0x33:
            modrm = d[i+1]
            r = modrm & 7
            if (modrm >> 3) == r and (modrm >> 6) == 3:
                for j in range(i + 2, min(i + 18, len(d))):
                    if d[j] == 0x40 + r:
                        hits.append((ea, i, r, j - i))
                        break
                if hits and hits[-1][0] == ea:
                    break
print("functions with xor r,r + later inc r:", len(hits))
for ea, i, r, gap in hits[:30]:
    print(hex(ea), "xor@", i, "reg", r, "gap", gap)
