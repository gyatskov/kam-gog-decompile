import pefile, json, sys, os
sys.path.insert(0, os.path.dirname(__file__))
from match import orig_func, normalize
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

pe = pefile.PE(r"orig\KM_TPR.exe")
md = Cs(CS_ARCH_X86, CS_MODE_32)
funcs = json.load(open(r"build\functions.json"))
rep = json.load(open(r"build\match_report.json"))
matched = {int(r["orig"], 16) for r in rep if r.get("status") == "MATCH"}

SEH = bytes.fromhex("558bec6aff")
VFSTORE = bytes.fromhex("c70000000000")
AND1 = bytes.fromhex("8b450883e00185c0")
RET4 = bytes.fromhex("c20400")

sdd = []
sehdtor = []
for f in funcs:
    ea, size = f["ea"], f["size"]
    if ea in matched or size < 20:
        continue
    data, ro = orig_func(pe, ea, size)
    nn = normalize(data, ro, ea, size)
    if AND1 in nn and RET4 in nn and nn.count(b"\xe8") >= 2 and nn.startswith(b"\x55\x8b\xec\x51"):
        sdd.append((ea, size))
    elif nn.startswith(SEH) and VFSTORE in nn and (b"\xc7\x45\xfc" in nn or b"\xc6\x45\xfc" in nn):
        ins = list(md.disasm(nn, ea))
        ncall = sum(1 for x in ins if x.mnemonic == "call")
        offs = [int(x.op_str.split(", ")[1], 16) for x in ins if x.mnemonic == "add" and x.op_str.startswith("ecx, 0x")]
        sehdtor.append((ea, size, ncall, offs))

print("== scalar-deleting dtor candidates:", len(sdd))
for ea, size in sorted(sdd, key=lambda r: r[1]):
    print("0x%X size=%d" % (ea, size))
print("\n== SEH dtor candidates:", len(sehdtor))
for ea, size, ncall, offs in sorted(sehdtor, key=lambda r: r[1]):
    print("0x%X size=%-4d calls=%d offs=%s" % (ea, size, ncall, [hex(o) for o in offs]))
