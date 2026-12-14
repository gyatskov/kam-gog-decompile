import pefile, json, sys, os, re
sys.path.insert(0, os.path.dirname(__file__))
from match import orig_func, normalize
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

pe = pefile.PE(r"orig\KM_TPR.exe")
md = Cs(CS_ARCH_X86, CS_MODE_32)
funcs = json.load(open(r"build\functions.json"))
rep = json.load(open(r"build\match_report.json"))
matched = {int(r["orig"], 16) for r in rep if r.get("status") == "MATCH"}
sizes = {f["ea"]: f["size"] for f in funcs}

SEH = bytes.fromhex("558bec6aff")
FIELD0 = bytes.fromhex("8b45f0c70000000000")

cands = [0x487E60,0x4724A0,0x4728E0,0x435BF0,0x4727B0,0x472CD0,0x43CB90,0x448FC0,
         0x479700,0x449750,0x4721C0,0x43CE10,0x472A10,0x449230,0x4490A0,0x449370]

def argtype(mnem, ops):
    m = re.match(r"(e?[abcd]x|[abcd][lhx]), (byte|word|dword) ptr \[ebp \+ (0x[0-9a-f]+|\d+)\]", ops)
    if not m:
        return None
    reg, sz, disp = m.group(1), m.group(2), int(m.group(3), 0)
    t = {"byte": "unsigned char", "word": "unsigned short", "dword": "int"}[sz]
    return disp, t

out = []
ann = []
for ea in cands:
    size = sizes[ea]
    data, ro = orig_func(pe, ea, size)
    nn = normalize(data, ro, ea, size)
    ins = list(md.disasm(nn, ea))
    f0 = None
    for i, x in enumerate(ins):
        if x.bytes.hex() == "c70000000000" and i > 0 and ins[i-1].bytes.hex() == "8b45f0":
            f0 = i
            break
    if f0 is None:
        print("skip no field0", hex(ea)); continue
    args = {}
    ncall = 0
    for x in ins[f0+1:]:
        if x.mnemonic == "call":
            break
        if x.mnemonic == "mov":
            at = argtype(x.mnemonic, x.op_str)
            if at:
                args[at[0]] = at[1]
    ordered = [args[d] for d in sorted(args)]
    eaS = "%X" % ea
    params = ", ".join("%s a%d" % (t, i+1) for i, t in enumerate(ordered))
    argnames = ", ".join("a%d" % (i+1) for i in range(len(ordered)))
    hsig = ", ".join(ordered)
    out.append("struct Base%s { Base%s(); ~Base%s(); };" % (eaS, eaS, eaS))
    out.append("struct S%s : Base%s { int field0; void h(%s); S%s(%s); };" % (eaS, eaS, hsig, eaS, params))
    out.append("S%s::S%s(%s) : Base%s() { field0 = 0; h(%s); }" % (eaS, eaS, params, eaS, argnames))

open(r"build\t130.cpp", "w").write("\n".join(out) + "\n")
print("generated", len(out) // 3, "ctors")
