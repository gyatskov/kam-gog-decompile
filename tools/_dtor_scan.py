import pefile, json, sys, os, re
sys.path.insert(0, os.path.dirname(__file__))
from match import orig_func, normalize
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

pe = pefile.PE(r"orig\KM_TPR.exe")
md = Cs(CS_ARCH_X86, CS_MODE_32)
funcs = json.load(open(r"build\functions.json"))
rep = json.load(open(r"build\match_report.json"))
matched = {int(r["orig"], 16) for r in rep if r.get("status") == "MATCH"}

SEH = bytes.fromhex("558bec6aff680000000064a1000000005064892500000000")
VF = bytes.fromhex("51894df08b45f0c70000000000c745fc01000000")
ST0 = bytes.fromhex("c645fc00")
STM1 = bytes.fromhex("c745fcffffffff")

rows = []
for f in funcs:
    ea, size = f["ea"], f["size"]
    if ea in matched or size < 40:
        continue
    data, ro = orig_func(pe, ea, size)
    nn = normalize(data, ro, ea, size)
    if not nn.startswith(SEH):
        continue
    if VF not in nn or ST0 not in nn or STM1 not in nn:
        continue
    ins = list(md.disasm(nn, ea))
    offs = []
    ncall = 0
    for x in ins:
        if x.mnemonic == "call":
            ncall += 1
        if x.mnemonic == "add" and x.op_str.startswith("ecx, 0x"):
            offs.append(int(x.op_str.split(", ")[1], 16))
    rows.append((ea, size, ncall, offs))

rows.sort(key=lambda r: r[1])
print("SEH-dtor candidates:", len(rows))
for ea, size, ncall, offs in rows:
    print("0x%X size=%-4d calls=%d add_ecx_offs=%s" % (ea, size, ncall, [hex(o) for o in offs]))
