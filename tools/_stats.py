import json
from collections import Counter
funcs = json.load(open(r"build\functions.json"))
rep = json.load(open(r"build\match_report.json"))
matched = {int(r["orig"], 16) for r in rep if r.get("status") == "MATCH"}
un = [f for f in funcs if f["ea"] not in matched]
print("total", len(funcs), "matched", len(matched), "unmatched", len(un))
c = Counter(f["size"] for f in un)
print("size: count (unmatched)")
for size in sorted(c):
    print("  %4d: %d" % (size, c[size]))
small = sorted([f for f in un if f["size"] <= 12], key=lambda x: x["size"])
print("\nsmallest unmatched (<=12):")
for f in small[:40]:
    print("  0x%X size %d" % (f["ea"], f["size"]))
