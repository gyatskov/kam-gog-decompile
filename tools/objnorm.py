import sys, os
sys.path.insert(0, os.path.dirname(__file__))
from match import parse_obj, obj_func, normalize

def main():
    objpath, sym = sys.argv[1], sys.argv[2]
    secs, syms = parse_obj(objpath)
    of = obj_func(secs, syms, sym)
    if of is None:
        print("symbol not found:", sym)
        text = next(s for s in secs if s["name"] == ".text")
        funcs = sorted([s for s in syms if s["sec"] > 0 and s["sc"] == 2
                        and secs[s["sec"]-1]["name"] == ".text"], key=lambda x: x["value"])
        for f in funcs:
            print("  ", f["name"])
        sys.exit(1)
    data, relocs, start = of
    norm = normalize(data, relocs, 0, len(data))
    print("size", len(data))
    print("norm", norm.hex())
    if len(sys.argv) > 3:
        tgt = bytes.fromhex(sys.argv[3])
        n = min(len(norm), len(tgt))
        same = sum(1 for i in range(n) if norm[i] == tgt[i])
        print("MATCH" if norm == tgt else "DIFF %d/%d" % (same, len(tgt)))
        if norm != tgt:
            for i in range(n):
                if norm[i] != tgt[i]:
                    print("first diff @+%d: tgt=%02x obj=%02x" % (i, tgt[i], norm[i]))
                    print(" tgt", tgt[max(0, i-4):i+8].hex())
                    print(" obj", norm[max(0, i-4):i+8].hex())
                    break

if __name__ == "__main__":
    main()
