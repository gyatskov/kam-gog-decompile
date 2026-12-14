import pefile, json, sys, os, re
sys.path.insert(0, os.path.dirname(__file__))
from match import orig_func, normalize
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from collections import defaultdict

pe = pefile.PE(r"orig\KM_TPR.exe")
md = Cs(CS_ARCH_X86, CS_MODE_32); md.detail = True
funcs = json.load(open(r"build\functions.json"))
rep = json.load(open(r"build\match_report.json"))
matched = {int(r["orig"], 16) for r in rep if r.get("status") == "MATCH"}
crt = {int(c["orig"], 16) for c in json.load(open(r"build\crt_tags.json"))}

def kind(d):
    if len(d) == 5 and d[0:1] == b"\xe9": return "thunk5"
    if len(d) == 6 and d[0:2] == b"\xff\x25": return "imp6"
    if len(d) < 7: return "stub"
    return "real"

def shape(insns):
    # normalized instruction shape: collapse immediates/displacements/call targets
    sig = []
    for x in insns:
        if x.mnemonic in ("call", "jmp"):
            sig.append(x.mnemonic + " T"); continue
        s = x.mnemonic + " " + x.op_str
        s = re.sub(r"0x[0-9a-f]+", "N", s)
        s = re.sub(r"\+ N", "+N", s)
        s = re.sub(r"- N", "-N", s)
        sig.append(s)
    return "; ".join(sig)

rows = []          # (ea, size, insns, shape)
cats = defaultdict(int)
for f in funcs:
    ea, size = f["ea"], f["size"]
    if ea in matched or ea in crt:
        continue
    data, ro = orig_func(pe, ea, size)
    k = kind(data)
    if k != "real":
        cats[k] += 1
        continue
    nn = normalize(data, ro, ea, size)
    i = nn.find(b"\x8b\xe5\x5d")
    body = nn[7:i] if (nn.startswith(b"\x55\x8b\xec\x51\x89\x4d\xfc") and i >= 0) else nn
    insns = list(md.disasm(body, 0))
    if not insns or sum(len(x.bytes) for x in insns) != len(body):
        cats["undecodable"] += 1
        continue
    rows.append((ea, size, insns, shape(insns)))

# group duplicates by shape
groups = defaultdict(list)
for ea, size, insns, sh in rows:
    groups[sh].append((ea, size))

mode = sys.argv[1] if len(sys.argv) > 1 else "dups"
limit = int(sys.argv[2]) if len(sys.argv) > 2 else 40

print("missing real functions:", len(rows), "| non-real:", dict(cats))

if mode == "size":
    print("\n== all missing real functions, smallest first ==")
    for ea, size, insns, sh in sorted(rows, key=lambda r: r[1])[:limit]:
        print("0x%X  size=%-5d nins=%-3d %s" % (ea, size, len(insns), sh[:110]))
elif mode == "dups":
    dups = [(sh, ms) for sh, ms in groups.items() if len(ms) >= 2]
    # rank duplicate groups by member size (ascending), then count desc
    dups.sort(key=lambda kv: (min(s for _, s in kv[1]), -len(kv[1])))
    print("\n== duplicate shape groups: %d (smallest member first) ==" % len(dups))
    for sh, ms in dups[:limit]:
        ms_sorted = sorted(ms, key=lambda x: x[1])
        eas = " ".join("0x%X(%d)" % (e, s) for e, s in ms_sorted)
        print("n=%d minsize=%d  %s\n    %s" % (len(ms), ms_sorted[0][1], eas, sh[:150]))
elif mode == "smalldups":
    # individual functions that belong to a duplicate group, smallest first
    dupmembers = []
    for sh, ms in groups.items():
        if len(ms) >= 2:
            for ea, size in ms:
                dupmembers.append((ea, size, len(ms), sh))
    dupmembers.sort(key=lambda r: (r[1], -r[2]))
    print("\n== smallest missing functions that have duplicates ==")
    for ea, size, n, sh in dupmembers[:limit]:
        print("0x%X  size=%-5d dupgroup=%-3d %s" % (ea, size, n, sh[:110]))
