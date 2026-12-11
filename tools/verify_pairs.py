import sys, os, json, pefile
sys.path.insert(0, os.path.dirname(__file__))
from match import parse_obj, obj_func, normalize, orig_func

def main():
    objpath, pairsfile = sys.argv[1], sys.argv[2]
    secs, syms = parse_obj(objpath)
    pe = pefile.PE(r"orig\KM_TPR.exe")
    sizes = {f["ea"]: f["size"] for f in json.load(open(r"build\functions.json"))}
    ok = 0
    for p in json.load(open(pairsfile)):
        ea = int(p["ea"], 16) if isinstance(p["ea"], str) else p["ea"]
        of = obj_func(secs, syms, p["sym"])
        if of is None:
            print("MISSING", p["sym"]); continue
        odata, orel, _ = of
        gdata, grel = orig_func(pe, ea, sizes[ea])
        on = normalize(odata, orel, 0, len(odata))
        gn = normalize(gdata, grel, ea, len(gdata))
        good = (len(odata) == len(gdata) and on == gn)
        print(("OK  " if good else "DIFF"), p["sym"], "->", p["ea"], "obj", len(odata), "orig", len(gdata))
        if good:
            ok += 1
        else:
            n = min(len(on), len(gn))
            for i in range(n):
                if on[i] != gn[i]:
                    print("   diff@%d tgt=%02x obj=%02x" % (i, gn[i], on[i])); break
    print("%d/%d ok" % (ok, len(json.load(open(pairsfile)))))

if __name__ == "__main__":
    main()
