import idapro
idapro.open_database(r"orig\KM_TPR.i64", True)
import ida_funcs, ida_auto, ida_hexrays, idc, ida_bytes, json
ida_auto.auto_wait()
ida_hexrays.init_hexrays_plugin()

ea = 0x406EB6
f = ida_funcs.get_func(ea)
print(f"===== ASM {ea:#x} size={f.size()} =====")
cur = f.start_ea
while cur < f.start_ea + f.size():
    print(f"{cur:#010x}  {idc.generate_disasm_line(cur,0)}")
    cur = idc.next_head(cur, f.start_ea+f.size())

funcs = json.load(open(r"build\functions.json"))
neigh = [x for x in funcs if 0x406d80 <= x["ea"] < 0x407000 and x["size"] < 200]
for x in sorted(neigh, key=lambda z: z["ea"]):
    try:
        s = str(ida_hexrays.decompile(x["ea"]))
    except Exception as e:
        continue
    print(f"\n===== {x['ea']:#010x} size={x['size']} =====")
    print(s)
idapro.close_database()
