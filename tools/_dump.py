import pefile, json, sys, os
sys.path.insert(0, os.path.dirname(__file__))
from match import orig_func, normalize
from capstone import *

pe = pefile.PE(r"orig\KM_TPR.exe")
md = Cs(CS_ARCH_X86, CS_MODE_32); md.detail = True
funcs = {f["ea"]: f["size"] for f in json.load(open(r"build\functions.json"))}
for a in sys.argv[1:]:
    ea = int(a, 0)
    size = funcs[ea]
    data, ro = orig_func(pe, ea, size)
    nn = normalize(data, ro, ea, size)
    print("==== 0x%X size=%d" % (ea, size))
    for x in md.disasm(nn, ea):
        print("%08x  %-28s %s %s" % (x.address, x.bytes.hex(), x.mnemonic, x.op_str))
