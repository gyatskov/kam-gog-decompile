import idapro
idapro.open_database(r"orig\KM_TPR.i64", True)
import idautils, idc, ida_funcs, ida_auto, ida_hexrays, ida_bytes, json
ida_auto.auto_wait()
ida_hexrays.init_hexrays_plugin()

targets = [0x408370, 0x4082b0, 0x408300, 0x408400, 0x408460, 0x408a20, 0x40B2A4, 0x4932DA]
out = []
for ea in targets:
    f = ida_funcs.get_func(ea)
    start = f.start_ea
    size = f.size()
    raw = ida_bytes.get_bytes(start, size)
    lines = []
    cur = start
    while cur < start + size:
        lines.append(f"{cur:#010x}  {idc.generate_disasm_line(cur, 0)}")
        cur = idc.next_head(cur, start + size)
    try:
        pseudo = str(ida_hexrays.decompile(start))
    except Exception as e:
        pseudo = f"ERR {e}"
    block = {"ea": start, "size": size, "hex": raw.hex(), "asm": lines, "pseudo": pseudo}
    out.append(block)
    print(f"\n========== {start:#010x} size={size} ==========")
    print("HEX:", raw.hex())
    print("\n".join(lines))
    print("--- PSEUDO ---")
    print(pseudo)
json.dump(out, open(r"build\candidates.json", "w"), indent=1)
idapro.close_database()
