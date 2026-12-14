import pefile, json
pe = pefile.PE(r"orig\KM_TPR.exe")
base = pe.OPTIONAL_HEADER.ImageBase
fs = json.load(open(r"build\functions.json"))
rep = json.load(open(r"build\match_report.json"))
mt = {int(r["orig"], 16) for r in rep if r.get("status") == "MATCH"}
POPS = {0x58: "eax", 0x59: "ecx", 0x5a: "edx", 0x5b: "ebx", 0x5d: "ebp", 0x5e: "esi", 0x5f: "edi"}
hits = []
for f in fs:
    ea, sz = f["ea"], f["size"]
    if sz < 8:
        continue
    d = pe.get_data(pe.get_offset_from_rva(ea - base), sz)
    for i in range(len(d) - 2):
        if d[i] == 0x6a and d[i + 1] < 0x20 and d[i + 2] in POPS:
            hits.append((ea, i, d[i + 1], POPS[d[i + 2]]))
            break
print("functions with push-imm;pop-reg:", len(hits))
for ea, i, imm, pop in hits:
    print("%#x +%d push %d; pop %s %s" % (ea, i, imm, pop, "MATCH" if ea in mt else "unmatched"))
