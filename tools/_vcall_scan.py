import pefile, json, sys, os, re
sys.path.insert(0, os.path.dirname(__file__))
from match import orig_func, normalize
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

pe = pefile.PE(r"orig\KM_TPR.exe")
md = Cs(CS_ARCH_X86, CS_MODE_32)
funcs = json.load(open(r"build\functions.json"))
rep = json.load(open(r"build\match_report.json"))
matched = {int(r["orig"], 16) for r in rep if r.get("status") == "MATCH"}
crt = {int(c["orig"], 16) for c in json.load(open(r"build\crt_tags.json"))}

vcall = []
for f in funcs:
    ea, size = f["ea"], f["size"]
    if ea in matched or ea in crt or size < 16 or size > 120:
        continue
    data, ro = orig_func(pe, ea, size)
    nn = normalize(data, ro, ea, size)
    ins = list(md.disasm(nn, ea))
    has_vcall = any(x.mnemonic == "call" and "dword ptr [" in x.op_str and "esp" not in x.op_str for x in ins)
    if has_vcall and len(ins) <= 14:
        # check if it loads a member pointer then dereferences (this->field->vtbl)
        txt = "; ".join(x.mnemonic + " " + x.op_str for x in ins)
        vcall.append((ea, size, len(ins), txt))

vcall.sort(key=lambda r: r[1])
print("small vcall-ish remaining game funcs:", len(vcall))
for ea, size, n, txt in vcall[:40]:
    print("%#x size=%-4d nins=%-3d %s" % (ea, size, n, txt[:150]))
