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

from collections import Counter
hist = Counter()
real = []
for f in funcs:
    ea = f["ea"]
    if ea in matched:
        continue
    data, ro = orig_func(pe, ea, f["size"])
    if kind(data) == "real":
        hist[ea >> 12] += 1
        real.append(f)
print("real-function count by 64KB page:")
for page in sorted(hist):
    print("  0x%05Xxxx: %d" % (page, hist[page]))
