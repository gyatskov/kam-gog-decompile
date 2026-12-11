import sys, os, json, re
sys.path.insert(0, os.path.dirname(__file__))
from match import parse_obj

def main():
    objpath = sys.argv[1]
    specs = json.load(open(r"build\accessor_specs.json"))
    secs, syms = parse_obj(objpath)
    idx2sym = {}
    for s in syms:
        if s["sec"] > 0 and s["sc"] == 2:
            m = re.search(r"@S(\d+)@@", s["name"])
            if m:
                idx2sym[int(m.group(1))] = s["name"]
    ann = []
    miss = 0
    for idx, spec in enumerate(specs):
        sym = idx2sym.get(idx)
        if not sym:
            miss += 1
            continue
        ann.append({"orig": hex(spec["ea"]), "sym": sym})
    json.dump(ann, open(r"build\ann_accessors_auto.json", "w"), indent=0)
    print("mapped", len(ann), "missing", miss)

if __name__ == "__main__":
    main()
