import pefile, json, sys, os
sys.path.insert(0, os.path.dirname(__file__))
from match import orig_func, normalize
pe = pefile.PE(r"orig\KM_TPR.exe")
funcs = json.load(open(r"build\functions.json"))
rep = json.load(open(r"build\match_report.json"))
matched = {int(r["orig"], 16) for r in rep if r.get("status") == "MATCH"}

def kind(data):
    if len(data) == 5 and data[0:1] == b"\xe9": return "thunk5"
    if len(data) == 6 and data[0:2] == b"\xff\x25": return "imp6"
    if len(data) < 7: return "stub"
    return "real"

groups = {}
for f in funcs:
    ea, size = f["ea"], f["size"]
    if ea in matched:
        continue
    data, ro = orig_func(pe, ea, size)
    if kind(data) != "real":
        continue
    n = normalize(data, ro, ea, size)
    if not n.startswith(b"\x55\x8b\xec"):
        continue
    # thiscall spill present?
    spill = n[3:7] == b"\x51\x89\x4d\xfc"
    if not spill:
        continue
    i = n.find(b"\x8b\xe5\x5d")
    if i < 0:
        continue
    body = n[7:i]
    epi = n[i:]
    groups.setdefault((body, epi), []).append(ea)

print("distinct thiscall bodies:", len(groups))
tot = sum(len(v) for v in groups.values())
print("total thiscall accessor-shaped funcs:", tot)
from capstone import *
md = Cs(CS_ARCH_X86, CS_MODE_32)
for (body, epi), addrs in sorted(groups.items(), key=lambda kv: -len(kv[1]))[:40]:
    ea = sorted(addrs)[0]
    ins = list(md.disasm(body, ea + 7))
    txt = "; ".join("%s %s" % (i.mnemonic, i.op_str) for i in ins)
    etxt = "; ".join("%s %s" % (i.mnemonic, i.op_str) for i in md.disasm(epi, ea + 7 + len(body)))
    print("n=%2d 0x%X body=[%s] epi=[%s]" % (len(addrs), ea, txt, etxt))
