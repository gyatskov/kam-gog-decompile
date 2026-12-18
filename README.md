# Knights and Merchants (GOG Release) Matching Recompilation

**DISCLAIMER**: BYOA: To run the executable you need a legally obtained copy of the game (only tested with the US GOG Release `1.58 SR2`). This repo does not and will never ship game assets.

This is the second attempt, following a manual take analyzing strings and imports with IDA which yielded ~200 function guesses.
The present repo has been published at around ~50% game functions reconstructed byte-exactly.

## Goals

 * Somewhat readable and IDE-navigatable C/C++ source code
 * Matching Build: Binary compatibility with the original .exe 
 * Documentation of interesting techniques/compiler quirks for projects to come

## Non-Goals

 * Rust rewrite
 * Competing with KAM Remake (their source code was not used as for this project)

## Maybe goals (separate branch)

 * QoL improvements (Widescreen, etc.)
 * modern toolchain support
 * multi-platform support
    - wasm
    - Linux
    - Android
 * UTF8
 * i18n

# Identified Toolchain 

 * VC6 with Processor Pack build 9044
 * C1XX 12.00.8964
 * C2 13.00.9044
 * `@comp.id 0x312354` (build 9044)

Compiler flags: `/Od /Gd /Zp1 /MT /GX` (static `/MT` CRT, C++ EH on), no RTTI (`/GR-`)

**Codegen quirks reference: [VC6_QUIRKS.md](VC6_QUIRKS.md)** — consult when a hand-written
function won't byte-match (SEH/constructor frames, stack-slot allocation, branch layout,
global-pointer/virtual-call forms, etc.).
Shoutout to [CriminalRETeam/gta2_re](https://github.com/CriminalRETeam/gta2_re/blob/690da97ac22986f1801ea2e1628fc34744118e90/docs/matching_quirks.md?plain=1#L4).

PP toolchain expected at C:\tools\vc6_9044 (from gh nolffan/toolchains msvc-6.00-9044).
Build/match with: check.bat <src.cpp> <out.obj> <ann.json>  (uses vc6pp_env.bat)

## Targets & Progress

**Phase 1 (ongoing)**: Byte-exact (modulo resource icons) recompilation of game functions

**Phase 2**: Toolchain cleanup, generation of navigatable source code, CMake wrapper

**Phase 3**: Readable C/C++ code, still byte-exact output

Current Progress: **1505 / 2110 game functions** matched byte-exact (see build/match_report.json).

Of the 4387 total identified functions:
  - 1505 matched byte-exact
  - 605 game functions still to match
  - 328 CRT (byte-identical to libcmt, library code)
  - 1742 jmp-thunks + 191 import-jumps + 16 tiny stubs (linker artifacts, not hand-matchable)

"Game functions" = matched + remaining real code = 2110 (excludes thunks/import-jumps/stubs/CRT).
Recompute the breakdown with: `py tools/_census_full.py`

All 602 manual-hint functions currently match; the former constant-first register-allocation
blockers (`S491C25`, `S49297B`, `S49455F`, `S49461C`, `S490798`) are matched via VC6 inline
`__asm` in `src/manual_hints.cpp`, as are the naked-asm map-clear loops `S412E21`/`S41312F`
(see VC6_QUIRKS.md §6).
(CRT count was 127 until `crt_tag.py` was fixed to index every `.text` COMDAT section in a libcmt
member, not just the first — that recovered ~201 library functions incl. `_ValidateRead/Write/Execute`.)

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


## IDA Notes

Hex-Rays return types are unreliable; many "return this" funcs are void.
