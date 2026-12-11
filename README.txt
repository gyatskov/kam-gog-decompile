Identified toolchain:

# Toolchain 

VC6 with Processor Pack build 9044

C1XX 12.00.8964
C2 13.00.9044

`@comp.id 0x312354` (build 9044)

Compiler flags: `/Od /Gd /Zp1 /MT` (static `/MT` CRT), no RTTI (`/GR-`)

PP toolchain installed at C:\tools\vc6_9044 (from nolffan/toolchains msvc-6.00-9044).
Build/match with: check.bat <src.cpp> <out.obj> <ann.json>  (uses vc6pp_env.bat)

Progress: 532 functions matched byte-exact (see build/match_report.json).
Recovered type: Obj (src/types.h). Pattern families in src/patterns*.cpp.
Bulk accessor sweep: tools/_accessor_gen.py auto-generates matching C++ for simple
  thiscall getters/setters/const-setters/ne-compares (src/accessors_auto.cpp).
Note: Hex-Rays return types are unreliable; many "return this" funcs are void.
