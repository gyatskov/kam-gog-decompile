import pefile, json, sys, os
sys.path.insert(0, os.path.dirname(__file__))
from match import orig_func, normalize
from capstone import *

pe = pefile.PE(r"orig\KM_TPR.exe")
md = Cs(CS_ARCH_X86, CS_MODE_32); md.detail = True
funcs = json.load(open(r"build\functions.json"))
rep = json.load(open(r"build\match_report.json"))
matched = {int(r["orig"], 16) for r in rep if r.get("status") == "MATCH"}

def kind(d):
    if len(d) == 5 and d[0:1] == b"\xe9": return "thunk5"
    if len(d) == 6 and d[0:2] == b"\xff\x25": return "imp6"
    if len(d) < 7: return "stub"
    return "real"

JCC = {"jmp","je","jne","jl","jg","jle","jge","jb","ja","jbe","jae","js","jns","jo","jno","jp","jnp"}
rows = []
for f in funcs:
    ea, size = f["ea"], f["size"]
    if ea in matched:
        continue
    data, ro = orig_func(pe, ea, size)
    if kind(data) != "real":
        continue
    nn = normalize(data, ro, ea, size)
    if not nn.startswith(b"\x55\x8b\xec\x51\x89\x4d\xfc"):
        continue
    i = nn.find(b"\x8b\xe5\x5d")
    if i < 0:
        continue
    body = nn[7:i]
    insns = list(md.disasm(body, 0))
    if not insns or sum(len(x.bytes) for x in insns) != len(body):
        continue
    if any(x.mnemonic == "call" for x in insns):
        continue
    if any(x.mnemonic in JCC or x.mnemonic.startswith("set") for x in insns):
        continue
    rows.append((len(insns), ea, "; ".join("%s %s" % (x.mnemonic, x.op_str) for x in insns)))

rows.sort()
print("flat no-call remaining:", len(rows))
for n, ea, txt in rows[45:110]:
    print("%2d 0x%X  %s" % (n, ea, txt[:190]))
