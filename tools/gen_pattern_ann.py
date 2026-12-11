import json
groups = json.load(open(r"build\pattern_groups.json"))
symmap = {
    "0x405a40": "?m@P19@@QAEHXZ",
    "0x40f51e": "?m@P11@@QAEXXZ",
    "0x40f420": "?p13wrap@@YAHPAUP13T@@@Z",
    "0x434e53": "?m@P13b@@QAEXH@Z",
    "0x40f529": "?m@P30@@QAEHG@Z",
    "0x418c87": "?m@P27@@QAEHXZ",
    "0x408330": "?m@P25@@QAEHH@Z",
    "0x408910": "?m@P36@@QAEPAXH@Z",
    "0x4372dc": "?m@P21@@QAEXXZ",
}
ann = []
for g in groups:
    if g["template"] in symmap:
        for a in g["addrs"]:
            ann.append({"orig": a, "sym": symmap[g["template"]]})
json.dump(ann, open(r"build\ann_patterns.json", "w"), indent=0)
print(len(ann), "annotations generated")
