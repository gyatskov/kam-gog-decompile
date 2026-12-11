import json
from collections import defaultdict
import pefile
import match

pe = pefile.PE(match.ORIG)
funcs = json.load(open(r"build\functions.json"))
groups = defaultdict(list)
for f in funcs:
    ea, size = f["ea"], f["size"]
    if size < 8 or size > 220:
        continue
    if not (0x401000 <= ea < 0x496000):
        continue
    d, r = match.orig_func(pe, ea, size)
    n = match.normalize(d, r, ea, size)
    groups[(size, n)].append(ea)

big = sorted([(k, v) for k, v in groups.items() if len(v) >= 3],
             key=lambda kv: -len(kv[1]))
out = []
for (size, n), eas in big[:25]:
    eas.sort()
    print(f"size={size:3} count={len(eas):3}  template={eas[0]:#x}  {' '.join(hex(e) for e in eas[:6])}")
    out.append({"size": size, "template": hex(eas[0]), "addrs": [hex(e) for e in eas], "norm": n.hex()})
json.dump(out, open(r"build\pattern_groups.json", "w"), indent=0)
print(f"\ntotal groups>=3: {len(big)}; functions covered: {sum(len(v) for _,v in big)}")
