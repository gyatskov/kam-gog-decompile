import sys, os
sys.path.insert(0, os.path.dirname(__file__))
from crt_tag import members, coff_funcs
LIB = r"C:\tools\vc6_9044\LIB\libcmt.lib"
want = {"_ValidateRead", "_ValidateWrite", "_ValidateExecute"}
for m in members(LIB):
    if len(m) < 20 or m[0:2] != b"\x4c\x01":
        continue
    fns = coff_funcs(m)
    for name, data, ro in fns:
        if name in want:
            print("FOUND", name, "len", len(data))
            print("  bytes:", data[:32].hex())
