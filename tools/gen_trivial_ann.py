import pefile, json, sys, os
sys.path.insert(0, os.path.dirname(__file__))
from match import orig_func, normalize

pe = pefile.PE(r"orig\KM_TPR.exe")
funcs = json.load(open(r"build\functions.json"))
rep = json.load(open(r"build\match_report.json"))
matched = {int(r["orig"], 16) for r in rep if r.get("status") == "MATCH"}
groups = {}
ea2norm = {}
for f in funcs:
    ea = f["ea"]
    if ea in matched:
        continue
    d, rl = orig_func(pe, ea, f["size"])
    norm = normalize(d, rl, ea, f["size"])
    groups.setdefault(norm, []).append(ea)
    ea2norm[ea] = norm

tmpl = {
    0x432CA8: "?tr_ret1@@YAHXZ",
    0x42BD00: "?m8@E@@QAEXHH@Z",
    0x475E34: "?m12@E@@QAEXHHH@Z",
    0x48989A: "?m16@E@@QAEXHHHH@Z",
    0x4929BF: "?g@F@@QAEHXZ",
    0x408940: "?h@F2@@QAEPAU1@XZ",
}
ann = []
for tpl_ea, sym in tmpl.items():
    norm = ea2norm.get(tpl_ea)
    if norm is None:
        print("WARN template 0x%X not in unmatched groups" % tpl_ea)
        continue
    for a in groups[norm]:
        ann.append({"orig": hex(a), "sym": sym})
json.dump(ann, open(r"build\ann_trivial.json", "w"), indent=0)
print(len(ann), "anns")
