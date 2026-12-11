import idapro
idapro.open_database(r"orig\KM_TPR.i64", True)
import ida_funcs, ida_auto, ida_hexrays, idc
ida_auto.auto_wait()
ida_hexrays.init_hexrays_plugin()
for ea in [0x408a20, 0x4082b0, 0x4382b6, 0x4083e0, 0x408a70, 0x40e4a0, 0x40ec50, 0x40eca0, 0x411e70, 0x453437, 0x40e450, 0x41dfab]:
    f = ida_funcs.get_func(ea)
    print(f"\n===== {ea:#010x} size={f.size()} =====")
    cur = f.start_ea
    while cur < f.start_ea + f.size():
        print(f"  {idc.generate_disasm_line(cur,0)}")
        cur = idc.next_head(cur, f.start_ea+f.size())
    try:
        print("  PSEUDO:", str(ida_hexrays.decompile(ea)).replace("\n", "\n  "))
    except Exception as e:
        print("  PSEUDO ERR", e)
idapro.close_database()
