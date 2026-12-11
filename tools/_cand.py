import pefile, json, sys, os
sys.path.insert(0, os.path.dirname(__file__))
from match import orig_func
from capstone import *
pe = pefile.PE(r"orig\KM_TPR.exe")
md = Cs(CS_ARCH_X86, CS_MODE_32)
base = pe.OPTIONAL_HEADER.ImageBase
funcs = json.load(open(r"build\functions.json"))
rep = json.load(open(r"build\match_report.json"))
matched = {int(r["orig"], 16) for r in rep if r.get("status") == "MATCH"}
cand = [f for f in funcs if f["ea"] not in matched and 0x420000 <= f["ea"] < 0x470000 and 14 <= f["size"] <= 30]
cand.sort(key=lambda f: f["ea"])
shown = 0
for f in cand:
    ea = f["ea"]
    code = pe.get_data(pe.get_offset_from_rva(ea - base), f["size"])
    if len(code) == 5 or code[:2] == b"\xff\x25":
        continue
    ins = list(md.disasm(code, ea))
    if not ins or ins[0].mnemonic == "jmp":
        continue
    txt = "; ".join("%s %s" % (i.mnemonic, i.op_str) for i in ins)
    print("0x%X [%d]: %s" % (ea, f["size"], txt))
    shown += 1
    if shown >= 18:
        break
