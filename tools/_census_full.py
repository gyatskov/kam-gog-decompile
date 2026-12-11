import pefile, json, sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from match import orig_func, normalize
pe = pefile.PE(r"orig\KM_TPR.exe")
funcs = json.load(open(r"build\functions.json"))
rep = json.load(open(r"build\match_report.json"))
matched = {int(r["orig"], 16) for r in rep if r.get("status") == "MATCH"}
crt = {int(c["orig"], 16) for c in json.load(open(r"build\crt_tags.json"))}
def kind(data):
    if len(data) == 5 and data[0:1] == b"\xe9":
        return "thunk5"
    if len(data) == 6 and data[0:2] == b"\xff\x25":
        return "imp6"
    if len(data) < 7:
        return "stub"
    return "real"
cats = {}
for f in funcs:
    ea = f["ea"]
    if ea in matched:
        k = "matched"
    else:
        data, ro = orig_func(pe, ea, f["size"])
        k = kind(data)
        if k == "real" and ea in crt:
            k = "crt"
    cats[k] = cats.get(k, 0) + 1
total = len(funcs)
print("total functions:", total)
for k in ("matched", "real", "crt", "thunk5", "imp6", "stub"):
    print("  %-8s %d" % (k, cats.get(k, 0)))
print("matched / total = %d / %d" % (cats.get("matched", 0), total))
game = cats.get("matched", 0) + cats.get("real", 0)
print("matched / game = %d / %d" % (cats.get("matched", 0), game))
