import subprocess, os, sys, re, shutil
sys.path.insert(0, os.path.dirname(__file__))
from match import parse_obj
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

env = os.environ.copy()
env["MSVCDir"] = r"C:\tools\vc6_9044"
env["PATH"] = r"C:\tools\vc6_9044\BIN;" + env["PATH"]
env["INCLUDE"] = r"C:\tools\vc6_9044\INCLUDE;C:\tools\vc6_9044\MFC\INCLUDE"
env["LIB"] = r"C:\tools\vc6_9044\LIB;C:\tools\vc6_9044\MFC\LIB"

flag_sets = [
    ["/O1"], ["/O1", "/Ob0"], ["/O1", "/Gy-"], ["/O1", "/GF-"], ["/O1", "/Oy-"],
    ["/O1", "/Gs"], ["/O1", "/G3"], ["/O1", "/G4"], ["/O1", "/G5"], ["/O1", "/G6"],
    ["/O1", "/Gz"], ["/O1", "/Gr"], ["/O1", "/Gv"], ["/O1", "/Ot"], ["/O1", "/Os"],
    ["/O1", "/Od"], ["/Os"], ["/Og", "/Os"], ["/Og", "/Os", "/Oy"], ["/O1", "/Oi-"],
]
md = Cs(CS_ARCH_X86, CS_MODE_32)
for fl in flag_sets:
    obj = r"build\_fs.obj"
    cmd = [r"C:\tools\vc6_9044\BIN\cl.exe", "/c"] + fl + ["/Gd", "/Zp1", "/GX", "/Fo" + obj, r"build\t146.cpp"]
    r = subprocess.run(cmd, env=env, capture_output=True)
    if not os.path.exists(obj):
        print(" ".join(fl), "COMPILE FAIL")
        continue
    try:
        secs, syms = parse_obj(obj)
    except Exception as e:
        print(" ".join(fl), "PARSE FAIL", e); continue
    res = []
    for nm in ["?f1@@YAHXZ", "?f16@@YAHXZ"]:
        t = next((s for s in syms if s["name"] == nm), None)
        if not t:
            res.append("?"); continue
        sec = secs[t["sec"]-1]
        funcs = sorted([s for s in syms if s["sec"] == t["sec"] and s["sc"] == 2], key=lambda x: x["value"])
        idx = funcs.index(t)
        end = funcs[idx+1]["value"] if idx+1 < len(funcs) else len(sec["data"])
        data = sec["data"][t["value"]:end]
        ins = list(md.disasm(data, 0))
        s = " ".join("%s %s" % (x.mnemonic, x.op_str) for x in ins[:3])
        res.append(s)
    print("%-22s | f1: %-34s | f16: %s" % (" ".join(fl), res[0], res[1]))
