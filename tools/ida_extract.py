import idapro
idapro.open_database(r"orig\KM_TPR.i64", True)
import idautils, idc, ida_funcs, ida_auto, ida_hexrays, ida_segment, json
ida_auto.auto_wait()

funcs = []
for ea in idautils.Functions():
    f = ida_funcs.get_func(ea)
    if not f: continue
    funcs.append({"ea": ea, "name": ida_funcs.get_func_name(ea), "size": f.size(),
                  "flags": f.flags})
funcs.sort(key=lambda x: x["ea"])
with open(r"build\functions.json", "w") as fp:
    json.dump(funcs, fp, indent=0)
print(f"TOTAL FUNCTIONS: {len(funcs)}")
named = [f for f in funcs if not f["name"].startswith("sub_")]
print(f"NAMED (non sub_): {len(named)}")
print("first 40 named:", [(hex(f['ea']), f['name']) for f in named[:40]])

print("\nSEGMENTS:")
for i in range(ida_segment.get_segm_qty()):
    s = ida_segment.getnseg(i)
    print(f"  {ida_segment.get_segm_name(s)} {s.start_ea:#x}-{s.end_ea:#x} class={ida_segment.get_segm_class(s)}")

small = sorted([f for f in funcs if f["name"].startswith("sub_")], key=lambda x: x["size"])
print("\nSMALLEST 25 sub_ functions:")
for f in small[:25]:
    print(f"  {f['ea']:#010x} size={f['size']}")

ok = ida_hexrays.init_hexrays_plugin()
print("\nHEXRAYS:", ok)
if ok:
    for f in small[:4]:
        print(f"\n===== DECOMPILE {f['ea']:#010x} (size {f['size']}) =====")
        try:
            cf = ida_hexrays.decompile(f["ea"])
            print(str(cf))
        except Exception as e:
            print("ERR", e)
idapro.close_database()
