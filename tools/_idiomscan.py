import pefile, json
pe = pefile.PE(r"orig\KM_TPR.exe")
base = pe.OPTIONAL_HEADER.ImageBase
fs = json.load(open(r"build\functions.json"))
rep = json.load(open(r"build\match_report.json"))
mt = {int(r["orig"], 16) for r in rep if r.get("status") == "MATCH"}
# xor r32,r32 ; inc r32  (load 1 idiom)
XORINC = {}
for r in range(8):
    # 33 /r modrm: 11 reg reg. xor eax,eax = 33 c0; ecx=c9; edx=d2; ebx=db; esp=e4; ebp=ed; esi=f6; edi=ff
    modrm = 0xC0 | (r << 3) | r
    inc = 0x40 + r
    XORINC[bytes([0x33, modrm, inc])] = r
PUSH = {0x58: "eax", 0x59: "ecx", 0x5a: "edx", 0x5b: "ebx", 0x5d: "ebp", 0x5e: "esi", 0x5f: "edi"}
cnt_xi = 0; cnt_pp = 0
xi_funcs = []; pp_funcs = []
for f in fs:
    ea, sz = f["ea"], f["size"]
    if sz < 6: continue
    d = pe.get_data(pe.get_offset_from_rva(ea - base), sz)
    hit_xi = any(p in d for p in XORINC)
    hit_pp = any(d[i] == 0x6a and d[i+1] in (0,1) and d[i+2] in PUSH for i in range(len(d)-2))
    if hit_xi: cnt_xi += 1; xi_funcs.append((ea, ea in mt))
    if hit_pp: cnt_pp += 1; pp_funcs.append((ea, ea in mt))
print("functions with xor r,r;inc r:", cnt_xi, "matched:", sum(1 for _,m in xi_funcs if m))
print("functions with push 0/1;pop r:", cnt_pp, "matched:", sum(1 for _,m in pp_funcs if m))
print("sample xor/inc:", [hex(e) for e,_ in xi_funcs[:10]])
print("sample push/pop:", [hex(e) for e,_ in pp_funcs[:10]])
