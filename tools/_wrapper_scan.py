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

ALLOWED = {"push", "mov", "call", "add", "sub", "lea", "pop", "xor", "and", "or", "inc", "dec", "test"}
groups = {}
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
        continue
    tot += 1
    body = nn[7:i]
    epi = nn[i:]
    insns = list(md.disasm(body, 0))
    if not insns or sum(len(x.bytes) for x in insns) != len(body):
        continue
    ok = True
    ncall = 0
    for x in insns:
        if x.mnemonic in ("call",):
            ncall += 1
        elif x.mnemonic in ("jmp", "je", "jne", "jl", "jg", "jle", "jge", "jb", "ja", "jbe", "jae", "js", "jns", "sete", "setne"):
            ok = False; break
        elif x.mnemonic not in ALLOWED:
            ok = False; break
    if not ok:
        continue
    txt = "; ".join("%s %s" % (x.mnemonic, x.op_str) for x in insns)
    key = (txt, epi.hex())
    groups.setdefault(key, []).append(ea)

print("remaining thiscall-shaped funcs:", tot)
print("pure-call-wrapper shaped groups:", len(groups), "funcs:", sum(len(v) for v in groups.values()))
for (txt, epi), addrs in sorted(groups.items(), key=lambda kv: -len(kv[1]))[:30]:
    print("n=%2d ret=%s 0x%X  %s" % (len(addrs), epi[-4:], sorted(addrs)[0], txt[:200]))
