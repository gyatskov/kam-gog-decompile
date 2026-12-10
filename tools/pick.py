import json
funcs = json.load(open(r"build\functions.json"))
funcs.sort(key=lambda x: x["ea"])
rpt = [0x460A68, 0x4021B0, 0x483073, 0x40B2C8, 0x48183A, 0x408378, 0x481202, 0x492058, 0x4932F3]
def containing(ea):
    for f in funcs:
        if f["ea"] <= ea < f["ea"] + f["size"]:
            return f
    return None
print("RPT call-stack -> containing function:")
for a in rpt:
    f = containing(a)
    print(f"  {a:#010x} -> {f['ea']:#010x} size={f['size']} {f['name']}" if f else f"  {a:#010x} -> ?")

print("\nFunction count by 0x10000 region:")
from collections import Counter
c = Counter(f["ea"] >> 16 for f in funcs)
for k in sorted(c): print(f"  {k<<16:#010x}: {c[k]}")

print("\nGame-region sub_ funcs size 20-120 near 0x408000-0x40C000:")
cand = [f for f in funcs if f["name"].startswith("sub_") and 20 <= f["size"] <= 120
        and 0x408000 <= f["ea"] < 0x40C000]
for f in cand[:30]:
    print(f"  {f['ea']:#010x} size={f['size']}")
