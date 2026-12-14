# Knights and Merchants (GOG Release) Matching Recompilation

# Identified Toolchain 

 * VC6 with Processor Pack build 9044
 * C1XX 12.00.8964
 * C2 13.00.9044
 * `@comp.id 0x312354` (build 9044)

Compiler flags: `/Od /Gd /Zp1 /MT /GX` (static `/MT` CRT, C++ EH on), no RTTI (`/GR-`)

**Codegen quirks reference: [VC6_QUIRKS.md](VC6_QUIRKS.md)** — consult when a hand-written
function won't byte-match (SEH/constructor frames, stack-slot allocation, branch layout,
global-pointer/virtual-call forms, etc.).

PP toolchain expected at C:\tools\vc6_9044 (from gh nolffan/toolchains msvc-6.00-9044).
Build/match with: check.bat <src.cpp> <out.obj> <ann.json>  (uses vc6pp_env.bat)

Progress: **1057 / 2311 game functions** matched byte-exact (see build/match_report.json).

Of the 4387 total identified functions:
  - 1057 matched byte-exact
  - 1254 game functions still to match
  - 127 CRT (byte-identical to libcmt, library code)
  - 1742 jmp-thunks + 191 import-jumps + 16 tiny stubs (linker artifacts, not hand-matchable)

"Game functions" = matched + remaining real code = 2311 (excludes thunks/import-jumps/stubs/CRT).
Recompute the breakdown with: `py tools/_census_full.py`

Recovered type: Obj (src/types.h). Pattern families in src/patterns*.cpp.

Bulk accessor sweep: tools/_accessor_gen.py auto-generates matching C++ for simple
  thiscall getters/setters/const-setters/compare-setcc, indexed array/pointer/2D accessors,
  bitfield extract/assign, multi-field constant inits, arg->field setters, and
  call/forwarder wrappers (src/accessors_auto.cpp, built by tools/_accessor_map.py).

Manual hints: named functions from manual-hints.txt hand-reconstructed in
  src/manual_hints.cpp (EA-tagged symbols S<ea>/f<ea>), mapped by tools/_manual_map.py
  and matched via tools/match.py. Targets the small/medium real functions the bulk
  sweep can't template (callbacks, Win32 wrappers, game-logic one-offs).
  Build it with `/c /Od /Zp1 /GX` (the SEH ctor hints need EH frames).
  Some functions were compiled /O1 (not /Od): those live in src/manual_hints_o1.cpp,
  built with /O1 /Gd /Zp1 /GX (see VC6_QUIRKS.md §8).

# IDA Notes

Hex-Rays return types are unreliable; many "return this" funcs are void.
