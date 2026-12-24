# VC6 (build 9044) Codegen Quirks — Matching Reference

Distilled from matching-decompiling `KM_TPR.exe` (Knights and Merchants: TPR, GOG).
Purpose: when a hand-written function won't byte-match, consult this list — the mismatch
is almost always one of these codegen quirks, not wrong logic.

Toolchain: VC6 + Processor Pack, build **9044** (`@comp.id 0x312354`), at `C:\tools\vc6_9044`.
Flags that reproduce the game: **`/Od /Gd /Zp1 /MT /GX`** (no RTTI). Env: `call vc6pp_env.bat`.
Build/match one file: `check.bat <src.cpp> <out.obj> <ann.json>`.
Bulk/manual matching: `tools/_accessor_gen.py`, `tools/_manual_map.py`, `tools/match.py`.
Disassemble target: `py tools/_dump.py <EA>...` (normalizes relocs/call targets to 0).
Disassemble an OBJ: `py tools/_odis.py <obj>`.

`match.py` zeroes call/jmp operands and relocations on BOTH obj and exe, so symbol/global
addresses compare as 0. A function matches only if length AND every normalized byte agree.

---

## 1. Calling convention / thiscall

- **thiscall prologue**: `push ecx; mov [ebp-4],ecx` saves `this`. Every member access
  reloads `this` from `[ebp-4]` (no register caching at `/Od`).
- **`this` slot depth**: `[ebp-4]` with no locals; deeper (`[ebp-8]`, `-0x10`, ...) when
  locals/SEH occupy the low slots. The slot position is a frequent mismatch source.
- **First call uses leftover `ecx`**: if the very first statement is a call and `ecx` still
  holds `this` from the prologue, VC6 may emit `call` with NO `mov ecx,[ebp-4]` reload.
  A *free* function called first also shows no reload. If your obj emits an extra
  `mov ecx,[ebp-4]` the target lacks, the callee is likely a **free function**, not a member.
  (Example: LoadMissionMap 0x45871D first call `g` is free.)
- **`return this`** adds a trailing `mov eax,[ebp-4]`. Constructors end with `mov eax,this`.
- **Member vs free**: member calls set `ecx=this`; free calls don't. `__stdcall` free calls
  have NO `add esp,N` after (callee cleans); `__cdecl` calls DO (`add esp,4*N`).
- **char/word args** are passed with stale high bits: `mov al,[x]; push eax` (char) or
  `mov ax,[x]; push eax` (word) — NOT zero-extended. Match by declaring the param
  `char`/`unsigned short`, not `int`.
- **uchar/ushort return** is zero-extended by the caller: `and eax,0xff` / `and eax,0xffff`,
  or `xor edx,edx; mov dx,ax; mov eax,edx`. An `int` return of a small field uses the
  xor+mov form; a direct `unsigned short` return uses `mov ax,[...]` only.

## 2. SEH / C++ object exception handling (`/GX`)

The SEH prologue is `push -1; push <handler>; mov eax,fs:[0]; push eax; mov fs:[0],esp`.
The `[ebp-4]` dword is the EH **state** (try-level / object-constructed flag).

- **Minimal SEH frame (no `sub esp`, no ctor/dtor calls) = a CONSTRUCTOR with a destructible
  base class.** State goes -1 -> 0 after the base ctor, -> -1 at end. Reproduce with
  `struct B{B();~B();}; struct S:B{...; S(args);}; S::S(args):B(){...}`.
  (Cracked: CreateGameState 0x4878E0, InitializeUIControl 0x479850, LoadAviFile_0 0x487F90.)
  A constructor WITHOUT a destructible base/member gets NO SEH.
- **SEH + local object**: a local C++ object with ctor/dtor gives `sub esp`, the object's
  ctor called with `lea ecx,[ebp-obj]`, state 0 after ctor, -1 before dtor, dtor at end.
  (LoadMissionFromFile 0x41AA50, LoadSoundFile 0x451526.) The local object's **size controls
  the frame** — see quirk 4.
- **Nothrow inference gates nested-block EH states**: a scoped object `{ Obj o(..); f(&o); }`
  only gets the `state N ... state -1` stores if `f` is a **C++ (potentially-throwing)** function.
  If `f` is `extern "C"` (inferred nothrow), VC6 sees no exception risk and emits NO state stores
  (28 bytes short for two objects). Declare the called helper as a plain C++ `void __cdecl f(void*);`
  (NOT extern "C") to get the states. (InitializeMapFromFile 0x4074D0 — matched, states 0/1 news +
  2/3 scoped objects.)
- **`new Obj(args)`** gives: `push size; call operator new; add esp,4; mov [ebp-4],0;
  test ptr; je null; <ctor>; ...; mov [ebp-4],-1`. (LoadStructuredData 0x49377E — not yet matched.)
  Our `new T(args)` emits ONE ctor call (member ctors live inside it). Some targets instead emit
  the member ctors INLINE in the new-frame (`lea ecx,[p+off]; call memberCtor`) followed by a
  separate ctor-body call — not reproducible with a plain `new T(args)` / implicit ctor / base-ctor
  model. (DirectInputCreate 0x48B9B0.) Also note a `push 0` that is 5-byte `68 00000000` is a
  relocatable global (e.g. a REFIID), not literal 0.
- **Standard `new T(arg)` IS reproducible** when it emits a single ctor call (no inline member
  ctors): `field = new T(&g);` → `push size; call new; state N; test; je null; push &g; ecx=p;
  call ctor; result=p; ...; state -1`. Sequential news use EH states 0,1,2 with -1 between.
  A `push 0` ctor arg that is `68 00000000` is a global pointer arg, not literal 0.
  (LoadAssets 0x449E40 — matched, 3 news.)
- `__try/__except` and `__try/__finally` add callee-saved regs (`push ebx/esi/edi`),
  `add esp,-N`, and a handler block — they do NOT produce the minimal constructor frame.
- **SEH DESTRUCTOR (cleanup + member + base form — SOLVED)**: a virtual dtor whose body calls
  a cleanup method, with one destructible member and a destructible base, emits:
  SEH prologue; `this`@`[ebp-0x10]`; `mov eax,this; mov [eax],0` (vfptr=vtable, reloc);
  `mov dword [ebp-4],1` (state 1); `mov ecx,this; call cleanup`; `mov BYTE [ebp-4],0` (state 0,
  **byte** store — high bytes already 0); `mov ecx,this; add ecx,off; call memberDtor`;
  `mov dword [ebp-4],-1`; `mov ecx,this; call baseDtor`; SEH epilogue. Reproduce with
  `struct B{virtual ~B();}; struct M{~M();}; struct S:B{char pad[off-4]; M m; void cleanup(); virtual ~S();}; S::~S(){cleanup();}`
  (pad sized so `m` lands at `off`; base vfptr occupies 0..4). The state-0 store is a BYTE
  (`c645fc00`), states 1/-1 are DWORD — our C1XX reproduces this exactly.
  (0x472400/0x472C50 matched: cleanup+member@0x4d+base; 0x491840 matched: cleanup+2 members
  @0x18/@0xc, no base — `struct S{char pad0[8]; Ma a; char pad1[0xb]; Mb b; void cleanup(); virtual ~S();};`
  members destroyed reverse-declaration b@0x18 then a@0xc.) Cleanup helpers themselves match as
  plain thiscall `void f(){h1();h2();h3();}` (0x4761FD) / `void f(){h();}` (0x436080).
  Dtor symbols are `??1S<ea>@@UAE@XZ` (virtual); `_manual_map.py` now maps `??1S<ea>@@`.
  NOTE: declare `cleanup()` only (no body) in the dtor's struct so it isn't auto-mapped to the
  dtor's EA; match the cleanup body separately under its own `S<cleanupEA>` struct.
- **SEH CONSTRUCTOR family (`field0=0; h(args)` — SOLVED, 20+ matched)**: most of the
  "SEH dtor candidates" from `_dtor_scan2.py` are actually CONSTRUCTORS — the `mov [eax],0`
  (`c70000000000`) is `field0=0`, NOT a vfptr store, and call B is a member `h(args)`, not a
  dtor. Shape: SEH; `this`@`[ebp-0x10]`; `call Base(this)`; `mov dword [ebp-4],0`;
  `mov eax,this; mov [eax],0` (field0=0); push args right-to-left; `call h(this,args)`;
  `mov dword [ebp-4],-1`; `mov eax,this` (return this); `ret N`. Reproduce with
  `struct Base{Base();~Base();}; struct S:Base{int field0; void h(ts); S(ts);}; S::S(ts):Base(){field0=0;h(args);}`
  (empty base → field0 at offset 0). The base needs ctor+dtor DECLARED (destructible → SEH).
  Arg types from the push reads: `mov r8,[ebp+X]`=unsigned char, `mov r16`=unsigned short,
  `mov r32`=int (capstone prints disp 8 as decimal `8`, not `0x8` — parse both).
  **Generator: `tools/_ctor_gen.py`** emits these from the push sequence; build ann with
  `tools/_obj_ann.py <obj> <ann>` (maps `??0S<ea>@@`). 16 auto-generated (0x487E60/0x4724A0/
  0x4728E0/0x435BF0/0x4727B0/0x472CD0/0x43CB90/0x448FC0/0x479700/0x449750/0x4721C0/0x43CE10/
  0x472A10/0x449230/0x4490A0/0x449370) + 4 hand-written specials:
  - **struct-by-value arg** (`sub esp,0x10; mov reg,esp; 4× mov [reg+off],r32`): a 16-byte
    struct param `struct St16{int a,b,c,d;};` passed by value (0x45BF10 `h(St16)`,
    0x435F30 `h(St16,uchar)`, 0x43CF50 `h(St16,uchar,ushort,ushort,int,int)`).
  - **uchar→int forwarding mask** (`mov edx,[ebp+X]; and edx,0xff; push edx`): the ctor param
    is `unsigned char` but `h`'s corresponding param is `int` — the conversion zero-extends via
    `and 0xff` (0x449930: ctor `(...,uchar a5,...)` vs `h(...,int,...)`).
- **Member-ctor SEH variants (matched)**: `call Base; state 0; call memberCtor(this+off);
  field0=0; h(arg); state -1` — the member has a ctor but NO dtor (non-destructible → no state
  increment): `struct Sub{Sub();}; struct S:Base{int field0; char pad[off-4]; Sub m; void h(ushort); S(ushort);};`
  (0x487D30, member@0x20). And `call m1(this+0xc); state 0; call m2(this+0x18); state 1(byte);
  call sub.m(this+0x2c); field0=0; state -1` — 2 destructible members + a non-destructible
  subobject whose method is called in the body: `struct S{int field0; char p0[8]; SubA a;
  char p1[0xb]; SubB b; char p2[0x13]; SubC c; S();}; S::S(){c.m();field0=0;}` (0x435FD0).
  The `_dtor_scan2.py` SEH ctor/dtor block is now FULLY cleared (0 candidates).
- **Nested cdecl-call cleanup ctor (SOLVED)**: `field0=0; h(a1, a2, g(a3), a4, a5, a6)` where
  `g` is a free `__cdecl` function (1 arg) whose result is an inner argument of `h`. VC6 pushes
  h's rightmost args (a6,a5,a4) first, then evaluates `g(a3)` (`push a3; call g; add esp,4; push
  eax`), then pushes a2,a1 and calls h — the §4 "outer arg pushed before inner call" pattern.
  `struct S:Base{int field0; void h(int,ushort,int,uchar,ushort,uchar); S(int,ushort,ushort,uchar,ushort,uchar);};
  S::S(int a1,ushort a2,ushort a3,uchar a4,ushort a5,uchar a6):Base(){field0=0;h(a1,a2,g(a3),a4,a5,a6);}`
  with `extern "C" int __cdecl g(ushort);`. The `add esp,4` after g (NOT after h) is the giveaway
  that g is cdecl and its arg a3 is consumed mid-push-sequence. (0x43CCC0 matched, 122B, ret 0x18.)
- **Large-class manual-cleanup DESTRUCTOR (7-call, SOLVED)**: a virtual dtor of a big class
  (fields to 0x56872) with a destructible base but NO destructible members (cleanup is manual in
  the body) → SEH state just `0` (body) → `-1` (base dtor), `this`@`[ebp-0x14]` with a loop
  counter `i`@`[ebp-0x10]` (`sub esp,8`). Body order: vfptr store; state 0;
  `if (ucharField) m1(0,0);` (thiscall member, `xor edx; mov dl,[ecx+off]; test`);
  `if (g1) g1->fn(0);` (**virtual THISCALL** — `push 0; mov eax,[g1]; mov edx,[eax]; mov ecx,[g1];
  call [edx+0xb4]`, this rides in ecx, only the int arg pushed — NOT `__stdcall` which would add
  an extra `push this`); `imp1();` (**dllimport** → `call [IAT]` ff15, not direct e8);
  `for (i=0;i<7;i++) imp2(&arr[i]);` (arr `char[7][0x18]`@0xddc → `imul ecx,i,0x18; lea
  eax,[this+ecx+0xddc]`, imp2 **dllimport**); `g2=0;` (global int); `if (ptrField) free(ptrField);`
  (cdecl, `add esp,4`); `memset((char*)this+4, 0, 0x56872);` (cdecl, `push size; push 0; mov ecx,this;
  add ecx,4; push ecx; call; add esp,0xc`); state -1; base dtor(this). Reproduce with huge `char pad[]`
  arrays to place fields at their offsets (0xdd8/0x3c590/0x1945d), `struct Base{virtual ~Base();};`,
  interface with 45 dummy `virtual void` (thiscall) then `virtual void fn(int)` at vtable+0xb4.
  (0x48827A matched, 249B.) KEY: distinguish `call [IAT]` (ff15 → `__declspec(dllimport)`) from
  direct `call rel32` (e8 → plain extern); and virtual thiscall (ecx=this, no push) from virtual
  `__stdcall` (extra push this).
- **Struct-by-value + destructible-member ctor forwarding (SOLVED)**: base ctor + a destructible
  member at offset 0x4d + `field0=0` + `h(St16, ushort, uchar, int[, int, int])` where the 16-byte
  struct is passed by value. Shape: `call Base(this); state 0(dword); call memberCtor(this+0x4d);
  state 1(BYTE); field0=0; push trailing args right-to-left; sub esp,0x10; mov reg,esp; 4× struct
  copy; call h(this,...); state -1; return this`. The destructible member (ctor+dtor) gives the
  state-1 byte store; a ctor-only member would NOT (see 0x487D30). Reproduce:
  `struct Base{Base();~Base();}; struct Sub{Sub();~Sub();}; struct S:Base{int field0; char pad[0x49]; Sub m; void h(St16,ushort,uchar,int); S(St16,ushort,uchar,int);}; S::S(St16 a,ushort b,uchar c,int d):Base(){field0=0;h(a,b,c,d);}`
  (0x472300 `h(St16,ushort,uchar,int)` ret 0x1c; 0x472B50 `h(St16,ushort,uchar,int,int,int)` ret 0x24).
  The struct-copy dest/src registers (ecx vs eax, edx/eax vs ecx/edx) follow C2 regalloc from the
  trailing-arg count — matching the arg list reproduces them exactly.
- The SEH handler offset and funcinfo are reloc-normalized, so any handler matches.

## 3. Global objects & virtual calls

- **Global objects are POINTERS**: `mov ecx,[globalAddr]` (8b0d), not `mov ecx,offset` (b9).
  Declare `static T* g;` and use `g->m()`. Using a static instance `static T g; g.m()`
  emits `mov ecx,offset g` and will NOT match. (RunGameSession 0x460715, LoadMissionMap.)
- **Virtual call** `mov eax,[g]; mov edx,[eax]; mov ecx,[g]; call [edx+off]`: reproduce with
  a class whose target method is the (off/4)-th virtual. Pad with dummy virtuals before it.
  (ConnectToGameNet 0x488373 = 37th virtual at vtable+0x90; HandleGameSessionInput 0x485AF2
  uses vtable+8.) Chained `g->k()->m()` works when `k()` returns a pointer.
- **COM-style `virtual __stdcall`** pushes `this` as an explicit first stack arg (unlike
  `virtual` thiscall where it rides in ecx). `p->Initialize(&g, out)` emits
  `push out; push &g; <load vtbl to edx>; push p; call [edx]`. The same object's helper
  methods can be recast (`((SHELPER*)this)->m()`) so one class per EA stays matchable.
  (CreateDirectPlayInterface family all matched: 0x495BC0, 0x495D74, 0x495DD8, 0x495EBC, 0x495FD2, 0x4961DC, 0x49608E.)
- **`virtual __stdcall` obj-as-arg (the "vtable obj-as-arg group" — SOLVED)**: a call
  `p->fn(p, ...)` where `fn` is a true virtual `__stdcall` member emits the object pointer
  TWICE — once as the vtbl base, once as the pushed `this` arg — with the vtbl deref BETWEEN
  the two loads and the `push this` AFTER it: `mov edx,p; mov eax,[edx+off]` (base) /
  `mov ecx,p; mov edx,[ecx+off]` (arg) / `mov edx,[edx]` (vtbl) / `push ecx` / `call [edx+N]`.
  With zero explicit args (0x48EFBD): `if(!(f0&4)) f1e->fn();` where `fn` is the (0x6c/4)=27th
  virtual `__stdcall`. With args (0x49687C/0x49698A): explicit args pushed right-to-left first,
  then the base/arg/vtbl/push-this sequence; `fn` is the (0x68/4)=26th virtual. This is NOT a
  C-style free fn-ptr `vt[N](self)` — that form pushes self BEFORE the vtbl deref and never
  matches. Pad the interface with dummy `virtual __stdcall` decls (no bodies needed; /c only).
- **Global arrays indexed by a global byte**: `mov cl,[gIdx]; shl ecx,5; mov dx,[ecx+base]`
  = `gArr[gIdx].field` with `sizeof(entry)=32`. (LoadMissionMap.)

## 4. Stack frame / local allocation (the stubborn ones)

- **VC6 allocates char arrays BEFORE scalars** regardless of declaration order. A loop
  counter declared first can still land BELOW a char buffer. This blocked SaveTheGame
  (0x458113, 98.5%): target `i` at `[ebp-0xe]` (top), ours at `[ebp-0x82]`.
- **Local C++ object size shifts the whole frame.** Changing the object's data member size
  (e.g. `char d[8]` -> `char d[4]`) changes `sub esp` by that amount and moves `this`/locals.
  SaveTheGame needed `char d[4]` (object allocated 8 bytes) to get `sub esp,0x7c`.
  LoadSetupCfg (0x485B5F) frame is off by one dword — object/buf allocation quirk, unmatched.
- **Buffer size often does NOT change `sub esp`** (VC6 rounds/allocates it fixed); the object
  size is the real lever. Don't waste iterations tuning the char buffer size.
- **Large locals (>1 page) emit `mov eax,N; call __chkstk`** instead of `sub esp,N`. N is the
  TOTAL local bytes: deduce each member's size from the offsets (e.g. LoadVideo 0x486A50:
  chkstk 0x2d38 = buf[0x2848] + object[0x4f0], object at -0x2d44, buf at -0x2854). A mid-function
  scoped object whose block ends before the trailing calls reproduces the dtor placement. Large
  aggregate + SEH functions ARE matchable this way (not all aggregate cases are front-end-blocked).
- **Loop-var placement**: a `for`-init var vs a function-scope var land in different slots.
  Target may place the counter at the TOP slot (declared-first position). Try function-scope
  declaration, but see the array-before-scalar quirk above.
- **Unused reserved temp**: some targets reserve an extra dword (a dead temp) that shifts the
  frame. CleanupSamples (0x451868) matches with a dead `int dummy;` local (this=-0xc, i=-6).
- **Slot-layout rule + "this-in-middle" group (ResetChannelVolumes SOLVED)**: the /Od frame is
  `[named locals (name-driven order, top->)] [this spill] [compiler temps (bottom)]`. `this` is
  NOT always the bottom slot — it is below all *named* locals but ABOVE compiler *temps*. A probe
  with 69 named locals put `this` at the very bottom (-0x118) after all of them, and 152 renames
  of a named int local never moved it below `this`. So a target with `this` in the *middle* and a
  dword/byte at a lower slot has a **compiler temp** there, not a named local.
  **ResetChannelVolumes 0x486464** (c=-0xc, this=-8, i=-4): the -0xc dword is a **switch-selector
  temp** — an empty `switch (f1) {}` evaluates the selector into a zero-extended int temp
  (`xor ecx,ecx; mov cl,[eax+1]; mov [ebp-0xc],ecx`) and emits NO dispatch, leaving a dead temp
  below `this`; `for(int i...)` gives i=-4. Matched with `switch (f1) {}` before the body.
  (Same layout as 0x406EF9, whose -0xc temp is a real switch selector; 0x41DF33's -0xc byte temp
  is an `if (p->f6)` condition temp; volatile reads also make a temp below `this`, e.g. `f1;` on
  a `volatile unsigned char f1` → byte temp at -9.) So for the other 11 targets in this group,
  identify what *expression* creates the temp (switch selector, volatile read, condition, fild,
  return value) instead of blaming the front-end.
  The toolchain C1XX **is** 12.00.8964 (cl.exe's own version string says 8804, but c1xx.dll is
  12.00.8964 — matches the game), so no `<other-front-end>` excuse.
  **C:\tools\vc6 is NOT usable** (it is a clang-cl shim with a cl.exe wrapper, not a real VC6).
- **Aggregate-slot order is ALSO name-driven (CreateWindow SOLVED)**: aggregate-vs-scalar slot order
  is not fixed "aggregates top / scalars bottom" — it follows the same name-driven identifier order as
  scalars. Probe: `Agg x; int a,b,c;` puts the 40-byte aggregate at the BOTTOM (-0x34) and a/b/c at
  -4/-8/-0xc, while `Agg wc; int atom,width,height;` interleaves them. CreateWindow 0x4847C6 matched
  by naming the WNDCLASS `x` and the ints `a`,`b`,`c` (aggregate bottom, scalars top), and passing
  lpClassName/lpWindowName as string literals ("JOYMANIA"/"Knights&Merchants TPR") so they emit
  `push offset` (68h, reloc) not `push 0` (6Ah). SaveTheGame 0x458113 / LoadStructuredData 0x49377E
  still pending (SEH + new-in-loop frames), but retry with renamed aggregates before blaming the front-end.
- **Same-type local slot order is NAME-driven, not declaration order (SOLVED)**: C1XX 8964 `/Od`
  assigns stack slots to same-type locals by an internal identifier-table order that depends on the
  variable NAME, not on declaration order or first-use order. Swapping two declarations `int i; int j;`
  vs `int j; int i;` yields the SAME slots; renaming does flip them. Empirical single-letter order
  (top slot first) for a 26-int probe: `p q a r b s c t d u e v f w g x h y i z j k l m n o`
  (relative order can shift when other locals are added — hash-bucket collisions; verify by probe).
  RecalculateTerrainShading 0x4124DC (the 92% "nested-counter slot" near-miss) matched by naming the
  OUTER counter `j` and the INNER `i` (i lands at -8, j at -0xc) and declaring both `unsigned`
  (`jae` not `jge`). Passing an `int`/`unsigned` local to a `char` param gives `mov al,[x]; push eax`.
  This likely unblocks several "<other-front-end>" slot-order targets — retry them with renamed locals
  before concluding they need a different front-end.
- **Result temp below `this` means ternary, not a named local**: target has `this` at -4 and a dword
  result at -8 assigned 1/0 by two branches and returned. That is `/Od` ternary
  `return (cond) ? 1 : 0;` (compiler result temp below `this`); a named `int r; if (...) r=1; else
  r=0;` puts the named local ABOVE `this` (this at -8, r at -4). (0x47DD60 — matched with ternary.)
- **Outer arg pushed before an inner call is NOT a cleanup merge**: `strncpy(dst, F(), 0x3e8)` pushes
  the cdecl count `0x3e8` FIRST (right-to-left arg order), then calls the zero-arg stdcall `F()`,
  then pushes eax/dst and calls strncpy with the original push still on the stack (`add esp,0xc` at
  the end). If F is mistakenly prototyped with a size arg, our C1XX pushes a second `0x3e8` and
  cleans F's arg with `add esp,4` (8 bytes more). Always cross-check the import prototype in IDA:
  `Fsgs_QueryInterfaceName` is `int()` — no args. ConnectFsgs 0x4880A0 (the ~98% "near-miss") then
  matched immediately (SEH ctor, big memset, fsgs dllimports, thiscall vtable tail all matched).
- **Nested blocks** move a local object's dtor to block end (adds code) — usually wrong.

## 5. Branch / control-flow codegen

- **Out-of-line then/else**: target `test; jne BODY; jmp END; BODY:...` is produced by
  `if(!cond){}else{BODY}` (empty then) or `if(cond){BODY}else{...}`. A plain
  `if(cond){BODY}` gives `test; je SKIP; BODY; SKIP:` (different layout).
  (ClearPalette 0x45EF2E, ReadTextParserWord 0x45E352.)
- **Merged fail block**: multiple `return 0` paths sharing one `xor eax,eax; jmp end` need
  `if(!(A && B)) return 0;` or `if(A==0 || B==0) return 0;` — the `||`/`&&` merges them.
  Separate `if(!A)return 0; if(!B)return 0;` emit separate inline returns. (ReadStructuredFile2.)
  **Polarity matters**: `if (A && B) return 1; return 0;` emits `ja Lfail` for BOTH conditions,
  while `if (!A || !B) return 0; return 1;` (i.e. `if (a1 > lim || a2 > lim) return 0; return 1;`)
  emits `ja Lfail` for the first and `jbe Lret1` for the second with the fail block shared —
  matching 0x4125EB. If the second branch is `jbe` instead of `ja`, flip `&&`→`||` (or vice versa).
- **`do{...}while(cond)`**: the back-edge is the loop condition (`cmp; jne LOOP`), fall-through
  exits. Use do-while when the target's back-edge is a condition compare. (ErrorMessage 0x48EF79.)
- **`while(1)` is NOT folded at /Od**: emits `mov edx,1; test edx,edx; je EXIT` for the condition,
  and the back-edge jumps to that re-test (not straight to the body). A `break` inside jumps to
  EXIT. Don't replace with `for(;;)` (unconditional) — the constant-test bytes are required.
  (RNG01 0x46E138.)
- **`while(*p!=c){ if(*p++==0 || p>lim) return 0; }`**: the `||` merges the two fail paths into
  one block; a named `char ch=*p;` local adds a stack slot — use `*p++` to keep it in a register.
  (SeekTextParserCharacter 0x45DF44.)
- **`&&` chain bounds checks**: `if(x!=0 && x<n-1 && y<m-1 && y!=0)` emits a sequence of
  `je/jae end` then `jne cont`. (RecalculateTerrainCellShading 0x4123C8 — also needs esi regalloc.)
- **Invariant guard + short-circuit `while`**: `if (f4 >= f0) return; while (f18(m(f8)) && f8 < f0 - 1) f8++;`
  emits `cmp f4,f0; jb BODY; jmp END; BODY: call...; test; je END; ...; cmp f8,f0-1; jae END; inc f8; jmp BODY`.
  A `while (f4 < f0)` guard instead re-tests f4 every iteration and inverts the branches. (0x41F1E0.)
- **Extra continue trampoline**: a redundant `continue;` as the last statement of an inner
  `if` block in a `for` body (`if(!cond){ ...; continue; }`) makes VC6 emit a separate
  out-of-line continue label (`jmp LOOP`) instead of merging it with the loop back-edge, so the
  target has two adjacent `jmp LOOP`s. Without the trailing `continue` the back-edge is merged
  (3 bytes shorter). (CleanupSamples 0x451868.)

## 6. Expression codegen

- **`%` by power of 2** (signed): `and reg,0x8000000(k-1); jns L; dec reg; or reg,~(k-1); inc reg`.
  The sign-fixup is the giveaway. `%2`->mask 0x80000001, `%4`->0x80000003, `%8`->0x80000007.
- **`x & ~mask`** on a field: 32-bit `and ecx,0xFFFFFF..` even for byte fields.
- **unsigned char vs signed char compare**: `ucharBuf[i] != 0xff` zero-extends
  (`xor eax,eax; mov al,[...]; cmp eax,0xff` — 5-byte imm), while `charBuf[i] != 0xff`
  sign-extends (`movsx eax,byte [...]; cmp eax,-1` — 3-byte imm8). Declare the buffer
  `unsigned char` to get the zero-extend form. (RNG01 0x46E138.)
- **unsigned char parameter to helper**: declare the helper's matching parameter as `unsigned char`;
  declaring it `int` adds a 5-byte `mov eax,[ebp+0x10]; and eax,0xff` before `push eax` instead of
  the target 3-byte `mov al,[ebp+0x10]` (0x473E66).
- **`(a + K) % M`** and **`(a % M) != 0`** (`neg; sbb; neg` bool normalize) are distinct forms.
- **`!= 0` bool normalize**: `xor ecx; cmp ecx,eax; sbb edx,edx; neg edx` materializes a 0/1.
  A plain `if(g())` is just `test eax; je`. It appears when the condition is itself a comparison
  coerced back to bool: `if ((g() > 0) != 0)` with `g()` returning unsigned reproduces it.
  (CleanupFileHandle 0x48B6F5 — matched.)
- **averaging `(a+b)/2`**: `add; cdq; sub eax,edx; sar eax,1`. **`abs(x)/x*20`** clamp uses
  `call abs; cdq; idiv`. (RecalculateTerrainCellShading.)
- **`x*stride + base`** with a bounds check: `cmp; jae/jb fail; imul; add`. (IDX_MUL_ADD family.)
- **`return (g() & M) == K`**: `call; and eax,M; xor ecx; cmp eax,K; sete cl; mov eax,ecx`.
- **Masked bool checks + unmasked final return** (was thought blocked, now matched): a subobject
  method checked as `(unsigned char)sub.m()` emits `call; and eax,0xff; test eax,eax`, while a final
  `return sub.m()` is a fresh **unmasked** call. Declare `m()` returning int/ushort and cast EACH
  condition to `(unsigned char)`; do NOT make `m()` itself return uchar. `return 0xffff` on a ushort
  return when eax==0 emits `or ax,0xffff` (not `mov ax`). Loop forms: `while(a1>0){a1--;...}` with a
  ushort arg decrements the param word in place (`mov cx,[ebp+8]; sub cx,1; mov [ebp+8],cx`) and
  tests via `mov eax,[ebp+8]; and eax,0xffff; test; jle`. (0x47551F/0x476263, 0x49653A/0x496705/0x496767.)
- **`if(c){do{...}while(c);}`** guard+do-while: top check `je end`, body, bottom check `jne body`,
  then a trailing standalone call. Field-zeroing order follows source assignment order, not offset.
  (0x475BC0/0x476CFB.)
- **constant-first register `&`/`|` form (resolved via inline asm)**: targets load the mask into a
  register first (`mov eax,1; ... and edx,eax`; `mov ecx,K; ... or eax,ecx`). Every literal/const/enum/
  register/cast/shift/operand-order/volatile/bitfield/inline-function variant tried yields an immediate
  (`and ecx,1`, `or edx,K`). Match these with VC6 inline `__asm` in `manual_hints.cpp`: the compiler
  still emits the normal prologue/epilogue (`push ebp; mov ebp,esp; push ecx; mov [ebp-4],ecx` and
  `mov esp,ebp; pop ebp; ret N`), and `call` a C-linkage helper gives a normal rel32 relocation.
  (0x491C25, 0x49297B, 0x49455F, 0x49461C — all matched.)
- **Jump-table switch with inline table**: VC6 emits selector/jump tables inline in `.text` after
  the function. `match.py` now uses a `$L` static symbol immediately following a terminal `ret` to
  exclude those table bytes from the function extent, allowing a regular C++ switch reconstruction
  when its code matches. (0x43D618 — matched in C++; 0x421880 still uses the naked-asm workaround,
  with table operands referenced through extern symbols so DIR32 relocations normalize to zero.)
- **Compound `%=` evaluates the divisor first**: `f0 %= a1` emits `mov ecx,[ebp+8]; and ecx,0xffff`
  (divisor) THEN `xor eax,eax; mov ax,[edx]` (dividend), while `f0 = f0 % a1` emits the dividend
  first and the divisor second. If the `cdq; idiv ecx` setup order is reversed, use `%=`.
  (0x41F604 matched with `f0 %= a1`.)
- **unsigned short field passed to helper**: passing an `unsigned short` field to an `int` parameter adds
  zero-extension (`xor edx,edx; mov dx,[ecx]; push edx`); declaring the parameter `unsigned short` emits
  a bare `mov dx,[ecx]`. Declare the helper parameter `int` when the target has the `xor` (0x4265A5).
- **`switch` on an unsigned char field**: `switch (p->f29) { case 1: ... }` emits a byte temp below `this`
  and direct `cmp byte ptr [ebp-N],K`; a named `unsigned char` local plus `if (c == K)` instead packs the
  local beside `p` and promotes to `mov edx,[ebp-N]; and edx,0xff; cmp edx,K`. Use `switch` to get the
  byte-temp layout (0x410A4B).
- **byte `and cl,K` vs dword `and ecx,K` (UNMATCHED, 1B near-miss)**: `unsigned char f0; f0 &= 0x3f;`
  emits `xor ecx,ecx; mov cl,[eax]; and ecx,0x3f; mov [edx],cl` in our C1XX, but target 0x418780
  has `and cl,0x3f` (`80 e1 3f`, 8-bit AND). `&=`, `= f0 & K`, `(unsigned char)` cast, volatile,
  signed-`char` field, and bitfield (`uchar v:8`) forms all give the 32-bit form or a different
  bitfield mask/or sequence. Note the same function's `a1 <<= 6` on a byte param DOES emit 8-bit
  `shl al,6` — the 8/32-bit choice isn't consistent within the function. (0x418780, 60B, 59/60.)

## 7. Matching workflow tips

- Local stack slots are **name-driven** (§4), not declaration-order — rename locals to flip slot order.
- When a frame is off by 4, suspect the **local C++ object size**, not the char buffer.
- When a branch layout differs, try **empty-then/else**, **`||`/`&&` merging**, or **do-while**.
- When a temp adds a stack slot, use **`*p++` / inline expression** instead of a named local.
- When the first call lacks a `this` reload, the callee is a **free function**.
- When `mov ecx,[g]` vs `mov ecx,offset g` differs, the global is a **pointer**.
- **`push 0` as `68 00000000` (imm32) = a relocatable POINTER arg** (string literal, global array,
  or function pointer), NOT integer 0 (which is `6a00` imm8). Pass a string literal / `extern char g[]`
  / function name to reproduce it. `_dump.py` zeroes the reloc so it *looks* like `push 0` — check raw
  bytes. (CreateWindow 0x4847C6 class/window names; 0x45113E global buf; 0x4225B0 callback.)
- **ushort arg read as a word**: to get `mov ax,[ebp+X]; push eax` (not `mov eax,[ebp+X]; and eax,0xffff`),
  declare the CALLEE's corresponding param `unsigned short`. (0x478011.)
- **bool-from-int normalize**: `return 0 < m()` with `unsigned m()` → `xor ecx,ecx; cmp ecx,eax; sbb eax,eax;
  neg eax`; `return m() != 0` → `neg eax; sbb eax,eax; neg eax`; signed `m() > 0` → `test; setg`. (0x4495F0, 0x45F356.)
- A fall-through `return` (no explicit return) needs **`#pragma warning(disable:4716)`**.
  (DirectPlayEnumerate 0x497040.)
- **Local slot order by block scope**: outer-scope locals get higher slots (closer to ebp) than locals in an inner block, independent of type/declaration order; explicit assignment/declaration statements emit in source order. To match a target with a 2-byte local at -2 over a pointer at -8, use `unsigned short i; { T* p = ...; for (i = 0; ...) ... }` (0x458B5E). To initialize -8 before -4 while keeping y at -4, use `int y; { int x = 0; y = 0; ... }` (0x496817).
- **Switch case-0/default vs empty-if branch layout**: `switch (ucharField) { case 0: break; default: BODY; }` emits a byte selector temp below `this`, `cmp byte [ebp-N],0; je STUB; jmp BODY; STUB: jmp END; BODY:` (0x48636B). For a dword field, `if (field == 0) { } else { BODY }` emits direct `cmp dword [eax+off],0; jne BODY; jmp END` with no temp (0x450DB5); plain `if (field) BODY` emits a direct `je END`.
- **Union local byte-write/word-read**: `union { unsigned short w; unsigned char b; } u; u.b = 4; fn(u.w);` reproduces target `mov byte [ebp-2],4; mov ax,word [ebp-2]; push eax` (0x450DB5); a plain `unsigned short = 4` emits a word store instead, and `unsigned char` emits `movzx`.
- Iterate: edit -> `cl /c /Od /GX /Zp1` -> `_manual_map.py` -> `match.py`; read the
  `first diff @+offset` to localize the quirk.

## 8. Per-file optimization flags — some functions are /O1, not /Od

Not every game function was compiled `/Od`. A function whose shape is **deferred stack cleanup**
(one `add esp,N` after several cdecl calls instead of per-call cleanup), a **`leave`** epilogue,
**direct memory pushes** (`push dword [ebp+8]` instead of `mov reg,[ebp+8]; push reg`), and
**`xor eax,eax; push eax` repeated for several zero args** is `/O1` codegen. Compiling the same
source `/Od` gives per-call `add esp` + `mov esp,ebp; pop ebp` and `push 0` immediates instead.

- Matched: `f49FBD9`/`f49FC34` (0x49FBD9/0x49FC34) — `char buf[12]; fn1(buf,&a2,a2,0,0,0,0); fn2(buf,a1);`
  compiled **`/O1 /Gd /Zp1 /GX`** is byte-exact; `/Od` is not.
- Also `/O1`: the **frameless (FPO) wrappers** — no `push ebp`, args read via `[esp+N]`, e.g.
  `void f(int a1){ fn(a1,0x107,1); }` → `push 1; push 0x107; push [esp+0xc]; call; add esp,0xc; ret`;
  `int f(){ return fn()+0xc; }` → `call; add eax,0xc; ret`; `void f(){ fn(0xd); }` → `push 0xd; call; pop ecx; ret`;
  global fn-ptr stores `gRes=gFn(&gArg);` / `gFn(gVal);`. ~24 of these matched (0x49Cxxx/0x49Exxx/0x49Fxxx/0x4A0xxx).
  A 5-byte `push 0` (`68 00000000`) in these is `push offset global` (a pointer arg), not literal 0.
- `/O1` zeroes a memory field with `and dword [reg+off],0` (4B); if the target has `mov dword [reg+off],0`
  (7B), declare that field **`volatile`** to force the `mov` (matched `f49ADEE`).
- `/O1` tail-calls a pure forwarder `void f(int a){ fn(a); }` → `jmp fn`. If the target instead has
  `push [esp+4]; call fn; pop ecx; ret`, it is NOT a tail call — still unresolved (`f499390`).
- Branchless masks: `return g1 ? g2 : 0;` → `mov eax,[g1]; neg eax; sbb eax,eax; and eax,[g2]` (`f4A0FC3`).
  `abs`: `if(a<0)a=-a; return a;` → `mov eax,[esp+4]; test; jge; neg eax; ret` (`f499385`).
- **/O1 small-const materialization — CRT, NOT a game function (resolved)**: the "push 1; pop esi
  vs xor esi,esi+inc esi" near-miss at 0x49EF4B/0x49EF67 is `_ValidateRead`/`_ValidateWrite` from
  the VC6 CRT (`validate.cpp`), and 0x49EF83 is `_ValidateExecute` — all **byte-identical to
  libcmt.lib**, i.e. CRT library code, not hand-matchable game code. (The game's CRT was built by
  an older C2 that materializes const 1 as `push 1; pop reg`; our 9044 C2 uses `xor r,r; inc r` —
  the game exe has 0 `xor+inc` and 64 `push 1; pop reg` occurrences. Same @comp.id 0x312354, so it's
  a CRT-build difference, not source-flippable, and irrelevant since it's library code.)
  These were missed because `crt_tag.py`'s `coff_funcs` only indexed the FIRST `.text` section of a
  libcmt COFF member; VC6 COMDAT members have several `.text` sections each holding one function at
  value 0. Fixed to iterate every `.text` section per member → CRT count 127 → 328. Don't hand-match
  `_Validate*`; re-run `crt_tag.py` if the census looks off. (The field-OR blocker §6 is unrelated.)
- These live in **`src/manual_hints_o1.cpp`**, built with `/O1` (separate from the `/Od`
  `manual_hints.cpp`). Map/match the same way (`_manual_map.py` + `match.py`).
- `/O1` emits each function as its own COMDAT section; `match.py obj_func` was fixed to compute
  the extent **per section** (it previously assumed a single `.text`, giving the first COMDAT
  function size 0). `/Od` matching is unaffected.
- Do NOT try to match `/Od`-shaped functions (full if/else temp frames, masked-bool loops) with
  `/O1` — it over-optimizes them to branchless `setcc` (much shorter). The flag is per-function:
  decide from the target's shape, then compile that source with the matching flag.
- Source: GTA2 `docs/matching_quirks.md` ("Per-file compiler flags are real"). That doc is mostly
  `/O2` C2-optimizer behavior (slot sorting by ref-count, commutative operand sort, tail merging,
  constant-in-register thresholds) which does NOT apply to our `/Od`/`/O1` builds; the front-end
  facts (EH state numbering, nothrow inference from TU definition order, per-file flags) do.

## Status of hard functions (as of 1580 matched)

| Function | EA | Size | State | Blocking quirk |
|---|---|---|---|---|
| (SEH allocated-widget pair) | 0x43DAE7/0x43DB90 | 169/167 | **matched** | 16-byte local setup + nested `new` expression passed through assignment to preserve constructor return temp (§2/§4) |
| (selector/dispatch callback) | 0x43C4DF | 233 | **matched** | duplicated selector expressions and nested seven-argument callback preserve VC6 push order (§4) |
| (switch-dispatch handler) | 0x43D618 | 282 | **matched** | C++ `switch` generates a byte selector map plus indirect-jump table; trailing table symbols are excluded by `match.py` (§4) |
| (gouraud file-I/O pair) | 0x44E13F/0x44E1A9 | 106/98 | **matched** | SEH-scoped local file object with constructor/destructor helpers and `data\gfx\gouraud.dat` (§2) |
| (save-path file reader) | 0x440D80 | 153 | **matched** | scoped file object plus selected save path; read destination is an unaligned field at `this+0x381` (§2/§4) |
| (save-path file writer) | 0x440E19 | 139 | **matched** | SEH-scoped file object writes the same selected save path from `this+0x381` (§2/§4) |
| (entry scan loop) | 0x43B617 | 143 | **matched** | 16-bit index, 0xb-byte pointer stride, and `if (!predicate) continue` preserve branch polarity (§4) |
| (entry registration) | 0x43B6BB | 214 | **matched** | explicit local-slot layout reproduces the unaligned 0xb-byte entry fields; cleanup promotes the slot to `int` (§4) |
| (text asset loader) | 0x44E20B | 216 | **matched** | local frame layout, nested `memcpy` argument evaluation, and conditional handle cleanup (§4) |
| (cell blit pair) | 0x44EE4D/0x44EF43 | 246/341 | **matched** | explicit local-slot layouts preserve the 0x280 row stride, 0x17 cell stride, and predicate-controlled blit (§4) |
| (three-handle teardown) | 0x44A02A | 150 | **matched** | three independent pointer copies and conditional `m401442(1)` results preserve the VC6 local layout (§4) |
| (indexed sentinel lookup) | 0x451477 | 149 | **matched** | 16-bit scan checks both the key argument and table-entry sentinel before returning the byte value (§4) |
| (pointer-array initializer) | 0x45324F | 154 | **matched** | temporary allocation pointer, allocation-failure cleanup, and stored-count loop bound (§4) |
| SaveTheGame | 0x458113 | 393 | 98.5% near-miss | aggregate-slot order — retry with renamed aggregate (§4); SEH + scoped obj + buf |
| CreateWindow | 0x4847C6 | 252 | **matched** | name-driven aggregate slot (WNDCLASS `x` bottom, ints a/b/c top) + string-literal class/window names (§4) |
| LoadSetupCfg | 0x485B5F | 1009 | 18% | object/buf frame off by dword (§4) |
| ResetChannelVolumes | 0x486464 | 86 | **matched** | c=-0xc is a compiler **switch-selector temp** below `this`=-8, not a named local: empty `switch (f1) {}` emits the zero-extended selector temp with no dispatch; `for(int i...)`→i=-4 (§4) |
| CleanupSamples | 0x451868 | 164 | **matched** | dead `int dummy;` + trailing `continue;` (§4/§5) |
| RNG01 | 0x46E138 | 295 | **matched** | `while(1)` const-test + unsigned-char compare (§5/§6) |
| CreateDirectPlayInterface | 0x495BC0 | 137 | **matched** | COM-style virtual `__stdcall` (§3); helpers 0x495D74/0x495DD8 matched too |
| CloseSpeechFileHandles | 0x4529FD | 290 | **matched** | 1000-byte path buffer + 0x118-byte output buffer, nested counter scopes (§4) |
| ClearGameDisplay | 0x486953 | 253 | **matched** | SEH local object frame; loop counter in nested scope (§2/§4) |
| PrepareGameDisplay | 0x486CAF | 269 | **matched** | nested temporary before SEH local object; loop counter in nested scope (§2/§4) |
| RecalculateTerrainCellShading | 0x4123C8 | 276 | 5% | esi register allocation |
| RecalculateTerrainShading | 0x4124DC | 271 | **matched** | name-driven counter slots (outer `j`, inner `i`) + `unsigned` → `jae` (§4) |
| LoadStructuredData | 0x49377E | 342 | 37.7% | buf[256] bottom / i top + frame off by 4 (sub esp 0x118); new-in-loop reproduces; retry renamed buf (§4) |
| InitializeMapFromFile | 0x4074D0 | 304 | **matched** | nothrow inference: scoped-object helper must be C++, not extern "C" (§2) |
| LoadVideo | 0x486A50 | 196 | **matched** | chkstk = buf+obj sizes; scoped obj + C++ helper (§2/§4) |
| DirectInputCreate | 0x48B9B0 | 295 | ~85% | `new` emits inline member ctors + separate ctor call; our `new T(args)` emits a single ctor call (§2) |
| ConnectFsgs | 0x4880A0 | 448 | **matched** | zero-arg Fsgs import; outer strncpy count pushed first (§4) |
| CleanupDirectStuff | 0x484BF6 | 282 | **matched** | nested-block double-temp release `if(p){T*t2;{T*t=(T*)p;t2=t;} t2?t2->rel(1):0;}`; store order g1,g2,block4,g4,g3 (§4) |
| LoadAssets | 0x449E40 | 372 | **matched** | 3x `new Obj(&g)` single-ctor-call + SEH states 0/1/2 (§2) |
| CleanupFileHandle | 0x48B6F5 | 102 | **matched** | bool normalize via `(g() > 0) != 0` (§6) |
| (SEH dtor pair) | 0x472400/0x472C50 | 96 | **matched** | virtual dtor: vfptr store first, state 1→0(**byte**)→-1, cleanup(this) + member dtor@0x4d + base dtor(this); `S:B{pad;m;cleanup();~S();}` (§2). Base dtor 0x491840 + cleanups 0x4761FD/0x436080 matched too |
| (vararg forwarder pair) | 0x455896/0x455BD7 | 110 | **matched** | `__stdcall` 14-arg free fn copies args 2..14 into `int buf[13]` (scattered source order), calls `inner(a1, 0x403e/0x403c, buf, 0x34)`; ret 0x38 (§1) |
| (/O1 const-materialization) | 0x49EF4B/0x49EF67/0x49EF83 | 24-28 | **CRT** | libcmt `_ValidateRead`/`_ValidateWrite`/`_ValidateExecute` (byte-identical); not game code. CRT's C2 uses `push 1; pop reg` for const 1, our 9044 C2 uses `xor+inc`; fixed `crt_tag.py` multi-`.text` COMDAT indexing (§8) |
| (vtable obj-as-arg group) | 0x49687C/0x49698A/0x48EFBD | 44-133 | **matched** | true `virtual __stdcall` member (NOT a C-style free fn-ptr): obj loaded twice (vtbl base + this arg), explicit args pushed right-to-left, vtbl deref, `push this`, `call [vt+off]` (§3) |
| (param-reload CSE) | 0x43ABF0 | 33 | 51.5% near-miss | target reuses `a` in eax for `a->f0`/`a->f4`; our C1XX reloads `a` from [ebp+8] per access (+3 bytes) (§4) |
| (field OR pair) | 0x49455F/0x49461C | 68 | **matched** | constant-first register-OR `mov ecx,K; or eax,ecx`; matched via VC6 inline `__asm` (§6) |
| (bool-temp trio) | 0x41EF60/0x415F00/0x415DD0 | 57-61 | **matched** | return type `int` (not `bool`): this=-4/temp=-8 natural; `f6==0\|\|f6==2`, `f0>0x7f&&f0<0x8a`, `h()&&f7==0xffff` (§4/§6) |
| (word-array RMW) | 0x47E9E4 | 60 | **matched** | `unsigned short arr[10]` at offset 1 (after `char c0`); `arr[a-5]+=b` gives `[this+eax*2-9]` (§4) |
| GameLoop | 0x46509F | 1727 | structure recovered | switch state-machine, see below |
| LoadMission | 0x41ACAF | 6974 | not started | very large |

### GameLoop (0x46509F) recovered structure
`this` at `[ebp-0x408]`; `sub esp,0x41c; push esi`. Timing via GetTickCount import -> `[ebp-0x3fc]`.
`f4b6 = tick - f4ba`; local `dt1 = tick - f4be` (`[ebp-4]`); `dt2 = tick - f4c2` (`[ebp-0xc]`).
If `state(f373) != nextstate(f377)` call a member, else `switch(state)`:
byte-table 0x465782 + jump-table 0x46575e, switch var = `state-8`, range 0..0x14.
Cases (state -> body EA): 8->0x4656B9, 16->0x4652F2, 19->0x465431, 22->0x46517D,
24->0x4654D6, 25->0x46569C, 27->0x465672, 28->0x4656A9, default->0x4656DE.
Case 24 has a nested char-translation switch (byte-table 0x4657b7, jump-table 0x465797,
var = `c+0x3c`, range 0..0xb8): maps 0x7c->0xfc, 0xf6->0xf6, 0xf8->0xfc, 0xc4->0xc4,
0xdc->0xd6, 0xd6->0xe4, 0xdf->0xdf; uses `esi` for the loop counter.
Post-switch: `if (state>=0x17 && f441) { ... if (f49a) ... }`.
Object fields: f373 state, f377 nextstate, f388, f3bc(byte), f3bd, f3c1/f441/f446/f47a/f49a/f49e/f4f6 (sub-object ptrs), f4b6/f4ba/f4be/f4c2 (timing).
Local map (ebp-relative): dt1=-4, p=-8, dt2=-0xc, i=-0xe, buf=-0x3f8 (1000 bytes), tick=-0x3fc,
this=-0x408; case temps at -0x400,-0x404,-0x40c,-0x410,-0x414,-0x418,-0x41c. Frame `sub esp,0x41c; push esi`.
NOTE: local declaration order is dt1,p,dt2,i (p sits between dt1 and dt2) — VC6 allocates by
declaration order, so `char* p` must be declared at function scope between dt1 and dt2.
Reconstructing byte-exact requires identifying each member call's owner/args/return AND matching
this exact local order — a large per-call effort. Draft reached ~14% (frame/local-order mismatch).

Very large, not yet attempted: LoadMission 0x41ACAF (6974), MultiplayerCommands 0x460788 (6261),
InitialLoad 0x45665B (3816), ReadAssetsAndSetupStuff 0x45F660 (2831),
LoadMissionAndPrepareUI 0x484D10 (2679), GameLoop 0x46509F (1727), InitDirectDraw 0x48E470 (1626),
LoadAviFile 0x454EB7 (1554), CanPlaceMapObject 0x41437B (1295), CreateUnitFormation 0x41C975 (1184),
LoadSavedGame 0x45829C (1153), SomeThread 0x459656 (1148), LoadSpeechFile 0x451CFE (1087),
ParseStuff 0x43EC6D (1065).

- **Switch case 0 with body (no other cases)**: `switch (u8) { case 0: BODY; break; }` emits `mov u8` into a byte temp, then `cmp byte ptr [ebp-N],0; je BODY; jmp END; BODY: ...; END:` (`0x41DF33`). This is distinct from `case 0: break; default: BODY;`, which emits the extra `jmp END` stub after the `je` (`0x48636B`).
- **Negated-OR early return**: `if (!a || !b || !c) return 0; return 1;` on int-returning helpers emits first/second `test eax,eax; je FALSE`, third `test eax,eax; jne TRUE`, then `FALSE: xor eax,eax; jmp END; TRUE: mov eax,1; END:` (`0x48FCC8`). The positive `if (a && b && c) return 1; return 0;` emits the opposite branch/return order, and `return a && b;` materializes an int temp.
- **Inline call-result member access**: `obj->m(&local, m(u8)->field)` must nest the call directly in the argument; storing `m(u8)` into a local pointer first adds a frame slot, an extra load/store, and changes register selection (`0x4928D8`).

- **Virtual method with `__stdcall` convention**: declaring `virtual int __stdcall m(int, int)` makes a call like `f4->m(f8, 0)` emit `push 0; push f8;` then load `f4` into `edx` and `ecx`, load `mov edx,[edx]`, `push ecx` (the receiver as hidden stack arg), and `call [edx+0x7c]` with no `add esp` (`0x496298`). A default thiscall method emits the extra receiver reload/move sequence instead.
- **Negated loop condition + combined failure condition**: `while (!(chk((unsigned char)*p) & 0xff)) { if (*p++ == 0 || p > (char*)(f8 + fc)) return 0; } f0 = p; return p;` produces the target `jne FOUND` layout with a single shared `FAIL: xor eax,eax; jmp END` block after the `jbe` loop stub (`0x45DF9E`). Splitting the two failure checks into separate `if (...) return 0;` statements produces two separate fail blocks; `while (1)` adds a literal `mov edx,1; test edx,edx; je`.
- **Float cast temporary slot order**: `return (int)((double)(call1 + call2) / d)` keeps `this` at `[ebp-4]` and spills the sum temporary at `[ebp-8]` (`0x411F40`). Declaring an explicit local `int s = call1 + call2;` reverses the slots (`this` at `-8`, `s` at `-4`).

- **Unsigned-short decrement width**: `v--` / `v -= 1` on an `unsigned short` local stays 16-bit (`mov cx,[ebp-N]; sub cx,1; mov [ebp-N],cx`), while `v = v - 1` promotes to int (`mov ecx,[ebp-N]; and ecx,0xffff; sub ecx,1`) (`0x423739`). By contrast `v + 1` used as an int argument promotes with `and eax,0xffff; add eax,1` (`0x4236CF`).
- **Free functions**: a plain C++ function named `f<EA>` mangles to `?f<EA>@@...` and is picked up by `_manual_map.py`; default cdecl gives `ret` with no immediate (caller cleans), matching targets like `0x45CC43`.
- **Naked checksum**: `lodsb; mul ecx; add ebx,eax; loop` with `ecx` as both multiplier and counter, accumulating into a global, is reproduced with a `__declspec(naked)` member and a multi-line `__asm` block (`0x4466A3`); single-line `__asm { ...; ... }` with a label can break parsing.

- **Positive-if with else-return layout**: `if (ReadFile(...)) n++; else return 0;` emits `test eax,eax; je ELSE; <then>; jmp AFTER; ELSE: xor eax,eax; jmp END; AFTER: ...`, whereas `if (!ReadFile(...)) return 0; n++;` emits the inverted `jne AFTER` layout (`0x48B84E`).
- **4-byte local slot order**: among outer-scope 4-byte locals, the first declared gets the higher slot (`-8`) and later ones get lower slots (`-0xc`), with `this` at `-0x10` below them; `char` locals sit at `-1` (`0x48B84E`). Declare `read` before `n` to get `read=-8`, `n=-0xc`.
- **Unsigned compare in ReadFile loop**: declaring the counter `unsigned int n` makes `n < count - 1` use unsigned `jae`; using `int n` would compare signed.
- **Struct assignment for `rep movsd`**: a 0x13c-byte struct assignment to `f24 + a*0x13c` emits `mov ecx,0x4f; rep movsd` inline (`0x474E36`); an ordinary `memcpy` helper call would not.
- **ICF-folded calls with different arity**: when two different call sites target the same address with different arg counts, declare two separate methods (one with args, one with none); `match.py` normalizes each call rel32 independently (`0x43AC20`).
- **`return -1`**: VC6 /Od emits `or eax,0xffffffff` rather than `mov eax,-1` (`0x41F0ED`).

- **Block-scope local slot order**: outer-scope locals occupy higher slots (closer to ebp) than locals declared in an inner `{ }` block. At same scope, VC6 /Od may place a 4-byte pointer at `-4` and an `unsigned char` at `-5` regardless of declaration order; wrapping the pointer in an inner block produces the target layout `pointer=-8`, `char=-1` (`0x45A596`) and `pointer=-0x14`, `16-byte local=-0x10` (`0x412743`).
- **Empty class size**: a struct with only member function declarations has size 1 even under `/Zp1`; add padding to make a 16-byte stack local (`Local412743`).
- **`unsigned char` vs `char` params**: declaring function params `unsigned char` and calling a callee with `char` params emits `mov al/cl/dl` byte loads, while calling a callee with `int` params emits `mov eax,[ebp+x]; and eax,0xff; push eax`; formal param types in the declarations drive which sequence is emitted (`0x458CFA`).
- **Ternary expression-statement temp below `this`**: `V* q = (V*)ptr; V* p = q; p ? p->vf(1) : 0;` gives `q=-8`, `p=-4`, ternary result temp `-0x10`, with `this` between them at `-0xc`; the preceding virtual call affects register assignment, and inline chained calls avoid extra local-pointer slots (`0x48F6F5`).
- **Right-to-left arg evaluation around nested calls**: `cdecl(buf, this->m(0x3a), arg)` pushes `arg` first, then evaluates/calls `m` (its own arg push after), pushes result, then pushes `buf`; target keeps `buf` at `-0xbb8` and `this` at `-0xbbc` (`0x46BC4D`).
- **Void early-return with `||`**: `if (arg == 0 || *arg == 0) return;` emits `cmp arg,0; je STUB; ...; test ecx,ecx; jne BODY; STUB: jmp END; BODY: ...`, unlike the positive `if (arg && *arg) { ... }` form which branches directly `je END` twice (`0x4957B3`).
- **Switch range compaction on `unsigned char` field**: `switch (f1) { case 3: case 4: case 5: case 14: ... }` emits a byte selector temp below `this` (`this=-4`, temp at `[ebp-8]`) and direct `cmp byte ptr [ebp-8],3; jb`, `cmp byte ptr [ebp-8],5; jbe`, `cmp byte ptr [ebp-8],0xe; je`; a named `unsigned char x = f1;` instead packs at `[ebp-1]` with dword `and 0xff` loads and signed `jl/jle` compares (`0x47D5A9`).
- **Name-driven aggregate/scalar slot order + buffer sizing**: local ordering follows identifier-table name order, so renaming the scalar from `s` to `p` (which sorts before `buf`) moves the scalar above the char buffer. With `unsigned short p; char buf[0xc8];` target layout is `this=-0xd4`, `buf=-0xd0` (frame `d4`), `p` word at `-2`; `s`/`buf[0xcc]` instead gives `this=-0xd8`, `buf=-0xd0`, `s=-0xd2` with a 4-byte top gap (`0x44681B`).
- **Constant-first `& ~K` / `| K` on ushort**: `f15 = f15 & ~4` compiles to 8-bit `and al,0xfb`, while target emits `mov edx,4; not edx; ... and ecx,edx`; likewise `f15 = f15 | 4` targets `mov eax,4; ... or edx,eax`. Match with VC6 inline `__asm`; the condition `((f15 & 4) == 0) != arg` gives the bool normalize `and ecx,4; neg ecx; sbb ecx,ecx; inc ecx` and `cmp ecx,[ebp+8]` operand order (`0x490798`).
- **Switch block order vs dispatch order**: VC6 /Od emits dispatch comparisons sorted ascending by case value, but lays out case bodies in source order after the dispatch/default jump. For `switch (f3f0) { case 7: ...; case 8: ...; case 4: ... }`, checks are `cmp 4; je`, `cmp 7; je`, `cmp 8; je` while the blocks appear 7, 8, 4 (`0x488604`).
- **Naked `loop` map-clear loops**: stride-0x17 cell zeroing at `f0+0xb` (word) / `f0+0xe` (byte) with `f8*fc` count emits `push ebx/edi; mov ebx,[ebp-8]; xor eax,eax; mov edi,[ebp-0xc]; mov ecx,[ebp-4]; mov [edi],ax/al; add edi,ebx; loop`; reproduced with `__declspec(naked)` `__asm` including the compiler prologue (`0x412E21`, `0x41312F`).
- **`continue` vs `&&` in a for-loop**: `if (p->f0 != 0x11) continue; if (p->m403143()) p->m4019ba(a);` emits `cmp f0,0x11; je BODY; jmp INC; BODY: ...` (the `je` skips over a back-edge `jmp`), adding 2 bytes compared with `if (p->f0 == 0x11 && p->m403143()) ...`, which emits a single `jne INC` (`0x411571`).
- **Name-driven short-local slot**: with an `unsigned short` loop variable and a pointer local, renaming the pointer from `p` to `z` moves the pointer below the counter; target layout is `this=-0xc`, pointer=`-8`, `i` word=`-2` (slot `-4` left unused), matching `char* z = ...; for (unsigned short i = a; i < b; i++, z++)` (`0x48D381`).
- **Global function-pointer call**: `extern "C" int (*g5661e4)(void*);` emits `call dword ptr [g5661e4]` with a relocation at the operand, matching targets like `0x47CED4`.
- **Byte local below top word local**: in a function with `unsigned short i` and an `unsigned char` local, naming the byte local `c` puts it at `[ebp-1]` above the counter; renaming it to `z` yields target layout `i=-2`, byte local=`-3`, `this=-8` (`0x40CE8C`).
- **Callee formal width forces zero-extension**: passing `unsigned short *arg` to a callee declared `void m(unsigned short)` emits `mov dx,[ecx]; push edx`, while declaring `void m(int)` emits the target `xor edx,edx; mov dx,[ecx]; push edx` (2 extra bytes, `0x40F926`).
- **`continue` vs wrapped body inside for-loop**: `if (arr[i] == 0xff) continue; BODY` emits `jne +2; jmp INC; BODY; jmp INC` (+2 bytes), whereas `if (arr[i] != 0xff) { BODY; }` emits the target `je SKIP; BODY; SKIP: jmp INC` with a shared back-edge (`0x44E0B9`). The opposite requirement at `0x411571` shows the layout depends on which branch is `continue`.
- **Right-to-left arg evaluation with nested call (2)**: `ext499c40(buf, ext40145b(0xca), 0x77)` pushes outer arg3 `0x77` first, then evaluates the nested call (`push 0xca; call; add esp,4`), pushes the result as outer arg2, then pushes the buffer as arg1 before the outer call and `add esp,0xc` (`0x440CFE`).
- **Compiler temp below `this` for post-increment lvalue**: `arr[p->m402446() & 0xff]++` emits the lvalue address into a compiler temp below `this` (`r=-4`, `p=-8`, `v=-0xa`, `this=-0x10`, temp=`-0x14`); introducing an explicit `unsigned short* q = ...; (*q)++;` instead makes it a named local above `this` and breaks the slot layout (`0x42652A`).
- **Hoisted loop-counter declaration flips local slots**: in `0x431211`, declaring the counter inside the `for` init after the pointer put the counter at `-8` and the pointer at `-0xc`; declaring `unsigned int q;` before the pointer and using `for (q = 0; ...)` put the pointer at `-8` and the counter at `-0xc` (target also has `ushort p=-2`, `int r=-0x10`, `this=-0x14`).
- **If/else returns share the epilogue**: `if (f0 & 1) { for (...) if (...) return 1; return 0; } else { return 1; }` emits `test; je ELSE; <loop>; return1; return0; ELSE: mov al,1` falling into the epilogue; an early `if (!(f0 & 1)) return 1;` inverts the branch and loses the shared epilogue (`0x48F461`).
- **Explicit `(bool)` cast on an int field**: `if ((bool)sub.f4)` emits `cmp dword [eax+0x24],0; setne cl; and ecx,0xff; test ecx,ecx; je`; plain `if (sub.f4)` / `if (sub.f4 != 0)` emits direct `cmp; je`, and `if (!!sub.f4)` is simplified to direct `cmp; je` (`0x4964BC`). Likewise, a helper must return `unsigned char` (not `char`) to get caller-side `and eax,0xff; test` instead of `movsx eax,al`.
- **Short-circuit `||` with assignment in the right operand shares the fail block**: `int d2; if (f(d1) > 1 || f(d2 = b - f1) > 1) return 0;` emits `jg FAIL; <d2 assignment>; call; cmp; jle OK; FAIL: xor eax,eax; jmp END; OK: ...`, computing `d2` only after the first check fails; two separate `if (...) return 0;` statements emit separate inline return blocks (`0x407129`).
- **Void early return with pointer null check**: `if (f6 == 0) return;` emits `cmp [f6],0; jne BODY; jmp END; BODY: ...` (out-of-line fall-through body) when the function has no value return (`0x45E7DF`).
- **Hoist inner loop counter for target slot order**: when nested `for` loops of the same type need inner counter at `-4` and outer counter at `-6`, declare the inner counter at function scope (`unsigned short i; for (j = ...) for (i = 0; ...)`) rather than in the inner `for` init; the outer `for`-scope variable lands in the lower slot (`0x40ED40`).
- **Unused trailing parameter still sets `ret N`**: a target with `ret 0x10` but only three visible stack args has a fourth unused parameter; declare `void f(int, void*, int, int)` to match the cleanup immediate (`0x46D405`).
- **Hoist block-scope pointer locals to function scope**: pointers assigned inside an `if` block but declared at function scope occupy higher slots than a later function-scope pointer; declaring them inside the block pushes them below it (`0x4532E9`).
- **`unsigned char` local `f = f | K` zero-extends via dword load**: `unsigned char f; f = f | 1;` emits `mov edx,[ebp-1]; and edx,0xff; or edx,1; mov [ebp-1],dl`, while `char f` emits `movsx edx,byte [ebp-1]` (`0x48D96F`).
- **Merged fail-block polarity for `&&`/`||` returns**: `if (f3 != a && !g.m(a, f3)) return 1; return 0;` emits `je FAIL; <call>; test; jne FAIL; mov eax,1; jmp END; FAIL: xor eax,eax; END`, whereas `if (f3 == a || g.m(a, f3)) return 0; return 1;` inverts the second branch and places the fail block inline (`0x421C56`).
- **Float expression `-(d * d / 2.5)` as int arg**: emits `imul; mov temp; fild temp; fdiv qword [2.5]; fchs; call ftol; push eax`; the int product is a compiler temp below `this`, and the double constant is a relocatable pool entry (`0x497D06`). A virtual `__stdcall` method at vtable `+0x3c` needs 15 dummy virtuals before it; modifying an `unsigned char` parameter (`a = 1`) writes `mov byte [ebp+8],1`.
- **`__stdcall` free function cleanup**: a free function with `ret 0x10` and four stack args is `__stdcall`, not cdecl; declare `int __stdcall f496FA9(...)` to emit the callee-cleaned return (`0x496FA9`).
- **Initialization order follows declaration order, slot order follows names**: when two locals need specific slots AND a specific init sequence, choose names for the slots but order the declarations for the init sequence; swapping `E45AB85* q = g; int p = 1 << g2;` puts the pointer init first while keeping mask at `-4`, pointer at `-8` (`0x45AB85`).
- **`while (A == 0 && B > 0)` vs `for(;;)` + `break`**: the while form emits direct `jne END` / `jbe END` exits and a single back-edge; `for(;;) { if (A) break; if (B <= 0) break; ... }` adds out-of-line break trampolines (`je +2; jmp END`) (`0x41F158`).
- **Naked jump-table switch**: reproduce a switch whose target uses an inline jump table with a `__declspec(naked)` body: `cmp n,5; ja def; jmp dword ptr [eax*4 + g<tableEA>]` referencing an `extern "C"` table symbol (DIR32 reloc normalized), lay out case bodies in target memory order, and call dummy `extern "C"` symbols after `push arg; mov ecx,this` to emit the thiscall-shaped `call rel32` without needing the real member symbols (`0x48998A`).
- **Nested naked `loop` blit**: an outer/inner `loop` pair with `ebx` saving the outer count, `esi` as the row source pointer reset each inner iteration, and `edi` advancing by a stride between rows is reproduced verbatim in a naked `__asm` block including the `push ebx/esi/edi` prologue (`0x48D2FA`).
- **Sparse switch with byte lookup table + jump table**: VC6 compiles a sparse `switch` on a byte field into `mov cl,[field]; cmp n,max; ja def; mov al/cl,[n+byteTable]; jmp [reg*4+jumpTable]`. Reproduce naked with two `extern "C"` table symbols; note the byte-table load may target `cl` (not `al`) and the conditional branch after a case call targets the `jmp end` trampoline label, not `end` itself (`0x420BEC`, `0x40ABEE`).
- **Unsigned loop bound compare**: `if (n < 2) return 0;` with `unsigned int n` emits `cmp n,2; jae continue`, while `int n` emits `jge` (`0x496F29`).
- **Hoist traversal pointer to function scope for slot order**: a linked-list traversal pointer declared inside an `else` block lands below the node pointer; declaring it at function scope (with the node) lets name-order put it at the higher slot (`p=-4`, `n=-8`) matching the target (`0x492A4C`).
- **Reuse existing stream helper types**: `S48B7C1`/`S48B7EA` (WriteFile/ReadFile wrappers) are already defined with method `f(void*, unsigned)`; call `a->f(buf, n)` rather than redefining the struct (`0x412923`, `0x4129BA`, `0x48CD51`).
- **Inner-block pointer local for slot order**: with a function-scope `unsigned char c` and a pointer declared inside an inner block, VC6 puts the pointer at `[ebp-8]` and the char at `[ebp-1]`; declaring both at function scope instead yields pointer at `[ebp-4]` and char at `[ebp-5]` (`0x422A9E`).
- **Local slot order with inner block**: `P2* p2; { P1* p1 = f(); p2 = g(); ... }` puts `p1` at `[ebp-8]` and `p2` at `[ebp-4]`, matching `0x42BD56` (inner-scoped first-assigned pointer gets the lower slot).
- **C1XX /Od register permutation near-miss**: target `0x491613` reuses `eax` across `fn(&f10, f0, f4)` member args and uses `ecx/edx/eax` for clamp compares; all source variants emitted reloads and `edx/eax/ecx`, so it was matched with a `__declspec(naked)` `__asm` body (same base-reuse pattern as unresolved `0x43ABF0`).
- **Local slot order is identifier-bucket order**: VC6 /Od lays out locals in compiler symbol-table bucket order, not declaration order; for single-character names the buckets are `char & 0x0f` with ties in reverse declaration order (so `a`/`q`, `b`/`r`, etc. share a bucket). Renaming locals to single letters with ascending buckets (`a,b,c,...`) forces linear top-down slots (`0x4906B1`, `0x49086A`).
- **Multiplication operand order**: for `b.f4 * p->f4` VC6 loads `rect.f4` into `edx` and emits `imul edx,eax`; the reversed `p->f4 * b.f4` folds the memory operand into `imul eax,[ebp-...]`, so keep the member operand first when matching (`0x49086A`).
- **Inline `__asm` loop inside an `/Od` C function**: the C prelude compiles normally (spilling `this` to `[ebp-4]`) while an explicit `__asm` block using `esi/edx/ebx/ecx` makes VC6 emit the `push ecx; push ebx; push esi` prologue, keep the loop values in registers across the back-edge, and encode the target `loop` instruction verbatim; matching `0x413173` required no naked function wrapper.
- **Statement after `if` shares the skip branch**: in `0x4066C7` the target `je` skips only the `strncpy` block and falls into an unconditional post-`if` `f0 += n;` (even though it is a no-op when `n == 0`); placing `f0 += n` inside the `if` makes the branch jump to the epilogue. Also `f0 += n;` produces the target result register in `ecx`, whereas `f0 = n + f0;` emits `add edx,ecx`/stores through a different register.
- **Condition operand order affects later register allocation**: for `0x406851`, `if (f0 + v >= 0x1f4)` folded `v` into `add eax,[ebp-4]`, while `if (v + f0 >= 0x1f4)` loads `v` into `ecx`, adds `ecx,eax`, and cascades the target register choices through the clamp, `strncpy` args, and `f0` update.
- **Loop increment block layout**: `*p++ = *s++` emits the post-increments inside the body (and in the wrong register order); moving them to a comma `for` clause, `for (a = 0; a < f0; a++, s++, p++) *p = *s;`, emits all three increments in the shared increment block before the condition, matching `0x48CEA9`. The outer loop likewise needs `for (b = 0; b < f2; b++, s += c)` so `b++` precedes `s += c` in the outer increment block. Target stack slots for that function (`p=-4, a=-6, b=-8, c=-0xa`) come from choosing single-letter names by identifier-bucket order, with p the pointer local, a/b counters, c the skip word.
- **`unsigned short` `0xffff` return**: `return 0xffff;` from an `unsigned short` function compiles to `or ax,0xffff` (preserving the upper bits of `eax`) rather than `mov ax,0xffff` (`0x48FE4E`); arithmetic on `unsigned short` parameters/fields zero-extends via dword load + `and reg,0xffff`.
- **Same `*arg` call needs per-callee formal widths**: in `0x42C3F6`, `m401023(*arg)` declared with an `unsigned short` formal emits `mov eax,[arg]; mov cx,[eax]; push ecx` (no zero-extension), while `m401a55(*arg)` declared with an `int` formal emits `mov eax,[arg]; xor ecx,ecx; mov cx,[eax]; push ecx`; declaring the second callee as `unsigned short` loses the `xor ecx,ecx` and shifts the epilogue. Likewise mixed byte/int formals in one call (`0x421B85`) emit `mov al,[field]; push eax` for the byte formal but `xor reg,reg; mov regb,[field]; push reg` for each int formal.
- **`switch` on a byte field materializes a compiler switch temp**: `switch (f2e)` on an `unsigned char` field emits a single hidden temp slot (`mov [ebp-8],al; cmp byte [ebp-8],1; je CASE; jmp DEFAULT; ...`), whereas hoisting `unsigned char c = f2e; switch (c);` produces two byte locals/copies and changes slot layout (`0x436B5C`). The small switch dispatch itself is laid out as `je CASE1; jmp DEFAULT; CASE1: ... jmp END; DEFAULT: ... END:`, which is also what an explicit local-switch form produces.
- **`switch` with only `case 0:` + `default:`**: `switch (f1) { case 0: break; default: body; }` on an `unsigned char` field produces the same compiler temp below `this` and the three-branch layout `mov cl,[eax+1]; mov [ebp-temp],cl; cmp byte [ebp-temp],0; je CASE0; jmp DEFAULT; CASE0: jmp END; DEFAULT: body; END:` (`0x4864BA`). The temp is below `this` so an unused `char pad[0x190]` local plus this at `-0x194` still fits the target frame `0x198` when the switch temp takes `-0x198`; using `if (f1)` instead avoids the temp and compares via `test reg,reg`, breaking both the frame size and branch layout.
- **`unsigned char` local to `unsigned short` formal**: passing a `unsigned char` local (`[ebp-5]`) to a callee parameter declared `unsigned short` emits 16-bit zero-extension `movzx ax, byte ptr [ebp-5]; push eax` (`0x40A20C`), whereas a callee formal declared `unsigned char` emits `mov al,[ebp-5]; push eax`. Keep per-parameter widths when one call mixes width conversions.
- **Block-scope pointer vs aggregate slot order**: a pointer declared inside an `if` block lands BELOW an outer-scope 16-byte aggregate (`p=-0x14`, `r=-0x10`), while hoisting `char* p;` to function scope lets name-bucket order put it above the aggregate (`p=-4`, `r=-0x14`, matching `0x4365AD`); the struct-return sret temp stays below named locals (`-0x24`) and `this` below that (`-0x28`).
- **Nested chained call pushes the inner argument first**: `g->m40337d(a1)->m402d88(a3)` emits `push a3; push a1; mov ecx,[g]; call m40337d; mov ecx,eax; call m402d88` — the outer thiscall's `ret 4` pops only `a1`, leaving `a3` on the stack as the inner call's argument (no `add esp` anywhere) (`0x41DD01`). Do not store the outer result in a named local; that adds a slot/store. Local names still follow bucket order regardless of declaration/init order (`q` from `m40337d` at `-8`, `p` from `m401ee7` at `-4`, `ushort v` word at `-0xa`, `this` at `-0x10`).
- **Inner-block pointer + function-scope byte (reconfirmed)**: `unsigned char c; { P* p = ...; ... }` gives `p=-8`, `c=-1`, `this=-0xc`; declaring both at function scope gives `p=-4`, `c=-5` (`0x4219D9`, same pattern as `0x422A9E`).
- **Byte-field arithmetic promotes to int**: `r->f29 = q->f592 - 0x14;` (both `unsigned char` fields) emits `xor ecx,ecx; mov cl,[...]; sub ecx,0x14; mov [...],cl` (32-bit subtract), while a plain byte copy `r->f28 = q->f593;` stays 8-bit (`mov dl,[...]; mov [...],dl`) (`0x42734F`).
- **Addition operand order picks the accumulator register**: `f14 + f18 * r->f4 + r->f6` evaluates the product first (`imul eax,ecx`), then loads the simple member into a fresh register and accumulates into it (`mov edx,[f14]; add edx,eax; add edx,[r+6]`); writing `f18 * r->f4 + f14 + r->f6` instead accumulates into the product register (`add eax,[f14]; add eax,[r+6]`) (`0x44E9B7`). Put the plain member FIRST when the target loads it into its own register after the multiply.
- **`unsigned int` callee return forces unsigned compare + esi spill**: `if (f0 + f4 > g4d34d0->m402d7e() - 1)` with the method declared `unsigned int` emits `jbe` (unsigned) and keeps the `f0 + f4` sum in `esi` across the call (`push esi` prologue, `xor edx,edx; mov dx,[f0]; mov esi,edx; add esi,[f4]`); the clamp `f4 = m402d7e() - 1 - f0` re-zero-extends `f0` (`0x416257`).
- **`__stdcall` virtual call pushes hidden `this`**: `virtual int __stdcall m(B*, int, void*, void*, int)` called as `f4->m(&buf, 0, fn, this, p2)` emits the explicit args right-to-left, then reloads the object into `ecx` and pushes it as the hidden `this` before `call [edx+0x34]`, with no `add esp` (callee cleans 0x18 bytes); `__cdecl` emits `add esp,0x18`, and adding the object as an explicit sixth arg reloads it three times (`0x4962F3`).
- **Passing a function address needs a symbol reference**: `(void*)0x496fa9` emits a raw immediate the matcher will not normalize; `(void*)ext496fa9` with an undefined `extern "C" void ext496fa9();` emits a relocation and matches (`0x4962F3`).
- **`unsigned short / 2` after promotion**: `f2e -= f2a / 2;` with `unsigned short f2a` emits zero-extension to `ecx`, then signed division by 2 via `mov eax,ecx; cdq; sub eax,edx; sar eax,1` (`0x450C1E`).
- **`continue` vs nested positive `if` in a for-loop (byte-table scans)**: `if (arr[i] == 0xff) continue; if (cond) return ...;` emits `jne +2; jmp INC` stubs (+4 bytes total), while `if (arr[i] != 0xff) { if (cond) return ...; }` emits direct `je SKIP`/`jle SKIP` to the shared `jmp INC` body end, matching `0x40ADBA` and `0x40C166`.
- **Dword-local alignment below a word local**: slot allocation aligns 4-byte locals/`this` downward to 4-byte boundaries, leaving a 2-byte gap after a `ushort` slot. With pointer `p` and counter `i`: `p=-4`, `i=-6`, `this=-0xc`; with counter `a` (bucket 1) and pointer `z` (bucket 10) (order counter-first): `i=-2`, pointer `-8`, `this=-0xc`. Choose single-letter names so bucket order matches the target top-down ordering (`0x40ADBA`, `0x40C166`).
- **`unsigned short` comparison result**: `return m403021() > 0;` (callee returns `unsigned short`) emits `and eax,0xffff; xor edx,edx; test eax,eax; setg dl; mov eax,edx` (`0x40C36C`).
- **`char` return / `return -1`**: a `char`-returning function emits `or al,0xff` for `return -1;`, and `return p->byteField[i];` loads only `al` without extension (`0x40ADBA`, `0x40C166`), unlike `int`/`unsigned short` returns.
- **Cast-to-ushort arg passed to an `int` formal**: `m((unsigned short)p1, p)` with `p1` an `int` param and `m` declared `m(int, void*)` emits `mov edx,[ebp+8]; and edx,0xffff; push edx`; declaring `m`'s formal `unsigned short` instead emits the 5-bytes-shorter `mov dx,[ebp+8]; push edx` (`0x475597`).
- **`unsigned short` bitwise/shift ops stay 16-bit except promotions**: on a ushort field/local, `fA <<= 1`/`fA >>= 1` and `a >>= 1` emit `mov dx,word [..]; shl/shr dx,1`, `fA |= 1` zero-extends then `or edx,1`, while `a |= 0x8000` uses `and eax,0xffff; or ah,0x80`; comparisons like `fB0--`/`fAE++` use 16-bit `sub/add ax,1` (`0x41F4FE`, `0x4245B7`). For a ushort local `a` plus explicit `int b, c` temporaries, buckets `a`(1), `b`(2), `c`(3) give `a=-2`, `b=-8`, `c=-0xc`, `this=-0x10`.
- **Subobject arrays via cast**: `((B*)((char*)this + base + i * 0x1c))->m()` for two loops over 0x14 and 0xa iterations reusing one function-scope `unsigned short i` emits `imul edx,edx,0x1c; lea ecx,[eax+edx+base]; call`, with `i=-2`, `this=-8`, frame 8 (`0x48F621`).
- **Nested call as a thiscall argument**: `g->m(ext40145b(p2), p3, p4, p5)` pushes outer args right-to-left (`p5`, `p4`, `p3` as byte loads when formals are `unsigned char`), then evaluates the inner cdecl call in place (`push p2; call; add esp,4; push eax`), loads the object into `ecx`, and calls the thiscall method with no trailing cleanup (`0x458A55`). A global object pointer loaded via `mov ecx,[0x564990]` works the same as a member.
- **Early `return` in a void body**: `if (f28 >= 5) return;` emits `cmp ecx,5; jl BODY; jmp END`, whereas wrapping the rest in `if (f28 < 5) { ... }` usually emits a single `jge END` (`0x4970D0`).
- **`char` byte mask into allocated string copy**: `f0[f28][i] = p2[i] & 0x7f;` with `const char* p2` emits `movsx eax,byte [edx+ecx]; and eax,0x7f; mov [...],al`; comparing a `ushort` loop index against an `unsigned int` length helper gives unsigned `jae` (`0x4970D0`).
- **Member-point returning subobject chain**: `m402c34(p1)->m402d9c();` emits the inner thiscall, `mov ecx,eax`, then the outer thiscall; `if (p->f66a[i] == p1) { f16[i]++; break; }` emits `jne INC; add al,1; ...; jmp END; INC: jmp loop-inc` (`0x40B3EA`).
- **Table-index scale division**: `f1a = f0 + f2e * 0xb0 / g4d34d0->m402d7e();` spills product in `esi` before the call, then emits `xor edx,edx; div ecx` (unsigned because the helper returns `unsigned int`); `... + 1` folds into `lea edx,[ecx+eax+1]` (`0x450B14`). A trailing thiscall `g->m40207c(f2e + f2a / 2, f32 + f2c / 2)` evaluates args right-to-left and divides zero-extended `unsigned short` fields by 2 with signed `cdq/sub/sar`.
- **Unsigned `> 0` early-out guard**: `if (p->f9 > 0)` on an `unsigned int` emits `cmp dword [p+9],0; jbe ELSE`; nested `if (p->fd) { ... } else { p->f9 = 0; }` puts the success block inline and the fail block out-of-line, with `if (f0 != 0)` on an `unsigned short` emitting `mov dx,[this]; test edx,edx; je` (`0x4067B3`, `0x40660E`). The latter is the same function shape at struct offset `0x232a` / data `+0x232c` plus a trailing `f232a = 0`.
- **Multiple `return 0` guards into nested positive `if`s**: rewriting `if (c) return 0; ... return 1;` as `if (!c) { ... return 1; } return 0;` makes VC6 share one out-of-line `xor eax,eax; ... jmp END` epilogue (`je RET0` on each guard). `unsigned short` helper results compared to `0xffff` emit `and eax,0xffff; cmp eax,0xffff`; `((G42E4C7*)&g562628)->m402a4f(0x45, f2, f3)` loads the absolute global address directly into `ecx` (`0x40CCA6`).
- **Fixed-stride scan loop slot order**: `P* p = (P*)((char*)this + 0x15e61); for (int i = 0; i < 0x32; i++, p++)` (struct size `0x79`) with `if (p->f78 && p->f74 == a6) { ...; break; }`; the compiler gave `p` (bucket 0) slot `-4` and `i` (bucket 9) slot `-8`, so renaming the pointer local to `z` (bucket 10) reproduced the target `p=-8`, `i=-4` (`0x48A06F`). Bracket the loop with `m402c43(2)` / `m402009(2)`; the sibling `0x489EA8` renames the same loop and calls an indirect global function pointer `call dword ptr [0x568ab0]` modeled as `extern "C" void (*ext568ab0)(void*, void*, int);`, plus `m4018f7((char*)this + 0x4976a)`.
- **Split compound assignment changes division signedness**: `dx *= g4d34d0->m402d7e(); dx /= 0xb0;` emits `imul` back to the local then a separate `cdq; idiv` (signed), whereas `dx = dx * m402d7e() / 0xb0` promotes to unsigned and would use `xor edx,edx; div` (`0x450CF0`). Bounds guard is a flat chain `x >= f0 && y >= f4 && x < f0 + 0xb0 && y < f4 + 0xb0`.
- **Negated OR chain for repeated precondition**: `if (!c1 || !c2 || !c3 || !c4 || !c5) return 0; return c6;` emits `test eax,eax; je FAIL` for the first four and `jne SUCCESS` for the last (falling through into the shared `xor eax,eax; jmp END` block placed *before* the final call) — unlike nested `&&` or early-return styles (`0x41F238`).
- **Multiply operand order matters**: for a commutative product VC6 /Od loads the left operand first then `imul reg,[right]`, so `f0 * f10` vs `f10 * f0` emit different byte orders (`0x41F2CB` uses both: `ext48BBCD(f0 * f10)` for an assignment and `m(f14, f10 * f0)` for the final call). The `!c1 || ... || !c5` chain still applies; the final call's value is returned directly.
- **`break` shares the post-loop `return 0` block**: inside a `for` scan, `if (cond) { if (ok) { ...; return 1; } break; }` emits `jl BREAK_STUB` → `jmp RET0`, and the loop-exhaust path branches to the same `xor eax,eax` epilogue, whereas `return 0;` on the inner path duplicates a second `xor eax,eax` block (`0x40BDED`). Initialize `i = 0` once at declaration and use `for (; i < 4; i++)` to avoid a duplicate zero-init store; `unsigned short a=1, i=0` land at `-6`/`-8` with pointer `-4`, `this=-0xc`; `f0a[i] -= a` uses `ebx` byte temp.
- **Comma in a bit test prevents constant folding**: `if ((p->m(), 1) & 1)` emits `call; mov eax,1; and eax,1; test eax,eax; je`, while plain `1 & 1` / `true & 1` fold to `mov eax,1; test` (`0x48EB27`). A ternary expression statement `p ? (expr, p) : 0` creates the compiler temporary at `-0x10` *after* `this` (`-0xc`), whereas declared locals are always allocated before `this` (so target `this=-0xc, temp=-0x10, p=-8, q=-4`); naming the checked pointer `p` (bucket 0) and the intermediate `q` (bucket 1) yields the slot order.
- **Simple multi-guard update method**: `if (a3 == 4 && f56866 != a2) { if (f56872 != 0) ext48BBDF(f56872); f56872 = 0; if (a4 > 0) { f... = ...; f56872 = ext48BBCD(f5686e); ext499050(f56872, a5, f5686e); ext499c40((int)((char*)this + 0x56672), a1, 0x1f4); } }` with `unsigned int a4` gives the `jbe` guard and direct field updates (`0x48A79A`).
- **Chars between int locals shift later dword slots**: for `int a; signed char b; Q* c;` with bucket order `a` < `b` < `c`, VC6 places `a=-4`, `b=-5`, then aligns `c` downward to `-0xc` (leaving 3 bytes unused); naming them `int y; signed char h; Q* r;` gave `r=-4`, `h=-5`, `y=-0xc` instead (`0x44C920`, `0x44C9F1`). `p->f4 / 2` on a `signed char` field emits `movsx; cdq; sub eax,edx; sar 1` stored via `al`; unsigned-char field loads use `xor reg,reg; mov regb,[..]`, and signed char `h` reloads use `movsx`. Note `a2 += 8`, `a2 -= 8`, `a2 += 0x14`, `a3 += 0x28` and `(char*)p + 0x17` are stored back into the stack parameters (`[ebp+0xc]`, `[ebp+0x10]`, `[ebp+0x14]`).
- **Explicit `& 0xffff` vs narrow formal**: calling an `unsigned short`-returning helper and passing directly to an `unsigned short` parameter emitted NO mask, while `helper() & 0xffff` passed to an `int` parameter emitted a single `and eax,0xffff`; keeping both `& 0xffff` and an `unsigned short` formal produced two `and` instructions. Use explicit `& 0xffff` with an `int` formal (`0x44C920`, `0x44C9F1`); the signed `p->f2`-style difference in the second function is `a3 - p->f2 - b` vs `+ b` in the first, and `p = g4d34d0->m402fe0(p)` replaces the pointer before the first call.
- **Signed `% 8` and `/ 8` plus nested call chain**: `f27 = (a += f27) % 8` style source ordered as `a += f27; b += f2b; f27 = a % 8; f2b = b % 8; a /= 8; b /= 8;` emits the signed modulo idiom `and reg,0x80000007; jns; dec; or -8; inc` and later the signed-power-of-two divide idiom `cdq; and edx,7; add reg,edx; sar reg,3`; the same global pointer chain `g->m401ad2()->m401f00()` / `m403116()` is called twice (`0x4544E9`).
- **Nested word-copy loops need naked/inline asm**: the `movsd` / `loop` core (`push ecx; mov ecx,edx; movsd; loop; add edi,ebx; add esi,ebx; pop ecx; loop outer`) is emitted as a naked `__asm` block, including the manual prologue/epilogue pushes of ebx/esi/edi and `ret 0xc` (`0x44F098`). Calls inside other naked asm methods can reference undefined `extern "C"` symbols and absolute globals (`extern "C" int g555854_44F098;`) because `match.py` zeroes both obj and PE relocations.
- **Naked asm helper with no epilogue**: the 7-byte function `push 0x19; call 0x49a2ab` ends without a `ret` (callee is non-returning/unwinds); implement as a `__declspec(naked)` body containing only `push 0x19; call h...` with no epilogue (`0x49A070`). Naked asm emission is exact even when the function never returns to its caller.
- **`__stdcall` 3-arg helper returning object pointer**: calling `f401695_438847(a, b, c)->m48fd47()` with `extern "C" R* __stdcall f(...)` emits pushes right-to-left, `call`, `mov ecx,eax`, `call m48fd47`, with no `add esp`; `unsigned char` stack args load as `mov al,[ebp+off]; push eax` and the 5-arg thiscall epilogue is `ret 0x14` (`0x438847`).
- **`unsigned char` vs `char` local flag test**: `if (flag)` on a `char` local emits `movsx eax,byte ptr [ebp-1]`, while on an `unsigned char` local it emits `mov eax,dword ptr [ebp-1]; and eax,0xff; test eax,eax`; declare the local `unsigned char` when the target loads the dword and masks, while the final `return flag;` still uses `mov al,[ebp-1]` (`0x48844C`). A lone `unsigned char` local sits at `-1` with `this` spilled at `-8` (`sub esp,8`).
- **Raw address literals need relocation symbols**: passing `(void*)0x4c07b8` compiles to a raw immediate the matcher will not normalize; declare `extern "C" char g4c07b8_44DC8D[];` and pass `g4c07b8_44DC8D` so the object has a relocation and matches the target data address (`0x44DC8D`). `char buf[0xc8];` plus the `this` spill produces the target `sub esp,0xcc`, `this` at `-0xcc`, `buf` at `-0xc8`. Passing an `unsigned char` field to an `int` parameter emits `xor eax,eax; mov al,[this+0x94]; push eax`; calling a `T* f90` field method reloads `this` and `[this+0x90]` for each call.
- **Packed 10-byte struct copy and field reads**: a `/Zp1` struct `{ushort f0; ushort f2; ushort f4; int f6;}` (size 10) is block-copied as `dword,dword,word` (`4+4+2`) regardless of field boundaries, and its stack slot rounds up to 12 bytes (the `int` member forces 4-byte slot alignment). Reading the `ushort f4` member emits `mov edx,dword [slot+4]; and edx,0xffff` (a dword load + mask), not `mov dx,word`; writing `f0`/`f2` emits `mov word [slot],ax` / `mov word [slot+2],ax` and `f6` emits `mov dword [slot+6],esi` (`0x43C6A9`, `0x43D779`, `0x43C5C8`). The two sibling functions differ only in whether the struct copy happens before or after the `rect.m48bcce(...)` call.
- **Local slot order is identifier-hash driven, not declaration order**: VC6 assigns stack slots by a hash of each local's name. For single-letter locals this equals bucket `(char & 0xf)` ascending from `-4` downward, with ties in reverse declaration order (verified order: `p,q,a,r,b,s,c,t,d,e,u,f,v,g,w,h,x,i,y,j,z,k,l,m,n,o`). Multi-character names hash independently (`rect` sorted between `p` and `q`, `buf` between `a` and `r`, `p1` between `x` and `i` in a 36-local probe). `this` is always the deepest slot. To hit target offsets, rename locals to single letters in the needed bucket order rather than reordering declarations: `412C5C`'s six int locals became `p,q,r,s,t,u` for slots `-4,-8,-0xc,-0x10,-0x14,-0x18`; `466142` used `a`/`buf`/`b`; `46BBA9` used `a`(dummy)/`buf`/`c`; `43C5C8`'s `rect`/`r`/`b` fell in order (`r` and `b` same bucket, reverse declaration).
- **No-arg getter chain feeding a multi-arg thiscall**: `g4d34e8->m4026fd(g562628.m401b2c(), 7, p->m40335f(), g4d34e0->m401ba9(), g4d34e0->m4033eb(), f1e)` pushes the six args right-to-left FIRST (`f1e`, then each getter result, then `7`, then `m401b2c()`), calling the no-arg getters (`ret`, no stack cleanup) in place so all pushes survive for the final `m4026fd` (`ret 0x18`). Passing an `unsigned short` getter result to an `int` formal emits `and eax,0xffff`; an `unsigned char` field to an `int` formal emits `xor edx,edx; mov dl,[this+0x1e]; push edx`; an `unsigned char` getter result to an `unsigned char` formal emits a bare `push eax` (`0x454214`). A static global object (`g562628`) called as `g562628.m401b2c()` emits `mov ecx, offset g562628` whose relocation normalizes to the target `mov ecx, 0x562628`.
- **Unused local forces an 8-byte stack gap**: VC6 `/Od` still allocates unreferenced locals (declared but never read/written). When a target frame has an 8-byte unreferenced gap above a large `char buf[N]` (`sub esp,0x7e0` with `buf[0x7d0]` at `-0x7d8` in `0x46BBA9`; `sub esp,0x3f0` in `0x46D833`), add an unused `char a[8];` whose single-letter bucket sorts above the buffer; the compiler reserves the gap slot and offsets line up. `466142` needed no dummy: with locals `a`(int)/`b`(int)/`buf[0x12c]`/`this`, the compiler itself left the 8-byte gap above `buf` (`buf` at `-0x138`, frame `0x140`), and `46D833` used `char a[8]; char r[0x3e0];` + pointer `s` for frame `0x3f0`.
- **`if (x == 0) return;` vs `if (x != 0) { ... }` branch shape**: the early-return form compiles to `jne +5; jmp epilogue` (short branch over the 5-byte jmp to the shared epilogue), whereas wrapping the body in `if (x != 0) { ... }` compiles to a single `je epilogue` (`0x46BBA9` vs `0x46D833`). Pick the source form that matches the target's branch bytes.
- **Compound assignment fixes add direction and evaluation order**: `q->f4 = q->f4 + (q->f2 - r) / 2;` loads `q->f4` before evaluating the division and ends with `add ecx,eax`/store `cl`; `q->f4 = (q->f2 - r) / 2 + q->f4;` evaluates the division first but emits `add eax,ecx`/store `al`; `q->f4 += (q->f2 - r) / 2;` both evaluates the division first and emits `movsx ecx,byte [edx+4]; add ecx,eax; store cl`, matching targets that compute the quotient first yet add into `ecx` (`0x412C5C`). `char` vs `unsigned char` fields: signed `char f4` reads via `movsx`, `unsigned char f2` reads via `xor ecx,ecx; mov cl,[..]`.
- **Packed-array stride and hash-indexed globals**: indexing `extern "C" E gArr[]` where `sizeof(E)==0x42` with an `unsigned short` argument emits `mov eax,[ebp+8]; and eax,0xffff; imul eax,eax,0x42; add eax, offset gArr`, then stores the element pointer in a local (`mov [ebp-off],eax`) and reloads it before each field access (`0x46D833`). `extern "C" void (*fp)(char*,char*,void*);` emits an indirect `call dword ptr [offset]` with a relocation that normalizes against the target's `0x568ab0` slot.
- **String-buffer call patterns**: `_strlen`/`_strncpy` are `__cdecl` (`add esp,4` / `add esp,0xc`); `buf` passed to a `char*` formal uses `lea reg,[ebp-off]; push reg`. A nested `ext(buf, m40297d(0x5d), &p->f8)` pushes the third arg first, then the second arg's call pushes its own `0x5d` (consumed by `ret 4`), then pushes the first arg, and the outer callee cleans all 3 (`add esp,0xc`). A prior `push 0` may remain on the stack for a later 4-arg call when an earlier `_strlen(buf)` call only cleans its own single arg (`m402491(0, buf, strlen(buf)+1, 0)` → `ret 0x10`, `0x46D833`).
- **Virtual dispatch via a dummy virtual class**: declaring `struct V { virtual void v0(); ... virtual void v40(); }; extern "C" V* g;` and calling `g->v27()` / `g->v40()` makes VC6 emit `mov ecx,dword [g]; mov edx,[ecx]; mov ecx,dword [g]; call dword ptr [edx+0x6c]` / `call [edx+0xa0]` (slot n at byte offset 4n). Only the call sites are emitted—no vftable or definitions are needed. Branch layout and register choice matched the target in context (`0x48904F`). A `V48904F` declaration therefore carries 41 dummy virtuals; reuse this device for other vtable offsets without hand-written asm.
- **Right-to-left nested arguments and leftover pushes**: argument evaluations can leave pushes live across earlier calls that clean only their own args. In `0x459DD6`, `m49362f(p, local.m4027b6() - (unsigned short)m4938d4(ext40145b(0x1df), 0, 0) / 2, local.f4 + 2, ext40145b(0x1df), g56497c->m48f940(0)->f14)` pushes arg5, arg4, arg3, then evaluates arg2 left-to-right: the no-arg `local.m4027b6()` result is saved in `esi`, the RHS `m4938d4(ext40145b(0x1df), 0, 0)` pushes 0, 0, cdecl call (caller `add esp,4`, then pushes result) and 3-arg `m4938d4` (`ret 0xc`) consumes only those 3 pushes, then `(unsigned short)ret` becomes `and eax,0xffff; cdq; sub eax,edx; sar eax,1; sub esi,eax`; finally arg2 and arg1 are pushed and the 5-arg `m49362f` (`ret 0x14`) consumes all five. Declaring `m4938d4` as returning `unsigned short` and dividing it by 2 in the expression produces the `and 0xffff` + signed `/2` (`cdq/sub/sar`) sequence; the short return value's upper bits from the callee (`ret ax` with dirty high half) are masked at the call site.
- **16-bit field loads leave upper register bits dirty**: reading an `unsigned short` member into a 16-bit register for a stack argument emits `mov ax,word ptr [eax+0xe]; push eax` (or `mov dx`/`mov cx`), leaving the upper 16 bits from the pointer or previous value. Declare both the field and formal `unsigned short` to reproduce this instead of using `movzx`/`and 0xffff` (`0x459DD6`, `0x46E04A`).
- **`unsigned` threshold branches and 16-bit loop variables**: `if (g >= 0x32)` on an `extern "C" unsigned int` global emits `cmp dword [g],0x32; jb else` (32-bit `jb`, no signed `jl`), with the true branch fallthrough; compare the target's condition to choose unsigned vs signed types. `for (unsigned short i = 0; i < 6; i++) arr[i] = 0;` emits the `mov ax,[i]; add ax,1; mov [i],ax` word increment and `mov reg,[i]; and reg,0xffff` index widening; a lone `unsigned short` loop variable sits at `-2` with `this` at `-8` (2-byte hole) in an 8-byte frame (`0x465A66`). An `int` local at `-4` plus an `unsigned char` local at `-5` with `this` at `-0xc` (3-byte hole) is reproduced by naming them `p` (bucket 0) and `q` (bucket 1) (`0x48904F`).
- **Cdecl manual functions are free functions named `f<EA>`**: a target ending in plain `ret` with one caller-cleaned arg is written `void f459DD6(A459DD6* p)` (not a class method, so no `ret N`), and `_manual_map` picks `?f459DD6@@...` via the `\?f([0-9A-Fa-f]+)@@` regex. Use an `A<EA>` helper class for objects passed in as parameters when the function itself is free-standing; the helper's methods only need the call-site signatures.
- **Zero-arg `virtual __stdcall` still pushes hidden `this`**: declaring `virtual void __stdcall v2()` and calling `f4->v2()` emits `mov ecx,this; mov edx,[ecx+4]; mov eax,this; mov ecx,[eax+4]; mov edx,[edx]; push ecx; call [edx+8]`. The receiver is loaded twice (once for the vtable, once for the hidden `__stdcall` stack `this`), dereferenced, and `push ecx` comes after the vtable load; no `add esp` follows (`0x495C70`). The `push ecx` is not an explicit argument.
- **Subobject call plus `(bool)` field test**: calling methods on a member object emits `mov ecx,this; add ecx,0x14; call ...` (or `+0x20`); testing `if ((bool)sub.f4)` on an `int` field emits `cmp dword [...],0; setne cl; and ecx,0xff; test ecx,ecx; je` while preserving the repeat-deref call pattern `if (sub.m()) ext(m())` (duplicate calls reload `[this+off]` each time). A `do { ... } while (sub.m())` loop plus `if (sub.m()) { do { ... } while (sub.m()); }` tail matches `0x49641B`; the shorter sibling is `0x4964BC`.
- **Byte-indexed stride tables with absolute global bases**: `unsigned char v = g;` emits `mov al,[g]; mov [ebp-1],al`; each use reloads `mov reg,dword [ebp-1]; and reg,0xff`. Indexing a 0x20-byte struct array emits `shl reg,5` and `[reg + disp32]`; indexing a 10-byte struct array emits `imul reg,reg,0xa`, and a `unsigned short` member/formal pair loads with `mov cx,word [reg+disp32]; push ecx` without masking the upper half. An unsigned global `if (g > 1)` gives `cmp dword [g],1; jbe skip`; `g % 0x10 + 0x22b` gives `mov eax,[g]; xor edx,edx; mov ecx,0x10; div ecx; add edx,0x22b` (not strength-reduced at `/Od`), and casting that result to an `unsigned short` formal produces no extra truncation. A lone `unsigned char` local sits at `-1`, `this` at `-8`, frame `sub esp,8` (`0x43522B`).
- **Pointer-copy locals and unused ternary temps**: to reproduce a field pointer copied into two locals before an unused ternary, write `T* s = f3f; T* r = s; r ? r->m(1) : 0;`. This emits `mov ecx,[this+0x3f]; mov [ebp-0x10],ecx; mov edx,[ebp-0x10]; mov [ebp-0xc],edx`; the ternary result temp lands below `this` (`this=-0x1c`, temps `-0x20`/`-0x24`, frame `0x24`). Locals named `p,a,r,s,t,u` occupy `-4,-8,-0xc,-0x10,-0x14,-0x18`; passing a field pointer through `void* p = f37; ext(p);` forces the store-then-push reload (`0x47A51E`).
- **`unsigned short` field compare/update and int-formal zero extension**: with an `unsigned int`-returning helper, `ext(arg)+1 > f47` emits `add eax,1; ... xor edx,edx; mov dx,[field]; cmp eax,edx; jbe skip` and the assignment stores `mov [field],ax`. Passing the same `unsigned short` field to an `int` formal zero-extends via `xor eax,eax; mov ax,[field]`. The `if (arg == 0) ... else` shape with `*f43=0` uses `cmp dword [ebp+8],0; jne else; ... jmp end`; the trailing `ext499050(f43,arg,ext(arg)+1)` evaluates the third-arg helper call first, pushes it, then pushes `arg` and `f43` (`0x477BA6`).
- **Two `unsigned short` operands promote to signed compare**: `i < f441->m401609()` with `unsigned short i` and an `unsigned short`-returning method zero-extends both sides (`mov esi,dword [i]; and esi,0xffff` and `and eax,0xffff`) but emits signed `jge`, not `jae`. The loop increments with `mov ax,[i]; add ax,1; mov [i],ax`, and `f446->m40223e(i, f441->m496705(i))` evaluates the outer second argument's inner call first, then pushes outer arg1. With `/Zp1`, track the field cursor explicitly: a pointer at `0x441` ends at `0x445`, so a following pointer at `0x446` needs a 1-byte pad before recalculating later offsets (`0x4676BE`).
- **Shared `return 0` block requires nested positive `if`s**: writing the checks as `if (a != 0xff) { if (call) return 1; r = ...; if (r != 0xffff) return ...; } return 0;` makes both failing `je`s target the single final `xor eax,eax` block instead of duplicating inline `xor eax,eax; jmp` pairs. Locals `p` (dword, `-4`), `a` (`unsigned char`, `-5`), `r` (`unsigned short`, `-8`), and `this` (`-0xc`) match the frame; `a == 0xff` reloads `dword [ebp-5]; and 0xff`, while a `unsigned short` method result compared to `0xffff` emits `and eax,0xffff; cmp eax,0xffff; setne cl` (`0x41078A`).
- **Sibling predicate with a ushort local**: the two-argument sibling pair gates on `p->m401505() && !p->m4018de() && (r = p->m401bf4()) != 0xffff`; the assignment-in-condition produces the chained short-circuit tests, and the shared true branch checks `p->f24 != 0xffff` with a zero-extended ushort load before passing `&p->f24` to `g->m402e87(...)`. The short sibling (`0x42DA7E`) tests `p->f28` inline and calls `p->m40155f(p->fa, 8)`; the longer (`0x428D49`) first copies `p->f28` into an `unsigned char` local, passes that local to `m4021c1`, then calls `m40155f(v, 2)` and a trailing `m401546()`.
- **`unsigned short` return of `-1` and dword alignment after a ushort**: in an `unsigned short`-returning function, `int s = m(); if (s == -1) return -1;` compares the dword result to `-1` and emits `or ax,0xffff; jmp` for the early return (upper `eax` bits survive), while the normal return emits `mov ax,[local]`. With `unsigned short a` after pointer `p`, the next dword local aligns downward leaving a 2-byte gap: naming locals `p`, `a`, `r`, `s` gives `p=-4`, `a=-6`, `r=-0xc`, `s=-0x10`, `this=-0x14`; a `for (unsigned int r = 0; r < 0x1c; r++)` loop emits `cmp [r],0x1c; jae` and a dword increment, and casting that loop variable to `unsigned char` for a call emits `mov al,[ebp-0xc]` without masking (`0x420432`).
- **Packed arrays at unaligned struct offsets**: in a `/Zp1` struct with `unsigned short f0; unsigned char f2; unsigned short arr1[0x1c]; unsigned short arr2[0x1c];`, `arr1` starts at offset `3` and `arr2` at `0x3b`; zeroing `arr1[r]`/`arr2[r]` emits `mov word ptr [base + r*2 + 3],0` and `[base + r*2 + 0x3b],0` directly (`0x420432`).
- **Struct assignment from a dereferenced returned pointer**: with two 16-byte locals `p` and `q`, `p = *m4906b1(&q);` emits `lea eax,[q]; push eax; mov ecx,this; call m4906b1;` then copies four dwords from `[eax]` into `p`, with no temporary pointer local. Declaration/bucket order `p` then `q` places `p` at `-0x10`, `q` at `-0x20`, `this` at `-0x24`.
- **Unsigned comparison and `esi` spill across a second call**: `if (param >= p.m402699()) return f30; return param * (f30 + 1) / p.m402699();` with `int param`, `unsigned int f30`, and an `unsigned int`-returning method emits `cmp [param],eax; jb compute` (unsigned, because the method result promotes `param`), then falls through to return `f30` and jumps over the out-of-line compute block. The numerator `param * (f30 + 1)` is evaluated as `(f30 + 1)` first (`mov edx,[f30]; add edx,1; mov esi,[param]; imul esi,edx`), kept in `esi` across the second call (`push esi` in the prologue), then divided with `xor edx,edx; div ecx` (`0x438F0A`).
- **Lock/unlock helper pattern and conditional trailing unlock**: the sibling `0x48867A`/`0x4888B5` open with `int p=0,s; *c=0; m402c43(0); if (f3f0==4) p=2; m402009(0);`, then `48867A` does `if (p==0) { m402c43(4); if (d<f15a75) { s=f15a75-d; if (s>b) s=b; ext499050(a,(char*)this+0x1275+d*0x148,s*0x148); *c=s; } m402009(4); }` whereas `4888B5` inserts `m402c43(3); if (f3f0==4) p=2; if (p==0) { if (d<f3d203) { ... stride 0x25c, base 0x17603 ... } } m402009(3);` with the second unlock outside the status guard in the longer sibling. Locals named `p` and `s` put status at `-4`, count at `-8`, `this` at `-0xc`.
- **Extending one dummy virtual class for several call sites**: appending `virtual void v41(int)` to the existing `V48904F` (and changing the otherwise-unused `v23` to `virtual void v23(int,int)`) lets `g5662bc_48904F->v41(0)` emit one `push 0` + `call [edx+0xa4]` and `->v23(0,0)` emit two zero pushes + `call [edx+0x5c]`, without shifting existing `v27`/`v40` callers (`0x48867A`, `0x4888B5`).
- **`unsigned short` parameter/local promotion vs narrow access**: a `unsigned short` parameter or local is loaded with a 16-bit move (`mov ax,word [ebp+arg]` / `mov dx,word [local]`) when passed to a `unsigned short` formal or stored into a ushort field, but promoting it in a 32-bit comparison emits a dword load plus mask (`mov eax,[ebp+arg]; and eax,0xffff`); a ushort local compared to `0xffff` likewise gets dword-load+mask. With overlapping packed layouts, extend an existing global-return type (`T420432_R` gained `f21` at `0x21` and `f23` at `0x23` for `g4d34c8_420432->m40337d`) and use a separate linked-node type for `m401023` (`f22` at `0x22`, `f24` at `0x24`) rather than trying to overlap members in one struct (`0x42D1B0`, `0x42CFA1`).
- **Equality operand order swaps registers**: for `if (b == p->f21)` VC6 loads/masks `b` into `ecx` first and zero-extends `p->f21` into `eax`; writing `p->f21 == b` emits the opposite register assignment (`0x42D1B0`). The second comparison `q->f22 == b` already matches the target's q-first load order.
- **Linked-node search with two ushort fields**: `0x42CFA1` locates how local naming `p,a,r,s,t` maps to slots `p=-4`, `a=-6`, `r=-0xc` (after a 2-byte dword-alignment gap), `s=-0xe`, `t=-0x14`, `this=-0x18`. It starts `p=g->m40337d(x); t=m401023(y); s=p->f23; r=m401023(s); a=0xffff;`, loops `while (s != y) { if (r->f24 == y) a=s; s=r->f24; r=m401023(s); }`, then `if (a != 0xffff) m401023(a)->f24 = r->f24; else p->f23 = r->f24; t->m401316(); m401dc5(x,y);`. The first match case updates `p->f21` and returns; the non-match walks `while (q->f22 != 0xffff)` with early update-and-return (`0x42D1B0`, `0x42CFA1`).
- **Cast-indexed packed array with short loop variable**: `((T48FF05*)((char*)this + 0x304))[a]` for an 8-byte `/Zp1` struct `{ushort f0; ushort f2; char pad[4];}` folds to `[this + a*8 + 0x304/0x306]`. Naming the ushort loop variable `a` and the int flag `s` yields `s=-8, a=-2, this=-0xc`; the `for (a = 0; a < f340; a++)` loop emits the out-of-line `mov ax,[a]; add ax,1; mov [a],ax` increment and zero-extends both sides for `jge`. The `arr[a].f2 = arr[a].f0` copy uses `esi` (forcing `push esi` in the prologue), while the `else arr[a].f2--` branch uses word `sub dx,1` (`0x48FF05`).
- **Ten-byte packed element and explicit min-clamp branches**: a 10-byte `/Zp1` array element `{uchar x4; ushort f4; int f6;}` stores f6 at offset 6 and f4 at 4; an array of `0x14` such elements at `0x29d` ends exactly at `f365` (`0x29d + 0x14*0xa = 0x365`), followed by byte `f369`. The guard `if (f369 >= 0x14) return;` emits `jl BODY; jmp END`; writing `if (e < 0xc) arr[f369].f4 = 0xc; else arr[f369].f4 = e;` produces two direct stores (with `jmp INC` after the constant store), not a single ternary-computed store, and `f369++` emits byte `mov dl,[f369]; add dl,1; mov [f369],dl` (`0x4817D9`, 6 args `ret 0x18`).
- **Comma bit-test ternary with loop-local slots**: `for (unsigned short p = 0; p < 0x100; p++) if (arr[p] != 0) { r = arr[p]; q = r; q != 0 ? (((q->m48bfcd(), 1) & 1) ? ext499390(q) : (void)0, (void*)q) : (void*)0; }` reproduces the same comma/bit-test and unused-ternary-temp device as `0x48EB27`. Naming loop var `p`, checked pointer `q`, and stored pointer `r` gives `p=-2`, `q=-8`, `r=-0xc`, `this=-0x10`, result temp `-0x14`; this context allocates the bit-test constant into `edx` (`mov edx,1; and edx,1; test edx,edx`) instead of `eax` (`0x49323D`).
- **Byte-returning subobject predicate and early-return chain**: declaring `unsigned char m492a4c(int, char*)` and testing `if (!sub.m492a4c(a, p))` emits `and eax,0xff; test eax,eax; jne SUCCESS`; the failure block falls through to `ext48bbdf(p); xor eax,eax; jmp END` while the success block (`f4b++; m402c25(); return 1;`) sits out-of-line after that jump. The subobject call uses `mov ecx,this; add ecx,0x4d; call` and passing an `unsigned short` parameter to the `int` formal emits `mov ecx,[ebp+8]; and ecx,0xffff; push ecx`. Local `p` is at `-4`, `this` at `-8`; the null-argument and null-allocation early returns emit `jne CONTINUE; xor eax,eax; jmp END` (`0x4762DB`).
- **Refined stack-slot model (4-byte chunk per named local)**: sort named locals by `(name[0] & 0xf)` ascending (same-bucket ties reverse declaration order) and give each a successive 4-byte chunk downward from `-4`; a 4-byte local sits at the chunk base, a 1/2-byte local sits at the chunk's upper end (`base + (4 - size)`), and `this` takes the final chunk. This explains the apparent "alignment gaps": `0x42CFA1` `p(0)=-4, a(1)=-6, r(2)=-0xc, s(3)=-0xe, t(4)=-0x14, this=-0x18`; `0x4250D3` `p(0)=-4, a(1)=-6, r(2)=-0xc, s(3)=-0xe, t(4)=-0x14, this=-0x18`; `0x48FF05` `a(1)=-2, s(3)=-8, this=-0xc`. Choose names so the bucket order reproduces the target's slot order, independent of declaration order.
- **Positive guard vs early-return jump shape**: wrapping the whole body in `if (faa != 8) { ... }` emits a single (long, `0f84`) `je END` past the body, while the equivalent `if (faa == 8) return; ...body...` emits the two-instruction early-exit idiom `jne +5; jmp END` (`75 05 e9 ...`). The 1-byte size difference shifts every later intra-function relative jump, so matching a large guarded body requires the positive-`if` form (`0x423E67`). Contrast `0x4817D9`, whose small body genuinely uses the `jl BODY; jmp END` early-return form.
- **Unsigned running-minimum search with `continue`**: `unsigned int r = 0xffffffff; unsigned short a = 0xffff; for (unsigned short s = 0; s < f8; s++) { if (arr[s] == 0xffff) continue; t = g->get(arr[s]); p = h->m402130(t->f8, t->f9); if (p < r) { r = p; a = arr[s]; } } return a;` emits the `continue` as `cmp edx,0xffff; jne BODY; jmp INC`, the unsigned `p < r` as `cmp ecx,[min]; jae SKIP`, and the byte fields `t->f8/f9` pushed as `mov cl,[eax+9]; push ecx; mov al,[edx+8]; push eax`. The `arr[s]` ushort element loads use `mov dx,[this + s*2 + 0xa]` (no `xor edx,edx` before the push, unlike the loop-bound load) (`0x4250D3`).
- **`__stdcall` virtual int result tested `== 0`**: `f8 = (f0->v7() == 0);` where `v7` is `virtual int __stdcall v7()` at vtable slot `0x1c` emits the double object load + vtable deref + `push eax` + `call [ecx+0x1c]`, then the `== 0` boolean idiom `neg eax; sbb eax,eax; inc eax` (1 iff the result was 0). The `else` branch calls a `void __stdcall` slot `0x20` the same way and stores `f8 = 0`; a byte-array clear `for (unsigned short p = 0; p < 0x100; p++) arr[p] = 0;` emits `mov byte [this + p + 0xc],0` with `arr[0x100]` ending exactly at `f10c` (`0x490E1A`).
- **Lock/status state machine with repeated `if (p == 3)` blocks**: `int p = 3; m402c43(5); if (f3d414 && f3d415) p = 2; m402009(5);` then two separate `if (p == 3) { m402c43(0); ... m402009(0); }` blocks; the byte `&&` guard zero-extends each byte (`xor ecx,ecx; mov cl,[...]; test ecx,ecx; je`), and `ext499c40(a, (char*)this + 0x15a79, b)` pushes `b`, the `this+0x15a79` pointer, then `a` with `add esp,0xc`. Only local `p` (bucket 0) at `-4`, `this` at `-8` (`0x489412`).
- **`if`/`else` block order decides which branch is emitted first**: VC6 lays out the *then* block immediately after the conditional jump and the *else* block after an unconditional `jmp`. To reproduce a target whose long branch comes first (long `je`/`jne` skipping it), the source must put that long branch in the `then` position: `if (f38 != 0) { ...long... } else { f10 = *a; }` emits `cmp [ecx+0x38],0; je ELSE` (`0f84`), while the logically identical `if (f38 == 0) { f10 = *a; } else { ...long... }` emits a short `jne +0x24` with the blocks swapped (`0x49116E`). Struct assignment `f20 = *a;` emits four `mov edx,[eax+k]; mov [ecx+k],edx` pairs; a `unsigned short` local divided by a constant emits `mov eax,[slot]; and eax,0xffff; cdq; mov ecx,3; idiv ecx`.
- **Local array chunk sizing and 8-byte base alignment**: arrays participate in the same ascending-bucket chunk order as scalars, but reserve `round_up(size, 8)` bytes and their base is aligned down to a multiple of 8, which can insert padding between the array and the scalars above it. Verified: `char buf[0x450]` alone → frame `0x454`, buf `-0x450` (`0x46BCBD`); `char buf[0xc8]` → frame `0xcc`, buf `-0xc8` (`0x44DC8D`); `char a[8]; char buf[0x7d0]; int c;` → `a=-8`, buf `-0x7d8`, `c=-0x7dc`, frame `0x7e0` (`0x46BBA9`); `int a; int b; char buf[0x12c];` → `a=-4`, buf `-0x138` (chunk `0x130` would start at `-0x134`, aligned down 4), `b=-0x13c`, frame `0x140` (`0x466142`); `char buf[0x1f4]` alone → frame `0x1fc`, buf `-0x1f8` (`0x4959F0`; sizes `0x1f3`/`0x1f4`/`0x1f8` all give the same frame). Naming the array with a high bucket letter places it below the scalars: `char o[0x3e8]; int n; int i;` → `i=-4`, `n=-8`, buf `-0x3f0`, frame `0x3f4`, whereas `char buf[0x3e0]` (bucket 2) sorts first and pushes the scalars down to `-0x3e4`/`-0x3e8`.
- **`break` out of a search loop plus odd-offset ushort member copy**: `for (unsigned short p = 0; p < 0x50; p++) { if (arr[p] == 0xffff) { arr[p] = a; break; } }` emits `cmp ecx,0xffff; jne CONTINUE; <store>; jmp ENDLOOP; CONTINUE: jmp INC`, i.e. the `break` is a direct jump past the loop while the non-match path jumps to the out-of-line increment. The guard `if (f8 >= 0x50) return 0;` uses the early-return form `jl BODY; xor eax,eax; jmp END`. Assigning `q->f2f = fbe;` between two `/Zp1` ushort members at odd offsets (`0x2f`, `0xbe`) emits `mov cx,[eax+0xbe]; mov [edx+0x2f],cx` (`0x4226BB`).
- **Redundant null test preserved and ternary temp below `this`**: inside `if (f3c) { T* q = f3c; T* p = q; p != 0 ? (((p->m48bfcd(), 1) & 1) ? ext499390(p) : (void)0, (void*)p) : (void*)0; f3c = 0; }` the `/Od` compiler still emits `cmp [ebp-4],0; je` for the ternary even though `p` is provably non-null, and the unused expression result gets a slot *below* `this` (`p=-4`, `q=-8`, `this=-0xc`, temp `-0x10`, frame `0x10`). The following `if (f5c) { if (f64) f5c->v8(); f5c->v2(); f5c = 0; }` calls `__stdcall` virtuals at vtable slots `0x20` and `0x8` with the double object load + `push <obj>` + `call [vtable+slot]` pattern (`0x49127C`).
- **Repeated `if (!call()) return 0;` guards and array-member decay**: three successive `if (!a->m(...)) return 0;` tests each emit their own `test eax,eax; jne NEXT; xor eax,eax; jmp END` (no shared return block), and an `int`-returning callee is tested without an `and eax,0xff` mask. Passing the object itself as a `void*` destination emits `mov eax,[ebp-this]; push eax`, while passing an inline array member `f1e` emits `mov ecx,this; add ecx,0x1e; push ecx`; `f1a = (char*)ext48bbcd(ext499a80(buf) + 1);` emits `call strlen; add esp,4; add eax,1; push eax; call malloc; add esp,4` (`0x4959F0`).
- **`switch` on a char/byte creates a byte temp below `this`**: `switch (p->f3) { case 2: ...; break; default: ... }` (with `unsigned char f3`) emits `mov cl,[eax+3]; mov [ebp-temp],cl; cmp byte [ebp-temp],2; je CASE; jmp DEFAULT`, allocating a **byte-sized expression temp in the chunk after `this`**. The equivalent `if (p->f3 == 2) {...} else {...}` instead emits `xor ecx,ecx; mov cl,[eax+3]; cmp ecx,2; jne ELSE` with no temp and a 4-byte-smaller frame. Same for a named char local: `char r = *s; switch (r) { case 0x20: ... }` emits `mov al,[ebp-9]; mov [ebp-0x1c],al; cmp byte [ebp-0x1c],0x20`, whereas `if (r == 0x20)` emits `movsx eax,byte [ebp-9]; cmp eax,0x20`. A trailing `default` falls through to the join point (no `break` needed); a non-final `case` needs `break` to emit the `jmp JOIN` (`0x418EB7`, `0x49346D`).
- **Right-to-left argument evaluation chains subobject calls**: `fn(f0c, sub.m402b99(), sub.m401f19(), sub.m402699(), sub.m401c4e(f8, 0, 0, 0xcc0020))` evaluates the *last* argument first, so the emitted order is `m401c4e` (its own args pushed `0xcc0020,0,0,f8`), `push eax`, `m402699`, `push eax`, `m401f19`, `push eax`, `m402b99`, `push eax`, load `f0c`, `push`, then the indirect call. Each subobject call re-emits `mov ecx,this; add ecx,0x44c`. `__stdcall` function-pointer globals (`extern "C" int (__stdcall *fn)(...)`) emit `call dword ptr [glob]` with **no** `add esp` cleanup (`0x45F1FC`).
- **Nested positive guard plus inner early-return**: `int p = fn(...); if (p != 0) { if (!fn2(...)) return 0; fn3(...); return 1; } return 0;` emits `cmp [p],0; je TRAILING_XOR` for the outer guard, the inner `if (!...) return 0;` as `test eax,eax; jne CONTINUE; xor eax,eax; jmp END`, `mov eax,1; jmp END` for the success path, and a single shared trailing `xor eax,eax` that falls into the epilogue (`0x45F1FC`).
- **Array chunk rule applied to a masked-string builder**: `char o[0x3e8]` (bucket `0xf`) sorts *below* `int i` (bucket 9) and `int n` (bucket `0xe`), giving `i=-4`, `n=-8`, buffer base `-0x3f0`, `this=-0x3f4`, frame `0x3f4`; naming it `buf` (bucket 2) instead sorts it first and pushes the scalars down to `-0x3e4`/`-0x3e8`. `if (f51 != 0)` on a byte member emits `xor edx,edx; mov dl,[ecx+0x51]; test edx,edx; je`, the fill loop `for (i = 0; i < n; i++) o[i] = '*';` emits `mov byte [ebp+ecx-0x3f0],0x2a`, and `o[i] = 0;` after the loop reuses the final index (`0x477AE5`).
- **ushort argument width depends on the formal type**: passing `*a` (a memory `unsigned short`) to an `unsigned short` formal emits a narrow `mov cx,[eax]; push ecx` with no zeroing, while passing it to an `int` formal emits `xor edx,edx; mov dx,[ecx]; push edx`. Byte-indexed `int` array post-decrement (`arr40[q->f0]--`) loads the index twice (`xor eax,eax; mov al,[edx]` for the load, `xor ecx,ecx; mov cl,[eax]` for the store) with `sub edx,1` between (`0x418EB7`).
- **Same-bucket locals share one 4-byte chunk (slot-model refinement)**: the chunk sequence is over *distinct* buckets sorted ascending, and several small locals in the same bucket pack into that single chunk from the top down in declaration order. `unsigned short q, a;` (both bucket 1) occupy `-4` and `-2` of the same chunk; `unsigned char s, t;` (both bucket 3) occupy `-9` and `-0xa`; a pointer `r` (bucket 2) gets the next chunk at `-8`; `this` lands at `-0x10`, frame `0x10` (`0x43AD57`). This also explains `0x48FF05` (`a` bucket 1 → `-2`, `s` bucket 3 → `-8`, `this` → `-0xc`): buckets are compacted, not used as absolute indices.
- **Constant-first sums force `lea` base materialization, and a "literal" base may really be a global**: `((unsigned short*)(0x4e3426 + s->f1 * 0x1eda + s->f1d * 0x46))[s->f1c]` emits `lea eax,[eax+edx+0x4e3426]; mov cx,[eax+edx*2]`, whereas putting the constant last (`s->f1 * 0x1eda + s->f1d * 0x46 + 0x4e3426`) emits the 1-byte-shorter `add eax,edx; mov cx,[eax+edx*2+0x4e3426]`. If the matcher shows the target's `disp32` as zeroed bytes, the base is a **symbol reference**, so it must be written as an extern array (`extern "C" unsigned char g4e3426_44C1FA[];` + `g4e3426_44C1FA + ...`) to emit a relocation instead of a raw literal (`0x44C1FA`).
- **Comma increment with struct-pointer advance and a chained call**: `for (unsigned short r = 0; r < t; r++, s++)` emits the ushort increment then `add eax,0x22` for `s++` where `sizeof(*s) == 0x22`; `if (!s->m402fa4()) continue;` emits `test eax,eax; jne BODY; jmp INC`; and `f50->m402c70(v, a1, s->f2 - p, s->f6 - q)->m48c021();` pushes the args right-to-left (so the table lookup `v`, being the *first* argument, is evaluated last) then `mov ecx,eax; call` for the zero-arg method on the returned pointer (`0x44C1FA`).
- **Polymorphic `this` virtual call vs `__stdcall` push-object call**: a normal thiscall virtual on `this` emits `mov edx,[ebp-this]; mov eax,[edx]; mov ecx,[ebp-this]; call [eax+0xc]` (vtable deref, `ecx = this`, args pushed right-to-left, no `add esp`), unlike the zero-arg `__stdcall` virtual which pushes the object instead. A class with virtuals has its vptr at offset 0, so field padding must start at 4: `virtual ...; char pad4[0x376 - 4]; int f376;`. Two 16-byte struct locals in different buckets sit at `-0x10` and `-0x20` with `this` at `-0x24`; `if (f376 != 0) {...} else if (f37a != 0) {...}` emits `je ELSEIF` then `je END` (`0x434293`).
- **Two comma bit-test ternaries in one function**: each unused ternary result gets its own chunk *below* `this`, in order of appearance (`0x48BAFF`: named `p,q,r,s` at `-4,-8,-0xc,-0x10`, `this=-0x14`, temps `-0x18` and `-0x1c`, frame `0x1c`). The `(expr, 1) & 1` bit-test constant lands in `eax` here (`mov eax,1; and eax,1; test eax,eax`) versus `ecx`/`edx` in other contexts, and the final `f0->v2()` uses the `__stdcall` push-object pattern at vtable slot 8.
- **Jump-table `switch (int arg)` with holes folded to default**: an `int` argument switch whose cases are `0,2,3,5,6` (default for 1/4/outside) emits the compiler temp copy + `cmp [ebp-8],6; ja DEFAULT; jmp [edx*4+table]` with the table at the end of the function; non-default cases get a trailing `jmp JOIN`, and the default is placed last and falls through. `switch (arg) { case 0: fbd0 = 0; break; case 2: m4028fb(0xe); break; ... default: m4028fb(1); break; } m402009(0);` matches the same shape as `0x489FB4` (`0x489A2B`).
- **Same-bucket ushort pairs keep declaration/init order**: `unsigned short s = 0, c = 0;` puts the first-declared at the chunk base (`-8`) and the second at the top (`-6`), with initialization emitted in declaration order; a `p->f2 - m402cb1(...)->f2` expression loads `p->f2` into `esi` first, then subtracts the zero-extended callee byte (`xor ecx,ecx; mov cl,[eax+2]; sub esi,ecx`), pushes `esi` to a cdecl `int` helper (`f499385`), and stores `ax` into the ushort local; `if (s > c) c = s;` uses word moves (`mov cx,[s]; mov [c],cx`) (`0x412A3E`).
- **`for`-init loop variables are scope-ordered, not name-ordered**: nested `for (unsigned int i = ...; ...)` loops always place the *outer* for-init variable at `-4` and the inner at `-8` regardless of names. To reproduce a target with outer at `-8` and inner at `-4`, hoist both declarations to function scope (`unsigned int j, i;` with `i` bucket 9, `j` bucket 0xa) and assign in the for-init expressions (`for (j = a->f4; j < a->fc; j++)`); unsigned `for` counters compared against `int` fields emit `jae` (`0x412D63`). A 16-byte struct argument passed by value emits `sub esp,0x10` + 4 dword copies after earlier args are pushed, and the outer function still ends with `ret 8` for its own two args.
- **Packed 3-byte struct element array at `(T*)this` and 8-byte index table**: with `T { unsigned short f0; unsigned char f2; }` (size 3) indexed by `((T*)this)[expr]`, VC6 emits `lea ecx,[ecx+eax-1]; imul ecx,ecx,3; mov edx,this; add edx,ecx` and copies the 3-byte element as a word then a byte; an insertion-shift loop `for (; c > 0; c--) ((T*)this)[b->f0 + c] = ((T*)this)[b->f0 + c - 1];` evaluates the RHS address first (`ecx`), then the LHS (`edx`), with ushort `sub cx,1` decrement and `jle` on `test edx,edx`. `&arr[k]` on an `E { ushort f0; ushort f2; char pad[4]; }` array member at offset `0x300` emits `lea edx,[ecx+eax*8+0x300]`; a ushort field guard `if (k >= f340) return;` uses the `jl BODY; jmp END` early-return shape (`0x48FFD5`).
- **`continue` vs nested positive `if` inside a `for` loop**: `if (c == 0xff) continue; if (c == 0x1a) continue;` compiles to `cmp; jne +2; jmp INC` for each guard, while `if (c != 0xff) { if (c != 0x1a) { body } }` compiles to `cmp; je END` (both guards jump straight to the loop-body-end `jmp INC`), which is the shape in `0x47EA20`. Byte loop var `for (i = 0; i < 4; i++)` emits `mov byte [ebp-2],0`, byte `add al,1` increment, and zero-extended `and 0xff` test with signed `jge` exit. Inline negative-offset ushort array `((unsigned short*)((char*)this - 0x1f))[c]` (or `*(unsigned short*)((char*)this + c*2 - 0x1f)`) both give `[edx+ecx*2-0x1f]` with `xor eax,eax; mov ax,[...]`; compare vs `0xffff - b` gives `mov edx,0xffff; sub edx,ecx; cmp eax,edx; jge`; compound `+= b` uses a 32-bit `esi` add (`xor esi,esi; mov si,[...]; add esi,ecx; mov [...],si`); `else` store wraps `mov word [...],0xffff`; whole function pushes `esi` after `sub esp,8`.
- **`unsigned short` loop counter with pointer advance**: `for (i = 0; i <= n; i++, o++)` init `mov word [ebp-2],0`, condition zero-extends both sides (`mov edx,[...]; and edx,0xffff; ...`), signed `jg` exit, increment emits `add ax,1` then `add ecx,0x3a` in that order; `if (!o->m403210()) continue;` → `test eax,eax; jne +2; jmp INC`, `if (o->m40213a()) continue;` → `test eax,eax; je NEXT; jmp INC`; ushort field compare `xor edx,edx; mov dx,[ecx+0x14]` then `cmp edx,eax; jne SKIP`; `if (o->f14 == a) o->f14 = 0xffff;` ends with `jmp INC` after the store (`0x42E048`).
- **`if (f() && g()) return 0;` short-circuit shape**: `call f; test eax,eax; je BODY; call g; test eax,eax; je BODY; xor eax,eax; jmp END; BODY: ...` — the failing call jumps to the body label, both return-0 paths share the common `xor eax,eax; jmp END`. `if (o->fd == 0) return 0;` emits `cmp dword [edx+0xd],0; jne +4; xor eax,eax; jmp END`. `int n = ext499A80_438250(a) + 0x19;` with cdecl str-length helper and `o->fd = (char*)ext48BBCD_46D38C(n);`, `(char*)o->fd + 0x18` as first arg of `ext499050(ptr+0x18, a, len(a)+1)`; two consecutive zero args to a thiscall method push right-to-left before the object pointer (`0x458FEF`).
- **`if (!a || !b || !c) return 0;` confirmed shape**: `call a; test; je FAIL; call b; test; je FAIL; call c; test; jne BODY; FAIL: xor eax,eax; jmp END; BODY: ...` where `FAIL` is the shared return-0 path. `m48b7ea` is a thiscall method on the pointer argument (`ecx=[ebp+8]`, pushed args `push 2; lea eax,[buf]; push eax`, no `add esp` after call). Two same-bucket ushorts: bucket-1 name `a` takes top `-0xa`, bucket-2 name `b` takes base `-0xc`, so the first-read variable must be named `b` to sit at `-0xc`; `t = a * b` evaluates the left operand (`a`, at `-0xa`) into `edx` first with both `and 0xffff`; `f4 = p` copies 8 bytes as two dwords to `[edx+4]`/`[edx+8]`; final `if (fc != 0) { if (!s->m48b7ea((void*)fc, t)) return 0; } return 1;` (`0x48CDFD`).
- **`do`/`while` loop when there is no initial condition test**: `if (sub.m()) { unsigned short i = 0; do { if (i == f47) { ... return 1; } i++; } while (sub.m()); } return 0;` compiles to `call m; and eax,0xff; test; je SHARED_XOR`, then `mov word [i],0`, then the body directly (no jump to the condition), with the increment `mov ax,[i]; add ax,1; mov [i],ax` followed by the `m()` call at the loop bottom and `jne BODY`. Using a plain `for (i = 0; m(); i++)` would emit an initial condition check and not match. Inside the body, `int n = m492f2b(); if (n == 0) return 0; int o = n; if (o == 0) return 0;` keeps the copy; naming locals `i` (bucket 9, word at `-2`), `n` (0xe, `-8`), `o` (0xf, `-0xc`) yields `this=-0x10`. A `unsigned char`-returning method gives `xor al,al` / `mov al,1`; the cdecl `ext499c40((int)((char*)this + 0x65), (void*)o, 0x12c)` pushes right-to-left with `add esp,0xc` (`0x475C44`).
- **Long `&&` chain returned as `? 1 : 0`**: `return (s->m(this, 1) && s->m((char*)this + 1, 0x27) && ... && s->m((char*)this + 0x31, 2)) ? 1 : 0;` emits `this=-4`, result temp `-8`, `test eax,eax; je FAIL` after each call (the first `je` is the long 6-byte `0f84` form because it skips the whole remaining chain, later ones are short), and the shared `FAIL: mov dword [ebp-8],0` / `mov dword [ebp-8],1; jmp` pair. Without the ternary, `return cond1 && cond2;` produces the same shape at `/Od` (`0x47AD04`).
- **`__stdcall` vs cdecl callees distinguished by stack cleanup**: `ext48b64e(f8)`, `ext48b648()`, `ext48b642(f4)`, `ext48b56a(f4d4)` take pushed args with **no** `add esp` after the call (declare `extern "C" void __stdcall ...`), whereas `ext48BBDF(f134)` is cdecl and follows with `add esp,4`. `if (f8) ext48b64e(f8);` emits `cmp dword [eax+8],0; je +0xc; mov ecx,this; mov edx,[ecx+8]; push edx; call`; the trailing `m403486();` reloads `mov ecx,[ebp-4]; call` (`0x4554C9`).
- **Unreferenced locals reserve stack chunks; declaration order controls initializers**: the 0x64-byte frame of `0x45190C` contains 13 unused 4-byte chunks that are reproduced by declaring unreferenced local variables (`int q; int r; int s; void* d = p; int e[8]; unsigned short f; int g; int h[9] = {0}; int y;`) whose buckets sort into the target's slot order (`d=-0x10`, `f` word at `-0x32`, `h[9]` base `-0x5c`, `this=-0x64`). Initializers still execute in **declaration order**, so `int h[9] = {0};` must be declared before `void* d = p;` even though `d`'s bucket (4) places it above `h` (8); the zero init emits `mov dword [base],0; mov ecx,8; xor eax,eax; lea edi,[base+4]; rep stosd`. `count++` on an `unsigned short` field emits 16-bit `add cx,1` (unlike `count = count + 1`, which emits 32-bit `add ecx,1`), and the 4-arg `__stdcall` helper `ext48b576(-1, d, 0x8001, a)` returns the handle stored into `arr[f]` with no stack cleanup.
- **`if (cond) { A } else { B }` branch layout**: VC6 emits the condition test with `je` jumping to the `else` block, places `A` inline, then `jmp join`, then `B` out-of-line, then `join`. Writing the inverted condition (`if (f1 != 0x1d) { table lookup } else { p = 0; f1c = 2; }`) is what reproduces the target's `je 0x41a5e7` over the then-block (`0x41A52B`).
- **Callee declaration type controls caller-side argument copy**: passing an `unsigned short` variable to a callee parameter declared `unsigned short` emits a plain word copy `mov cx, word [ebp+0x18]; push ecx` (upper bits of the register are left dirty), while declaring that parameter `unsigned char` emits `mov cl, byte [ebp+0x18]`. A caller-side prototype may therefore differ from the callee's own matched signature (`0x48E2F9` calls `m48d1db(int,int,unsigned short)` while `S48D1DB::f` is matched with `unsigned char`).
- **`continue` vs nested positive guards in a `for` loop**: `if (a < f0) continue; if (a > f0+f2) continue; return 1;` compiles to `jge +2; jmp short INC` and `jle +5; jmp near INC` (two separate jmps), whereas the nested positive form `if (a >= f0) { if (a <= f0+f2) { return 1; } }` compiles to direct `jl`/`jg` to a single shared out-of-line `jmp INC` block placed after the `jmp END` of the `return 1`, shrinking the function by 2 bytes (`0x4900CE`). Loop counter increments on an `unsigned short` local use 16-bit `add dx,1`.
- **`continue` inside a `for` loop with a call condition**: `if (m4900ce(s)) continue;` at the top of the body emits `test eax,eax; je +2; jmp short INC` (4 bytes total), while the inverted `if (m4900ce(s) == 0) { body }` emits a 6-byte forward `jne` to the loop-back `jmp` (2 bytes larger) (`0x48FD47`).
- **Switch case blocks are emitted in source listing order**: VC6 lowers the `switch` to the byte-map + jump-table dispatch (`xor ecx,ecx; mov cl,[eax+table]; jmp [ecx*4+jumptable]`, tables placed right after the function) with case bodies in the exact order the `case` labels appear in source, even though the dispatch tables index them in sorted-value order. To match the code bytes, list the `case` labels in the same order as the target's block layout (`case 0xe, 6, 3, 5, 4` for `0x40CD52`). Also the `switch` selector temp lives in a compiler slot below `this`, and the byte dispatch table at `table+0x18` follows 6 jump-table entries.
- **Nested block-scope locals allocate as separate scope groups**: locals declared directly in a nested block form a group placed *after* the enclosing scope's own locals, and within each scope group the bucket order (`name[0]&0xf`) applies. In `S491951` with `p` at function scope, `t` in the `if` block, `q`/`s`/`r` in the `do` block and `u` in a nested `if`, the assigned slots were `p=-4, t=-8, q=-0xc, r=-0x10, s=-0x14, u=-0x18` instead of a global bucket sort. A target that is a single global bucket sort (`p=-4, q=-8, r=-0xc, s=-0x10, t=-0x14, u=-0x18`) requires hoisting all locals to function-scope declarations (`0x491951`, `0x491A24`); hoisting `p,q,r,s` in `0x42D096` likewise gives `p=-4, q=-8, r=-0xc, s=-0x10`.
- **`if`/`else` assigning a local in both branches**: `int p; if (m4929cc()) { t = m4929cc(); p = t->f36a; } else { p = 0; }` emits the call/test, the then-block inline, `jmp join`, then the out-of-line `mov dword [ebp-4],0` for the else; writing `int p = 0; if (m4929cc()) p = ...;` instead emits a top `mov [ebp-4],0` and no else jump (`0x491951`, `0x491A24`).
- **Discarded virtual-call ternary keeps the double local copy**: `s = (V*)q; r = s; r ? r->m(1) : 0;` emits `mov ecx,[q]; mov [s],ecx; mov edx,[s]; mov [r],edx` (the redundant second copy is preserved at `/Od`), then `cmp [r],0; je` with a compiler temp slot below `this` for the unused ternary result (`0x491951`, `0x491A24`).
- **Same-bucket packing is top-down in reverse declaration order**: within one chunk, the later-declared local goes in first at the chunk top. `unsigned short q; unsigned char a;` (both bucket 1) gave `q` at `-4` (base) and `a` at `-1` (top), whereas `unsigned char a; unsigned short q;` gave the target `q` word at `-2` (top 2 bytes) and `a` at `-3` (`0x4218F5`). Two-byte locals are placed at the highest even offset of the chunk.
- **Struct locals use 4-byte chunk sizing, not array 8-byte alignment**: a 12-byte local object (bucket 4) occupies three contiguous chunks (`-0x10..-0x5`), followed by a pointer at `-0x14` and `this` at `-0x18` (frame `0x18`), unlike arrays which round to 8 and align their base down to a multiple of 8 (`0x4218F5`). Local object method calls emit `lea ecx,[ebp-obj]; call`; an explicit ctor-style member call `t.m4025f4(g)` emits `mov eax,[g]; push eax; lea ecx,[ebp-obj]; call`.
- **`return 0xffff;` in an `unsigned short` function emits `or ax,0xffff`**: returning a `unsigned short` local emits `mov ax,[slot]; jmp END`, and the failure path ends with `or ax,0xffff` (`66 0d ffff`) rather than `mov ax,0xffff` (`0x4218F5`).
- **`__stdcall` virtual with arguments and `&local` struct argument**: `f5c->v9(0x10, &buf)` pushes args right-to-left (`lea ecx,[ebp-buf]; push ecx; push 0x10`), then re-loads the object twice and pushes it last before `call [vtable+0x24]`; taking the address of a local struct uses `lea ecx` here. A `f5c->v9(...) == 0` guard emits `test eax,eax; jne SKIP_BODY` (`0x49151E`). Reading byte fields of the local struct for `f40 = buf.f12 & 0x80` uses an unaligned dword load + `and 0xff` + `and 0x80`; `buf.f0 * f68 / 0x64` evaluates the `f68` member first into `edx`/`ecx` and the `buf.f0` member second into `eax`, then `imul; cdq; mov ecx,0x64; idiv ecx` (`0x49151E`).
- **Early-return guard vs nested positive `if`**: a compound early return `if (a == 0 && g != 0) return;` emits `test a; jne BODY; cmp g,0; je BODY; jmp END`, but a single-condition guard that wraps the rest of the body emits a *direct* conditional jump to the epilogue (`jbe END` / `jle END` / `je END`), not the inverted `jcc +5; jmp END` trampoline. So `if (g562630 > f2) { ...rest... }` gives direct `jbe END`, while `if (g562630 <= f2) return;` gives the trampoline (`0x45A628`).
- **Unsigned global drives the branch opcode**: `if (g562630 > f2)` with `g562630` declared `unsigned int` emits `cmp eax,[edx+2]; jbe` (unsigned); declaring it `int` emits `jle` (signed). Signed `/2` emits `cdq; sub eax,edx; sar eax,1`; signed `%2` emits `and eax,0x80000001; jns +5; dec eax; or eax,0xfffffffe; inc eax`. A global *object* (not pointer) method call `extern K g; g.m();` emits `mov ecx,imm32(reloc); call` (`0x45A628`).
- **Hidden-return struct assignment + dead local**: `b = m49086a(p1); d = m4906b1();` for by-value struct returns push a hidden return buffer last, then copy field-by-field from `[eax]` into the named local; an unused `e = c->f0;` still emits its load/store at `/Od`. Named locals sort by bucket; compiler hidden-return temps pack byte-tight below the named locals, then `this` lands on the next 4-byte chunk (`0x4366FE`).
- **Chained cdecl-returning-thiscall**: `fn4019dd(q->f4 + 0x1ea)->m48c0ff(p1, d.f0, d.f4, fn401d0c(3));` pushes the thiscall args right-to-left first (the nested cdecl `fn401d0c(3)` runs `push 3; call; add esp,4` first), then evaluates the object expression (`push arg; call fn4019dd; add esp,4; mov ecx,eax; call m48c0ff`) (`0x4366FE`).
- **`__stdcall` virtual with a local-array argument**: `f26->v6(0,0,0x100,jbuf)` pushes `lea eax,[ebp-arr]; push eax` (an array *name* decays and uses `eax`, unlike `&struct` which uses `ecx`), then the constants right-to-left, then the double-loaded object, `call [vtable+0x18]`. A local array of 4-byte structs indexed by a ushort loop uses `[ebp+reg*4-disp]` scale-4 addressing (`0x48F1CE`).
- **Global function-pointer call + extern-array tag args**: `extern "C" int (__cdecl* fn)(void*,void*,int);` emits `call dword ptr [fn]` with caller `add esp,0xc`; a tag that is a global address must be passed as an `extern "C" char g[]` symbol (emits `push offset g` with reloc), not a `(void*)0x...` literal (no reloc → mismatch). The chunk-scan advance `q = (T*)((char*)q + q->f4 + (q->f4 & 1) + 8);` emits `add eax,[edx+4]; ... and edx,1; lea eax,[eax+edx+8]` (`0x497B7B`).
- **2D array field indexing vs manual pointer casts**: `arr[i][j] = 0;` for a field `int arr[8][2]` at offset `0x3c` emits `lea ecx,[eax+edx*8+0x3c]` then `mov dword [ecx+edx*4],0` (base folded into the row `lea`), whereas `*((int*)((char*)this + i*8 + 0x3c) + j) = 0;` emits `lea ecx,[eax+edx*8]` and folds `0x3c` into the store displacement. Use array-typed struct fields for nested-loop indexing (`0x44DB3E`).
- **`new T(arg)` codegen**: `arr[index] = new Obj(arg);` at `/GX` emits an SEH prologue, `push sizeof(T); call operator new (cdecl); add esp,4;`, stores the pointer in a temp, sets EH state 0, then `if (ptr) { push arg; ecx = ptr; call ctor; result = eax; } else result = 0;`, stores result, resets EH state to -1. The allocated size comes from `sizeof(T)`, so pad the class to the target size (`push 0x10`, not `push 1` for an empty class); follow with `return 1;` rather than re-reading `arr[index] != 0` (`0x45336F`).
- **Discarded ternary with pointer copy as tail**: `P* a = (P*)field; P* q = a; q ? q->m(1) : 0;` compiles to load/store into `a`'s slot, copy to `q`'s slot, test `q`, call, result into a compiler temp, else temp=0 (same shape as `S44A02A`). Slot buckets: struct local `p` (bucket 0) first, then same-bucket pointer pair (`a` declared before `q` → `q` packed at `-8`, `a` at `-0xc`) (`0x44DA50`).
- **Right-side call evaluated before a plain left local in binary expressions**: at `/Od`, `r.f0 + m401870()` emits `call m401870` first, then `mov ecx,[r.f0]; add ecx,eax`, and `p - q->m401d89() / 2` emits the getter + `cdq; sub eax,edx; sar eax,1` before loading `p` into `edx` and subtracting (`sub edx,eax`). A 4-arg `m48bc6e(a0,a1,a2,a3)` call evaluates `a3` (`q->m4023f6()`) first, then `a2` (`q->m401d89()`), computing `a1`/`a0` last; each `unsigned short` getter is re-called and masked with `and eax,0xffff` (`0x4393D3`).
- **0x42-byte table element struct and typed global flags**: `struct E { int f0,f4; char f8[0x2c]; unsigned char f34; int f35; int f39; char pad3d[5]; };` (size 0x42) lets the loop `for (unsigned short p = 0; p < 6; p++, b++)` emit word init/increment on `p` (bucket 0 at `-2`), byte store `b->f34 = p`, and dword compare against 6 via `and edx,0xffff`. `extern "C" unsigned char g...;` globals emit `mov byte [addr],1` (use `unsigned int` for dword stores); the cdecl 3-arg copy pushes its `0x18` size first; `if (m(a, &a2))` passes `void**`, then the free call runs unconditionally after the copy (`0x46D4E5`).
- **`&&` strcmp match inside a `do` loop with ushort min/max chain**: `if (a && ext_cmp((char*)this + 0x65, (char*)a) == 0) { f47 = p; if (f47 < f45) f45 = f47; else if (f47 > f45 + f49) f45 = f47 - 1; return; }` emits `cmp [a],0; je NEXT; call; test eax,eax; jne NEXT`, then word stores; `f47 < f45` → `cmp edx,ecx; jge`, and `f47 > f45 + f49` → load `f47` into `eax`, `f45` into `edx`, `f49` into `esi` (`push esi` prologue), `add edx,esi; cmp eax,edx; jle`; both the false path and the fallthrough reach the early `return;`'s trailing `jmp END` (`0x475D51`).
- **Same-bucket ushort declaration order inside a guarded block**: `unsigned short s, c;` makes `c` (later-declared) occupy the top word `-0x22` and `s` the lower `-0x24` of the same chunk, matching `c = b->f10; s = b->f12;` when the target stores `b->f10` to `-0x22` first. `q = *m4906b1(&t)` copies the returned 16-byte `Rect490614`; `m402d2e(p0, &q)->m4929cc()->v()` stores the `m4929cc` result in a compiler temp below `this` before the virtual slot `+0xc` call. Inside an outer positive `if (f20)` (direct `je END`), `if (b == 0) return;` uses the early-return trampoline `cmp [b],0; jne BODY; jmp END`; `if (b->f4) m4932da(&p,2,3,f20); else m493313(&p,2,3,f20,c,s,0);` passes the two ushorts with narrow `mov ax; push eax` (`0x4746B6`).
- **`for` with `unsigned short` counter and two `continue` guards**: `for (q = 0; q <= a; q++, p = (A*)((char*)p + 0x3c))` emits a word init/increment on `q` and signed `jg` exit; `if (!p->m403143()) continue;` emits `test eax,eax; jne +5; jmp INC`, while `if (p->m401df7() != 1) continue;` emits `cmp eax,1; je +5; jmp INC`. `s = p->f0e; b = s; b ? b->m4033a0(1) : 0;` keeps the discarded ternary result temp below `this` (`0x40F467`).
- **Static member function as cdecl wrapper + left-associative pointer indexing**: declaring `struct S45CB92 { static unsigned char* f(P45CB92*, char*); };` maps the free cdecl symbol `?f@S45CB92@@SAPAEPAUP45CB92@@PAD@Z` via `_manual_map.py`'s `@S<hex>@@` substring match. In the inner loop, `p[r + q]` sums `r+q` first and emits a different address sequence; the target's `edx = p + r`, then `mov cl,[edx+eax]` requires left-associative `*(p + r + q)` (or `(p + r)[q]`). The hit return reloads `arg0->f0` (`mov edx,[ebp+8]; mov eax,[edx]; add eax,[r]`), not the local `p` (`0x45CB92`).
- **Large local arrays use single-letter bucket names**: a 100-element `E q[100]` (`sizeof(E)=0x25c`, total `0xebf0`) named `q` (bucket 1) sits immediately after `int p` (`-4`) with base `-0xebf8`; the following locals land in bucket order: `unsigned char r` at `-0xebf9`, `E* s` at `-0xec00`, `unsigned short t` at `-0xec02`, `int u` at `-0xec08`, `this` at `-0xec0c`. Renaming the array to `qarr` makes VC6 sort it after `u` (base `-0xec08`), so keep single-letter names for bucket control. The huge frame compiles as `mov eax,0xec0c; call __alloca_probe` with no `sub esp`, and the array decay argument to `m403035(q, 0x64, &p, 0)` emits `lea ecx,[ebp-0xebf8]` (`0x46B8ED`).
- **Optimized blit-module code shape requires naked asm**: target `0x48C044` has `/Od`-style per-statement reloads and a dead `mov [ebp-0x10], ecx` `this` store, yet keeps `w`/`h` in `edx`/`ecx`, `px`/`py` in `esi`/`edi`, and uses `ebx` as scratch with prologue `sub esp,0x10; push ebx; push esi; push edi` (frame slots `p=-4, a=-8, b=-0xc, this=-0x10`). Neither VC6 `/Od` (frame `0x14`, `w`/`h` on stack) nor `/O1` (180B, no dead `this` store) reproduces it; matched with `__declspec(naked)` inline asm. Its callers `0x48C0FF`, `0x48C2BA`, `0x48C42D`, `0x48CF5A`, `0x48C9B5` are the `loop`/pixel-copy blitter family; treat that region as non-C/naked-asm territory.
