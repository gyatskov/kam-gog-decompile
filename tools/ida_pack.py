import idapro
idapro.open_database(r"orig\KM_TPR.i64", True)
import ida_funcs, ida_auto, ida_hexrays, idc, json, re
ida_auto.auto_wait()
ida_hexrays.init_hexrays_plugin()

ea = 0x406DD0
f = ida_funcs.get_func(ea)
print(f"===== ASM {ea:#x} size={f.size()} =====")
cur = f.start_ea
while cur < f.start_ea + f.size():
    print(f"{cur:#010x}  {idc.generate_disasm_line(cur,0)}")
    cur = idc.next_head(cur, f.start_ea+f.size())
print("--- PSEUDO ---")
print(str(ida_hexrays.decompile(ea)))

funcs = json.load(open(r"build\functions.json"))
cand = sorted([x for x in funcs if x["name"].startswith("sub_") and 12 <= x["size"] <= 120
               and 0x401000 <= x["ea"] < 0x490000], key=lambda z: z["size"])
pat = re.compile(r'\*\(_DWORD \*\)\((this|a1|a2) \+ (\d+)\)')
odd = []
scanned = 0
for x in cand:
    scanned += 1
    if scanned > 900: break
    try:
        s = str(ida_hexrays.decompile(x["ea"]))
    except Exception:
        continue
    for base, off in pat.findall(s):
        if int(off) % 2 == 1:
            odd.append((x["ea"], base, int(off)))
            print(f"\nODD-DWORD {x['ea']:#010x} {base}+{off}:\n{s}")
            break
    if len(odd) >= 4: break
print(f"\nscanned={scanned} odd-dword examples={len(odd)}")
idapro.close_database()
