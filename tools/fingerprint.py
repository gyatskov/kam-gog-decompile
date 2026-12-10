import pefile
import struct
import sys

PATH = sys.argv[1] if len(sys.argv) > 1 else r"orig\KM_TPR.exe"
pe = pefile.PE(PATH)

print("=== PE HEADER ===")
print(f"Machine: {hex(pe.FILE_HEADER.Machine)}")
print(f"TimeDateStamp: {pe.FILE_HEADER.TimeDateStamp} ({pe.FILE_HEADER.TimeDateStamp:#x})")
print(f"Characteristics: {pe.FILE_HEADER.Characteristics:#x}")
print(f"EntryPoint: {pe.OPTIONAL_HEADER.AddressOfEntryPoint:#x}")
print(f"ImageBase: {pe.OPTIONAL_HEADER.ImageBase:#x}")
print(f"SectionAlignment: {pe.OPTIONAL_HEADER.SectionAlignment:#x}")
print(f"FileAlignment: {pe.OPTIONAL_HEADER.FileAlignment:#x}")
print(f"SizeOfImage: {pe.OPTIONAL_HEADER.SizeOfImage:#x}")
print(f"SizeOfHeaders: {pe.OPTIONAL_HEADER.SizeOfHeaders:#x}")
print(f"CheckSum: {pe.OPTIONAL_HEADER.CheckSum:#x}")
print(f"Subsystem: {pe.OPTIONAL_HEADER.Subsystem}")
print(f"DllCharacteristics: {pe.OPTIONAL_HEADER.DllCharacteristics:#x}")
print(f"LinkerVersion: {pe.OPTIONAL_HEADER.MajorLinkerVersion}.{pe.OPTIONAL_HEADER.MinorLinkerVersion}")
print(f"NumberOfSections: {pe.FILE_HEADER.NumberOfSections}")

print("\n=== SECTIONS ===")
for s in pe.sections:
    name = s.Name.rstrip(b"\0").decode(errors="replace")
    print(f"{name:8} VA={s.VirtualAddress:#010x} VSize={s.Misc_VirtualSize:#010x} "
          f"RawPtr={s.PointerToRawData:#010x} RawSize={s.SizeOfRawData:#010x} Char={s.Characteristics:#010x}")

print("\n=== RICH HEADER ===")
if hasattr(pe, "RICH_HEADER") and pe.RICH_HEADER:
    vals = pe.RICH_HEADER.values
    for i in range(0, len(vals), 2):
        cid, count = vals[i], vals[i + 1]
        prod = cid >> 16
        build = cid & 0xFFFF
        print(f"prodID={prod} (0x{prod:04x}) build={build} count={count}")
else:
    print("none")

print("\n=== IMPORTS ===")
if hasattr(pe, "DIRECTORY_ENTRY_IMPORT"):
    for entry in pe.DIRECTORY_ENTRY_IMPORT:
        names = [imp.name.decode() if imp.name else f"ord{imp.ordinal}" for imp in entry.imports]
        print(f"{entry.dll.decode()}: {len(names)} funcs")
        print("  " + ", ".join(names))

print("\n=== DEBUG DIRECTORY ===")
if hasattr(pe, "DIRECTORY_ENTRY_DEBUG"):
    for d in pe.DIRECTORY_ENTRY_DEBUG:
        print(d.struct)
        if hasattr(d, "entry"):
            print(d.entry)
else:
    print("none")

print("\n=== TLS ===")
print("yes" if hasattr(pe, "DIRECTORY_ENTRY_TLS") else "none")

print("\n=== RESOURCE TYPES ===")
if hasattr(pe, "DIRECTORY_ENTRY_RESOURCE"):
    for e in pe.DIRECTORY_ENTRY_RESOURCE.entries:
        name = pefile.RESOURCE_TYPE.get(e.struct.Id, e.struct.Id)
        cnt = len(e.directory.entries) if hasattr(e, "directory") else 0
        print(f"{name}: {cnt}")

data = open(PATH, "rb").read()
print("\n=== STRING EVIDENCE ===")
for pat in [b".?AV", b".?AU", b"__CxxFrameHandler", b"_chkesp", b"__chkesp",
            b"Microsoft Visual C++", b"runtime library", b"R6002", b"R6016",
            b"GetNewSockAddr", b"MFC", b"ATL", b"Bink", b"FMOD", b"_NULL_IMPORT"]:
    idx = data.find(pat)
    cnt = data.count(pat)
    print(f"{pat!r}: count={cnt} first={idx:#x}" if idx >= 0 else f"{pat!r}: absent")

print("\n=== RTTI CLASS NAMES (first 60) ===")
import re
names = sorted(set(re.findall(rb"\.\?A[UV][\w@?$]+", data)))
for n in names[:60]:
    print(n.decode(errors="replace"))
print(f"total unique: {len(names)}")
