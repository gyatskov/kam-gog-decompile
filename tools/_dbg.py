import pefile, json
from capstone import *
pe = pefile.PE(r"orig\KM_TPR.exe")
md = Cs(CS_ARCH_X86, CS_MODE_32)
base = pe.OPTIONAL_HEADER.ImageBase
funcs = json.load(open(r"build\functions.json"))
rep = json.load(open(r"build\match_report.json"))
matched = {int(r["orig"], 16) for r in rep if r.get("status") == "MATCH"}
un = [f for f in funcs if f["ea"] not in matched and 7 <= f["size"] <= 20]
print("unmatched size 7-20:", len(un))
shown = 0
for f in sorted(un, key=lambda x: x["size"]):
    ea = f["ea"]
    off = pe.get_offset_from_rva(ea - base)
    code = pe.get_data(off, f["size"])
    if code[:1] in (b"\xe9", b"\xff"):
        continue
    ins = list(md.disasm(code, ea))
    if not ins:
        continue
    txt = "; ".join("%s %s" % (i.mnemonic, i.op_str) for i in ins)
    print("0x%X [%d]: %s" % (ea, f["size"], txt))
    shown += 1
    if shown >= 30:
        break
