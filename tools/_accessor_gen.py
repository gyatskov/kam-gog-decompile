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
       and mn(5) in ("setne", "sete", "setl", "setg", "setle", "setge", "setb", "seta", "setbe", "setae") \
       and isreg(5, 0, "al"):
        cc = mn(5)
        m2 = mem(2, 1)
        if isreg(2, 0, "cl") and m2 and m2[0] == "eax" and m2[2] == 1:
            if cc == "setne":
                return ("NE_BYTE", m2[1], imm(4, 1), 0)
            return ("CMP_%s_BYTE" % cc.upper(), m2[1], imm(4, 1), 0)
        if isreg(2, 0, "cx") and m2 and m2[0] == "eax" and m2[2] == 2:
            if cc == "setne":
                return ("NE_WORD", m2[1], imm(4, 1), 0)
            return ("CMP_%s_WORD" % cc.upper(), m2[1], imm(4, 1), 0)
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

def classify2(insns):
    n = len(insns)
    def mn(i): return insns[i].mnemonic
    def isreg(i, k, name):
        o = insns[i].operands[k]
        return o.type == CS_OP_REG and insns[i].reg_name(o.reg) == name
    def regn(i, k):
        o = insns[i].operands[k]
        return insns[i].reg_name(o.reg) if o.type == CS_OP_REG else None
    def mem3(i, k):
        o = insns[i].operands[k]
        if o.type != CS_OP_MEM: return None
        return (insns[i].reg_name(o.mem.base), o.mem.disp, o.size)
    def imm(i, k):
        o = insns[i].operands[k]
        return o.imm if o.type == CS_OP_IMM else None
    if n == 1 and mn(0) == "mov" and isreg(0, 0, "eax") and imm(0, 1) is not None:
        return {"kind": "RET_CONST", "imm": imm(0, 1)}
    if n == 2 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) in ("add", "sub") and isreg(1, 0, "eax") and imm(1, 1) is not None:
        return {"kind": "RET_ARG_ARITH", "op": mn(1), "imm": imm(1, 1)}
    # zero-extended getter (+ optional and mask)
    if n in (4, 5) and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "xor" and isreg(1, 0, "ecx") and isreg(1, 1, "ecx") \
       and mn(2) == "mov" and mn(3) == "mov" and isreg(3, 0, "eax") and isreg(3, 1, "ecx"):
        m2 = mem3(2, 1)
        if isreg(2, 0, "cl") and m2 and m2[0] == "eax" and m2[2] == 1:
            if n == 4:
                return {"kind": "GET_INT", "off": m2[1], "sz": 1, "mask": None}
            if mn(4) == "and" and isreg(4, 0, "eax") and imm(4, 1) is not None:
                return {"kind": "GET_INT", "off": m2[1], "sz": 1, "mask": imm(4, 1)}
        if isreg(2, 0, "cx") and m2 and m2[0] == "eax" and m2[2] == 2:
            if n == 4:
                return {"kind": "GET_INT", "off": m2[1], "sz": 2, "mask": None}
            if mn(4) == "and" and isreg(4, 0, "eax") and imm(4, 1) is not None:
                return {"kind": "GET_INT", "off": m2[1], "sz": 2, "mask": imm(4, 1)}
    # inline array getter: mov idx,[ebp+8]; [and idx,mask]; mov ecx,[ebp-4]; mov d,[ecx+idx*s+off]
    a = None
    if n in (3, 4) and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4):
        j, mask = 1, None
        if j < n and mn(j) == "and" and isreg(j, 0, "eax") and imm(j, 1) is not None:
            mask = imm(j, 1); j += 1
        if j + 1 == n - 1 and mn(j) == "mov" and isreg(j, 0, "ecx") and mem3(j, 1) == ("ebp", -4, 4) \
           and mn(j + 1) == "mov" and regn(j + 1, 0) in ("eax", "ax", "al"):
            mo = insns[j + 1].operands[1]
            if mo.type == CS_OP_MEM and insns[j + 1].reg_name(mo.mem.base) == "ecx" \
               and insns[j + 1].reg_name(mo.mem.index) == "eax" and mo.mem.scale in (1, 2, 4) and mo.size == mo.mem.scale:
                a = (mo.mem.disp, mo.mem.scale, mo.size, mask)
    if a is not None:
        return {"kind": "ARR_GET_INLINE", "off": a[0], "scale": a[1], "esz": a[2], "mask": a[3]}
    # pointer-array getter: mov eax,[ebp-4]; mov B,[eax+offp]; mov I,[ebp+8]; [and I,m]; mov d,[B+I*s]
    if n in (4, 5) and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4):
        m1 = mem3(1, 1)
        if mn(1) == "mov" and m1 and m1[0] == "eax" and m1[2] == 4:
            b = regn(1, 0)
            if mn(2) == "mov" and mem3(2, 1) == ("ebp", 8, 4):
                ireg = regn(2, 0)
                j, mask = 3, None
                if j < n - 1 and mn(j) == "and" and isreg(j, 0, ireg) and imm(j, 1) is not None:
                    mask = imm(j, 1); j += 1
                if j == n - 1 and mn(j) == "mov" and b and ireg and regn(j, 0) in ("eax", "ax", "al"):
                    mo = insns[j].operands[1]
                    if mo.type == CS_OP_MEM and insns[j].reg_name(mo.mem.base) == b \
                       and insns[j].reg_name(mo.mem.index) == ireg and mo.mem.scale in (1, 2, 4) \
                       and mo.mem.disp == 0 and mo.size == mo.mem.scale:
                        return {"kind": "ARR_GET_PTR", "off": m1[1], "scale": mo.mem.scale, "esz": mo.size, "mask": mask}
    # indexed array setter: mov idx,[ebp+8]; [and idx,m]; mov ecx,[ebp-4]; mov V,[ebp+0xc]; mov [ecx+idx*s+off],V
    if n in (4, 5) and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4):
        j, mask = 1, None
        if j < n and mn(j) == "and" and isreg(j, 0, "eax") and imm(j, 1) is not None:
            mask = imm(j, 1); j += 1
        if j + 3 == n and mn(j) == "mov" and isreg(j, 0, "ecx") and mem3(j, 1) == ("ebp", -4, 4) \
           and mn(j + 1) == "mov" and mem3(j + 1, 1) and mem3(j + 1, 1)[0] == "ebp" and mem3(j + 1, 1)[1] == 0xc \
           and mn(j + 2) == "mov":
            V = regn(j + 1, 0); vsz = mem3(j + 1, 1)[2]
            o = insns[j + 2].operands[0]
            if V and o.type == CS_OP_MEM and insns[j + 2].reg_name(o.mem.base) == "ecx" \
               and insns[j + 2].reg_name(o.mem.index) == "eax" and o.mem.scale in (1, 2, 4) \
               and o.size == o.mem.scale and regn(j + 2, 1) == V:
                return {"kind": "ARR_SET", "off": o.mem.disp, "esz": o.size, "vsz": vsz, "mask": mask}
    # bitfield or/and assign: v op= a
    if n in (8, 9) and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) is not None:
        j = 2; neg = False
        if j < n and mn(j) == "not" and isreg(j, 0, "eax"):
            neg = True; j += 1
        if j + 6 == n and mn(j) == "mov" and isreg(j, 0, "ecx") and mem3(j, 1) == ("ebp", -4, 4) \
           and mn(j + 1) == "xor" and isreg(j + 1, 0, "edx") and isreg(j + 1, 1, "edx") \
           and mn(j + 2) == "mov" and regn(j + 2, 0) in ("dl", "dx") and mem3(j + 2, 1) and mem3(j + 2, 1)[0] == "ecx" \
           and mn(j + 3) in ("or", "and") and isreg(j + 3, 0, "edx") and isreg(j + 3, 1, "eax") \
           and mn(j + 4) == "mov" and isreg(j + 4, 0, "eax") and mem3(j + 4, 1) == ("ebp", -4, 4) \
           and mn(j + 5) == "mov":
            m = mem3(j + 2, 1); off = m[1]; sz = m[2]
            o = insns[j + 5].operands[0]
            if o.type == CS_OP_MEM and insns[j + 5].reg_name(o.mem.base) == "eax" \
               and o.mem.disp == off and o.size == sz and regn(j + 5, 1) == regn(j + 2, 0):
                kind = "OR_FIELD" if mn(j + 3) == "or" else ("ANDNOT_FIELD" if neg else "AND_FIELD")
                return {"kind": kind, "off": off, "sz": sz}
    # word field inc/dec: mov eax,[ebp-4]; mov cx,[eax+off]; add/sub cx,1; mov edx,[ebp-4]; mov [edx+off],cx
    if n == 5 and mn(1) == "mov" and isreg(1, 0, "cx") and mem3(1, 1) and mem3(1, 1)[0] == "eax" and mem3(1, 1)[2] == 2 \
       and mn(2) in ("add", "sub") and isreg(2, 0, "cx") and imm(2, 1) == 1 \
       and mn(3) == "mov" and isreg(3, 0, "edx") and mem3(3, 1) == ("ebp", -4, 4) and mn(4) == "mov":
        m1 = mem3(1, 1)
        o = insns[4].operands[0]
        if o.type == CS_OP_MEM and insns[4].reg_name(o.mem.base) == "edx" and o.mem.disp == m1[1] \
           and o.size == 2 and isreg(4, 1, "cx"):
            return {"kind": "INC_WORD" if mn(2) == "add" else "DEC_WORD", "off": m1[1]}
    # array element address: mov i,[ebp+8]; and i,m; imul i,i,stride; mov ecx,[ebp-4]; (lea eax,[ecx+i+off] | add eax,ecx)
    if n == 5 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) is not None \
       and mn(2) == "imul" and isreg(2, 0, "eax") and isreg(2, 1, "eax") and imm(2, 2) is not None \
       and mn(3) == "mov" and isreg(3, 0, "ecx") and mem3(3, 1) == ("ebp", -4, 4) \
       and mn(4) in ("lea", "add") and isreg(4, 0, "eax"):
        if mn(4) == "add":
            if isreg(4, 1, "ecx"):
                return {"kind": "ARR_ADDR", "off": 0, "stride": imm(2, 2), "mask": imm(1, 1)}
        else:
            mo = insns[4].operands[1]
            if mo.type == CS_OP_MEM and insns[4].reg_name(mo.mem.base) == "ecx" \
               and insns[4].reg_name(mo.mem.index) == "eax" and mo.mem.scale == 1:
                return {"kind": "ARR_ADDR", "off": mo.mem.disp, "stride": imm(2, 2), "mask": imm(1, 1)}
    # 2D int array getter
    if n == 7 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) is not None \
       and mn(2) == "mov" and isreg(2, 0, "ecx") and mem3(2, 1) == ("ebp", -4, 4) \
       and mn(3) == "lea" and isreg(3, 0, "edx") \
       and mn(4) == "mov" and isreg(4, 0, "eax") and mem3(4, 1) == ("ebp", 0xc, 4) \
       and mn(5) == "and" and isreg(5, 0, "eax") and imm(5, 1) is not None \
       and mn(6) == "mov" and isreg(6, 0, "eax"):
        lo = insns[3].operands[1]
        ro = insns[6].operands[1]
        if lo.type == CS_OP_MEM and insns[3].reg_name(lo.mem.base) == "ecx" \
           and insns[3].reg_name(lo.mem.index) == "eax" and lo.mem.scale in (4, 8) \
           and ro.type == CS_OP_MEM and insns[6].reg_name(ro.mem.base) == "edx" \
           and insns[6].reg_name(ro.mem.index) == "eax" and ro.mem.scale == 4:
            return {"kind": "ARR_2D", "off": lo.mem.disp, "rs": lo.mem.scale,
                    "mask": imm(1, 1), "mask2": imm(5, 1)}
    # int f(int a){ return a (op) v*K; }
    if n == 5 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "mov" and isreg(1, 0, "ecx") and mem3(1, 1) and mem3(1, 1)[0] == "eax" and mem3(1, 1)[2] == 4 \
       and mn(2) == "imul" and isreg(2, 0, "ecx") and isreg(2, 1, "ecx") and imm(2, 2) is not None \
       and mn(3) == "mov" and isreg(3, 0, "eax") and mem3(3, 1) == ("ebp", 8, 4) \
       and mn(4) in ("add", "sub") and isreg(4, 0, "eax") and isreg(4, 1, "ecx"):
        return {"kind": "FIELD_ARG", "off": mem3(1, 1)[1], "k": imm(2, 2), "op": mn(4)}
    # sequence of field := param: (mov R,[ebp-4]; mov V,[ebp+D]; mov [R+off],V)+
    if n >= 6 and n % 3 == 0:
        sets = []
        ok = True
        for k in range(0, n, 3):
            if not (mn(k) == "mov" and regn(k, 0) in ("eax", "ecx", "edx") and mem3(k, 1) == ("ebp", -4, 4)):
                ok = False; break
            R = regn(k, 0)
            if mn(k + 1) != "mov" or not mem3(k + 1, 1) or mem3(k + 1, 1)[0] != "ebp":
                ok = False; break
            D, asz = mem3(k + 1, 1)[1], mem3(k + 1, 1)[2]
            V = regn(k + 1, 0)
            if mn(k + 2) != "mov":
                ok = False; break
            o = insns[k + 2].operands[0]
            if o.type != CS_OP_MEM or insns[k + 2].reg_name(o.mem.base) != R or o.mem.index \
               or o.size != asz or regn(k + 2, 1) != V:
                ok = False; break
            sets.append({"off": o.mem.disp, "sz": o.size, "disp": D})
        if ok and len(sets) >= 2:
            good = True
            for st in sets:
                if st["sz"] != 4 or st["disp"] < 8 or (st["disp"] - 8) % 4:
                    good = False; break
                st["pi"] = (st["disp"] - 8) // 4
            if good:
                return {"kind": "ARG_FIELD_SEQ", "sets": sets,
                        "nargs": max(x["pi"] for x in sets) + 1}
    # zero field then return this
    if n == 3 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "mov" and mem3(1, 0) and mem3(1, 0)[0] == "eax" and mem3(1, 0)[2] == 4 \
       and imm(1, 1) == 0 \
       and mn(2) == "mov" and isreg(2, 0, "eax") and mem3(2, 1) == ("ebp", -4, 4):
        return {"kind": "RET_THIS_ZERO", "off": mem3(1, 0)[1]}
    # global byte array indexed by signed char: g[a & 0x7f] & mask
    if n == 6 and mn(0) == "movsx" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 1) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) is not None \
       and mn(2) == "xor" and isreg(2, 0, "ecx") and isreg(2, 1, "ecx") \
       and mn(3) == "mov" and isreg(3, 0, "cl") and mem3(3, 1) \
       and mem3(3, 1)[0] == "eax" and mem3(3, 1)[1] == 0 and mem3(3, 1)[2] == 1 \
       and mn(4) == "mov" and isreg(4, 0, "eax") and isreg(4, 1, "ecx") \
       and mn(5) == "and" and isreg(5, 0, "eax") and imm(5, 1) is not None:
        return {"kind": "GLOBAL_IDX_MASK", "mask": imm(1, 1), "ret": imm(5, 1)}
    # array element & mask / >> shift (byte or word element)
    if n == 7 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) in (0xff, 0xffff) \
       and mn(2) == "mov" and isreg(2, 0, "ecx") and mem3(2, 1) == ("ebp", -4, 4) \
       and mn(3) == "xor" and isreg(3, 0, "edx") and isreg(3, 1, "edx") \
       and mn(4) == "mov" and regn(4, 0) in ("dl", "dx") and mem3(4, 1) \
       and mem3(4, 1)[0] == "ecx" \
       and mn(5) == "mov" and isreg(5, 0, "eax") and isreg(5, 1, "edx"):
        mo = insns[4].operands[1]
        if mo.type == CS_OP_MEM and insns[4].reg_name(mo.mem.index) == "eax" \
           and mo.mem.scale == mo.size and mo.size in (1, 2) \
           and mn(6) in ("and", "sar") and isreg(6, 0, "eax") and imm(6, 1) is not None:
            return {"kind": "ARR_GET_MASK" if mn(6) == "and" else "ARR_GET_SAR",
                    "off": mo.mem.disp, "sz": mo.size, "val": imm(6, 1)}
    # bit test on byte field: v & (1 << b)
    if n == 9 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "xor" and isreg(1, 0, "ecx") and isreg(1, 1, "ecx") \
       and mn(2) == "mov" and isreg(2, 0, "cl") and mem3(2, 1) and mem3(2, 1)[0] == "eax" \
       and mem3(2, 1)[2] == 1 \
       and mn(3) == "mov" and isreg(3, 0, "eax") and isreg(3, 1, "ecx") \
       and mn(4) == "mov" and isreg(4, 0, "ecx") and mem3(4, 1) == ("ebp", 8, 4) \
       and mn(5) == "and" and isreg(5, 0, "ecx") and imm(5, 1) == 0xff \
       and mn(6) == "mov" and isreg(6, 0, "edx") and imm(6, 1) == 1 \
       and mn(7) == "shl" and isreg(7, 0, "edx") and isreg(7, 1, "cl") \
       and mn(8) == "and" and isreg(8, 0, "eax") and isreg(8, 1, "edx"):
        return {"kind": "FIELD_BITTEST", "off": mem3(2, 1)[1]}
    # bit test on byte array: a[i] & (1 << b)
    if n == 11 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) == 0xff \
       and mn(2) == "mov" and isreg(2, 0, "ecx") and mem3(2, 1) == ("ebp", -4, 4) \
       and mn(3) == "xor" and isreg(3, 0, "edx") and isreg(3, 1, "edx") \
       and mn(4) == "mov" and isreg(4, 0, "dl") and mem3(4, 1) and mem3(4, 1)[0] == "ecx" \
       and mn(5) == "mov" and isreg(5, 0, "eax") and isreg(5, 1, "edx") \
       and mn(6) == "mov" and isreg(6, 0, "ecx") and mem3(6, 1) == ("ebp", 0xc, 4) \
       and mn(7) == "and" and isreg(7, 0, "ecx") and imm(7, 1) == 0xff \
       and mn(8) == "mov" and isreg(8, 0, "edx") and imm(8, 1) == 1 \
       and mn(9) == "shl" and isreg(9, 0, "edx") and isreg(9, 1, "cl") \
       and mn(10) == "and" and isreg(10, 0, "eax") and isreg(10, 1, "edx"):
        mo = insns[4].operands[1]
        if mo.type == CS_OP_MEM and insns[4].reg_name(mo.mem.index) == "eax" \
           and mo.mem.scale == 1 and mo.size == 1:
            return {"kind": "ARR_BITTEST", "off": mo.mem.disp}
    # array element xor-assign: a[i] ^= K (word) / a[i] &= ~K (byte)
    if n == 10 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) in (0xff, 0xffff) \
       and mn(2) == "mov" and isreg(2, 0, "ecx") and mem3(2, 1) == ("ebp", -4, 4) \
       and mn(3) == "xor" and isreg(3, 0, "edx") and isreg(3, 1, "edx") \
       and mn(4) == "mov" and regn(4, 0) in ("dl", "dx") and mem3(4, 1) \
       and mem3(4, 1)[0] == "ecx" \
       and mn(5) in ("xor", "and") and isreg(5, 0, "edx") and imm(5, 1) is not None \
       and mn(6) == "mov" and isreg(6, 0, "eax") and mem3(6, 1) == ("ebp", 8, 4) \
       and mn(7) == "and" and isreg(7, 0, "eax") and imm(7, 1) in (0xff, 0xffff) \
       and mn(8) == "mov" and isreg(8, 0, "ecx") and mem3(8, 1) == ("ebp", -4, 4) \
       and mn(9) == "mov":
        mo = insns[4].operands[1]
        o = insns[9].operands[0]
        if mo.type == CS_OP_MEM and o.type == CS_OP_MEM \
           and insns[4].reg_name(mo.mem.index) == "eax" and mo.mem.scale == mo.size \
           and mo.size in (1, 2) and insns[9].reg_name(o.mem.base) == "ecx" \
           and insns[9].reg_name(o.mem.index) == "eax" and o.mem.scale == mo.mem.scale \
           and o.mem.disp == mo.mem.disp and o.size == mo.size \
           and regn(9, 1) == regn(4, 0):
            if mn(5) == "xor" and mo.size == 2:
                return {"kind": "ARR_XOR_ASSIGN", "off": mo.mem.disp,
                        "val": imm(5, 1) & 0xffff}
            if mn(5) == "and" and mo.size == 1:
                return {"kind": "ARR_AND_ASSIGN", "off": mo.mem.disp,
                        "val": (~imm(5, 1)) & 0xff}
    # 2D char array get/set at offset 0
    if n in (8, 9) and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) == 0xff \
       and mn(2) == "imul" and isreg(2, 0, "eax") and isreg(2, 1, "eax") and imm(2, 2) is not None \
       and mn(3) == "mov" and isreg(3, 0, "ecx") and mem3(3, 1) == ("ebp", -4, 4) \
       and mn(4) == "add" and isreg(4, 0, "ecx") and isreg(4, 1, "eax") \
       and mn(5) == "mov" and isreg(5, 0, "edx") and mem3(5, 1) == ("ebp", 0xc, 4) \
       and mn(6) == "and" and isreg(6, 0, "edx") and imm(6, 1) == 0xff:
        if n == 8 and mn(7) == "mov" and isreg(7, 0, "al") \
           and mem3(7, 1) and mem3(7, 1)[0] == "ecx" and mem3(7, 1)[1] == 0:
            return {"kind": "ARR_2D_CHAR", "stride": imm(2, 2)}
        if n == 9 and mn(7) == "mov" and isreg(7, 0, "al") and mem3(7, 1) == ("ebp", 0x10, 1) \
           and mn(8) == "mov" and mem3(8, 0) and mem3(8, 0)[0] == "ecx" \
           and mem3(8, 0)[1] == 0 and mem3(8, 0)[2] == 1 and isreg(8, 1, "al"):
            return {"kind": "ARR_2D_CHAR_SET", "stride": imm(2, 2)}
    # pointer field array element address / word load
    if n == 6 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) == 0xff \
       and mn(2) == "imul" and isreg(2, 0, "eax") and isreg(2, 1, "eax") and imm(2, 2) is not None \
       and mn(3) == "mov" and isreg(3, 0, "ecx") and mem3(3, 1) == ("ebp", -4, 4) \
       and mn(4) == "mov" and isreg(4, 0, "edx") and mem3(4, 1) and mem3(4, 1)[0] == "ecx" \
       and mem3(4, 1)[2] == 4:
        poff = mem3(4, 1)[1]
        if mn(5) == "lea" and isreg(5, 0, "eax"):
            mo = insns[5].operands[1]
            if mo.type == CS_OP_MEM and insns[5].reg_name(mo.mem.base) == "edx" \
               and insns[5].reg_name(mo.mem.index) == "eax" and mo.mem.scale == 1:
                return {"kind": "PTR_ARR_ADDR", "poff": poff, "stride": imm(2, 2),
                        "disp": mo.mem.disp}
        if mn(5) == "mov" and isreg(5, 0, "ax"):
            mo = insns[5].operands[1]
            if mo.type == CS_OP_MEM and insns[5].reg_name(mo.mem.base) == "edx" \
               and insns[5].reg_name(mo.mem.index) == "eax" and mo.mem.scale == 1 \
               and mo.size == 2:
                return {"kind": "PTR_ARR_WORD", "poff": poff, "stride": imm(2, 2),
                        "disp": mo.mem.disp}
    # rect init: l=x; r=x+w; t=y; b=y+h; return this
    if n == 14 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "mov" and isreg(1, 0, "ecx") and mem3(1, 1) == ("ebp", 8, 4) \
       and mn(2) == "mov" and mem3(2, 0) and mem3(2, 0)[0] == "eax" \
       and mem3(2, 0)[1] == 0 and mem3(2, 0)[2] == 4 and isreg(2, 1, "ecx") \
       and mn(3) == "mov" and isreg(3, 0, "edx") and mem3(3, 1) == ("ebp", 8, 4) \
       and mn(4) == "add" and isreg(4, 0, "edx") and mem3(4, 1) == ("ebp", 0x10, 4) \
       and mn(5) == "mov" and isreg(5, 0, "eax") and mem3(5, 1) == ("ebp", -4, 4) \
       and mn(6) == "mov" and mem3(6, 0) and mem3(6, 0)[0] == "eax" \
       and mem3(6, 0)[1] == 8 and mem3(6, 0)[2] == 4 and isreg(6, 1, "edx") \
       and mn(7) == "mov" and isreg(7, 0, "ecx") and mem3(7, 1) == ("ebp", -4, 4) \
       and mn(8) == "mov" and isreg(8, 0, "edx") and mem3(8, 1) == ("ebp", 0xc, 4) \
       and mn(9) == "mov" and mem3(9, 0) and mem3(9, 0)[0] == "ecx" \
       and mem3(9, 0)[1] == 4 and mem3(9, 0)[2] == 4 and isreg(9, 1, "edx") \
       and mn(10) == "mov" and isreg(10, 0, "eax") and mem3(10, 1) == ("ebp", 0xc, 4) \
       and mn(11) == "add" and isreg(11, 0, "eax") and mem3(11, 1) == ("ebp", 0x14, 4) \
       and mn(12) == "mov" and isreg(12, 0, "ecx") and mem3(12, 1) == ("ebp", -4, 4) \
       and mn(13) == "mov" and mem3(13, 0) and mem3(13, 0)[0] == "ecx" \
       and mem3(13, 0)[1] == 0xc and mem3(13, 0)[2] == 4 and isreg(13, 1, "eax"):
        return {"kind": "RECT_SET"}
    # (word << S) / K
    if n == 8 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "xor" and isreg(1, 0, "ecx") and isreg(1, 1, "ecx") \
       and mn(2) == "mov" and isreg(2, 0, "cx") and mem3(2, 1) and mem3(2, 1)[0] == "eax" \
       and mem3(2, 1)[2] == 2 \
       and mn(3) == "mov" and isreg(3, 0, "eax") and isreg(3, 1, "ecx") \
       and mn(4) == "shl" and isreg(4, 0, "eax") and imm(4, 1) is not None \
       and mn(5) == "cdq" \
       and mn(6) == "mov" and isreg(6, 0, "ecx") and imm(6, 1) is not None \
       and mn(7) == "idiv" and isreg(7, 0, "ecx"):
        return {"kind": "DIV_SHIFT", "off": mem3(2, 1)[1], "sh": imm(4, 1), "k": imm(6, 1)}
    # 2D byte array getter: a[j].b[i] & mask
    if n == 11 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 0xc, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) == 0xffff \
       and mn(2) == "imul" and isreg(2, 0, "eax") and isreg(2, 1, "eax") and imm(2, 2) is not None \
       and mn(3) == "mov" and isreg(3, 0, "ecx") and mem3(3, 1) == ("ebp", -4, 4) \
       and mn(4) == "lea" and isreg(4, 0, "edx") \
       and mn(5) == "mov" and isreg(5, 0, "eax") and mem3(5, 1) == ("ebp", 8, 4) \
       and mn(6) == "and" and isreg(6, 0, "eax") and imm(6, 1) == 0xffff \
       and mn(7) == "xor" and isreg(7, 0, "ecx") and isreg(7, 1, "ecx") \
       and mn(8) == "mov" and isreg(8, 0, "cl") and mem3(8, 1) and mem3(8, 1)[0] == "edx" \
       and mem3(8, 1)[2] == 1 \
       and mn(9) == "mov" and isreg(9, 0, "eax") and isreg(9, 1, "ecx") \
       and mn(10) == "and" and isreg(10, 0, "eax") and imm(10, 1) is not None:
        mo = insns[4].operands[1]
        if mo.type == CS_OP_MEM and insns[4].reg_name(mo.mem.base) == "ecx" \
           and insns[4].reg_name(mo.mem.index) == "eax" and mo.mem.scale == 1:
            return {"kind": "STR2D_GET", "stride": imm(2, 2), "off": mo.mem.disp,
                    "mask": imm(10, 1)}
    # global base pointer + byte field * stride
    if n == 6 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "xor" and isreg(1, 0, "ecx") and isreg(1, 1, "ecx") \
       and mn(2) == "mov" and isreg(2, 0, "cl") and mem3(2, 1) \
       and mem3(2, 1)[0] == "eax" and mem3(2, 1)[2] == 1 \
       and mn(3) == "mov" and isreg(3, 0, "eax") and isreg(3, 1, "ecx") \
       and mn(4) == "imul" and isreg(4, 0, "eax") and isreg(4, 1, "eax") and imm(4, 2) is not None \
       and mn(5) == "add" and isreg(5, 0, "eax") and imm(5, 1) == 0:
        return {"kind": "GLOBAL_PTR", "off": mem3(2, 1)[1], "stride": imm(4, 2)}
    # int field & global int array
    if n == 6 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) == 0xff \
       and mn(2) == "mov" and isreg(2, 0, "ecx") and mem3(2, 1) == ("ebp", -4, 4) \
       and mn(3) == "mov" and isreg(3, 0, "edx") and mem3(3, 1) \
       and mem3(3, 1)[0] == "ecx" and mem3(3, 1)[2] == 4 \
       and mn(4) == "and" and isreg(4, 0, "edx") \
       and mn(5) == "mov" and isreg(5, 0, "eax") and isreg(5, 1, "edx"):
        mo = insns[4].operands[1]
        if mo.type == CS_OP_MEM and not mo.mem.base \
           and insns[4].reg_name(mo.mem.index) == "eax" and mo.mem.scale == 4 \
           and mo.mem.disp == 0 and mo.size == 4:
            return {"kind": "GLOBAL_AND", "off": mem3(3, 1)[1]}
    # inline word/byte array getter returning int
    if n == 6 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) in (0xff, 0xffff) \
       and mn(2) == "mov" and isreg(2, 0, "ecx") and mem3(2, 1) == ("ebp", -4, 4) \
       and mn(3) == "xor" and isreg(3, 0, "edx") and isreg(3, 1, "edx") \
       and mn(4) == "mov" and regn(4, 0) in ("dl", "dx") and mem3(4, 1) \
       and mem3(4, 1)[0] == "ecx" \
       and mn(5) == "mov" and isreg(5, 0, "eax") and isreg(5, 1, "edx"):
        mo = insns[4].operands[1]
        if mo.type == CS_OP_MEM and insns[4].reg_name(mo.mem.index) == "eax" \
           and mo.mem.scale == mo.size and mo.size in (1, 2):
            return {"kind": "ARR_GET_INT", "off": mo.mem.disp, "sz": mo.size}
    # int member of struct array: this + i*stride -> [this+i*stride+off]
    if n == 5 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) == 0xff \
       and mn(2) == "imul" and isreg(2, 0, "eax") and isreg(2, 1, "eax") and imm(2, 2) is not None \
       and mn(3) == "mov" and isreg(3, 0, "ecx") and mem3(3, 1) == ("ebp", -4, 4) \
       and mn(4) == "mov" and isreg(4, 0, "eax"):
        mo = insns[4].operands[1]
        if mo.type == CS_OP_MEM and insns[4].reg_name(mo.mem.base) == "ecx" \
           and insns[4].reg_name(mo.mem.index) == "eax" and mo.mem.scale == 1 \
           and mo.size == 4:
            return {"kind": "ARR_INT_STRIDE", "off": mo.mem.disp, "stride": imm(2, 2)}
    # pointer-field struct-array getter: ((E*)p)[i].x[j]
    if n == 8 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) == 0xff \
       and mn(2) == "imul" and isreg(2, 0, "eax") and isreg(2, 1, "eax") and imm(2, 2) is not None \
       and mn(3) == "mov" and isreg(3, 0, "ecx") and mem3(3, 1) == ("ebp", -4, 4) \
       and mn(4) == "add" and isreg(4, 0, "eax") and mem3(4, 1) \
       and mem3(4, 1)[0] == "ecx" and mem3(4, 1)[2] == 4 \
       and mn(5) == "mov" and isreg(5, 0, "edx") and mem3(5, 1) == ("ebp", 0xc, 4) \
       and mn(6) == "and" and isreg(6, 0, "edx") and imm(6, 1) == 0xff \
       and mn(7) == "mov" and regn(7, 0) in ("ax", "al"):
        mo = insns[7].operands[1]
        if mo.type == CS_OP_MEM and insns[7].reg_name(mo.mem.base) == "eax" \
           and insns[7].reg_name(mo.mem.index) == "edx" and mo.mem.scale == mo.size \
           and mo.size in (1, 2):
            return {"kind": "PTR2D_GET", "poff": mem3(4, 1)[1], "stride": imm(2, 2),
                    "esz": mo.size, "disp": mo.mem.disp}
    # pointer-field struct-array byte getter with disp
    if n == 11 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) == 0xff \
       and mn(2) == "imul" and isreg(2, 0, "eax") and isreg(2, 1, "eax") and imm(2, 2) is not None \
       and mn(3) == "mov" and isreg(3, 0, "ecx") and mem3(3, 1) == ("ebp", -4, 4) \
       and mn(4) == "mov" and isreg(4, 0, "edx") and mem3(4, 1) \
       and mem3(4, 1)[0] == "ecx" and mem3(4, 1)[2] == 4 \
       and mn(5) == "add" and isreg(5, 0, "edx") and isreg(5, 1, "eax") \
       and mn(6) == "mov" and isreg(6, 0, "eax") and mem3(6, 1) == ("ebp", 0xc, 4) \
       and mn(7) == "and" and isreg(7, 0, "eax") and imm(7, 1) == 0xff \
       and mn(8) == "xor" and isreg(8, 0, "ecx") and isreg(8, 1, "ecx") \
       and mn(9) == "mov" and isreg(9, 0, "cl") and mem3(9, 1) \
       and mem3(9, 1)[0] == "edx" and mem3(9, 1)[2] == 1 \
       and mn(10) == "mov" and isreg(10, 0, "eax") and isreg(10, 1, "ecx"):
        mo = insns[9].operands[1]
        if mo.type == CS_OP_MEM and insns[9].reg_name(mo.mem.index) == "eax" \
           and mo.mem.scale == 1:
            return {"kind": "PTR2D_GETC", "poff": mem3(4, 1)[1], "stride": imm(2, 2),
                    "disp": mo.mem.disp}
    # pointer-field struct-array byte set to constant
    if n == 8 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) == 0xff \
       and mn(2) == "imul" and isreg(2, 0, "eax") and isreg(2, 1, "eax") and imm(2, 2) is not None \
       and mn(3) == "mov" and isreg(3, 0, "ecx") and mem3(3, 1) == ("ebp", -4, 4) \
       and mn(4) == "add" and isreg(4, 0, "eax") and mem3(4, 1) \
       and mem3(4, 1)[0] == "ecx" and mem3(4, 1)[2] == 4 \
       and mn(5) == "mov" and isreg(5, 0, "edx") and mem3(5, 1) == ("ebp", 0xc, 4) \
       and mn(6) == "and" and isreg(6, 0, "edx") and imm(6, 1) == 0xff \
       and mn(7) == "mov":
        o = insns[7].operands[0]
        if o.type == CS_OP_MEM and insns[7].reg_name(o.mem.base) == "eax" \
           and insns[7].reg_name(o.mem.index) == "edx" and o.mem.scale == 1 \
           and o.size == 1 and o.mem.disp > 0 and imm(7, 1) is not None:
            return {"kind": "PTR2D_SETC", "poff": mem3(4, 1)[1], "stride": imm(2, 2),
                    "disp": o.mem.disp, "val": imm(7, 1) & 0xff}
    # v |= 1 << b; return 1
    if n == 11 and mn(0) == "mov" and isreg(0, 0, "ecx") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "ecx") and imm(1, 1) == 0xff \
       and mn(2) == "mov" and isreg(2, 0, "eax") and imm(2, 1) == 1 \
       and mn(3) == "shl" and isreg(3, 0, "eax") and isreg(3, 1, "cl") \
       and mn(4) == "mov" and isreg(4, 0, "ecx") and mem3(4, 1) == ("ebp", -4, 4) \
       and mn(5) == "xor" and isreg(5, 0, "edx") and isreg(5, 1, "edx") \
       and mn(6) == "mov" and isreg(6, 0, "dl") and mem3(6, 1) and mem3(6, 1)[0] == "ecx" \
       and mn(7) == "or" and isreg(7, 0, "edx") and isreg(7, 1, "eax") \
       and mn(8) == "mov" and isreg(8, 0, "eax") and mem3(8, 1) == ("ebp", -4, 4) \
       and mn(9) == "mov" and mem3(9, 0) and mem3(9, 0)[0] == "eax" and isreg(9, 1, "dl") \
       and mn(10) == "mov" and isreg(10, 0, "eax") and imm(10, 1) == 1:
        return {"kind": "OR_BITTEST_RET", "off": mem3(6, 1)[1]}
    # word array element increment
    if n == 9 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) == 0xff \
       and mn(2) == "mov" and isreg(2, 0, "ecx") and mem3(2, 1) == ("ebp", -4, 4) \
       and mn(3) == "mov" and isreg(3, 0, "dx") and mem3(3, 1) and mem3(3, 1)[0] == "ecx" \
       and mn(4) == "add" and isreg(4, 0, "dx") and imm(4, 1) == 1 \
       and mn(5) == "mov" and isreg(5, 0, "eax") and mem3(5, 1) == ("ebp", 8, 4) \
       and mn(6) == "and" and isreg(6, 0, "eax") and imm(6, 1) == 0xff \
       and mn(7) == "mov" and isreg(7, 0, "ecx") and mem3(7, 1) == ("ebp", -4, 4) \
       and mn(8) == "mov":
        o = insns[8].operands[0]
        m = mem3(3, 1)
        if o.type == CS_OP_MEM and insns[8].reg_name(o.mem.base) == "ecx" \
           and insns[8].reg_name(o.mem.index) == "eax" and o.mem.scale == 2 \
           and o.mem.disp == m[1] and o.size == 2 and isreg(8, 1, "dx"):
            return {"kind": "ARR_INC_WORD", "off": m[1]}
    # a[x % v] (unsigned short)
    if n == 10 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) == 0xffff \
       and mn(2) == "mov" and isreg(2, 0, "ecx") and mem3(2, 1) == ("ebp", -4, 4) \
       and mn(3) == "xor" and isreg(3, 0, "edx") and isreg(3, 1, "edx") \
       and mn(4) == "mov" and isreg(4, 0, "dx") and mem3(4, 1) \
       and mem3(4, 1)[0] == "ecx" and mem3(4, 1)[2] == 2 \
       and mn(5) == "mov" and isreg(5, 0, "ecx") and isreg(5, 1, "edx") \
       and mn(6) == "cdq" and mn(7) == "idiv" and isreg(7, 0, "ecx") \
       and mn(8) == "mov" and isreg(8, 0, "eax") and mem3(8, 1) == ("ebp", -4, 4) \
       and mn(9) == "mov" and isreg(9, 0, "ax"):
        mo = insns[9].operands[1]
        if mo.type == CS_OP_MEM and insns[9].reg_name(mo.mem.base) == "eax" \
           and insns[9].reg_name(mo.mem.index) == "edx" and mo.mem.scale == 2 \
           and mo.size == 2 and mo.mem.disp == 0:
            return {"kind": "ARR_DIV_GET", "voff": mem3(4, 1)[1]}
    # rect right/bottom from left/top + deltas
    if n == 10 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "mov" and isreg(1, 0, "ecx") and mem3(1, 1) \
       and mem3(1, 1)[0] == "eax" and mem3(1, 1)[1] == 0 and mem3(1, 1)[2] == 4 \
       and mn(2) == "add" and isreg(2, 0, "ecx") and mem3(2, 1) == ("ebp", 8, 4) \
       and mn(3) == "mov" and isreg(3, 0, "edx") and mem3(3, 1) == ("ebp", -4, 4) \
       and mn(4) == "mov" and mem3(4, 0) and mem3(4, 0)[0] == "edx" \
       and mem3(4, 0)[1] == 8 and mem3(4, 0)[2] == 4 and isreg(4, 1, "ecx") \
       and mn(5) == "mov" and isreg(5, 0, "eax") and mem3(5, 1) == ("ebp", -4, 4) \
       and mn(6) == "mov" and isreg(6, 0, "ecx") and mem3(6, 1) \
       and mem3(6, 1)[0] == "eax" and mem3(6, 1)[1] == 4 and mem3(6, 1)[2] == 4 \
       and mn(7) == "add" and isreg(7, 0, "ecx") and mem3(7, 1) == ("ebp", 0xc, 4) \
       and mn(8) == "mov" and isreg(8, 0, "edx") and mem3(8, 1) == ("ebp", -4, 4) \
       and mn(9) == "mov" and mem3(9, 0) and mem3(9, 0)[0] == "edx" \
       and mem3(9, 0)[1] == 0xc and mem3(9, 0)[2] == 4 and isreg(9, 1, "ecx"):
        return {"kind": "RECT_RB"}
    # rect l/r/t/b += or -= dx/dy
    if n == 20 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "mov" and isreg(1, 0, "ecx") and mem3(1, 1) \
       and mem3(1, 1)[0] == "eax" and mem3(1, 1)[1] == 0 and mem3(1, 1)[2] == 4 \
       and mn(2) in ("add", "sub") and isreg(2, 0, "ecx") and mem3(2, 1) == ("ebp", 8, 4) \
       and mn(3) == "mov" and isreg(3, 0, "edx") and mem3(3, 1) == ("ebp", -4, 4) \
       and mn(4) == "mov" and mem3(4, 0) and mem3(4, 0)[0] == "edx" \
       and mem3(4, 0)[1] == 0 and mem3(4, 0)[2] == 4 and isreg(4, 1, "ecx") \
       and mn(5) == "mov" and isreg(5, 0, "eax") and mem3(5, 1) == ("ebp", -4, 4) \
       and mn(6) == "mov" and isreg(6, 0, "ecx") and mem3(6, 1) \
       and mem3(6, 1)[0] == "eax" and mem3(6, 1)[1] == 8 and mem3(6, 1)[2] == 4 \
       and mn(7) in ("add", "sub") and isreg(7, 0, "ecx") and mem3(7, 1) == ("ebp", 8, 4) \
       and mn(8) == "mov" and isreg(8, 0, "edx") and mem3(8, 1) == ("ebp", -4, 4) \
       and mn(9) == "mov" and mem3(9, 0) and mem3(9, 0)[0] == "edx" \
       and mem3(9, 0)[1] == 8 and mem3(9, 0)[2] == 4 and isreg(9, 1, "ecx") \
       and mn(10) == "mov" and isreg(10, 0, "eax") and mem3(10, 1) == ("ebp", -4, 4) \
       and mn(11) == "mov" and isreg(11, 0, "ecx") and mem3(11, 1) \
       and mem3(11, 1)[0] == "eax" and mem3(11, 1)[1] == 4 and mem3(11, 1)[2] == 4 \
       and mn(12) in ("add", "sub") and isreg(12, 0, "ecx") and mem3(12, 1) == ("ebp", 0xc, 4) \
       and mn(13) == "mov" and isreg(13, 0, "edx") and mem3(13, 1) == ("ebp", -4, 4) \
       and mn(14) == "mov" and mem3(14, 0) and mem3(14, 0)[0] == "edx" \
       and mem3(14, 0)[1] == 4 and mem3(14, 0)[2] == 4 and isreg(14, 1, "ecx") \
       and mn(15) == "mov" and isreg(15, 0, "eax") and mem3(15, 1) == ("ebp", -4, 4) \
       and mn(16) == "mov" and isreg(16, 0, "ecx") and mem3(16, 1) \
       and mem3(16, 1)[0] == "eax" and mem3(16, 1)[1] == 0xc and mem3(16, 1)[2] == 4 \
       and mn(17) in ("add", "sub") and isreg(17, 0, "ecx") and mem3(17, 1) == ("ebp", 0xc, 4) \
       and mn(18) == "mov" and isreg(18, 0, "edx") and mem3(18, 1) == ("ebp", -4, 4) \
       and mn(19) == "mov" and mem3(19, 0) and mem3(19, 0)[0] == "edx" \
       and mem3(19, 0)[1] == 0xc and mem3(19, 0)[2] == 4 and isreg(19, 1, "ecx"):
        if mn(2) == "add" and mn(7) == "add" and mn(12) == "add" and mn(17) == "add":
            return {"kind": "RECT_ADD"}
        if mn(2) == "sub" and mn(7) == "add" and mn(12) == "sub" and mn(17) == "add":
            return {"kind": "RECT_DEFLATE"}
    # 3-byte struct array element copy at offset 0
    if n == 10 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 0xc, 4) \
       and mn(1) == "mov" and isreg(1, 0, "ecx") and mem3(1, 1) == ("ebp", 8, 4) \
       and mn(2) == "and" and isreg(2, 0, "ecx") and imm(2, 1) == 0xff \
       and mn(3) == "imul" and isreg(3, 0, "ecx") and isreg(3, 1, "ecx") and imm(3, 2) == 3 \
       and mn(4) == "mov" and isreg(4, 0, "edx") and mem3(4, 1) == ("ebp", -4, 4) \
       and mn(5) == "add" and isreg(5, 0, "edx") and isreg(5, 1, "ecx") \
       and mn(6) == "mov" and isreg(6, 0, "cx") and mem3(6, 1) \
       and mem3(6, 1)[0] == "eax" and mem3(6, 1)[2] == 2 \
       and mn(7) == "mov" and mem3(7, 0) and mem3(7, 0)[0] == "edx" \
       and mem3(7, 0)[1] == 0 and mem3(7, 0)[2] == 2 and isreg(7, 1, "cx") \
       and mn(8) == "mov" and isreg(8, 0, "al") and mem3(8, 1) \
       and mem3(8, 1)[0] == "eax" and mem3(8, 1)[1] == 2 and mem3(8, 1)[2] == 1 \
       and mn(9) == "mov" and mem3(9, 0) and mem3(9, 0)[0] == "edx" \
       and mem3(9, 0)[1] == 2 and mem3(9, 0)[2] == 1 and isreg(9, 1, "al"):
        return {"kind": "STRCUT3_COPY"}
    # two short args then fixed dword fields
    if n == 14 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "mov" and isreg(1, 0, "cx") and mem3(1, 1) == ("ebp", 8, 2) \
       and mn(2) == "mov" and mem3(2, 0) and mem3(2, 0)[0] == "eax" and mem3(2, 0)[1] == 0 \
       and mem3(2, 0)[2] == 2 and isreg(2, 1, "cx") \
       and mn(3) == "mov" and isreg(3, 0, "edx") and mem3(3, 1) == ("ebp", -4, 4) \
       and mn(4) == "mov" and isreg(4, 0, "ax") and mem3(4, 1) == ("ebp", 0xc, 2) \
       and mn(5) == "mov" and mem3(5, 0) and mem3(5, 0)[0] == "edx" and mem3(5, 0)[1] == 2 \
       and mem3(5, 0)[2] == 2 and isreg(5, 1, "ax") \
       and mn(6) == "mov" and isreg(6, 0, "ecx") and mem3(6, 1) == ("ebp", -4, 4) \
       and mn(7) == "mov" and mem3(7, 0) and mem3(7, 0)[0] == "ecx" and mem3(7, 0)[1] == 4 \
       and mem3(7, 0)[2] == 4 and imm(7, 1) == 1 \
       and mn(8) == "mov" and isreg(8, 0, "edx") and mem3(8, 1) == ("ebp", -4, 4) \
       and mn(9) == "mov" and mem3(9, 0) and mem3(9, 0)[0] == "edx" and mem3(9, 0)[1] == 8 \
       and mem3(9, 0)[2] == 4 and imm(9, 1) == 1 \
       and mn(10) == "mov" and isreg(10, 0, "eax") and mem3(10, 1) == ("ebp", -4, 4) \
       and mn(11) == "mov" and mem3(11, 0) and mem3(11, 0)[0] == "eax" and mem3(11, 0)[1] == 0xc \
       and mem3(11, 0)[2] == 4 and imm(11, 1) == 1 \
       and mn(12) == "mov" and isreg(12, 0, "ecx") and mem3(12, 1) == ("ebp", -4, 4) \
       and mn(13) == "mov" and mem3(13, 0) and mem3(13, 0)[0] == "ecx" and mem3(13, 0)[1] == 0x10 \
       and mem3(13, 0)[2] == 4 and imm(13, 1) == 0:
        return {"kind": "CTOR_SHORTS"}
    # (a + b*field8) * k + field0
    if n == 10 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) == 0xff \
       and mn(2) == "mov" and isreg(2, 0, "ecx") and mem3(2, 1) == ("ebp", 0xc, 4) \
       and mn(3) == "and" and isreg(3, 0, "ecx") and imm(3, 1) == 0xff \
       and mn(4) == "mov" and isreg(4, 0, "edx") and mem3(4, 1) == ("ebp", -4, 4) \
       and mn(5) == "imul" and isreg(5, 0, "ecx") and mem3(5, 1) \
       and mem3(5, 1)[0] == "edx" and mem3(5, 1)[2] == 4 \
       and mn(6) == "add" and isreg(6, 0, "eax") and isreg(6, 1, "ecx") \
       and mn(7) == "imul" and isreg(7, 0, "eax") and isreg(7, 1, "eax") and imm(7, 2) is not None \
       and mn(8) == "mov" and isreg(8, 0, "ecx") and mem3(8, 1) == ("ebp", -4, 4) \
        and mn(9) == "add" and isreg(9, 0, "eax") and mem3(9, 1) \
        and mem3(9, 1)[0] == "ecx" and mem3(9, 1)[1] == 0 and mem3(9, 1)[2] == 4:
        return {"kind": "ARG_MIX_CALC", "o8": mem3(5, 1)[1], "k": imm(7, 2)}
    # three byte fields set: const, arg b, arg a
    if n == 8 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "mov" and mem3(1, 0) and mem3(1, 0)[0] == "eax" \
       and mem3(1, 0)[2] == 1 and imm(1, 1) is not None \
       and mn(2) == "mov" and isreg(2, 0, "ecx") and mem3(2, 1) == ("ebp", -4, 4) \
       and mn(3) == "mov" and isreg(3, 0, "dl") and mem3(3, 1) == ("ebp", 0xc, 1) \
       and mn(4) == "mov" and mem3(4, 0) and mem3(4, 0)[0] == "ecx" \
       and mem3(4, 0)[2] == 1 and isreg(4, 1, "dl") \
       and mn(5) == "mov" and isreg(5, 0, "eax") and mem3(5, 1) == ("ebp", -4, 4) \
       and mn(6) == "mov" and isreg(6, 0, "cl") and mem3(6, 1) == ("ebp", 8, 1) \
       and mn(7) == "mov" and mem3(7, 0) and mem3(7, 0)[0] == "eax" \
       and mem3(7, 0)[2] == 1 and isreg(7, 1, "cl"):
        o1, o2, o3 = mem3(1, 0)[1], mem3(4, 0)[1], mem3(7, 0)[1]
        if len({o1, o2, o3}) == 3:
            return {"kind": "MIXED_SET3", "o1": o1, "k": imm(1, 1) & 0xff,
                    "o2": o2, "o3": o3}
    # v &= ~G[a]
    if n == 9 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) == 0xff \
       and mn(2) == "mov" and isreg(2, 0, "ecx") \
       and mn(3) == "not" and isreg(3, 0, "ecx") \
       and mn(4) == "mov" and isreg(4, 0, "edx") and mem3(4, 1) == ("ebp", -4, 4) \
       and mn(5) == "mov" and isreg(5, 0, "eax") and mem3(5, 1) \
       and mem3(5, 1)[0] == "edx" and mem3(5, 1)[2] == 4 \
       and mn(6) == "and" and isreg(6, 0, "eax") and isreg(6, 1, "ecx") \
       and mn(7) == "mov" and isreg(7, 0, "ecx") and mem3(7, 1) == ("ebp", -4, 4) \
       and mn(8) == "mov" and mem3(8, 0) and mem3(8, 0)[0] == "ecx" \
       and mem3(8, 0)[2] == 4 and isreg(8, 1, "eax"):
        mo = insns[2].operands[1]
        if mo.type == CS_OP_MEM and not mo.mem.base \
           and insns[2].reg_name(mo.mem.index) == "eax" and mo.mem.scale == 4 \
           and mo.mem.disp == 0 and mo.size == 4:
            return {"kind": "GLOBAL_ANDNOT", "off": mem3(5, 1)[1]}
    # two-word bitfield ctor
    if n == 19 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "mov" and isreg(1, 0, "cx") and mem3(1, 1) == ("ebp", 8, 2) \
       and mn(2) == "mov" and mem3(2, 0) and mem3(2, 0)[0] == "eax" and mem3(2, 0)[1] == 2 \
       and mem3(2, 0)[2] == 2 and isreg(2, 1, "cx") \
       and mn(3) == "mov" and isreg(3, 0, "edx") and mem3(3, 1) == ("ebp", -4, 4) \
       and mn(4) == "mov" and mem3(4, 0) and mem3(4, 0)[0] == "edx" and mem3(4, 0)[1] == 0 \
       and mem3(4, 0)[2] == 2 and imm(4, 1) == 0 \
       and mn(5) == "mov" and isreg(5, 0, "eax") and mem3(5, 1) == ("ebp", -4, 4) \
       and mn(6) == "xor" and isreg(6, 0, "ecx") and isreg(6, 1, "ecx") \
       and mn(7) == "mov" and isreg(7, 0, "cx") and mem3(7, 1) \
       and mem3(7, 1)[0] == "eax" and mem3(7, 1)[1] == 2 and mem3(7, 1)[2] == 2 \
       and mn(8) == "sar" and isreg(8, 0, "ecx") and imm(8, 1) == 0x10 \
       and mn(9) == "mov" and isreg(9, 0, "edx") and mem3(9, 1) == ("ebp", -4, 4) \
       and mn(10) == "mov" and mem3(10, 0) and mem3(10, 0)[0] == "edx" and mem3(10, 0)[1] == 4 \
       and mem3(10, 0)[2] == 2 and isreg(10, 1, "cx") \
       and mn(11) == "mov" and isreg(11, 0, "eax") and mem3(11, 1) == ("ebp", -4, 4) \
       and mn(12) == "mov" and isreg(12, 0, "ecx") and mem3(12, 1) == ("ebp", -4, 4) \
       and mn(13) == "mov" and isreg(13, 0, "dx") and mem3(13, 1) \
       and mem3(13, 1)[0] == "ecx" and mem3(13, 1)[1] == 2 and mem3(13, 1)[2] == 2 \
       and mn(14) == "mov" and mem3(14, 0) and mem3(14, 0)[0] == "eax" and mem3(14, 0)[1] == 6 \
       and mem3(14, 0)[2] == 2 and isreg(14, 1, "dx") \
       and mn(15) == "mov" and isreg(15, 0, "eax") and mem3(15, 1) == ("ebp", -4, 4) \
       and mn(16) == "mov" and mem3(16, 0) and mem3(16, 0)[0] == "eax" and mem3(16, 0)[1] == 8 \
       and mem3(16, 0)[2] == 2 and imm(16, 1) == 0 \
       and mn(17) == "mov" and isreg(17, 0, "ecx") and mem3(17, 1) == ("ebp", -4, 4) \
       and mn(18) == "mov" and mem3(18, 0) and mem3(18, 0)[0] == "ecx" and mem3(18, 0)[1] == 0xa \
       and mem3(18, 0)[2] == 2 and imm(18, 1) is not None:
        return {"kind": "CTOR_WORDS", "k": imm(18, 1) & 0xffff}
    # four byte args then zero/ffff fields
    if n == 24 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "mov" and isreg(1, 0, "cl") and mem3(1, 1) == ("ebp", 0xc, 1) \
       and mn(2) == "mov" and mem3(2, 0) and mem3(2, 0)[0] == "eax" and mem3(2, 0)[1] == 1 \
       and mem3(2, 0)[2] == 1 and isreg(2, 1, "cl") \
       and mn(3) == "mov" and isreg(3, 0, "edx") and mem3(3, 1) == ("ebp", -4, 4) \
       and mn(4) == "mov" and isreg(4, 0, "al") and mem3(4, 1) == ("ebp", 8, 1) \
       and mn(5) == "mov" and mem3(5, 0) and mem3(5, 0)[0] == "edx" and mem3(5, 0)[1] == 7 \
       and mem3(5, 0)[2] == 1 and isreg(5, 1, "al") \
       and mn(6) == "mov" and isreg(6, 0, "ecx") and mem3(6, 1) == ("ebp", -4, 4) \
       and mn(7) == "mov" and isreg(7, 0, "dl") and mem3(7, 1) == ("ebp", 0x10, 1) \
       and mn(8) == "mov" and mem3(8, 0) and mem3(8, 0)[0] == "ecx" and mem3(8, 0)[1] == 0x1c \
       and mem3(8, 0)[2] == 1 and isreg(8, 1, "dl") \
       and mn(9) == "mov" and isreg(9, 0, "eax") and mem3(9, 1) == ("ebp", -4, 4) \
       and mn(10) == "mov" and isreg(10, 0, "cl") and mem3(10, 1) == ("ebp", 0x14, 1) \
       and mn(11) == "mov" and mem3(11, 0) and mem3(11, 0)[0] == "eax" and mem3(11, 0)[1] == 0x1d \
       and mem3(11, 0)[2] == 1 and isreg(11, 1, "cl") \
       and mn(12) == "mov" and isreg(12, 0, "edx") and mem3(12, 1) == ("ebp", -4, 4) \
       and mn(13) == "mov" and mem3(13, 0) and mem3(13, 0)[0] == "edx" and mem3(13, 0)[1] == 8 \
       and mem3(13, 0)[2] == 2 and imm(13, 1) == 0 \
       and mn(14) == "mov" and isreg(14, 0, "eax") and mem3(14, 1) == ("ebp", -4, 4) \
       and mn(15) == "mov" and mem3(15, 0) and mem3(15, 0)[0] == "eax" and mem3(15, 0)[1] == 6 \
       and mem3(15, 0)[2] == 1 and imm(15, 1) == 0 \
       and mn(16) == "mov" and isreg(16, 0, "ecx") and mem3(16, 1) == ("ebp", -4, 4) \
       and mn(17) == "mov" and mem3(17, 0) and mem3(17, 0)[0] == "ecx" and mem3(17, 0)[1] == 0 \
       and mem3(17, 0)[2] == 1 and imm(17, 1) == 0 \
       and mn(18) == "mov" and isreg(18, 0, "edx") and mem3(18, 1) == ("ebp", -4, 4) \
       and mn(19) == "mov" and mem3(19, 0) and mem3(19, 0)[0] == "edx" and mem3(19, 0)[1] == 0x22 \
       and mem3(19, 0)[2] == 2 and imm(19, 1) == 0xffff \
       and mn(20) == "mov" and isreg(20, 0, "eax") and mem3(20, 1) == ("ebp", -4, 4) \
       and mn(21) == "mov" and mem3(21, 0) and mem3(21, 0)[0] == "eax" and mem3(21, 0)[1] == 0x24 \
       and mem3(21, 0)[2] == 2 and imm(21, 1) == 0xffff \
       and mn(22) == "mov" and isreg(22, 0, "ecx") and mem3(22, 1) == ("ebp", -4, 4) \
       and mn(23) == "mov" and mem3(23, 0) and mem3(23, 0)[0] == "ecx" and mem3(23, 0)[1] == 2 \
       and mem3(23, 0)[2] == 4 and imm(23, 1) == 0:
        return {"kind": "CTOR_ZEROS4"}
    # 3-byte struct array element byte stores
    if n == 18 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) == 0xff \
       and mn(2) == "imul" and isreg(2, 0, "eax") and isreg(2, 1, "eax") and imm(2, 2) == 3 \
       and mn(3) == "mov" and isreg(3, 0, "ecx") and mem3(3, 1) == ("ebp", -4, 4) \
       and mn(4) == "mov" and isreg(4, 0, "dl") and mem3(4, 1) == ("ebp", 0xc, 1) \
       and mn(5) == "mov" and mem3(5, 0) and mem3(5, 0)[0] == "ecx" \
       and mem3(5, 0)[1] == 0 and mem3(5, 0)[2] == 1 and isreg(5, 1, "dl") \
       and mn(6) == "mov" and isreg(6, 0, "eax") and mem3(6, 1) == ("ebp", 8, 4) \
       and mn(7) == "and" and isreg(7, 0, "eax") and imm(7, 1) == 0xff \
       and mn(8) == "imul" and isreg(8, 0, "eax") and isreg(8, 1, "eax") and imm(8, 2) == 3 \
       and mn(9) == "mov" and isreg(9, 0, "ecx") and mem3(9, 1) == ("ebp", -4, 4) \
       and mn(10) == "mov" and isreg(10, 0, "dl") and mem3(10, 1) == ("ebp", 0x10, 1) \
       and mn(11) == "mov" and mem3(11, 0) and mem3(11, 0)[0] == "ecx" \
       and mem3(11, 0)[1] == 1 and mem3(11, 0)[2] == 1 and isreg(11, 1, "dl") \
       and mn(12) == "mov" and isreg(12, 0, "eax") and mem3(12, 1) == ("ebp", 8, 4) \
       and mn(13) == "and" and isreg(13, 0, "eax") and imm(13, 1) == 0xff \
       and mn(14) == "imul" and isreg(14, 0, "eax") and isreg(14, 1, "eax") and imm(14, 2) == 3 \
       and mn(15) == "mov" and isreg(15, 0, "ecx") and mem3(15, 1) == ("ebp", -4, 4) \
       and mn(16) == "mov" and isreg(16, 0, "dl") and mem3(16, 1) == ("ebp", 0x14, 1) \
       and mn(17) == "mov" and mem3(17, 0) and mem3(17, 0)[0] == "ecx" \
       and mem3(17, 0)[1] == 2 and mem3(17, 0)[2] == 1 and isreg(17, 1, "dl"):
        return {"kind": "STR3_SET"}
    # bitfield extract: return (v & MASK) >> SHR
    if n == 6 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "xor" and isreg(1, 0, "ecx") and isreg(1, 1, "ecx") \
       and mn(2) == "mov" and isreg(2, 0, "cl") and mem3(2, 1) and mem3(2, 1)[0] == "eax" and mem3(2, 1)[2] == 1 \
       and mn(3) == "mov" and isreg(3, 0, "eax") and isreg(3, 1, "ecx") \
       and mn(4) == "and" and isreg(4, 0, "eax") and imm(4, 1) is not None \
       and mn(5) in ("sar", "shr") and isreg(5, 0, "eax") and imm(5, 1) is not None:
        return {"kind": "BIT_EXTRACT", "off": mem3(2, 1)[1], "mask": imm(4, 1), "shr": imm(5, 1), "sar": mn(5)}
    # return v & a (byte/word field)
    if n == 7 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "xor" and isreg(1, 0, "ecx") and isreg(1, 1, "ecx") \
       and mn(2) == "mov" and regn(2, 0) in ("cl", "cx") and mem3(2, 1) and mem3(2, 1)[0] == "eax" \
       and mn(3) == "mov" and isreg(3, 0, "eax") and isreg(3, 1, "ecx") \
       and mn(4) == "mov" and isreg(4, 0, "edx") and mem3(4, 1) == ("ebp", 8, 4) \
       and mn(5) == "and" and isreg(5, 0, "edx") and imm(5, 1) in (0xff, 0xffff) \
       and mn(6) == "and" and isreg(6, 0, "eax") and isreg(6, 1, "edx"):
        sz = 1 if regn(2, 0) == "cl" else 2
        return {"kind": "ARG_AND_FIELD", "off": mem3(2, 1)[1], "sz": sz}
    # return v != 0  /  (v & MASK) != 0
    if n == 7 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "xor" and isreg(1, 0, "ecx") and isreg(1, 1, "ecx") \
       and mn(2) == "mov" and isreg(2, 0, "cx") and mem3(2, 1) and mem3(2, 1)[0] == "eax" \
       and mn(3) == "mov" and isreg(3, 0, "eax") and isreg(3, 1, "ecx") \
       and mn(4) == "neg" and isreg(4, 0, "eax") \
       and mn(5) == "sbb" and isreg(5, 0, "eax") and isreg(5, 1, "eax") \
       and mn(6) == "neg" and isreg(6, 0, "eax"):
        return {"kind": "BOOL_FIELD", "off": mem3(2, 1)[1], "mask": None}
    if n == 8 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "xor" and isreg(1, 0, "ecx") and isreg(1, 1, "ecx") \
       and mn(2) == "mov" and isreg(2, 0, "cx") and mem3(2, 1) and mem3(2, 1)[0] == "eax" \
       and mn(3) == "mov" and isreg(3, 0, "eax") and isreg(3, 1, "ecx") \
       and mn(4) == "and" and isreg(4, 0, "eax") and imm(4, 1) is not None \
       and mn(5) == "neg" and isreg(5, 0, "eax") \
       and mn(6) == "sbb" and isreg(6, 0, "eax") and isreg(6, 1, "eax") \
       and mn(7) == "inc" and isreg(7, 0, "eax"):
        return {"kind": "BOOL_FIELD", "off": mem3(2, 1)[1], "mask": imm(4, 1)}
    # copy two byte fields: d0=s0; d1=s1
    if n == 8 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "mov" and isreg(1, 0, "ecx") and mem3(1, 1) == ("ebp", -4, 4) \
       and mn(2) == "mov" and regn(2, 0) == "dl" and mem3(2, 1) and mem3(2, 1)[0] == "ecx" and mem3(2, 1)[2] == 1 \
       and mn(3) == "mov" and mem3(3, 0) and mem3(3, 0)[0] == "eax" and mem3(3, 0)[2] == 1 and regn(3, 1) == "dl" \
       and mn(4) == "mov" and isreg(4, 0, "eax") and mem3(4, 1) == ("ebp", -4, 4) \
       and mn(5) == "mov" and isreg(5, 0, "ecx") and mem3(5, 1) == ("ebp", -4, 4) \
       and mn(6) == "mov" and regn(6, 0) == "dl" and mem3(6, 1) and mem3(6, 1)[0] == "ecx" and mem3(6, 1)[2] == 1 \
       and mn(7) == "mov" and mem3(7, 0) and mem3(7, 0)[0] == "eax" and mem3(7, 0)[2] == 1 and regn(7, 1) == "dl":
        return {"kind": "COPY_FIELD2", "pairs": [(mem3(2, 1)[1], mem3(3, 0)[1]), (mem3(6, 1)[1], mem3(7, 0)[1])]}
    # copy two byte fields to pointer args: *a = s0; *b = s1
    if n == 8 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "mov" and isreg(1, 0, "ecx") and mem3(1, 1) == ("ebp", -4, 4) \
       and mn(2) == "mov" and regn(2, 0) == "dl" and mem3(2, 1) and mem3(2, 1)[0] == "ecx" and mem3(2, 1)[2] == 1 \
       and mn(3) == "mov" and mem3(3, 0) == ("eax", 0, 1) and regn(3, 1) == "dl" \
       and mn(4) == "mov" and isreg(4, 0, "eax") and mem3(4, 1) == ("ebp", 0xc, 4) \
       and mn(5) == "mov" and isreg(5, 0, "ecx") and mem3(5, 1) == ("ebp", -4, 4) \
       and mn(6) == "mov" and regn(6, 0) == "dl" and mem3(6, 1) and mem3(6, 1)[0] == "ecx" and mem3(6, 1)[2] == 1 \
       and mn(7) == "mov" and mem3(7, 0) == ("eax", 0, 1) and regn(7, 1) == "dl":
        return {"kind": "COPY_PTR_BYTES2", "s0": mem3(2, 1)[1], "s1": mem3(6, 1)[1]}
    # copy 8-byte struct from this to arg: *p = *(Q*)this; return p
    if n == 7 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "mov" and isreg(1, 0, "ecx") and mem3(1, 1) == ("eax", 0, 4) \
       and mn(2) == "mov" and isreg(2, 0, "edx") and mem3(2, 1) == ("eax", 4, 4) \
       and mn(3) == "mov" and isreg(3, 0, "eax") and mem3(3, 1) == ("ebp", 8, 4) \
       and mn(4) == "mov" and mem3(4, 0) == ("eax", 0, 4) and regn(4, 1) == "ecx" \
       and mn(5) == "mov" and mem3(5, 0) == ("eax", 4, 4) and regn(5, 1) == "edx" \
       and mn(6) == "mov" and isreg(6, 0, "eax") and mem3(6, 1) == ("ebp", 8, 4):
        return {"kind": "COPY_FROM_THIS2", "soff": 0}
    # copy 8-byte struct from arg to this: *(Q*)(this+doff) = *p
    if n == 6 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "mov" and isreg(1, 0, "ecx") and mem3(1, 1) == ("eax", 0, 4) \
       and mn(2) == "mov" and isreg(2, 0, "edx") and mem3(2, 1) == ("eax", 4, 4) \
       and mn(3) == "mov" and isreg(3, 0, "eax") and mem3(3, 1) == ("ebp", -4, 4) \
       and mn(4) == "mov" and mem3(4, 0) and mem3(4, 0)[0] == "eax" and mem3(4, 0)[2] == 4 and regn(4, 1) == "ecx" \
       and mn(5) == "mov" and mem3(5, 0) and mem3(5, 0)[0] == "eax" and mem3(5, 0)[2] == 4 and regn(5, 1) == "edx":
        doff = mem3(4, 0)[1]
        if mem3(5, 0)[1] == doff + 4:
            return {"kind": "COPY_TO_ARG2", "doff": doff}
    # copy 16-byte struct from arg to this+doff
    if n == 11 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "mov" and isreg(1, 0, "ecx") and mem3(1, 1) == ("ebp", -4, 4) \
       and mn(2) == "add" and isreg(2, 0, "ecx") and imm(2, 1) is not None:
        doff = imm(2, 1)
        ok = True
        for q in range(4):
            r = 3 + 2 * q
            if not (mn(r) == "mov" and isreg(r, 0, "edx" if q < 3 else "eax") and mem3(r, 1) == ("eax", 4 * q, 4)):
                ok = False; break
            if not (mn(r + 1) == "mov" and mem3(r + 1, 0) == ("ecx", 4 * q, 4) and regn(r + 1, 1) == regn(r, 0)):
                ok = False; break
        if ok:
            return {"kind": "COPY_16", "doff": doff}
    # struct 2D array getter: a[i].x[j]
    if n == 8 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) is not None \
       and mn(2) == "imul" and isreg(2, 0, "eax") and isreg(2, 1, "eax") and imm(2, 2) is not None \
       and mn(3) == "mov" and isreg(3, 0, "ecx") and mem3(3, 1) == ("ebp", -4, 4) \
       and mn(4) == "lea" and isreg(4, 0, "edx") \
       and mn(5) == "mov" and isreg(5, 0, "eax") and mem3(5, 1) == ("ebp", 0xc, 4) \
       and mn(6) == "and" and isreg(6, 0, "eax") and imm(6, 1) is not None \
       and mn(7) == "mov" and isreg(7, 0, "eax"):
        lo = insns[4].operands[1]
        ro = insns[7].operands[1]
        if lo.type == CS_OP_MEM and insns[4].reg_name(lo.mem.base) == "ecx" \
           and insns[4].reg_name(lo.mem.index) == "eax" and lo.mem.scale == 1 \
           and ro.type == CS_OP_MEM and insns[7].reg_name(ro.mem.base) == "edx" \
           and insns[7].reg_name(ro.mem.index) == "eax" and ro.mem.scale == 4 and ro.size == 4:
            return {"kind": "ARR_2D_STRUCT", "off": lo.mem.disp, "stride": imm(2, 2),
                    "inner": ro.mem.disp, "mask": imm(1, 1), "mask2": imm(6, 1)}
    # return (a << S) + v
    if n == 5 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) in (0xff, 0xffff) \
       and mn(2) == "shl" and isreg(2, 0, "eax") and imm(2, 1) is not None \
       and mn(3) == "mov" and isreg(3, 0, "ecx") and mem3(3, 1) == ("ebp", -4, 4) \
       and mn(4) == "add" and isreg(4, 0, "eax") and mem3(4, 1) and mem3(4, 1)[0] == "ecx" and mem3(4, 1)[2] == 4:
        return {"kind": "FIELD_SHL_ADD", "off": mem3(4, 1)[1], "sh": imm(2, 1), "mask": imm(1, 1)}
    # return a*K + v
    if n == 5 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) == 0xff \
       and mn(2) == "imul" and isreg(2, 0, "eax") and isreg(2, 1, "eax") and imm(2, 2) is not None \
       and mn(3) == "mov" and isreg(3, 0, "ecx") and mem3(3, 1) == ("ebp", -4, 4) \
       and mn(4) == "add" and isreg(4, 0, "eax") and mem3(4, 1) and mem3(4, 1)[0] == "ecx" and mem3(4, 1)[2] == 4:
        return {"kind": "ARG_MUL_ADD", "off": mem3(4, 1)[1], "k": imm(2, 2)}
    # bitfield pack: v &= ~K; v |= a;
    if n == 14 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "xor" and isreg(1, 0, "ecx") and isreg(1, 1, "ecx") \
       and mn(2) == "mov" and isreg(2, 0, "cl") and mem3(2, 1) and mem3(2, 1)[0] == "eax" and mem3(2, 1)[2] == 1:
        off = mem3(2, 1)[1]; m3 = imm(3, 1)
        if mn(3) == "and" and isreg(3, 0, "ecx") and m3 is not None \
           and mn(4) == "mov" and isreg(4, 0, "edx") and mem3(4, 1) == ("ebp", -4, 4) \
           and mn(5) == "mov" and mem3(5, 0) == ("edx", off, 1) and regn(5, 1) == "cl" \
           and mn(6) == "mov" and isreg(6, 0, "eax") and mem3(6, 1) == ("ebp", 8, 4) \
           and mn(7) == "and" and isreg(7, 0, "eax") and imm(7, 1) == 0xff \
           and mn(8) == "mov" and isreg(8, 0, "ecx") and mem3(8, 1) == ("ebp", -4, 4) \
           and mn(9) == "xor" and isreg(9, 0, "edx") and isreg(9, 1, "edx") \
           and mn(10) == "mov" and mem3(10, 1) == ("ecx", off, 1) and regn(10, 0) == "dl" \
           and mn(11) == "or" and isreg(11, 0, "edx") and isreg(11, 1, "eax") \
           and mn(12) == "mov" and isreg(12, 0, "eax") and mem3(12, 1) == ("ebp", -4, 4) \
           and mn(13) == "mov" and mem3(13, 0) == ("eax", off, 1) and regn(13, 1) == "dl":
            return {"kind": "BIT_PACK", "off": off, "m32": m3 & 0xFFFFFFFF}
    # bitfield pack: v &= ~K; v |= a (dword arg)
    if n == 12 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "xor" and isreg(1, 0, "ecx") and isreg(1, 1, "ecx") \
       and mn(2) == "mov" and isreg(2, 0, "cl") and mem3(2, 1) and mem3(2, 1)[0] == "eax" and mem3(2, 1)[2] == 1:
        off = mem3(2, 1)[1]; m3 = imm(3, 1)
        if mn(3) == "and" and isreg(3, 0, "ecx") and m3 is not None \
           and mn(4) == "mov" and isreg(4, 0, "edx") and mem3(4, 1) == ("ebp", -4, 4) \
           and mn(5) == "mov" and mem3(5, 0) == ("edx", off, 1) and regn(5, 1) == "cl" \
           and mn(6) == "mov" and isreg(6, 0, "eax") and mem3(6, 1) == ("ebp", -4, 4) \
           and mn(7) == "xor" and isreg(7, 0, "ecx") and isreg(7, 1, "ecx") \
           and mn(8) == "mov" and isreg(8, 0, "cl") and mem3(8, 1) == ("eax", off, 1) \
           and mn(9) == "or" and isreg(9, 0, "ecx") and mem3(9, 1) == ("ebp", 8, 4) \
           and mn(10) == "mov" and isreg(10, 0, "edx") and mem3(10, 1) == ("ebp", -4, 4) \
           and mn(11) == "mov" and mem3(11, 0) == ("edx", off, 1) and regn(11, 1) == "cl":
            return {"kind": "BIT_PACK_OR", "off": off, "m32": m3 & 0xFFFFFFFF}
    # bitfield pack: v &= ~K; a <<= S; v |= a
    if n == 17 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "xor" and isreg(1, 0, "ecx") and isreg(1, 1, "ecx") \
       and mn(2) == "mov" and isreg(2, 0, "cl") and mem3(2, 1) and mem3(2, 1)[0] == "eax" and mem3(2, 1)[2] == 1:
        off = mem3(2, 1)[1]; m3 = imm(3, 1)
        if mn(3) == "and" and isreg(3, 0, "ecx") and m3 is not None \
           and mn(4) == "mov" and isreg(4, 0, "edx") and mem3(4, 1) == ("ebp", -4, 4) \
           and mn(5) == "mov" and mem3(5, 0) == ("edx", off, 1) and regn(5, 1) == "cl" \
           and mn(6) == "mov" and isreg(6, 0, "al") and mem3(6, 1) == ("ebp", 8, 1) \
           and mn(7) == "shl" and isreg(7, 0, "al") and imm(7, 1) is not None \
           and mn(8) == "mov" and mem3(8, 0) == ("ebp", 8, 1) and regn(8, 1) == "al" \
           and mn(9) == "mov" and isreg(9, 0, "ecx") and mem3(9, 1) == ("ebp", 8, 4) \
           and mn(10) == "and" and isreg(10, 0, "ecx") and imm(10, 1) == 0xff \
           and mn(11) == "mov" and isreg(11, 0, "edx") and mem3(11, 1) == ("ebp", -4, 4) \
           and mn(12) == "xor" and isreg(12, 0, "eax") and isreg(12, 1, "eax") \
           and mn(13) == "mov" and isreg(13, 0, "al") and mem3(13, 1) == ("edx", off, 1) \
           and mn(14) == "or" and isreg(14, 0, "eax") and isreg(14, 1, "ecx") \
           and mn(15) == "mov" and isreg(15, 0, "ecx") and mem3(15, 1) == ("ebp", -4, 4) \
           and mn(16) == "mov" and mem3(16, 0) == ("ecx", off, 1) and regn(16, 1) == "al":
            return {"kind": "BIT_PACK_SHIFT", "off": off, "m32": m3 & 0xFFFFFFFF, "sh": imm(7, 1)}
    # bitfield pack: v = b; v <<= S; v |= a
    if n == 16 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "mov" and isreg(1, 0, "cl") and mem3(1, 1) == ("ebp", 0xc, 1) \
       and mn(2) == "mov" and mem3(2, 0) and mem3(2, 0)[0] == "eax" and mem3(2, 0)[2] == 1 and regn(2, 1) == "cl":
        off = mem3(2, 0)[1]
        if mn(3) == "mov" and isreg(3, 0, "edx") and mem3(3, 1) == ("ebp", -4, 4) \
           and mn(4) == "mov" and isreg(4, 0, "al") and mem3(4, 1) == ("edx", off, 1) \
           and mn(5) == "shl" and isreg(5, 0, "al") and imm(5, 1) is not None \
           and mn(6) == "mov" and isreg(6, 0, "ecx") and mem3(6, 1) == ("ebp", -4, 4) \
           and mn(7) == "mov" and mem3(7, 0) == ("ecx", off, 1) and regn(7, 1) == "al" \
           and mn(8) == "mov" and isreg(8, 0, "edx") and mem3(8, 1) == ("ebp", 8, 4) \
           and mn(9) == "and" and isreg(9, 0, "edx") and imm(9, 1) == 0xff \
           and mn(10) == "mov" and isreg(10, 0, "eax") and mem3(10, 1) == ("ebp", -4, 4) \
           and mn(11) == "xor" and isreg(11, 0, "ecx") and isreg(11, 1, "ecx") \
           and mn(12) == "mov" and isreg(12, 0, "cl") and mem3(12, 1) == ("eax", off, 1) \
           and mn(13) == "or" and isreg(13, 0, "ecx") and isreg(13, 1, "edx") \
           and mn(14) == "mov" and isreg(14, 0, "edx") and mem3(14, 1) == ("ebp", -4, 4) \
           and mn(15) == "mov" and mem3(15, 0) == ("edx", off, 1) and regn(15, 1) == "cl":
            return {"kind": "BIT_PACK_BYTE3", "off": off, "sh": imm(5, 1)}
    # multi constant field stores: (mov R,[ebp-4]; mov [R+off],imm)+ [; mov eax,[ebp-4]]
    if n >= 4:
        lim = n
        ret_this = False
        if n % 2 == 1:
            if mn(n - 1) == "mov" and isreg(n - 1, 0, "eax") and mem3(n - 1, 1) == ("ebp", -4, 4):
                ret_this = True
                lim = n - 1
            else:
                lim = 0
        if lim >= 4 and lim % 2 == 0:
            fields = []
            ok = True
            for k in range(0, lim, 2):
                if not (mn(k) == "mov" and regn(k, 0) in ("eax", "ecx", "edx") and mem3(k, 1) == ("ebp", -4, 4)):
                    ok = False; break
                R = regn(k, 0)
                if mn(k + 1) != "mov":
                    ok = False; break
                o = insns[k + 1].operands[0]
                if o.type != CS_OP_MEM or insns[k + 1].reg_name(o.mem.base) != R or o.mem.index or o.size not in (1, 2, 4):
                    ok = False; break
                im = imm(k + 1, 1)
                if im is None:
                    ok = False; break
                fields.append({"off": o.mem.disp, "sz": o.size, "imm": im})
            if ok and len(fields) >= 2:
                return {"kind": "MULTI_SET_RET" if ret_this else "MULTI_SET", "fields": fields}
    # this->g(); this->h(a, K, 0, 0)
    if n == 9 and mn(0) == "mov" and isreg(0, 0, "ecx") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "call" and imm(1, 0) is not None \
       and mn(2) == "push" and imm(2, 0) == 0 \
       and mn(3) == "push" and imm(3, 0) == 0 \
       and mn(4) == "push" and imm(4, 0) is not None \
       and mn(5) == "mov" and isreg(5, 0, "eax") and mem3(5, 1) == ("ebp", 8, 4) \
       and mn(6) == "push" and isreg(6, 0, "eax") \
       and mn(7) == "mov" and isreg(7, 0, "ecx") and mem3(7, 1) == ("ebp", -4, 4) \
       and mn(8) == "call" and imm(8, 0) is not None:
        return {"kind": "DELEG_SEQ_K", "k": imm(4, 0)}
    # a0->g(this, K)
    if n == 5 and mn(0) == "push" and imm(0, 0) is not None \
       and mn(1) == "mov" and isreg(1, 0, "eax") and mem3(1, 1) == ("ebp", -4, 4) \
       and mn(2) == "push" and isreg(2, 0, "eax") \
       and mn(3) == "mov" and isreg(3, 0, "ecx") and mem3(3, 1) == ("ebp", 8, 4) \
       and mn(4) == "call" and imm(4, 0) is not None:
        return {"kind": "DELEG_ARG_THIS", "k": imm(0, 0)}
    # sub.g(a16) / p->g(a16)
    if n == 5 and mn(0) == "mov" and isreg(0, 0, "ax") and mem3(0, 1) == ("ebp", 8, 2) \
       and mn(1) == "push" and isreg(1, 0, "eax") \
       and mn(2) == "mov" and isreg(2, 0, "ecx") and mem3(2, 1) == ("ebp", -4, 4) \
       and mn(4) == "call" and imm(4, 0) is not None:
        if mn(3) == "add" and isreg(3, 0, "ecx") and imm(3, 1) is not None:
            return {"kind": "DELEG_SUB_ARG16", "k": imm(3, 1)}
        mo = insns[3].operands[1]
        if mn(3) == "mov" and isreg(3, 0, "ecx") and mo.type == CS_OP_MEM \
           and insns[3].reg_name(mo.mem.base) == "ecx" and mo.mem.disp and mo.size == 4:
            return {"kind": "DELEG_PTR_ARG16", "k": mo.mem.disp}
    # p->g(a32)
    if n == 5 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "push" and isreg(1, 0, "eax") \
       and mn(2) == "mov" and isreg(2, 0, "ecx") and mem3(2, 1) == ("ebp", -4, 4) \
       and mn(3) == "mov" and isreg(3, 0, "ecx") \
       and mn(4) == "call" and imm(4, 0) is not None:
        mo = insns[3].operands[1]
        if mo.type == CS_OP_MEM and insns[3].reg_name(mo.mem.base) == "ecx" \
           and mo.mem.disp and mo.size == 4:
            return {"kind": "DELEG_PTR_ARG32", "k": mo.mem.disp}
    # p->g()
    if n == 3 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "mov" and isreg(1, 0, "ecx") and mem3(1, 1) \
       and mem3(1, 1)[0] == "eax" and mem3(1, 1)[2] == 4 and mem3(1, 1)[1] \
       and mn(2) == "call" and imm(2, 0) is not None:
        return {"kind": "DELEG_PTR_NONE", "k": mem3(1, 1)[1]}
    # sub.g() [; return this]
    if n in (3, 4) and mn(0) == "mov" and isreg(0, 0, "ecx") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "add" and isreg(1, 0, "ecx") and imm(1, 1) is not None \
       and mn(2) == "call" and imm(2, 0) is not None \
       and (n == 3 or (mn(3) == "mov" and isreg(3, 0, "eax") and mem3(3, 1) == ("ebp", -4, 4))):
        return {"kind": "DELEG_SUB_NONE", "k": imm(1, 1), "ret_this": n == 4}
    # this->g(K)
    if n == 3 and mn(0) == "push" and imm(0, 0) is not None \
       and mn(1) == "mov" and isreg(1, 0, "ecx") and mem3(1, 1) == ("ebp", -4, 4) \
       and mn(2) == "call" and imm(2, 0) is not None:
        return {"kind": "DELEG_CONST_ARG", "k": imm(0, 0)}
    # g(); h(a)
    if n == 6 and mn(0) == "mov" and isreg(0, 0, "ecx") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "call" and imm(1, 0) is not None \
       and mn(2) == "mov" and isreg(2, 0, "eax") and mem3(2, 1) == ("ebp", 8, 4) \
       and mn(3) == "push" and isreg(3, 0, "eax") \
       and mn(4) == "mov" and isreg(4, 0, "ecx") and mem3(4, 1) == ("ebp", -4, 4) \
       and mn(5) == "call" and imm(5, 0) is not None:
        return {"kind": "DELEG_SEQ_ARG"}
    # g(*p); *p = imm16
    if n == 8 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "xor" and isreg(1, 0, "ecx") and isreg(1, 1, "ecx") \
       and mn(2) == "mov" and isreg(2, 0, "cx") and mem3(2, 1) \
       and mem3(2, 1)[0] == "eax" and mem3(2, 1)[1] == 0 and mem3(2, 1)[2] == 2 \
       and mn(3) == "push" and isreg(3, 0, "ecx") \
       and mn(4) == "mov" and isreg(4, 0, "ecx") and mem3(4, 1) == ("ebp", -4, 4) \
       and mn(5) == "call" and imm(5, 0) is not None \
       and mn(6) == "mov" and isreg(6, 0, "edx") and mem3(6, 1) == ("ebp", 8, 4) \
       and mn(7) == "mov" and mem3(7, 0) and mem3(7, 0)[0] == "edx" \
       and mem3(7, 0)[1] == 0 and mem3(7, 0)[2] == 2 and imm(7, 1) is not None:
        return {"kind": "DELEG_THEN_SET16", "val": imm(7, 1) & 0xffff}
    # return sub.g(0, a) & 0xff
    if n == 7 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "push" and isreg(1, 0, "eax") \
       and mn(2) == "push" and imm(2, 0) == 0 \
       and mn(3) == "mov" and isreg(3, 0, "ecx") and mem3(3, 1) == ("ebp", -4, 4) \
       and mn(4) == "add" and isreg(4, 0, "ecx") and imm(4, 1) is not None \
       and mn(5) == "call" and imm(5, 0) is not None \
       and mn(6) == "and" and isreg(6, 0, "eax") and imm(6, 1) == 0xff:
        return {"kind": "RET_SUB_AND", "k": imm(4, 1)}
    # G(this+A, K1, K2, &sym); sub.g2(); return this
    if n == 11 and mn(0) == "push" and imm(0, 0) == 0 and insns[0].size == 5 \
       and mn(1) == "push" and imm(1, 0) is not None \
       and mn(2) == "push" and imm(2, 0) is not None \
       and mn(3) == "mov" and isreg(3, 0, "eax") and mem3(3, 1) == ("ebp", -4, 4) \
       and mn(4) == "add" and isreg(4, 0, "eax") and imm(4, 1) is not None \
       and mn(5) == "push" and isreg(5, 0, "eax") \
       and mn(6) == "call" and imm(6, 0) is not None \
       and mn(7) == "mov" and isreg(7, 0, "ecx") and mem3(7, 1) == ("ebp", -4, 4) \
       and mn(8) == "add" and isreg(8, 0, "ecx") and imm(8, 1) is not None \
       and mn(9) == "call" and imm(9, 0) is not None \
       and mn(10) == "mov" and isreg(10, 0, "eax") and mem3(10, 1) == ("ebp", -4, 4):
        return {"kind": "DELEG_CTOR_SEQ", "a": imm(4, 1), "b": imm(8, 1),
                "k1": imm(2, 0), "k2": imm(1, 0)}
    # G(this, K1, K2, &sym); G(this+B, K1, K2, &sym); return this
    if n == 14 and mn(0) == "push" and imm(0, 0) == 0 and insns[0].size == 5 \
       and mn(1) == "push" and imm(1, 0) is not None \
       and mn(2) == "push" and imm(2, 0) is not None \
       and mn(3) == "mov" and isreg(3, 0, "eax") and mem3(3, 1) == ("ebp", -4, 4) \
       and mn(4) == "push" and isreg(4, 0, "eax") \
       and mn(5) == "call" and imm(5, 0) is not None \
       and mn(6) == "push" and imm(6, 0) == 0 and insns[6].size == 5 \
       and mn(7) == "push" and imm(7, 0) is not None \
       and mn(8) == "push" and imm(8, 0) is not None \
       and mn(9) == "mov" and isreg(9, 0, "ecx") and mem3(9, 1) == ("ebp", -4, 4) \
       and mn(10) == "add" and isreg(10, 0, "ecx") and imm(10, 1) is not None \
       and mn(11) == "push" and isreg(11, 0, "ecx") \
       and mn(12) == "call" and imm(12, 0) is not None \
       and mn(13) == "mov" and isreg(13, 0, "eax") and mem3(13, 1) == ("ebp", -4, 4):
        return {"kind": "DELEG_CTOR2", "b": imm(10, 1), "k1": imm(2, 0), "k2": imm(1, 0)}
    # if (v8 == a) w16++
    if n == 12 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "xor" and isreg(1, 0, "ecx") and isreg(1, 1, "ecx") \
       and mn(2) == "mov" and isreg(2, 0, "cl") and mem3(2, 1) \
       and mem3(2, 1)[0] == "eax" and mem3(2, 1)[2] == 1 \
       and mn(3) == "mov" and isreg(3, 0, "edx") and mem3(3, 1) == ("ebp", 8, 4) \
       and mn(4) == "and" and isreg(4, 0, "edx") and imm(4, 1) == 0xff \
       and mn(5) == "cmp" and isreg(5, 0, "ecx") and isreg(5, 1, "edx") \
       and mn(6) == "jne" and imm(6, 0) is not None \
       and mn(7) == "mov" and isreg(7, 0, "eax") and mem3(7, 1) == ("ebp", -4, 4) \
       and mn(8) == "mov" and isreg(8, 0, "cx") and mem3(8, 1) \
       and mem3(8, 1)[0] == "eax" and mem3(8, 1)[2] == 2 \
       and mn(9) == "add" and isreg(9, 0, "cx") and imm(9, 1) == 1 \
       and mn(10) == "mov" and isreg(10, 0, "edx") and mem3(10, 1) == ("ebp", -4, 4) \
       and mn(11) == "mov" and mem3(11, 0) and mem3(11, 0)[0] == "edx" \
       and mem3(11, 0)[2] == 2 and isreg(11, 1, "cx"):
        o1, o2 = mem3(2, 1)[1], mem3(8, 1)[1]
        return {"kind": "COND_INC_WORD", "o1": o1, "o2": o2}
    # if (v8 == K && w16 == a) z8 = V
    if n == 14 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "xor" and isreg(1, 0, "ecx") and isreg(1, 1, "ecx") \
       and mn(2) == "mov" and isreg(2, 0, "cl") and mem3(2, 1) \
       and mem3(2, 1)[0] == "eax" and mem3(2, 1)[2] == 1 and imm(2, 1) is None \
       and mn(3) == "cmp" and isreg(3, 0, "ecx") and imm(3, 1) is not None \
       and mn(4) == "jne" and imm(4, 0) is not None \
       and mn(5) == "mov" and isreg(5, 0, "edx") and mem3(5, 1) == ("ebp", -4, 4) \
       and mn(6) == "xor" and isreg(6, 0, "eax") and isreg(6, 1, "eax") \
       and mn(7) == "mov" and isreg(7, 0, "ax") and mem3(7, 1) \
       and mem3(7, 1)[0] == "edx" and mem3(7, 1)[2] == 2 \
       and mn(8) == "mov" and isreg(8, 0, "ecx") and mem3(8, 1) == ("ebp", 8, 4) \
       and mn(9) == "and" and isreg(9, 0, "ecx") and imm(9, 1) == 0xffff \
       and mn(10) == "cmp" and isreg(10, 0, "eax") and isreg(10, 1, "ecx") \
       and mn(11) == "jne" and imm(11, 0) is not None \
       and mn(12) == "mov" and isreg(12, 0, "edx") and mem3(12, 1) == ("ebp", -4, 4) \
       and mn(13) == "mov" and mem3(13, 0) and mem3(13, 0)[0] == "edx" \
       and mem3(13, 0)[2] == 1 and imm(13, 1) is not None:
        return {"kind": "IF_EQ2_SETBYTE", "o1": mem3(2, 1)[1], "k": imm(3, 1),
                "o2": mem3(7, 1)[1], "o3": mem3(13, 0)[1], "v": imm(13, 1) & 0xff}
    # return *(int*)(this+O) != K
    if n == 5 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "xor" and isreg(1, 0, "ecx") and isreg(1, 1, "ecx") \
       and mn(2) == "cmp" and mem3(2, 0) and mem3(2, 0)[0] == "eax" \
       and mem3(2, 0)[2] == 4 and imm(2, 1) is not None \
       and mn(3) == "setne" and isreg(3, 0, "cl") \
       and mn(4) == "mov" and isreg(4, 0, "eax") and isreg(4, 1, "ecx"):
        return {"kind": "INT_CMP_SETNE", "o": mem3(2, 0)[1], "k": imm(2, 1)}
    # return (a + A) % M  (M power of 2, thiscall unused)
    if n == 8 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) == 0xff \
       and mn(2) == "add" and isreg(2, 0, "eax") and imm(2, 1) is not None \
       and mn(3) == "and" and isreg(3, 0, "eax") and imm(3, 1) is not None \
       and mn(4) == "jns" and imm(4, 0) is not None \
       and mn(5) == "dec" and isreg(5, 0, "eax") \
       and mn(6) == "or" and isreg(6, 0, "eax") and imm(6, 1) is not None \
       and mn(7) == "inc" and isreg(7, 0, "eax"):
        m = (imm(3, 1) & 0x7fffffff) + 1
        if (imm(3, 1) & 0x80000000) and (imm(6, 1) & 0xffffffff) == (~(m - 1) & 0xffffffff) and (m & (m - 1)) == 0:
            return {"kind": "MOD_ARG_RET", "a": imm(2, 1), "m": m}
    # return (a % M) != 0  (M power of 2)
    if n == 10 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) == 0xff \
       and mn(2) == "and" and isreg(2, 0, "eax") and imm(2, 1) is not None \
       and mn(3) == "jns" and imm(3, 0) is not None \
       and mn(4) == "dec" and isreg(4, 0, "eax") \
       and mn(5) == "or" and isreg(5, 0, "eax") and imm(5, 1) is not None \
       and mn(6) == "inc" and isreg(6, 0, "eax") \
       and mn(7) == "neg" and isreg(7, 0, "eax") \
       and mn(8) == "sbb" and isreg(8, 0, "eax") and isreg(8, 1, "eax") \
       and mn(9) == "neg" and isreg(9, 0, "eax"):
        m = (imm(2, 1) & 0x7fffffff) + 1
        if (imm(2, 1) & 0x80000000) and (imm(5, 1) & 0xffffffff) == (~(m - 1) & 0xffffffff) and (m & (m - 1)) == 0:
            return {"kind": "MOD_ARG_BOOL", "m": m}
    # v = (v + A) % M; return 1;
    if n == 12 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "xor" and isreg(1, 0, "ecx") and isreg(1, 1, "ecx") \
       and mn(2) == "mov" and isreg(2, 0, "cl") and mem3(2, 1) \
       and mem3(2, 1)[0] == "eax" and mem3(2, 1)[2] == 1 \
       and mn(3) == "add" and isreg(3, 0, "ecx") and imm(3, 1) is not None \
       and mn(4) == "and" and isreg(4, 0, "ecx") and imm(4, 1) is not None \
       and mn(5) == "jns" and imm(5, 0) is not None \
       and mn(6) == "dec" and isreg(6, 0, "ecx") \
       and mn(7) == "or" and isreg(7, 0, "ecx") and imm(7, 1) is not None \
       and mn(8) == "inc" and isreg(8, 0, "ecx") \
       and mn(9) == "mov" and isreg(9, 0, "edx") and mem3(9, 1) == ("ebp", -4, 4) \
       and mn(10) == "mov" and mem3(10, 0) and mem3(10, 0)[0] == "edx" \
       and mem3(10, 0)[2] == 1 and isreg(10, 1, "cl") \
       and mn(11) == "mov" and isreg(11, 0, "eax") and imm(11, 1) == 1:
        o = mem3(2, 1)[1]
        if o == mem3(10, 0)[1]:
            m = (imm(4, 1) & 0x7fffffff) + 1
            if (imm(4, 1) & 0x80000000) and (imm(7, 1) & 0xffffffff) == (~(m - 1) & 0xffffffff) and (m & (m - 1)) == 0:
                return {"kind": "MOD_SET_RET1", "o": o, "a": imm(3, 1), "m": m}
    # return w > 0
    if n == 6 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "xor" and isreg(1, 0, "ecx") and isreg(1, 1, "ecx") \
       and mn(2) == "mov" and isreg(2, 0, "cx") and mem3(2, 1) \
       and mem3(2, 1)[0] == "eax" and mem3(2, 1)[2] == 2 \
       and mn(3) == "xor" and isreg(3, 0, "eax") and isreg(3, 1, "eax") \
       and mn(4) == "test" and isreg(4, 0, "ecx") and isreg(4, 1, "ecx") \
       and mn(5) == "setg" and isreg(5, 0, "al"):
        return {"kind": "GET_WORD_GT0", "o": mem3(2, 1)[1]}
    # return v != K  (char return, direct setne al)
    if n == 3 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "cmp" and mem3(1, 0) and mem3(1, 0)[0] == "eax" \
       and mem3(1, 0)[2] == 4 and imm(1, 1) is not None \
       and mn(2) == "setne" and isreg(2, 0, "al"):
        return {"kind": "CHAR_CMP_SETNE", "o": mem3(1, 0)[1], "k": imm(1, 1)}
    # x = a; if (x) y = b;
    if n == 9 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "mov" and isreg(1, 0, "ecx") and mem3(1, 1) == ("ebp", 8, 4) \
       and mn(2) == "mov" and mem3(2, 0) and mem3(2, 0)[0] == "eax" \
       and mem3(2, 0)[2] == 4 and isreg(2, 1, "ecx") \
       and mn(3) == "mov" and isreg(3, 0, "edx") and mem3(3, 1) == ("ebp", -4, 4) \
       and mn(4) == "cmp" and mem3(4, 0) and mem3(4, 0)[0] == "edx" \
       and mem3(4, 0)[2] == 4 and imm(4, 1) == 0 \
       and mn(5) == "je" and imm(5, 0) is not None \
       and mn(6) == "mov" and isreg(6, 0, "eax") and mem3(6, 1) == ("ebp", -4, 4) \
       and mn(7) == "mov" and isreg(7, 0, "ecx") and mem3(7, 1) == ("ebp", 12, 4) \
       and mn(8) == "mov" and mem3(8, 0) and mem3(8, 0)[0] == "eax" \
       and mem3(8, 0)[2] == 4 and isreg(8, 1, "ecx"):
        return {"kind": "COND_ASSIGN2", "o1": mem3(2, 0)[1], "o2": mem3(8, 0)[1]}
    # x = a; if (x) y = b; else y = z;
    if n == 14 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "mov" and isreg(1, 0, "ecx") and mem3(1, 1) == ("ebp", 8, 4) \
       and mn(2) == "mov" and mem3(2, 0) and mem3(2, 0)[0] == "eax" \
       and mem3(2, 0)[2] == 4 and isreg(2, 1, "ecx") \
       and mn(3) == "mov" and isreg(3, 0, "edx") and mem3(3, 1) == ("ebp", -4, 4) \
       and mn(4) == "cmp" and mem3(4, 0) and mem3(4, 0)[0] == "edx" \
       and mem3(4, 0)[2] == 4 and imm(4, 1) == 0 \
       and mn(5) == "je" and imm(5, 0) is not None \
       and mn(6) == "mov" and isreg(6, 0, "eax") and mem3(6, 1) == ("ebp", -4, 4) \
       and mn(7) == "mov" and isreg(7, 0, "ecx") and mem3(7, 1) == ("ebp", 12, 4) \
       and mn(8) == "mov" and mem3(8, 0) and mem3(8, 0)[0] == "eax" \
       and mem3(8, 0)[2] == 4 and isreg(8, 1, "ecx") \
       and mn(9) == "jmp" and imm(9, 0) is not None \
       and mn(10) == "mov" and isreg(10, 0, "edx") and mem3(10, 1) == ("ebp", -4, 4) \
       and mn(11) == "mov" and isreg(11, 0, "eax") and mem3(11, 1) == ("ebp", -4, 4) \
       and mn(12) == "mov" and isreg(12, 0, "ecx") and mem3(12, 1) \
       and mem3(12, 1)[0] == "eax" and mem3(12, 1)[2] == 4 \
       and mn(13) == "mov" and mem3(13, 0) and mem3(13, 0)[0] == "edx" \
       and mem3(13, 0)[2] == 4 and isreg(13, 1, "ecx"):
        return {"kind": "COND_ASSIGN_ELSE", "o1": mem3(2, 0)[1], "o2": mem3(8, 0)[1],
                "o3": mem3(12, 1)[1]}
    # if (i >= n) return 0; return a[i];
    if n == 10 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "mov" and isreg(1, 0, "ecx") and mem3(1, 1) == ("ebp", 8, 4) \
       and mn(2) == "cmp" and isreg(2, 0, "ecx") and mem3(2, 1) \
       and mem3(2, 1)[0] == "eax" and mem3(2, 1)[2] == 4 \
       and mn(3) == "jb" and imm(3, 0) is not None \
       and mn(4) == "xor" and isreg(4, 0, "eax") and isreg(4, 1, "eax") \
       and mn(5) == "jmp" and imm(5, 0) is not None \
       and mn(6) == "mov" and isreg(6, 0, "edx") and mem3(6, 1) == ("ebp", -4, 4) \
       and mn(7) == "mov" and isreg(7, 0, "eax") and mem3(7, 1) \
       and mem3(7, 1)[0] == "edx" and mem3(7, 1)[1] == 0 and mem3(7, 1)[2] == 4 \
       and mn(8) == "mov" and isreg(8, 0, "ecx") and mem3(8, 1) == ("ebp", 8, 4) \
       and mn(9) == "mov" and isreg(9, 0, "eax") and mem3(9, 1) \
       and mem3(9, 1)[0] == "eax" and mem3(9, 1)[2] == 4:
        return {"kind": "IDX_GET"}
    # if (x == K) x = V1; else x = V2;
    if n == 8 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "cmp" and mem3(1, 0) and mem3(1, 0)[0] == "eax" \
       and mem3(1, 0)[2] == 4 and imm(1, 1) is not None \
       and mn(2) == "jne" and imm(2, 0) is not None \
       and mn(3) == "mov" and isreg(3, 0, "ecx") and mem3(3, 1) == ("ebp", -4, 4) \
       and mn(4) == "mov" and mem3(4, 0) and mem3(4, 0)[0] == "ecx" \
       and mem3(4, 0)[2] == 4 and imm(4, 1) is not None \
       and mn(5) == "jmp" and imm(5, 0) is not None \
       and mn(6) == "mov" and isreg(6, 0, "edx") and mem3(6, 1) == ("ebp", -4, 4) \
       and mn(7) == "mov" and mem3(7, 0) and mem3(7, 0)[0] == "edx" \
       and mem3(7, 0)[2] == 4 and imm(7, 1) is not None:
        return {"kind": "TERNARY_SET", "o": mem3(1, 0)[1], "k": imm(1, 1),
                "v1": imm(4, 1), "v2": imm(7, 1)}
    # if (a < w2) w1 = a;
    if n == 10 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) == 0xffff \
       and mn(2) == "mov" and isreg(2, 0, "ecx") and mem3(2, 1) == ("ebp", -4, 4) \
       and mn(3) == "xor" and isreg(3, 0, "edx") and isreg(3, 1, "edx") \
       and mn(4) == "mov" and isreg(4, 0, "dx") and mem3(4, 1) \
       and mem3(4, 1)[0] == "ecx" and mem3(4, 1)[2] == 2 \
       and mn(5) == "cmp" and isreg(5, 0, "eax") and isreg(5, 1, "edx") \
       and mn(6) == "jge" and imm(6, 0) is not None \
       and mn(7) == "mov" and isreg(7, 0, "eax") and mem3(7, 1) == ("ebp", -4, 4) \
       and mn(8) == "mov" and isreg(8, 0, "cx") and mem3(8, 1) == ("ebp", 8, 2) \
       and mn(9) == "mov" and mem3(9, 0) and mem3(9, 0)[0] == "eax" \
       and mem3(9, 0)[2] == 2 and isreg(9, 1, "cx"):
        o2, o1 = mem3(4, 1)[1], mem3(9, 0)[1]
        if o1 != o2:
            return {"kind": "MIN_WORD", "o1": o1, "o2": o2}
    # if (b < K) b++;
    if n == 10 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "xor" and isreg(1, 0, "ecx") and isreg(1, 1, "ecx") \
       and mn(2) == "mov" and isreg(2, 0, "cl") and mem3(2, 1) \
       and mem3(2, 1)[0] == "eax" and mem3(2, 1)[2] == 1 \
       and mn(3) == "cmp" and isreg(3, 0, "ecx") and imm(3, 1) is not None \
       and mn(4) == "jge" and imm(4, 0) is not None \
       and mn(5) == "mov" and isreg(5, 0, "edx") and mem3(5, 1) == ("ebp", -4, 4) \
       and mn(6) == "mov" and isreg(6, 0, "al") and mem3(6, 1) \
       and mem3(6, 1)[0] == "edx" and mem3(6, 1)[2] == 1 \
       and mn(7) == "add" and isreg(7, 0, "al") and imm(7, 1) == 1 \
       and mn(8) == "mov" and isreg(8, 0, "ecx") and mem3(8, 1) == ("ebp", -4, 4) \
       and mn(9) == "mov" and mem3(9, 0) and mem3(9, 0)[0] == "ecx" \
       and mem3(9, 0)[2] == 1 and isreg(9, 1, "al"):
        o = mem3(2, 1)[1]
        if o == mem3(6, 1)[1] == mem3(9, 0)[1]:
            return {"kind": "COND_INC_BYTE_MAX", "o": o, "k": imm(3, 1)}
    # rect containment: if (x<l||x>r) return 0; if (y<t||y>b) return 0; return 1;
    if n == 21 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "mov" and isreg(1, 0, "ecx") and mem3(1, 1) == ("ebp", 8, 4) \
       and mn(2) == "cmp" and isreg(2, 0, "ecx") and mem3(2, 1) \
       and mem3(2, 1)[0] == "eax" and mem3(2, 1)[1] == 0 and mem3(2, 1)[2] == 4 \
       and mn(3) == "jl" and imm(3, 0) is not None \
       and mn(4) == "mov" and isreg(4, 0, "edx") and mem3(4, 1) == ("ebp", -4, 4) \
       and mn(5) == "mov" and isreg(5, 0, "eax") and mem3(5, 1) == ("ebp", 8, 4) \
       and mn(6) == "cmp" and isreg(6, 0, "eax") and mem3(6, 1) \
       and mem3(6, 1)[0] == "edx" and mem3(6, 1)[2] == 4 \
       and mn(7) == "jle" and imm(7, 0) is not None \
       and mn(8) == "xor" and isreg(8, 0, "eax") and isreg(8, 1, "eax") \
       and mn(9) == "jmp" and imm(9, 0) is not None \
       and mn(10) == "mov" and isreg(10, 0, "ecx") and mem3(10, 1) == ("ebp", -4, 4) \
       and mn(11) == "mov" and isreg(11, 0, "edx") and mem3(11, 1) == ("ebp", 12, 4) \
       and mn(12) == "cmp" and isreg(12, 0, "edx") and mem3(12, 1) \
       and mem3(12, 1)[0] == "ecx" and mem3(12, 1)[2] == 4 \
       and mn(13) == "jl" and imm(13, 0) is not None \
       and mn(14) == "mov" and isreg(14, 0, "eax") and mem3(14, 1) == ("ebp", -4, 4) \
       and mn(15) == "mov" and isreg(15, 0, "ecx") and mem3(15, 1) == ("ebp", 12, 4) \
       and mn(16) == "cmp" and isreg(16, 0, "ecx") and mem3(16, 1) \
       and mem3(16, 1)[0] == "eax" and mem3(16, 1)[2] == 4 \
       and mn(17) == "jle" and imm(17, 0) is not None \
       and mn(18) == "xor" and isreg(18, 0, "eax") and isreg(18, 1, "eax") \
       and mn(19) == "jmp" and imm(19, 0) is not None \
       and mn(20) == "mov" and isreg(20, 0, "eax") and imm(20, 1) == 1:
        return {"kind": "RANGE_BOOL2", "l": mem3(2, 1)[1], "r": mem3(6, 1)[1],
                "t": mem3(12, 1)[1], "b": mem3(16, 1)[1]}
    # if (a) b |= V; else b &= ~V;
    if n == 15 and mn(0) == "cmp" and mem3(0, 0) and mem3(0, 0)[0] == "ebp" \
       and mem3(0, 0)[1] == 8 and mem3(0, 0)[2] == 4 and imm(0, 1) == 0 \
       and mn(1) == "je" and imm(1, 0) is not None \
       and mn(2) == "mov" and isreg(2, 0, "eax") and mem3(2, 1) == ("ebp", -4, 4) \
       and mn(3) == "xor" and isreg(3, 0, "ecx") and isreg(3, 1, "ecx") \
       and mn(4) == "mov" and isreg(4, 0, "cl") and mem3(4, 1) \
       and mem3(4, 1)[0] == "eax" and mem3(4, 1)[2] == 1 \
       and mn(5) == "or" and isreg(5, 0, "ecx") and imm(5, 1) is not None \
       and mn(6) == "mov" and isreg(6, 0, "edx") and mem3(6, 1) == ("ebp", -4, 4) \
       and mn(7) == "mov" and mem3(7, 0) and mem3(7, 0)[0] == "edx" \
       and mem3(7, 0)[2] == 1 and isreg(7, 1, "cl") \
       and mn(8) == "jmp" and imm(8, 0) is not None \
       and mn(9) == "mov" and isreg(9, 0, "eax") and mem3(9, 1) == ("ebp", -4, 4) \
       and mn(10) == "xor" and isreg(10, 0, "ecx") and isreg(10, 1, "ecx") \
       and mn(11) == "mov" and isreg(11, 0, "cl") and mem3(11, 1) \
       and mem3(11, 1)[0] == "eax" and mem3(11, 1)[2] == 1 \
       and mn(12) == "and" and isreg(12, 0, "ecx") and imm(12, 1) is not None \
       and mn(13) == "mov" and isreg(13, 0, "edx") and mem3(13, 1) == ("ebp", -4, 4) \
       and mn(14) == "mov" and mem3(14, 0) and mem3(14, 0)[0] == "edx" \
       and mem3(14, 0)[2] == 1 and isreg(14, 1, "cl"):
        o = mem3(4, 1)[1]
        v = imm(5, 1)
        if o == mem3(7, 0)[1] == mem3(11, 1)[1] == mem3(14, 0)[1] \
           and v > 0 and (imm(12, 1) & 0xffffffff) == ((~v) & 0xffffffff):
            return {"kind": "SETBIT_COND", "o": o, "v": v}
    # if (x<0||y<0) return 0; if ((unsigned)x>n-SV||(unsigned)y>m-SV) return 0; return 1;
    if n == 19 and mn(0) == "cmp" and mem3(0, 0) == ("ebp", 8, 4) and imm(0, 1) == 0 \
       and mn(1) == "jl" and imm(1, 0) is not None \
       and mn(2) == "cmp" and mem3(2, 0) == ("ebp", 12, 4) and imm(2, 1) == 0 \
       and mn(3) == "jge" and imm(3, 0) is not None \
       and mn(4) == "xor" and isreg(4, 0, "eax") and isreg(4, 1, "eax") \
       and mn(5) == "jmp" and imm(5, 0) is not None \
       and mn(6) == "mov" and isreg(6, 0, "eax") and mem3(6, 1) == ("ebp", -4, 4) \
       and mn(7) == "mov" and isreg(7, 0, "ecx") and mem3(7, 1) \
       and mem3(7, 1)[0] == "eax" and mem3(7, 1)[2] == 4 \
       and mn(8) == "sub" and isreg(8, 0, "ecx") and imm(8, 1) is not None \
       and mn(9) == "cmp" and mem3(9, 0) == ("ebp", 8, 4) and isreg(9, 1, "ecx") \
       and mn(10) == "ja" and imm(10, 0) is not None \
       and mn(11) == "mov" and isreg(11, 0, "edx") and mem3(11, 1) == ("ebp", -4, 4) \
       and mn(12) == "mov" and isreg(12, 0, "eax") and mem3(12, 1) \
       and mem3(12, 1)[0] == "edx" and mem3(12, 1)[2] == 4 \
       and mn(13) == "sub" and isreg(13, 0, "eax") and imm(13, 1) == imm(8, 1) \
       and mn(14) == "cmp" and mem3(14, 0) == ("ebp", 12, 4) and isreg(14, 1, "eax") \
       and mn(15) == "jbe" and imm(15, 0) is not None \
       and mn(16) == "xor" and isreg(16, 0, "eax") and isreg(16, 1, "eax") \
       and mn(17) == "jmp" and imm(17, 0) is not None \
       and mn(18) == "mov" and isreg(18, 0, "eax") and imm(18, 1) == 1:
        return {"kind": "BOUNDS_SIGNED", "n": mem3(7, 1)[1], "m": mem3(12, 1)[1], "sv": imm(8, 1)}
    # if (b == K) return 0; return gArr[b].v;
    if n == 12 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "xor" and isreg(1, 0, "ecx") and isreg(1, 1, "ecx") \
       and mn(2) == "mov" and isreg(2, 0, "cl") and mem3(2, 1) \
       and mem3(2, 1)[0] == "eax" and mem3(2, 1)[2] == 1 \
       and mn(3) == "cmp" and isreg(3, 0, "ecx") and imm(3, 1) is not None \
       and mn(4) == "jne" and imm(4, 0) is not None \
       and mn(5) == "xor" and isreg(5, 0, "eax") and isreg(5, 1, "eax") \
       and mn(6) == "jmp" and imm(6, 0) is not None \
       and mn(7) == "mov" and isreg(7, 0, "edx") and mem3(7, 1) == ("ebp", -4, 4) \
       and mn(8) == "xor" and isreg(8, 0, "eax") and isreg(8, 1, "eax") \
       and mn(9) == "mov" and isreg(9, 0, "al") and mem3(9, 1) \
       and mem3(9, 1)[0] == "edx" and mem3(9, 1)[2] == 1 \
       and mem3(9, 1)[1] == mem3(2, 1)[1] \
       and mn(10) == "imul" and isreg(10, 0, "eax") and isreg(10, 1, "eax") and imm(10, 2) is not None \
       and mn(11) == "mov" and isreg(11, 0, "eax") and mem3(11, 1) \
       and mem3(11, 1)[0] == "eax" and mem3(11, 1)[2] == 4:
        return {"kind": "ARRAY_GET_BYTE_IDX", "o": mem3(2, 1)[1], "k": imm(3, 1), "stride": imm(10, 2)}
    # if (i < n) return i*stride + base; return 0;
    if n == 11 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "mov" and isreg(1, 0, "ecx") and mem3(1, 1) == ("ebp", 8, 4) \
       and mn(2) == "cmp" and isreg(2, 0, "ecx") and mem3(2, 1) \
       and mem3(2, 1)[0] == "eax" and mem3(2, 1)[2] == 4 \
       and mn(3) == "jae" and imm(3, 0) is not None \
       and mn(4) == "mov" and isreg(4, 0, "edx") and mem3(4, 1) == ("ebp", -4, 4) \
       and mn(5) == "mov" and isreg(5, 0, "eax") and mem3(5, 1) == ("ebp", 8, 4) \
       and mn(6) == "imul" and isreg(6, 0, "eax") and mem3(6, 1) \
       and mem3(6, 1)[0] == "edx" and mem3(6, 1)[2] == 4 \
       and mn(7) == "mov" and isreg(7, 0, "ecx") and mem3(7, 1) == ("ebp", -4, 4) \
       and mn(8) == "add" and isreg(8, 0, "eax") and mem3(8, 1) \
       and mem3(8, 1)[0] == "ecx" and mem3(8, 1)[2] == 4 \
       and mn(9) == "jmp" and imm(9, 0) is not None \
       and mn(10) == "xor" and isreg(10, 0, "eax") and isreg(10, 1, "eax"):
        return {"kind": "IDX_MUL_ADD", "n": mem3(2, 1)[1], "so": mem3(6, 1)[1], "bo": mem3(8, 1)[1]}
    # if (!p) return 0; return w & K;
    if n == 10 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "cmp" and mem3(1, 0) and mem3(1, 0)[0] == "eax" \
       and mem3(1, 0)[2] == 4 and imm(1, 1) == 0 \
       and mn(2) == "jne" and imm(2, 0) is not None \
       and mn(3) == "xor" and isreg(3, 0, "eax") and isreg(3, 1, "eax") \
       and mn(4) == "jmp" and imm(4, 0) is not None \
       and mn(5) == "mov" and isreg(5, 0, "ecx") and mem3(5, 1) == ("ebp", -4, 4) \
       and mn(6) == "xor" and isreg(6, 0, "edx") and isreg(6, 1, "edx") \
       and mn(7) == "mov" and isreg(7, 0, "dx") and mem3(7, 1) \
       and mem3(7, 1)[0] == "ecx" and mem3(7, 1)[2] == 2 \
       and mn(8) == "mov" and isreg(8, 0, "eax") and isreg(8, 1, "edx") \
       and mn(9) == "and" and isreg(9, 0, "eax") and imm(9, 1) is not None:
        return {"kind": "GUARD_WORD_AND", "g": mem3(1, 0)[1], "w": mem3(7, 1)[1], "k": imm(9, 1)}
    # if (!p) return 0; return p->v;
    if n == 8 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "cmp" and mem3(1, 0) and mem3(1, 0)[0] == "eax" \
       and mem3(1, 0)[2] == 4 and imm(1, 1) == 0 \
       and mn(2) == "jne" and imm(2, 0) is not None \
       and mn(3) == "xor" and isreg(3, 0, "eax") and isreg(3, 1, "eax") \
       and mn(4) == "jmp" and imm(4, 0) is not None \
       and mn(5) == "mov" and isreg(5, 0, "ecx") and mem3(5, 1) == ("ebp", -4, 4) \
       and mn(6) == "mov" and isreg(6, 0, "edx") and mem3(6, 1) \
       and mem3(6, 1)[0] == "ecx" and mem3(6, 1)[2] == 4 \
       and mn(7) == "mov" and isreg(7, 0, "eax") and mem3(7, 1) \
       and mem3(7, 1)[0] == "edx" and mem3(7, 1)[2] == 4:
        return {"kind": "GUARD_PTR_GET", "g": mem3(1, 0)[1], "p": mem3(6, 1)[1], "o": mem3(7, 1)[1]}
    # if (i >= K) return 0; return &arr[i];
    if n == 11 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) == 0xff \
       and mn(2) == "cmp" and isreg(2, 0, "eax") and imm(2, 1) is not None \
       and mn(3) == "jl" and imm(3, 0) is not None \
       and mn(4) == "xor" and isreg(4, 0, "eax") and isreg(4, 1, "eax") \
       and mn(5) == "jmp" and imm(5, 0) is not None \
       and mn(6) == "mov" and isreg(6, 0, "ecx") and mem3(6, 1) == ("ebp", 8, 4) \
       and mn(7) == "and" and isreg(7, 0, "ecx") and imm(7, 1) == 0xff \
       and mn(8) == "imul" and isreg(8, 0, "ecx") and isreg(8, 1, "ecx") and imm(8, 2) is not None \
       and mn(9) == "mov" and isreg(9, 0, "edx") and mem3(9, 1) == ("ebp", -4, 4) \
       and mn(10) == "lea" and isreg(10, 0, "eax") and mem3(10, 1) \
       and mem3(10, 1)[0] == "edx":
        return {"kind": "GUARD_IDX_ADDR", "k": imm(2, 1), "stride": imm(8, 2), "off": mem3(10, 1)[1]}
    # if (!p) return 0; return b[i] & K;
    if n == 11 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "cmp" and mem3(1, 0) and mem3(1, 0)[0] == "eax" \
       and mem3(1, 0)[2] == 4 and imm(1, 1) == 0 \
       and mn(2) == "jne" and imm(2, 0) is not None \
       and mn(3) == "xor" and isreg(3, 0, "eax") and isreg(3, 1, "eax") \
       and mn(4) == "jmp" and imm(4, 0) is not None \
       and mn(5) == "mov" and isreg(5, 0, "ecx") and mem3(5, 1) == ("ebp", 8, 4) \
       and mn(6) == "and" and isreg(6, 0, "ecx") and imm(6, 1) == 0xff \
       and mn(7) == "mov" and isreg(7, 0, "edx") and mem3(7, 1) == ("ebp", -4, 4) \
       and mn(8) == "xor" and isreg(8, 0, "eax") and isreg(8, 1, "eax") \
       and mn(9) == "mov" and isreg(9, 0, "al") and mem3(9, 1) \
       and mem3(9, 1)[0] == "edx" and mem3(9, 1)[2] == 1 \
       and mn(10) == "and" and isreg(10, 0, "eax") and imm(10, 1) is not None:
        return {"kind": "GUARD_BYTE_IDX_AND", "g": mem3(1, 0)[1], "a": mem3(9, 1)[1], "k": imm(10, 1)}
    # if (!p) return 0; if (!p->next) return 0; p = p->next; return 1;
    if n == 17 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "cmp" and mem3(1, 0) and mem3(1, 0)[0] == "eax" \
       and mem3(1, 0)[2] == 4 and imm(1, 1) == 0 \
       and mn(2) == "jne" and imm(2, 0) is not None \
       and mn(3) == "xor" and isreg(3, 0, "al") and isreg(3, 1, "al") \
       and mn(4) == "jmp" and imm(4, 0) is not None \
       and mn(5) == "mov" and isreg(5, 0, "ecx") and mem3(5, 1) == ("ebp", -4, 4) \
       and mn(6) == "mov" and isreg(6, 0, "edx") and mem3(6, 1) \
       and mem3(6, 1)[0] == "ecx" and mem3(6, 1)[2] == 4 \
       and mn(7) == "cmp" and mem3(7, 0) and mem3(7, 0)[0] == "edx" \
       and mem3(7, 0)[2] == 4 and imm(7, 1) == 0 \
       and mn(8) == "jne" and imm(8, 0) is not None \
       and mn(9) == "xor" and isreg(9, 0, "al") and isreg(9, 1, "al") \
       and mn(10) == "jmp" and imm(10, 0) is not None \
       and mn(11) == "mov" and isreg(11, 0, "eax") and mem3(11, 1) == ("ebp", -4, 4) \
       and mn(12) == "mov" and isreg(12, 0, "ecx") and mem3(12, 1) \
       and mem3(12, 1)[0] == "eax" and mem3(12, 1)[2] == 4 \
       and mn(13) == "mov" and isreg(13, 0, "edx") and mem3(13, 1) == ("ebp", -4, 4) \
       and mn(14) == "mov" and isreg(14, 0, "eax") and mem3(14, 1) \
       and mem3(14, 1)[0] == "ecx" and mem3(14, 1)[2] == 4 \
       and mn(15) == "mov" and mem3(15, 0) and mem3(15, 0)[0] == "edx" \
       and mem3(15, 0)[2] == 4 and isreg(15, 1, "eax") \
       and mn(16) == "mov" and isreg(16, 0, "al") and imm(16, 1) == 1:
        p, o2 = mem3(1, 0)[1], mem3(7, 0)[1]
        if mem3(6, 1)[1] == p and mem3(12, 1)[1] == p and mem3(14, 1)[1] == o2 and mem3(15, 0)[1] == p:
            return {"kind": "LIST_ADVANCE", "p": p, "o2": o2}
    # if (va > vb) va = vb; if (va == 0) va = 1;
    if n == 19 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "xor" and isreg(1, 0, "ecx") and isreg(1, 1, "ecx") \
       and mn(2) == "mov" and isreg(2, 0, "cx") and mem3(2, 1) \
       and mem3(2, 1)[0] == "eax" and mem3(2, 1)[2] == 2 \
       and mn(3) == "mov" and isreg(3, 0, "edx") and mem3(3, 1) == ("ebp", -4, 4) \
       and mn(4) == "xor" and isreg(4, 0, "eax") and isreg(4, 1, "eax") \
       and mn(5) == "mov" and isreg(5, 0, "ax") and mem3(5, 1) \
       and mem3(5, 1)[0] == "edx" and mem3(5, 1)[2] == 2 \
       and mn(6) == "cmp" and isreg(6, 0, "ecx") and isreg(6, 1, "eax") \
       and mn(7) == "jle" and imm(7, 0) is not None \
       and mn(8) == "mov" and isreg(8, 0, "ecx") and mem3(8, 1) == ("ebp", -4, 4) \
       and mn(9) == "mov" and isreg(9, 0, "edx") and mem3(9, 1) == ("ebp", -4, 4) \
       and mn(10) == "mov" and isreg(10, 0, "ax") and mem3(10, 1) \
       and mem3(10, 1)[0] == "edx" and mem3(10, 1)[2] == 2 \
       and mn(11) == "mov" and mem3(11, 0) and mem3(11, 0)[0] == "ecx" \
       and mem3(11, 0)[2] == 2 and isreg(11, 1, "ax") \
       and mn(12) == "mov" and isreg(12, 0, "ecx") and mem3(12, 1) == ("ebp", -4, 4) \
       and mn(13) == "xor" and isreg(13, 0, "edx") and isreg(13, 1, "edx") \
       and mn(14) == "mov" and isreg(14, 0, "dx") and mem3(14, 1) \
       and mem3(14, 1)[0] == "ecx" and mem3(14, 1)[2] == 2 \
       and mn(15) == "test" and isreg(15, 0, "edx") and isreg(15, 1, "edx") \
       and mn(16) == "jne" and imm(16, 0) is not None \
       and mn(17) == "mov" and isreg(17, 0, "eax") and mem3(17, 1) == ("ebp", -4, 4) \
       and mn(18) == "mov" and mem3(18, 0) and mem3(18, 0)[0] == "eax" \
       and mem3(18, 0)[2] == 2 and imm(18, 1) == 1:
        a, b = mem3(2, 1)[1], mem3(5, 1)[1]
        if mem3(10, 1)[1] == b and mem3(11, 0)[1] == a and mem3(14, 1)[1] == a and mem3(18, 0)[1] == a:
            return {"kind": "WORD_MIN_FLOOR", "a": a, "b": b}
    # if (w >= a) w -= a; else w = 0;
    if n == 18 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "xor" and isreg(1, 0, "ecx") and isreg(1, 1, "ecx") \
       and mn(2) == "mov" and isreg(2, 0, "cx") and mem3(2, 1) \
       and mem3(2, 1)[0] == "eax" and mem3(2, 1)[2] == 2 \
       and mn(3) == "mov" and isreg(3, 0, "edx") and mem3(3, 1) == ("ebp", 8, 4) \
       and mn(4) == "and" and isreg(4, 0, "edx") and imm(4, 1) == 0xffff \
       and mn(5) == "cmp" and isreg(5, 0, "ecx") and isreg(5, 1, "edx") \
       and mn(6) == "jl" and imm(6, 0) is not None \
       and mn(7) == "mov" and isreg(7, 0, "eax") and mem3(7, 1) == ("ebp", 8, 4) \
       and mn(8) == "and" and isreg(8, 0, "eax") and imm(8, 1) == 0xffff \
       and mn(9) == "mov" and isreg(9, 0, "ecx") and mem3(9, 1) == ("ebp", -4, 4) \
       and mn(10) == "xor" and isreg(10, 0, "edx") and isreg(10, 1, "edx") \
       and mn(11) == "mov" and isreg(11, 0, "dx") and mem3(11, 1) \
       and mem3(11, 1)[0] == "ecx" and mem3(11, 1)[2] == 2 \
       and mn(12) == "sub" and isreg(12, 0, "edx") and isreg(12, 1, "eax") \
       and mn(13) == "mov" and isreg(13, 0, "eax") and mem3(13, 1) == ("ebp", -4, 4) \
       and mn(14) == "mov" and mem3(14, 0) and mem3(14, 0)[0] == "eax" \
       and mem3(14, 0)[2] == 2 and isreg(14, 1, "dx") \
       and mn(15) == "jmp" and imm(15, 0) is not None \
       and mn(16) == "mov" and isreg(16, 0, "ecx") and mem3(16, 1) == ("ebp", -4, 4) \
       and mn(17) == "mov" and mem3(17, 0) and mem3(17, 0)[0] == "ecx" \
       and mem3(17, 0)[2] == 2 and imm(17, 1) == 0:
        o = mem3(2, 1)[1]
        if mem3(11, 1)[1] == o and mem3(14, 0)[1] == o and mem3(17, 0)[1] == o:
            return {"kind": "WORD_SAT_SUB", "o": o}
    # dst = src; return dst != 0;
    if n == 7 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "mov" and isreg(1, 0, "ecx") and mem3(1, 1) == ("ebp", -4, 4) \
       and mn(2) == "mov" and isreg(2, 0, "edx") and mem3(2, 1) \
       and mem3(2, 1)[0] == "ecx" and mem3(2, 1)[2] == 4 \
       and mn(3) == "mov" and mem3(3, 0) and mem3(3, 0)[0] == "eax" \
       and mem3(3, 0)[2] == 4 and isreg(3, 1, "edx") \
       and mn(4) == "mov" and isreg(4, 0, "eax") and mem3(4, 1) == ("ebp", -4, 4) \
       and mn(5) == "cmp" and mem3(5, 0) and mem3(5, 0)[0] == "eax" \
       and mem3(5, 0)[2] == 4 and imm(5, 1) == 0 \
       and mn(6) == "setne" and isreg(6, 0, "al"):
        src, dst = mem3(2, 1)[1], mem3(3, 0)[1]
        if mem3(5, 0)[1] == dst:
            return {"kind": "COPY_TEST", "src": src, "dst": dst}
    # if (p) G(p); h();
    if n == 10 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "cmp" and mem3(1, 0) and mem3(1, 0)[0] == "eax" \
       and mem3(1, 0)[2] == 4 and imm(1, 1) == 0 \
       and mn(2) == "je" and imm(2, 0) is not None \
       and mn(3) == "mov" and isreg(3, 0, "ecx") and mem3(3, 1) == ("ebp", -4, 4) \
       and mn(4) == "mov" and isreg(4, 0, "edx") and mem3(4, 1) \
       and mem3(4, 1)[0] == "ecx" and mem3(4, 1)[2] == 4 \
       and mn(5) == "push" and isreg(5, 0, "edx") \
       and mn(6) == "call" \
       and mn(7) == "add" and isreg(7, 0, "esp") and imm(7, 1) == 4 \
       and mn(8) == "mov" and isreg(8, 0, "ecx") and mem3(8, 1) == ("ebp", -4, 4) \
       and mn(9) == "call":
        o = mem3(1, 0)[1]
        if mem3(4, 1)[1] == o:
            off = 0
            offs = []
            for x in insns:
                offs.append(off)
                off += x.size
            hi = imm(2, 0) == off
            return {"kind": "GUARD_CALL_THEN_CALL", "o": o, "hi": hi}
    # if (a != v) { v = a; h(); }
    if n == 9 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "mov" and isreg(1, 0, "ecx") and mem3(1, 1) == ("ebp", 8, 4) \
       and mn(2) == "cmp" and isreg(2, 0, "ecx") and mem3(2, 1) \
       and mem3(2, 1)[0] == "eax" and mem3(2, 1)[2] == 4 \
       and mn(3) == "je" and imm(3, 0) is not None \
       and mn(4) == "mov" and isreg(4, 0, "edx") and mem3(4, 1) == ("ebp", -4, 4) \
       and mn(5) == "mov" and isreg(5, 0, "eax") and mem3(5, 1) == ("ebp", 8, 4) \
       and mn(6) == "mov" and mem3(6, 0) and mem3(6, 0)[0] == "edx" \
       and mem3(6, 0)[2] == 4 and isreg(6, 1, "eax") \
       and mn(7) == "mov" and isreg(7, 0, "ecx") and mem3(7, 1) == ("ebp", -4, 4) \
       and mn(8) == "call":
        o = mem3(2, 1)[1]
        if mem3(6, 0)[1] == o:
            return {"kind": "SET_IF_CHANGED_CALL", "o": o}
    # return (g() & M) == K;
    if n == 7 and mn(0) == "mov" and isreg(0, 0, "ecx") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "call" \
       and mn(2) == "and" and isreg(2, 0, "eax") and imm(2, 1) is not None \
       and mn(3) == "xor" and isreg(3, 0, "ecx") and isreg(3, 1, "ecx") \
       and mn(4) == "cmp" and isreg(4, 0, "eax") and imm(4, 1) is not None \
       and mn(5) == "sete" and isreg(5, 0, "cl") \
       and mn(6) == "mov" and isreg(6, 0, "eax") and isreg(6, 1, "ecx"):
        return {"kind": "CALL_CMP_SETE", "m": imm(2, 1), "k": imm(4, 1)}
    # if (a != w) { w = a; h(); }  (word)
    if n == 12 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) == 0xffff \
       and mn(2) == "mov" and isreg(2, 0, "ecx") and mem3(2, 1) == ("ebp", -4, 4) \
       and mn(3) == "xor" and isreg(3, 0, "edx") and isreg(3, 1, "edx") \
       and mn(4) == "mov" and isreg(4, 0, "dx") and mem3(4, 1) \
       and mem3(4, 1)[0] == "ecx" and mem3(4, 1)[2] == 2 \
       and mn(5) == "cmp" and isreg(5, 0, "eax") and isreg(5, 1, "edx") \
       and mn(6) == "je" and imm(6, 0) is not None \
       and mn(7) == "mov" and isreg(7, 0, "eax") and mem3(7, 1) == ("ebp", -4, 4) \
       and mn(8) == "mov" and isreg(8, 0, "cx") and mem3(8, 1) == ("ebp", 8, 2) \
       and mn(9) == "mov" and mem3(9, 0) and mem3(9, 0)[0] == "eax" \
       and mem3(9, 0)[2] == 2 and isreg(9, 1, "cx") \
       and mn(10) == "mov" and isreg(10, 0, "ecx") and mem3(10, 1) == ("ebp", -4, 4) \
       and mn(11) == "call":
        o = mem3(4, 1)[1]
        if mem3(9, 0)[1] == o:
            return {"kind": "SET_IF_CHANGED_CALL_WORD", "o": o}
    # if (i < K) fn(&arr[i]);  (stdcall fn ptr)
    if n == 11 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 8, 4) \
       and mn(1) == "and" and isreg(1, 0, "eax") and imm(1, 1) == 0xff \
       and mn(2) == "cmp" and isreg(2, 0, "eax") and imm(2, 1) is not None \
       and mn(3) == "jge" and imm(3, 0) is not None \
       and mn(4) == "mov" and isreg(4, 0, "ecx") and mem3(4, 1) == ("ebp", 8, 4) \
       and mn(5) == "and" and isreg(5, 0, "ecx") and imm(5, 1) == 0xff \
       and mn(6) == "imul" and isreg(6, 0, "ecx") and isreg(6, 1, "ecx") and imm(6, 2) is not None \
       and mn(7) == "mov" and isreg(7, 0, "edx") and mem3(7, 1) == ("ebp", -4, 4) \
       and mn(8) == "lea" and isreg(8, 0, "eax") and mem3(8, 1) and mem3(8, 1)[0] == "edx" \
       and mn(9) == "push" and isreg(9, 0, "eax") \
       and mn(10) == "call" and imm(10, 0) is None:
        return {"kind": "GUARD_IDX_CALL", "k": imm(2, 1), "stride": imm(6, 2), "off": mem3(8, 1)[1]}
    # h(0); if (a == 0) v = 0; else v = 1; h(0);
    if n == 13 and mn(0) == "push" and imm(0, 0) == 0 \
       and mn(1) == "mov" and isreg(1, 0, "ecx") and mem3(1, 1) == ("ebp", -4, 4) \
       and mn(2) == "call" \
       and mn(3) == "cmp" and mem3(3, 0) == ("ebp", 8, 4) and imm(3, 1) == 0 \
       and mn(4) == "jne" and imm(4, 0) is not None \
       and mn(5) == "mov" and isreg(5, 0, "eax") and mem3(5, 1) == ("ebp", -4, 4) \
       and mn(6) == "mov" and mem3(6, 0) and mem3(6, 0)[0] == "eax" \
       and mem3(6, 0)[2] == 4 and imm(6, 1) == 0 \
       and mn(7) == "jmp" and imm(7, 0) is not None \
       and mn(8) == "mov" and isreg(8, 0, "ecx") and mem3(8, 1) == ("ebp", -4, 4) \
       and mn(9) == "mov" and mem3(9, 0) and mem3(9, 0)[0] == "ecx" \
       and mem3(9, 0)[2] == 4 and imm(9, 1) == 1 \
       and mn(10) == "push" and imm(10, 0) == 0 \
       and mn(11) == "mov" and isreg(11, 0, "ecx") and mem3(11, 1) == ("ebp", -4, 4) \
       and mn(12) == "call":
        o = mem3(6, 0)[1]
        if mem3(9, 0)[1] == o:
            return {"kind": "CALL_SET_BOOL_CALL", "o": o}
    # if (!p4) p8->g(a); else p4->h(a);
    if n == 14 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", -4, 4) \
       and mn(1) == "cmp" and mem3(1, 0) and mem3(1, 0)[0] == "eax" \
       and mem3(1, 0)[2] == 4 and imm(1, 1) == 0 \
       and mn(2) == "jne" and imm(2, 0) is not None \
       and mn(3) == "mov" and isreg(3, 0, "cl") and mem3(3, 1) == ("ebp", 8, 1) \
       and mn(4) == "push" and isreg(4, 0, "ecx") \
       and mn(5) == "mov" and isreg(5, 0, "edx") and mem3(5, 1) == ("ebp", -4, 4) \
       and mn(6) == "mov" and isreg(6, 0, "ecx") and mem3(6, 1) \
       and mem3(6, 1)[0] == "edx" and mem3(6, 1)[2] == 4 \
       and mn(7) == "call" \
       and mn(8) == "jmp" and imm(8, 0) is not None \
       and mn(9) == "mov" and isreg(9, 0, "al") and mem3(9, 1) == ("ebp", 8, 1) \
       and mn(10) == "push" and isreg(10, 0, "eax") \
       and mn(11) == "mov" and isreg(11, 0, "ecx") and mem3(11, 1) == ("ebp", -4, 4) \
       and mn(12) == "mov" and isreg(12, 0, "ecx") and mem3(12, 1) \
       and mem3(12, 1)[0] == "ecx" and mem3(12, 1)[2] == 4 \
       and mn(13) == "call":
        p4, p8 = mem3(1, 0)[1], mem3(6, 1)[1]
        if mem3(12, 1)[1] == p4:
            return {"kind": "PTR_BRANCH_CALL", "p4": p4, "p8": p8}
    # if (sub.g(a, b)) { w++; return 1; } return 0;
    if n == 18 and mn(0) == "mov" and isreg(0, 0, "eax") and mem3(0, 1) == ("ebp", 12, 4) \
       and mn(1) == "push" and isreg(1, 0, "eax") \
       and mn(2) == "mov" and isreg(2, 0, "ecx") and mem3(2, 1) == ("ebp", 8, 4) \
       and mn(3) == "push" and isreg(3, 0, "ecx") \
       and mn(4) == "mov" and isreg(4, 0, "ecx") and mem3(4, 1) == ("ebp", -4, 4) \
       and mn(5) == "add" and isreg(5, 0, "ecx") and imm(5, 1) is not None \
       and mn(6) == "call" \
       and mn(7) == "and" and isreg(7, 0, "eax") and imm(7, 1) == 0xff \
       and mn(8) == "test" and isreg(8, 0, "eax") and isreg(8, 1, "eax") \
       and mn(9) == "je" and imm(9, 0) is not None \
       and mn(10) == "mov" and isreg(10, 0, "edx") and mem3(10, 1) == ("ebp", -4, 4) \
       and mn(11) == "mov" and isreg(11, 0, "ax") and mem3(11, 1) \
       and mem3(11, 1)[0] == "edx" and mem3(11, 1)[2] == 2 \
       and mn(12) == "add" and isreg(12, 0, "ax") and imm(12, 1) == 1 \
       and mn(13) == "mov" and isreg(13, 0, "ecx") and mem3(13, 1) == ("ebp", -4, 4) \
       and mn(14) == "mov" and mem3(14, 0) and mem3(14, 0)[0] == "ecx" \
       and mem3(14, 0)[2] == 2 and isreg(14, 1, "ax") \
       and mn(15) == "mov" and isreg(15, 0, "eax") and imm(15, 1) == 1 \
       and mn(16) == "jmp" and imm(16, 0) is not None \
       and mn(17) == "xor" and isreg(17, 0, "eax") and isreg(17, 1, "eax"):
        w = mem3(11, 1)[1]
        if mem3(14, 0)[1] == w:
            return {"kind": "SUB_CALL_INC_RET", "sub": imm(5, 1), "w": w}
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


CC_OP = {"SETE": "==", "SETNE": "!=", "SETL": "<", "SETG": ">", "SETLE": "<=", "SETGE": ">=",
         "SETB": "<", "SETA": ">", "SETBE": "<=", "SETAE": ">="}
CC_UNS = {"SETB", "SETA", "SETBE", "SETAE"}

TYPE = {
    "GET_DWORD": "int", "GET_WORD": "unsigned short", "GET_BYTE": "char",    "SET_BYTE_C": "char", "SET_WORD_C": "unsigned short", "SET_DWORD_C": "int",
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
    c2 = classify2(insns)
    if c2 is not None:
        c2["ea"] = ea
        if epi == b"\x8b\xe5\x5d\xc3":
            c2["retn"] = 0
        elif len(epi) == 6 and epi[3] == 0xC2:
            c2["retn"] = int.from_bytes(epi[4:6], "little")
        else:
            continue
        specs.append(c2)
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
def padx(off):
    return "" if off == 0 else "char p[%d]; " % off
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
    if k == "DELEG_SEQ_K":
        lines.append("static int t%d_a, t%d_b;" % (idx, idx))
        lines.append("struct S%d { void g(); void h(int, int, void*, void*); void f(int a); };" % idx)
        lines.append("void S%d::f(int a) { g(); h(a, %d, &t%d_a, &t%d_b); }" % (idx, s["k"], idx, idx))
        continue
    if k == "DELEG_ARG_THIS":
        lines.append("struct S%d;" % idx)
        lines.append("struct C%d { void g(S%d* s, int k); };" % (idx, idx))
        lines.append("struct S%d { void f(C%d* a0); };" % (idx, idx))
        lines.append("void S%d::f(C%d* a0) { a0->g(this, %d); }" % (idx, idx, s["k"]))
        continue
    if k in ("DELEG_SUB_ARG16", "DELEG_PTR_ARG16"):
        decl = "C%d sub;" % idx if k == "DELEG_SUB_ARG16" else "C%d* p;" % idx
        expr = "sub.g(a)" if k == "DELEG_SUB_ARG16" else "p->g(a)"
        lines.append("struct C%d { void g(unsigned short a); };" % idx)
        lines.append("struct S%d { char p%d[%d]; %s void f(unsigned short a); };" % (idx, idx, s["k"], decl))
        lines.append("void S%d::f(unsigned short a) { %s; }" % (idx, expr))
        continue
    if k == "DELEG_PTR_ARG32":
        lines.append("struct C%d { void g(int a); };" % idx)
        lines.append("struct S%d { char p%d[%d]; C%d* p; void f(int a); };" % (idx, idx, s["k"], idx))
        lines.append("void S%d::f(int a) { p->g(a); }" % idx)
        continue
    if k == "DELEG_PTR_NONE":
        lines.append("struct C%d { void g(); };" % idx)
        lines.append("struct S%d { char p%d[%d]; C%d* p; void f(); };" % (idx, idx, s["k"], idx))
        lines.append("void S%d::f() { p->g(); }" % idx)
        continue
    if k == "DELEG_SUB_NONE":
        rett = ("S%d*" % idx) if s["ret_this"] else "void"
        lines.append("struct C%d { void g(); };" % idx)
        lines.append("struct S%d { char p%d[%d]; C%d sub; %s f(); };" % (idx, idx, s["k"], idx, rett))
        lines.append("%s S%d::f() { sub.g();%s }" % (rett, idx, " return this;" if s["ret_this"] else ""))
        continue
    if k == "DELEG_CONST_ARG":
        lines.append("struct S%d { void g(int); void f(); };" % idx)
        lines.append("void S%d::f() { g(%d); }" % (idx, s["k"]))
        continue
    if k == "DELEG_SEQ_ARG":
        lines.append("struct S%d { void g(); void h(int); void f(int a); };" % idx)
        lines.append("void S%d::f(int a) { g(); h(a); }" % idx)
        continue
    if k == "DELEG_THEN_SET16":
        lines.append("struct S%d { void g(int); void f(unsigned short* p); };" % idx)
        lines.append("void S%d::f(unsigned short* p) { g(*p); *p = 0x%X; }" % (idx, s["val"]))
        continue
    if k == "RET_SUB_AND":
        lines.append("struct C%d { int g(int, int); };" % idx)
        lines.append("struct S%d { char p%d[%d]; C%d sub; unsigned char f(int a); };" % (idx, idx, s["k"], idx))
        lines.append("unsigned char S%d::f(int a) { return sub.g(0, a) & 0xff; }" % idx)
        continue
    if k == "DELEG_CTOR_SEQ":
        lines.append("extern \"C\" void __stdcall F%d(void*, int, int, void*);" % idx)
        lines.append("static int t%d;" % idx)
        lines.append("struct C%d { void g2(); };" % idx)
        lines.append("struct S%d { char pA[%d]; char pB[%d]; C%d sub; S%d* f(); };" % (idx, s["a"], s["b"] - s["a"], idx, idx))
        lines.append("S%d* S%d::f() { F%d((char*)this + %d, %d, %d, &t%d); sub.g2(); return this; }" % (idx, idx, idx, s["a"], s["k1"], s["k2"], idx))
        continue
    if k == "DELEG_CTOR2":
        lines.append("extern \"C\" void __stdcall F%d(void*, int, int, void*);" % idx)
        lines.append("static int t%d;" % idx)
        lines.append("struct S%d { char pB[%d]; S%d* f(); };" % (idx, s["b"], idx))
        lines.append("S%d* S%d::f() { F%d(this, %d, %d, &t%d); F%d((char*)this + %d, %d, %d, &t%d); return this; }" % (idx, idx, idx, s["k1"], s["k2"], idx, idx, s["b"], s["k1"], s["k2"], idx))
        continue
    if k == "COND_INC_WORD":
        o1, o2 = s["o1"], s["o2"]
        lo, hi = min(o1, o2), max(o1, o2)
        a_sz = 1 if o1 == lo else 2
        pad = hi - lo - a_sz
        p0 = ("char g%d[%d]; " % (idx, lo)) if lo else ""
        pm = ("char h%d[%d]; " % (idx, pad)) if pad > 0 else ""
        fa = ("unsigned char v; " if o1 == lo else "unsigned short w; ")
        fb = ("unsigned short w; " if o1 == lo else "unsigned char v; ")
        lines.append("struct S%d { %s%s%s%svoid f(unsigned char a); };" % (idx, p0, fa, pm, fb))
        lines.append("void S%d::f(unsigned char a) { if (v == a) w++; }" % idx)
        continue
    if k == "IF_EQ2_SETBYTE":
        fields = sorted([(s["o1"], "unsigned char", "v", 1),
                         (s["o2"], "unsigned short", "w", 2),
                         (s["o3"], "unsigned char", "z", 1)])
        decl = ""
        cur = 0
        for off, ty, nm, sz in fields:
            if off > cur:
                decl += "char g%d_%d[%d]; " % (idx, off, off - cur)
            decl += "%s %s; " % (ty, nm)
            cur = off + sz
        lines.append("struct S%d { %svoid f(unsigned short a); };" % (idx, decl))
        lines.append("void S%d::f(unsigned short a) { if (v == %d && w == a) z = %d; }" % (idx, s["k"], s["v"]))
        continue
    if k == "INT_CMP_SETNE":
        p = ("char g%d[%d]; " % (idx, s["o"])) if s["o"] else ""
        lines.append("struct S%d { %sint v; int f(); };" % (idx, p))
        lines.append("int S%d::f() { return v != %d; }" % (idx, s["k"]))
        continue
    if k == "MOD_ARG_RET":
        lines.append("struct S%d { int f(unsigned char a); };" % idx)
        lines.append("int S%d::f(unsigned char a) { return (a + %d) %% %d; }" % (idx, s["a"], s["m"]))
        continue
    if k == "MOD_ARG_BOOL":
        lines.append("struct S%d { int f(unsigned char a); };" % idx)
        lines.append("int S%d::f(unsigned char a) { return (a %% %d) != 0; }" % (idx, s["m"]))
        continue
    if k == "MOD_SET_RET1":
        p = ("char g%d[%d]; " % (idx, s["o"])) if s["o"] else ""
        lines.append("struct S%d { %sunsigned char v; int f(); };" % (idx, p))
        lines.append("int S%d::f() { v = (v + %d) %% %d; return 1; }" % (idx, s["a"], s["m"]))
        continue
    if k == "GET_WORD_GT0":
        p = ("char g%d[%d]; " % (idx, s["o"])) if s["o"] else ""
        lines.append("struct S%d { %sunsigned short w; int f(); };" % (idx, p))
        lines.append("int S%d::f() { return w > 0; }" % idx)
        continue
    if k == "CHAR_CMP_SETNE":
        p = ("char g%d[%d]; " % (idx, s["o"])) if s["o"] else ""
        lines.append("struct S%d { %sint v; char f(); };" % (idx, p))
        lines.append("char S%d::f() { return v != %d; }" % (idx, s["k"]))
        continue
    if k in ("COND_ASSIGN2", "COND_ASSIGN_ELSE"):
        items = [(s["o1"], "x"), (s["o2"], "y")]
        if k == "COND_ASSIGN_ELSE":
            items.append((s["o3"], "z"))
        items.sort()
        decl = ""
        cur = 0
        for off, nm in items:
            if off > cur:
                decl += "char g%d_%d[%d]; " % (idx, off, off - cur)
            decl += "int %s; " % nm
            cur = off + 4
        lines.append("struct S%d { %svoid f(int a0, int b0); };" % (idx, decl))
        if k == "COND_ASSIGN2":
            lines.append("void S%d::f(int a0, int b0) { x = a0; if (x) y = b0; }" % idx)
        else:
            lines.append("void S%d::f(int a0, int b0) { x = a0; if (x) y = b0; else y = z; }" % idx)
        continue
    if k == "IDX_GET":
        lines.append("struct S%d { int* a; unsigned n; int f(unsigned i); };" % idx)
        lines.append("int S%d::f(unsigned i) { if (i >= n) return 0; return a[i]; }" % idx)
        continue
    if k == "TERNARY_SET":
        p = ("char g%d[%d]; " % (idx, s["o"])) if s["o"] else ""
        lines.append("struct S%d { %sint x; void f(); };" % (idx, p))
        lines.append("void S%d::f() { if (x == %d) x = %d; else x = %d; }" % (idx, s["k"], s["v1"], s["v2"]))
        continue
    if k == "MIN_WORD":
        items = sorted([(s["o1"], "w1"), (s["o2"], "w2")])
        decl = ""
        cur = 0
        for off, nm in items:
            if off > cur:
                decl += "char g%d_%d[%d]; " % (idx, off, off - cur)
            decl += "unsigned short %s; " % nm
            cur = off + 2
        lines.append("struct S%d { %svoid f(unsigned short a0); };" % (idx, decl))
        lines.append("void S%d::f(unsigned short a0) { if (a0 < w2) w1 = a0; }" % idx)
        continue
    if k == "COND_INC_BYTE_MAX":
        p = ("char g%d[%d]; " % (idx, s["o"])) if s["o"] else ""
        lines.append("struct S%d { %sunsigned char b; void f(); };" % (idx, p))
        lines.append("void S%d::f() { if (b < %d) b++; }" % (idx, s["k"]))
        continue
    if k == "RANGE_BOOL2":
        items = sorted([(s["l"], "l"), (s["t"], "t"), (s["r"], "r"), (s["b"], "b")])
        decl = ""
        cur = 0
        for off, nm in items:
            if off > cur:
                decl += "char g%d_%d[%d]; " % (idx, off, off - cur)
            decl += "int %s; " % nm
            cur = off + 4
        lines.append("struct S%d { %sint f(int x, int y); };" % (idx, decl))
        lines.append("int S%d::f(int x, int y) { if (x < l || x > r) return 0; if (y < t || y > b) return 0; return 1; }" % idx)
        continue
    if k == "SETBIT_COND":
        p = ("char g%d[%d]; " % (idx, s["o"])) if s["o"] else ""
        lines.append("struct S%d { %sunsigned char b; void f(int a0); };" % (idx, p))
        lines.append("void S%d::f(int a0) { if (a0) b |= %d; else b &= ~%d; }" % (idx, s["v"], s["v"]))
        continue
    if k == "BOUNDS_SIGNED":
        items = sorted([(s["n"], "n"), (s["m"], "m")])
        decl = ""
        cur = 0
        for off, nm in items:
            if off > cur:
                decl += "char g%d_%d[%d]; " % (idx, off, off - cur)
            decl += "unsigned %s; " % nm
            cur = off + 4
        lines.append("struct S%d { %sint f(int x, int y); };" % (idx, decl))
        lines.append("int S%d::f(int x, int y) { if (x < 0 || y < 0) return 0; if ((unsigned)x > n - %d || (unsigned)y > m - %d) return 0; return 1; }" % (idx, s["sv"], s["sv"]))
        continue
    if k == "ARRAY_GET_BYTE_IDX":
        pad = s["stride"] - 4
        r = ("char r[%d]; " % pad) if pad > 0 else ""
        lines.append("struct E%d { int v; %s};" % (idx, r))
        lines.append("extern E%d arr%d[1];" % (idx, idx))
        p = ("char g%d[%d]; " % (idx, s["o"])) if s["o"] else ""
        lines.append("struct S%d { %sunsigned char b; int f(); };" % (idx, p))
        lines.append("int S%d::f() { if (b == %d) return 0; return arr%d[b].v; }" % (idx, s["k"], idx))
        continue
    if k == "IDX_MUL_ADD":
        items = sorted([(s["n"], "unsigned", "n"), (s["so"], "int", "stride"), (s["bo"], "int", "base")])
        decl = ""
        cur = 0
        for off, ty, nm in items:
            if off > cur:
                decl += "char g%d_%d[%d]; " % (idx, off, off - cur)
            decl += "%s %s; " % (ty, nm)
            cur = off + 4
        lines.append("struct S%d { %sint f(unsigned i); };" % (idx, decl))
        lines.append("int S%d::f(unsigned i) { if (i < n) return i * stride + base; return 0; }" % idx)
        continue
    if k == "GUARD_WORD_AND":
        items = sorted([(s["g"], "int", "p", 4), (s["w"], "unsigned short", "w", 2)])
        decl = ""
        cur = 0
        for off, ty, nm, sz in items:
            if off > cur:
                decl += "char g%d_%d[%d]; " % (idx, off, off - cur)
            decl += "%s %s; " % (ty, nm)
            cur = off + sz
        lines.append("struct S%d { %sint f(); };" % (idx, decl))
        lines.append("int S%d::f() { if (!p) return 0; return w & %d; }" % (idx, s["k"]))
        continue
    if k == "GUARD_PTR_GET":
        tp = ("char g[%d]; " % s["o"]) if s["o"] else ""
        lines.append("struct T%d { %sint v; };" % (idx, tp))
        p = ("char g%d[%d]; " % (idx, s["p"])) if s["p"] else ""
        lines.append("struct S%d { %sT%d* p; int f(); };" % (idx, p, idx))
        lines.append("int S%d::f() { if (!p) return 0; return p->v; }" % idx)
        continue
    if k == "GUARD_IDX_ADDR":
        lines.append("struct E%d { char d[%d]; };" % (idx, s["stride"]))
        p = ("char g%d[%d]; " % (idx, s["off"])) if s["off"] else ""
        lines.append("struct S%d { %sE%d arr[1]; E%d* f(unsigned char i); };" % (idx, p, idx, idx))
        lines.append("E%d* S%d::f(unsigned char i) { if (i >= %d) return 0; return &arr[i]; }" % (idx, idx, s["k"]))
        continue
    if k == "GUARD_BYTE_IDX_AND":
        items = sorted([(s["g"], "int", "p", 4), (s["a"], "unsigned char", "b", 1)])
        decl = ""
        cur = 0
        for off, ty, nm, sz in items:
            if off > cur:
                decl += "char g%d_%d[%d]; " % (idx, off, off - cur)
            if nm == "b":
                decl += "%s %s[1]; " % (ty, nm)
            else:
                decl += "%s %s; " % (ty, nm)
            cur = off + sz
        lines.append("struct S%d { %sint f(unsigned char i); };" % (idx, decl))
        lines.append("int S%d::f(unsigned char i) { if (!p) return 0; return b[i] & %d; }" % (idx, s["k"]))
        continue
    if k == "LIST_ADVANCE":
        tp = ("char g[%d]; " % s["o2"]) if s["o2"] else ""
        lines.append("struct T%d { %sT%d* next; };" % (idx, tp, idx))
        p = ("char g%d[%d]; " % (idx, s["p"])) if s["p"] else ""
        lines.append("struct S%d { %sT%d* p; char f(); };" % (idx, p, idx))
        lines.append("char S%d::f() { if (!p) return 0; if (!p->next) return 0; p = p->next; return 1; }" % idx)
        continue
    if k == "WORD_MIN_FLOOR":
        items = sorted([(s["a"], "va"), (s["b"], "vb")])
        decl = ""
        cur = 0
        for off, nm in items:
            if off > cur:
                decl += "char g%d_%d[%d]; " % (idx, off, off - cur)
            decl += "unsigned short %s; " % nm
            cur = off + 2
        lines.append("struct S%d { %svoid f(); };" % (idx, decl))
        lines.append("void S%d::f() { if (va > vb) va = vb; if (va == 0) va = 1; }" % idx)
        continue
    if k == "WORD_SAT_SUB":
        p = ("char g%d[%d]; " % (idx, s["o"])) if s["o"] else ""
        lines.append("struct S%d { %sunsigned short w; void f(unsigned short a); };" % (idx, p))
        lines.append("void S%d::f(unsigned short a) { if (w >= a) w -= a; else w = 0; }" % idx)
        continue
    if k == "COPY_TEST":
        items = sorted([(s["src"], "src"), (s["dst"], "dst")])
        decl = ""
        cur = 0
        for off, nm in items:
            if off > cur:
                decl += "char g%d_%d[%d]; " % (idx, off, off - cur)
            decl += "int %s; " % nm
            cur = off + 4
        lines.append("struct S%d { %schar f(); };" % (idx, decl))
        lines.append("char S%d::f() { dst = src; return dst != 0; }" % idx)
        continue
    if k == "GUARD_CALL_THEN_CALL":
        lines.append("extern \"C\" void fn%d(void*);" % idx)
        p = ("char g%d[%d]; " % (idx, s["o"])) if s["o"] else ""
        lines.append("struct S%d { %svoid* p; void h(); void f(); };" % (idx, p))
        if s.get("hi"):
            lines.append("void S%d::f() { if (p) { fn%d(p); h(); } }" % (idx, idx))
        else:
            lines.append("void S%d::f() { if (p) fn%d(p); h(); }" % (idx, idx))
        continue
    if k == "SET_IF_CHANGED_CALL":
        p = ("char g%d[%d]; " % (idx, s["o"])) if s["o"] else ""
        lines.append("struct S%d { %sint v; void h(); void f(int a); };" % (idx, p))
        lines.append("void S%d::f(int a) { if (a != v) { v = a; h(); } }" % idx)
        continue
    if k == "CALL_CMP_SETE":
        lines.append("struct S%d { int g(); int f(); };" % idx)
        lines.append("int S%d::f() { return (g() & %d) == %d; }" % (idx, s["m"], s["k"]))
        continue
    if k == "SET_IF_CHANGED_CALL_WORD":
        p = ("char g%d[%d]; " % (idx, s["o"])) if s["o"] else ""
        lines.append("struct S%d { %sunsigned short w; void h(); void f(unsigned short a); };" % (idx, p))
        lines.append("void S%d::f(unsigned short a) { if (a != w) { w = a; h(); } }" % idx)
        continue
    if k == "GUARD_IDX_CALL":
        lines.append("extern \"C\" void (__stdcall *fn%d)(void*);" % idx)
        lines.append("struct E%d { char d[%d]; };" % (idx, s["stride"]))
        p = ("char g%d[%d]; " % (idx, s["off"])) if s["off"] else ""
        lines.append("struct S%d { %sE%d arr[1]; void f(unsigned char i); };" % (idx, p, idx))
        lines.append("void S%d::f(unsigned char i) { if (i < %d) fn%d(&arr[i]); }" % (idx, s["k"], idx))
        continue
    if k == "CALL_SET_BOOL_CALL":
        p = ("char g%d[%d]; " % (idx, s["o"])) if s["o"] else ""
        lines.append("struct S%d { %sint v; void h(int); void f(int a); };" % (idx, p))
        lines.append("void S%d::f(int a) { h(0); if (a == 0) v = 0; else v = 1; h(0); }" % idx)
        continue
    if k == "PTR_BRANCH_CALL":
        lines.append("struct T%d { void g(unsigned char); void h(unsigned char); };" % idx)
        items = sorted([(s["p4"], "p4"), (s["p8"], "p8")])
        decl = ""
        cur = 0
        for off, nm in items:
            if off > cur:
                decl += "char g%d_%d[%d]; " % (idx, off, off - cur)
            decl += "T%d* %s; " % (idx, nm)
            cur = off + 4
        lines.append("struct S%d { %svoid f(unsigned char a); };" % (idx, decl))
        lines.append("void S%d::f(unsigned char a) { if (!p4) p8->g(a); else p4->h(a); }" % idx)
        continue
    if k == "SUB_CALL_INC_RET":
        lines.append("struct C%d { unsigned char g(int, int); };" % idx)
        w, sub = s["w"], s["sub"]
        p0 = ("char g%d[%d]; " % (idx, w)) if w else ""
        pad = sub - w - 2
        pm = ("char h%d[%d]; " % (idx, pad)) if pad > 0 else ""
        lines.append("struct S%d { %sunsigned short w; %sC%d sub; int f(int a, int b); };" % (idx, p0, pm, idx))
        lines.append("int S%d::f(int a, int b) { if (sub.g(a, b)) { w++; return 1; } return 0; }" % idx)
        continue
    if k == "RET_CONST":
        np = s.get("retn", 0) // 4
        ps = ", ".join("int a%d" % j for j in range(np))
        lines.append("struct S%d { int f(%s); };" % (idx, ps))
        lines.append("int S%d::f(%s) { return %d; }" % (idx, ps, s["imm"]))
        continue
    if k == "RET_ARG_ARITH":
        sg = "-" if s["op"] == "sub" else "+"
        lines.append("struct S%d { int f(int a); };" % idx)
        lines.append("int S%d::f(int a) { return a %s %d; }" % (idx, sg, s["imm"]))
        continue
    if k == "GET_INT":
        T = "unsigned char" if s["sz"] == 1 else "unsigned short"
        lines.append("struct S%d { %s%s v; int f(); };" % (idx, padx(s["off"]), T))
        if s["mask"] is None:
            lines.append("int S%d::f() { return v; }" % idx)
        else:
            lines.append("int S%d::f() { return v & 0x%X; }" % (idx, s["mask"]))
        continue
    if k in ("ARR_GET_INLINE", "ARR_GET_PTR"):
        T = {1: "char", 2: "unsigned short", 4: "int"}[s["esz"]]
        IT = {0xff: "unsigned char", 0xffff: "unsigned short"}.get(s["mask"], "int")
        decl = "%s* a;" % T if k == "ARR_GET_PTR" else "%s a[1];" % T
        lines.append("struct S%d { %s%s %s f(%s i); };" % (idx, padx(s["off"]), decl, T, IT))
        lines.append("%s S%d::f(%s i) { return a[i]; }" % (T, idx, IT))
        continue
    if k == "MULTI_SET" or k == "MULTI_SET_RET":
        items = [dict(f, name="v%d" % j) for j, f in enumerate(s["fields"])]
        name = {}
        pos = 0
        decls = []
        bad = False
        for j in sorted(range(len(items)), key=lambda x: (items[x]["off"], items[x]["sz"])):
            it = items[j]
            if it["off"] in name:
                if name[it["off"]][1] != it["sz"]:
                    bad = True; break
                it["name"] = name[it["off"]][0]
                continue
            if it["off"] < pos:
                bad = True; break
            if it["off"] > pos:
                decls.append("char g%d[%d];" % (it["off"], it["off"] - pos))
            decls.append("%s %s;" % ({1: "char", 2: "unsigned short", 4: "int"}[it["sz"]], it["name"]))
            name[it["off"]] = (it["name"], it["sz"])
            pos = it["off"] + it["sz"]
        if bad:
            continue
        stmts = []
        for j, it in enumerate(items):
            T = {1: "char", 2: "unsigned short", 4: "int"}[it["sz"]]
            val = it["imm"] & {1: 0xFF, 2: 0xFFFF, 4: 0xFFFFFFFF}[it["sz"]]
            stmts.append("%s = (%s)0x%X;" % (name[it["off"]][0], T, val))
        if k == "MULTI_SET_RET":
            lines.append("struct S%d { %s S%d(); };" % (idx, " ".join(decls), idx))
            lines.append("S%d::S%d() { %s }" % (idx, idx, " ".join(stmts)))
        else:
            lines.append("struct S%d { %s void f(); };" % (idx, " ".join(decls)))
            lines.append("void S%d::f() { %s }" % (idx, " ".join(stmts)))
        continue
    if k == "ARR_SET":
        T = {1: "char", 2: "unsigned short", 4: "int"}[s["esz"]]
        VT = {1: "char", 2: "unsigned short", 4: "int"}[s["vsz"]]
        IT = {0xff: "unsigned char", 0xffff: "unsigned short"}.get(s["mask"], "int")
        lines.append("struct S%d { %s%s a[1]; void f(%s i, %s v); };" % (idx, padx(s["off"]), T, IT, VT))
        lines.append("void S%d::f(%s i, %s v) { a[i] = v; }" % (idx, IT, VT))
        continue
    if k in ("OR_FIELD", "AND_FIELD", "ANDNOT_FIELD"):
        T = {1: "unsigned char", 2: "unsigned short"}[s["sz"]]
        op = "|=" if k == "OR_FIELD" else "&="
        rhs = "~a" if k == "ANDNOT_FIELD" else "a"
        lines.append("struct S%d { %s%s v; void f(%s a); };" % (idx, padx(s["off"]), T, T))
        lines.append("void S%d::f(%s a) { v %s %s; }" % (idx, T, op, rhs))
        continue
    if k.startswith("CMP_"):
        parts = k.split("_")
        cc = parts[1]
        sz = 1 if parts[2] == "BYTE" else 2
        T = "unsigned char" if sz == 1 else "unsigned short"
        op = CC_OP[cc]
        mask = 0xFF if sz == 1 else 0xFFFF
        if cc in CC_UNS:
            expr = "(unsigned int)v %s (unsigned int)0x%X" % (op, s["imm"] & mask)
        else:
            expr = "v %s (%s)0x%X" % (op, T, s["imm"] & mask)
        lines.append("struct S%d { %s%s v; bool f(); };" % (idx, padx(s["off"]), T))
        lines.append("bool S%d::f() { return %s; }" % (idx, expr))
        continue
    if k in ("INC_WORD", "DEC_WORD"):
        op = "++" if k == "INC_WORD" else "--"
        lines.append("struct S%d { %sunsigned short v; void f(); };" % (idx, padx(s["off"])))
        lines.append("void S%d::f() { v%s; }" % (idx, op))
        continue
    if k == "ARR_ADDR":
        IT = {0xff: "unsigned char", 0xffff: "unsigned short"}.get(s["mask"], "int")
        lines.append("struct E%d { char b[%d]; };" % (idx, s["stride"]))
        lines.append("struct S%d { %sE%d a[1]; E%d* f(%s i); };" % (idx, padx(s["off"]), idx, idx, IT))
        lines.append("E%d* S%d::f(%s i) { return a + i; }" % (idx, idx, IT))
        continue
    if k == "ARR_2D":
        IT = {0xff: "unsigned char", 0xffff: "unsigned short"}.get(s["mask"], "int")
        IT2 = {0xff: "unsigned char", 0xffff: "unsigned short"}.get(s["mask2"], "int")
        rows = s["rs"] // 4
        lines.append("struct S%d { %sint a[1][%d]; int f(%s i, %s j); };" % (idx, padx(s["off"]), rows, IT, IT2))
        lines.append("int S%d::f(%s i, %s j) { return a[i][j]; }" % (idx, IT, IT2))
        continue
    if k == "FIELD_ARG":
        sg = "-" if s["op"] == "sub" else "+"
        lines.append("struct S%d { %sint v; int f(int a); };" % (idx, padx(s["off"])))
        lines.append("int S%d::f(int a) { return a %s v*%d; }" % (idx, sg, s["k"]))
        continue
    if k == "BIT_EXTRACT":
        lines.append("struct S%d { %sunsigned char v; int f(); };" % (idx, padx(s["off"])))
        lines.append("int S%d::f() { return (v & 0x%X) >> %d; }" % (idx, s["mask"], s["shr"]))
        continue
    if k == "ARG_AND_FIELD":
        T = "unsigned char" if s["sz"] == 1 else "unsigned short"
        lines.append("struct S%d { %s%s v; int f(%s a); };" % (idx, padx(s["off"]), T, T))
        lines.append("int S%d::f(%s a) { return v & a; }" % (idx, T))
        continue
    if k == "BOOL_FIELD":
        if s["mask"] is None:
            expr = "v != 0"
        else:
            expr = "(v & 0x%X) == 0" % s["mask"]
        lines.append("struct S%d { %sunsigned short v; int f(); };" % (idx, padx(s["off"])))
        lines.append("int S%d::f() { return %s; }" % (idx, expr))
        continue
    if k == "ARG_FIELD_SEQ":
        sets = s["sets"]
        items = [dict(x, name="v%d" % j) for j, x in enumerate(sets)]
        pos = 0
        decls = []
        bad = False
        for j in sorted(range(len(items)), key=lambda x: items[x]["off"]):
            it = items[j]
            if it["off"] < pos:
                bad = True; break
            if it["off"] > pos:
                decls.append("char g%d[%d];" % (it["off"], it["off"] - pos))
            decls.append("%s %s;" % ({1: "char", 2: "unsigned short", 4: "int"}[it["sz"]], it["name"]))
            pos = it["off"] + it["sz"]
        if bad:
            continue
        params = ", ".join("int a%d" % j for j in range(s["nargs"]))
        stmts = " ".join("%s = a%d;" % (items[j]["name"], items[j]["pi"]) for j in range(len(items)))
        lines.append("struct S%d { %s void f(%s); };" % (idx, " ".join(decls), params))
        lines.append("void S%d::f(%s) { %s }" % (idx, params, stmts))
        continue
    if k == "RET_THIS_ZERO":
        lines.append("struct S%d { %sint v; S%d* f(); };" % (idx, padx(s["off"]), idx))
        lines.append("S%d* S%d::f() { v = 0; return this; }" % (idx, idx))
        continue
    if k == "GLOBAL_IDX_MASK":
        lines.append("static unsigned char G%d[0x80];" % idx)
        lines.append("struct S%d { int f(char a); };" % idx)
        lines.append("int S%d::f(char a) { return G%d[a & 0x%X] & 0x%X; }" % (idx, idx, s["mask"], s["ret"]))
        continue
    if k in ("ARR_GET_MASK", "ARR_GET_SAR"):
        T = "unsigned char" if s["sz"] == 1 else "unsigned short"
        expr = "a[i] & 0x%X" % s["val"] if k == "ARR_GET_MASK" else "a[i] >> %d" % s["val"]
        lines.append("struct S%d { %s%s a[1]; int f(unsigned char i); };" % (idx, padx(s["off"]), T))
        lines.append("int S%d::f(unsigned char i) { return %s; }" % (idx, expr))
        continue
    if k == "FIELD_BITTEST":
        lines.append("struct S%d { %sunsigned char v; int f(unsigned char b); };" % (idx, padx(s["off"])))
        lines.append("int S%d::f(unsigned char b) { return v & (1 << b); }" % idx)
        continue
    if k == "ARR_BITTEST":
        lines.append("struct S%d { %sunsigned char a[1]; int f(unsigned char i, unsigned char b); };" % (idx, padx(s["off"])))
        lines.append("int S%d::f(unsigned char i, unsigned char b) { return a[i] & (1 << b); }" % idx)
        continue
    if k == "ARR_XOR_ASSIGN":
        lines.append("struct S%d { %sunsigned short a[1]; void f(unsigned char i); };" % (idx, padx(s["off"])))
        lines.append("void S%d::f(unsigned char i) { a[i] ^= 0x%X; }" % (idx, s["val"]))
        continue
    if k == "ARR_AND_ASSIGN":
        lines.append("struct S%d { %sunsigned char a[1]; void f(unsigned char i); };" % (idx, padx(s["off"])))
        lines.append("void S%d::f(unsigned char i) { a[i] &= ~0x%X; }" % (idx, s["val"]))
        continue
    if k == "ARR_2D_CHAR":
        lines.append("struct S%d { char a[1][%d]; char f(unsigned char i, unsigned char j); };" % (idx, s["stride"]))
        lines.append("char S%d::f(unsigned char i, unsigned char j) { return a[i][j]; }" % idx)
        continue
    if k == "ARR_2D_CHAR_SET":
        lines.append("struct S%d { char a[1][%d]; void f(unsigned char i, unsigned char j, char x); };" % (idx, s["stride"]))
        lines.append("void S%d::f(unsigned char i, unsigned char j, char x) { a[i][j] = x; }" % idx)
        continue
    if k == "PTR_ARR_ADDR":
        pad = "char g[%d]; " % s["poff"] if s["poff"] else ""
        lines.append("struct S%d { %schar* p; char* f(unsigned char i); };" % (idx, pad))
        lines.append("char* S%d::f(unsigned char i) { return p + i*%d + %d; }" % (idx, s["stride"], s["disp"]))
        continue
    if k == "PTR_ARR_WORD":
        tail = s["stride"] - s["disp"] - 2
        taild = ("char r[%d]; " % tail) if tail > 0 else ""
        pad = "char g[%d]; " % s["poff"] if s["poff"] else ""
        lines.append("struct E%d { char g[%d]; unsigned short w; %s};" % (idx, s["disp"], taild))
        lines.append("struct S%d { %sE%d* p; unsigned short f(unsigned char i); };" % (idx, pad, idx))
        lines.append("unsigned short S%d::f(unsigned char i) { return p[i].w; }" % idx)
        continue
    if k == "RECT_SET":
        lines.append("struct S%d { int l, t, r, b; void f(int x, int y, int w, int h); };" % idx)
        lines.append("void S%d::f(int x, int y, int w, int h) { l = x; r = x + w; t = y; b = y + h; }" % idx)
        continue
    if k == "DIV_SHIFT":
        lines.append("struct S%d { %sunsigned short v; int f(); };" % (idx, padx(s["off"])))
        lines.append("int S%d::f() { return (v << %d) / %d; }" % (idx, s["sh"], s["k"]))
        continue
    if k == "STR2D_GET":
        lines.append("struct E%d { unsigned char b[%d]; };" % (idx, s["stride"]))
        lines.append("struct S%d { %sE%d a[1]; int f(unsigned short i, unsigned short j); };" % (idx, padx(s["off"]), idx))
        lines.append("int S%d::f(unsigned short i, unsigned short j) { return a[j].b[i] & 0x%X; }" % (idx, s["mask"]))
        continue
    if k == "GLOBAL_PTR":
        lines.append("static unsigned char G%d[1];" % idx)
        lines.append("struct S%d { %sunsigned char v; int f(); };" % (idx, padx(s["off"])))
        lines.append("int S%d::f() { return (int)G%d + v*%d; }" % (idx, idx, s["stride"]))
        continue
    if k == "GLOBAL_AND":
        lines.append("static int Gm%d[1];" % idx)
        lines.append("struct S%d { %sint v; int f(unsigned char a); };" % (idx, padx(s["off"])))
        lines.append("int S%d::f(unsigned char a) { return v & Gm%d[a]; }" % (idx, idx))
        continue
    if k == "ARR_GET_INT":
        T = "unsigned char" if s["sz"] == 1 else "unsigned short"
        lines.append("struct S%d { %s%s a[1]; int f(unsigned char i); };" % (idx, padx(s["off"]), T))
        lines.append("int S%d::f(unsigned char i) { return a[i]; }" % idx)
        continue
    if k == "ARR_INT_STRIDE":
        tail = s["stride"] - 4
        taild = ("char r[%d]; " % tail) if tail > 0 else ""
        lines.append("struct E%d { int x; %s};" % (idx, taild))
        lines.append("struct S%d { %sE%d a[1]; int f(unsigned char i); };" % (idx, padx(s["off"]), idx))
        lines.append("int S%d::f(unsigned char i) { return a[i].x; }" % idx)
        continue
    if k == "PTR2D_GET":
        T = "unsigned char" if s["esz"] == 1 else "unsigned short"
        tail = s["stride"] - s["disp"] - s["esz"]
        taild = ("char r[%d]; " % tail) if tail > 0 else ""
        padt = "char g[%d]; " % s["disp"] if s["disp"] else ""
        pad = "char g[%d]; " % s["poff"] if s["poff"] else ""
        lines.append("struct E%d { %s%s x[1]; %s};" % (idx, padt, T, taild))
        lines.append("struct S%d { %sE%d* p; %s f(unsigned char i, unsigned char j); };" % (idx, pad, idx, T))
        lines.append("%s S%d::f(unsigned char i, unsigned char j) { return p[i].x[j]; }" % (T, idx))
        continue
    if k == "PTR2D_GETC":
        tail = s["stride"] - s["disp"] - 1
        taild = ("char r[%d]; " % tail) if tail > 0 else ""
        pad = "char g[%d]; " % s["poff"] if s["poff"] else ""
        lines.append("struct E%d { char g[%d]; unsigned char x[1]; %s};" % (idx, s["disp"], taild))
        lines.append("struct S%d { %sE%d* p; int f(unsigned char i, unsigned char j); };" % (idx, pad, idx))
        lines.append("int S%d::f(unsigned char i, unsigned char j) { return p[i].x[j]; }" % idx)
        continue
    if k == "PTR2D_SETC":
        tail = s["stride"] - s["disp"] - 1
        taild = ("char r[%d]; " % tail) if tail > 0 else ""
        pad = "char g[%d]; " % s["poff"] if s["poff"] else ""
        lines.append("struct E%d { char g[%d]; unsigned char x[1]; %s};" % (idx, s["disp"], taild))
        lines.append("struct S%d { %sE%d* p; void f(unsigned char i, unsigned char j); };" % (idx, pad, idx))
        lines.append("void S%d::f(unsigned char i, unsigned char j) { p[i].x[j] = %d; }" % (idx, s["val"]))
        continue
    if k == "OR_BITTEST_RET":
        lines.append("struct S%d { %sunsigned char v; int f(unsigned char b); };" % (idx, padx(s["off"])))
        lines.append("int S%d::f(unsigned char b) { v |= 1 << b; return 1; }" % idx)
        continue
    if k == "ARR_INC_WORD":
        lines.append("struct S%d { %sunsigned short a[1]; void f(unsigned char i); };" % (idx, padx(s["off"])))
        lines.append("void S%d::f(unsigned char i) { a[i]++; }" % idx)
        continue
    if k == "ARR_DIV_GET":
        pad2 = "char g[%d]; " % (s["voff"] - 2) if s["voff"] > 2 else ""
        lines.append("struct S%d { unsigned short a[1]; %sunsigned short v; unsigned short f(unsigned short x); };" % (idx, pad2))
        lines.append("unsigned short S%d::f(unsigned short x) { return a[x %% v]; }" % idx)
        continue
    if k == "RECT_RB":
        lines.append("struct S%d { int l, t, r, b; void f(int x, int y); };" % idx)
        lines.append("void S%d::f(int x, int y) { r = l + x; b = t + y; }" % idx)
        continue
    if k in ("RECT_ADD", "RECT_DEFLATE"):
        body = "l += x; r += x; t += y; b += y;" if k == "RECT_ADD" \
               else "l -= x; r += x; t -= y; b += y;"
        lines.append("struct S%d { int l, t, r, b; void f(int x, int y); };" % idx)
        lines.append("void S%d::f(int x, int y) { %s }" % (idx, body))
        continue
    if k == "STRCUT3_COPY":
        lines.append("struct E%d { unsigned short w; char c; };" % idx)
        lines.append("struct S%d { E%d a[1]; void f(unsigned char i, E%d* p); };" % (idx, idx, idx))
        lines.append("void S%d::f(unsigned char i, E%d* p) { a[i] = *p; }" % (idx, idx))
        continue
    if k == "CTOR_SHORTS":
        lines.append("struct S%d { short x, y; int a, b, c, d; void f(short p, short q); };" % idx)
        lines.append("void S%d::f(short p, short q) { x = p; y = q; a = 1; b = 1; c = 1; d = 0; }" % idx)
        continue
    if k == "ARG_MIX_CALC":
        pad2 = "char g[%d]; " % (s["o8"] - 4) if s["o8"] > 4 else ""
        lines.append("struct S%d { int v0; %sint v8; int f(unsigned char a, unsigned char b); };" % (idx, pad2))
        lines.append("int S%d::f(unsigned char a, unsigned char b) { return (a + b*v8)*%d + v0; }" % (idx, s["k"]))
        continue
    if k == "MIXED_SET3":
        offs = [("v1", s["o1"]), ("v2", s["o2"]), ("v3", s["o3"])]
        decls = []
        pos = 0
        bad = False
        for nm, o in sorted(offs, key=lambda x: x[1]):
            if o < pos:
                bad = True; break
            if o > pos:
                decls.append("char g%d[%d];" % (o, o - pos))
            decls.append("unsigned char %s;" % nm)
            pos = o + 1
        if bad:
            continue
        lines.append("struct S%d { %s void f(unsigned char a, unsigned char b); };" % (idx, " ".join(decls)))
        lines.append("void S%d::f(unsigned char a, unsigned char b) { v1 = %d; v2 = b; v3 = a; }" % (idx, s["k"]))
        continue
    if k == "GLOBAL_ANDNOT":
        lines.append("static int Gm%d[1];" % idx)
        lines.append("struct S%d { %sint v; void f(unsigned char a); };" % (idx, padx(s["off"])))
        lines.append("void S%d::f(unsigned char a) { v &= ~Gm%d[a]; }" % (idx, idx))
        continue
    if k == "CTOR_WORDS":
        lines.append("struct S%d { unsigned short w0, w2, w4, w6, w8, wa; void f(unsigned short a); };" % idx)
        lines.append("void S%d::f(unsigned short a) { w2 = a; w0 = 0; w4 = w2 >> 16; w6 = w2; w8 = 0; wa = 0x%X; }" % (idx, s["k"]))
        continue
    if k == "CTOR_ZEROS4":
        lines.append("struct S%d { unsigned char z0, z1; int i2; unsigned char z6, z7; unsigned short w8; char gA[0x12]; unsigned char z1c, z1d; char g1e[4]; unsigned short w22, w24; void f(unsigned char a, unsigned char b, unsigned char c, unsigned char d); };" % idx)
        lines.append("void S%d::f(unsigned char a, unsigned char b, unsigned char c, unsigned char d) { z1 = b; z7 = a; z1c = c; z1d = d; w8 = 0; z6 = 0; z0 = 0; w22 = 0xffff; w24 = 0xffff; i2 = 0; }" % idx)
        continue
    if k == "STR3_SET":
        lines.append("struct E%d { char x, y, z; };" % idx)
        lines.append("struct S%d { E%d a[1]; void f(unsigned char i, char x, char y, char z); };" % (idx, idx))
        lines.append("void S%d::f(unsigned char i, char x, char y, char z) { a[i].x = x; a[i].y = y; a[i].z = z; }" % idx)
        continue
    if k in ("BIT_PACK", "BIT_PACK_OR", "BIT_PACK_SHIFT"):
        K = (~s["m32"]) & 0xFFFFFFFF
        if K > 0xFFFF:
            continue
        at = "int" if k == "BIT_PACK_OR" else "unsigned char"
        body = "v &= ~0x%X; " % K
        if k == "BIT_PACK_SHIFT":
            body += "a <<= %d; " % s["sh"]
        body += "v |= a;"
        lines.append("struct S%d { %sunsigned char v; void f(%s a); };" % (idx, padx(s["off"]), at))
        lines.append("void S%d::f(%s a) { %s }" % (idx, at, body))
        continue
    if k == "BIT_PACK_BYTE3":
        lines.append("struct S%d { %sunsigned char v; void f(unsigned char a, unsigned char b); };" % (idx, padx(s["off"])))
        lines.append("void S%d::f(unsigned char a, unsigned char b) { v = b; v <<= %d; v |= a; }" % (idx, s["sh"]))
        continue
    if k == "COPY_FIELD2":
        pairs = s["pairs"]
        offs = sorted({o for pr in pairs for o in pr})
        name = {o: "v%d" % j for j, o in enumerate(offs)}
        pos = 0
        decls = []
        bad = False
        for o in offs:
            if o < pos:
                bad = True; break
            if o > pos:
                decls.append("char g%d[%d];" % (o, o - pos))
            decls.append("char %s;" % name[o])
            pos = o + 1
        if bad:
            continue
        stmts = " ".join("%s = %s;" % (name[d], name[src]) for src, d in pairs)
        lines.append("struct S%d { %s void f(); };" % (idx, " ".join(decls)))
        lines.append("void S%d::f() { %s }" % (idx, stmts))
        continue
    if k == "COPY_PTR_BYTES2":
        offs = sorted({s["s0"], s["s1"]})
        name = {o: "v%d" % j for j, o in enumerate(offs)}
        pos = 0
        decls = []
        bad = False
        for o in offs:
            if o < pos:
                bad = True; break
            if o > pos:
                decls.append("char g%d[%d];" % (o, o - pos))
            decls.append("char %s;" % name[o])
            pos = o + 1
        if bad:
            continue
        lines.append("struct S%d { %s void f(char* a, char* b); };" % (idx, " ".join(decls)))
        lines.append("void S%d::f(char* a, char* b) { *a = %s; *b = %s; }" % (idx, name[s["s0"]], name[s["s1"]]))
        continue
    if k == "COPY_TO_ARG2":
        lines.append("struct Q%d { int a, b; };" % idx)
        lines.append("struct S%d { void f(Q%d* p); };" % (idx, idx))
        lines.append("void S%d::f(Q%d* p) { *(Q%d*)((char*)this + %d) = *p; }" % (idx, idx, idx, s["doff"]))
        continue
    if k == "COPY_FROM_THIS2":
        lines.append("struct Q%d { int a, b; };" % idx)
        lines.append("struct S%d { Q%d* f(Q%d* p); };" % (idx, idx, idx))
        lines.append("Q%d* S%d::f(Q%d* p) { *p = *(Q%d*)this; return p; }" % (idx, idx, idx, idx))
        continue
    if k == "COPY_16":
        lines.append("struct Q%d { int a, b, c, d; };" % idx)
        lines.append("struct S%d { void f(Q%d* p); };" % (idx, idx))
        lines.append("void S%d::f(Q%d* p) { *(Q%d*)((char*)this + %d) = *p; }" % (idx, idx, idx, s["doff"]))
        continue
    if k == "ARR_2D_STRUCT":
        D, STR = s["inner"], s["stride"]
        neg = STR - D
        if D < 0 or neg <= 0 or neg % 4:
            continue
        lines.append("struct E%d { char g[%d]; int x[%d]; };" % (idx, D, neg // 4))
        lines.append("struct S%d { %sE%d a[1]; int f(unsigned char i, unsigned char j); };" % (idx, padx(s["off"]), idx))
        lines.append("int S%d::f(unsigned char i, unsigned char j) { return a[i].x[j]; }" % idx)
        continue
    if k == "FIELD_SHL_ADD":
        T = "unsigned short" if s["mask"] == 0xffff else "unsigned char"
        lines.append("struct S%d { %sint v; int f(%s a); };" % (idx, padx(s["off"]), T))
        lines.append("int S%d::f(%s a) { return (a << %d) + v; }" % (idx, T, s["sh"]))
        continue
    if k == "ARG_MUL_ADD":
        lines.append("struct S%d { %sint v; int f(unsigned char a); };" % (idx, padx(s["off"])))
        lines.append("int S%d::f(unsigned char a) { return a*%d + v; }" % (idx, s["k"]))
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
