import json
rep = json.load(open(r"build\match_report.json"))
crt = {int(c["orig"], 16) for c in json.load(open(r"build\crt_tags.json"))}
before = len(rep)
rep2 = [r for r in rep if int(r["orig"], 16) not in crt]
json.dump(rep2, open(r"build\match_report.json", "w"), indent=1)
print("removed", before - len(rep2), "CRT entries from report; now", len(rep2))
print("DIFF entries left:", [r["orig"] for r in rep2 if r.get("status") != "MATCH"])
