import sys, os, re, json
sys.path.insert(0, os.path.dirname(__file__))
from match import parse_obj

objpath = sys.argv[1]
outpath = sys.argv[2]
secs, syms = parse_obj(objpath)
ann = []
seen = set()
for s in syms:
    if s["sec"] > 0 and s["sc"] == 2:
        m = re.search(r"\?\?0S([0-9A-Fa-f]+)@@", s["name"])
        if not m:
            m = re.search(r"\?\?1S([0-9A-Fa-f]+)@@", s["name"])
        if not m:
            m = re.search(r"@S([0-9A-Fa-f]+)@@", s["name"])
        if not m:
            m = re.search(r"\?f([0-9A-Fa-f]+)@@", s["name"])
        if m:
            ea = int(m.group(1), 16)
            if ea in seen:
                continue
            seen.add(ea)
            ann.append({"orig": hex(ea), "sym": s["name"]})
ann.sort(key=lambda a: int(a["orig"], 16))
json.dump(ann, open(outpath, "w"), indent=0)
print("mapped", len(ann))
