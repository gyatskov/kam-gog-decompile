import sys, json
import pefile
import match

template_addr = int(sys.argv[1], 16)
symbol = sys.argv[2]
out_ann = sys.argv[3]

pe = pefile.PE(match.ORIG)
sizes = {f["ea"]: f["size"] for f in json.load(open(r"build\functions.json"))}
tsize = sizes[template_addr]
tdata, trelocs = match.orig_func(pe, template_addr, tsize)
tnorm = match.normalize(tdata, trelocs, template_addr, tsize)

hits = []
for ea, size in sizes.items():
    if size != tsize:
        continue
    d, r = match.orig_func(pe, ea, size)
    if match.normalize(d, r, ea, size) == tnorm:
        hits.append(ea)
hits.sort()
ann = [{"orig": hex(h), "sym": symbol} for h in hits]
json.dump(ann, open(out_ann, "w"), indent=1)
print(f"template {template_addr:#x} ({tsize} bytes): {len(hits)} matching functions")
print(" ".join(hex(h) for h in hits))
