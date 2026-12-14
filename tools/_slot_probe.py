import sys, os, re, string
sys.path.insert(0, os.path.dirname(__file__))
from match import parse_obj
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

mode = sys.argv[1]
if mode == "gen":
    names = list(string.ascii_lowercase)
    names += [a+b for a in "abcdefghijklmnopqrstuvwxyz" for b in "az"]
    names += ["this","self","pThis","pObj","obj","ptr","vol","volume","chan","channel",
              "tmp","temp","c1","c2","c3","x1","x2","xx","xxx","zzz","zzzz","aaaa",
              "this1","this2","this_","_this","thiss","thi","th","tt","ttt",
              "thit","thiu","thiv","thiw","thix","thiy","thiz","thisa","thisb","thisc",
              "thisz","this0","this9","thisA","thisZ","this__","thisx","thisy",
              "volume1","vol1","chan1","channel1","tmp1","temp1","dummy","dummy1",
              "abc","abcd","abcde","name","value","val","data","buf","buffer","count",
              "index","idx","iter","it","n","num","number","size","len","length"]
    names = [n for n in dict.fromkeys(names) if n not in ("i", "this")]
    lines = ['extern "C" int __stdcall FSOUND_SetVolumeAbsolute(int, int);']
    for i, nm in enumerate(names):
        lines.append("struct V%d { char a; unsigned char f1; unsigned int f2; unsigned int f6; unsigned int fa; void f(); };" % i)
        lines.append("void V%d::f() { int %s = f1; FSOUND_SetVolumeAbsolute(12, fa >> 8); for (int i = 0; i < 12; i++) FSOUND_SetVolumeAbsolute(i, f2 >> 8); }" % (i, nm))
    open(r"build\slotprobe.cpp", "w").write("\n".join(lines) + "\n")
    open(r"build\slotprobe_names.txt", "w").write("\n".join(names))
    print("generated", len(names), "variants")
elif mode == "check":
    names = open(r"build\slotprobe_names.txt").read().split("\n")
    secs, syms = parse_obj(r"build\slotprobe.obj")
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    bysec = {}
    for s in syms:
        if s["sec"] > 0 and s["sc"] == 2:
            bysec.setdefault(s["sec"], []).append(s)
    results = []
    for secno, fl in bysec.items():
        data = secs[secno-1]["data"]
        fl.sort(key=lambda s: s["value"])
        for j, s in enumerate(fl):
            m = re.match(r"\?f@V(\d+)@@QAEXXZ", s["name"])
            if not m:
                continue
            idx = int(m.group(1))
            end = fl[j+1]["value"] if j+1 < len(fl) else len(data)
            body = data[s["value"]:end]
            thisoff = None
            for x in md.disasm(body, 0):
                if x.mnemonic != "mov":
                    continue
                mm = re.match(r"dword ptr \[ebp - (0x[0-9a-f]+|\d+)\], ecx", x.op_str)
                if mm:
                    thisoff = int(mm.group(1), 0)
                    break
            results.append((idx, names[idx], thisoff, len(body)))
    mid = [r for r in results if r[2] == 8]
    print("total", len(results), "| this=-8 (middle) winners:", len(mid))
    for idx, nm, off, sz in mid:
        print("  WINNER name=%s size=%d" % (nm, sz))
    from collections import Counter
    print("this-slot distribution:", dict(Counter(r[2] for r in results)))
