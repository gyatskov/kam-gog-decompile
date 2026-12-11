import pefile, json
from capstone import *
pe = pefile.PE(r"orig\KM_TPR.exe")
md = Cs(CS_ARCH_X86, CS_MODE_32)
base = pe.OPTIONAL_HEADER.ImageBase
sz = {f["ea"]: f["size"] for f in json.load(open(r"build\functions.json"))}
groups = json.load(open(r"build\pattern_groups.json"))
for tpl in ("0x4734f1", "0x412120", "0x41dfab"):
    e = [x for x in groups if x["template"] == tpl][0]
    ea = int(tpl, 16)
    n = e["size"]
    print("=== template %s size %d count %d addrs %s ===" % (tpl, n, len(e["addrs"]), e["addrs"][:8]))
    code = pe.get_data(pe.get_offset_from_rva(ea - base), n)
    for i in md.disasm(code, ea):
        print("%08X: %-18s %-8s %s" % (i.address, i.bytes.hex(), i.mnemonic, i.op_str))
    print()
