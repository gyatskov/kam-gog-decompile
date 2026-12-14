import sys, os, re
sys.path.insert(0, os.path.dirname(__file__))
from match import parse_obj
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

mode = sys.argv[1]
names = ["p","q","a","r","b","s","c","t","d","u","e","v","f","w","g","x","h","y","i","z","j","k","l","m","n","o",
         "aa","zz","this1","self","vol","volume","chan","tmp","temp","c1","x1","dummy","buf","name","value",
         "data","index","count","size","len","num","iter","obj","ptr","val","this_","_this","thiss","thit","thisz",
         "zzz","zzzz","AAAA","ZZZZ","_a","a_","a1","z1","zz1","longname","longername","abc","abcd"]
names = list(dict.fromkeys(names))

if mode == "gen":
    lines = ["struct Q { void f(); };", "void Q::f() {"]
    for nm in names:
        lines.append("    int %s;" % nm)
    for i, nm in enumerate(names):
        lines.append("    %s = %d;" % (nm, i + 1))
    lines.append("}")
    open(r"build\slotorder.cpp", "w").write("\n".join(lines) + "\n")
    print("generated", len(names), "locals")
elif mode == "check":
    secs, syms = parse_obj(r"build\slotorder.obj")
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    target = next(s for s in syms if s["name"] == "?f@Q@@QAEXXZ")
    sec = secs[target["sec"] - 1]
    data = sec["data"][target["value"]:]
    thisoff = None
    slotmap = {}
    for x in md.disasm(data, 0):
        if x.mnemonic == "mov" and x.op_str.startswith("dword ptr [ebp - "):
            m = re.match(r"dword ptr \[ebp - (0x[0-9a-f]+|\d+)\], (\S+)", x.op_str)
            if not m:
                continue
            off = int(m.group(1), 0)
            src = m.group(2)
            if src == "ecx" and thisoff is None:
                thisoff = off
            elif src.isdigit():
                slotmap[off] = names[int(src) - 1]
        if x.mnemonic == "ret":
            break
    order = sorted(slotmap.items())
    print("this slot = -0x%x" % thisoff)
    print("slot order (top -> bottom):")
    for off, nm in order:
        mark = "  <-- this" if off == thisoff else ""
        print("  -0x%-3x %s%s" % (off, nm, mark))
