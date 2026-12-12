import sys, os
sys.path.insert(0, os.path.dirname(__file__))
from match import parse_obj
from capstone import *

secs, syms = parse_obj(sys.argv[1])
md = Cs(CS_ARCH_X86, CS_MODE_32)
want = sys.argv[2] if len(sys.argv) > 2 else None
from collections import defaultdict
bysec = defaultdict(list)
for s in syms:
    if s["sec"] > 0 and s["sc"] == 2 and secs[s["sec"] - 1]["name"].startswith(".text"):
        bysec[s["sec"]].append(s)
for secno in sorted(bysec):
    fl = bysec[secno]
    data = secs[secno - 1]["data"]
    fl.sort(key=lambda s: s["value"])
    for j, s in enumerate(fl):
        end = fl[j + 1]["value"] if j + 1 < len(fl) else len(data)
        if want and want not in s["name"]:
            continue
        print("== %s @%x" % (s["name"], s["value"]))
        for x in md.disasm(data[s["value"]:end], s["value"]):
            print("  %-26s %s %s" % (x.bytes.hex(), x.mnemonic, x.op_str))
