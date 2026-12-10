import idapro
idapro.open_database(r"orig\KM_TPR.i64", True)
import ida_funcs, ida_auto, ida_hexrays, re, json
ida_auto.auto_wait()
ida_hexrays.init_hexrays_plugin()

funcs = json.load(open(r"build\functions.json"))
cand = sorted([f for f in funcs if f["name"].startswith("sub_")
               and 16 <= f["size"] <= 90 and 0x401000 <= f["ea"] < 0x490000],
              key=lambda x: x["size"])
pat = re.compile(r'\*\(_(DWORD|WORD|BYTE|QWORD|OWORD) \*\)\((this|a1|a2|a3)(?: \+ (\d+))?\)')
found = []
scanned = 0
for f in cand:
    scanned += 1
    if scanned > 500: break
    try:
        s = str(ida_hexrays.decompile(f["ea"]))
    except Exception:
        continue
    hits = pat.findall(s)
    offs = {}
    for typ, base, off in hits:
        if base in ("this", "a1"):
            offs.setdefault(base, set()).add((int(off) if off else 0, typ))
    best = max((len(v) for v in offs.values()), default=0)
    if best >= 2:
        found.append((f["ea"], f["size"], s))
        print(f"\n===== {f['ea']:#010x} size={f['size']} fields={best} =====")
        print(s)
    if len(found) >= 6:
        break
print(f"\nscanned={scanned} found={len(found)}")
idapro.close_database()
