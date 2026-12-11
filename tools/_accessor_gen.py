import pefile, json, sys, os
sys.path.insert(0, os.path.dirname(__file__))
from match import orig_func, normalize
from capstone import *

pe = pefile.PE(r"orig\KM_TPR.exe")
md = Cs(CS_ARCH_X86, CS_MODE_32); md.detail = True
funcs = json.load(open(r"build\functions.json"))

def kind(d):
    if len(d) == 5 and d[0:1] == b"\xe9": return "thunk5"
    if len(d) == 6 and d[0:2] == b"\xff\x25": return "imp6"
    if len(d) < 7: return "stub"
    return "real"

def classify(insns):
    n = len(insns)
    if n < 2:
        return None
    def mn(i): return insns[i].mnemonic
    def isreg(i, k, name):
        o = insns[i].operands[k]
        return o.type == CS_OP_REG and insns[i].reg_name(o.reg) == name
    def mem(i, k):
        o = insns[i].operands[k]
        if o.type != CS_OP_MEM: return None
        return (insns[i].reg_name(o.mem.base), o.mem.disp, o.size)
    def imm(i, k):
        o = insns[i].operands[k]
        return o.imm if o.type == CS_OP_IMM else None
    if not (mn(0) == "mov" and isreg(0, 0, "eax") and mem(0, 1) == ("ebp", -4, 4)):
        # alternate first-insn: mov ecx,[ebp-4] (call-then-set shape)
        if not (mn(0) == "mov" and isreg(0, 0, "ecx") and mem(0, 1) == ("ebp", -4, 4)):
            return None
        # CALLSET_BYTE_A: mov ecx,[ebp-4]; call; mov eax,[ebp-4]; mov cl,[ebp+8]; mov [eax+off],cl
        if n == 5 and mn(1) == "call" and mn(2) == "mov" and isreg(2, 0, "eax") and mem(2, 1) == ("ebp", -4, 4) \
           and mn(3) == "mov" and isreg(3, 0, "cl") and mem(3, 1) == ("ebp", 8, 1) \
           and mn(4) == "mov":
            m4 = mem(4, 0)
            if m4 and m4[0] == "eax" and m4[2] == 1 and isreg(4, 1, "cl"):
                return ("CALLSET_BYTE_A", m4[1], None, 4)
        # pure member-call sequence: (mov ecx,[ebp-4]; call)+
        if n % 2 == 0:
            okk = True
            for k in range(0, n, 2):
                if not (mn(k) == "mov" and isreg(k, 0, "ecx") and mem(k, 1) == ("ebp", -4, 4) and mn(k + 1) == "call"):
                    okk = False
                    break
            if okk:
                return ("CALL_SEQ", n // 2, None, 0)
        if n >= 3 and n % 2 == 1 and mn(n - 1) == "mov" and isreg(n - 1, 0, "eax") and mem(n - 1, 1) == ("ebp", -4, 4):
            okk = True
            for k in range(0, n - 1, 2):
                if not (mn(k) == "mov" and isreg(k, 0, "ecx") and mem(k, 1) == ("ebp", -4, 4) and mn(k + 1) == "call"):
                    okk = False
                    break
            if okk:
                return ("CALL_SEQ_RET", (n - 1) // 2, None, 0)
        return None
    if n == 2 and mn(1) == "mov":
        m1 = mem(1, 1)
        if isreg(1, 0, "eax") and m1 and m1[0] == "eax" and m1[2] == 4:
            return ("GET_DWORD", m1[1], None, 0)
        if isreg(1, 0, "ax") and m1 and m1[0] == "eax" and m1[2] == 2:
            return ("GET_WORD", m1[1], None, 0)
        if isreg(1, 0, "al") and m1 and m1[0] == "eax" and m1[2] == 1:
            return ("GET_BYTE", m1[1], None, 0)
        m0 = mem(1, 0)
        if m0 and m0[0] == "eax" and imm(1, 1) is not None:
            if m0[2] == 1: return ("SET_BYTE_C", m0[1], imm(1, 1), 0)
            if m0[2] == 2: return ("SET_WORD_C", m0[1], imm(1, 1), 0)
            if m0[2] == 4: return ("SET_DWORD_C", m0[1], imm(1, 1), 0)
    if n == 2 and mn(1) == "add" and isreg(1, 0, "eax") and imm(1, 1) is not None:
        return ("ADDR", imm(1, 1), None, 0)
    if n == 3 and mn(1) == "mov" and mn(2) == "mov":
        m0 = mem(2, 0)
        if m0 and m0[0] == "eax":
            if isreg(1, 0, "ecx") and mem(1, 1) == ("ebp", 8, 4) and m0[2] == 4 and isreg(2, 1, "ecx"):
                return ("SET_DWORD_A", m0[1], None, 4)
            if isreg(1, 0, "cl") and mem(1, 1) == ("ebp", 8, 1) and m0[2] == 1 and isreg(2, 1, "cl"):
                return ("SET_BYTE_A", m0[1], None, 4)
            if isreg(1, 0, "cx") and mem(1, 1) == ("ebp", 8, 2) and m0[2] == 2 and isreg(2, 1, "cx"):
                return ("SET_WORD_A", m0[1], None, 4)
    if n == 6 and mn(1) == "xor" and isreg(1, 0, "ecx") and isreg(1, 1, "ecx") \
       and mn(2) == "mov" and mn(3) == "xor" and isreg(3, 0, "eax") and isreg(3, 1, "eax") \
       and mn(4) == "cmp" and isreg(4, 0, "ecx") and imm(4, 1) is not None \
       and mn(5) == "setne" and isreg(5, 0, "al"):
        m2 = mem(2, 1)
        if isreg(2, 0, "cl") and m2 and m2[0] == "eax" and m2[2] == 1:
            return ("NE_BYTE", m2[1], imm(4, 1), 0)
        if isreg(2, 0, "cx") and m2 and m2[0] == "eax" and m2[2] == 2:
            return ("NE_WORD", m2[1], imm(4, 1), 0)
    # set const then call g: n=4
    if n == 4 and mn(1) == "mov" and mn(2) == "mov" and mn(3) == "call":
        m1 = mem(1, 0)
        if m1 and m1[0] == "eax" and m1[2] == 4 and imm(1, 1) is not None \
           and isreg(2, 0, "ecx") and mem(2, 1) == ("ebp", -4, 4):
            return ("SETCALL_DWORD_C", m1[1], imm(1, 1), 0)
    # set arg then call g: n=5
    if n == 5 and mn(1) == "mov" and mn(2) == "mov" and mn(3) == "mov" and mn(4) == "call":
        if isreg(1, 0, "ecx") and mem(1, 1) == ("ebp", 8, 4) \
           and mem(2, 0) and mem(2, 0)[0] == "eax" and mem(2, 0)[2] == 4 and isreg(2, 1, "ecx") \
           and isreg(3, 0, "ecx") and mem(3, 1) == ("ebp", -4, 4):
            return ("SETCALL_DWORD_A", mem(2, 0)[1], None, 4)
    # field value passed to call g
    if n == 5 and mn(1) == "mov" and mn(2) == "push" and mn(3) == "mov" and mn(4) == "call":
        m1 = mem(1, 1)
        if m1 and m1[0] == "eax" and m1[2] == 4 and isreg(1, 0, "ecx") \
           and isreg(2, 0, "ecx") and isreg(3, 0, "ecx") and mem(3, 1) == ("ebp", -4, 4):
            return ("FIELD_CALL", m1[1], None, 0)
    # compare-set-call: n=9
    if n == 9 and mn(1) == "mov" and mn(2) == "cmp" and mn(3) in ("je", "jne") \
       and mn(4) == "mov" and mn(5) == "mov" and mn(6) == "mov" and mn(7) == "mov" and mn(8) == "call":
        m1 = mem(1, 1); m4 = mem(4, 1); m6 = mem(6, 0)
        if m1 and m1[0] == "eax" and m1[2] == 4 and isreg(1, 0, "ecx") \
           and isreg(2, 0, "ecx") and mem(2, 1) == ("ebp", 8, 4) and mn(3) == "je" \
           and isreg(4, 0, "edx") and mem(4, 1) == ("ebp", -4, 4) \
           and isreg(5, 0, "eax") and mem(5, 1) == ("ebp", 8, 4) \
           and m6 and m6[0] == "edx" and m6[2] == 4 and isreg(6, 1, "eax") \
           and isreg(7, 0, "ecx") and mem(7, 1) == ("ebp", -4, 4):
            return ("SETIFCALL_DWORD_A", m1[1], None, 4)
    return None

def fwd_spec(insns, epi):
    n = len(insns)
    def mn(i): return insns[i].mnemonic
    def isreg(i, k, name):
        o = insns[i].operands[k]
        return o.type == CS_OP_REG and insns[i].reg_name(o.reg) == name
    def mem(i, k):
        o = insns[i].operands[k]
        if o.type != CS_OP_MEM: return None
        return (insns[i].reg_name(o.mem.base), o.mem.disp, o.size)
    idx = 0
    pushes = []
    while idx + 1 < n and mn(idx) == "mov" and mn(idx + 1) == "push":
        o0 = insns[idx].operands[0]
        if o0.type != CS_OP_REG:
            return None
        src = mem(idx, 1)
        if not src or src[0] != "ebp" or src[1] < 8:
            return None
        pop = insns[idx + 1].operands[0]
        if pop.type != CS_OP_REG:
            return None
        pushes.append((src[1], src[2]))
        idx += 2
    if not pushes or idx + 1 >= n:
        return None
    if not (mn(idx) == "mov" and isreg(idx, 0, "ecx") and mem(idx, 1) == ("ebp", -4, 4)):
        return None
    idx += 1
    if mn(idx) != "call":
        return None
    idx += 1
    rt = False
    if idx < n and mn(idx) == "mov" and isreg(idx, 0, "eax") and mem(idx, 1) == ("ebp", -4, 4):
        rt = True
        idx += 1
    if idx != n:
        return None
    if not epi.startswith(b"\x8b\xe5\x5d"):
        return None
    if len(epi) == 4:
        ret = 0
    elif len(epi) == 6 and epi[3] == 0xC2:
        ret = int.from_bytes(epi[4:6], "little")
    else:
        return None
    if ret == 0 or ret % 4:
        return None
    nparams = ret // 4
    params = {}
    for disp, size in pushes:
        pi = (disp - 8) // 4
        if pi < 0 or pi >= nparams or (disp - 8) % 4:
            return None
        params[pi] = size
    order = [(disp - 8) // 4 for disp, size in reversed(pushes)]
    return {"kind": "FWD_CALL", "nparams": nparams, "params": params, "order": order,
            "ret_this": rt, "ret": ret}


TYPE = {
    "GET_DWORD": "int", "GET_WORD": "unsigned short", "GET_BYTE": "char",
    "SET_BYTE_C": "char", "SET_WORD_C": "unsigned short", "SET_DWORD_C": "int",
    "SET_BYTE_A": "char", "SET_WORD_A": "unsigned short", "SET_DWORD_A": "int",
    "NE_BYTE": "unsigned char", "NE_WORD": "unsigned short", "ADDR": "char", "CALL_SEQ": "int", "CALL_SEQ_RET": "int",
    "SETCALL_DWORD_C": "int", "SETCALL_DWORD_A": "int", "SETIFCALL_DWORD_A": "int",
    "CALLSET_BYTE_A": "char", "FIELD_CALL": "int", "FWD_CALL": "int",
}

specs = []
for f in funcs:
    ea, size = f["ea"], f["size"]
    data, ro = orig_func(pe, ea, size)
    if kind(data) != "real":
        continue
    nn = normalize(data, ro, ea, size)
    if not nn.startswith(b"\x55\x8b\xec\x51\x89\x4d\xfc"):
        continue
    i = nn.find(b"\x8b\xe5\x5d")
    if i < 0:
        continue
    body = nn[7:i]
    epi = nn[i:]
    insns = list(md.disasm(body, 0))
    if not insns or sum(len(x.bytes) for x in insns) != len(body):
        continue
    fw = fwd_spec(insns, epi)
    if fw is not None:
        fw["ea"] = ea
        specs.append(fw)
        continue
    c = classify(insns)
    if c is None:
        continue
    k, off, immv, ret = c
    if ret == 0 and epi != b"\x8b\xe5\x5d\xc3":
        continue
    if ret == 4 and epi != b"\x8b\xe5\x5d\xc2\x04\x00":
        continue
    specs.append({"ea": ea, "kind": k, "off": off, "imm": immv, "ret": ret})

print("recognized simple accessors:", len(specs))
from collections import Counter
print(Counter(s["kind"] for s in specs))

lines = []
for idx, s in enumerate(specs):
    k = s["kind"]
    if k == "FWD_CALL":
        npar = s["nparams"]; params = s["params"]; order = s["order"]; rt = s["ret_this"]
        typ = {1: "char", 2: "short", 4: "int"}
        types = [typ.get(params.get(i, 4), "int") for i in range(npar)]
        fsig = ", ".join("%s a%d" % (types[i], i) for i in range(npar))
        gsig = ", ".join(types[order[j]] for j in range(len(order)))
        callargs = ", ".join("a%d" % order[j] for j in range(len(order)))
        rett = ("S%d*" % idx) if rt else "void"
        lines.append("struct S%d { void g(%s); %s f(%s); };" % (idx, gsig, rett, fsig))
        lines.append("%s S%d::f(%s) { g(%s);%s }" % (rett, idx, fsig, callargs, " return this;" if rt else ""))
        continue
    T = TYPE[s["kind"]]
    off = s["off"]
    pad = "" if off == 0 else "char p[%d];" % off
    g = "void g(int); " if k == "FIELD_CALL" else ("void g(); " if k.startswith(("SETCALL", "SETIFCALL", "CALLSET")) else "")
    if k == "ADDR":
        lines.append("struct S%d { char* f(); };" % idx)
        if off == 0:
            lines.append("char* S%d::f() { return (char*)this; }" % idx)
        else:
            lines.append("char* S%d::f() { return (char*)this + %d; }" % (idx, off))
        continue
    if k in ("CALL_SEQ", "CALL_SEQ_RET"):
        pv = off
        gs = " ".join("void g%d();" % (j + 1) for j in range(pv))
        calls = " ".join("g%d();" % (j + 1) for j in range(pv))
        if k == "CALL_SEQ":
            lines.append("struct S%d { %s void f(); };" % (idx, gs))
            lines.append("void S%d::f() { %s }" % (idx, calls))
        else:
            lines.append("struct S%d { %s S%d* f(); };" % (idx, gs, idx))
            lines.append("S%d* S%d::f() { %s return this; }" % (idx, idx, calls))
        continue
    if k == "GET_DWORD": decl = "int f();"; body = "int S%d::f() { return v; }" % idx
    elif k == "GET_WORD": decl = "unsigned short f();"; body = "unsigned short S%d::f() { return v; }" % idx
    elif k == "GET_BYTE": decl = "char f();"; body = "char S%d::f() { return v; }" % idx
    elif k == "SET_BYTE_C": decl = "void f();"; body = "void S%d::f() { v = (char)0x%X; }" % (idx, s["imm"] & 0xFF)
    elif k == "SET_WORD_C": decl = "void f();"; body = "void S%d::f() { v = (unsigned short)0x%X; }" % (idx, s["imm"] & 0xFFFF)
    elif k == "SET_DWORD_C": decl = "void f();"; body = "void S%d::f() { v = (int)0x%X; }" % (idx, s["imm"] & 0xFFFFFFFF)
    elif k == "SET_BYTE_A": decl = "void f(char a);"; body = "void S%d::f(char a) { v = a; }" % idx
    elif k == "SET_WORD_A": decl = "void f(unsigned short a);"; body = "void S%d::f(unsigned short a) { v = a; }" % idx
    elif k == "SET_DWORD_A": decl = "void f(int a);"; body = "void S%d::f(int a) { v = a; }" % idx
    elif k == "NE_BYTE": decl = "bool f();"; body = "bool S%d::f() { return v != (unsigned char)0x%X; }" % (idx, s["imm"] & 0xFF)
    elif k == "NE_WORD": decl = "bool f();"; body = "bool S%d::f() { return v != (unsigned short)0x%X; }" % (idx, s["imm"] & 0xFFFF)
    elif k == "SETCALL_DWORD_C": decl = "void f();"; body = "void S%d::f() { v = (int)0x%X; g(); }" % (idx, s["imm"] & 0xFFFFFFFF)
    elif k == "SETCALL_DWORD_A": decl = "void f(int a);"; body = "void S%d::f(int a) { v = a; g(); }" % idx
    elif k == "SETIFCALL_DWORD_A": decl = "void f(int a);"; body = "void S%d::f(int a) { if (v != a) { v = a; g(); } }" % idx
    elif k == "CALLSET_BYTE_A": decl = "void f(char a);"; body = "void S%d::f(char a) { g(); v = a; }" % idx
    elif k == "FIELD_CALL": decl = "void f();"; body = "void S%d::f() { g(v); }" % idx
    lines.append("struct S%d { %s%s v; %s%s };" % (idx, pad, T, g, decl))
    lines.append(body)
open(r"src\accessors_auto.cpp", "w").write("// auto-generated accessors\n" + "\n".join(lines) + "\n")
json.dump(specs, open(r"build\accessor_specs.json", "w"), indent=0)
print("wrote src/accessors_auto.cpp with", len(specs), "functions")
