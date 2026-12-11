import json
groups = json.load(open(r"build\pattern_groups.json"))
symmap = {
    "0x408a20": "?m@P22@@QAEPAXXZ",
    "0x4082b0": "?m@P28a@@QAEPAXH@Z",
    "0x4382b6": "?m@P43@@QAEHXZ",
    "0x4083e0": "?m@P17a@@QAEHXZ",
    "0x408a70": "?m@P28b@@QAEPAXD@Z",
    "0x40e4a0": "?m@P17b@@QAEHXZ",
    "0x40ec50": "?m@P29@@QAE_NXZ",
    "0x40eca0": "?p10@@YAHXZ",
    "0x411e70": "?m@P17c@@QAEXXZ",
    "0x453437": "?m@P20@@QAEXXZ",
    "0x40e450": "?m@P18@@QAEGXZ",
}
ann = []
for g in groups:
    if g["template"] in symmap:
        for a in g["addrs"]:
            ann.append({"orig": a, "sym": symmap[g["template"]]})
json.dump(ann, open(r"build\ann_patterns2.json", "w"), indent=0)
print(len(ann), "annotations generated")
