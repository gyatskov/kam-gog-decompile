import json, sys
fs = json.load(open(r"build\functions.json"))
rep = json.load(open(r"build\match_report.json"))
mt = {int(r["orig"], 16) for r in rep if r.get("status") == "MATCH"}
lo = int(sys.argv[1], 0); hi = int(sys.argv[2], 0)
for f in sorted(fs, key=lambda x: x["ea"]):
    if lo <= f["ea"] < hi:
        print("%#x %5d %s %s" % (f["ea"], f["size"], "MATCH" if f["ea"] in mt else "     ", f.get("name", "")))
