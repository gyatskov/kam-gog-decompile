import pefile, json, sys, os
sys.path.insert(0, os.path.dirname(__file__))
from match import orig_func, normalize
from capstone import *
from collections import Counter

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
census = Counter()
examples = {}
tot = 0
for f in funcs:
    ea, size = f["ea"], f["size"]
    if ea in matched:
        continue
    data, ro = orig_func(pe, ea, size)
    if kind(data) != "real":
        continue
    nn = normalize(data, ro, ea, size)
    if not nn.startswith(b"\x55\x8b\xec"):
        continue
    spill = nn[3:7] == b"\x51\x89\x4d\xfc"
    i = nn.find(b"\x8b\xe5\x5d")
    if i < 0:
        continue
    if not spill:
        census["nonframe_or_nothis"] += 1
        continue
    tot += 1
    body = nn[7:i]
    insns = list(md.disasm(body, 0))
    if not insns or sum(len(x.bytes) for x in insns) != len(body):
        census["undecodable"] += 1
        continue
    ncall = sum(1 for x in insns if x.mnemonic == "call")
    nbranch = sum(1 for x in insns if x.mnemonic in JCC)
    nsetcc = sum(1 for x in insns if x.mnemonic.startswith("set"))
    if nbranch == 0 and nsetcc == 0:
        key = "flat_calls%d" % min(ncall, 4)
    elif nbranch <= 2:
        key = "branch_lo_calls%d" % min(ncall, 4)
    else:
        key = "branch_hi_calls%d" % min(ncall, 4)
    census[key] += 1
    if key not in examples:
        examples[key] = (ea, "; ".join("%s %s" % (x.mnemonic, x.op_str) for x in insns)[:160])

print("remaining thiscall-shaped:", tot)
for k, v in census.most_common():
    ex = examples.get(k)
    print("%-22s %4d  e.g. 0x%X %s" % (k, v, ex[0], ex[1]) if ex else "%-22s %4d" % (k, v))
