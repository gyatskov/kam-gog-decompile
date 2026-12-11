import pefile, json, sys
sys.path.insert(0, r"tools")
from match import parse_obj, obj_func, normalize, orig_func
from capstone import *

pe = pefile.PE(r"orig\KM_TPR.exe")
md = Cs(CS_ARCH_X86, CS_MODE_32)
base = pe.OPTIONAL_HEADER.ImageBase
funcs = json.load(open(r"build\functions.json"))
rep = json.load(open(r"build\match_report.json"))
matched = {int(r["orig"], 16) for r in rep if r.get("status") == "MATCH"}

groups = {}
for f in funcs:
    ea, size = f["ea"], f["size"]
    if ea in matched:
        continue
    data, relocs = orig_func(pe, ea, size)
    norm = normalize(data, relocs, ea, size)
    groups.setdefault(norm, []).append(ea)

shown = 0
for norm, addrs in sorted(groups.items(), key=lambda kv: len(kv[0])):
    size = len(norm)
    if size > 22:
        continue
    ea = sorted(addrs)[0]
    ins = list(md.disasm(norm, ea))
    txt = "; ".join("%s %s" % (i.mnemonic, i.op_str) for i in ins)
    print("n=%3d sz=%2d 0x%X: %s" % (len(addrs), size, ea, txt))
    shown += 1
    if shown >= 45:
        break
