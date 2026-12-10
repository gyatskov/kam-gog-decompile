import pefile, sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

pe = pefile.PE(r"orig\KM_TPR.exe")
base = pe.OPTIONAL_HEADER.ImageBase
def read_va(va, n):
    off = pe.get_offset_from_rva(va - base)
    return pe.get_data(off, n)

md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = False
for arg in sys.argv[1:]:
    va = int(arg, 16)
    print(f"\n===== {va:#010x} =====")
    data = read_va(va, 160)
    for ins in md.disasm(data, va):
        print(f"{ins.address:#010x}  {ins.bytes.hex():<20} {ins.mnemonic} {ins.op_str}")
        if ins.mnemonic == "ret" or ins.mnemonic.startswith("jmp"):
            break
