struct S48BC50 { void SetRectBounds(int, int, int, int); S48BC50* f(); };
S48BC50* S48BC50::f() { SetRectBounds(0, 0, 0, 0); return this; }

static int gA4848C2;
static char gB4848C2;
char f4848C2() { if (!gA4848C2) gB4848C2 = 1; return 1; }

static int t488260;
struct S488260 { void ConnectToGameNet(void*); int f(); };
int S488260::f() { ConnectToGameNet(&t488260); return 0; }

static unsigned char gFlag484BD1;
struct S484BD1 { void h(); void f(); };
void S484BD1::f() { if (gFlag484BD1) h(); gFlag484BD1 = 0; }

extern "C" __declspec(dllimport) int __stdcall WriteFile(void*, const void*, unsigned, unsigned*, void*);
extern "C" __declspec(dllimport) int __stdcall ReadFile(void*, void*, unsigned, unsigned*, void*);
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(void*, const char*, const char*, unsigned);

struct S48B7C1 { void* handle; int f(void* buf, unsigned n); };
int S48B7C1::f(void* buf, unsigned n) { unsigned written; return WriteFile(handle, buf, n, &written, 0); }

struct S48B7EA { void* handle; int f(void* buf, unsigned n); };
int S48B7EA::f(void* buf, unsigned n) { unsigned read; int r = ReadFile(handle, buf, n, &read, 0); return r; }

struct S48EF4B { char g0[0x60]; void* hwnd; char* g(int); int f(int a); };
int S48EF4B::f(int a) { return MessageBoxA(hwnd, g(a), "Error", 0); }

struct Rec48EF79 { char pad[0xc8]; int id; };
static Rec48EF79 gBase48EF79[2];
struct S48EF79 { Rec48EF79* f(int id); };
Rec48EF79* S48EF79::f(int id) { Rec48EF79* p = gBase48EF79; do { if (p->id == id) return p; p++; } while (p->id != 0); return p; }

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned);
extern "C" void __stdcall fnFade(int, int);

struct S41AAB1 { void g(); void h(int); void f(int a, int b); };
void S41AAB1::f(int a, int b) { g(); if (b == 0) h(a); }

struct S484999 { char g0[0xa]; unsigned fa; void f(); };
void S484999::f() { for (int i = fa >> 8; i > 0; i--) { fnFade(12, i); Sleep(3); } }

struct S484957 { char g0[0xa]; unsigned fa; void f(); };
void S484957::f() { for (unsigned i = 0; i <= fa >> 8; i++) { fnFade(12, i); Sleep(3); } }

struct C487A80 { void g(); };
struct S487A80 { char g0[0xa]; C487A80 sub; void h(int, int, unsigned short); S487A80* f(int a, int b, unsigned short c); };
S487A80* S487A80::f(int a, int b, unsigned short c) { sub.g(); h(a, b, c); return this; }

static int t497040;
extern "C" int __stdcall h497040(void*, void*);
struct S497040 { void g(); int f(); };
#pragma warning(disable: 4716)
int S497040::f() { int r = 0x80004005; g(); r = h497040(&t497040, this); }
#pragma warning(default: 4716)

static int gArr4898A7[5];
extern "C" void h4898A7(void*, int, unsigned);
struct S4898A7 { char g0[0x3f8]; char buf[1]; void g(int); void f(int i); };
void S4898A7::f(int i) { g(0); if (i < 5 && i > -1) h4898A7(buf, gArr4898A7[i], 2000); g(0); }

struct Rec41AAFE { unsigned short id; char name[0xc8]; };
static Rec41AAFE gBase41AAFE[2];
extern "C" int fnCmp41AAFE(const char*, const char*);
struct S41AAFE { unsigned short f(char* name); };
unsigned short S41AAFE::f(char* name) { Rec41AAFE* p = gBase41AAFE; while (p->id != 0x42) { if (fnCmp41AAFE(name, p->name) == 0) return p->id; p++; } return 0x42; }

extern "C" unsigned __cdecl fnStrlen(const char*);
extern "C" void* __cdecl fnMalloc(unsigned);
extern "C" void __cdecl fnStrcpy(void*, const char*);
extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char*, unsigned, unsigned, void*, unsigned, unsigned, void*);
struct S48B68E { void* handle; char* f4; void g(); void f(char* name); };
void S48B68E::f(char* name) { g(); f4 = (char*)fnMalloc(fnStrlen(name) + 1); fnStrcpy(f4, name); handle = CreateFileA(name, 0xC0000000, 0, 0, 4, 0x80, 0); }

extern "C" __declspec(dllimport) int __stdcall impPalA(void*);
extern "C" __declspec(dllimport) int __stdcall impPalB(void*, void*);
extern "C" __declspec(dllimport) int __stdcall impPalC(void*);
extern "C" __declspec(dllimport) int __stdcall impPalD(void*, void*);
struct S45EF2E { void* h0; void* f4; void* f8; void* fc; void* f10; void g(); void f(); };
void S45EF2E::f() { g(); if (!impPalA(f8)) { } else { impPalB(f8, f4); impPalC(h0); impPalD(f10, fc); } }

struct S45DF44 { char* ptr; char g4[4]; unsigned f8; unsigned fc; char* f(char c); };
char* S45DF44::f(char c) { char* p = ptr; while (*p != c) { if (*p++ == 0 || (unsigned)p > f8 + fc) return 0; } ptr = p; return p; }

struct S45E058 { char* ptr; char g4[4]; unsigned f8; unsigned fc; unsigned char g(char); char* f(); };
char* S45E058::f() { char* p = ptr; while (!g(*p)) { if (*p++ == 0 || (unsigned)p > f8 + fc) return 0; } if (p[-1] == '-') p--; ptr = p; return p; }

struct S45E352 { char* ptr; char* f4; char* g(); unsigned char h(char); bool f(char* out); };
bool S45E352::f(char* out) { f4 = ptr; ptr = g(); if (ptr != 0) { while (h(*ptr)) { *out++ = *ptr++; } *out = 0; return 1; } else { ptr = f4; return 0; } }

struct S45E3D3 { char* ptr; char* f4; char* g(); unsigned char h(char); bool f(char* out); };
bool S45E3D3::f(char* out) { f4 = ptr; ptr = g(); if (ptr != 0) { while (h(*ptr) || *ptr == '.' || *ptr == '\\') { *out++ = *ptr++; } *out = 0; return 1; } else { ptr = f4; return 0; } }

struct S45E11E { char* ptr; char* f4; char* g(); unsigned char h(char); bool f(int* out); };
bool S45E11E::f(int* out) { int neg = 0; f4 = ptr; ptr = g(); if (ptr != 0) { if (*ptr == '-') { neg = 1; ptr++; } *out = 0; while (h(*ptr)) { *out = *out * 10 + (unsigned char)*ptr - '0'; ptr++; } if (neg) *out *= -1; return 1; } else { ptr = f4; return 0; } }

extern "C" __declspec(dllimport) void* __stdcall CreateThread(void*, unsigned, unsigned(__stdcall*)(void*), void*, unsigned, unsigned*);
extern "C" __declspec(dllimport) int __stdcall GetExitCodeThread(void*, unsigned*);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern "C" __declspec(dllimport) void __stdcall impThr(void*);
unsigned __stdcall thrProc458E51(void*) { return 0; }
static int tThr;
struct S458E51 { char g0[0x9b]; void* handle; unsigned tid; int f(); };
int S458E51::f() { handle = CreateThread(0, 0, thrProc458E51, this, 0, &tid); impThr(&tThr); return handle != 0; }
struct S458E9F { char g0[0x9b]; void* handle; void f(); };
void S458E9F::f() { if (handle != 0) { unsigned ec; while (!GetExitCodeThread(handle, &ec)) { } CloseHandle(handle); impThr(&tThr); } handle = 0; }

extern "C" void __stdcall fnFreeS(void*);
struct S4527EF { char g0[0x34]; void* arr[12]; char g1[0x30]; unsigned short count; void f(); };
void S4527EF::f() { for (unsigned short i = 0; i < 12; i++) { if (arr[i] == 0) continue; fnFreeS(arr[i]); arr[i] = 0; count--; } }

struct St45EB39 { int m1(void*, int); int m2(void*, int); int m4(void*, int); int m6(void*, int); };
extern "C" unsigned __cdecl fnAlloc45EB39(unsigned);
struct S45EB39 { unsigned short w0; unsigned f2; unsigned f6; unsigned fa; void m3(unsigned short); int f(St45EB39* s); };
int S45EB39::f(St45EB39* s) { unsigned local; if (!(s->m1(this, 2) && s->m2(&local, 4))) return 0; m3(w0); if (!s->m4((void*)f6, w0 * 2)) return 0; f2 = local; fa = fnAlloc45EB39(f2); return s->m6((void*)fa, f2); }

struct StR { int m1(void*, int); int m3(void*, int); int m4(void*, int); int m5(void*, void*); };
extern "C" void* __cdecl fnRS(void*);
static int tRS1, tRS2;
struct S452877 { char g0[0x20]; unsigned short f20; unsigned short f22; void** f24; void* f28; void** f2c; void m2(unsigned short, unsigned short); void m6(StR*); void m7(void*); int f(StR* s); };
int S452877::f(StR* s) { unsigned local; s->m1(&f20, 2); s->m1(&f22, 2); m2(f20, f22); s->m3(f2c, f22 * 4); s->m3(f28, f22 * 2); for (unsigned short i = 0; i < f22; i++) { s->m4(&local, 4); if (local != 0) { f24[i] = fnRS(f2c[i]); s->m5(f24[i], f2c[i]); } } m6(s); m7(&tRS1); m7(&tRS2); return 1; }

struct Base4878E0 { Base4878E0(); ~Base4878E0(); };
struct S4878E0 : Base4878E0 { int field0; void h(char); S4878E0(char flag); };
S4878E0::S4878E0(char flag) : Base4878E0() { field0 = 0; h(flag); }

struct Base479850 { Base479850(); ~Base479850(); };
struct S479850 : Base479850 { int field0; void h(int, unsigned short, unsigned char); S479850(int a, unsigned short b, unsigned char c); };
S479850::S479850(int a, unsigned short b, unsigned char c) : Base479850() { field0 = 0; h(a, b, c); }

struct M487F90 { M487F90(); ~M487F90(); };
struct S487F90 { char g0[0x13c]; M487F90 m; void h(int, int, int, unsigned char); S487F90(int a, int b, int c, unsigned char d); };
S487F90::S487F90(int a, int b, int c, unsigned char d) { h(a, b, c, d); }

struct Local41AA50 { int x, y; Local41AA50(int); ~Local41AA50(); };
struct S41AA50 { void h(void*, int); S41AA50(int arg); };
S41AA50::S41AA50(int arg) { Local41AA50 local(arg); h(&local, 0); }

struct Local451526 { int x, y; Local451526(int); ~Local451526(); };
struct S451526 { char g0[0x30]; int f30; void g(); void h(void*); S451526(int arg); };
S451526::S451526(int arg) { g(); Local451526 local(arg); h(&local); f30 = 1; }

extern "C" int __cdecl fnSpr4848D9(char*, const char*, ...);
extern "C" void __stdcall fnA4848D9(void*);
extern "C" void* __stdcall fnB4848D9(char*, int, int);
extern "C" void __stdcall fnC4848D9(void*, void*, int);
extern "C" void __stdcall fnD4848D9(int, void*);
extern "C" void __stdcall fnE4848D9(int, int);
static char gFmt4848D9[4];
static void* gP14848D9;
static void* gP24848D9;
static int gOff4848D9;
void f4848D9(unsigned short a) { char buf[0x190]; fnSpr4848D9(buf, gFmt4848D9, a); if (gP14848D9 != 0) fnA4848D9(gP14848D9); gP24848D9 = fnB4848D9(buf, 0x29, 0); fnC4848D9(gP24848D9, &gOff4848D9, 0); fnD4848D9(0xc, gP24848D9); fnE4848D9(0xc, -1); }

struct Glob460715 { void g(void*); int h(); int k(); void p(); void q(void*); };
static Glob460715* gObj460715;
static int gOff460715;
struct S460715 { char g0[0x380]; int f380; void m(int, int); void n(); int f(); };
int S460715::f() { gObj460715->g(&gOff460715); m(gObj460715->h(), gObj460715->k()); n(); gObj460715->p(); if (f380 == 0) gObj460715->q(&gOff460715); return f380; }

struct VObj488373 { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15(); virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19(); virtual void a20(); virtual void a21(); virtual void a22(); virtual void a23(); virtual void a24(); virtual void a25(); virtual void a26(); virtual void a27(); virtual void a28(); virtual void a29(); virtual void a30(); virtual void a31(); virtual void a32(); virtual void a33(); virtual void a34(); virtual void a35(); virtual int target(int); };
static VObj488373* gObj488373;
struct S488373 { char g0[0x3f0]; int f3f0; void g(int); void f(int arg); };
void S488373::f(int arg) { g(0); f3f0 = 3; g(0); if (gObj488373->target(arg)) { g(0); f3f0 = 4; g(0); } }

struct KObj485AF2 { unsigned char m(); };
struct VObj485AF2 { virtual void v0(); virtual void v1(); virtual void v2(); };
struct GObj485AF2 { void g(void*); void h(); KObj485AF2* k(); };
static GObj485AF2* gP1485AF2;
static int gP2485AF2;
static VObj485AF2* gP3485AF2;
static int gOff485AF2;
struct ElseObj485AF2 { char fn(); };
static ElseObj485AF2 gElse485AF2;
char f485AF2() { if (gP1485AF2 != 0) { gP1485AF2->g(&gOff485AF2); gP1485AF2->h(); if (gP1485AF2->k()->m() == 0x19) { gP2485AF2 = 0; gP3485AF2->v2(); } return 0; } else { return gElse485AF2.fn(); } }

struct Rec45871D { unsigned short w; char pad[30]; };
static Rec45871D gArr145871D[4];
static Rec45871D gArr245871D[4];
static unsigned char gB45871D;
struct GA45871D { void h(); void k(unsigned short, unsigned short); void m(); void n(); void p(); };
static GA45871D* gA45871D;
struct GC45871D { void q(); };
static GC45871D* gC45871D;
extern "C" void __cdecl fn145871D(int);
extern "C" void g45871D();
struct S45871D { int f(int arg); };
int S45871D::f(int arg) { g45871D(); fn145871D(arg); gA45871D->h(); gA45871D->k(gArr145871D[gB45871D].w, gArr245871D[gB45871D].w); gA45871D->m(); gA45871D->n(); gA45871D->p(); if (gC45871D != 0) gC45871D->q(); return 1; }

struct G40E { void m(); };
static G40E gObj40E;
void f40ECCF() { gObj40E.m(); }
void f4223DF() { gObj40E.m(); }
void f485787() { gObj40E.m(); }
static G40E* gPtr413;
void f4139C0() { gPtr413->m(); }
void f43D3FF() { gPtr413->m(); }
extern "C" __declspec(dllimport) void __cdecl imp48B(int);
void f48BBCD(int a) { imp48B(a); }
void f48BBDF(int a) { imp48B(a); }

struct G43D { void m(int); };
static G43D* gPtr43D;
void f43D197(unsigned char a) { gPtr43D->m(a + 0x28); }
void f43D1B3(unsigned char a) { gPtr43D->m(a + 0x46); }
void f43D0D0(unsigned char a) { gPtr43D->m(a + 0x15e); }
void f43D0EE(unsigned char a) { gPtr43D->m(a + 0x8c); }
void f43D10C(unsigned char a) { gPtr43D->m(a + 0x208); }
void f43D12A(unsigned char a) { gPtr43D->m(a + 0x12c); }
void f43D148(unsigned char a) { gPtr43D->m(a + 0xfa); }
extern "C" void __stdcall g40E(void*, int, int, void*);
static int gA40E, gB40E;
void f40ECAA() { g40E(&gA40E, 0x698, 0x1d, &gB40E); }
void f4223BA() { g40E(&gA40E, 0x1eda, 0x29, &gB40E); }
void f45041A() { g40E(&gA40E, 0x63, 0xfe, &gB40E); }
struct G46E { void m(int, int); };
static G46E* gPtr46E;
void f46E25F(int a, int b) { gPtr46E->m(a, b); }
void f46E277(int a, int b) { gPtr46E->m(a, b); }

struct G413 { int m1(); int m2(unsigned char); };
static G413* gPtr413A;
static G413* gPtr413B;
static unsigned char gByte413;
int f413C91() { if (!gPtr413A->m1()) return 0; if (gPtr413B->m2(gByte413)) return 0; return 1; }
int f413CC7() { if (!gPtr413A->m1()) return 0; if (gPtr413B->m2(gByte413)) return 0; return 1; }
int f413CFD() { if (!gPtr413A->m1()) return 0; if (gPtr413B->m2(gByte413)) return 0; return 1; }

struct S4120A0 { unsigned char b0; int f(); };
int S4120A0::f() { return (b0 >= 14 && b0 <= 29) ? 1 : 0; }
struct S415E80 { unsigned char b0; int f(); };
int S415E80::f() { return (b0 >= 0x3e && b0 <= 0x3f) ? 1 : 0; }
struct G483 { unsigned char g(); };
int f48343D(G483* arg) { unsigned char c = arg->g(); if (c < 0x90) return 0; if (c >= 0x94) return 0; return 1; }
int f48347D(G483* arg) { unsigned char c = arg->g(); if (c < 0x94) return 0; if (c >= 0x98) return 0; return 1; }
int f4834BD(G483* arg) { unsigned char c = arg->g(); if (c < 0x98) return 0; if (c >= 0x9c) return 0; return 1; }

struct G4832 { int m1(void*, int); };
struct S48326D { char b; int f(G4832* arg); };
int S48326D::f(G4832* arg) { return (arg->m1(this, 1) && arg->m1(this + 1, 1)) ? 1 : 0; }
struct S4832B6 { char b; int f(G4832* arg); };
int S4832B6::f(G4832* arg) { return (arg->m1(this, 1) && arg->m1(this + 1, 1)) ? 1 : 0; }
struct S416030 { unsigned char b0; unsigned char m2(); int f(); };
int S416030::f() { return (b0 >= 0xab && b0 < 0xb0 && !m2()) ? 1 : 0; }
struct S4160C0 { unsigned char b0; unsigned char m2(); int f(); };
int S4160C0::f() { return (b0 >= 0xa6 && b0 < 0xab && !m2()) ? 1 : 0; }

struct G4196 { int m1(void*, int); };
struct S4196D2 { char pad[0x44]; int m2(void*); int f(G4196* arg); };
int S4196D2::f(G4196* arg) { if (!arg->m1((char*)this + 0x20, 0x20)) return 0; if (!arg->m1((char*)this + 0x40, 0x20)) return 0; return m2(arg); }
struct S426674 { char pad[0x34]; int m2(void*); int f(G4196* arg); };
int S426674::f(G4196* arg) { if (!arg->m1((char*)this + 0x20, 0x10)) return 0; if (!arg->m1((char*)this + 0x30, 0x10)) return 0; return m2(arg); }
struct S41F63F { char b[8]; int f(G4196* arg); };
int S41F63F::f(G4196* arg) { return (arg->m1(this, 2) && arg->m1((char*)this + 2, 2) && arg->m1((char*)this + 4, 8)) ? 1 : 0; }
struct S41F69D { char b[8]; int f(G4196* arg); };
int S41F69D::f(G4196* arg) { return (arg->m1(this, 2) && arg->m1((char*)this + 2, 2) && arg->m1((char*)this + 4, 8)) ? 1 : 0; }

extern "C" __declspec(dllimport) void __cdecl fn48A3(void*, void*, int);
extern "C" __declspec(dllimport) void __cdecl fn48A4(void*, void*, int, int);
struct S48A2E0 { char pad[0x56400]; void m1(int); void m2(void*); void f(int arg); };
void S48A2E0::f(int arg) { m1(1); fn48A3((char*)this + 0x4976a, (char*)this + 0x55f6a, arg); m2((char*)this + 0x4976a); m1(1); }
struct S48A333 { char pad[0x56400]; void m1(int); void m2(void*); void f(int arg); };
void S48A333::f(int arg) { m1(1); fn48A3((char*)this + 0x4976a, (char*)this + 0x56096, arg); m2((char*)this + 0x4976a); m1(1); }
struct S48A386 { char pad[0x56400]; void m1(int); void m2(void*); void f(int arg); };
void S48A386::f(int arg) { m1(1); fn48A3((char*)this + 0x4976a, (char*)this + 0x561c2, arg); m2((char*)this + 0x4976a); m1(1); }
struct S48A3D9 { char pad[0x56400]; void m1(int); void m2(void*); void f(int arg); };
void S48A3D9::f(int arg) { m1(1); fn48A3((char*)this + 0x4976a, (char*)this + 0x562ee, arg); m2((char*)this + 0x4976a); m1(1); }
struct S48A184 { char pad[0x56400]; void m1(int); void m2(void*); void f(int a1, int a2); };
void S48A184::f(int a1, int a2) { m1(1); fn48A4((char*)this + 0x4976a, (char*)this + 0x55aba, a1, a2); m2((char*)this + 0x4976a); m1(1); }
struct S48A1DB { char pad[0x56400]; void m1(int); void m2(void*); void f(int a1, int a2); };
void S48A1DB::f(int a1, int a2) { m1(1); fn48A4((char*)this + 0x4976a, (char*)this + 0x55e3e, a1, a2); m2((char*)this + 0x4976a); m1(1); }
struct S48A232 { char pad[0x56400]; void m1(int); void m2(void*); void f(int a1, int a2); };
void S48A232::f(int a1, int a2) { m1(1); fn48A4((char*)this + 0x4976a, (char*)this + 0x55d12, a1, a2); m2((char*)this + 0x4976a); m1(1); }
struct S48A289 { char pad[0x56400]; void m1(int); void m2(void*); void f(int a1, int a2); };
void S48A289::f(int a1, int a2) { m1(1); fn48A4((char*)this + 0x4976a, (char*)this + 0x55be6, a1, a2); m2((char*)this + 0x4976a); m1(1); }

struct G4215 { int m1(unsigned short); int m3(unsigned short, unsigned char); };
static G4215* gPtr4215;
struct S4215B1 { unsigned char b0; char pad[0x13]; unsigned short w14; int m2(int); void m4(int, int); int f(); };
int S4215B1::f() { if (w14 == 0xffff) return 0; if (!m2(gPtr4215->m1(w14))) { gPtr4215->m3(w14, b0); w14 = 0xffff; return 0; } m4(1, 0xc8); return 1; }
struct S42162B { unsigned char b0; char pad[0x13]; unsigned short w14; int m2(int); void m4(int, int); int f(); };
int S42162B::f() { if (w14 == 0xffff) return 0; if (!m2(gPtr4215->m1(w14))) { gPtr4215->m3(w14, b0); w14 = 0xffff; return 0; } m4(1, 0xc8); return 1; }
static int gX4196, gY4196;
struct S419660 { char pad[0x44]; int m2(void*); void m3(void*); int f(G4196* arg); };
int S419660::f(G4196* arg) { if (!arg->m1((char*)this + 0x20, 0x20)) return 0; if (!arg->m1((char*)this + 0x40, 0x20)) return 0; if (!m2(arg)) return 0; m3(&gX4196); m3(&gY4196); return 1; }
struct S426602 { char pad[0x34]; int m2(void*); void m3(void*); int f(G4196* arg); };
int S426602::f(G4196* arg) { if (!arg->m1((char*)this + 0x20, 0x10)) return 0; if (!arg->m1((char*)this + 0x30, 0x10)) return 0; if (!m2(arg)) return 0; m3(&gX4196); m3(&gY4196); return 1; }
struct Base449620 { Base449620(); ~Base449620(); };
struct S449620 : Base449620 { int field0; void h(int, unsigned short); S449620(int a, unsigned short b); };
S449620::S449620(int a, unsigned short b) : Base449620() { field0 = 0; h(a, b); }
struct Base472660 { Base472660(); ~Base472660(); };
struct S472660 : Base472660 { int field0; void h(int, unsigned short); S472660(int a, unsigned short b); };
S472660::S472660(int a, unsigned short b) : Base472660() { field0 = 0; h(a, b); }
struct Base479980 { Base479980(); ~Base479980(); };
struct S479980 : Base479980 { int field0; void h(int, unsigned short); S479980(int a, unsigned short b); };
S479980::S479980(int a, unsigned short b) : Base479980() { field0 = 0; h(a, b); }
struct Base435A50 { Base435A50(); ~Base435A50(); };
struct S435A50 : Base435A50 { int field0; void h(int, unsigned char); S435A50(int a, unsigned char b); };
S435A50::S435A50(int a, unsigned char b) : Base435A50() { field0 = 0; h(a, b); }
struct Base487C00 { Base487C00(); ~Base487C00(); };
struct S487C00 : Base487C00 { int field0; void h(int, unsigned char); S487C00(int a, unsigned char b); };
S487C00::S487C00(int a, unsigned char b) : Base487C00() { field0 = 0; h(a, b); }
struct Base472080 { Base472080(); ~Base472080(); };
struct S472080 : Base472080 { int field0; void h(int, unsigned short, int, unsigned char, unsigned char); S472080(int a, unsigned short b, int c, unsigned char d, unsigned char e); };
S472080::S472080(int a, unsigned short b, int c, unsigned char d, unsigned char e) : Base472080() { field0 = 0; h(a, b, c, d, e); }
struct Base4795C0 { Base4795C0(); ~Base4795C0(); };
struct S4795C0 : Base4795C0 { int field0; void h(int, unsigned short, int, unsigned char, unsigned char); S4795C0(int a, unsigned short b, int c, unsigned char d, unsigned char e); };
S4795C0::S4795C0(int a, unsigned short b, int c, unsigned char d, unsigned char e) : Base4795C0() { field0 = 0; h(a, b, c, d, e); }
struct Base448DD0 { Base448DD0(); ~Base448DD0(); };
struct S448DD0 : Base448DD0 { int field0; void h(int, unsigned short, int, unsigned char, unsigned short, unsigned char); S448DD0(int a, unsigned short b, int c, unsigned char d, unsigned short e, unsigned char f); };
S448DD0::S448DD0(int a, unsigned short b, int c, unsigned char d, unsigned short e, unsigned char f) : Base448DD0() { field0 = 0; h(a, b, c, d, e, f); }
struct Base448F30 { Base448F30(); ~Base448F30(); };
struct S448F30 : Base448F30 { int field0; void h(int, unsigned short, int, unsigned char, unsigned short, unsigned char); S448F30(int a, unsigned short b, int c, unsigned char d, unsigned short e, unsigned char f); };
S448F30::S448F30(int a, unsigned short b, int c, unsigned char d, unsigned short e, unsigned char f) : Base448F30() { field0 = 0; h(a, b, c, d, e, f); }
struct SubA471 { char p[0xc]; SubA471(); ~SubA471(); };
struct SubB471 { SubB471(); ~SubB471(); };
struct S471F70 { char pad[0x14]; SubA471 a; SubB471 b; void m3(int); S471F70(int arg); };
S471F70::S471F70(int arg) { m3(arg); }
struct S472DD0 { char pad[0x14]; SubA471 a; SubB471 b; void m3(int); S472DD0(int arg); };
S472DD0::S472DD0(int arg) { m3(arg); }
struct G473 { int g(); };
static G473* gPtr473;
struct Base47340E { Base47340E(); ~Base47340E(); };
struct S47340E : Base47340E { int field0; void h(int, unsigned short, int, unsigned short, unsigned char, unsigned char); S47340E(int a, unsigned short b, unsigned short c, unsigned char d, unsigned char e); };
S47340E::S47340E(int a, unsigned short b, unsigned short c, unsigned char d, unsigned char e) : Base47340E() { field0 = 0; h(a, b, gPtr473->g(), c, d, e); }
struct Base473ADE { Base473ADE(); ~Base473ADE(); };
struct S473ADE : Base473ADE { int field0; void h(int, unsigned short, int, unsigned short, unsigned char, unsigned char); S473ADE(int a, unsigned short b, unsigned short c, unsigned char d, unsigned char e); };
S473ADE::S473ADE(int a, unsigned short b, unsigned short c, unsigned char d, unsigned char e) : Base473ADE() { field0 = 0; h(a, b, gPtr473->g(), c, d, e); }
void fn494(int);
struct S4947A5 { char pad[0x20]; int field20; void m(); void f(); };
void S4947A5::f() { if (field20 != 0) { int t = field20; fn494(t); } m(); }
struct S494E75 { char pad[0x20]; int field20; void m(); void f(); };
void S494E75::f() { if (field20 != 0) { int t = field20; fn494(t); } m(); }
struct S473486 { void m0(); void m1(int, unsigned short, unsigned char, int); void m2(unsigned char); void m3(int); void f(int, unsigned short, int, unsigned char, unsigned char); };
void S473486::f(int a1, unsigned short a2, int a3, unsigned char a4, unsigned char a5) { m0(); m1(a1, a2, a4, 0); m2(a5); m3(a3); }
struct S473B56 { void m0(); void m1(int, unsigned short, unsigned char, int); void m2(unsigned char); void m3(int); void f(int, unsigned short, int, unsigned char, unsigned char); };
void S473B56::f(int a1, unsigned short a2, int a3, unsigned char a4, unsigned char a5) { m0(); m1(a1, a2, a4, 0); m2(a5); m3(a3); }
struct VObj489621 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void target(); };
static VObj489621* gPtr489621;
struct S489621 { void m1(int); void f(); };
void S489621::f() { m1(6); if (gPtr489621 != 0) gPtr489621->target(); m1(6); }
struct VObj489659 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void target(); };
static VObj489659* gPtr489659;
struct S489659 { void m1(int); void f(); };
void S489659::f() { m1(6); if (gPtr489659 != 0) gPtr489659->target(); m1(6); }
struct L494 { int a, b, c, d; L494(); };
struct P494 { int a, b, c, d; };
struct A494 { void fn(L494*, unsigned short); };
struct S4945CE { char pad[0x20]; unsigned short field20; L494* m1(P494* out); void f(A494* a1); };
void S4945CE::f(A494* a1) { L494 obj1; P494 obj2; obj1 = *m1(&obj2); a1->fn(&obj1, field20); }
struct S49468B { char pad[0x20]; unsigned short field20; L494* m1(P494* out); void f(A494* a1); };
void S49468B::f(A494* a1) { L494 obj1; P494 obj2; obj1 = *m1(&obj2); a1->fn(&obj1, field20); }
struct G47C { int m1(); int m2(); int m3(); int m4(); unsigned char m5(); int m6(unsigned char); int m7(); };
static unsigned char gByte47C, gByte247C;
int f47C110(G47C* a1) { if (!a1->m1()) return 0; if (!a1->m2()) return 0; if (a1->m3()) return 0; if (a1->m4() && a1->m5() == gByte47C) return 0; if (a1->m6(gByte247C)) return 0; if (a1->m7()) return 0; return 1; }
int f47C19A(G47C* a1) { if (!a1->m1()) return 0; if (!a1->m2()) return 0; if (a1->m3()) return 0; if (a1->m4() && a1->m5() == gByte47C) return 0; if (a1->m6(gByte247C)) return 0; if (a1->m7()) return 0; return 1; }
struct Sub475 { unsigned short m1(); };
struct S47551F { char pad[0x47]; unsigned short field47; char pad2[4]; Sub475 sub; unsigned short f(); };
unsigned short S47551F::f() { if (!(unsigned char)sub.m1()) return 0xffff; for (unsigned short i = 0; i < field47; i++) { if (!(unsigned char)sub.m1()) return 0xffff; } return sub.m1(); }
struct S476263 { char pad[0x47]; unsigned short field47; char pad2[4]; Sub475 sub; unsigned short f(); };
unsigned short S476263::f() { if (!(unsigned char)sub.m1()) return 0xffff; for (unsigned short i = 0; i < field47; i++) { if (!(unsigned char)sub.m1()) return 0xffff; } return sub.m1(); }
struct Sub496 { int m1(); };
struct S49653A { char pad[0x20]; Sub496 sub; int f(unsigned short a1); };
int S49653A::f(unsigned short a1) { if (!(unsigned char)sub.m1()) return 0; while (a1 > 0) { a1--; if (!(unsigned char)sub.m1()) return 0; } return sub.m1(); }
struct S496705 { char pad[0x14]; Sub496 sub; int f(unsigned short a1); };
int S496705::f(unsigned short a1) { if (!(unsigned char)sub.m1()) return 0; while (a1 > 0) { a1--; if (!(unsigned char)sub.m1()) return 0; } return sub.m1(); }
struct S496767 { char pad[0x14]; Sub496 sub; int f(unsigned short a1); };
int S496767::f(unsigned short a1) { if (!(unsigned char)sub.m1()) return 0; while (a1 > 0) { a1--; if (!(unsigned char)sub.m1()) return 0; } return sub.m1(); }
void fn475(int);
struct Sub475B { unsigned short m1(); int m2(); int m3(); };
struct S475BC0 { char pad[0x45]; unsigned short f45; unsigned short f47; char gap[2]; unsigned short f4b; Sub475B sub; void m4(); void f(); };
void S475BC0::f() { if ((unsigned char)sub.m1()) { do { if (sub.m2()) fn475(sub.m3()); } while ((unsigned char)sub.m1()); } sub.m1(); f4b = 0; f45 = 0; f47 = 0; m4(); }
struct S476CFB { char pad[0x45]; unsigned short f45; unsigned short f47; char gap[2]; unsigned short f4b; Sub475B sub; void m4(); void f(); };
void S476CFB::f() { if ((unsigned char)sub.m1()) { do { if (sub.m2()) fn475(sub.m3()); } while ((unsigned char)sub.m1()); } sub.m1(); f4b = 0; f45 = 0; f47 = 0; m4(); }
void fnA(); void fnB();
void f407614() { fnA(); fnB(); }
struct G47C3 { void m(int); };
void f47C3D8(G47C3* a1) { a1->m(2); }
static int g407600; void fnC();
void f407600() { g407600 = 0; fnC(); }
struct G43Da { void m(unsigned char); }; static G43Da* gPtr43Da;
void f43D219(unsigned char a1) { gPtr43Da->m(a1); }
struct G43Dw { void m(unsigned short); }; static G43Dw* gPtr43Dw;
void f43D166(unsigned short a1) { gPtr43Dw->m(a1); }
static int g450435; struct G4504 { void m(int*, int); };
void f450435(G4504* a1) { a1->m(&g450435, 0x623a); }
struct G4076 { void m1(int); void m2(int); void m3(int); void m4(int); void m5(int); void m6(int); void m7(int); void m8(int); void m9(int); void m10(int); void m11(int); void m12(int); };
static G4076* gPtr4076;
void f407623(int a1) { gPtr4076->m1(a1); gPtr4076->m2(a1); gPtr4076->m3(a1); gPtr4076->m4(a1); gPtr4076->m5(a1); gPtr4076->m6(a1); gPtr4076->m7(a1); gPtr4076->m8(a1); gPtr4076->m9(a1); gPtr4076->m10(a1); gPtr4076->m11(a1); gPtr4076->m12(a1); }
struct G43Dm { void m(int); }; static G43Dm* gPtr43Dm;
void f43D1CF(int a1) { gPtr43Dm->m(a1 & 0xffff); }
struct G43Dn { void m(int); }; static G43Dn* gPtr43Dn;
void f43D17B(int a1) { gPtr43Dn->m((unsigned char)a1 + 1); }
struct Ret47C { void m2(); };
struct G47C3b { Ret47C* m1(int, int); }; static G47C3b* gPtr47C3b;
void f47C3BB(int a1) { gPtr47C3b->m1(a1, 0)->m2(); }
void f47C3E7(int a1) { gPtr47C3b->m1(a1, 1)->m2(); }
struct G4139 { int m1(); int m2(); }; static G4139* gPtr4139;
int f4139D0() { if (!gPtr4139->m1()) return 0; return gPtr4139->m2(); }
void fn479(int, int, int);
void f479B10(int a1, int a2, int a3) { fn479(a1, a2, a3); }
struct G4972 { void m(int, int); };
int __stdcall f497210(int a1, int a2, int a3, int a4, G4972* a5) { a5->m(a1, a2); return 1; }
static int (__stdcall *gFn48B)(int, int);
struct S48B75B { int field0; int f(); };
int S48B75B::f() { int t = gFn48B(field0, 0); if (t == -1) return 0; return t; }
struct A4956 { int field0; int field4; };
struct S495606 { int field0; char pad[0x14]; unsigned short field18; void f(unsigned short a1, A4956* a2); };
void S495606::f(unsigned short a1, A4956* a2) { int t = a2->field4; field0 = t; field18 = a1; }
struct S4894E4 { char pad[0x3f4]; int field3f4; void m1(int); int f(); };
int S4894E4::f() { m1(0); int t = field3f4; m1(0); return t; }
static int g40ECa, g40ECb;
struct G40EC { int m1(int*, int); int m2(int*, int); };
int f40ECDE(G40EC* a1) { if (!a1->m1(&g40ECa, 0x834)) return 0; return a1->m2(&g40ECb, 0xbf38); }
struct S489392 { char pad[0x3d416]; int field3d416; void m1(int); int f(); };
int S489392::f() { int t = 0; m1(5); t = field3d416; m1(5); return t; }
struct S489691 { char pad[0x56866]; int field56866; void m1(int); int f(); };
int S489691::f() { int t = -1; m1(6); t = field56866; m1(6); return t; }
struct A420 { void m1(char*, char*); };
struct S420B86 { void m2(char, char, int, int); void f(A420* a1); };
void S420B86::f(A420* a1) { char b1, b2; a1->m1(&b2, &b1); m2(b2, b1, 1, 1); }
struct S420BB9 { void m2(char, char, int, int); void f(A420* a1); };
void S420BB9::f(A420* a1) { char b1, b2; a1->m1(&b2, &b1); m2(b2, b1, 1, 0); }
struct S48D1A1 { char pad[4]; unsigned short field4; char* field6; void f(int a1, int a2, unsigned char a3); };
void S48D1A1::f(int a1, int a2, unsigned char a3) { field6[(a1 & 0xffff) + (a2 & 0xffff)*field4] = a3; }
struct Rec4188 { int field0; char pad[0x5f]; };
static Rec4188 gArr4188[4];
struct S4188D9 { unsigned char m1(); int f(); };
int S4188D9::f() { unsigned char t = m1(); if (t == 0xff) return 0; return gArr4188[t].field0; }

static int g407F49_1, g407F49_2, g407F49_3, g407F49_4, g407F49_5, g407F49_6, g407F49_7, g407F49_8, g407F49_9, g407F49_10, g407F49_11, g407F49_12, g407F49_13, g407F49_14, g407F49_15;
void f407F49()
{
    g407F49_1 = 0;
    g407F49_2 = 0;
    g407F49_3 = 0;
    g407F49_4 = 0;
    g407F49_5 = 0;
    g407F49_6 = 0;
    g407F49_7 = 0;
    g407F49_8 = 0;
    g407F49_9 = 0;
    g407F49_10 = 0;
    g407F49_11 = 0;
    g407F49_12 = 0;
    g407F49_13 = 0;
    g407F49_14 = 0;
    g407F49_15 = 0;
}

struct S48B670 { int field0; int field4; void f(); };
void S48B670::f() { field0 = 0; field4 = 0; }

extern "C" __declspec(dllimport) int __stdcall DeleteFileA(const char*);
extern "C" void __cdecl rtlFree(void*);
struct S48B6F5 { void* field0; void* field4; unsigned m75b(); void m670(); void f(); };
void S48B6F5::f()
{
    if ((m75b() > 0) != 0) {
        CloseHandle(field0);
    } else {
        CloseHandle(field0);
        DeleteFileA((const char*)field4);
    }
    if (field4) rtlFree(field4);
    m670();
}

extern "C" char __stdcall fnIsPlaying451868(int);
extern "C" void __stdcall fnFree451868(void*);
struct S451868 { char g0[0x34]; void* arr[12]; char g1[0x30]; unsigned short count; void f(); };
void S451868::f()
{
    int dummy;
    for (unsigned short i = 0; i < 12; i++) {
        if (!arr[i]) continue;
        if (!(char)fnIsPlaying451868(i)) {
            fnFree451868(arr[i]);
            arr[i] = 0;
            count--;
            continue;
        }
    }
}

struct G495 { int a; };
struct G16 { int a[4]; };
static G495 gGuid495BC0 = { 0 };
static void* gVt495BC0[4];

struct IDP {
    virtual long __stdcall Initialize(const G495* guid, void* p) = 0;
    virtual long __stdcall v1() = 0;
    virtual long __stdcall Release() = 0;
    virtual long __stdcall v3() = 0;
    virtual long __stdcall v4() = 0;
    virtual long __stdcall v5() = 0;
    virtual long __stdcall CreatePlayer(void* id, void* name, int a2, int a3, int a4, int flag) = 0;
    virtual long __stdcall v7() = 0;
    virtual long __stdcall v8() = 0;
    virtual long __stdcall DeletePlayer(int id) = 0;
    virtual long __stdcall v10() = 0;
    virtual long __stdcall v11() = 0;
    virtual long __stdcall v12() = 0;
    virtual long __stdcall v13() = 0;
    virtual long __stdcall v14() = 0;
    virtual long __stdcall v15() = 0;
    virtual long __stdcall v16() = 0;
    virtual long __stdcall v17() = 0;
    virtual long __stdcall v18() = 0;
    virtual long __stdcall v19() = 0;
    virtual long __stdcall v20() = 0;
    virtual long __stdcall v21() = 0;
    virtual long __stdcall GetName(void* id, void* out) = 0;
    virtual long __stdcall v23() = 0;
    virtual long __stdcall Open(void* desc, int flags) = 0;
};

extern "C" long __stdcall dpCreate495BC0(const G495* guid, IDP** pp, void* unk);

struct Rec495 { int id; char msg[0x12c]; };
static Rec495 g495Table[51];

struct S495DD8 { char g0[0x30]; int field30; void* field34; void f(const char* s); };
struct S495CFE { void m(); };
struct S495D74 { char g0[0x34]; void* field34; long field38; long field3c; void m(); };

struct S495BC0 {
    void* vt;
    char guid[0x10];
    char g14[0x24];
    long hr;
    long f3c;
    char g40[4];
    void f(const G495*);
};

void S495BC0::f(const G495* lpGuid)
{
    IDP* p = 0;
    ((S495CFE*)this)->m();
    vt = &gVt495BC0;
    hr = dpCreate495BC0(lpGuid, &p, 0);
    if (hr == 0) {
        hr = p->Initialize(&gGuid495BC0, (char*)this + 4);
        if (hr != 0)
            ((S495D74*)this)->m();
        p->Release();
    } else {
        ((S495D74*)this)->m();
    }
}

void S495D74::m()
{
    field3c = field38;
    Rec495* r = g495Table;
    while (r->msg[0] != '@') {
        if (field3c == r->id) {
            ((S495DD8*)this)->f(r->msg);
            return;
        }
        r++;
    }
    ((S495DD8*)this)->f("DPlay-Error: Unknown Error.");
}

extern "C" void __cdecl free495(void*);
extern "C" unsigned __cdecl strlen495(const char*);
extern "C" void* __cdecl malloc495(unsigned);
extern "C" void* __cdecl memcpy495(void*, const void*, unsigned);
extern "C" void __cdecl strcpy495(void*, const char*);
extern "C" void* __cdecl memset495(void*, int, unsigned);
extern "C" char* __cdecl strdup495(const char*);

void S495DD8::f(const char* s)
{
    if (field34 != 0) {
        free495(field34);
        field34 = 0;
    }
    if (strlen495(s) > 0) {
        field34 = malloc495(strlen495(s) + 1);
        if (field34 != 0) {
            strcpy495(field34, s);
            field30 = 1;
        }
    }
}

struct DPNAME495 { unsigned size; unsigned flags; char* shortName; char* longName; };

struct S495EBC {
    void* field0;
    IDP* field4;
    void* field8;
    char gc[0x20];
    int f2c;
    char g30[8];
    long hr;
    long f3c;
    int f(int a1, int a2, int a3, int a4, int a5);
};

int S495EBC::f(int a1, int a2, int a3, int a4, int a5)
{
    DPNAME495 name;
    memset495(&name, 0, 0x10);
    name.size = 0x10;
    name.shortName = (char*)a1;
    if (a5 != 0) {
        hr = field4->CreatePlayer((char*)this + 0xc, &name, a2, a3, a4, 0x100);
    } else {
        hr = field4->CreatePlayer((char*)this + 0xc, &name, a2, a3, a4, 0);
    }
    if (hr != 0) {
        ((S495D74*)this)->m();
        return 0;
    }
    return 1;
}

struct S4961DC {
    void* field0;
    IDP* field4;
    char* field8;
    char g0c[0x2c];
    long hr;
    long f3c;
    int f();
};

int S4961DC::f()
{
    char* p = 0;
    if (field8 != 0) {
        free495(field8);
        field8 = 0;
    }
    hr = field4->GetName(0, &p);
    if (hr == 0x8877001e) {
        field8 = strdup495(p);
        if (field8 == 0)
            return 0;
        hr = field4->GetName(field8, &p);
        if (hr != 0) {
            ((S495D74*)this)->m();
            return 0;
        }
    }
    return 1;
}

struct DPSESSION495 {
    unsigned dwSize;
    unsigned dwFlags;
    char guidInstance[0x10];
    char guidApplication[0x10];
    unsigned maxPlayers;
    unsigned curPlayers;
    char* sessionName;
    char* password;
    unsigned retryAce;
    unsigned user1;
    unsigned user2;
    unsigned user3;
    unsigned user4;
    unsigned pad;
};

struct S495FD2 {
    void* field0;
    IDP* field4;
    void* field8;
    char gc[0x20];
    int f2c;
    char g30[8];
    long hr;
    long f3c;
    int f(int a1, int a2, int a3, int a4);
};

int S495FD2::f(int a1, int a2, int a3, int a4)
{
    DPSESSION495 desc;
    memset495(&desc, 0, 0x50);
    desc.dwSize = 0x50;
    desc.dwFlags = 0x444;
    desc.maxPlayers = a3;
    desc.sessionName = (char*)a1;
    desc.password = (char*)a4;
    if (field0 != 0) {
        *(G16*)desc.guidApplication = *(G16*)field0;
    }
    hr = field4->Open(&desc, 2);
    if (hr != 0) {
        ((S495D74*)this)->m();
        return 0;
    }
    ((S4961DC*)this)->f();
    f2c = 1;
    return ((S495EBC*)this)->f(a2, 0, 0, 0, 1);
}

struct F495 { int x; int flags; };

struct S49608E {
    void* field0;
    IDP* field4;
    void* field8;
    int fieldc;
    char g10[0x1c];
    int f2c;
    char g30[8];
    long hr;
    long f3c;
    int f(void* a1, int a2);
};

int S49608E::f(void* a1, int a2)
{
    void* p = malloc495(0x10);
    memcpy495(p, a1, 0x10);
    DPSESSION495 desc;
    memset495(&desc, 0, 0x50);
    desc.dwSize = 0x50;
    desc.password = (char*)a2;
    if (p != 0) {
        *(G16*)desc.guidInstance = *(G16*)p;
    }
    if (field0 != 0) {
        *(G16*)desc.guidApplication = *(G16*)field0;
    }
    hr = field4->Open(&desc, 1);
    if (hr != 0) {
        ((S495D74*)this)->m();
        return 0;
    }
    if (((S4961DC*)this)->f() == 0) {
        field4->DeletePlayer(fieldc);
        return 0;
    }
    if ((((F495*)field8)->flags & 0x400) == 0) {
        field4->DeletePlayer(fieldc);
        return 0;
    }
    f2c = 0;
    return 1;
}

struct Rec46E { int f0; char pad[0x3e]; };
static Rec46E gArr46E[6];
static unsigned char gCount46E;
extern "C" __declspec(dllimport) unsigned __stdcall GetTickCount();
extern "C" void __cdecl srand46E(unsigned);
extern "C" int __cdecl rand46E();
struct S46E138 { void f(); };
void S46E138::f()
{
    unsigned char buf[6];
    unsigned short i;
    unsigned short r;
    srand46E(GetTickCount());
    for (i = 0; i < 6; i++) buf[i] = 0xff;
    for (i = 0; i < gCount46E; i++) buf[i] = (unsigned char)i;
    for (i = 0; i < 6; i++) {
        if (gArr46E[i].f0 != 0) {
            while (1) {
                r = rand46E() % gCount46E;
                if (buf[r] != 0xff) {
                    *(char*)&gArr46E[i].f0 = buf[r];
                    buf[r] = 0xff;
                    break;
                }
            }
        }
    }
}

struct Obj449 { char d[8]; Obj449(void*); };
static int gArg449;
struct Glob449 { int m3(int); };
static Glob449* gObj449;
struct S449E40 {
    G16 guid;
    char pad10[4];
    int field14;
    int field18;
    int field1c;
    int field20;
    char pad24[4];
    int field28;
    char pad2c[0x20];
    Obj449* field4c;
    Obj449* field50;
    Obj449* field54;
    void init();
    int m1();
    int m2();
    void f(int a1);
};
void S449E40::f(int a1)
{
    init();
    *(G16*)this = *(G16*)a1;
    field1c = m1();
    field14 = field1c;
    field20 = m2();
    field18 = field20;
    field4c = new Obj449(&gArg449);
    field50 = new Obj449(&gArg449);
    field54 = new Obj449(&gArg449);
    field28 = gObj449->m3(5);
}

struct MapObj407 { char d[0x14]; MapObj407(int); MapObj407(int, int, int); };
static MapObj407* gA407;
static MapObj407* gB407;
struct Obj407 { char d[8]; Obj407(void*); ~Obj407(); };
static int gArg407;
extern "C" void __cdecl init407();
extern "C" void __cdecl someFunc407();
extern "C" void __cdecl someFunc407b();
void __cdecl func407(void*);
void f4074D0(int a1)
{
    init407();
    if (a1 != 0) {
        gA407 = new MapObj407(a1);
    } else {
        gB407 = new MapObj407(0x60, 0x60, 0);
    }
    someFunc407();
    {
        Obj407 o1(&gArg407);
        func407(&o1);
    }
    {
        Obj407 o2(&gArg407);
        func407(&o2);
    }
    someFunc407b();
}

extern "C" __declspec(dllimport) int __cdecl sprintf486(char*, const char*, int);
static char gFmt486[] = "%s";
static int gVal486;
struct Glob486 { void methodA(); };
static Glob486* gObj486;
extern "C" void __cdecl someFunc486();
extern "C" void __cdecl someFunc486b();
struct VideoObj486 { char d[0x4f0]; VideoObj486(void*, int, int, int); ~VideoObj486(); int method2(); void method3(int); };
int f486A50(int a1)
{
    char buf[0x2848];
    sprintf486(buf, gFmt486, a1);
    gObj486->methodA();
    someFunc486();
    Sleep(100);
    {
        VideoObj486 obj(buf, 0, 0x50, 1);
        if (obj.method2() != 0) {
            obj.method3(gVal486);
        }
    }
    someFunc486b();
    Sleep(100);
    return 1;
}

struct B4880A0
{
    B4880A0();
    ~B4880A0();
    void method(int);
    virtual void bv();
};

struct I4880A0
{
    virtual void v0();
    virtual void v1(int, int, char*, int, int);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46(void*);
};

static I4880A0* gConn4880A0;
extern "C" __declspec(dllimport) int __stdcall Fsgs_Startup();
extern "C" __declspec(dllimport) char* __stdcall Fsgs_QueryInterfaceName();
extern "C" __declspec(dllimport) int __stdcall Fsgs_QueryInterfaceVersion();
extern "C" __declspec(dllimport) int __cdecl Fsgs_QueryInterface(I4880A0**, int, int);
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);
extern "C" void* __cdecl memset(void*, int, unsigned);
extern "C" char* __cdecl strncpy(char*, const char*, unsigned);
extern "C" char* __cdecl strcpy(char*, const char*);

struct S4880A0 : B4880A0
{
    S4880A0(int);
};

S4880A0::S4880A0(int a2)
{
    memset((char*)this + 4, 0, 0x56872);
    *(int*)((char*)this + 0x56866) = -1;
    for (int i = 0; i < 7; i++)
        InitializeCriticalSection((char*)this + 0xddc + i * 0x18);
    *(int*)((char*)this + 0x15a75) = 0;
    ((int*)this)[252] = 0;
    ((int*)this)[754] = 7;
    ((int*)this)[755] = 7;
    ((int*)this)[756] = 7;
    ((int*)this)[757] = 7;
    ((int*)this)[253] = 0;
    strcpy((char*)this + 0x3f8, "Doing nothing");
    ((int*)this)[758] = a2;
    Fsgs_Startup();
    Sleep(0x7d0);
    strncpy((char*)this + 4, Fsgs_QueryInterfaceName(), 0x3e8);
    ((int*)this)[251] = Fsgs_QueryInterfaceVersion();
    if (Fsgs_QueryInterface(&gConn4880A0, 0, 0))
        method(1);
    else
    {
        // big endian, "JMKM" "Joy Media Knights & Merchants"
        gConn4880A0->v1(0x4a4d4b4d, ((int*)this)[758], "NOCDKEY", 0, 4);
        gConn4880A0->v46(this);
    }
}

struct T484BF6 { int rel(int); };
struct G484BF6 { void m(int); void n(); };
static G484BF6* g484BF6a;
static T484BF6* g484BF6b;
static T484BF6* g484BF6c;
static T484BF6* g484BF6d;
static G484BF6 gObj484BF6;
void cb484BF6();
void f484BF6()
{
    g484BF6a->m((int)cb484BF6);
    gObj484BF6.n();
    if (g484BF6a) { T484BF6* t2; { T484BF6* t = (T484BF6*)g484BF6a; t2 = t; } t2 ? t2->rel(1) : 0; }
    if (g484BF6b) { T484BF6* t2; { T484BF6* t = g484BF6b; t2 = t; } t2 ? t2->rel(1) : 0; }
    if (g484BF6c) { T484BF6* t2; { T484BF6* t = g484BF6c; t2 = t; } t2 ? t2->rel(1) : 0; }
    g484BF6a = 0;
    g484BF6b = 0;
    if (g484BF6d) { T484BF6* t2; { T484BF6* t = g484BF6d; t2 = t; } t2 ? t2->rel(1) : 0; }
    g484BF6d = 0;
    g484BF6c = 0;
}

struct S4124DC
{
    char pad[8];
    int f8;
    int fc;
    char* m(char, char);
    void f();
};

void S4124DC::f()
{
    unsigned j, i;
    char* p;
    for (j = 1; j < fc - 1; j++)
        for (i = 1; i < f8 - 1; i++)
            m(i, j);
    for (j = 0; j < fc; j++)
    {
        p = m(0, j);
        p[1] = 0;
        p = m(f8 - 1, j);
        p[1] = 0;
    }
    for (j = 0; j < f8; j++)
    {
        p = m(j, 0);
        p[1] = 0;
        p = m(j, fc - 1);
        p[1] = 0;
    }
}

struct S41EF60
{
    char pad[6];
    unsigned char f6;
    int m();
};

int S41EF60::m()
{
    return f6 == 0 || f6 == 2;
}

struct S415F00
{
    unsigned char f0;
    int m();
};

int S415F00::m()
{
    return f0 > 0x7f && f0 < 0x8a;
}

struct S415DD0
{
    char pad[7];
    unsigned short f7;
    int h();
    int m();
};

int S415DD0::m()
{
    return h() && f7 == 0xffff;
}

struct S47E9E4
{
    char c0;
    unsigned short arr[10];
    void m(unsigned char a, unsigned short b);
};

void S47E9E4::m(unsigned char a, unsigned short b)
{
    arr[a - 5] += b;
}

struct WNDCLASS484 {
    unsigned style;
    void* lpfnWndProc;
    int cbClsExtra;
    int cbWndExtra;
    void* hInstance;
    void* hIcon;
    void* hCursor;
    void* hbrBackground;
    const char* lpszMenuName;
    const char* lpszClassName;
};

struct ArrEnt484 { int f0; int f4; char pad[24]; };

extern ArrEnt484 g_arr484[];
extern unsigned char g_idx484;
extern void* hInst484;
extern void* hWnd484;

extern "C" __declspec(dllimport) void* __stdcall LoadIconA(void*, const char*);
extern "C" __declspec(dllimport) void* __stdcall LoadCursorA(void*, const char*);
extern "C" __declspec(dllimport) unsigned short __stdcall RegisterClassA(const WNDCLASS484*);
extern "C" __declspec(dllimport) void* __stdcall CreateWindowExA(unsigned, const char*, const char*, unsigned, int, int, int, int, void*, void*, void*, void*);
extern "C" __declspec(dllimport) int __stdcall UpdateWindow(void*);

int f4847C6(void* hInstance)
{
    hInst484 = hInstance;
    WNDCLASS484 x;
    x.style = 8;
    x.lpfnWndProc = 0;
    x.cbClsExtra = 0;
    x.cbWndExtra = 0;
    x.hInstance = hInstance;
    x.hIcon = LoadIconA(hInstance, (const char*)0x66);
    x.hCursor = LoadCursorA(0, (const char*)0x7f00);
    x.hbrBackground = 0;
    x.lpszMenuName = 0;
    x.lpszClassName = 0;
    int c = RegisterClassA(&x);
    if (!c)
        return 0;
    int a = g_arr484[g_idx484].f4;
    int b = g_arr484[g_idx484].f0;
    hWnd484 = CreateWindowExA(0, "JOYMANIA", "Knights&Merchants TPR", 0x90000000, 0, 0, b, a, 0, 0, hInstance, 0);
    if (!hWnd484)
        return 0;
    UpdateWindow(hWnd484);
    return 1;
}

struct S4537DB { char f0; void m(); void f(); };
void S4537DB::f() { f0 = 0; m(); }

extern int g4545D0;
struct S4545D0 { void m(int); void f(); };
void S4545D0::f() { m(g4545D0); }

struct S4364D0 { char pad[0x40]; unsigned char f40; void m(unsigned char); void f(); };
void S4364D0::f() { m(f40); }

struct S43A9F0 { int f0; unsigned m(); int f(); };
int S43A9F0::f() { return m() / 2 + f0; }

struct S43AA10 { int f0; int f4; unsigned m(); int f(); };
int S43AA10::f() { return m() / 2 + f4; }

struct S4495F0 { unsigned m(); int f(); };
int S4495F0::f() { return 0 < m(); }

struct S46D3EA { void m(int, int, int, int); void f(); };
void S46D3EA::f() { m(3, 0, 0, 1); }

struct S4209A0 { char pad; unsigned short f1; unsigned short* m(); void f(); };
void S4209A0::f() { f1 = *m(); }

struct G42113E { void m(void*); };
extern G42113E* g42113E;
struct S42113E { char pad[0x2f]; void f(); };
void S42113E::f() { g42113E->m((char*)this + 0x2f); }

struct G40B7D3 { void m(unsigned short); };
extern G40B7D3* g40B7D3;
struct S40B7D3 { char pad[0x29]; unsigned short f29; void f(); };
void S40B7D3::f() { g40B7D3->m(f29); }

extern "C" void g413930(int);
struct S413930 { int f0; int f4; int f8; void f(); };
void S413930::f() { g413930(f8 - f0); }

struct G421861 { void n(int); };
extern G421861* g421861;
struct S421861 { int m(); void f(); };
void S421861::f() { g421861->n(m()); }

extern char g45113E[];
struct G45113E { void m(void*, int); };
struct S45113E { void f(G45113E* p); };
void S45113E::f(G45113E* p) { p->m(g45113E, 0x600); }

extern "C" void g413960(int);
struct S413960 { int f0; int f4; int f8; int f0c; void f(); };
void S413960::f() { g413960(f0c - f4); }

struct S4255AA { void m(int, int, int, int); int f(); };
int S4255AA::f() { m(9, 0, 0, 0); return 1; }

struct S42565A { void m(int, int, int, int); int f(); };
int S42565A::f() { m(6, 0, 0, 0); return 1; }

struct S42567A { void m(int, int, int, int); int f(); };
int S42567A::f() { m(5, 0, 0, 0); return 1; }

struct G48BBAC { void m1(); void m2(); };
struct S48BBAC { char pad[4]; G48BBAC* f4; G48BBAC* f8; void f(); };
void S48BBAC::f() { f4->m1(); f8->m2(); }

struct A48FD26 { unsigned char b0, b1, b2; };
struct S48FD26 { void m(unsigned char, unsigned char, unsigned char); void f(A48FD26 a); };
void S48FD26::f(A48FD26 a) { m(a.b0, a.b1, a.b2); }

struct S426360 { unsigned char m(); int f(); };
int S426360::f() { return m() < 5; }

struct S426420 { unsigned char m(); int f(); };
int S426420::f() { return m() < 8; }

struct M435AD0 { void m(); };
struct S435AD0 { int f0; char pad; M435AD0 m5; S435AD0* f(); };
S435AD0* S435AD0::f() { m5.m(); f0 = 0; return this; }

extern "C" void g44E912(int);
struct S44E912 { char pad[0x44]; int f44; void m(); void f(); };
void S44E912::f() { g44E912(f44); m(); }

struct M479F9F { void n(); };
struct S479F9F { int f0; M479F9F m4; int m(); void f(); };
void S479F9F::f() { if (m()) m4.n(); }

extern "C" void __stdcall cb4225B0();
extern "C" void __stdcall g4225B0(void*, int, int, void(__stdcall*)());
struct S4225B0 { S4225B0* f(); };
S4225B0* S4225B0::f() { g4225B0(this, 0x46, 0xe0, cb4225B0); return this; }

struct S48C021 { void m(int, int, int, int); void f(int a, int b, int c); };
void S48C021::f(int a, int b, int c) { m(a, b, c, 0); }

struct S408390 { void m(int, int, int, int); S408390* f(int a, int b); };
S408390* S408390::f(int a, int b) { m(a, b, 0, 0); return this; }

struct S43B85A { void m1(); void m2(int); int f(int); };
int S43B85A::f(int) { m1(); m2(0x32); return 1; }

struct S413820 { void m1(); void m2(unsigned short); S413820* f(unsigned short a); };
S413820* S413820::f(unsigned short a) { m1(); m2(a); return this; }

struct G43532C { void n(); };
struct S43532C { char pad[0x38c]; G43532C* f38c; int m(); void f(); };
void S43532C::f() { if (m()) f38c->n(); }

struct S436C39 { char pad[0x2c]; unsigned short f2c; void m(unsigned short); void f(unsigned short a); };
void S436C39::f(unsigned short a) { f2c = a; m(a); }

struct M45BFA0 { void m(); };
struct S45BFA0 { int f0; char pad[0x354]; M45BFA0 m358; S45BFA0* f(); };
S45BFA0* S45BFA0::f() { m358.m(); f0 = 0; return this; }

struct G47ABB9 { void m(unsigned short, unsigned char, unsigned char); };
struct S47ABB9 { char pad[0x43]; G47ABB9* f43; void f(unsigned short a, unsigned char b, unsigned char c); };
void S47ABB9::f(unsigned short a, unsigned char b, unsigned char c) { f43->m(a, b, c); }

struct S41633F { int f0; int f4; int f8; void m(); void f(); };
void S41633F::f() { f8 = 0; f4 = 0; m(); }

extern "C" __declspec(dllimport) int __stdcall Imp467912();
struct S467912 { char pad[0x4b6]; int f4b6; int f4ba; void f(); };
void S467912::f() { f4ba = Imp467912(); f4b6 = 0; }

struct M47B0B0 { void m1(); };
struct S47B0B0 { int f0; M47B0B0 m4; void m2(int); S47B0B0* f(int a); };
S47B0B0* S47B0B0::f(int a) { m4.m1(); m2(a); return this; }

struct M47B130 { void m1(); };
struct S47B130 { char pad[0x2d]; M47B130 m2d; void m2(int); S47B130* f(int a); };
S47B130* S47B130::f(int a) { m2d.m1(); m2(a); return this; }

struct M47B1D0 { void m1(); };
struct S47B1D0 { int f0; M47B1D0 m4; void m2(unsigned char); S47B1D0* f(unsigned char a); };
S47B1D0* S47B1D0::f(unsigned char a) { m4.m1(); m2(a); return this; }

struct M47B230 { void m1(); };
struct S47B230 { char pad[0x2d]; M47B230 m2d; void m2(unsigned char); S47B230* f(unsigned char a); };
S47B230* S47B230::f(unsigned char a) { m2d.m1(); m2(a); return this; }

struct G489815 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(int);
};
extern G489815* g489815;
struct S489815 { bool f(int a); };
bool S489815::f(int a) { g489815->v43(a); return true; }

struct S4606ED { char pad[0x384]; int f384; void m(); void f(int a); };
void S4606ED::f(int a) { if (a) { f384 = 1; m(); } }

struct G48F872 { virtual void v0(); virtual void v1(int); };
struct S48F872 { char pad[0x350]; G48F872* f350; void f(int a); };
void S48F872::f(int a) { f350->v1(a); }

struct G43C77D { int m(); };
struct S43C77D { char pad[0x95]; G43C77D* f95; int f(); };
int S43C77D::f() { if (!f95) return 0; return f95->m(); }

struct M479F76 { void n(unsigned short); };
struct S479F76 { int f0; M479F76 m4; int m(); void f(unsigned short a); };
void S479F76::f(unsigned short a) { if (m()) m4.n(a); }

struct S489369 { char pad[0x3d415]; unsigned char f3d415; void m(int); void f(); };
void S489369::f() { m(5); f3d415 = 0; m(5); }

extern "C" __declspec(dllimport) int __stdcall Imp45F356(int, int, int, void*);
struct S45F356 { int f0; int f4; int f8; char pad[0x38]; char f44; int f(); };
int S45F356::f() { return Imp45F356(f8, 0, 0xff, (char*)this + 0x44) != 0; }

struct S48995E { char pad[0x3f0]; int f3f0; void m(int); void f(); };
void S48995E::f() { m(0); f3f0 = 7; m(0); }

struct S4070FC { void m(int); void f(unsigned char a); };
void S4070FC::f(unsigned char a) { m((a + 4) % 8); }

struct S4545E9 { char f0; char pad[0x19]; unsigned char f1a; unsigned char f1b; void m(); void f(unsigned char a, unsigned char b); };
void S4545E9::f(unsigned char a, unsigned char b) { f0 = 1; m(); f1a = a; f1b = b; }

struct S478011 { char pad[0x20]; int f20; void m(int, unsigned short, int, int); void f(int a, int b, unsigned short c); };
void S478011::f(int a, int b, unsigned short c) { m(a, c, 0, 0xffff); f20 = b; }

struct S4898F6 { char pad[0x3f0]; int f3f0; void m(int); void f(int, int); };
void S4898F6::f(int, int) { m(0); f3f0 = 4; m(0); }

struct V48EFBD {
    virtual void __stdcall v0(); virtual void __stdcall v1(); virtual void __stdcall v2(); virtual void __stdcall v3();
    virtual void __stdcall v4(); virtual void __stdcall v5(); virtual void __stdcall v6(); virtual void __stdcall v7();
    virtual void __stdcall v8(); virtual void __stdcall v9(); virtual void __stdcall v10(); virtual void __stdcall v11();
    virtual void __stdcall v12(); virtual void __stdcall v13(); virtual void __stdcall v14(); virtual void __stdcall v15();
    virtual void __stdcall v16(); virtual void __stdcall v17(); virtual void __stdcall v18(); virtual void __stdcall v19();
    virtual void __stdcall v20(); virtual void __stdcall v21(); virtual void __stdcall v22(); virtual void __stdcall v23();
    virtual void __stdcall v24(); virtual void __stdcall v25(); virtual void __stdcall v26();
    virtual void __stdcall fn();
};
struct S48EFBD { unsigned short f0; char pad[0x1c]; V48EFBD* f1e; void f(); };
void S48EFBD::f() { if (!(f0 & 4)) f1e->fn(); }

struct V4968 {
    virtual long __stdcall v0(); virtual long __stdcall v1(); virtual long __stdcall v2(); virtual long __stdcall v3();
    virtual long __stdcall v4(); virtual long __stdcall v5(); virtual long __stdcall v6(); virtual long __stdcall v7();
    virtual long __stdcall v8(); virtual long __stdcall v9(); virtual long __stdcall v10(); virtual long __stdcall v11();
    virtual long __stdcall v12(); virtual long __stdcall v13(); virtual long __stdcall v14(); virtual long __stdcall v15();
    virtual long __stdcall v16(); virtual long __stdcall v17(); virtual long __stdcall v18(); virtual long __stdcall v19();
    virtual long __stdcall v20(); virtual long __stdcall v21(); virtual long __stdcall v22(); virtual long __stdcall v23();
    virtual long __stdcall v24(); virtual long __stdcall v25();
    virtual long __stdcall fn(int a, int b, int c, int d, int e);
};
struct S49687C { char pad0[4]; V4968* f4; char pad8[4]; int fc; char pad10[0x28]; int f38; void g(); int f(int, int, int); };
int S49687C::f(int a1, int a2, int a3) {
    if (a3) f38 = f4->fn(fc, 0, 1, a1, a2);
    else f38 = f4->fn(fc, 0, 0, a1, a2);
    if (f38) { g(); return 0; }
    return 1;
}
struct S49698A { char pad0[4]; V4968* f4; char pad8[4]; int fc; char pad10[0x28]; int f38; void g(); int f(int, int, int); };
int S49698A::f(int a1, int a2, int a3) {
    if (a3) f38 = f4->fn(fc, 0, 1, a1, a2);
    else f38 = f4->fn(fc, 0, 0, a1, a2);
    if (f38) { g(); return 0; }
    return 1;
}

extern "C" void __stdcall inner455(int, int, void*, int);
void __stdcall f455896(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14) {
    int buf[13];
    buf[0] = a2; buf[1] = a3; buf[2] = a4; buf[9] = a5; buf[10] = a6; buf[11] = a7; buf[12] = a8;
    buf[3] = a9; buf[4] = a10; buf[5] = a11; buf[6] = a12; buf[7] = a13; buf[8] = a14;
    inner455(a1, 0x403e, buf, 0x34);
}
void __stdcall f455BD7(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14) {
    int buf[13];
    buf[0] = a2; buf[1] = a3; buf[2] = a4; buf[9] = a5; buf[10] = a6; buf[11] = a7; buf[12] = a8;
    buf[3] = a9; buf[4] = a10; buf[5] = a11; buf[6] = a12; buf[7] = a13; buf[8] = a14;
    inner455(a1, 0x403c, buf, 0x34);
}

struct B472400 { virtual ~B472400(); };
struct M472400 { ~M472400(); };
struct S472400 : B472400 { char pad[0x49]; M472400 m; void cleanup(); virtual ~S472400(); };
S472400::~S472400() { cleanup(); }
struct B472C50 { virtual ~B472C50(); };
struct M472C50 { ~M472C50(); };
struct S472C50 : B472C50 { char pad[0x49]; M472C50 m; void cleanup(); virtual ~S472C50(); };
S472C50::~S472C50() { cleanup(); }

struct Ma491840 { ~Ma491840(); };
struct Mb491840 { ~Mb491840(); };
struct S491840 { char pad0[8]; Ma491840 a; char pad1[0xb]; Mb491840 b; void cleanup(); virtual ~S491840(); };
S491840::~S491840() { cleanup(); }

struct Base487E60 { Base487E60(); ~Base487E60(); };
struct S487E60 : Base487E60 { int field0; void h(unsigned short); S487E60(unsigned short a1); };
S487E60::S487E60(unsigned short a1) : Base487E60() { field0 = 0; h(a1); }
struct Base4724A0 { Base4724A0(); ~Base4724A0(); };
struct S4724A0 : Base4724A0 { int field0; void h(int, int); S4724A0(int a1, int a2); };
S4724A0::S4724A0(int a1, int a2) : Base4724A0() { field0 = 0; h(a1, a2); }
struct Base4728E0 { Base4728E0(); ~Base4728E0(); };
struct S4728E0 : Base4728E0 { int field0; void h(int, unsigned char, int); S4728E0(int a1, unsigned char a2, int a3); };
S4728E0::S4728E0(int a1, unsigned char a2, int a3) : Base4728E0() { field0 = 0; h(a1, a2, a3); }
struct Base435BF0 { Base435BF0(); ~Base435BF0(); };
struct S435BF0 : Base435BF0 { int field0; void h(int, unsigned short, unsigned char); S435BF0(int a1, unsigned short a2, unsigned char a3); };
S435BF0::S435BF0(int a1, unsigned short a2, unsigned char a3) : Base435BF0() { field0 = 0; h(a1, a2, a3); }
struct Base4727B0 { Base4727B0(); ~Base4727B0(); };
struct S4727B0 : Base4727B0 { int field0; void h(int, unsigned char, unsigned short); S4727B0(int a1, unsigned char a2, unsigned short a3); };
S4727B0::S4727B0(int a1, unsigned char a2, unsigned short a3) : Base4727B0() { field0 = 0; h(a1, a2, a3); }
struct Base472CD0 { Base472CD0(); ~Base472CD0(); };
struct S472CD0 : Base472CD0 { int field0; void h(int, int, unsigned short); S472CD0(int a1, int a2, unsigned short a3); };
S472CD0::S472CD0(int a1, int a2, unsigned short a3) : Base472CD0() { field0 = 0; h(a1, a2, a3); }
struct Base43CB90 { Base43CB90(); ~Base43CB90(); };
struct S43CB90 : Base43CB90 { int field0; void h(int, int, unsigned char, unsigned char); S43CB90(int a1, int a2, unsigned char a3, unsigned char a4); };
S43CB90::S43CB90(int a1, int a2, unsigned char a3, unsigned char a4) : Base43CB90() { field0 = 0; h(a1, a2, a3, a4); }
struct Base448FC0 { Base448FC0(); ~Base448FC0(); };
struct S448FC0 : Base448FC0 { int field0; void h(int, int, int, unsigned char); S448FC0(int a1, int a2, int a3, unsigned char a4); };
S448FC0::S448FC0(int a1, int a2, int a3, unsigned char a4) : Base448FC0() { field0 = 0; h(a1, a2, a3, a4); }
struct Base479700 { Base479700(); ~Base479700(); };
struct S479700 : Base479700 { int field0; void h(int, unsigned char, unsigned short, int); S479700(int a1, unsigned char a2, unsigned short a3, int a4); };
S479700::S479700(int a1, unsigned char a2, unsigned short a3, int a4) : Base479700() { field0 = 0; h(a1, a2, a3, a4); }
struct Base449750 { Base449750(); ~Base449750(); };
struct S449750 : Base449750 { int field0; void h(int, int, int, unsigned char, unsigned char); S449750(int a1, int a2, int a3, unsigned char a4, unsigned char a5); };
S449750::S449750(int a1, int a2, int a3, unsigned char a4, unsigned char a5) : Base449750() { field0 = 0; h(a1, a2, a3, a4, a5); }
struct Base4721C0 { Base4721C0(); ~Base4721C0(); };
struct S4721C0 : Base4721C0 { int field0; void h(int, int, unsigned char, int, unsigned char); S4721C0(int a1, int a2, unsigned char a3, int a4, unsigned char a5); };
S4721C0::S4721C0(int a1, int a2, unsigned char a3, int a4, unsigned char a5) : Base4721C0() { field0 = 0; h(a1, a2, a3, a4, a5); }
struct Base43CE10 { Base43CE10(); ~Base43CE10(); };
struct S43CE10 : Base43CE10 { int field0; void h(int, unsigned short, int, unsigned char, int); S43CE10(int a1, unsigned short a2, int a3, unsigned char a4, int a5); };
S43CE10::S43CE10(int a1, unsigned short a2, int a3, unsigned char a4, int a5) : Base43CE10() { field0 = 0; h(a1, a2, a3, a4, a5); }
struct Base472A10 { Base472A10(); ~Base472A10(); };
struct S472A10 : Base472A10 { int field0; void h(int, unsigned char, unsigned short, int, unsigned short); S472A10(int a1, unsigned char a2, unsigned short a3, int a4, unsigned short a5); };
S472A10::S472A10(int a1, unsigned char a2, unsigned short a3, int a4, unsigned short a5) : Base472A10() { field0 = 0; h(a1, a2, a3, a4, a5); }
struct Base449230 { Base449230(); ~Base449230(); };
struct S449230 : Base449230 { int field0; void h(int, unsigned short, int, int, int, unsigned char); S449230(int a1, unsigned short a2, int a3, int a4, int a5, unsigned char a6); };
S449230::S449230(int a1, unsigned short a2, int a3, int a4, int a5, unsigned char a6) : Base449230() { field0 = 0; h(a1, a2, a3, a4, a5, a6); }
struct Base4490A0 { Base4490A0(); ~Base4490A0(); };
struct S4490A0 : Base4490A0 { int field0; void h(int, unsigned short, int, unsigned short, int, unsigned char); S4490A0(int a1, unsigned short a2, int a3, unsigned short a4, int a5, unsigned char a6); };
S4490A0::S4490A0(int a1, unsigned short a2, int a3, unsigned short a4, int a5, unsigned char a6) : Base4490A0() { field0 = 0; h(a1, a2, a3, a4, a5, a6); }
struct Base449370 { Base449370(); ~Base449370(); };
struct S449370 : Base449370 { int field0; void h(int, int, int, unsigned short, unsigned char, unsigned short); S449370(int a1, int a2, int a3, unsigned short a4, unsigned char a5, unsigned short a6); };
S449370::S449370(int a1, int a2, int a3, unsigned short a4, unsigned char a5, unsigned short a6) : Base449370() { field0 = 0; h(a1, a2, a3, a4, a5, a6); }

struct St16 { int a, b, c, d; };
struct Base45BF10 { Base45BF10(); ~Base45BF10(); };
struct S45BF10 : Base45BF10 { int field0; void h(St16); S45BF10(St16); };
S45BF10::S45BF10(St16 a) : Base45BF10() { field0 = 0; h(a); }
struct Base435F30 { Base435F30(); ~Base435F30(); };
struct S435F30 : Base435F30 { int field0; void h(St16, unsigned char); S435F30(St16, unsigned char); };
S435F30::S435F30(St16 a, unsigned char b) : Base435F30() { field0 = 0; h(a, b); }
struct Base43CF50 { Base43CF50(); ~Base43CF50(); };
struct S43CF50 : Base43CF50 { int field0; void h(St16, unsigned char, unsigned short, unsigned short, int, int); S43CF50(St16, unsigned char, unsigned short, unsigned short, int, int); };
S43CF50::S43CF50(St16 a, unsigned char b, unsigned short c, unsigned short d, int e, int f) : Base43CF50() { field0 = 0; h(a, b, c, d, e, f); }
struct Base449930 { Base449930(); ~Base449930(); };
struct S449930 : Base449930 { int field0; void h(int, int, unsigned short, unsigned char, int, unsigned char); S449930(int, int, unsigned short, unsigned char, unsigned char, unsigned char); };
S449930::S449930(int a1, int a2, unsigned short a3, unsigned char a4, unsigned char a5, unsigned char a6) : Base449930() { field0 = 0; h(a1, a2, a3, a4, a5, a6); }

struct Base487D30 { Base487D30(); ~Base487D30(); };
struct Sub487D30 { Sub487D30(); };
struct S487D30 : Base487D30 { int field0; char pad[0x1c]; Sub487D30 m; void h(unsigned short); S487D30(unsigned short); };
S487D30::S487D30(unsigned short a) : Base487D30() { field0 = 0; h(a); }
struct SubA435 { SubA435(); ~SubA435(); };
struct SubB435 { SubB435(); ~SubB435(); };
struct SubC435 { void m(); };
struct S435FD0 { int field0; char pad0[8]; SubA435 a; char pad1[0xb]; SubB435 b; char pad2[0x13]; SubC435 c; S435FD0(); };
S435FD0::S435FD0() { c.m(); field0 = 0; }

struct Base472300 { Base472300(); ~Base472300(); };
struct Sub472300 { Sub472300(); ~Sub472300(); };
struct S472300 : Base472300 { int field0; char pad[0x49]; Sub472300 m; void h(St16, unsigned short, unsigned char, int); S472300(St16, unsigned short, unsigned char, int); };
S472300::S472300(St16 a, unsigned short b, unsigned char c, int d) : Base472300() { field0 = 0; h(a, b, c, d); }
struct Base472B50 { Base472B50(); ~Base472B50(); };
struct Sub472B50 { Sub472B50(); ~Sub472B50(); };
struct S472B50 : Base472B50 { int field0; char pad[0x49]; Sub472B50 m; void h(St16, unsigned short, unsigned char, int, int, int); S472B50(St16, unsigned short, unsigned char, int, int, int); };
S472B50::S472B50(St16 a, unsigned short b, unsigned char c, int d, int e, int f) : Base472B50() { field0 = 0; h(a, b, c, d, e, f); }

extern "C" __declspec(dllimport) void __stdcall imp1_488();
extern "C" __declspec(dllimport) void __stdcall imp2_488(void*);
extern "C" void __cdecl free_488(void*);
extern "C" void __cdecl memset_488(void*, int, unsigned);
struct G488 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44();
    virtual void fn(int);
};
extern G488* g1_488;
extern int g2_488;
struct Base48827A { virtual ~Base48827A(); };
struct S48827A : Base48827A {
    char pad0[0xdd8];
    char arr[7][0x18];
    char pad1[0x3c590];
    unsigned char f3d414;
    char pad2[0x1945d];
    void* f56872;
    void m1(int, int);
    virtual ~S48827A();
};
S48827A::~S48827A() {
    if (f3d414) m1(0, 0);
    if (g1_488) g1_488->fn(0);
    imp1_488();
    for (int i = 0; i < 7; i++) imp2_488(&arr[i]);
    g2_488 = 0;
    if (f56872) free_488(f56872);
    memset_488((char*)this + 4, 0, 0x56872);
}

extern "C" int __cdecl g43CCC0(unsigned short);
struct Base43CCC0 { Base43CCC0(); ~Base43CCC0(); };
struct S43CCC0 : Base43CCC0 { int field0; void h(int, unsigned short, int, unsigned char, unsigned short, unsigned char); S43CCC0(int, unsigned short, unsigned short, unsigned char, unsigned short, unsigned char); };
S43CCC0::S43CCC0(int a1, unsigned short a2, unsigned short a3, unsigned char a4, unsigned short a5, unsigned char a6) : Base43CCC0() { field0 = 0; h(a1, a2, g43CCC0(a3), a4, a5, a6); }

extern "C" int __stdcall FSOUND_SetVolumeAbsolute(int, int);
struct S486464 { char a; unsigned char f1; unsigned int f2; unsigned int f6; unsigned int fa; void f(); };
void S486464::f() { switch (f1) {} FSOUND_SetVolumeAbsolute(12, fa >> 8); for (int i = 0; i < 12; i++) FSOUND_SetVolumeAbsolute(i, f2 >> 8); }

struct V497CC6 {
    virtual void __stdcall v0(); virtual void __stdcall v1(); virtual void __stdcall v2(); virtual void __stdcall v3();
    virtual void __stdcall v4(); virtual void __stdcall v5(); virtual void __stdcall v6(); virtual void __stdcall v7();
    virtual void __stdcall v8(); virtual void __stdcall v9(); virtual void __stdcall v10(); virtual void __stdcall v11();
    virtual void __stdcall v12(); virtual void __stdcall v13(); virtual void __stdcall v14(); virtual void __stdcall v15();
    virtual void __stdcall v16(); virtual void __stdcall v17();
    virtual void __stdcall fn();
};
struct S497CC6 { char pad[0x16]; V497CC6* f16; void f(); };
void S497CC6::f() { f16->fn(); }

struct V497CE3 {
    virtual void __stdcall v0(); virtual void __stdcall v1(); virtual void __stdcall v2(); virtual void __stdcall v3();
    virtual void __stdcall v4(); virtual void __stdcall v5(); virtual void __stdcall v6(); virtual void __stdcall v7();
    virtual void __stdcall v8(); virtual void __stdcall v9(); virtual void __stdcall v10(); virtual void __stdcall v11();
    virtual void __stdcall v12(); virtual void __stdcall v13(); virtual void __stdcall v14(); virtual void __stdcall v15();
    virtual void __stdcall v16();
    virtual void __stdcall fn(int);
};
struct S497CE3 { char pad[0x16]; V497CE3* f16; void f(int); };
void S497CE3::f(int a1) { f16->fn(a1); }

struct O490775 { void m(void*); };
struct S490775 { char pad[0x1c]; O490775* f1c; void f(); };
void S490775::f() { if (f1c) f1c->m(this); }

struct S494EBD { char pad[0x24]; int f24; void m(); void f(); };
void S494EBD::f() { f24 = (f24 == 0); m(); }

struct T440FEA { void m(unsigned short); };
static T440FEA g440FEA;
struct S440FEA { void f(unsigned char a); };
void S440FEA::f(unsigned char a) { g440FEA.m(a); }

struct V4961B7 {
    virtual void __stdcall v0(); virtual void __stdcall v1(); virtual void __stdcall v2(); virtual void __stdcall v3();
    virtual void __stdcall fn();
};
struct S4961B7 { char pad[4]; V4961B7* f4; void m1(); void f(); };
void S4961B7::f() { m1(); f4->fn(); }

struct S4917F6 { int f0; int f4; void m(); void f(int, int); };
void S4917F6::f(int a1, int a2) { f0 = a1; f4 = a2; m(); }

struct S495C49 { int f0; int f4; void m1(); void f(int); };
void S495C49::f(int a1) { m1(); f4 = a1; f0 = 0; }

struct O49080B { int m(unsigned char); };
struct S49080B { char pad[4]; unsigned char f4; char pad2[0x17]; O49080B* f1c; int f(); };
int S49080B::f() { if (!f1c) return 0; return f1c->m(f4); }

struct S491BB5;
struct A491BB5 { char pad[4]; S491BB5* f4; void m1(); };
struct S491BB5 { void m2(A491BB5*); void f(A491BB5*); };
void S491BB5::f(A491BB5* a1) { a1->f4 = this; a1->m1(); m2(a1); }

void __stdcall f40F2F0(int a1, int a2, int a3, void (__fastcall *a4)(int)) {
    while (--a3 >= 0) { a4(a1); a1 += a2; }
}

struct S491B87;
struct A491B87 { char pad[0x1c]; S491B87* f1c; };
struct S491B87 { void m1(A491B87*); void m2(A491B87*); void f(A491B87*); };
void S491B87::f(A491B87* a1) { a1->f1c = this; m1(a1); m2(a1); }

struct S495242 { char pad[0x19]; unsigned char f19; void m(int, unsigned short, int, int); void f(int, unsigned short, unsigned char); };
void S495242::f(int a1, unsigned short a2, unsigned char a3) { m(a1, a2, 0, 0xffff); f19 = a3; }

struct S4509F3 { char pad[0x2e]; int f2e; int f32; void m1(); void m2(); void f(int, int); };
void S4509F3::f(int a1, int a2) { f2e = a1; f32 = a2; m1(); m2(); }

struct R4544BA { void m2(); };
struct G4544BA { R4544BA* m1(); };
extern G4544BA* g4544BA;
struct S4544BA { char pad[0xe]; int f0e; void m3(); void f(); };
void S4544BA::f() { g4544BA->m1()->m2(); f0e = 0; m3(); }

struct Sub45C0A0 { void m2(); };
struct S45C0A0 { void m1(); void m3(int); S45C0A0* f(int a1); };
S45C0A0* S45C0A0::f(int a1) { m1(); ((Sub45C0A0*)((char*)this + 0x1a))->m2(); m3(a1); return this; }

struct S4253BD { char pad[4]; unsigned char f4; char pad2; unsigned short f6; void m1(); void m2(); void f(unsigned char, unsigned short); };
void S4253BD::f(unsigned char a1, unsigned short a2) { f4 = a1; f6 = a2; m1(); m2(); }

struct S425629 { void m(int, int, int, int); int f(unsigned char a1, unsigned char a2); };
int S425629::f(unsigned char a1, unsigned char a2) { m(1, a1, a2, 0); return 1; }

struct S48A46F { char pad[0x3d415]; unsigned char f3d415; void m1(int); void m2(int); void f(int); };
void S48A46F::f(int a1) { if (a1 == 0) { m1(5); f3d415 = 1; m2(5); } }

struct S49362F { void m(int, int, int, int, unsigned short, unsigned short, int); void f(int, int, int, int, unsigned short); };
void S49362F::f(int a1, int a2, int a3, int a4, unsigned short a5) { m(a1, a2, a3, a4, a5, a5, 0); }

struct S416225 { char pad[4]; int f4; int f8; void m(); void f(unsigned short, unsigned short); };
void S416225::f(unsigned short a1, unsigned short a2) { f4 = a1; f8 = a2; m(); }

struct S418740 { unsigned char m1(); unsigned char m2(); unsigned short f(); };
unsigned short S418740::f() { return (unsigned short)(m1() + (m2() << 6)); }

struct S421C24 { char pad[0x10]; unsigned char f10; char pad2[0x21]; int f32; int m1(); void m2(); void f(int); };
void S421C24::f(int) { f32 = 0; f10 = 0xfa; if (!m1()) m2(); }

extern char g4835A[], g4835B[];
struct S4835A3 { void m1(); void m2(int, int, void*, void*); void f(unsigned short); };
void S4835A3::f(unsigned short a1) { m1(); m2(a1, 0x11, g4835A, g4835B); }

struct A483D0D { int m(void*, int); };
struct S483D0D { char pad[0x20]; int f20; int m2(A483D0D*); int f(A483D0D* a1); };
int S483D0D::f(A483D0D* a1) { if (!a1->m(&f20, 2)) return 0; return m2(a1); }

struct S4509C0 { char pad[0x2a]; unsigned short f2a; unsigned short f2c; void m1(); void m2(); void f(unsigned short, unsigned short); };
void S4509C0::f(unsigned short a1, unsigned short a2) { f2a = a1; f2c = a2; m1(); m2(); }

extern "C" void __cdecl free_47747E(void*);
struct S47747E { char pad[0x43]; void* f43; void m1(); void m2(); void f(); };
void S47747E::f() { if (f43) free_47747E(f43); m1(); m2(); }

struct S490DE7 { char pad[8]; int f8; char pad2[0x101]; unsigned char f10d; unsigned char f(); };
unsigned char S490DE7::f() { if (!f8) return 0; unsigned char t = f10d; f10d = 0; return t; }

struct S42182D { char pad[0x11]; unsigned short f11; void m(); void f(); };
void S42182D::f() { if (f11 > 0) f11--; else m(); }

struct O4929CC { int m(); };
struct S4929CC { char pad[4]; O4929CC* f4; int f8; int f(); };
int S4929CC::f() { if (f8) return f8; if (f4) return f4->m(); return 0; }

struct S4946D9 { char pad[5]; St16 f5; void m(); void f(St16* a1); };
void S4946D9::f(St16* a1) { f5 = *a1; m(); }

struct S40A7BD { char pad[0x1d]; unsigned short f1d; char* m1(); void m2(int); void m3(int); void f(); };
void S40A7BD::f() { f1d = *(unsigned short*)(m1() + 0x662); m2(0); m3(1); }

extern char g419C8A[], g419C8B[];
struct S419C8A { void m1(); void m2(int, int, void*, void*); void m3(); void f(int); };
void S419C8A::f(int a1) { m1(); m2(a1, 0x22, g419C8A, g419C8B); m3(); }

struct S477C6A { char pad[0x20]; int f20; void m1(int, int, int, int); void m2(int); void f(int, int); };
void S477C6A::f(int a1, int a2) { m1(a1, 0, 0, 0xffff); m2(0x40); f20 = a2; }

struct Sub47E4E4 { void m(int, int, int, int); };
struct S47E4E4 { void f(unsigned char a1, unsigned char a2); };
void S47E4E4::f(unsigned char a1, unsigned char a2) { ((Sub47E4E4*)((char*)this + 0x2d))->m(a1 - 1, a2 - 1, 3, 3); }

struct S482D1D { unsigned short f0; int m1(); int f(unsigned short a1); };
int S482D1D::f(unsigned short a1) { if (!m1()) return 0; return f0 == a1; }

struct S4204D7 { void m(int); void f(unsigned short* a1); };
void S4204D7::f(unsigned short* a1) { if (*a1 != 0xffff) m(*a1); *a1 = 0xffff; }

struct S436577 { char pad[0x20]; unsigned short f20; void m(); void f(unsigned short a1); };
void S436577::f(unsigned short a1) { if (f20 != a1) { f20 = a1; m(); } }

struct R416CE2 { char pad[0xe]; unsigned short f0e; };
struct A416CE2 { char pad[3]; unsigned char f3; char pad4[4]; unsigned char f8; unsigned char f9; R416CE2* m1(); };
struct S416CE2 { void m(unsigned char, unsigned char, unsigned short, unsigned char); void f(A416CE2* a1); };
void S416CE2::f(A416CE2* a1) { m(a1->f8, a1->f9, a1->m1()->f0e, a1->f3); }

struct R43D84D { void m4(); };
struct Q43D84D { char pad[0x18]; R43D84D* f18; };
struct P43D84D { int f0; };
struct M43D84D { int f0; int f4; };
struct S43D84D { M43D84D* m1(); P43D84D* m2(); Q43D84D* m3(void*, int, int); void f(void* a1); };
void S43D84D::f(void* a1) { m3(a1, m2()->f0, m1()->f4)->f18->m4(); }

struct S420CFA { char pad[0xa]; unsigned char f0a; unsigned char f0b; int m(); int f(unsigned char a1); };
int S420CFA::f(unsigned char a1) { if (a1 == f0a) return 1; f0b = a1; return m(); }

struct A422330 { unsigned char f0; unsigned char f1; int f2; int f6; };
struct S422330 { void m(int, int, unsigned char, unsigned char); S422330* f(A422330* a1); };
S422330* S422330::f(A422330* a1) { m(a1->f2 + 2, a1->f6 + 2, a1->f0, a1->f1); return this; }

struct S4255F0 { void m(int, int, int, int); int f(unsigned char a1, unsigned char a2, unsigned char a3); };
int S4255F0::f(unsigned char a1, unsigned char a2, unsigned char a3) { m(0, a1, a2, a3); return 1; }

struct A43ABA0 { int m1(); int m2(); int m3(); int m4(); };
struct S43ABA0 { void m(int, int, int, int); void f(A43ABA0* a1); };
void S43ABA0::f(A43ABA0* a1) { m(a1->m4(), a1->m3(), a1->m2(), a1->m1()); }

struct S4932DA { void m(int, int, int, int, unsigned short, unsigned short, int); void f(int a1, int a2, int a3, int a4); };
void S4932DA::f(int a1, int a2, int a3, int a4) { unsigned short w = 0; m(a1, a2, a3, a4, w, w, 0); }

extern "C" void __cdecl free_45E85E(void*);
struct S45E85E { char pad[6]; void* f6; void* fa; void m(); void f(); };
void S45E85E::f() { free_45E85E(f6); if (fa) free_45E85E(fa); m(); }

struct S489924 { char pad[0x3f0]; int f3f0; char pad2[0xe7d]; int f1271; void m1(int); void m2(int); void f(int); };
void S489924::f(int a1) { m1(0); f3f0 = 5; f1271 = a1; m2(0); }

struct S41F604 { unsigned short f0; int m1(); unsigned short f(unsigned short a1); };
unsigned short S41F604::f(unsigned short a1) { f0 = m1(); f0 %= a1; return f0; }

struct S43128C { void m(int); int f(unsigned short* a1); };
int S43128C::f(unsigned short* a1) { if (*a1 != 0xffff) m(*a1); *a1 = 0xffff; return 1; }

struct S450AD9 { char pad[0x2e]; int f2e; int f32; void m1(); void m2(); void f(int, int); };
void S450AD9::f(int a1, int a2) { f2e += a1; f32 += a2; m1(); m2(); }

struct O46D7F8 { int m1(); };
extern char g46D7F8[];
struct S46D7F8 { char pad[0x441]; O46D7F8* f441; void m2(int, void*, int, int); void m3(); void f(); };
void S46D7F8::f() { if (f441->m1()) { m2(2, g46D7F8, 0x193, 0); m3(); } }

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char*, unsigned, unsigned, void*, unsigned, unsigned, void*);
struct S48B786 { void* f0; const char* f4; void f(); };
void S48B786::f() { CloseHandle(f0); f0 = CreateFileA(f4, 0xc0000000, 0, 0, 2, 0x80, 0); }

struct A405B88 { int m(void*, int); int m2(void*, int); };
struct S405B88 { char pad[2]; int f2; int f(A405B88* a1); };
int S405B88::f(A405B88* a1) { if (!a1->m(this, 2)) return 0; return a1->m2(&f2, 0x2328); }

struct S4210BF { char pad[0x36]; unsigned char f36; int m1(); int m2(); int f(); };
int S4210BF::f() { if (m1()) return 0; if (f36) return 0; return m2() == 0; }

struct V48A920 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual int fn(int, int); };
extern V48A920* g48A920;
struct S48A920 { bool f(int a1, int a2); };
bool S48A920::f(int a1, int a2) { if (!g48A920) return 0; return g48A920->fn(a1, a2) == 0; }

struct R454594 { void m2(); };
struct G454594 { R454594* m(void*); };
extern G454594* g454594;
struct S454594 { char pad[0x16]; void* f16; void f(void* a1); };
void S454594::f(void* a1) { if (a1 == f16) return; f16 = a1; g454594->m(f16)->m2(); }

extern "C" unsigned short __cdecl fn477708(void*);
struct O477708 { void m(unsigned short); };
struct S477708 { char pad[0x43]; void* f43; char pad47[2]; unsigned short f49; O477708* f4b; void m2(); void f(); };
void S477708::f() { f49 = fn477708(f43); f4b->m(f49); m2(); }

extern "C" char* __cdecl strncpy4779(char*, const char*, unsigned);
struct S4779A9 { char pad[0x43]; char* f43; char pad47[0xb]; char f52[0x7d0]; void f(); };
void S4779A9::f() { if (f43 && *f43) strncpy4779(f52, f43, 0x7d0); }

struct O47751A { void m(unsigned short); };
struct S47751A { char pad[0x49]; unsigned short f49; O47751A* f4b; void f(); };
void S47751A::f() { if (f49 > 0) { f49--; f4b->m(f49); } }

struct N492E38 { N492E38* next; };
struct S492E38 { char pad[4]; N492E38* f4; int m1(); bool f(); };
bool S492E38::f() { if (!(unsigned char)m1()) return 0; while (f4->next) f4 = f4->next; return 1; }

struct Rect412C { int a, b, c, d; Rect412C(int, int, int, int); };
struct S412C1E { char pad[8]; int f8; int fc; void m(Rect412C*, int); void f(); };
void S412C1E::f() { Rect412C r(1, 1, f8 - 2, fc - 2); m(&r, 0xff); }

extern int gTable418A63[];
struct S418A63 { char pad[0x11]; int f11; int f(unsigned char a1); };
int S418A63::f(unsigned char a1) { unsigned int t = f11 & gTable418A63[a1]; t >>= a1 << 2; return t; }

struct S420C96 { unsigned char f0; char pad[0x2c]; unsigned char f2d; union { unsigned short f2e; struct { unsigned char pad2; unsigned short f2f; } ov; }; void f(); };
void S420C96::f() { switch (f0) { case 0: f2d = 0xff; f2e = 0xffff; break; case 9: ov.f2f = 0xffff; break; } }

struct A405BBF { int m(void*, int); int m2(void*, int); };
struct S405BBF { char pad[2]; int f2; void m0(); int f(A405BBF* a1); };
int S405BBF::f(A405BBF* a1) { m0(); if (!a1->m(this, 2)) return 0; return a1->m2(&f2, 0x2328); }

struct S4394C5 { char pad[0x2c]; int f2c; int m1(int); void m2(); int f(int a1, int a2); };
int S4394C5::f(int a1, int a2) { int t = m1(a1); if (t != f2c) { f2c = t; m2(); } return 1; }

struct S43981B { char pad[0x24]; unsigned short f24; void m0(); void m1(int, int, int, int); void m2(int); void f(int a1, unsigned short a2); };
void S43981B::f(int a1, unsigned short a2) { m0(); f24 = a2; m1(a1, 0, 2, 0xffff); m2(0x40); }

struct Sub479FC1 { void m2(unsigned char, unsigned char, unsigned char, unsigned char); };
struct S479FC1 { unsigned char f0; char pad1[4]; unsigned char f5; char pad6[0x1a]; unsigned char f20; unsigned char f21; int m1(); void f(int, int, int, int); };
void S479FC1::f(int, int, int, int) { if (m1()) ((Sub479FC1*)((char*)this + 4))->m2(f0, f5, f20, f21); }

struct S4125EB { char pad[8]; unsigned int f8; unsigned int fc; int f(unsigned char a1, unsigned char a2); };
int S4125EB::f(unsigned char a1, unsigned char a2) { if (a1 > f8 - 2 || a2 > fc - 2) return 0; return 1; }

struct R413C51 { int m3(); };
struct G4413C51 { R413C51* m2(void*); };
struct G1413C51 { int m1(); };
extern G1413C51* g413C51_1;
extern unsigned char g413C51_2;
extern void* g413C51_3;
extern G4413C51* g413C51_4;
int f413C51() {
    if (!g413C51_1->m1()) return 0;
    if (!g413C51_2) return 0;
    return g413C51_4->m2(g413C51_3)->m3();
}

struct POINT43 { int x, y; };
extern "C" __declspec(dllimport) int __stdcall PtInRect(void*, POINT43);
struct P43ABF0 { int x, y; };
struct S43ABF0 { int f(P43ABF0* p); };
int S43ABF0::f(P43ABF0* p) { return PtInRect(this, *(POINT43*)p); }

extern "C" int __cdecl strlen48B819(const char*);
struct S48B819 { void* handle; int f(const char* s); };
int S48B819::f(const char* s) { unsigned dummy; return WriteFile(handle, s, strlen48B819(s) + 1, &dummy, 0); }

struct R49090B { int l, t, r, b; };
struct S49090B { R49090B* m(R49090B*); int f(POINT43 pt); };
int S49090B::f(POINT43 pt) { R49090B r; R49090B* z; z = m(&r); return PtInRect(z, pt); }

struct R40BEBC { char pad[0x664]; unsigned short f664; };
struct S40BEBC { char pad7[7]; unsigned char f7; char pad8[0x12]; unsigned short f1a; char pad1c[1]; unsigned short f1d; char pad1f[0xa]; unsigned char f29; void m1(int); R40BEBC* m2(); void f(); };
void S40BEBC::f() { m1(7); f7 = 3; f1a = 0; f29 = 0; f1d = m2()->f664; }

struct S40C244 { char pad[0x35]; unsigned char f35[1]; void f(int a, int b); };
void S40C244::f(int a, int b) { f35[a & 0xff] |= 1 << (b & 0xff); }

struct S436510 { void m0(); void m1(int, int, unsigned char, int); void m2(int); void m3(int); void f(int a, unsigned char b); };
void S436510::f(int a, unsigned char b) { m0(); m1(a, 0, b, 0xffff); m2(0); m3(0x40); }

struct S472F10 { char pad[0x20]; int f20; void m0(); void m1(int, unsigned short, unsigned char, int); void m2(unsigned char); void f(int a, unsigned short b, int c, unsigned char d, unsigned char e); };
void S472F10::f(int a, unsigned short b, int c, unsigned char d, unsigned char e) { m0(); m1(a, b, d, 0); m2(e); f20 = c; }

struct S4743E0 { char pad[0x24]; unsigned short f24; void m0(); void m1(int, int, unsigned char, int); void m3(int); void f(int a, unsigned char b, unsigned short c); };
void S4743E0::f(int a, unsigned char b, unsigned short c) { m0(); m1(a, 0, b, 0xffff); m3(0x40); f24 = c; }

struct S418780 { unsigned char f0; void f(unsigned char a); };
void S418780::f(unsigned char a) { f0 &= ~0xc0; a <<= 6; f0 |= a; }

struct B48B7C1 { int f(void*, unsigned); };
struct S41FD54 { unsigned char f0; void* f1; int f(B48B7C1* a); };
int S41FD54::f(B48B7C1* a) { if (!a->f(this, 1)) return 0; return a->f(f1, f0 * 0x12f); }

struct O43AAF0 { int m1(); int m2(); int m3(); int m4(); };
struct S43AAF0 { void call3(int, int, int); void call1(int); S43AAF0* f(O43AAF0* a); };
S43AAF0* S43AAF0::f(O43AAF0* a) { call3(a->m1(), a->m2(), a->m3()); call1(a->m4()); return this; }

struct W48D160 { unsigned short v; };
struct S48D160 { char pad[4]; unsigned short f4; char* f6; unsigned short* f(unsigned short* out, unsigned short a, unsigned short b); };
unsigned short* S48D160::f(unsigned short* out, unsigned short a, unsigned short b) { *(W48D160*)out = *(W48D160*)(f6 + (a + b * f4)); return out; }

struct O48C021 { void f(int, int, int); };
struct S491320 { unsigned short f0; char pad2[2]; unsigned short f4; char pad6[0x32]; O48C021* f38; char pad3c[0x14]; int f50; void f(int a); };
void S491320::f(int a) { if (f38 && !f50) f38->f(a, f0, f4); }

struct S438971 { char pad[0x20]; int f20; int f24; void m(); void f(int a); };
void S438971::f(int a) { if (a != f24) { if (a > f20) f24 = f20; else f24 = a; m(); } }

struct T491C25 { char pad[0x15]; unsigned short f15; };
struct S491C25 { char pad[0x3c]; int f3c; void f(T491C25* p); };
void S491C25::f(T491C25* p) {
    __asm {
        mov eax, 0x20
        mov ecx, [ebp+8]
        xor edx, edx
        mov dx, word ptr [ecx+0x15]
        or edx, eax
        mov eax, [ebp+8]
        mov word ptr [eax+0x15], dx
        mov ecx, [ebp-4]
        cmp dword ptr [ecx+0x3c], 0
        je Ldone491C25
        mov edx, 0x80
        mov eax, [ebp+8]
        xor ecx, ecx
        mov cx, word ptr [eax+0x15]
        or ecx, edx
        mov edx, [ebp+8]
        mov word ptr [edx+0x15], cx
    Ldone491C25:
    }
}

extern "C" int h490614();
struct S49455F { char pad[0x15]; unsigned short f15; char pad17[9]; unsigned short f20; void m1(int, int, int, int); void f(int a, unsigned short b); };
void S49455F::f(int a, unsigned short b) {
    __asm {
        push 0xffff
        push 0
        push 0
        mov eax, [ebp+8]
        push eax
        mov ecx, [ebp-4]
        call h490614
        mov ecx, 0x40
        mov edx, [ebp-4]
        xor eax, eax
        mov ax, word ptr [edx+0x15]
        or eax, ecx
        mov ecx, [ebp-4]
        mov word ptr [ecx+0x15], ax
        mov edx, [ebp-4]
        mov ax, word ptr [ebp+0xc]
        mov word ptr [edx+0x20], ax
    }
}

struct S49461C { char pad[0x15]; unsigned short f15; char pad17[9]; unsigned short f20; void m1(int, int, int, int); void f(int a, unsigned short b); };
void S49461C::f(int a, unsigned short b) {
    __asm {
        push 0xffff
        push 0
        push 0
        mov eax, [ebp+8]
        push eax
        mov ecx, [ebp-4]
        call h490614
        mov ecx, 0x40
        mov edx, [ebp-4]
        xor eax, eax
        mov ax, word ptr [edx+0x15]
        or eax, ecx
        mov ecx, [ebp-4]
        mov word ptr [ecx+0x15], ax
        mov edx, [ebp-4]
        mov ax, word ptr [ebp+0xc]
        mov word ptr [edx+0x20], ax
    }
}

struct S40CC61 { char pad7[7]; unsigned char f7; char pad8[0x21]; unsigned short f29; int m(); void f(unsigned short a); };
void S40CC61::f(unsigned short a) { if (f29 == a) { f29 = 0xffff; if ((m() & 0xff) == 4) f7 = 3; } }

struct S4210F7 { char pad[0x13]; unsigned char f13; unsigned short f14; char pad16[0x20]; unsigned char f36; unsigned char f37; void m1(); void m2(); void m3(); void f(); };
void S4210F7::f() { f36 = 0; f37 = 0; f14 = 0xffff; if (f13 != 5) m1(); m2(); m3(); }

struct O45C020 { void f(); };
struct S45C020 { char pad0[0x14]; O45C020 s14; char pad15[0xf]; O45C020 s24; char pad25[0xf]; O45C020 s34; void m(int, int, int); S45C020* f(int a, int b, int c); };
S45C020* S45C020::f(int a, int b, int c) { s14.f(); s24.f(); s34.f(); m(a, b, c); return this; }

struct Sub479C1B { void m(unsigned char, unsigned char, unsigned char, unsigned char); };
struct S479C1B { unsigned char f0, f1, f2; char pad3[1]; Sub479C1B sub; int m(); int f(unsigned char a); };
int S479C1B::f(unsigned char a) { if (m()) return 0; sub.m(f0, a, f1, f2); return 1; }

struct R45F622 { int l, t, r, b; };
union U45F622 { unsigned char c; unsigned short w; };
struct S115F { R45F622 rc; char pad[2]; U45F622 u; S115F* f(int, int, int, int); };
struct A45F622 { unsigned short w0, w2; void fill(void*, unsigned short); };
void f45F622(A45F622* a) { S115F r; r.f(0, 0, a->w0, a->w2); r.u.c = 0; a->fill(&r, r.u.w); }

int ext48BBCD(int);
struct S41F7A0 { unsigned char f0; int f1; void m1(); void m2(); void f(unsigned char a); };
void S41F7A0::f(unsigned char a) { m1(); f1 = ext48BBCD(a * 0x12f); f0 = a; m2(); }

struct G40CAE9 { int m(unsigned char, unsigned char); };
static G40CAE9 gObj40CAE9;
struct S40CAE9 { char pad[1]; unsigned char f1; int f(unsigned char a); };
int S40CAE9::f(unsigned char a) { if (f1 != a && !gObj40CAE9.m(a, f1)) return 1; return 0; }

struct T422A5A { char pad[8]; unsigned char f8; unsigned char f9; };
struct G422A5A { T422A5A* m(unsigned short); };
static G422A5A* gPtr422A5A;
struct S422A5A { char pad[2]; unsigned short f2; int f(int* out1, int* out2); };
int S422A5A::f(int* out1, int* out2) { T422A5A* p = gPtr422A5A->m(f2); *out1 = p->f8; *out2 = p->f9; return 1; }

struct S437B93 { char pad[0x20]; int f20; void m0(); void m1(int, unsigned short, unsigned char, unsigned short); void m2(unsigned char); void f(int a0, unsigned short a1, int a2, unsigned char a3, unsigned short a4, unsigned char a5); };
void S437B93::f(int a0, unsigned short a1, int a2, unsigned char a3, unsigned short a4, unsigned char a5) { m0(); m1(a0, a1, a3, a4); m2(a5); f20 = a2; }

struct S439504 { char pad[0x24]; int f24; void m0(); void m1(int, unsigned short, unsigned char, unsigned short); void m2(int); void f(int a0, unsigned short a1, int a2, unsigned char a3, int a4); };
void S439504::f(int a0, unsigned short a1, int a2, unsigned char a3, int a4) { m0(); m1(a0, a1, a3, 0xffff); f24 = a4; m2(a2); }

struct P48F766 { void m(int); int g(); };
struct S48F766 { char pad[0x350]; P48F766* f350; int f354; void f(int a); };
void S48F766::f(int a) { f350->m(a); if (f354 == a) f354 = f350->g(); }

void ext48BBDF(int);
struct S474872 { char pad[0x20]; int f20; char pad24[2]; int f26; void m(); void f(); };
void S474872::f() { if (f20) ext48BBDF(f20); if (f26) ext48BBDF(f26); m(); }

struct S47CBC4 { char pad[2]; int f2; char pad6[0x1e]; unsigned short f24; int m(); void f(int a, unsigned short b); };
void S47CBC4::f(int a, unsigned short b) { if (a) { f2 = 3; f24 = b; } else if (m()) f2 = 0; else f2 = 8; }

extern "C" __declspec(dllimport) int __stdcall DeleteObject(void*);
extern "C" __declspec(dllimport) void* __stdcall SelectPalette(void*, void*, int);
struct S45F1B0 { char pad[0xc]; void* f0c; char pad10[0x434]; void* f444; void* f448; void f(); };
void S45F1B0::f() { if (f444) DeleteObject(f444); if (f448) SelectPalette(f0c, f448, 0); }

struct S473F9A { char pad[0x29]; int f29; unsigned short f2d; void m(); void f(unsigned short a); };
void S473F9A::f(unsigned short a) { if (f29 && f2d == a) { } else { f29 = 1; f2d = a; m(); } }

struct S436642 { void m0(); void m1(int, unsigned short, unsigned char, unsigned short); void m2(unsigned char); void m3(int); void f(int a0, unsigned short a1, unsigned char a2); };
void S436642::f(int a0, unsigned short a1, unsigned char a2) { m0(); m1(a0, a1, a2, 0xffff); m2(0); m3(0); }

struct S4381E2 { void m0(); void m1(int, unsigned short, unsigned char, unsigned short); void m2(unsigned char); void m3(int); void f(int a0, unsigned short a1, int a2, unsigned char a3, unsigned short a4, unsigned char a5); };
void S4381E2::f(int a0, unsigned short a1, int a2, unsigned char a3, unsigned short a4, unsigned char a5) { m0(); m1(a0, a1, a3, a4); m2(a5); m3(a2); }

void ext499C40(void*, int, int);
struct S4897CF { void m1(int); void m2(int); void f(int a0, int a1); };
void S4897CF::f(int a0, int a1) { m1(1); ext499C40((char*)this + a0 * 0x12c + 0x55aba, a1, 0x12c); m2(1); }

struct S489F6B { char pad[0xbc8]; int fbc8; void m1(int); void m2(int); void f(int a); };
void S489F6B::f(int a) { m1(0); ext499C40((char*)this + 0x15a79, a, 0x3e8); fbc8 = 0; m2(0); }

struct S48A70E { char pad[0x3d207]; int f3d207; void m1(int); void m2(int); void f(int a, int b); };
void S48A70E::f(int a, int b) { m1(5); f3d207 = a; if (b) ext499C40((char*)this + 0x3d20b, b, 0x208); m2(5); }

struct S494E28 { char pad[0x19]; unsigned char f19; char pad1a[0xa]; int f24; void m0(); void m1(int, unsigned short, unsigned char, unsigned short); void set(char*); void f(int a0, char* a1, unsigned short a2, unsigned char a3, int a4, unsigned char a5); };
void S494E28::f(int a0, char* a1, unsigned short a2, unsigned char a3, int a4, unsigned char a5) { m0(); m1(a0, a2, a3, 0xffff); f19 = a5; set(a1); f24 = a4; }

extern char cA41A4CA, cB41A4CA;
struct S41A4CA { int m1(int); void m2(void*); void m3(void*); void m4(); int f(int a); };
int S41A4CA::f(int a) { if (!m1(a)) return 0; m2(&cA41A4CA); m3(&cB41A4CA); m4(); return 1; }

struct G421B32 { unsigned short m2(int); };
static G421B32* gPtr421B32;
struct S421B32 { char pad[0xe]; unsigned short f0e; char pad10[0x12]; unsigned short f22; unsigned short f24; void m1(int); void m3(int, int); int f(unsigned short a); };
int S421B32::f(unsigned short a) { m1(4); f22 = a; f24 = gPtr421B32->m2(8); f0e = 0; m3(1, 0xff); return 1; }

struct S43758F { char pad[0x20]; int f20; int f24; void m0(); void m1(int, unsigned short, unsigned char, unsigned short); void m2(unsigned char); void f(int a0, unsigned short a1, int a2, unsigned short a3, int a4, unsigned char a5); };
void S43758F::f(int a0, unsigned short a1, int a2, unsigned short a3, int a4, unsigned char a5) { m0(); f20 = a2; f24 = a4; m1(a0, a1, 1, a3); m2(a5); }

struct S437438 { char pad[0x20]; int f20[3]; int f2c; void f(); };
void S437438::f() { for (unsigned short i = 0; i < 3; i++) f20[i] = 0; f2c = 0; }

struct O4966B3 { unsigned char f616(); int f620(); unsigned char f617(); };
struct S4966B3 { char pad[0x20]; O4966B3 sub; int f(int a); };
int S4966B3::f(int a) { if (!sub.f616()) return 0; do { if (sub.f620() == a) return 1; } while (sub.f617()); return 0; }

extern char cA410159, cB410159;
struct S410159 { void m0(); int m1(int); void m2(void*); void m3(void*); int m4(int); int f(int a); };
int S410159::f(int a) { m0(); if (!m1(a)) return 0; m2(&cA410159); m3(&cB410159); return m4(a); }

struct W4918A3 { int a0, a1, a2, a3; };
struct S4918A3 { char pad[0x24]; int f24; int f28; W4918A3 w2c; char pad3c[4]; unsigned char f40; void m0(); void f(W4918A3 w, unsigned char a4); };
void S4918A3::f(W4918A3 w, unsigned char a4) { m0(); w2c = w; f40 = a4; f24 = 1; f28 = 1; }

struct S42035E { char pad[3]; unsigned short arr[256]; int f(unsigned char a); };
int S42035E::f(unsigned char a) { if (arr[a] > 0) { arr[a]--; return 1; } return 0; }

struct S482D52 { char pad[6]; unsigned short f6; void f(unsigned short a); };
void S482D52::f(unsigned short a) { if (f6 < 0xffff - a) f6 += a; else f6 = 0xffff; }

struct S4366AC { char pad[0x20]; unsigned short f20; void m(); void m2(int); void f(unsigned short a); };
void S4366AC::f(unsigned short a) { if (f20 != a) { f20 = a; m(); } m2(f20 != 0xffff); }

extern "C" __declspec(dllimport) int __stdcall RealizePalette(void*);
struct S45F382 { char pad[0xc]; void* f0c; char pad10[0x434]; void* f444; int f(); };
int S45F382::f() { if (!SelectPalette(f0c, f444, 0)) return 0; if (RealizePalette(f0c) == -1) return 0; return 1; }

struct S477E0D { char pad[0x28]; unsigned long f28; void m(); int f(); };
int S477E0D::f() { if (f28 == (unsigned long)-1) return 0; unsigned long t = GetTickCount(); if (t > f28) { f28 = t + 0x1e; m(); } return 1; }

struct S48F9FB { char pad[0xc]; int arr[256]; void f(); };
void S48F9FB::f() { for (unsigned short i = 0; i < 4; i++) arr[i] = 0; }

struct S49303F { char pad[8]; int arr[256]; void f(); };
void S49303F::f() { for (unsigned short i = 0; i < 0x100; i++) arr[i] = 0; }

struct S43D5C8 { char pad[0x49]; int arr[0xce]; void m(); void f(); };
void S43D5C8::f() { m(); for (unsigned short i = 0; i < 0xce; i++) arr[i] = 0; }

struct W48F8E1 { int v[7]; };
struct S48F8E1 { char pad[4]; W48F8E1 arr[0x14]; int f(unsigned char i, W48F8E1* p); };
int S48F8E1::f(unsigned char i, W48F8E1* p) { if (i >= 0x14) return 0; arr[i] = *p; return 1; }

struct S48F89A { char pad[0x234]; W48F8E1 arr[0xa]; int f(unsigned char i, W48F8E1* p); };
int S48F89A::f(unsigned char i, W48F8E1* p) { if (i >= 0xa) return 0; arr[i] = *p; return 1; }

struct P40AC94 { char pad[0x590]; signed char f590; signed char f591; };
struct S40AC94 { char pad[2]; unsigned char f2; unsigned char f3; P40AC94* m(); void f(unsigned char* a, unsigned char* b); };
void S40AC94::f(unsigned char* a, unsigned char* b) { P40AC94* p = m(); *a = f2 + p->f590; *b = f3 + p->f591 + 1; }

struct S493AE4 { unsigned short f0; char pad[6]; unsigned short* arr[256]; unsigned short f(signed char c); };
unsigned short S493AE4::f(signed char c) { if (c == 0x20) return f0; if (!arr[(unsigned char)c]) return 0; unsigned short v = *arr[(unsigned char)c]; return v; }

struct S45E0CE { char* f0; unsigned char m(char c); char* f(); };
char* S45E0CE::f() { char* p = f0; while (!m(*p)) { if (!*p++) return 0; } f0 = p; return p; }

static unsigned char gA46DFFA, gB46DFFA;
struct O46DFFA { void m2(int); };
struct S46DFFA { char pad[0x462]; O46DFFA* f462; O46DFFA* f466; int m1(int); void f(); };
void S46DFFA::f() { f462->m2(m1(gA46DFFA + 0x64)); f466->m2(m1(gB46DFFA + 0x67)); }

struct P42682B { int check(); unsigned char get(); };
struct S42682B { P42682B* find(unsigned short a); int f(unsigned short a, unsigned char b); };
int S42682B::f(unsigned short a, unsigned char b) { P42682B* p = find(a); if (!p->check()) return 0; if (p->get() != b) return 0; return 1; }

struct C606 { void f(); };
struct G454469 { C606* get(); };
static G454469* gPtr454469;
void* ext4019DD(int);
struct S454469 { char pad[0xe]; int f0e; char pad12[0x15]; int f27; int f2b; void m4(void*); void f(); };
void S454469::f() { gPtr454469->get()->f(); m4(ext4019DD(0x1c2)); f0e = 1; f2b = 0; f27 = 0; }

struct G489317 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void m();
};
static G489317* gPtr489317;
struct S489317 { char pad[0x3d413]; unsigned char f3d413; void m1(int); void m2(int); int f(); };
int S489317::f() { int r = 1; m1(5); if (f3d413) { gPtr489317->m(); r = 0; } m2(5); return r; }

struct O496EE4 { int pad0; int f4; };
struct S496EE4 { char pad[8]; O496EE4* f8; char pad2[0x20]; void* f2c; int m1(); int m2(); int f(); };
int S496EE4::f() { void* p = f2c; if (!p) return 0; m1(); f8->f4 |= 0x20; return m2(); }

struct W47805D { int a, b, c, d; int m1(); int m2(); };
struct S47805D { char pad[0x20]; O48C021* f20; void load(W47805D*); void f(int a); };
void S47805D::f(int a) { W47805D x; load(&x); if (f20) f20->f(a, x.m2(), x.m1()); }

struct I496E9B {
    virtual int __stdcall v0(); virtual int __stdcall v1(); virtual int __stdcall v2();
    virtual int __stdcall v3(); virtual int __stdcall v4(); virtual int __stdcall v5();
    virtual int __stdcall v6(); virtual int __stdcall v7(); virtual int __stdcall v8();
    virtual int __stdcall v9(); virtual int __stdcall v10(); virtual int __stdcall v11();
    virtual int __stdcall v12(); virtual int __stdcall v13(); virtual int __stdcall v14();
    virtual int __stdcall v15(); virtual int __stdcall v16();
    virtual int __stdcall m(int, unsigned int*);
};
struct S496E9B { char pad[4]; I496E9B* f4; char pad2[0x30]; int f38; void m(); int f(int a); };
int S496E9B::f(int a) { unsigned int out; f38 = f4->m(a, &out); if (f38) m(); return out > 0; }

struct S43B960 : S4918A3 { void m1(); void f(W4918A3 w, unsigned char a4); };
void S43B960::f(W4918A3 w, unsigned char a4) { m0(); S4918A3::f(w, a4); m1(); }

struct I497C81 {
    virtual void __stdcall v0(); virtual void __stdcall v1(); virtual void __stdcall v2();
    virtual void __stdcall v3(); virtual void __stdcall v4(); virtual void __stdcall v5();
    virtual void __stdcall v6(); virtual void __stdcall v7(); virtual void __stdcall v8();
    virtual void __stdcall v9(); virtual void __stdcall v10(); virtual void __stdcall v11();
    virtual void __stdcall m(int, int, int);
};
struct S497C81 { char pad[0x16]; I497C81* f16; void f(int a); };
void S497C81::f(int a) { if (a) f16->m(0, 0, 1); else f16->m(0, 0, 0); }

struct T491DEL { virtual ~T491DEL(); };
struct O492C0F { void m(T491DEL*); };
struct S491AF7 { char pad[0x18]; O492C0F sub; void f(T491DEL* p); };
void S491AF7::f(T491DEL* p) { sub.m(p); delete p; }
struct S491B3F { char pad[0xc]; O492C0F sub; void f(T491DEL* p); };
void S491B3F::f(T491DEL* p) { delete p; sub.m(p); }

struct O43AD05 { unsigned short m1(unsigned char* a, unsigned char* b); unsigned short m2(int); };
struct G43AD05 { void m4(unsigned short, unsigned short); };
static G43AD05* gPtr43AD05;
struct S43AD05 { void m3(int); void f(O43AD05* obj); };
void S43AD05::f(O43AD05* obj) { unsigned char a, b; m3(obj->m2(obj->m1(&a, &b))); gPtr43AD05->m4(a, b); }

struct S115 { int a, b, c, d; S115* f(int, int, int, int); };
struct S45EF88 { char pad[0x10]; int f10; void m1(); void m2(int, S115*); void f(int a, int b); };
void S45EF88::f(int a, int b) { int i; S115 s; s.f(0, 0, a, b); i = f10; m1(); m2(f10, &s); }

static unsigned int gMask418AA1[256];
struct S418AA1 { char pad[0x11]; unsigned int f11; void f(unsigned char idx, unsigned int val); };
void S418AA1::f(unsigned char idx, unsigned int val) { f11 &= ~gMask418AA1[idx]; unsigned int t = val << (idx * 4); f11 |= t; }

struct S40C6B5 { char pad[0x2b]; unsigned char arr[5]; int f(); };
int S40C6B5::f() { for (unsigned short i = 0; i < 5; i++) { if (arr[i] == 0xff) return 1; } return 0; }

struct S4264B5 { char pad[0x20]; unsigned short a[8]; unsigned short b[8]; void f(); };
void S4264B5::f() { for (unsigned short i = 0; i < 8; i++) { a[i] = 0; b[i] = 0; } }

struct S451420 { unsigned char a[0xc]; unsigned short b[0xc]; S451420* f(); };
S451420* S451420::f() { for (unsigned short i = 0; i < 0xc; i++) { a[i] = 0xff; b[i] = 0xffff; } return this; }

struct S449CBC { int f(char* s); };
int S449CBC::f(char* s) { unsigned short i = 0; char* p = s; while (*p) { if ((unsigned char)*p == '|') i++; p++; } return i + 1; }

struct P43B791 { char pad[5]; int f5; int check(); };
struct S43B791 { P43B791* find(unsigned short); void remove(int); void f(unsigned short a); };
void S43B791::f(unsigned short a) { P43B791* p = find(a); if (p->check()) f48BBDF(p->f5); remove(a); }

struct P411525 { char pad[1]; unsigned char f1; int check(); };
struct S411525 { P411525* find(unsigned short); int f(unsigned short a, unsigned char b); };
int S411525::f(unsigned short a, unsigned char b) { P411525* p = find(a); if (p->f1 != b) return 0; if (!p->check()) return 0; return 1; }

struct Q416C96 { char pad[0x671]; unsigned short f671; };
struct P416C96 { char pad[2]; unsigned char f2; unsigned char f3; Q416C96* m(char b); };
struct G416C96 { P416C96* find(unsigned short); };
static G416C96* gPtr416C96;
struct S416C96 { void m3(unsigned char, unsigned char, unsigned short); void f(unsigned short a, char b); };
void S416C96::f(unsigned short a, char b) { P416C96* p = gPtr416C96->find(a); m3(p->f2, p->f3, p->m(b)->f671); }

struct S4896C8 { char pad[0x5686e]; int f5686e; int f56872; void m1(int); void m2(int); unsigned char f(int* out); };
unsigned char S4896C8::f(int* out) { unsigned char r = 0; m1(6); if (f56872) { *out = f5686e; r = 1; } m2(6); return r; }

struct C450679 { ~C450679(); };
struct S450679 { char pad[0x10]; C450679* f10; void m(); void f(); };
void S450679::f() { delete f10; m(); }

struct G413C0E { int m1(); unsigned char m2(); int m3(); };
static G413C0E* gPtr413C0E;
static unsigned char gByte413C0E;
int f413C0E() { if (!gPtr413C0E->m1()) return 0; if (gPtr413C0E->m2() != gByte413C0E) return 0; return gPtr413C0E->m3(); }

struct R49297B { char pad[4]; unsigned short f4; };
struct O49297B { int m(void*, unsigned short); };
struct S49297B { char pad[0x2c]; char f2c; char pad2[0x13]; unsigned char f40; unsigned short f41; R49297B* m1(unsigned char); int f(O49297B* o); };
extern "C" R49297B* h49297B_m1();
extern "C" int h49297B_m();
int S49297B::f(O49297B* o) {
    __asm {
        mov eax, 1
        mov ecx, [ebp-4]
        xor edx, edx
        mov dx, word ptr [ecx+0x41]
        and edx, eax
        test edx, edx
        jne Ldone49297B
        mov eax, [ebp-4]
        mov cl, byte ptr [eax+0x40]
        push ecx
        mov ecx, [ebp-4]
        call h49297B_m1
        mov dx, word ptr [eax+4]
        push edx
        mov eax, [ebp-4]
        add eax, 0x2c
        push eax
        mov ecx, [ebp+8]
        call h49297B_m
    Ldone49297B:
    }
}

struct P4815A4 { int x, y; };
struct S4815A4 { P4815A4* f(P4815A4* out, P4815A4* a, P4815A4* b); };
P4815A4* S4815A4::f(P4815A4* out, P4815A4* a, P4815A4* b) { P4815A4 v; v.x = (a->x + b->x) / 2; v.y = (a->y + b->y) / 2; *out = v; return out; }

struct I495F6F {
    virtual int __stdcall v0(); virtual int __stdcall v1(); virtual int __stdcall v2(); virtual int __stdcall v3();
    virtual int __stdcall v4(); virtual int __stdcall v5(); virtual int __stdcall v6(); virtual int __stdcall v7();
    virtual int __stdcall m(int);
};
struct S495F6F { char pad[4]; I495F6F* f4; char pad2[0x30]; int f38; void m(); int f(int a); };
int S495F6F::f(int a) { if (a != -1) { f38 = f4->m(a); if (f38) { m(); return 0; } } return 1; }

struct I491792 {
    virtual int __stdcall v0(); virtual int __stdcall v1(); virtual int __stdcall v2(); virtual int __stdcall v3();
    virtual int __stdcall v4(); virtual int __stdcall v5(); virtual int __stdcall v6();
    virtual int __stdcall m1(); virtual int __stdcall m2();
};
struct S491792 { char pad[0x5c]; I491792* f5c; char pad2[4]; int f64; void f(int a); };
void S491792::f(int a) { if (a) f64 = !f5c->m1(); else { f5c->m2(); f64 = 0; } }

struct I490A33 {
    virtual void __stdcall v0(); virtual void __stdcall v1(); virtual void __stdcall m1(); virtual void __stdcall v3();
    virtual void __stdcall v4(); virtual void __stdcall v5(); virtual void __stdcall v6(); virtual void __stdcall v7();
    virtual void __stdcall m2();
};
struct S490A33 { I490A33* f0; char pad[4]; int f8; void m(); void f(); };
void S490A33::f() { if (f0) { if (f8) { f0->m2(); f8 = 0; } f0->m1(); } m(); }

struct S4967C9;
struct I4967C9 {
    virtual int __stdcall v0(); virtual int __stdcall v1(); virtual int __stdcall v2(); virtual int __stdcall v3();
    virtual int __stdcall v4(); virtual int __stdcall v5(); virtual int __stdcall v6(); virtual int __stdcall v7();
    virtual int __stdcall v8(); virtual int __stdcall v9(); virtual int __stdcall v10(); virtual int __stdcall v11();
    virtual int __stdcall m(void*, void*, S4967C9*, int);
};
struct S4967C9 { void* f0; I4967C9* f4; char pad[0x30]; int f38; void m(); int f(); };
static char g4967C9;
int S4967C9::f() { f38 = f4->m(f0, &g4967C9, this, 0); if (f38) { m(); return 0; } return 1; }

struct T42BCB4 { char pad[0xe]; unsigned short f0e; char pad10[0x12]; unsigned short f22; };
struct S42BCB4 { void m(int*); void f(int a, T42BCB4* p); };
void S42BCB4::f(int a, T42BCB4* p) { if (p->f22 > 0) { p->f22--; p->f0e++; } else m(&a); }

struct S47DD60 { unsigned char f0; int f(int a); };
int S47DD60::f(int a) { return (f0 >= a * 4 + 0x90 && f0 < a * 4 + 0x94) ? 1 : 0; }

extern "C" void h406766(void*, const void*, unsigned int);
struct P406766 { char pad[0xd]; char* f0d; };
struct S406766 { unsigned short f0; void f(P406766* p); };
void S406766::f(P406766* p) { f0 = *(unsigned short*)p->f0d; if (f0) h406766((char*)this + 2, p->f0d + 2, f0 * 0x12); }

extern "C" __declspec(dllimport) unsigned int __stdcall mciSendCommandA(unsigned int, unsigned int, unsigned int, unsigned int);
struct S497499 { char pad[0xc]; int f0c; int m(); int f(); };
int S497499::f() { int id; if (f0c == 0xfff || !m()) return 0; id = f0c; f0c = 0xfff; return !mciSendCommandA(id, 0x804, 0, 0); }

struct G40CB2D { void m(unsigned short); };
static G40CB2D* g40CB2D;
struct S40CB2D { char pad[8]; unsigned short f8; char pad10[0x1d]; unsigned char f27; int m1(); int m2(); void f(); };
void S40CB2D::f() { if (m1() && m2()) { if (f27) g40CB2D->m(f8); f27 = !f27; } }

static double g495631;
struct S495631 { char pad[4]; int f4; int f(); };
int S495631::f() { int x = 100 - f4; if (f4 == 0) f4 = 1; if (f4 == 100) return 0; return -(x * x / g495631); }

struct S49575E { char pad[0x1a]; int f1a; unsigned short arr[12]; void m(); void f(); };
void S49575E::f() { f1a = 0; for (unsigned short i = 0; i < 12; i++) arr[i] = 0xffff; m(); }

struct S494310 { char pad[0x15]; unsigned short f15; char pad17[0x9]; int f20; int f24; unsigned char f28; void f(int a, int b, int c, unsigned char d); };
void S494310::f(int a, int b, int c, unsigned char d) {
    __asm {
        push 0xffff
        push 0
        push 0
        mov eax, [ebp+8]
        push eax
        mov ecx, [ebp-4]
        call h490614
        mov ecx, 0x40
        mov edx, [ebp-4]
        xor eax, eax
        mov ax, word ptr [edx+0x15]
        or eax, ecx
        mov ecx, [ebp-4]
        mov word ptr [ecx+0x15], ax
        mov edx, [ebp-4]
        mov al, byte ptr [ebp+0x14]
        mov byte ptr [edx+0x28], al
        mov ecx, [ebp-4]
        mov edx, [ebp+0xc]
        mov dword ptr [ecx+0x20], edx
        mov eax, [ebp-4]
        mov ecx, [ebp+0x10]
        mov dword ptr [eax+0x24], ecx
    }
}

extern char t4218e5[1];
extern char t4218d5[4];
__declspec(naked) unsigned char f421880() {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0xc
        mov dword ptr [ebp-8], ecx
        mov byte ptr [ebp-1], 0xff
        mov eax, dword ptr [ebp-8]
        xor ecx, ecx
        mov cl, byte ptr [eax]
        mov dword ptr [ebp-0xc], ecx
        mov edx, dword ptr [ebp-0xc]
        sub edx, 0xe
        mov dword ptr [ebp-0xc], edx
        cmp dword ptr [ebp-0xc], 0xf
        ja Ldone421880
        mov eax, dword ptr [ebp-0xc]
        xor ecx, ecx
        mov cl, byte ptr [eax+t4218e5]
        jmp dword ptr [ecx*4+t4218d5]
        mov byte ptr [ebp-1], 0
        jmp Ldone421880
        mov byte ptr [ebp-1], 2
        jmp Ldone421880
        mov byte ptr [ebp-1], 1
        jmp Ldone421880
        mov byte ptr [ebp-1], 3
    Ldone421880:
        mov al, byte ptr [ebp-1]
        mov esp, ebp
        pop ebp
        ret
    }
}

struct S41FD94 { unsigned char f0; void* f1; void m(); void m2(unsigned char); int f(S48B7EA* p); };
int S41FD94::f(S48B7EA* p) { m(); if (!p->f(this, 1)) return 0; m2(f0); return p->f(f1, f0 * 0x12f); }

struct S492AD6 { int f0; void* f4; void m(); void f(); };
void S492AD6::f() { m(); while (f4) { void* t = *(void**)f4; f48BBDF((int)f4); f4 = t; } f0 = 0; f4 = 0; }

struct S473E66 { char pad[0x24]; unsigned char f24; int f25; void h(int, int, unsigned char, int); void m0(); void m1(int); void m2(int); void f(int a, int b, unsigned char c, int d, unsigned char e); };
void S473E66::f(int a, int b, unsigned char c, int d, unsigned char e) { m0(); h(a, 0, c, 0xffff); m1(0x40); f24 = e; m2(b); f25 = d; }

struct R482CC6 { unsigned short f(); };
struct P482CC6 { R482CC6* m(unsigned short); };
static P482CC6* g482CC6;
struct S482CC6 { unsigned short f0; unsigned short f2; unsigned char f4; unsigned char f5; unsigned short f6; unsigned char f8; void f(unsigned short a, unsigned char b, unsigned char c); };
void S482CC6::f(unsigned short a, unsigned char b, unsigned char c) { f0 = a; f2 = g482CC6->m(a)->f(); f4 = b; f5 = c; f6 = 0; f8 = 0; }

struct S40C2B6 { char pad[0x29]; unsigned char arr[0x100]; void f(int a); };
void S40C2B6::f(int a) { unsigned char idx = (unsigned char)a - 0x10; if (arr[idx] != 0xff) arr[idx]++; }

extern "C" int h40CE34_inner(unsigned short);
struct G40CE34M { unsigned short m(int, unsigned char, unsigned char, unsigned char); };
struct G40CE34B { void m(); };
struct G40CE34C { void m(int); };
static G40CE34M* g40CE34M;
static G40CE34B* g40CE34B;
static G40CE34C* g40CE34C;
struct S40CE34 { char pad[2]; unsigned char f2; unsigned char f3; void f(); };
void S40CE34::f() { if (g40CE34M->m(h40CE34_inner(0x127), 1, f2, f3) != 0xffff) { g40CE34B->m(); g40CE34C->m(0x20); } }


struct T488FF9 { char pad[0x78]; unsigned char f78; };
struct S488FF9 { void m1(int); void m2(int); void f(); };
void S488FF9::f() { m1(2); T488FF9* z = (T488FF9*)((char*)this + 0x15e61); for (int i = 0; i < 0x32; i++, z++) z->f78 = 0; m2(2); }

struct T412310 { int m(int); };
struct S412310 { int f0; T412310* f4; void m(); void f(); };
void S412310::f() { f48BBDF(f0); if (f4) { T412310* q = f4; T412310* p = q; p ? p->m(1) : 0; } m(); }

struct G413D33 { int m1(); unsigned char m2(); unsigned char m3(); };
static G413D33* g413D33;
static unsigned char g413D33Tab[1];
int f413D33() { if (!g413D33->m1()) return 0; return g413D33Tab[g413D33->m2() * 0x180 + g413D33->m3() * 6] == 7; }

struct S41F1E0 { unsigned int f0; unsigned int f4; unsigned int f8; char pad[0xc]; int (*f18)(int); int m(int); void f(); };
void S41F1E0::f() { if (f4 >= f0) return; while (f18(m(f8)) && f8 < f0 - 1) f8++; }


extern "C" unsigned int h489780a(void*);
extern "C" unsigned int h489780b(void*);
extern "C" void h489780c(void*, void*);
struct S489780 { void f(void* arg); };
void S489780::f(void* arg) { unsigned int n = h489780a(arg); if (h489780b((char*)this + 0x3d41a) + n < 0xc350) h489780c((char*)this + 0x3d41a, arg); }

extern char g422478a[];
extern char g422478b[];
int f422478(S48B7EA* p) { int r = (p->f((void*)g422478a, 0x3d40) && p->f((void*)g422478b, 0x4f0ea)) ? 1 : 0; return r; }

struct L43B2BC { char pad[0x10]; void init(int, int, int, int); };
struct S43B2BC { void h(void*, unsigned short, int, int); void m(int); void f(unsigned short x); };
void S43B2BC::f(unsigned short x) { L43B2BC t; t.init(0xa, 0xa, 0xb0, 0xb0); h(&t, x, 0, 0xffff); m(0x5000); }

struct S48BDEC { int f0; int f4; int f8; int fC; int f(S48BDEC* p); };
int S48BDEC::f(S48BDEC* p) { if (f8 <= p->f0) return 0; if (p->f8 <= f0) return 0; if (fC <= p->f4) return 0; if (p->fC <= f4) return 0; return 1; }


struct R4126E8 { char pad[2]; unsigned char f2; };
struct S4126E8 { R4126E8* m(unsigned char, unsigned char); void h(void*, int); void f(unsigned char a, unsigned char b, unsigned char c); };
void S4126E8::f(unsigned char a, unsigned char b, unsigned char c) { L43B2BC t; t.init(a - 1, b - 1, 3, 3); m(a, b)->f2 = c; h(&t, 0xff); }

struct R43B7DC { char pad[9]; unsigned char f9; unsigned char fA; };
struct S43B7DC { unsigned short m1(int, unsigned char); R43B7DC* m2(unsigned short); unsigned short f(int a, unsigned char b, unsigned char c, unsigned char d); };
unsigned short S43B7DC::f(int a, unsigned char b, unsigned char c, unsigned char d) { unsigned short r = m1(a, b); if (r == 0xffff) return r; R43B7DC* p = m2(r); p->f9 = c; p->fA = d; return r; }

struct S40C30E { char pad[0x29]; unsigned char arr[0x100]; int f(int a); };
int S40C30E::f(int a) { unsigned char idx = (unsigned char)a - 0x10; if (!arr[idx]) return 0; arr[idx]--; return 1; }

struct G421AD3 { unsigned short m(int); };
static G421AD3* g421AD3;
struct S421AD3 { char pad[0xe]; unsigned short f0e; char pad2[0x12]; unsigned short f22; unsigned short f24; void m1(int); void m3(int, int); void m4(unsigned char); int f(unsigned short a, unsigned char b); };
int S421AD3::f(unsigned short a, unsigned char b) { m1(4); f22 = a; f24 = g421AD3->m(4); f0e = 0; m3(1, 0xff); m4(b); return 1; }

struct H48F813 { int m(int, int); };
struct S48F813 { char pad[0x350]; H48F813* f350; char pad2[0x1a]; H48F813* f36e; void g(int); void f(int a, int b); };
void S48F813::f(int a, int b) { g(0xffff); if (f36e) { if (f36e->m(a, b)) return; b = 0; } f350->m(a, b); }


extern "C" int g566298;
extern "C" int g56627c;
extern "C" void h48b5dc(int);
extern "C" void h48b5b8(int);
extern "C" void h48640Ca();
extern "C" void h48640Cb();
__declspec(naked) void f48640C() {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 8
        mov dword ptr [ebp-4], ecx
        mov dword ptr [g566298], 1
        mov eax, dword ptr [ebp-4]
        xor ecx, ecx
        mov cl, byte ptr [eax+1]
        mov dword ptr [ebp-8], ecx
        cmp dword ptr [g56627c], 0
        je L48640C_1
        mov ecx, dword ptr [ebp-4]
        call h48640Ca
        push 0xc
        call h48b5dc
        mov edx, dword ptr [g56627c]
        push edx
        call h48b5b8
    L48640C_1:
        mov dword ptr [g56627c], 0
        mov ecx, dword ptr [ebp-4]
        call h48640Cb
        mov esp, ebp
        pop ebp
        ret
    }
}

struct S48D1DB { unsigned short f0; unsigned short f2; unsigned short f4; unsigned char* f6; void f(int a, int b, unsigned char c); };
void S48D1DB::f(int a, int b, unsigned char c) { if (a < 0 || a >= f0) return; if (b < 0 || b >= f2) return; f6[a + b * f4] = c; }

struct I4927AAB { virtual void v0(); virtual void v1(unsigned short, unsigned short, int); };
struct I4927AAA { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(unsigned short, unsigned short, int); };
struct S4927AA { char pad[4]; I4927AAA* p4; I4927AAB* p8; void f(unsigned short a, unsigned short b, int c); };
void S4927AA::f(unsigned short a, unsigned short b, int c) { if (p8) p8->v1(a, b, c); else p4->v5(a, b, c); }

extern "C" void h493E50_b();
struct S493E50 { char pad[0x15]; unsigned short f15; char pad17[0xd]; unsigned char f24; void m0(); void h2(int); void h(int a, int b, unsigned char c, int d); void f(int a, int b, unsigned char c, unsigned char d); };
void S493E50::f(int a, int b, unsigned char c, unsigned char d) {
    m0();
    h(a, 0, c, 0xffff);
    __asm {
        mov edx, 0x40
        mov eax, [ebp-4]
        xor ecx, ecx
        mov cx, word ptr [eax+0x15]
        or ecx, edx
        mov edx, [ebp-4]
        mov word ptr [edx+0x15], cx
        mov eax, dword ptr [ebp+0xc]
        push eax
        mov ecx, dword ptr [ebp-4]
        call h493E50_b
        mov ecx, dword ptr [ebp-4]
        mov dl, byte ptr [ebp+0x14]
        mov byte ptr [ecx+0x24], dl
    }
}

struct S418CA2 { char pad[0x20]; int arr20[8]; int arr40[8]; void f(); };
void S418CA2::f() { for (unsigned short i = 0; i < 8; i++) { arr20[i] = 0; arr40[i] = 0; } }

struct S4209BD { char pad[0xe]; unsigned short f0e; char pad10[6]; unsigned short f16; unsigned short f18; void f(); };
void S4209BD::f() { if (f16 > f18) f18 = 0; else f18 -= f16; f0e++; }


struct G42E4C7 { unsigned char count(); int test(unsigned char); void m402a4f(unsigned short, unsigned char, unsigned char); unsigned char m401b2c(); };
static G42E4C7 g562628;
struct S42E4C7 { void m(unsigned char); void f(); };
void S42E4C7::f() { for (unsigned char i = 0; i < g562628.count(); i++) { if (g562628.test(i)) m(i); } }

extern char g483D3Fa[];
extern char g483D3Fb[];
struct S483D3F { void set1(void*); void set2(void*); int m(S48B7EA*); int f(S48B7EA* p); };
int S483D3F::f(S48B7EA* p) { if (!p->f((void*)((char*)this + 0x20), 2)) return 0; if (!m(p)) return 0; set1(g483D3Fa); set2(g483D3Fb); return 1; }

struct G42EABF { char pad[3]; unsigned char f3; int m1(); int m2(); };
struct S42EABF { G42EABF* get(unsigned short); int f(unsigned short a, unsigned char b); };
int S42EABF::f(unsigned short a, unsigned char b) { G42EABF* p = get(a); if (!p->m1()) return 0; if (p->f3 != b) return 0; if (!p->m2()) return 0; return 1; }

struct P410A4B { unsigned char f0; char pad[0x28]; unsigned char f29; int m1(); int m2(); void m3(); };
struct S410A4B { P410A4B* get(unsigned short); void f(unsigned short a, int b); };
void S410A4B::f(unsigned short a, int b) { P410A4B* p = get(a); if (p->m1() && p->f0 == 0xd && p->m2()) { switch (p->f29) { case 1: p->m3(); break; } } }

struct W43D530 { char pad[0x10]; };
struct L43D530 { char pad[0x10]; void init(); };
struct S43D530 { char pad[0x43]; unsigned char f43; void h(W43D530 s, unsigned char b); void m1(); void m2(int, int); void f(W43D530* p, unsigned char b); };
void S43D530::f(W43D530* p, unsigned char b) { L43D530 t; t.init(); h(*p, 2); m1(); f43 = b; m2(0, 0); }

struct I4265A5 { unsigned char m(); };
struct W4265A5 { unsigned short f0; };
struct S4265A5 { char pad[0x20]; unsigned short arr[1]; I4265A5* m1(unsigned short); void m2(int); void f(W4265A5* p); };
void S4265A5::f(W4265A5* p) { arr[m1(p->f0)->m()]--; m2(p->f0); p->f0 = 0xffff; }


struct W46D48A { char pad[0x42]; };
extern W46D48A g5650f8[];
struct M46D48A { void m(W46D48A*); };
struct S46D48A { char pad[0x47e]; M46D48A* arr[6]; void f(); };
void S46D48A::f() { for (unsigned short i = 0; i < 6; i++) arr[i]->m(&g5650f8[i]); }

struct P44C920;
struct G450964 { unsigned int count(); void* m402cb1(unsigned char, unsigned char); int m401d61(unsigned char, unsigned char); unsigned int m402d7e(); unsigned int m40332d(); P44C920* m402fe0(P44C920*); unsigned short m402fb8(unsigned char, unsigned char); };
extern G450964* g4d34d0;
struct S450964 { char pad[0x14]; int f14; void m(); void f(); };
void S450964::f() { f14 = 0; for (unsigned short i = 0; i < (g4d34d0->count() >> 3); i++) m(); f14 = 0; }

struct S45E8B7 { unsigned short f0; char pad[4]; unsigned short* f6; int base; int f(unsigned short a); };
int S45E8B7::f(unsigned short a) { if (a < f0) { unsigned short v = f6[a]; if (v != 0xffff) return v + base; } return 0; }

struct Sub479BBD { void init(); };
struct S479BBD { char pad[3]; unsigned char f3; Sub479BBD sub; char pad2[0x25]; unsigned short arr[0x1d]; char pad3[4]; unsigned short f68; void f(); };
void S479BBD::f() { f3 = 0; f68 = 0; sub.init(); for (unsigned short i = 0; i < 0x1d; i++) arr[i] = 0; }

struct P4422A1;
struct G4422A1 { P4422A1* get(unsigned short); };
struct P4422A1 { char pad0[8]; unsigned char f8; unsigned char f9; char padA[0x24 - 0xa]; unsigned short f24; char pad26[0x2f - 0x26]; unsigned short f2f; int check(); unsigned short get(); int m401410(); unsigned char m402b7b(); void m4024f5(); };
extern G4422A1* g4d34cc;
struct S4422A1 { char pad[0x44]; unsigned char f44; char pad2[0x33c]; unsigned short f381; unsigned short f(); };
unsigned short S4422A1::f() { if (f44 < 3 || f44 > 8) return 0xffff; P4422A1* p = g4d34cc->get(f381); if (!p->check()) return 0xffff; return p->get(); }

struct G40ACE2 { char pad[0x590]; signed char f590; signed char f591; };
struct S40ACE2 { char pad[2]; unsigned char f2; unsigned char f3; G40ACE2* get(); int f(unsigned char a, unsigned char b); };
int S40ACE2::f(unsigned char a, unsigned char b) { G40ACE2* p = get(); if (a != f2 + p->f590) return 0; return b == f3 + p->f591; }

struct S40C105 { char pad[0x35]; unsigned char arr[1]; void f(unsigned char a, unsigned char b); };
__declspec(naked) void S40C105::f(unsigned char a, unsigned char b) {
    __asm {
        push ebp
        mov ebp, esp
        push ecx
        push ebx
        mov dword ptr [ebp-4], ecx
        mov eax, dword ptr [ebp+8]
        and eax, 0xff
        mov ecx, dword ptr [ebp-4]
        xor edx, edx
        mov dl, byte ptr [ecx+eax+0x35]
        and dl, 0x1f
        mov eax, dword ptr [ebp+8]
        and eax, 0xff
        mov ecx, dword ptr [ebp-4]
        mov byte ptr [ecx+eax+0x35], dl
        mov edx, dword ptr [ebp+8]
        and edx, 0xff
        mov eax, dword ptr [ebp+0xc]
        and eax, 0xff
        shl eax, 5
        mov ecx, dword ptr [ebp-4]
        xor ebx, ebx
        mov bl, byte ptr [ecx+edx+0x35]
        or ebx, eax
        mov edx, dword ptr [ebp+8]
        and edx, 0xff
        mov eax, dword ptr [ebp-4]
        mov byte ptr [eax+edx+0x35], bl
        pop ebx
        mov esp, ebp
        pop ebp
        ret 8
    }
}


struct S48EACA { char pad[2]; int f2; char pad6[0x14]; int f1a; int f1e; int f22; char pad26[4]; unsigned char arr[6][9]; void f(); };
void S48EACA::f() { f1a = 0; f22 = 0; f1e = 0; f2 = 0; for (int i = 0; i < 6; i++) arr[i][0] = 0; }

struct S40C709 { char pad[0x2b]; unsigned char arr[5]; void f(unsigned char c); };
void S40C709::f(unsigned char c) { for (unsigned short i = 0; i < 5; i++) { if (arr[i] == 0xff) { arr[i] = c; break; } } }

struct S449DC0 { unsigned short arr[0x1e]; unsigned short f3c; int f3e; int f42; S449DC0* f(); };
S449DC0* S449DC0::f() { for (unsigned short i = 0; i < 0x1e; i++) arr[i] = 0xffff; f3c = 0; f42 = 0; f3e = 0; return this; }

struct S49706D { int arr[5]; void m(); void f(); };
void S49706D::f() { for (unsigned short i = 0; i < 5; i++) if (arr[i]) ext48BBDF(arr[i]); m(); }

struct S4838EC { char pad[0x20]; unsigned short f20; unsigned int m1(); int m2(unsigned short); void m3(unsigned short); void f(); };
void S4838EC::f() { f20++; if (f20 > m1()) f20 = 0; if (!m2(f20)) m3(f20); }

struct S43B9C0 { char pad[0x43]; int f43; unsigned short f47; int arr[0x13]; int f95; void f(); };
void S43B9C0::f() { f43 = 0; f47 = 0xffff; for (unsigned short i = 0; i < 0x13; i++) arr[i] = 0; f95 = 0; }

struct S4971B1 { int arr[5]; int arr2[5]; unsigned char f28; void f(); };
void S4971B1::f() { for (unsigned short i = 0; i < 5; i++) { arr[i] = 0; arr2[i] = 0; } f28 = 0; }


struct Sub479F14 { void m2(); void m3(void*, unsigned short); };
struct S479F14 { char pad[4]; Sub479F14 sub; int m1(); void f(unsigned char a, int b, int c, void* d, unsigned short e); };
void S479F14::f(unsigned char a, int b, int c, void* d, unsigned short e) { switch (a) { case 1: if (m1() && d) sub.m2(); break; case 2: if (m1()) sub.m3(d, e); break; } }

struct S4522D9 { char pad[0x22]; unsigned short f22; char pad24[4]; unsigned short* f28; unsigned short f(unsigned short v); };
unsigned short S4522D9::f(unsigned short v) { for (unsigned short i = 0; i < f22; i++) { if (f28[i] == v) return i; } return 0xffff; }

struct Row41FF88 { char pad[0x78]; unsigned short vals[1]; char tail[0x12f - 0x7a]; };
struct S41FF88 { char pad[1]; Row41FF88* rows; unsigned short f(unsigned char a); };
unsigned short S41FF88::f(unsigned char a) { unsigned short sum = 0; for (unsigned char i = 0xe; i < 0x1d; i++) sum += rows[a].vals[i]; return sum; }

struct Sub458B5E { void m(unsigned short); };
struct T458B5E { int f0; int f4; char pad[4]; Sub458B5E* f0c; };
struct S458B5E { char pad[0x361]; void f(unsigned short a); };
void S458B5E::f(unsigned short a) { unsigned short i; { T458B5E* p = (T458B5E*)((char*)this + 0x361); for (i = 0; i < 8; i++, p = (T458B5E*)((char*)p + 0x3fe)) { if (p->f0 && p->f4) p->f0c->m(a); } } }

void ext499c40(int, void*, int);
struct S4883DE { char pad[0x3f0]; int f3f0; char pad2[4]; void m1(int); void m2(int); int f(int a, int b); };
int S4883DE::f(int a, int b) { int r = 8; m1(0); if (f3f0 == 5) r = 0; else if (f3f0 == 4) r = 2; ext499c40(a, (char*)this + 0x3f8, b); m2(0); return r; }

void ext499050(void*, void*, int);
struct S489710 { char pad[0x5686a]; int f5686a; int f5686e; void* f56872; void m1(int); void m2(int); unsigned char f(void* out, void* buf, int n); };
unsigned char S489710::f(void* out, void* buf, int n) { unsigned char ok = 0; m1(6); if (f56872 && n == f5686e) { ext499050(buf, f56872, n); *(int*)out = f5686a; ok = 1; } m2(6); return ok; }

struct S496817 { int m(int*, int*); int f(int (*cb)(int, int)); };
int S496817::f(int (*cb)(int, int)) { int y; { int x = 0; y = 0; while (m(&x, &y)) { if (x) { if (cb) cb(x, y); ext48BBDF(x); x = 0; } } } return 1; }


struct Sub475CE6 { unsigned char m1(); unsigned char m2(); int m3(); };
struct S475CE6 { char pad[0x47]; unsigned short f47; char pad2[4]; Sub475CE6 sub; int f(); };
int S475CE6::f() { if (sub.m1()) { unsigned short i = 0; do { if (i == f47) return sub.m3(); i++; } while (sub.m2()); } return 0; }

struct Sub491361 { char pad[4]; int f4; int f8; void m(int, int, int); };
struct Pair491361 { int a; int b; };
struct S491361 { Pair491361 p0; Pair491361 p1; char pad[0x2c]; Sub491361* f3c; void f(int a); };
void S491361::f(int a) { if (f3c) { int x = f3c->f8; int y = f3c->f4; f3c->m(a, p0.a + y, p0.b + x); } p1 = p0; }

struct G423AEE { void m(unsigned short); };
struct H423AEE { void m(unsigned short*); };
extern "C" H423AEE* g4D34B4_423AEE;
struct S423AEE { char pad[8]; unsigned short f8; char pad2[0xb4]; unsigned short fbe; void m0(unsigned short); void m1(); void m2(); void f(unsigned short a); };
void S423AEE::f(unsigned short a) { m0(a); if (f8 == 0) { ((G423AEE*)&g562628)->m(fbe); g4D34B4_423AEE->m(&fbe); } else { m1(); m2(); } }

struct Sub46BCBD1 { void m(void*); };
struct Sub46BCBD2 { void m(int); };
void ext499afb(void*, int, int);
struct S46BCBD { char pad[0x47a]; Sub46BCBD1* f47a; char pad2[0x20]; Sub46BCBD2* f49e; int m397d(int); void f(int arg); };
void S46BCBD::f(int arg) { char buf[0x450]; f49e->m(arg); ext499afb(buf, m397d(0x3b), arg); f47a->m(buf); }

struct St16_43AC96 { int a; int b; int c; int d; int m1(); void m2(int, int); };
struct S43AC96 { char pad[0x20]; St16_43AC96 loc20; int f30; void m0(St16_43AC96*); void f(int a, unsigned short b); };
void S43AC96::f(int a, unsigned short b) { St16_43AC96 local = loc20; f30 = a; if (a) { local.m2(local.m1(), b); } m0(&local); }


extern "C" void __stdcall ext48B5BE_48636B(int, int);
extern "C" void __stdcall ext48B5DC_48636B(int);
void ext401091_48636B(unsigned short);
struct S48636B { char pad[1]; unsigned char f1; char pad2[0x11f]; unsigned short f121; void m0(); void m1(); void f(); };
void S48636B::f() { m0(); switch (f1) { case 0: break; default: f121 = 0; ext48B5BE_48636B(0xc, 0); ext48B5DC_48636B(0xc); Sleep(0x64); ext401091_48636B(f121); break; } m1(); ext48B5BE_48636B(0xc, 0); }

struct Arg450DB5 { void e(void*, unsigned short); };
struct Obj10_450DB5 { void h(Arg450DB5*, int); };
struct S450DB5 { char pad[0x10]; Obj10_450DB5* f10; char pad2[0x12a]; int f13e; void m0(); int m1(int, int); int m2(int); void f(Arg450DB5* arg); };
void S450DB5::f(Arg450DB5* arg) { if (f13e == 0) { } else { m0(); f10->h(arg, m2(m1(0xb0, 0xb0))); union { unsigned short w; unsigned char b; } u; u.b = 4; arg->e((char*)this + 0x1a, u.w); } }


struct G4506B9 { int a(); int b(); };
extern "C" G4506B9* g4D34D0_4506B9;
struct Loc4506B9 { char pad[0x10]; void init(); void m(int, int, int, int); };
struct S4506B9 { void m1(); void m2(Loc4506B9*); void m3(); void m4(); void f(); };
void S4506B9::f() { Loc4506B9 local; local.init(); local.m(0xa, 0xa, g4D34D0_4506B9->b(), g4D34D0_4506B9->a()); m1(); m2(&local); m3(); m4(); }

struct P46D38C { int f0; unsigned short f4; };
struct Sub46D38C { int m(); };
extern "C" void* ext48BBCD_46D38C(int);
extern "C" void ext48BBDF_46D38C(void*);
struct S46D38C { char pad[0x441]; Sub46D38C* f441; void m402491(int, P46D38C*, int, int); void f(unsigned short a); };
void S46D38C::f(unsigned short a) { P46D38C* p = (P46D38C*)ext48BBCD_46D38C(6); if (p) { p->f0 = f441->m(); p->f4 = a; m402491(4, p, 6, 1); ext48BBDF_46D38C(p); } }

struct S48983C { char pad[0x3f0]; int f3f0; void m1(int); void m2(int); void f(int* arg); };
void S48983C::f(int* arg) { m1(0); if (arg == 0) { f3f0 = 2; } else { ext499c40((int)((char*)this + 0xe84), (void*)arg, 0x3e8); f3f0 = 1; } m2(0); }

struct Arg48FCC8 { int m(void*, unsigned int); };
struct S48FCC8 { char pad[0x340]; unsigned short f340; int f(Arg48FCC8* arg); };
int S48FCC8::f(Arg48FCC8* arg) { if (!arg->m(this, 0x300) || !arg->m((char*)this + 0x300, 0x40) || !arg->m((void*)(unsigned)f340, 2)) return 0; return 1; }

struct St16_4928 { int a; int b; int c; int d; void f(int, int); };
struct P4928 { char pad[4]; unsigned short f4; };
struct Arg4928D8 { void m(St16_4928*, unsigned short); };
struct S4928D8 { char pad[0x2c]; int f2c; int f30; char pad2[0xc]; unsigned char f40; P4928* m492769(unsigned char); void f(Arg4928D8* obj, St16_4928* s, int extra); };
void S4928D8::f(Arg4928D8* obj, St16_4928* s, int extra) { St16_4928 local = *s; local.f(f2c, f30); obj->m(&local, m492769(f40)->f4); }

struct P41DF33 { char pad[3]; unsigned short f3; char pad2; unsigned char f6; unsigned char f7; };
struct R41DF33; struct G41DF33 { R41DF33* m(unsigned short, unsigned char); };
extern "C" G41DF33* g4D34C8_41DF33;
struct R41DF33 { void n(); };
struct Arg41DF33 { unsigned short id; };
struct S41DF33 { P41DF33* get(unsigned short); void m2(Arg41DF33*); void f(Arg41DF33* arg); };
void S41DF33::f(Arg41DF33* arg) { P41DF33* p = get(arg->id); switch (p->f6) { case 0: ((G41DF33*)g4D34C8_41DF33)->m(p->f3, p->f7)->n(); break; } m2(arg); }


struct S45DF9E { char* f0; char pad[4]; int f8; int fc; int chk(unsigned char); char* f(); };
char* S45DF9E::f() { char* p = f0; while (!(chk((unsigned char)*p) & 0xff)) { if (*p++ == 0 || p > (char*)(f8 + fc)) return 0; } f0 = p; return p; }

extern "C" int f499385(int);
extern "C" double d4B3000_411F40;
struct S411F40 { char f0; char f1; int f(int, int); };
int S411F40::f(int a, int b) { return (int)((double)(f499385((a & 0xff) - (unsigned char)f0) + f499385((b & 0xff) - (unsigned char)f1)) / d4B3000_411F40); }

class V496298 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual int __stdcall m(int, int); };
struct S496298 { char pad[4]; V496298* f4; int f8; char pad2[0x20]; void* f2c; char pad3[8]; int f38; void f495d74(); int f(); };
int S496298::f() { void* p = f2c; if (!p) return 0; f38 = f4->m(f8, 0); if (f38) { f495d74(); return 0; } return 1; }


extern "C" int g548FB0_4466A3;
struct S4466A3 { int f(char*, int); };
__declspec(naked) int S4466A3::f(char*, int) {
	__asm {
		push ebp
		mov ebp, esp
		push ecx
		push ebx
		push esi
		mov [ebp-4], ecx
		mov ecx, [ebp+0xc]
		mov esi, [ebp+8]
		xor ebx, ebx
		xor eax, eax
	L4466A3:
		lodsb
		mul ecx
		add ebx, eax
		loop L4466A3
		mov g548FB0_4466A3, ebx
		mov eax, g548FB0_4466A3
		pop esi
		pop ebx
		mov esp, ebp
		pop ebp
		ret 8
	}
}

struct S477D6B { char pad[0x20]; int f20; int f24; int f28; int f2c; void m1(); void m2(int, int, int, int); void m3(int); void f(int, int, int); };
void S477D6B::f(int a, int b, int c) { m1(); m2(a, 0, 0, 0xffff); m3(0x40); f20 = c; f24 = c; f28 = GetTickCount(); f2c = 1; }

struct A45CC43 { char pad[0x10]; char* f10; };
struct S593_45CC43 { void m(unsigned char, char, char, char); };
void f45CC43(A45CC43* a, S593_45CC43* obj) { char* p = (char*)a->f10 + 8; for (unsigned short i = 0; i < 0x100; i++) { obj->m(i, p[0], p[1], p[2]); p += 3; } }

extern "C" int ext499A80_438250(const char*);
extern "C" void ext499B50_438250(void*, const char*);
struct S438250 { char pad[0x20]; char* f20; void f(char*); };
void S438250::f(char* s) { if (f20 != 0) ext48BBDF((int)f20); f20 = 0; if (s != 0) { f20 = (char*)ext48BBCD_46D38C(ext499A80_438250(s) + 1); ext499B50_438250(f20, s); } }

struct S455640 { char* f0; char pad[0x496]; int f49a; void f(char*); };
void S455640::f(char* s) { if (f0 != 0) ext48BBDF((int)f0); f0 = (char*)ext48BBCD_46D38C(ext499A80_438250(s) + 1); if (f0 != 0) ext499B50_438250(f0, s); f49a = 0; }

struct S4236CF { char pad[6]; unsigned short f6; unsigned short f8; char pad2[0xa1]; unsigned char fab; char pad3[6]; unsigned short fb2; void m(int, int, int, int); int f(); };
int S4236CF::f() { unsigned short v = f6; if (fab == 7) v = fb2; if (v < f8) m(7, v + 1, 0, 0); return 1; }

struct S423739 { char pad[6]; unsigned short f6; unsigned short f8; char pad2[0xa1]; unsigned char fab; char pad3[6]; unsigned short fb2; void m(int, int, int, int); int f(); };
int S423739::f() { unsigned short v = f6; if (fab == 7) v = fb2; if (v > 0) v--; m(7, v, 0, 0); return 1; }


struct M4774B1 { void m(unsigned short); };
struct S4774B1 { char pad[0x43]; char* f43; unsigned short f47; unsigned short f49; M4774B1* f4b; void f(); };
void S4774B1::f() { if (f49 < f47 - 2) { if (f49 < strlen495(f43)) { f49++; f4b->m(f49); } } }

struct S41F0ED { unsigned f0; unsigned f4; unsigned f8; unsigned fc; void m(); int f(); };
int S41F0ED::f() { if (f4 >= f0) return -1; int r = f8; if (fc < f8) fc = f8; f8++; f4++; m(); return r; }

struct S48A118 { char pad[0x3f0]; int f3f0; char pad2[0x7d4]; int fbc8; int fbcc; int fbd0; int fbd4; void m1(int); void m2(int); void m3(int); void f(int); };
void S48A118::f(int x) { m1(0); f3f0 = 4; fbc8 = 2; fbcc = 2; fbd0 = 2; fbd4 = 2; m2(2); m3(0); }

struct Blk13C_474E36 { char d[0x13c]; };
struct S474E36 { char pad[0x24]; char* f24; unsigned short f28; void m(); void f(unsigned short, void*); };
void S474E36::f(unsigned short a, void* b) { if (a < f28) { if (b == 0) { f24[a * 0x13c] = 0; } else { *(Blk13C_474E36*)(f24 + a * 0x13c) = *(Blk13C_474E36*)b; } } m(); }

struct S48B84E { void* f0; int f(char*, unsigned short); };
int S48B84E::f(char* buf, unsigned short count) { unsigned read; unsigned int n = 0; char c; do { if (ReadFile(f0, &c, 1, &read, 0)) n++; else return 0; if (n < count - 1) buf[n - 1] = c; } while (c != 0); return 1; }


struct Blk16_43AC20 { int a; int b; int c; int d; };
struct G43AC20 { int m1(unsigned short, int, int); Blk16_43AC20* m2(); };
extern "C" G43AC20* g548FB4_43AC20;
struct S43AC20 { char pad[0x20]; Blk16_43AC20 f20; int f30; void m490614(int); void m401cf8(int); void f(unsigned short); };
void S43AC20::f(unsigned short a) { m490614(g548FB4_43AC20->m1(a, 0, 0xffff)); m401cf8(0x7200); f30 = 0; f20 = *g548FB4_43AC20->m2(); }


struct S606_4541BC { void f(); int m401f00(); int m403116(); void m4010ff(); };
struct G566288_4541BC { S606_4541BC* m401ad2(); };
extern "C" G566288_4541BC* g566288_4541BC;
extern "C" void* f4019dd_4541BC(int);
struct S4541BC { char pad[0x12]; int f12; char pad2[8]; char f1e; int f1f; int f23; void m401046(void*); void f(); };
void S4541BC::f() { f12 = 1; g566288_4541BC->m401ad2()->f(); f1f = 0; f23 = 0; f1e = -1; m401046(f4019dd_4541BC(0x206)); }

struct G4D34D0_458CFA { int m1(char, char); void* m2(char, char, char); };
struct R401CB7_458CFA { int m(); };
struct G56228C_458CFA { void m4(unsigned short, int, int); };
extern "C" G4D34D0_458CFA* g4D34D0_458CFA;
extern "C" G56228C_458CFA* g56228C_458CFA;
struct S458CFA { char pad[0x81]; char f81; void f(unsigned short, unsigned char, unsigned char); };
void S458CFA::f(unsigned short a, unsigned char b, unsigned char c) { if (g4D34D0_458CFA->m1(b, c)) { if (((R401CB7_458CFA*)g4D34D0_458CFA->m2(b, c, f81))->m()) { g56228C_458CFA->m4(a, b, c); } } }

struct Local412743 { char pad[0x10]; void m401591(int, int, int, int); };
struct Ptr412743 { void m401096(); void m402eb9(unsigned char); };
struct S412743 { void* m402cb1(unsigned char, unsigned char, unsigned char); void m4025e0(Local412743*, int); void f(unsigned char, unsigned char, unsigned char, unsigned char); };
void S412743::f(unsigned char a, unsigned char b, unsigned char c, unsigned char d) { Local412743 loc; loc.m401591(a - 1, b - 1, 3, 3); { Ptr412743* p = (Ptr412743*)m402cb1(a, b, c); p->m401096(); p->m402eb9(d); m4025e0(&loc, 0xff); } }

struct Slot45A596 { int m401c3f(); };
struct Blk16_45A596 { int a; int b; int c; int d; };
struct S45A596 { char pad[0x35e]; char f(Blk16_45A596*); };
char S45A596::f(Blk16_45A596* src) { unsigned char i; { char* p = (char*)this + 0x35e; for (i = 0; i < 10; i++, p += 0x10) { if (!((Slot45A596*)p)->m401c3f()) { *(Blk16_45A596*)p = *src; return i; } } } return -1; }

struct T401D16_46BC4D { void m(unsigned int); };
struct T40106E_46BC4D { void m(char*); };
extern "C" void f499afb_46BC4D(char*, void*, unsigned int);
struct S46BC4D { char pad[0x445]; char f445; char pad2[0x34]; T40106E_46BC4D* f47a; char pad3[0x20]; T401D16_46BC4D* f49e; void* m40297d(int); void f(unsigned int); };
void S46BC4D::f(unsigned int arg) { char buf[0xbb8]; f49e->m(arg); f445 = 1; f499afb_46BC4D(buf, m40297d(0x3a), arg); f47a->m(buf); }

struct V491A24_48F6F5 { void m491a24(); };
struct V48F6F5 { virtual int vf(int); };
struct S48F6F5 { char pad[0x350]; V491A24_48F6F5* f350; int f354; void f(); };
void S48F6F5::f() { if (f350) { f350->m491a24(); V48F6F5* q = (V48F6F5*)f350; V48F6F5* p = q; p ? p->vf(1) : 0; } f350 = 0; f354 = 0; }


struct S4957B3 { char pad[0x1a]; int f1a; void f(char*); };
void S4957B3::f(char* arg) { if (arg == 0 || *arg == 0) return; if (f1a) ext48BBDF(f1a); f1a = ext48BBCD(ext499A80_438250(arg) + 1); if (f1a) ext499B50_438250((void*)f1a, arg); }

struct Ptr41DE35 { char pad[1]; unsigned short f1; char pad2[3]; char f6; char f7; unsigned short f8; };
struct S41DE35 { unsigned short m402716(unsigned short, unsigned short); Ptr41DE35* m401ee7(unsigned short); unsigned short f(unsigned short, char); };
unsigned short S41DE35::f(unsigned short a, char b) { unsigned short v = m402716(0xffff, a); if (v == 0xffff) return -1; Ptr41DE35* p = m401ee7(v); p->f6 = 1; p->f7 = b; p->f1 = 0xffff; p->f8 = 0xf000; return v; }

struct S47D5A9 { unsigned char f0; unsigned char f1; char pad[4]; unsigned char f6; int f(); };
int S47D5A9::f() { switch (f1) { case 3: case 4: case 5: case 14: f6++; if (f6 > 100) f6 = 0; break; default: if (f0 < 0x4b) f0++; else return 0; break; } return 1; }

struct S491C25_490798 { void m(void*); };
extern "C" void h490798_m();
struct S490798 { char pad[0x15]; unsigned short f15; char pad2[5]; S491C25_490798* f1c; void f(int); };
void S490798::f(int arg) {
    __asm {
        mov eax, dword ptr [ebp-4]
        xor ecx, ecx
        mov cx, word ptr [eax+0x15]
        and ecx, 4
        neg ecx
        sbb ecx, ecx
        inc ecx
        cmp ecx, dword ptr [ebp+8]
        je Ldone490798
        cmp dword ptr [ebp+8], 0
        je Lelse490798
        mov edx, 4
        not edx
        mov eax, dword ptr [ebp-4]
        xor ecx, ecx
        mov cx, word ptr [eax+0x15]
        and ecx, edx
        mov edx, dword ptr [ebp-4]
        mov word ptr [edx+0x15], cx
        jmp Lafter490798
    Lelse490798:
        mov eax, 4
        mov ecx, dword ptr [ebp-4]
        xor edx, edx
        mov dx, word ptr [ecx+0x15]
        or edx, eax
        mov eax, dword ptr [ebp-4]
        mov word ptr [eax+0x15], dx
    Lafter490798:
        mov ecx, dword ptr [ebp-4]
        cmp dword ptr [ecx+0x1c], 0
        je Ldone490798
        mov edx, dword ptr [ebp-4]
        push edx
        mov eax, dword ptr [ebp-4]
        mov ecx, dword ptr [eax+0x1c]
        call h490798_m
    Ldone490798:
    }
}

struct S493EA8_44681B { void m(char*); };
extern "C" unsigned short w4C38B9_44681B;
extern "C" char g4C063C_44681B[];
extern "C" unsigned char b4C3799_44681B;
struct S44681B { char pad[0x375]; S493EA8_44681B* f375; char pad2[4]; S490798* f37d; void f(); };
void S44681B::f() { unsigned short p = w4C38B9_44681B; char buf[0xc8]; ext499afb(buf, (int)g4C063C_44681B, p); if (b4C3799_44681B == 2) { f375->m(buf); } else { f37d->f(0); } }

struct V45A7CC { virtual int vf(int); unsigned char m401c12(void*, unsigned int); };
extern "C" V45A7CC* g56499c_45A7CC;
extern "C" int g5649aa_45A7CC;
extern "C" unsigned char b5649A0_45A7CC;
char f45A7CC() { if (g56499c_45A7CC) { V45A7CC* q = (V45A7CC*)g56499c_45A7CC; V45A7CC* p = q; p ? p->vf(1) : 0; } g56499c_45A7CC = 0; if (g5649aa_45A7CC != 0) ext48BBDF(g5649aa_45A7CC); g5649aa_45A7CC = 0; b5649A0_45A7CC = 0; return 1; }

struct S412E21 { void f(); };
__declspec(naked) void S412E21::f() {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0x10
        push ebx
        push edi
        mov dword ptr [ebp-0x10], ecx
        mov eax, dword ptr [ebp-0x10]
        mov ecx, dword ptr [eax]
        add ecx, 0xb
        mov dword ptr [ebp-0xc], ecx
        mov edx, dword ptr [ebp-0x10]
        mov eax, dword ptr [ebp-0x10]
        mov ecx, dword ptr [edx+8]
        imul ecx, dword ptr [eax+0xc]
        mov dword ptr [ebp-4], ecx
        mov dword ptr [ebp-8], 0x17
        mov ebx, dword ptr [ebp-8]
        xor eax, eax
        mov edi, dword ptr [ebp-0xc]
        mov ecx, dword ptr [ebp-4]
    L412E21:
        mov word ptr [edi], ax
        add edi, ebx
        loop L412E21
        pop edi
        pop ebx
        mov esp, ebp
        pop ebp
        ret
    }
}

struct S41312F { void f(); };
__declspec(naked) void S41312F::f() {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0x10
        push ebx
        push edi
        mov dword ptr [ebp-0x10], ecx
        mov eax, dword ptr [ebp-0x10]
        mov ecx, dword ptr [eax]
        add ecx, 0xe
        mov dword ptr [ebp-0xc], ecx
        mov edx, dword ptr [ebp-0x10]
        mov eax, dword ptr [ebp-0x10]
        mov ecx, dword ptr [edx+8]
        imul ecx, dword ptr [eax+0xc]
        mov dword ptr [ebp-4], ecx
        mov dword ptr [ebp-8], 0x17
        mov ebx, dword ptr [ebp-8]
        xor eax, eax
        mov edi, dword ptr [ebp-0xc]
        mov ecx, dword ptr [ebp-4]
    L41312F:
        mov byte ptr [edi], al
        add edi, ebx
        loop L41312F
        pop edi
        pop ebx
        mov esp, ebp
        pop ebp
        ret
    }
}

struct S449FB4 { char pad[0x10]; int f10; char pad2[0x14]; int f28; int arr[8]; int f4c; int f50; int f54; void f(); };
void S449FB4::f() {
    f28 = 0;
    for (unsigned short i = 0; i < 8; i++) arr[i] = 0;
    f4c = 0;
    f50 = 0;
    f54 = 0;
    f10 = 0;
}

struct S488604 { char pad[0x3f0]; int f3f0; int f3f4; void m402c43(int); void m402009(int); int f(); };
int S488604::f() {
    int r = 8;
    m402c43(0);
    switch (f3f0) {
    case 7: r = 0; break;
    case 8: r = f3f4; f3f0 = 5; break;
    case 4: r = 2; break;
    }
    m402009(0);
    return r;
}

struct Q458AE7 { void m401e88(unsigned short, unsigned char, unsigned char); };
struct P458AE7 { int f0; int f4; char pad[4]; Q458AE7* f0c; };
struct G5625DC { void m402905(unsigned char, unsigned char, unsigned char); };
extern G5625DC g5625dc;
struct S458AE7 { char pad[0x81]; unsigned char f81; P458AE7* m4024e1(unsigned char); void f(unsigned char, unsigned short, unsigned char, unsigned char, unsigned char); };
void S458AE7::f(unsigned char a, unsigned short b, unsigned char c, unsigned char d, unsigned char e) {
    P458AE7* p = m4024e1(a);
    if (p->f0 != 0) {
        if (p->f4 != 0) {
            p->f0c->m401e88(b, c, d);
        } else if (a == f81) {
            g5625dc.m402905(e, c, d);
        }
    }
}

struct S473EBA { char pad[0x20]; int f20; void m490775(); void f(char*); };
void S473EBA::f(char* arg) {
    if (f20) ext48BBDF(f20);
    if (arg == 0) {
        f20 = 0;
    } else {
        f20 = ext48BBCD(ext499A80_438250(arg) + 1);
        if (f20) ext499B50_438250((void*)f20, arg);
    }
    m490775();
}

struct S48CCDA { unsigned short f0; unsigned short f2; void m48c0ff(int, int, int, int); void f(int, int, int, int, unsigned short); };
void S48CCDA::f(int a, int b, int c, int d, unsigned short e) {
    if (e >= f2) {
        m48c0ff(a, b, c, d);
    } else {
        unsigned short old = f2;
        f2 = e;
        m48c0ff(a, b, c, d);
        f2 = old;
    }
}

struct P40AD44 { char pad[0x666]; unsigned char arr[4]; };
struct S40AD44 { char pad[0xa]; unsigned char arr[4]; P40AD44* m402c1b(); unsigned short f(unsigned char); };
unsigned short S40AD44::f(unsigned char a) {
    P40AD44* p = m402c1b();
    for (unsigned short i = 0; i < 4; i++) {
        if (p->arr[i] == a) return arr[i];
    }
    return 0;
}

struct S44E934 { int f0; int arr[4]; char pad[0x30]; int f44; int f48; int f4c; char pad2[0x1d]; int f6d; void f(); };
void S44E934::f() {
    for (unsigned short i = 0; i < 4; i++) arr[i] = 0;
    f0 = 0;
    f48 = 0;
    f4c = 0;
    f44 = 0;
    f6d = 0;
}

struct S489FB4 { char pad[0xbc8]; int fbc8; void m402c43(int); void m4028fb(int); void m402009(int); void f(int); };
void S489FB4::f(int a) {
    m402c43(0);
    fbc8 = 1;
    switch (a) {
    case 13: m4028fb(10); break;
    case 14: m4028fb(11); break;
    case 15: m4028fb(12); break;
    default: m4028fb(1); break;
    }
    m402009(0);
}

struct S48D381 { char pad[4]; unsigned short f4; char* f6; void f(unsigned short, unsigned short, unsigned short, unsigned char); };
void S48D381::f(unsigned short a, unsigned short b, unsigned short c, unsigned char d) {
    char* z = f6 + a + c * f4;
    for (unsigned short i = a; i < b; i++, z++) *z = d;
}

struct T411571 { unsigned char f0; char pad[0x3b]; int m403143(); void m4019ba(unsigned short); };
struct S411571 { int m402248(); T411571* m40337d(int); void f(unsigned short); };
void S411571::f(unsigned short a) {
    unsigned short n = m402248() + 1;
    T411571* p = m40337d(0);
    for (unsigned short i = 0; i < n; i++, p++) {
        if (p->f0 != 0x11) continue;
        if (p->m403143()) p->m4019ba(a);
    }
}

struct C47CED4 { char pad[0x17]; };
extern "C" int (*g5661e4)(void*);
struct S47CED4 { int f(unsigned char, unsigned char, unsigned short); };
int S47CED4::f(unsigned char b, unsigned char c, unsigned short count) {
    C47CED4* p = (C47CED4*)g4d34d0->m402cb1(b, c);
    unsigned short i;
    for (i = 0; i < count; i++, p++) {
        if (!g5661e4(p)) return 0;
    }
    return 1;
}

struct V465870 { int m4015d7(); int m402e82(int); };
struct S465870 { char pad[0x441]; V465870* f441; void m402491(int, int, int, int); void f(); };
void S465870::f() {
    if (f441) {
        if (f441->m4015d7()) m402491(1, 0, 0, 0);
        V465870* q = (V465870*)f441;
        V465870* p = q;
        p ? p->m402e82(1) : 0;
    }
    f441 = 0;
}

extern "C" unsigned char g4C03A4_40CE8C[];
extern "C" unsigned char g4BBE40_40CE8C[];
struct S40CE8C { char pad[0xa]; unsigned char fA; int f(unsigned char); };
int S40CE8C::f(unsigned char a) {
    unsigned char z = 0x64;
    for (unsigned short i = 0; i < 5; i++) {
        if (g4C03A4_40CE8C[i] == a) {
            z = g4BBE40_40CE8C[i];
            break;
        }
    }
    return fA >= z;
}

struct G4D34C8_42152E { unsigned short m403229(unsigned char, unsigned char, unsigned char); void* m40337d(unsigned short); };
extern G4D34C8_42152E* g4d34c8;
struct S42152E { char pad[3]; unsigned char f3; char pad2[4]; unsigned char f8; unsigned char f9; int m402d74(void*); void m401523(int); void m4031c0(int, int); int f(); };
int S42152E::f() {
    unsigned short v = g4d34c8->m403229(f8, f9, f3);
    if (v == 0xffff) return 0;
    if (!m402d74(g4d34c8->m40337d(v))) return 0;
    m401523(1);
    m4031c0(0, 0xfa);
    return 1;
}

extern "C" unsigned char g56268A_44E0B9[];
struct E594_44E0B9 {};
struct S594_44E0B9 { E594_44E0B9* m401d70(unsigned char); void m48fbff(int, E594_44E0B9*); };
struct S44E0B9 { char pad[0x90]; S594_44E0B9* f90; void f(); };
void S44E0B9::f() {
    for (unsigned short i = 0; i < 8; i++) {
        if (g56268A_44E0B9[i] != 0xff) {
            f90->m48fbff(i + 0xe5, f90->m401d70(g56268A_44E0B9[i]));
        }
    }
}

struct S44F14F { void f(int, unsigned char, int, unsigned short*); };
void S44F14F::f(int a1, unsigned char a2, int a3, unsigned short* out) {
    if (a2 + *out > g4d34d0->count() - 2) {
        if (a2 >= g4d34d0->count() - 1) *out = 0;
        else *out = g4d34d0->count() - 1 - a2;
    }
}

struct G4D34BC_40F926 { void m40294b(unsigned char, unsigned char); void m40264e(unsigned char, unsigned char); void m401eec(unsigned char, unsigned char); void m402cac(unsigned char, unsigned char); };
extern G4D34BC_40F926* g4d34bc;
struct P40F926 { unsigned char f0; unsigned char f1; int m402658(); };
struct S40F926 { P40F926* m40337d(unsigned short); void m401a55(int); void f(unsigned short*); };
void S40F926::f(unsigned short* arg) {
    P40F926* p = m40337d(*arg);
    if (!p->m402658()) g4d34bc->m40294b(p->f1, p->f0);
    else g4d34bc->m40264e(p->f1, p->f0);
    m401a55(*arg);
    *arg = 0xffff;
}

extern "C" int ext40145b(int);
struct S440CFE { void f(); };
void S440CFE::f() {
    for (unsigned short i = 0; i < 10; i++) {
        ext499c40((int)((char*)this + i * 0x78 + 0x381), (void*)ext40145b(0xca), 0x77);
    }
    ext499c40((int)((char*)this + 0x7b9), (void*)ext40145b(0xcb), 0x77);
}

struct S4310B8 { unsigned char bits[0x78]; unsigned char arr[0x7a]; unsigned short f2; char f(); };
char S4310B8::f() {
    if (arr[f2] == 0) f2++;
    arr[f2]--;
    return bits[f2];
}

struct S439588 { char pad[0x20]; int f20; void m490775(); void f(char*); };
void S439588::f(char* arg) {
    if (f20) ext48BBDF(f20);
    f20 = 0;
    if (arg != 0) {
        f20 = ext48BBCD(ext499A80_438250(arg) + 1);
        if (f20) ext499B50_438250((void*)f20, arg);
    }
    m490775();
}

struct S490A81 { int f0; int f4; int f8; unsigned char arr[0x100]; unsigned char f10c; unsigned char f10d; unsigned short f10e; void f(); };
void S490A81::f() {
    f0 = 0;
    f8 = 0;
    f10c = 0;
    f10d = 0;
    for (unsigned short i = 0; i < 0x100; i++) arr[i] = 0;
    f10e = 0;
}

struct E48F461 { unsigned char f0; int f1; int f5; };
struct S48F461 { unsigned short f0; char pad[0x28]; E48F461 arr[6]; char f(int, int, int); };
char S48F461::f(int a, int b, int c) {
    if (f0 & 1) {
        for (int i = 0; i < 6; i++) {
            if (arr[i].f0 && arr[i].f1 == a && arr[i].f5 == b) return 1;
        }
        return 0;
    } else {
        return 1;
    }
}

struct S48FB3A { unsigned char arr[0x100][3]; char pad[0x40]; unsigned short f340; void f(); };
void S48FB3A::f() {
    for (unsigned short i = 0; i < 0x100; i++) {
        arr[i][0] = 0;
        arr[i][1] = 0;
        arr[i][2] = 0;
    }
    f340 = 0;
}

struct P41E9AF { unsigned char f0; char pad[5]; unsigned char f6; char pad2[1]; unsigned short f8; };
struct S41E9AF { P41E9AF* m401ee7(unsigned short); void m4021a3(unsigned short*); void f(unsigned short); };
void S41E9AF::f(unsigned short arg) {
    P41E9AF* p = m401ee7(arg);
    if (p->f6 >= 2) {
        if (p->f0 == 0) p->f0 = 4;
        else p->f0 = 1;
    } else if (p->f6 == 0) {
        if (p->f0 == 0) {
            m4021a3(&arg);
            return;
        }
        p->f0 = 1;
    }
    p->f8 = 0;
}

struct P42652A { void m4025ef(unsigned short, unsigned short); int m402446(); };
struct S42652A { char pad[0x20]; unsigned short arr[1]; int m4012d5(); P42652A* m401816(unsigned short); unsigned short f(unsigned short); };
unsigned short S42652A::f(unsigned short arg) {
    int p = m4012d5();
    if (p == -1) return -1;
    unsigned short a = (unsigned short)p;
    P42652A* q = m401816(a);
    q->m4025ef(a, arg);
    arr[q->m402446() & 0xff]++;
    return a;
}

struct P431211 { unsigned char arr[0x78]; char pad[0x78]; unsigned short f_f0; unsigned short f_f2; };
struct S431211 { int m4012d5(); P431211* m402ec8(unsigned short); unsigned short f(); };
unsigned short S431211::f() {
    int r = m4012d5();
    if (r == -1) return -1;
    unsigned short p = (unsigned short)r;
    unsigned int q;
    P431211* a = m402ec8(p);
    for (q = 0; q < 0x78; q++) a->arr[q] = 0xff;
    a->f_f0 = 1;
    a->f_f2 = 0;
    return p;
}

struct L477CEE { char d[16]; int m401f19(); int m402b99(); };
struct Q48C021 { void m48c021(int, int, int); };
struct V477CEE { virtual void a(); virtual void b(); virtual void c(); virtual void v(); };
struct Q477CEE { V477CEE* m4929cc(); };
struct S477CEE {
    char pad[0x20];
    Q48C021* f20;
    void m4906b1(L477CEE*);
    Q477CEE* m402d2e(int, int);
    int m4034b8();
    int m402cf7(int);
    void f(int);
};
void S477CEE::f(int arg) {
    L477CEE x;
    m4906b1(&x);
    m402d2e(arg, m4034b8())->m4929cc()->v();
    if (m402cf7(4) == 0 && f20 != 0) {
        f20->m48c021(arg, x.m402b99(), x.m401f19());
    }
}

struct S407129 { unsigned char f0; unsigned char f1; int f(unsigned char, unsigned char); };
int S407129::f(unsigned char a, unsigned char b) {
    int d1 = a - f0;
    int d2;
    if (f499385(d1) > 1 || f499385(d2 = b - f1) > 1) return 0;
    return (d1 == 0 && d2 == 0) ? 0 : 1;
}

struct Sub4964BC { char pad[4]; int f4; unsigned char m616(); int m619(); unsigned char m617(); void m492ad6(); };
struct S4964BC { char pad[0x12]; unsigned short f12; char pad2[0xc]; Sub4964BC sub; void f(); };
void S4964BC::f() {
    if (sub.m616()) {
        do {
            if ((bool)sub.f4) {
                if (sub.m619()) ext48BBDF(sub.m619());
            }
        } while (sub.m617());
    }
    sub.m492ad6();
    f12 = 0;
}

struct S45E7DF { unsigned short f0; int f2; unsigned short* f6; void m401aeb(); void f(unsigned short); };
void S45E7DF::f(unsigned short a) {
    f0 = a;
    m401aeb();
    f6 = (unsigned short*)ext48BBCD(f0 * 2);
    if (f6 == 0) return;
    for (unsigned int i = 0; i < f0; i++) f6[i] = 0xffff;
    f2 = 0;
}

struct S40ED40 { int m402392(unsigned short, unsigned short); unsigned short f(); };
unsigned short S40ED40::f() {
    unsigned short p = 0;
    unsigned short i;
    for (unsigned short j = 0; j < 10; j++) {
        for (i = 0; i < 10; i++) {
            if (m402392(i, j)) p++;
        }
    }
    return p;
}

struct R413204 { void m402072(); };
struct S413204 { char pad[8]; unsigned int f8; unsigned int fc; R413204* m402cb1(unsigned char, unsigned char, unsigned char); void m403413(); void f(unsigned char); };
void S413204::f(unsigned char arg) {
    for (unsigned short i = 0; i < fc; i++) {
        for (unsigned short j = 0; j < f8; j++) {
            m402cb1(j, i, arg)->m402072();
        }
    }
    m403413();
}

struct P41DC5B { unsigned char f0; unsigned short f1; unsigned short f3; unsigned char f5; unsigned char pad[2]; unsigned short f8; };
struct S41DC5B { int m4012d5(); P41DC5B* m401ee7(unsigned short); unsigned short f(unsigned short, unsigned short); };
unsigned short S41DC5B::f(unsigned short arg1, unsigned short arg2) {
    int a = m4012d5();
    if (a == -1) return -1;
    unsigned short p = (unsigned short)a;
    P41DC5B* q = m401ee7(p);
    q->f3 = arg2;
    q->f1 = arg1;
    q->f0 = 1;
    q->f8 = 0;
    q->f5 = ((P41DC5B*)g4d34c8->m40337d(arg2))->f1;
    return p;
}

struct S441EF3 { char pad[0x44]; unsigned char f44; char pad2[0x33c]; unsigned short f381; unsigned short f(); };
unsigned short S441EF3::f() {
    if (f44 < 3) return 0xffff;
    if (f44 > 8) return 0xffff;
    if (f381 == 0xffff) return 0xffff;
    P4422A1* p = g4d34cc->get(f381);
    if (!p->check()) return 0xffff;
    return p->get();
}

struct S48D3F9 { char pad[4]; unsigned short f4; char* f6; void f(unsigned short, unsigned short, unsigned short, char); };
void S48D3F9::f(unsigned short start, unsigned short end, unsigned short off, char val) {
    char* q = f6 + off + start * f4;
    for (unsigned short p = start; p < end; p++) {
        *q = val;
        q += f4;
    }
}

struct R48D96F { int f0; int f4; int f8; int fc; };
struct S48D96F { unsigned char f(int, int, R48D96F*); };
unsigned char S48D96F::f(int x, int y, R48D96F* r) {
    unsigned char f = 0;
    if (x < r->f0) f = f | 1;
    else if (x > r->f8) f = f | 2;
    if (y < r->f4) f = f | 4;
    else if (y > r->fc) f = f | 8;
    return f;
}

struct I497D06 {
    virtual void __stdcall v0(); virtual void __stdcall v1(); virtual void __stdcall v2(); virtual void __stdcall v3();
    virtual void __stdcall v4(); virtual void __stdcall v5(); virtual void __stdcall v6(); virtual void __stdcall v7();
    virtual void __stdcall v8(); virtual void __stdcall v9(); virtual void __stdcall v10(); virtual void __stdcall v11();
    virtual void __stdcall v12(); virtual void __stdcall v13(); virtual void __stdcall v14();
    virtual void __stdcall m(int);
};
struct S497D06 { char pad[0x16]; I497D06* f16; void f(unsigned char); };
void S497D06::f(unsigned char a) {
    int d = 0x64 - a;
    if (a == 0) a = 1;
    if (a == 0x64) f16->m(0);
    else f16->m(-(d * d / 2.5));
}

extern "C" void __cdecl m499050(void*, void*, int);
struct R46D405 { void m49687c(void*, int, int); };
struct S46D405 { char pad[0x441]; R46D405* f441; void f(int, void*, int, int); };
void S46D405::f(int arg1, void* src, int n, int unused) {
    int p = n + 0x38;
    char* q = (char*)ext48BBCD(p);
    if (q != 0) {
        char* a = q;
        *(int*)a = arg1;
        *(int*)(a + 9) = n;
        if (src != 0) m499050(q + 0x38, src, n);
        f441->m49687c(q, p, 1);
        ext48BBDF((int)q);
    }
}

struct S420248 { char pad[0x3b]; unsigned short arr[1]; unsigned short m4017da(unsigned char); void f(unsigned char); };
void S420248::f(unsigned char a) {
    unsigned short v = m4017da(a);
    v++;
    arr[a] &= 0xffff8000;
    arr[a] |= v;
}

struct P4532E9 { int m4033a0(int); };
extern "C" void __cdecl free499390(void*);
struct S4532E9 { P4532E9** arr; unsigned int f4; void m40152d(); void f(); };
void S4532E9::f() {
    P4532E9* a;
    P4532E9* q;
    for (unsigned int p = 0; p < f4; p++) {
        if (arr[p] != 0) {
            a = arr[p];
            q = a;
            q ? q->m4033a0(1) : 0;
        }
    }
    P4532E9** r = arr;
    free499390(r);
    m40152d();
}

struct S40C76B { char pad[0x2b]; unsigned char arr1[1]; unsigned char arr2[4]; void f(unsigned char); };
void S40C76B::f(unsigned char a) {
    if (arr1[a] != 0xff) {
        arr1[a] = 0xff;
        for (unsigned short i = a; i < 4; i++) arr1[i] = arr2[i];
        arr1[4] = 0xff;
    }
}

struct G421C56 { int m402630(unsigned char, unsigned char); };
struct S421C56 { char pad[3]; unsigned char f3; char pad2[0x32]; unsigned char f36; int m403210(); int m40213a(); int f(unsigned char); };
int S421C56::f(unsigned char a) {
    if (!m403210()) return 0;
    if (m40213a()) return 0;
    switch (f36) {
    case 3:
    case 9:
    case 10:
    case 11:
        return 0;
    }
    if (f3 != a && !((G421C56*)&g562628)->m402630(a, f3)) return 1;
    return 0;
}

struct P4351A4 { unsigned short m402dce(); virtual void v0(); virtual void m(int); };
struct S4351A4 { char pad[0x382]; P4351A4* f382; char pad2[0xa]; P4351A4* arr[12]; void f(int); };
void S4351A4::f(int arg) {
    for (unsigned short p = 0; p < 12; p++) {
        P4351A4* q = arr[p];
        if (q->m402dce() != 0xffff) q->m(arg);
    }
    f382->m(arg);
}

struct Sub47D522 { void m48bc6e(int, int, int, int); void m48bda5(int, int); void m48bcce(int, int); };
struct G47D522 { void m4022e3(void*); };
struct E47D522 { int a; int b; };
extern E47D522 g4c3480[];
extern E47D522 g4c3484[];
struct S47D522 { unsigned char f0; char pad[9]; Sub47D522 sub; char pad2[0x11]; unsigned char f1c; unsigned char f1d; void f(); };
void S47D522::f() {
    sub.m48bc6e(f1c, f1d, 1, 1);
    sub.m48bda5(0xc, 0xc);
    if (f0 > 0) {
        sub.m48bcce(g4c3480[f0].a * 0x12, g4c3484[f0].a * 0x12);
    }
    ((G47D522*)g4d34d0)->m4022e3(&sub);
}

struct S48D2FA { char pad[4]; unsigned short f4; char* f6; void f(void*, void*); };
__declspec(naked) void S48D2FA::f(void*, void*) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0x14
        push ebx
        push esi
        push edi
        mov [ebp-0x14], ecx
        mov eax, [ebp+8]
        mov ecx, [ebp+8]
        mov edx, [eax+8]
        sub edx, [ecx]
        mov [ebp-0xc], edx
        mov eax, [ebp+8]
        mov ecx, [ebp+8]
        mov edx, [eax+0xc]
        sub edx, [ecx+4]
        mov [ebp-4], edx
        mov eax, [ebp-0x14]
        mov ecx, [eax+6]
        mov edx, [ebp+8]
        add ecx, [edx]
        mov eax, [ebp-0x14]
        xor edx, edx
        mov dx, [eax+4]
        mov eax, [ebp+8]
        mov eax, [eax+4]
        imul eax, edx
        add ecx, eax
        mov [ebp-8], ecx
        mov ecx, [ebp-0x14]
        xor edx, edx
        mov dx, [ecx+4]
        sub edx, [ebp-0xc]
        mov [ebp-0x10], edx
        mov edi, [ebp-8]
        mov ecx, [ebp-4]
        mov edx, [ebp+0xc]
        xor eax, eax
    outer:
        mov ebx, ecx
        mov ecx, [ebp-0xc]
    inner:
        mov esi, edx
        mov al, [edi]
        add esi, eax
        mov al, [esi]
        mov [edi], al
        inc edi
        loop inner
        mov ecx, ebx
        add edi, [ebp-0x10]
        loop outer
        pop edi
        pop esi
        pop ebx
        mov esp, ebp
        pop ebp
        ret 8
    }
}

struct S41F158 { char pad[4]; unsigned int f4; unsigned int f8; unsigned int fc; char pad2[8]; int (*f18)(int); int (*f1c)(int); int m401b9a(int); void f(unsigned int); };
void S41F158::f(unsigned int arg) {
    f1c(m401b9a(arg));
    f4--;
    if (arg < f8) f8 = arg;
    if (fc == arg) {
        while (f18(m401b9a(fc)) == 0 && fc > 0) {
            fc--;
        }
    }
}

struct A496FA9 { char pad[8]; St16 data; char pad2[0x18]; char* f30; };
struct G496FA9 { int m496393(void*, void*); };
int __stdcall f496FA9(A496FA9* a, int, int, G496FA9* g) {
    if (a == 0) return 0;
    char* p = (char*)ext48BBCD(0x10);
    *(St16*)p = *(St16*)((char*)a + 8);
    char* s = (char*)ext48BBCD(ext499A80_438250(a->f30) + 1);
    ext499B50_438250(s, a->f30);
    g->m496393(p, s);
    return 1;
}

struct L438F9F { int f0; int f4; int f8; int fc; L438F9F* m48bc50(); unsigned int m402699(); };
struct S438F9F { char pad[0x2c]; unsigned int f2c; unsigned int f30; L438F9F* m4034b8(); int f(); };
int S438F9F::f() {
    L438F9F x;
    x.m48bc50();
    x = *m4034b8();
    x.f0 += 0x20;
    x.f8 -= 0xa;
    int r = x.m402699() * f2c / (f30 + 1);
    r = r + (x.m402699() / (f30 + 1)) / 2 + 0x20;
    return r;
}

struct E45AB85 { unsigned char f0; unsigned char f1; unsigned char f2; unsigned char f3; int f4; };
extern E45AB85 g4c1510[];
extern int g4c38a5;
char f45AB85(unsigned char a, int flags) {
    E45AB85* q = g4c1510;
    int p = 1 << g4c38a5;
    while (q->f4 != 0) {
        if (q->f0 == a && (q->f4 & p)) {
            if (flags & 0x40000000) return q->f2;
            if (flags & 0x20000000) return q->f3;
            return q->f1;
        }
        q++;
    }
    return 0x45;
}

struct S48998A { char pad[0x3f0]; int f3f0; void m402c43(int); void m4028fb(int); void m402009(int); void f(int); };
extern "C" int g489a13;
extern "C" void c402c43(int);
extern "C" void c4028fb(int);
extern "C" void c402009(int);
__declspec(naked) void S48998A::f(int) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 8
        mov [ebp-4], ecx
        push 0
        mov ecx, [ebp-4]
        call c402c43
        mov eax, [ebp-4]
        mov dword ptr [eax+0x3f0], 8
        mov ecx, [ebp+8]
        mov [ebp-8], ecx
        mov edx, [ebp-8]
        sub edx, 2
        mov [ebp-8], edx
        cmp dword ptr [ebp-8], 5
        ja defcase
        mov eax, [ebp-8]
        jmp dword ptr [eax*4 + g489a13]
    case0:
        push 3
        mov ecx, [ebp-4]
        call c4028fb
        jmp after
    case1:
        push 4
        mov ecx, [ebp-4]
        call c4028fb
        jmp after
    case2:
        push 5
        mov ecx, [ebp-4]
        call c4028fb
        jmp after
    case5:
        push 6
        mov ecx, [ebp-4]
        call c4028fb
        jmp after
    defcase:
        push 1
        mov ecx, [ebp-4]
        call c4028fb
    after:
        push 0
        mov ecx, [ebp-4]
        call c402009
        mov esp, ebp
        pop ebp
        ret 4
    }
}

struct P41CE15 { unsigned short m4031ca(); unsigned short m4023d8(unsigned short); };
struct G41CE15 { P41CE15* m401816(unsigned short); };
extern G41CE15* g4d34b4;
struct Q41CE15 { char pad[0x10]; unsigned char f10; };
struct S41CE15 { void f(unsigned short); };
void S41CE15::f(unsigned short arg) {
    P41CE15* q = g4d34b4->m401816(arg);
    for (unsigned short p = 0; p < q->m4031ca(); p++) {
        if (q->m4023d8(p) != 0xffff) {
            ((Q41CE15*)g4d34cc->get(q->m4023d8(p)))->f10 = 0xfa;
        }
    }
}

struct S420BEC { char pad[0x22]; unsigned short f22; unsigned short f24; unsigned short f26; char pad2[0xe]; unsigned char f36; void f(); };
extern "C" int g420c76;
extern "C" unsigned char g420c8a[];
__declspec(naked) void S420BEC::f() {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 8
        mov [ebp-4], ecx
        mov eax, [ebp-4]
        xor ecx, ecx
        mov cl, [eax+0x36]
        mov [ebp-8], ecx
        cmp dword ptr [ebp-8], 0xb
        ja end
        mov edx, [ebp-8]
        xor eax, eax
        mov al, [edx+g420c8a]
        jmp dword ptr [eax*4 + g420c76]
    body0:
        mov ecx, [ebp-4]
        mov word ptr [ecx+0x22], 0
        jmp end
    body1:
        mov edx, [ebp-4]
        mov word ptr [edx+0x24], 0xffff
        mov eax, [ebp-4]
        mov byte ptr [eax+0x22], 0
        mov ecx, [ebp-4]
        mov byte ptr [ecx+0x23], 0
        mov edx, [ebp-4]
        mov byte ptr [edx+0x26], 0
        jmp end
    body2:
        mov eax, [ebp-4]
        mov word ptr [eax+0x22], 0xffff
        mov ecx, [ebp-4]
        mov word ptr [ecx+0x24], 0xffff
        jmp end
    body3:
        mov edx, [ebp-4]
        mov word ptr [edx+0x22], 0xffff
        mov eax, [ebp-4]
        mov word ptr [eax+0x24], 0xffff
        mov ecx, [ebp-4]
        mov word ptr [ecx+0x26], 0
    end:
        mov esp, ebp
        pop ebp
        ret
    }
}

struct P47D72A { unsigned char f0; unsigned char f1; unsigned char f2; };
struct G47D72A { void m401af0(unsigned short); };
struct G47D72A2 { P47D72A* m4029be(unsigned short); void m402bcb(unsigned char, unsigned char, unsigned char); };
extern G47D72A2* g4d34d4;
struct S47D72A { char pad[0x22]; unsigned short f22; unsigned short f24; void f(); };
void S47D72A::f() {
    if (f22 != 0xffff) {
        ((G47D72A*)g4d34c8)->m401af0(f22);
        f22 = 0xffff;
    } else if (f24 != 0xffff) {
        P47D72A* p = g4d34d4->m4029be(f24);
        g4d34d4->m402bcb(p->f0, p->f1, p->f2);
        f24 = 0xffff;
    }
}

struct S40ABEE { unsigned char f0; char pad[0x1c]; unsigned short f1d; void f(); };
extern "C" int g40ac75;
extern "C" unsigned char g40ac7d[];
extern "C" int c402ef5();
extern "C" void c401415(int);
extern "C" void c4028a1();
__declspec(naked) void S40ABEE::f() {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 8
        mov [ebp-4], ecx
        mov eax, [ebp-4]
        xor ecx, ecx
        mov cl, [eax]
        mov [ebp-8], ecx
        mov edx, [ebp-8]
        sub edx, 6
        mov [ebp-8], edx
        cmp dword ptr [ebp-8], 0x16
        ja defcase
        mov eax, [ebp-8]
        xor ecx, ecx
        mov cl, [eax+g40ac7d]
        jmp dword ptr [ecx*4 + g40ac75]
    body:
        mov ecx, [ebp-4]
        call c402ef5
        test eax, eax
        jne defcase
        jmp end
    defcase:
        mov edx, [ebp-4]
        xor eax, eax
        mov ax, [edx+0x1d]
        test eax, eax
        jle else2
        mov ecx, [ebp-4]
        mov dx, [ecx+0x1d]
        sub dx, 1
        mov eax, [ebp-4]
        mov [eax+0x1d], dx
        mov ecx, [ebp-4]
        xor edx, edx
        mov dx, [ecx+0x1d]
        cmp edx, 2
        jne skip
        push 4
        mov ecx, [ebp-4]
        call c401415
    skip:
        jmp end
    else2:
        mov ecx, [ebp-4]
        call c4028a1
    end:
        mov esp, ebp
        pop ebp
        ret
    }
}

struct P41DDB0 { unsigned char f0; unsigned short f1; unsigned char f3; unsigned char f4; unsigned char f5; unsigned char f6; unsigned char f7; unsigned short f8; };
struct S41DDB0 { int m4012d5(); P41DDB0* m401ee7(unsigned short); unsigned short f(unsigned char, unsigned char, unsigned char, unsigned char); };
unsigned short S41DDB0::f(unsigned char a1, unsigned char a2, unsigned char a3, unsigned char a4) {
    int r = m4012d5();
    if (r == -1) return -1;
    unsigned short v = (unsigned short)r;
    P41DDB0* p = m401ee7(v);
    p->f6 = 2;
    p->f3 = a1;
    p->f4 = a2;
    p->f7 = a4;
    p->f0 = 4;
    p->f8 = 0x14;
    p->f5 = a3;
    p->f1 = 0xffff;
    return v;
}

struct A496F29 { char pad[8]; char* f8; };
struct G496F29 { int m4966b3(int); int m4963d7(int, void*); };
int __stdcall f496F29(int a1, int, A496F29* a3, int, G496F29* g) {
    if (g->m4966b3(a1)) return 0;
    unsigned int p = ext499A80_438250(a3->f8) + 1;
    if (p < 2) return 0;
    char* q = (char*)ext48BBCD(p);
    if (q == 0) return 0;
    ext499B50_438250(q, a3->f8);
    g->m4963d7(a1, q);
    return 1;
}

struct F412923 { void m401447(S48B7C1*); };
struct S412923 { char* f0; F412923* f4; int f8; int fc; int f(S48B7C1*); };
int S412923::f(S48B7C1* a) {
    if (!a->f(&f8, 4) || !a->f(&fc, 4)) return 0;
    if (!a->f(f0, f8 * fc * 0x17)) return 0;
    f4->m401447(a);
    return 1;
}

struct F4129BA { void m4021a8(S48B7EA*); };
struct S4129BA { char* f0; F4129BA* f4; int f8; int fc; void m4012c1(int, int, int); int f(S48B7EA*); };
int S4129BA::f(S48B7EA* a) {
    int x, y;
    if (!a->f(&x, 4) || !a->f(&y, 4)) return 0;
    m4012c1(x, y, 0);
    if (!a->f(f0, f8 * fc * 0x17)) return 0;
    f4->m4021a8(a);
    return 1;
}

struct S47E519 { char pad[0x2d]; int f2d; int f31; int f35; int f39; void f(unsigned char, unsigned char); };
void S47E519::f(unsigned char a, unsigned char b) {
    if (a < f2d) f2d = a;
    if (a > f35) f35 = a;
    if (b < f31) f31 = b;
    if (b > f39) f39 = b;
}

struct N492A4C { N492A4C* f0; N492A4C* f4; int f8; int fc; };
struct S492A4C { N492A4C* f0; char f(int, int); };
char S492A4C::f(int a1, int a2) {
    N492A4C* p;
    N492A4C* n = (N492A4C*)ext48BBCD(0x10);
    if (n == 0) return 0;
    n->fc = a2;
    n->f0 = 0;
    n->f4 = 0;
    n->f8 = a1;
    if (f0 == 0) {
        f0 = n;
    } else {
        p = f0;
        while (p->f0 != 0) p = p->f0;
        p->f0 = n;
        n->f4 = p;
    }
    return 1;
}

struct S48CD51 { unsigned short f0; unsigned short f2; char f4[8]; char* fc; int f(S48B7C1*); };
int S48CD51::f(S48B7C1* a) {
    if (fc == 0) return 0;
    if (!a->f(this, 2) || !a->f((char*)this + 2, 2) || !a->f((char*)this + 4, 8)) return 0;
    if (!a->f(fc, f2 * f0)) return 0;
    return 1;
}

struct Sub49284D { unsigned char m616(); int m619(); unsigned char m617(); };
struct T491C25;
struct S49284D { char pad[0xc]; Sub49284D subc; char pad2[0xb]; Sub49284D sub18; char pad3[0xf]; int f28; void m491c25(T491C25*); void f(); };
void S49284D::f() {
    if (sub18.m616()) {
        do {
            m491c25((T491C25*)sub18.m619());
        } while (sub18.m617());
    }
    if (subc.m616()) {
        do {
            ((S49284D*)subc.m619())->f();
        } while (subc.m617());
    }
    f28 = 1;
}

struct Q41DEA7 { char pad[3]; unsigned char f3; };
struct P41DEA7 { unsigned char f0; unsigned short f1; unsigned short f3; unsigned char f5; unsigned char f6; unsigned char f7; unsigned short f8; };
struct S41DEA7 { int m4012d5(); P41DEA7* m401ee7(unsigned short); unsigned short f(unsigned short); };
unsigned short S41DEA7::f(unsigned short arg) {
    int r = m4012d5();
    if (r == -1) return -1;
    unsigned short v = (unsigned short)r;
    P41DEA7* p = m401ee7(v);
    p->f6 = 3;
    p->f3 = arg;
    p->f7 = 0xa;
    p->f0 = 4;
    p->f8 = 0xf000;
    p->f5 = ((Q41DEA7*)g4d34cc->get(arg))->f3;
    p->f1 = 0xffff;
    return v;
}

struct S43112F { unsigned char bits[0x78]; unsigned char arr[0x7a]; unsigned short f2; char f(unsigned char); };
char S43112F::f(unsigned char n) {
    unsigned short i = f2;
    unsigned char z = arr[i];
    while (n > 0) {
        if (z == 0) { i++; z = arr[i]; }
        else z--;
        n--;
    }
    return bits[i];
}

struct R41F {
    unsigned short a0[0x1d];
    unsigned short a3a[0x1d];
    unsigned short f74;
    unsigned short f76;
    unsigned short a78[0x29];
    unsigned short fca;
    unsigned char fcc[0x112 - 0xcc];
    unsigned char f112[0x1d];
};
struct S41F9CA { char pad[1]; R41F* f1; void m401e56(unsigned char, unsigned char); void m402a3b(unsigned char); void f(unsigned char, unsigned char); };
void S41F9CA::f(unsigned char a, unsigned char b) {
    f1[a].a0[b]++;
    f1[a].f74++;
    m401e56(a, b);
    m402a3b(a);
}
struct S41FA75 { char pad[1]; R41F* f1; void f(unsigned char, unsigned char); };
void S41FA75::f(unsigned char a, unsigned char b) {
    f1[a].f76++;
    f1[a].a3a[b]++;
}
struct S41FB06 { char pad[1]; R41F* f1; void f(unsigned char, unsigned char); };
void S41FB06::f(unsigned char a, unsigned char b) {
    f1[a].a78[b]++;
    f1[a].fca++;
}
struct S41FB9D { char pad[1]; R41F* f1; void f(unsigned char, unsigned char); };
void S41FB9D::f(unsigned char a, unsigned char b) {
    f1[a].a0[b]--;
    f1[a].f74--;
}
struct S41FC2C { char pad[1]; R41F* f1; void f(unsigned char, unsigned char); };
void S41FC2C::f(unsigned char a, unsigned char b) {
    f1[a].f76--;
    f1[a].a3a[b]--;
}
struct S41FCBD { char pad[1]; R41F* f1; void f(unsigned char, unsigned char); };
void S41FCBD::f(unsigned char a, unsigned char b) {
    f1[a].a78[b]--;
    f1[a].fca--;
}

struct R422A9E { int f0; int f4; char pad[8]; };
extern R422A9E g4c0098[];
struct S422A9E { char pad0[4]; unsigned char f4; char pad1; unsigned short f6; char pad2[0xac - 8]; unsigned char fac; unsigned char fad; int f(int*, int*); };
int S422A9E::f(int* a, int* b) {
    unsigned char c;
    {
        R422A9E* p = &g4c0098[f4];
        *a = fac;
        *b = fad;
        c = f6 / 2;
        *a -= p->f0 * c;
        *b -= p->f4 * c;
    }
    return 1;
}

struct T46C2CF1 { int m402c70(int); };
struct T46C2CF2 { void m401f46(int); };
struct T46C2CF3 { void m490798(int); };
struct T46C2CF4 { void m401d16(int); };
struct S46C2CF {
    char pad0[0x3b8];
    T46C2CF1* f3b8;
    char pad1[0x58c - 0x3bc];
    T46C2CF2* f58c;
    T46C2CF4* f590;
    char pad2[0x598 - 0x594];
    T46C2CF3* f598;
    T46C2CF3* f59c;
    int f5a0;
    int m40297d(int);
    void f();
};
void S46C2CF::f() {
    f58c->m401f46(f3b8->m402c70(f5a0 + 0x1e));
    f59c->m490798(f5a0 > 0);
    f598->m490798(f5a0 < 6);
    f590->m401d16(m40297d(f5a0 + 0xb4));
}

extern "C" int __cdecl fnAbs490614(int);
struct Rect490614 { int f0; int f4; int f8; int fc; void m48bc50(); void m48bc6e(int, int, int, int); void m48bcce(int, int); unsigned short m402699(); unsigned short m401c4e(); int m402b99(); int m401f19(); int m4020bd(); int m401bef(void*); };
struct S490614 {
    char pad0[4];
    unsigned char f4;
    Rect490614 rect;
    unsigned short f15;
    unsigned short f17;
    unsigned char f19;
    unsigned short f1a;
    int f1c;
    void f(Rect490614*, unsigned short, unsigned char, unsigned short);
};
void S490614::f(Rect490614* r, unsigned short a, unsigned char b, unsigned short c) {
    int w = fnAbs490614(r->f8 - r->f0);
    int top = r->f4;
    int left = r->f0;
    rect.m48bc6e(left, top, w, fnAbs490614(r->fc - r->f4));
    f17 = a;
    f4 = b;
    f1a = c;
    f15 = 0x20;
    f19 = 0;
    f1c = 0;
}

extern unsigned char g4bffd0[];
struct S41FEE3 { char pad[1]; R41F* f1; void f(unsigned char, unsigned char); };
void S41FEE3::f(unsigned char a, unsigned char b) {
    for (unsigned short i = 0; i < 0x1d; i++) {
        if (f1[a].f112[i] == 0 && g4bffd0[i] == b)
            f1[a].fcc[i] = 1;
    }
}

extern "C" void* __cdecl malloc438(unsigned int);

struct S41EFB0 {
    unsigned int f0;
    char pad0[0x10 - 4];
    int f10;
    void* f14;
    int f18;
    void (__cdecl* f1c)(int);
    void m401f0f();
    int m401b9a(unsigned int);
    void f(int, int, int, void (__cdecl*)(int));
};
void S41EFB0::f(int a, int b, int c, void (__cdecl* d)(int)) {
    m401f0f();
    f14 = malloc438(a * b);
    f0 = a;
    f10 = b;
    f18 = c;
    f1c = d;
    if (f1c != 0) {
        for (unsigned int i = 0; i < f0; i++)
            f1c(m401b9a(i));
    }
}

struct S47EFBA {
    char pad[0x3d];
    unsigned short f3d;
    void m402de2(int, int);
    void f();
};
void S47EFBA::f() {
    if (f3d < 8) {
        m402de2(0x11, 0x12c);
        m402de2(0x12, 0x12c);
        m402de2(0xf, 0xc8);
        m402de2(0x10, 0x190);
        m402de2(0x13, 0xc8);
        m402de2(0x14, 0x190);
        m402de2(0x15, 0xc8);
        m402de2(0x16, 0x320);
    }
}

extern "C" int (__stdcall *fn491613)(void*, int, int);
struct S491613 {
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
    int f14;
    int f18;
    int f1c;
    void f();
};
__declspec(naked) void S491613::f() {
    __asm {
        push ebp
        mov ebp, esp
        push ecx
        mov dword ptr [ebp-4], ecx
        mov eax, dword ptr [ebp-4]
        mov ecx, dword ptr [eax+4]
        push ecx
        mov edx, dword ptr [eax]
        push edx
        mov eax, dword ptr [ebp-4]
        add eax, 0x10
        push eax
        call dword ptr [fn491613]
        test eax, eax
        je check1
        jmp done
    check1:
        mov ecx, dword ptr [ebp-4]
        mov edx, dword ptr [ebp-4]
        mov eax, dword ptr [ecx]
        cmp eax, dword ptr [edx+0x18]
        jle check2
        mov ecx, dword ptr [ebp-4]
        mov edx, dword ptr [ebp-4]
        mov eax, dword ptr [edx+0x18]
        mov dword ptr [ecx], eax
    check2:
        mov ecx, dword ptr [ebp-4]
        mov edx, dword ptr [ebp-4]
        mov eax, dword ptr [ecx]
        cmp eax, dword ptr [edx+0x10]
        jge check3
        mov ecx, dword ptr [ebp-4]
        mov edx, dword ptr [ebp-4]
        mov eax, dword ptr [edx+0x10]
        mov dword ptr [ecx], eax
    check3:
        mov ecx, dword ptr [ebp-4]
        mov edx, dword ptr [ebp-4]
        mov eax, dword ptr [ecx+4]
        cmp eax, dword ptr [edx+0x1c]
        jle check4
        mov ecx, dword ptr [ebp-4]
        mov edx, dword ptr [ebp-4]
        mov eax, dword ptr [edx+0x1c]
        mov dword ptr [ecx+4], eax
    check4:
        mov ecx, dword ptr [ebp-4]
        mov edx, dword ptr [ebp-4]
        mov eax, dword ptr [ecx+4]
        cmp eax, dword ptr [edx+0x14]
        jge done
        mov ecx, dword ptr [ebp-4]
        mov edx, dword ptr [ebp-4]
        mov eax, dword ptr [edx+0x14]
        mov dword ptr [ecx+4], eax
    done:
        mov esp, ebp
        pop ebp
        ret
    }
}

struct P40CA5C { char pad[0x66f]; unsigned short f66f; };
struct S40CA5C {
    char pad0[4];
    unsigned short f4;
    unsigned char f6;
    P40CA5C* m402c1b();
    int f(unsigned int);
};
int S40CA5C::f(unsigned int a) {
    if (f4 > (unsigned short)a) {
        f4 -= (unsigned short)a;
        f6 = 8 - f4 * 8 / m402c1b()->f66f;
        if (f6 == 8) f6 = 7;
        return 1;
    }
    return 0;
}

extern "C" unsigned int __cdecl strlen438(const char*);
extern "C" char* __cdecl strcpy438(char*, const char*);
struct S438DC2 {
    char pad0[0x20];
    int f20;
    int f24;
    char* f28;
    void m4031e8();
    void m490614(Rect490614*, unsigned short, unsigned char, unsigned short);
    void m401cf8(int);
    void f(Rect490614*, unsigned short, int, int, char*, unsigned char);
};
void S438DC2::f(Rect490614* r, unsigned short a, int b, int c, char* s, unsigned char d) {
    m4031e8();
    m490614(r, a, d, 0xffff);
    f20 = b;
    f24 = c;
    if (s != 0) {
        f28 = (char*)malloc438(strlen438(s) + 1);
        if (f28 != 0)
            strcpy438(f28, s);
    }
    m401cf8(0x7800);
}

struct P42BD56A {
    char pad0[3];
    unsigned char f3;
    char pad1[0x2d - 4];
    unsigned char f2d;
    unsigned char f2e;
    unsigned short f2f;
    unsigned char f31;
    unsigned char f32;
    void m401776(int);
    void m401523(int);
    void m4031c0(int, int);
};
struct P42BD56B {
    unsigned char f0;
    unsigned char f1;
    char pad0[2];
};
struct S42BD56 {
    P42BD56A* m401023(unsigned short);
    void m4030f8(unsigned short, P42BD56A*);
    void f(unsigned short, unsigned short);
};
void S42BD56::f(unsigned short a, unsigned short b) {
    P42BD56B* p2;
    {
        P42BD56A* p1 = m401023(a);
        p2 = (P42BD56B*)g4d34c8->m40337d(b);
        if (p2->f1 == p1->f3) {
            p1->m401776(8);
            p1->f2e = 0;
            p1->f32 = p2->f0;
            p1->m401523(5);
            p1->f2d = 0xa;
            p1->f2e = 0;
            p1->f2f = b;
            p1->m4031c0(2, 0x3c);
            m4030f8(a, p1);
        }
    }
}

struct T4906B1B { char pad0[0x2c]; int f2c; int f30; };
struct S4906B1 {
    char pad0[5];
    Rect490614 mrect;
    char pad1[0x1c - 0x15];
    T4906B1B* f1c;
    Rect490614 f();
};
Rect490614 S4906B1::f() {
    Rect490614 a;
    int b;
    int c;
    int d;
    Rect490614* e;
    int f;
    int g;
    a.m48bc50();
    e = &mrect;
    b = fnAbs490614(e->f8 - e->f0);
    c = e->f4;
    d = e->f0;
    a.m48bc6e(d, c, b, fnAbs490614(e->fc - e->f4));
    f = f1c->f30;
    g = f1c->f2c;
    a.m48bcce(g, f);
    return a;
}

struct R49086A { unsigned short f0; unsigned short f2; unsigned short f4; int f6; };
struct T49086A { char pad0[4]; unsigned short f4; int f6; };
struct S49086A {
    Rect490614 m4906b1();
    R49086A f(T49086A*);
};
R49086A S49086A::f(T49086A* p) {
    R49086A a;
    Rect490614 b;
    b.m48bc50();
    b = m4906b1();
    a.f6 = p->f6 + b.f0 + b.f4 * p->f4;
    a.f4 = p->f4;
    a.f0 = (unsigned short)fnAbs490614(b.f8 - b.f0);
    a.f2 = (unsigned short)fnAbs490614(b.fc - b.f4);
    return a;
}

struct S4202CE {
    char pad0[0x3b];
    unsigned short arr[1];
    unsigned short m4017da(unsigned char);
    void f(unsigned char);
};
void S4202CE::f(unsigned char a) {
    unsigned short v = m4017da(a);
    if (v) {
        v--;
        arr[a] &= 0xffff8000;
        arr[a] |= v;
    }
}

struct G548FBC { int m4028b5(); int m4031ed(); void m40200e(int, int); void m401348(int, int); };
extern G548FBC* g548fbc;
struct S45A73F { unsigned char f0; unsigned char f1; int f(); };
int S45A73F::f() {
    if (f0 || f1) {
        if (g4d34d0->m401d61(f0, f1)) {
            g548fbc->m40200e(f0 - g548fbc->m4031ed() / 2, f1 - g548fbc->m4028b5() / 2);
            return 1;
        }
    }
    return 0;
}

extern "C" void __cdecl free493EA8(void*);
extern "C" unsigned int __cdecl strlen493EA8(const char*);
extern "C" void* __cdecl malloc493EA8(unsigned int);
extern "C" char* __cdecl strncpy493EA8(char*, const char*, unsigned int);
struct S493EA8 {
    char pad0[0x20];
    char* f20;
    void m490775();
    void f(const char*);
};
void S493EA8::f(const char* s) {
    if (f20 != 0) {
        free493EA8(f20);
        f20 = 0;
    }
    if (s != 0 && *s != 0) {
        f20 = (char*)malloc493EA8(strlen493EA8(s) + 1);
        if (f20 != 0)
            strncpy493EA8(f20, s, strlen493EA8(s) + 1);
    }
    m490775();
}

extern "C" char* __cdecl fn40145b(int);
extern unsigned char g4c3798;
extern unsigned char g4c3799;
extern unsigned int g4c379e;
extern unsigned int g4c37a2;
struct T446605A { void m493ea8(const char*); };
struct T446605B { void m40333c(const char*); };
struct T446605C { void m401b6d(unsigned int); };
struct S446605 {
    char pad0[0x351];
    T446605A* f351;
    char pad1[0x365 - 0x355];
    T446605C* f365;
    T446605B* f369;
    void f();
};
void S446605::f() {
    f351->m493ea8(fn40145b(g4c3798 + 0xba));
    f369->m40333c(fn40145b(g4c3799 + 0xc7));
    if (g4c3799 == 1)
        f365->m401b6d(g4c379e / 0xccc);
    else
        f365->m401b6d(g4c37a2 / 0xccc);
}

struct P48D5E5 {
    unsigned short f0;
    unsigned short f2;
    unsigned short f4;
    unsigned short f6;
    unsigned short f8;
    unsigned short fa;
    unsigned short fc;
    unsigned short fe;
};
struct S48D5E5 {
    void m48d381(unsigned short, unsigned short, unsigned short, unsigned short);
    void m48d3f9(unsigned short, unsigned short, unsigned short, unsigned short);
    void f(P48D5E5* p, unsigned short a);
};
void S48D5E5::f(P48D5E5* p, unsigned short a) {
    m48d381(p->f0, p->f8, p->f4, a);
    m48d381(p->f0, p->f8 - 1, p->fc - 1, a);
    m48d3f9(p->f4, p->fc, p->f0, a);
    m48d3f9(p->f4, p->fc, p->f8 - 1, a);
}

struct P4066C7 { char pad[0xd]; char* f0d; };
struct S4066C7 {
    unsigned short f0;
    void f(P4066C7* p);
};
void S4066C7::f(P4066C7* p) {
    unsigned short n = *(unsigned short*)p->f0d;
    if (n + f0 >= 0x1f4)
        n = 0x1f4 - f0;
    if (n) {
        strncpy493EA8((char*)this + f0 * 0x12 + 2, p->f0d + 2, n * 0x12);
    }
    f0 += n;
}

struct S406851 {
    unsigned short f0;
    char recs[0x2328];
    unsigned short f232a;
    char src[1];
    void f();
};
void S406851::f() {
    int v = f232a;
    if (v + f0 >= 0x1f4)
        v = 0x1f4 - f0;
    if (v > 0) {
        strncpy493EA8((char*)this + f0 * 0x12 + 2, (char*)this + 0x232c, v * 0x12);
        f0 += (unsigned short)v;
    }
    f232a = 0;
}

struct LocalDisplay486953 {
    char data[0x348];
    LocalDisplay486953();
    ~LocalDisplay486953();
    void fill(unsigned char, int, int, int);
};
struct Window486953 {
    void draw(int, int, int);
    void setMap(char*);
    void setCallback(void (*)());
};
static Window486953* gWindow486953;
static unsigned char gDisplay486953;
static int gDisplayTable486953[2][8];
extern "C" void (__stdcall* fnWait486953)(unsigned);
void displayCallback486953();
struct S486953 {
    static void f();
};
void S486953::f() {
    LocalDisplay486953 map;
    {
        unsigned short i;
        for (i = 0; i < 0x100; i++)
            map.fill((unsigned char)i, 0, 0, 0);
    }
    fnWait486953(0x64);
    gWindow486953->draw(gDisplayTable486953[gDisplay486953][0],
                        gDisplayTable486953[gDisplay486953][1], 8);
    gWindow486953->setMap((char*)&map);
    gWindow486953->setCallback(displayCallback486953);
    fnWait486953(0x64);
}

struct Rect486CAF {
    char data[0x10];
    Rect486CAF(int, int, int, int);
};
extern "C" void (__stdcall* fnWait486CAF)(int);
struct S486CAF {
    static int f();
};
int S486CAF::f() {
    {
        Rect486CAF rect(0, 0, 0x320, 0x258);
    }
    LocalDisplay486953 map;
    {
        unsigned short i;
        for (i = 0; i < 0x100; i++)
            map.fill((unsigned char)i, 0, 0, 0);
    }
    fnWait486953(0x64);
    gWindow486953->draw(0x320, 0x258, 8);
    gWindow486953->setMap((char*)&map);
    gWindow486953->setCallback(displayCallback486953);
    fnWait486CAF(0);
    return 1;
}

static char gFormat4529FD[1];
static char gRecordsA4529FD[16][0x1e];
static char gRecordsB4529FD[13][0x1e];
static unsigned char gResults4529FD[16][13];
extern "C" int (__stdcall* fnFormat4529FD)(char*, const char*, ...);
extern "C" int __cdecl fnFind4529FD(char*, char*);
extern "C" void __cdecl fnClose4529FD(int);
struct S4529FD {
    static void f();
};
void S4529FD::f() {
    char out[0x118];
    int i;
    for (i = 0; i < 0x10; i++) {
        char buf[1000];
        int file;
        {
            int j;
            for (j = 0; j < 0xd; j++) {
                int k;
                for (k = 0; k < 9; k++) {
                    fnFormat4529FD(buf, gFormat4529FD, gRecordsA4529FD[i],
                                   gRecordsB4529FD[j], k);
                    file = fnFind4529FD(buf, out);
                    if (file == -1) {
                        gResults4529FD[i][j] = (unsigned char)k;
                        break;
                    }
                    fnClose4529FD(file);
                }
            }
        }
    }
}

struct P40CCA6 {
    unsigned char f0;
    char pad1[7];
    unsigned char f8;
    unsigned char f9;
    int m4018f2(unsigned char);
    unsigned short m40335f();
};
struct G40CCA6 {
    P40CCA6* m401023(unsigned short);
};
struct G40CCA6_C0 {
    unsigned short m402518(unsigned char, unsigned char, unsigned char, unsigned char, int, unsigned char, int);
};
extern G40CCA6* g4d34cc_40CCA6;
extern G40CCA6_C0* g4d34c0_40CCA6;
struct S40CCA6 {
    unsigned char f0;
    unsigned char f1;
    unsigned char f2;
    unsigned char f3;
    char pad4[0x25];
    unsigned short f29;
    int f();
};
int S40CCA6::f() {
    if (f29 != 0xffff) {
        P40CCA6* p = g4d34cc_40CCA6->m401023(f29);
        if (p->m4018f2(f1)) {
            if (g4d34c0_40CCA6->m402518(f2, f3, p->f8, p->f9, 0xd, f1, 0) != 0xffff) {
                ((G42E4C7*)&g562628)->m402a4f(0x45, f2, f3);
                return 1;
            }
        }
    }
    return 0;
}

struct P48A06F {
    char pad[0x64];
    int f64;
    int f68;
    int f6c;
    int f70;
    int f74;
    unsigned char f78;
};
struct S48A06F {
    void m402c43(int);
    void m402009(int);
    void f(void*, int, int, int, int, int);
};
void S48A06F::f(void* p1, int a2, int a3, int a4, int a5, int a6) {
    m402c43(2);
    P48A06F* z = (P48A06F*)((char*)this + 0x15e61);
    for (int i = 0; i < 0x32; i++, z++) {
        if (z->f78 && z->f74 == a6) {
            z->f70 = a5;
            z->f68 = a3;
            z->f6c = a4;
            z->f74 = a6;
            z->f64 = a2;
            ext499c40((int)z, p1, 0x64);
            break;
        }
    }
    m402009(2);
}

extern "C" int ext4A6740_489EA8(int, void*);
extern "C" void (*ext568ab0_489EA8)(void*, void*, int);
struct S489EA8 {
    void m402c43(int);
    void m402009(int);
    void m4018f7(void*);
    void f(int);
};
void S489EA8::f(int p1) {
    m402c43(2);
    P48A06F* z = (P48A06F*)((char*)this + 0x15e61);
    for (int i = 0; i < 0x32; i++, z++) {
        if (z->f78) {
            if (ext4A6740_489EA8(p1, z) == 0) {
                z->f78 = 0;
                m402c43(1);
                ext568ab0_489EA8((char*)this + 0x4976a, (char*)this + 0x56546, p1);
                m4018f7((char*)this + 0x4976a);
                m402009(1);
                break;
            }
        }
    }
    m402009(2);
}

struct S450CF0 {
    int f0;
    int f4;
    int f(int, int, unsigned char*, unsigned char*);
};
int S450CF0::f(int x, int y, unsigned char* ox, unsigned char* oy) {
    if (x >= f0 && y >= f4 && x < f0 + 0xb0 && y < f4 + 0xb0) {
        int dx = x - f0;
        int dy = y - f4;
        dx *= g4d34d0->m402d7e();
        dx /= 0xb0;
        dy *= g4d34d0->m40332d();
        dy /= 0xb0;
        *ox = (unsigned char)dx;
        *oy = (unsigned char)dy;
        return 1;
    }
    return 0;
}

struct P41F238 {
    int m48b7c1(void*, int);
};
struct S41F238 {
    int f0;
    char pad4[0xc];
    int f10;
    void* f14;
    int f(P41F238*);
};
int S41F238::f(P41F238* a) {
    if (!a->m48b7c1(this, 4) || !a->m48b7c1((char*)this + 4, 4) || !a->m48b7c1((char*)this + 8, 4) || !a->m48b7c1((char*)this + 0xc, 4) || !a->m48b7c1((char*)this + 0x10, 4))
        return 0;
    return a->m48b7c1(f14, f10 * f0);
}

struct P41F2CB {
    int m48b7ea(void*, int);
};
struct S41F2CB {
    int f0;
    char pad4[0xc];
    int f10;
    void* f14;
    int f(P41F2CB*);
};
int S41F2CB::f(P41F2CB* a) {
    if (!a->m48b7ea(this, 4) || !a->m48b7ea((char*)this + 4, 4) || !a->m48b7ea((char*)this + 8, 4) || !a->m48b7ea((char*)this + 0xc, 4) || !a->m48b7ea((char*)this + 0x10, 4))
        return 0;
    f14 = (void*)ext48BBCD(f0 * f10);
    return a->m48b7ea(f14, f10 * f0);
}

struct S48A79A {
    char pad[0x56672];
    int f56672;
    char pad2[0x56866 - 0x56676];
    int f56866;
    int f5686a;
    int f5686e;
    int f56872;
    void m402c43(int);
    void m402009(int);
    void f(void*, int, int, unsigned int, void*);
};
void S48A79A::f(void* a1, int a2, int a3, unsigned int a4, void* a5) {
    m402c43(6);
    if (a3 == 4 && f56866 != a2) {
        if (f56872 != 0) ext48BBDF(f56872);
        f56872 = 0;
        if (a4 > 0) {
            f56866 = a2;
            f5686a = a3;
            f5686e = a4;
            f56872 = ext48BBCD(f5686e);
            ext499050((void*)f56872, a5, f5686e);
            ext499c40((int)((char*)this + 0x56672), a1, 0x1f4);
        }
    }
    m402009(6);
}

struct P40BDED {
    char pad[0x666];
    unsigned char f666[4];
};
struct S40BDED {
    char pad0[0xa];
    unsigned char f0a[4];
    char padE[0x1b];
    unsigned char f29;
    unsigned char f2a;
    P40BDED* m402c1b();
    int f(unsigned char);
};
int S40BDED::f(unsigned char arg) {
    P40BDED* p = m402c1b();
    unsigned short a = 1;
    unsigned short i = 0;
    for (; i < 4; i++) {
        if (p->f666[i] != 0xff) {
            if (f0a[i] >= a) {
                f0a[i] -= a;
                f29 = 1;
                f2a = arg;
                return 1;
            }
            break;
        }
    }
    return 0;
}

struct V48EB27 {
    virtual void v0();
    virtual void v1();
    virtual void __stdcall m8();
};
struct P48EB27 {
    void m402b67();
};
extern "C" void ext499390(void*);
struct S48EB27 {
    unsigned short f0;
    void* f2;
    char pad6[0x14];
    V48EB27* f1a;
    void m48EACA();
    void f();
};
void S48EB27::f() {
    P48EB27* p;
    P48EB27* q;
    if (f0 & 4) {
        if (f2 != 0) {
            q = (P48EB27*)f2;
            p = q;
            p != 0 ? (((p->m402b67(), 1) & 1) ? ext499390(p) : (void)0, (void*)p) : (void*)0;
        }
    } else {
        if (f1a != 0) f1a->m8();
    }
    m48EACA();
}

extern int g4e2458;
extern int g4e2454;
extern int g4e252c;
extern int g4e2450;
struct S413173 {
    int f0;
    int f4;
    int f8;
    int fc;
    void f();
};
void S413173::f() {
    g4e2458 = 0x17;
    g4e2454 = f8 * g4e2458;
    g4e252c = f0 + (f8 + 1) * 0x17 + 0xe;
    g4e2450 = f8 * (fc - 1) - 2;
    __asm {
        mov esi, dword ptr [g4e252c]
        mov edx, dword ptr [g4e2458]
        mov ebx, dword ptr [g4e2454]
        mov ecx, dword ptr [g4e2450]
    L413173_loop:
        mov al, byte ptr [esi]
        cmp al, 0
        je L413173_skip
        sub esi, edx
        or byte ptr [esi], al
        sub esi, ebx
        or byte ptr [esi], al
        add esi, edx
        or byte ptr [esi], al
        add esi, ebx
    L413173_skip:
        add esi, edx
        loop L413173_loop
    }
}

struct S4517C9 {
    char pad0[0x24];
    int f24;
    int f28;
    int f2c;
    int f30;
    int f34[0xc];
    char pad1[0x94 - 0x64];
    unsigned short f94;
    int f96;
    int f9a;
    int f9e;
    void f();
};
void S4517C9::f() {
    f24 = 0;
    f28 = 0;
    f2c = 0;
    f94 = 0;
    f9a = 0;
    f96 = 0;
    f9e = 1;
    f30 = 0;
    unsigned short i;
    for (i = 0; i < 0xc; i++)
        f34[i] = 0;
}

struct S48E193 {
    unsigned short f0;
    unsigned short f2;
    unsigned short f4;
    int f6;
    void f(unsigned short, unsigned short, unsigned short, unsigned char*);
};
void S48E193::f(unsigned short s1, unsigned short s2, unsigned short s3, unsigned char* map) {
    unsigned short p = s2 - s1;
    unsigned char* a = (unsigned char*)(f6 + s1 + s3 * f4);
    unsigned short b;
    for (b = 0; b < p; b++, a++)
        *a = map[*a];
}

struct E48FE4E {
    unsigned short f0;
    unsigned short f2;
    unsigned short f4;
    unsigned short f6;
};
struct S48FE4E {
    char pad0[0x300];
    E48FE4E arr[8];
    unsigned short f340;
    unsigned short f(unsigned short, unsigned short, unsigned short);
};
unsigned short S48FE4E::f(unsigned short a, unsigned short b, unsigned short c) {
    if (f340 >= 8)
        return 0xffff;
    if (a + b > 0xff)
        return 0xffff;
    E48FE4E* p = &arr[f340];
    f340++;
    p->f0 = a;
    p->f2 = b;
    p->f4 = c;
    p->f6 = c;
    return f340 - 1;
}

struct S48CEA9 {
    unsigned short f0;
    unsigned short f2;
    char pad0[8];
    char* f0c;
    void f(char*, unsigned short);
};
void S48CEA9::f(char* s, unsigned short n) {
    unsigned short c = n - f0;
    char* p = f0c;
    unsigned short b, a;
    for (b = 0; b < f2; b++, s += c) {
        for (a = 0; a < f0; a++, s++, p++) {
            *p = *s;
        }
    }
}

struct G421B85 { void m402e87(unsigned short*); };
extern G421B85* g4d34b8;
struct E421B85 { unsigned short f0; char pad[0x44]; };
struct T421B85 { char pad[0x6e2]; E421B85 entries[1]; };
struct G56628C { void m40116d(unsigned char, unsigned char, int, int); };
extern G56628C* g56628c;
struct S421B85 {
    unsigned char f0;
    char pad1[7];
    unsigned char f8;
    unsigned char f9;
    unsigned char fa;
    char pad2[3];
    unsigned short f0e;
    char pad3[0x12];
    unsigned short f22;
    unsigned short f24;
    unsigned char m402b7b();
    void m401776(int);
    T421B85* m4026da();
    void f();
};
void S421B85::f() {
    if (m402b7b() == 1) {
        if (f24 != 0xffff)
            g4d34b8->m402e87(&f24);
    }
    m401776(9);
    f22 = m4026da()->entries[fa].f0 - 1;
    f0e = 0;
    g56628c->m40116d(f0, 0xa, f8, f9);
}

struct O42C3F6 {
    unsigned char f0;
    char pad0[2];
    unsigned char f3;
    char pad1[4];
    unsigned char f8;
    unsigned char f9;
    int m40213a();
};
struct Q42C3F6 {
    char pad0[7];
    unsigned short f7;
};
struct S42C3F6 {
    O42C3F6* m401023(unsigned short);
    void m401a55(int);
    int f(unsigned short*);
};
int S42C3F6::f(unsigned short* arg) {
    O42C3F6* a = m401023(*arg);
    Q42C3F6* p = (Q42C3F6*)g4d34d0->m402cb1(a->f8, a->f9);
    if (p->f7 == *arg)
        p->f7 = 0xffff;
    if (a->m40213a() == 0)
        g4d34bc->m401eec(a->f3, a->f0);
    m401a55(*arg);
    *arg = 0xffff;
    return 1;
}

extern "C" void* __cdecl ext499F60(void*, int, unsigned);
struct S48BF20 {
    unsigned short f0;
    unsigned short f2;
    char pad0[8];
    char* f0c;
    void m48bff8();
    void f(unsigned short, unsigned short, const char*);
};
void S48BF20::f(unsigned short w, unsigned short h, const char* src) {
    m48bff8();
    f0c = (char*)ext48BBCD(w * h);
    if (f0c != 0 && src != 0)
        strncpy493EA8(f0c, src, w * h);
    else
        ext499F60(f0c, 0, w * h);
    f0 = w;
    f2 = h;
}

struct S436B5C {
    char pad0[0x20];
    int f20;
    char pad1[4];
    int f28;
    unsigned short f2c;
    unsigned char f2e;
    void m402ba8();
    void m490614(int, unsigned short, int, unsigned short);
    void m401cf8(int);
    void f(int, int, int, unsigned short, unsigned char, unsigned short);
};
void S436B5C::f(int p1, int p2, int p3, unsigned short p4, unsigned char p5, unsigned short p6) {
    m402ba8();
    f20 = p2;
    f2e = p5;
    f28 = p3;
    f2c = p4;
    switch (f2e) {
    case 1:
        m490614(p1, p6, 3, f2c);
        break;
    default:
        m490614(p1, p6, 6, f2c);
        break;
    }
    m401cf8(0x40);
}

struct E40A20C {
    char pad[0x46];
    int m401b95();
    void* m4031b1(unsigned short);
};
struct A40A20C {
    char pad0[0x58];
    E40A20C entries[1];
    unsigned char m401a41(void*);
};
struct S40A20C {
    unsigned char f0;
    unsigned char f1;
    unsigned char f2;
    unsigned char f3;
    char pad4[0x16];
    unsigned short f1a;
    unsigned char f1c;
    A40A20C* m402c1b();
    void f(unsigned char);
};
void S40A20C::f(unsigned char arg) {
    A40A20C* a = m402c1b();
    f1a = 0;
    f1c = arg;
    if (arg != 0xff) {
        if (a->entries[arg].m401b95()) {
            unsigned char c = a->m401a41(a->entries[arg].m4031b1(f1a));
            if (c != 0xff)
                g562628.m402a4f(c, f2, f3);
        }
    }
}

struct P40F85D {
    unsigned char f0;
    unsigned char f1;
    unsigned char f2;
    unsigned char f3;
    unsigned short f4;
    unsigned char f6;
    unsigned char f7;
    unsigned short f8;
    unsigned short f9;
    P40F85D* m402c1b();
};
struct Q40F85D {
    char pad0[9];
    unsigned short f9;
};
struct S40F85D {
    int m4012d5();
    P40F85D* m40337d(unsigned short);
    unsigned short f(unsigned char, unsigned char, unsigned char, unsigned char);
};
unsigned short S40F85D::f(unsigned char p1, unsigned char p2, unsigned char p3, unsigned char p4) {
    int c = m4012d5();
    if (c == -1)
        return 0xffff;
    unsigned short a = (unsigned short)c;
    P40F85D* p = m40337d(a);
    p->f0 = p3;
    p->f2 = p1;
    p->f3 = p2;
    p->f8 = a;
    p->f1 = p4;
    Q40F85D* b = (Q40F85D*)g4d34d0->m402cb1(p1, p2);
    b->f9 = a;
    P40F85D* d = p->m402c1b();
    p->f4 = 0;
    p->f6 = 0;
    g4d34bc->m402cac(p4, p3);
    p->f7 = 0;
    return a;
}

struct U4365AD { void m4932da(); };
struct T4365AD { U4365AD* f0; };
struct V4365AD {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void vfunc(int, Rect490614*);
};
extern V4365AD* g56497c;
extern "C" char* __cdecl fn40145b_4365AD(unsigned short);
struct S4365AD {
    char pad0[0x20];
    unsigned short f20;
    Rect490614 m4906b1();
    T4365AD* m49080b(int, int, int, char*);
    void f(int);
};
void S4365AD::f(int arg) {
    char* p;
    Rect490614 r;
    r.m48bc50();
    r = m4906b1();
    g56497c->vfunc(arg, &r);
    if (f20) {
        p = fn40145b_4365AD(f20);
        m49080b(arg, r.f0, r.f4 + 8, p)->f0->m4932da();
    }
}

extern "C" void __stdcall ext48B5DC_4864BA(int);
extern "C" void __cdecl ext401091_4864BA(unsigned short);
extern int g566298_4864BA;
struct S4864BA {
    unsigned char pad0;
    unsigned char f1;
    char pad1[0x11f];
    unsigned short f121;
    void m40157d();
    void f();
};
void S4864BA::f() {
    char pad[0x190];
    switch (f1) {
    case 0:
        break;
    default:
        g566298_4864BA = 1;
        ext48B5DC_4864BA(0xc);
        f121++;
        if (f121 >= 0xf)
            f121 = 0;
        ext401091_4864BA(f121);
        g566298_4864BA = 0;
        break;
    }
    m40157d();
}

struct Q42734F { char pad[0x592]; unsigned char f592; unsigned char f593; };
struct P42734F { int m402658(); Q42734F* m402c1b(); };
struct R42734F { char pad[0x22]; unsigned short f22; int f24; unsigned char f28; unsigned char f29; void m401550(unsigned short); void m4024f5(); void m401776(int); };
struct G42734F { P42734F* m40337d(unsigned short); };
extern G42734F* g4d34c8_42734f;
struct S42734F {
    R42734F* m401023(unsigned short);
    void m40183e(unsigned short, int, int, unsigned char, unsigned char);
    void f(unsigned short, unsigned short);
};
void S42734F::f(unsigned short a1, unsigned short a2) {
    R42734F* r = m401023(a1);
    P42734F* p = g4d34c8_42734f->m40337d(a2);
    Q42734F* q = p->m402c1b();
    if (!p->m402658()) {
        r->m401550(a2);
        r->m4024f5();
    } else {
        q = p->m402c1b();
        r->m401776(3);
        r->f22 = a2;
        r->f24 = 1;
        r->f28 = q->f593;
        r->f29 = q->f592 - 0x14;
        m40183e(a1, 0, 1, q->f593, q->f592);
    }
}

struct P4225E0 { char pad0[3]; unsigned char f3; char pad1[6]; unsigned char fa; unsigned char m401f96(); };
struct G4225E0 { P4225E0* m401023(unsigned short); };
extern G4225E0* g4d34cc_4225e0;
struct S4225E0 {
    unsigned char f0;
    unsigned char f1;
    char pad2[2];
    unsigned char f4;
    char pad5;
    unsigned short f6;
    unsigned short f8;
    unsigned short arr[0x50];
    unsigned char faa;
    unsigned char fab;
    char padac[2];
    int fae;
    char padb2[0xc];
    unsigned short fbe;
    void m402dab(unsigned short);
    void m40124e();
    void m401f78();
    void f(unsigned short, unsigned short);
};
void S4225E0::f(unsigned short a1, unsigned short a2) {
    P4225E0* z = g4d34cc_4225e0->m401023(a2);
    fbe = a1;
    f0 = z->f3;
    f1 = z->m401f96();
    f6 = 1;
    f8 = 0;
    f4 = z->fa;
    for (unsigned short i = 0; i < 0x50; i++) arr[i] = 0xffff;
    m402dab(a2);
    m40124e();
    fab = 0xd;
    faa = 0xd;
    fae = 0;
    m401f78();
}

struct A41DD01 { char pad6[6]; unsigned char f6; unsigned char f7; unsigned short f8; };
struct B41DD01 { unsigned char f0; void m401cdf(unsigned char); void m402d88(unsigned char); };
struct G41DD01 { B41DD01* m40337d(unsigned short); };
extern G41DD01* g4d34c8_41dd01;
struct S41DD01 {
    unsigned short m402716(unsigned short, unsigned short);
    A41DD01* m401ee7(unsigned short);
    unsigned short f(unsigned short, unsigned short, unsigned char);
};
unsigned short S41DD01::f(unsigned short a1, unsigned short a2, unsigned char a3) {
    unsigned short v = m402716(a1, a2);
    if (v == 0xffff) return 0xffff;
    B41DD01* q = g4d34c8_41dd01->m40337d(a2);
    A41DD01* p = m401ee7(v);
    p->f6 = 0;
    p->f7 = a3;
    q->m401cdf(a3);
    g4d34c8_41dd01->m40337d(a1)->m402d88(a3);
    if (q->f0 == 0x1b) p->f8 = 0xf000;
    return v;
}

struct P4219D9 { char pad8[8]; unsigned char f8; unsigned char f9; int m401505(); };
struct G4219D9 { P4219D9* m401023(unsigned short); };
struct H4219D9 {
    void m403080(unsigned char, unsigned char);
    int m4010f5(unsigned char, unsigned char);
    unsigned char m402059(unsigned char, unsigned char);
    unsigned char m40195b(unsigned char);
    unsigned int m402130(unsigned char, unsigned char);
};
struct G4219C4 { unsigned short m401f55(int); };
extern G4219D9* g4d34cc_4219d9;
extern H4219D9* g4d34e4_4219d9;
extern G4219C4* g4d34c4_4219d9;
struct R4219D9 { void m401618(); };
struct S4219D9 {
    char pad8[8];
    unsigned char f8;
    unsigned char f9;
    char pad0a[4];
    unsigned short f0e;
    char pad10[0x12];
    unsigned short f22;
    unsigned short f24;
    void m401776(int);
    void m402199(int, int);
    void m4021c1(unsigned char);
    R4219D9* m40146a();
    int f(unsigned short);
};
int S4219D9::f(unsigned short a) {
    unsigned char c;
    {
        P4219D9* p = g4d34cc_4219d9->m401023(a);
        g4d34e4_4219d9->m403080(p->f8, p->f9);
        if (!g4d34e4_4219d9->m4010f5(this->f8, this->f9)) return 0;
        c = g4d34e4_4219d9->m402059(this->f8, this->f9);
        c = g4d34e4_4219d9->m40195b(c);
        m401776(6);
        f22 = a;
        f24 = g4d34c4_4219d9->m401f55(4);
        f0e = 0;
        m402199(1, 0xff);
        m4021c1(c);
        if (p->m401505()) m40146a()->m401618();
    }
    return 1;
}

struct S48E22C {
    unsigned short f0;
    unsigned short f2;
    unsigned short f4;
    int f6;
    void f(unsigned short, unsigned short, unsigned short, unsigned char*);
};
void S48E22C::f(unsigned short s1, unsigned short s2, unsigned short s3, unsigned char* map) {
    unsigned short p = s2 - s1;
    unsigned char* a = (unsigned char*)(f6 + s3 + s1 * f4);
    unsigned short b;
    for (b = 0; b < p; b++, a += f4)
        *a = map[*a];
}

struct R44E9B7 { char pad0[4]; unsigned short f4; int f6; };
struct S44E9B7 {
    char pad14[0x14];
    int f14;
    int f18;
    char pad1c[0x2c];
    int f48;
    char pad4c[4];
    int f50;
    char pad54[4];
    unsigned int f58;
    void f(R44E9B7*);
};
void S44E9B7::f(R44E9B7* r) {
    char* a = (char*)(f50 * 0xc8 + f48);
    char* b = (char*)(f14 + f18 * r->f4 + r->f6);
    unsigned short p;
    for (p = 0; p < f58; p++) {
        ext499050(b, a, f50);
        b += r->f4;
        a += f50;
    }
}

struct S4747D1 {
    char pad24[0x24];
    unsigned short f24;
    int* f26;
    unsigned short f2a;
    void m402e73();
    void m490614(int, int, unsigned char, unsigned short);
    void m401cf8(int);
    void f(int, unsigned char, unsigned short, int*, unsigned short);
};
void S4747D1::f(int p1, unsigned char p2, unsigned short p3, int* arr, unsigned short count) {
    m402e73();
    m490614(p1, 0, p2, 0xffff);
    m401cf8(0x40);
    f26 = (int*)ext48BBCD(count * 4);
    for (int i = 0; i < count; i++) f26[i] = arr[i];
    f2a = count;
    f24 = p3;
}

struct S416257 {
    unsigned short f0;
    unsigned short f2;
    int f4;
    int f8;
    void f();
};
void S416257::f() {
    if (f4 < 0) f4 = 0;
    if (f8 < 0) f8 = 0;
    if (f0 + f4 > g4d34d0->m402d7e() - 1) f4 = g4d34d0->m402d7e() - 1 - f0;
    if (f2 + f8 > g4d34d0->m40332d() - 1) f8 = g4d34d0->m40332d() - 1 - f2;
}

struct S450A22 {
    char pad2a[0x2a];
    unsigned short f2a;
    unsigned short f2c;
    int f2e;
    int f32;
    void f();
};
void S450A22::f() {
    if (f2e < 0) f2e = 0;
    if (f32 < 0) f32 = 0;
    if (f2a + f2e > g4d34d0->m402d7e() - 1) f2e = g4d34d0->m402d7e() - 1 - f2a;
    if (f2c + f32 > g4d34d0->m40332d() - 1) f32 = g4d34d0->m40332d() - 1 - f2c;
}

struct S474D32 {
    char pad24[0x24];
    char* f24;
    unsigned short f28;
    int f2a;
    void m401226();
    void m490614(int, int, unsigned char, unsigned short);
    void m401cf8(int);
    void f(int, unsigned char, unsigned short, int);
};
void S474D32::f(int p1, unsigned char p2, unsigned short p3, int p4) {
    m401226();
    m490614(p1, 0, p2, 0xffff);
    m401cf8(0x40);
    f28 = p3;
    f24 = (char*)ext48BBCD(f28 * 0x13c);
    char* p = f24;
    for (int i = 0; i < f28; i++, p += 0x13c) *p = 0;
    f2a = p4;
}

extern "C" void ext496fa9();
struct X4962F3 { int a, b, c, d; };
struct B4962F3 { int f0; char pad4[0x14]; X4962F3 f18; char pad28[0x28]; };
struct V4962F3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual int __stdcall m(B4962F3* buf, int zero, void* fn, void* self, int p2);
};
struct S4962F3 {
    X4962F3* f0;
    V4962F3* f4;
    char pad8[8];
    unsigned short f10;
    char pad12[0x26];
    int f38;
    void m49641b();
    void m495d74();
    int f(void*, int);
};
int S4962F3::f(void* a, int p2) {
    B4962F3 buf;
    ext499F60(&buf, 0, 0x50);
    buf.f0 = 0x50;
    if (f0 != 0) buf.f18 = *f0;
    f10 = 0;
    m49641b();
    f38 = f4->m(&buf, 0, (void*)ext496fa9, this, p2);
    if (f38 != 0) { m495d74(); return 0; }
    return 1;
}

struct S450C1E {
    int f0;
    int f4;
    char pad8[0x22];
    unsigned short f2a;
    unsigned short f2c;
    int f2e;
    int f32;
    void m40326a();
    void m40344a();
    void f(int, int);
};
void S450C1E::f(int p1, int p2) {
    f2e = p1 - f0;
    f32 = p2 - f4;
    f2e = f2e * g4d34d0->m402d7e();
    f2e = f2e / 0xb0;
    f32 = f32 * g4d34d0->m40332d();
    f32 = f32 / 0xb0;
    f2e -= f2a / 2;
    f32 -= f2c / 2;
    m40326a();
    m40344a();
}

struct P40ADBA {
    char pad66a[0x66a];
    unsigned char f66a[4];
};
struct S40ADBA {
    char pad12[0x12];
    unsigned char f12[4];
    unsigned char f16[4];
    P40ADBA* m402c1b();
    char f();
};
char S40ADBA::f() {
    P40ADBA* p = m402c1b();
    for (unsigned short i = 0; i < 4; i++) {
        if (p->f66a[i] != 0xff) {
            if (f12[i] > f16[i]) return p->f66a[i];
        }
    }
    return -1;
}

struct P40C166 {
    char pad666[0x666];
    unsigned char f666[4];
};
struct S40C166 {
    char pad0a[0xa];
    unsigned char f0a[4];
    P40C166* m402c1b();
    char f();
};
char S40C166::f() {
    unsigned short a;
    P40C166* z = m402c1b();
    for (a = 0; a < 4; a++) {
        if (z->f666[a] != 0xff) {
            if (f0a[a] > 0) {
                f0a[a]--;
                return z->f666[a];
            }
        }
    }
    return -1;
}

extern unsigned char g4BBDC8_40C36C[256][4];
struct S40C36C {
    unsigned char m40286f(unsigned char);
    unsigned short m403021();
    int f(unsigned char);
};
int S40C36C::f(unsigned char a) {
    for (unsigned short i = 0; i < 4; i++) {
        if (g4BBDC8_40C36C[a][i] != 0xff && !m40286f(g4BBDC8_40C36C[a][i])) return 0;
    }
    return m403021() > 0;
}

struct S45E46E {
    char* f0;
    char* f4;
    char* m40318e();
    char f(char*);
};
char S45E46E::f(char* out) {
    f4 = f0;
    f0 = m40318e();
    if (f0 != 0) {
        while (*f0 != '\r' && *f0 != '\n' && *f0 != 0) {
            *out++ = *f0++;
        }
        *out = 0;
        return 1;
    }
    f0 = f4;
    return 0;
}

struct P475597 {
    char pad12c[0x12c];
    int f12c;
    int f130;
    int f134;
    int f138;
};
struct B475597 {
    unsigned char m492a4c(int, void*);
};
struct S475597 {
    char pad4b[0x4b];
    unsigned short f4b;
    int f(int, int, void*, int, int, int);
};
int S475597::f(int p1, int p2, void* p3, int p4, int p5, int p6) {
    if (p3 == 0) return 0;
    P475597* p = (P475597*)ext48BBCD(0x13c);
    ext499c40((int)p, p3, 0x12c);
    p->f12c = p2;
    p->f130 = p4;
    p->f134 = p5;
    p->f138 = p6;
    if (!((B475597*)((char*)this + 0x4d))->m492a4c((unsigned short)p1, p)) {
        ext48BBDF((int)p);
        return 0;
    }
    f4b++;
    return 1;
}

struct S4245B7 {
    char pad6[6];
    unsigned short f6;
    unsigned short f8;
    char padA[0xa4];
    unsigned short fAE;
    unsigned short fB0;
    void m4032d3();
    int f(int);
};
int S4245B7::f(int) {
    if (fB0 > 0) {
        fB0--;
        return 0;
    }
    if (f6 > 0) {
        if (f8 / f6 > fAE) {
            fAE++;
            m4032d3();
            return 0;
        }
    }
    return 1;
}

struct S41F4FE {
    char pad4[4];
    unsigned short f4;
    unsigned short f6;
    unsigned short f8;
    unsigned short fA;
    unsigned short f();
};
unsigned short S41F4FE::f() {
    unsigned short a = f4;
    int b, c;
    f8 = a;
    a = a ^ f6;
    b = a & 0x8000;
    c = fA & 0x8000;
    fA <<= 1;
    if (b) fA |= 1;
    b = a & 1;
    a >>= 1;
    if (c) a |= 0x8000;
    fA >>= 1;
    if (b) fA |= 0x8000;
    f4 = a;
    a = f8;
    f6 = a;
    return a;
}

struct B48F621 {
    void m48f9dd();
    void m48f9fb();
};
struct S48F621 {
    char pad34c[0x34c];
    int f34c;
    int f350;
    int f354;
    char pad358[0x10];
    unsigned short f368;
    int f36a;
    int f36e;
    void f();
};
void S48F621::f() {
    unsigned short i;
    f34c = 0;
    f350 = 0;
    f354 = 0;
    f36a = 0;
    f36e = 0;
    f368 = 0xffff;
    for (i = 0; i < 0x14; i++) {
        ((B48F621*)((char*)this + 4 + i * 0x1c))->m48f9dd();
    }
    for (i = 0; i < 0xa; i++) {
        ((B48F621*)((char*)this + 0x234 + i * 0x1c))->m48f9fb();
    }
}

struct P40B3EA {
    char pad66a[0x66a];
    unsigned char f66a[4];
};
struct B40B3EA {
    void m402d9c();
};
struct S40B3EA {
    char pad16[0x16];
    unsigned char f16[4];
    P40B3EA* m402c1b();
    int m401d2f();
    B40B3EA* m402c34(unsigned char);
    void f(unsigned char);
};
void S40B3EA::f(unsigned char p1) {
    P40B3EA* p = m402c1b();
    if (m401d2f()) {
        m402c34(p1)->m402d9c();
    } else {
        for (unsigned short i = 0; i < 4; i++) {
            if (p->f66a[i] == p1) {
                f16[i]++;
                break;
            }
        }
    }
}

struct S451723 {
    char pad22[0x22];
    unsigned short f22;
    int* f24;
    int f28;
    int f2c;
    void m401b9f();
    void m401258();
    void f();
};
void S451723::f() {
    for (unsigned short i = 0; i < f22; i++) {
        if (f24[i]) ext48BBDF(f24[i]);
    }
    ext48BBDF((int)f24);
    ext48BBDF(f28);
    ext48BBDF(f2c);
    m401b9f();
    m401258();
}

extern "C" int ext40145b_458A55(unsigned short);
struct G458A55_A {
    unsigned short m401e97(int, unsigned char, unsigned char, unsigned char);
};
struct G458A55_B {
    void m4031f7();
};
struct G458A55_C {
    void m402a59(int);
};
extern G458A55_A* g564990_458A55;
extern G458A55_B* g56497c_458A55;
extern G458A55_C* g56628c_458A55;
struct S458A55 {
    unsigned char m401b2c();
    int f(unsigned char, unsigned short, unsigned char, unsigned char, unsigned char);
};
int S458A55::f(unsigned char p1, unsigned short p2, unsigned char p3, unsigned char p4, unsigned char p5) {
    if (p2 == 0) return 0;
    if (p1 != m401b2c()) return 1;
    if (g564990_458A55->m401e97(ext40145b_458A55(p2), p3, p4, p5) == 0xffff) return 0;
    g56497c_458A55->m4031f7();
    g56628c_458A55->m402a59(0x20);
    return 1;
}

extern "C" unsigned int ext499A80_4970D0(const char*);
struct S4970D0 {
    char* f0[5];
    int f14[5];
    unsigned char f28;
    void f(int, const char*);
};
void S4970D0::f(int p1, const char* p2) {
    unsigned short i;
    if (f28 >= 5) return;
    f0[f28] = (char*)ext48BBCD(ext499A80_4970D0(p2) + 1);
    for (i = 0; i < ext499A80_4970D0(p2); i++) {
        f0[f28][i] = p2[i] & 0x7f;
    }
    f0[f28][i] = 0;
    f14[f28] = p1;
    f28++;
}

struct G450B14_OBJ {
    void m40207c(int, int);
};
extern G450B14_OBJ* g56628c_450B14;
struct S450B14 {
    int f0;
    int f4;
    char pad8[0x12];
    int f1a;
    int f1e;
    int f22;
    int f26;
    unsigned short f2a;
    unsigned short f2c;
    int f2e;
    int f32;
    void f();
};
void S450B14::f() {
    f1a = f0 + f2e * 0xb0 / g4d34d0->m402d7e();
    f1e = f4 + f32 * 0xb0 / g4d34d0->m40332d();
    f22 = f1a + f2a * 0xb0 / g4d34d0->m402d7e() + 1;
    f26 = f1e + f2c * 0xb0 / g4d34d0->m40332d() + 1;
    if (g56628c_450B14 != 0) {
        g56628c_450B14->m40207c(f2e + f2a / 2, f32 + f2c / 2);
    }
}

struct P4067B3 {
    char pad9[9];
    unsigned int f9;
    void* fd;
};
struct S4067B3 {
    unsigned short f0;
    void f(P4067B3*);
};
void S4067B3::f(P4067B3* p) {
    p->f9 = f0 * 0x12 + 2;
    if (p->f9 > 0) {
        p->fd = (void*)ext48BBCD(p->f9);
        if (p->fd) {
            *(unsigned short*)p->fd = f0;
            if (f0 != 0) ext499050((char*)p->fd + 2, (char*)this + 2, p->f9 - 2);
        } else {
            p->f9 = 0;
        }
    } else {
        p->fd = 0;
    }
}

struct P40660E {
    char pad9[9];
    unsigned int f9;
    void* fd;
};
struct S40660E {
    char pad232a[0x232a];
    unsigned short f232a;
    void f(P40660E*);
};
void S40660E::f(P40660E* p) {
    p->f9 = f232a * 0x12 + 2;
    if (p->f9 > 0) {
        p->fd = (void*)ext48BBCD(p->f9);
        if (p->fd) {
            *(unsigned short*)p->fd = f232a;
            if (f232a != 0) ext499050((char*)p->fd + 2, (char*)this + 0x232c, p->f9 - 2);
        } else {
            p->f9 = 0;
        }
    } else {
        p->fd = 0;
    }
    f232a = 0;
}

struct S4544E9 {
    char pad[0x27];
    int f27;
    int f2b;
    void f();
};
void S4544E9::f() {
    int a = g566288_4541BC->m401ad2()->m401f00();
    int b = g566288_4541BC->m401ad2()->m403116();
    a += f27;
    b += f2b;
    f27 = a % 8;
    f2b = b % 8;
    a /= 8;
    b /= 8;
    g548fbc->m401348(a, b);
}

struct G5580D8_44C920 { char pad[0x63]; unsigned int m4031b1(); };
extern "C" G5580D8_44C920 g5580D8_44C920[];
struct P44C920 {
    char pad2[2];
    unsigned char f2;
    char pad3;
    signed char f4;
    unsigned char m401eab();
    unsigned char m402a4a(int);
};
struct T44C920_4C { Q48C021* m402c70(int); };
struct S44C920 {
    char pad4c[0x4c];
    T44C920_4C* f4c;
    char pad50[0xb];
    int f5b;
    void f(int a1, int a2, int a3, P44C920* p);
};
void S44C920::f(int a1, int a2, int a3, P44C920* p) {
    int a;
    signed char b;
    Q48C021* c;
    c = f4c->m402c70(g5580D8_44C920[p->m402a4a(p->m401eab() + f5b)].m4031b1() & 0xffff);
    a2 += 8;
    b = p->f4 / 2;
    a = a3 - p->f2 + b;
    c->m48c021(a1, a2, a);
    p = (P44C920*)((char*)p + 0x17);
    a2 += 0x14;
    a = a3 - p->f2 + b;
    c->m48c021(a1, a2, a);
}

struct S44C9F1 {
    char pad4c[0x4c];
    T44C920_4C* f4c;
    char pad50[0xb];
    int f5b;
    void f(int a1, int a2, int a3, P44C920* p);
};
void S44C9F1::f(int a1, int a2, int a3, P44C920* p) {
    int a;
    signed char b;
    Q48C021* c;
    c = f4c->m402c70(g5580D8_44C920[p->m402a4a(p->m401eab() + f5b)].m4031b1() & 0xffff);
    a2 -= 8;
    b = p->f4 / 2;
    a3 += 0x28;
    p = g4d34d0->m402fe0(p);
    a = a3 - p->f2 - b;
    c->m48c021(a1, a2, a);
    p = (P44C920*)((char*)p + 0x17);
    a2 += 0x14;
    a = a3 - p->f2 - b;
    c->m48c021(a1, a2, a);
}

extern "C" int h402699_44F098();
extern "C" int h401c4e_44F098();
extern "C" int g555854_44F098;
extern "C" int g555884_44F098;
extern "C" int g555870_44F098;
extern "C" int g549038_44F098;
extern "C" int g555880_44F098;
struct S44F098 { void f(); };
__declspec(naked) void S44F098::f() {
    __asm {
        push ebp
        mov ebp, esp
        push ecx
        push ebx
        push esi
        push edi
        mov dword ptr [ebp-4], ecx
        mov ecx, dword ptr [ebp+8]
        call h402699_44F098
        mov dword ptr [g555854_44F098], eax
        mov ecx, dword ptr [ebp+8]
        call h401c4e_44F098
        mov dword ptr [g555884_44F098], eax
        mov eax, dword ptr [ebp+0xc]
        and eax, 0xffff
        imul eax, eax, 0x28
        mov ecx, dword ptr [ebp+0x10]
        and ecx, 0xffff
        imul ecx, ecx, 0x28
        mov edx, dword ptr [ebp-4]
        imul ecx, dword ptr [edx+0x50]
        add eax, ecx
        mov ecx, dword ptr [ebp-4]
        add eax, dword ptr [ecx+0x4c]
        mov dword ptr [g555870_44F098], eax
        mov edx, dword ptr [ebp-4]
        mov eax, dword ptr [edx+0x48]
        mov ecx, dword ptr [ebp+8]
        add eax, dword ptr [ecx]
        mov edx, dword ptr [ebp+8]
        mov ecx, dword ptr [ebp-4]
        mov edx, dword ptr [edx+4]
        imul edx, dword ptr [ecx+0x50]
        add eax, edx
        mov dword ptr [g549038_44F098], eax
        mov eax, dword ptr [ebp-4]
        mov ecx, dword ptr [eax+0x50]
        sub ecx, dword ptr [g555854_44F098]
        mov dword ptr [g555880_44F098], ecx
        mov edi, dword ptr [g555870_44F098]
        mov esi, dword ptr [g549038_44F098]
        mov ecx, dword ptr [g555884_44F098]
        mov ebx, dword ptr [g555880_44F098]
        mov edx, dword ptr [g555854_44F098]
        shr edx, 2
    L44F098_outer:
        push ecx
        mov ecx, edx
    L44F098_inner:
        movsd
        loop L44F098_inner
        add edi, ebx
        add esi, ebx
        pop ecx
        loop L44F098_outer
        pop edi
        pop esi
        pop ebx
        mov esp, ebp
        pop ebp
        ret 0xc
    }
}

extern "C" void h49a2ab_49A070();
struct S49A070 { void f(); };
__declspec(naked) void S49A070::f() {
    __asm {
        push 0x19
        call h49a2ab_49A070
    }
}

struct R438847 { unsigned char m48fd47(); };
extern "C" R438847* __stdcall f401695_438847(int, int, int);
struct S438847 {
    char pad0[0x20];
    int f20;
    int f24;
    unsigned char f28;
    char pad29[4];
    unsigned char f2d;
    char pad2e[1];
    unsigned char f2f;
    char pad30[1];
    unsigned char f31;
    char pad32[1];
    unsigned char f33;
    char pad34[1];
    unsigned char f35;
    char pad36[1];
    unsigned char f37;
    void m4027ca();
    void m490614(int, int, unsigned char, unsigned short);
    void f(int, int, int, unsigned char, unsigned char);
};
void S438847::f(int a1, int a2, int a3, unsigned char a4, unsigned char a5) {
    m4027ca();
    m490614(a1, 0, a5, 0xffff);
    f20 = a2;
    f24 = a3;
    f28 = a4;
    f2d = f401695_438847(0x32, 0x96, 0x32)->m48fd47();
    f33 = f401695_438847(0xa, 0x5f, 0xa)->m48fd47();
    f2f = f401695_438847(0x96, 0x64, 0x32)->m48fd47();
    f35 = f401695_438847(0x78, 0x46, 0xa)->m48fd47();
    f31 = f401695_438847(0x96, 0x32, 0x32)->m48fd47();
    f37 = f401695_438847(0x78, 0xa, 0xa)->m48fd47();
}

struct V48844C {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void m98(void*, void*);
};
extern V48844C* g5662bc_48844C;
struct S48844C {
    char pad3f0[0x3f0];
    int f3f0;
    void m402c43(int);
    void m402009(int);
    char f(void*, void*);
};
char S48844C::f(void* a, void* b) {
    unsigned char flag = 0;
    ext499c40((int)((char*)this + 0xbdc), a, 0x100);
    ext499c40((int)((char*)this + 0xcdc), b, 0x100);
    m402c43(0);
    if (f3f0 == 5) {
        flag = 1;
        f3f0 = 6;
    }
    m402009(0);
    if (flag) {
        g5662bc_48844C->m98((char*)this + 0xbdc, (char*)this + 0xcdc);
    }
    return flag;
}

extern "C" void (*ext568ab0_44DC8D)(void*, void*, int);
extern "C" char g4c07b8_44DC8D[];
extern "C" void ext401a6e_44DC8D(void*, int);
struct T44DC8D {
    void m402b03();
    unsigned short m48fe4e(unsigned short, unsigned short, unsigned short);
    void m48fbb4(int, int, int, int);
};
struct S44DC8D {
    char pad90[0x90];
    T44DC8D* f90;
    unsigned char f94;
    void m4033b9();
    void f(unsigned char);
};
void S44DC8D::f(unsigned char a) {
    char buf[0xc8];
    f94 = a;
    ext568ab0_44DC8D(buf, g4c07b8_44DC8D, f94);
    ext401a6e_44DC8D(buf, (int)f90);
    f90->m402b03();
    f90->m48fe4e(0xf0, 8, 0);
    f90->m48fe4e(0xf8, 3, 2);
    f90->m48fe4e(0xe0, 5, 0);
    f90->m48fe4e(0xed, 3, 2);
    f90->m48fbb4(0, 0xff, 0xff, 0);
    f90->m48fbb4(0xff, 0xff, 0xff, 0);
    m4033b9();
}

struct P43C6A9 { unsigned short f0; unsigned short f2; unsigned short f4; int f6; };
struct R43C6A9 { char pad18[0x18]; Q48C021* f18; };
struct S43C6A9 {
    Rect490614* m4016b8();
    R43C6A9* m403490();
    void f(P43C6A9*, Rect490614*, int);
};
void S43C6A9::f(P43C6A9* a1, Rect490614* a2, int) {
    P43C6A9 z;
    Rect490614 rect;
    rect = *a2;
    z = *a1;
    rect.m48bcce(m4016b8()->m402b99(), m4016b8()->m401f19());
    z.f0 = rect.m402699();
    z.f2 = rect.m401c4e();
    z.f6 = a1->f6 + rect.m402b99() + rect.m401f19() * z.f4;
    m403490()->f18->m48c021((int)&z, -a2->m402b99(), -a2->m401f19());
}

struct S43D779 {
    Rect490614* m4016b8();
    R43C6A9* m403490();
    void f(P43C6A9*, Rect490614*, int);
};
void S43D779::f(P43C6A9* a1, Rect490614* a2, int) {
    P43C6A9 z;
    Rect490614 rect = *a2;
    rect.m48bcce(m4016b8()->m402b99(), m4016b8()->m401f19());
    z = *a1;
    z.f0 = rect.m402699();
    z.f2 = rect.m401c4e();
    z.f6 = a1->f6 + rect.m402b99() + rect.m401f19() * z.f4;
    m403490()->f18->m48c021((int)&z, -a2->m402b99(), -a2->m401f19());
}

struct S43C5C8 {
    char pad43[0x43];
    int f43;
    Rect490614* m4016b8();
    R43C6A9* m403490();
    void f(P43C6A9*);
};
void S43C5C8::f(P43C6A9* a) {
    Rect490614 rect;
    R43C6A9* b;
    P43C6A9 r;
    rect.m48bc50();
    b = m403490();
    if (f43 != 0) {
        r = *a;
        rect = *m4016b8();
        r.f0 = rect.m402699();
        r.f2 = rect.m401c4e();
        r.f6 = a->f6 + rect.m402b99() + rect.m401f19() * r.f4;
        b->f18->m48c021((int)&r, 0, 0);
        f43 = 0;
    }
}

struct G454214_E0 { unsigned short m4033eb(); unsigned short m401ba9(); };
struct G454214_E8 { int m4026fd(unsigned char, unsigned char, int, int, int, int); };
struct G454214_98C { void m401d84(int, int); };
extern "C" G454214_E0* g4d34e0_454214;
extern "C" G454214_E8* g4d34e8_454214;
extern "C" G454214_98C* g56498c_454214;
struct S454214 {
    char pad0e[0xe];
    int f0e;
    int f12;
    char pad16[6];
    unsigned short f1c;
    unsigned char f1e;
    void m402473();
    void f();
};
void S454214::f() {
    P40CCA6* p = g4d34cc_40CCA6->m401023(f1c);
    f12 = 0;
    if (f0e == 0) g566288_4541BC->m401ad2()->m4010ff();
    g4d34e8_454214->m4026fd(g562628.m401b2c(), 7, p->m40335f(), g4d34e0_454214->m401ba9(), g4d34e0_454214->m4033eb(), f1e);
    g56628c->m40116d(p->f0, 1, -1, -1);
    m402473();
    g56498c_454214->m401d84(3, f1c);
}

struct Local43DAE7 { char pad[0x10]; void m401591(int, int, int, int); };
struct Widget43DAE7 {
    char pad[0x2c];
    Widget43DAE7(Local43DAE7*, int, int, int, int, int);
};
struct S43DAE7 {
    char pad[0x5d];
    Widget43DAE7* f5d;
    void m491b87(Widget43DAE7*);
    void f();
};
extern "C" int __cdecl ext4019dd_43DAE7(int);
void S43DAE7::f() {
    Local43DAE7 a;
    a.m401591(9, 4, 0x2a, 0x24);
    m491b87(f5d = new Widget43DAE7(&a, 0x44, ext4019dd_43DAE7(0x1ba), 2, 0xa5, 1));
}

struct Local43DB90 { char pad[0x10]; void m401591(int, int, int, int); };
struct Widget43DB90 {
    char pad[0x25];
    Widget43DB90(Local43DB90*, int, int, int);
};
struct S43DB90 {
    char pad[0x61];
    Widget43DB90* f61;
    void m491b87(Widget43DB90*);
    void f(unsigned short);
};
extern "C" int __cdecl ext40145b_43DB90(unsigned short);
void S43DB90::f(unsigned short a) {
    Local43DB90 b;
    b.m401591(0x39, 8, 0x80, 0x24);
    m491b87(f61 = new Widget43DB90(&b, ext40145b_43DB90(a), 7, 1));
}

struct G43C4DF {
    int m401b2c();
    int m402630(int);
    int m4026fd(int, int, int, int, int, int, int);
};
struct S43C4DF {
    char pad[0x21];
    int f21[0x2b];
    void m403472();
    int m4927aa(unsigned short, unsigned short, int);
    int f(unsigned short, unsigned short, int);
};
int S43C4DF::f(unsigned short a, unsigned short b, int c) {
    if (a >= 0x1e && a < 0x24) {
        f21[a] = f21[a] == 0;
        m403472();
        return 1;
    }
    if (a >= 0x25 && a < 0x2b) {
        ((G43C4DF*)g4d34e8_454214)->m4026fd(
            ((G43C4DF*)&g562628)->m401b2c(), 0x1c, a - 0x25,
            !((G43C4DF*)&g562628)->m402630(((G43C4DF*)&g562628)->m401b2c()),
            a - 0x25, 0, 0);
        return 1;
    }
    return m4927aa(a, b, c);
}

struct G43D618 {
    int m4022ac(unsigned char, int);
    int m402fb3(unsigned char, int);
    int m40319d(unsigned char, int);
};
struct S43D618 {
    char pad0[0x43];
    unsigned char f43;
    unsigned char f44;
    char pad1[0x33c];
    unsigned short f381;
    int f383;
    void m40218f();
    void m402040();
    void m4030f3();
    int m403152(int);
    void m402563(unsigned short);
    void m402775();
    void f();
};
void S43D618::f() {
    int v;
    switch (f44) {
    case 1:
    case 2:
        m40218f();
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        m402040();
        break;
    case 18:
        m4030f3();
        break;
    case 9:
        v = m403152(((G43D618*)g4d34bc)->m4022ac(f43, 0x1d));
        if (f383 != v) {
            m402563(f381);
            f383 = v;
        }
        break;
    case 14:
        v = m403152(((G43D618*)g4d34bc)->m402fb3(f43, 0x3a));
        v += m403152(((G43D618*)g4d34bc)->m40319d(f43, 0x52));
        if (*(int*)((char*)this + 0x381) != v) {
            m402775();
            *(int*)((char*)this + 0x381) = v;
        }
        break;
    }
}

struct File44E {
    void* handle;
    int mode;
    File44E(const char*);
    ~File44E();
    void m48b786();
    int m48b7c1(void*, unsigned);
    int m48b7ea(void*, unsigned);
    int m4017df();
};
struct S44E13F { void* f0; void f(); };
void S44E13F::f() {
    File44E file("data\\gfx\\gouraud.dat");
    file.m48b786();
    file.m48b7c1(f0, 0x2100);
}

struct S44E1A9 { void* f0; void f(); };
void S44E1A9::f() {
    File44E file("data\\gfx\\gouraud.dat");
    file.m48b7ea(f0, 0x2100);
}

struct G440D80 { int m401d48(); };
struct S440D80 {
    char pad[0x381];
    void m401b45();
    void f();
};
void S440D80::f() {
    const char* path;
    if (((G440D80*)&g562628)->m401d48())
        path = "data\\save\\savesm.dat";
    else
        path = "data\\save\\saves.dat";
    File44E file(path);
    if (file.m4017df())
        file.m48b7ea((char*)this + 0x381, 0x4b0);
    else
        m401b45();
}

struct E43B617 {
    char pad0[5];
    int f5;
    char pad1[2];
    int m40310c();
    void m40144c();
};
struct S43B617 {
    unsigned short m402248();
    E43B617* m402419(int);
    void m401b9f();
    void m40244b();
    void f();
};
void S43B617::f() {
    unsigned short n = m402248();
    E43B617* p = m402419(0);
    for (unsigned short i = 0; i <= n; i++, p++) {
        if (!p->m40310c()) continue;
        ext48BBDF(p->f5);
        p->m40144c();
        continue;
    }
    m401b9f();
    m40244b();
}

struct E43B6BB {
    int f0;
    unsigned char f4;
    char* f5;
    unsigned char f9;
    unsigned char fa;
};
struct S43B6BB {
    char pad[0x20];
    int f20;
    int m4012d5();
    E43B6BB* m402419(unsigned short);
    void m401a55(int);
    unsigned short f(const char*, unsigned char);
};
struct L43B6BB {
    int index;
    char pad[2];
    unsigned short slot;
    E43B6BB* entry;
};
unsigned short S43B6BB::f(const char* name, unsigned char value) {
    L43B6BB local;
    if (name == 0) return 0xffff;
    local.index = m4012d5();
    if (local.index == -1) return 0xffff;
    local.slot = local.index;
    local.entry = m402419(local.slot);
    local.entry->f5 = (char*)ext48BBCD_46D38C(ext499A80_438250(name) + 1);
    if (local.entry->f5 == 0) {
        m401a55(local.slot);
        return 0xffff;
    }
    ext499B50_438250(local.entry->f5, name);
    local.entry->f9 = 0xff;
    local.entry->fa = 0xff;
    local.entry->f0 = f20;
    f20++;
    local.entry->f4 = value;
    return local.slot;
}

struct S44E20BHandle {
    void* m402e46();
    int m4033a0(int);
};
extern "C" int (__cdecl *ext568ab0_44E20B)(char*, const char*, int);
extern "C" int __cdecl ext401992_44E20B(char*, int);
extern "C" void* __cdecl ext499050_44E20B(void*, const void*, unsigned);
struct S44E20B {
    char pad[4];
    void* buffers[4];
    void f();
};
struct L44E20B {
    S44E20BHandle* a;
    S44E20BHandle* q;
    char filename[0xca];
    unsigned short i;
    S44E20BHandle* handle;
};
void S44E20B::f() {
    L44E20B local;
    for (local.i = 0; local.i < 4; local.i++) {
        ext568ab0_44E20B(local.filename, "data\\gfx\\text%d.dat", local.i);
        local.handle = (S44E20BHandle*)ext401992_44E20B(local.filename, 1);
        ext499050_44E20B(buffers[local.i], local.handle->m402e46(), 0x10000);
        local.a = local.handle;
        local.q = local.a;
        local.q ? local.q->m4033a0(1) : 0;
    }
}

struct L44EE4D {
    int sourceBase;
    int source;
    char pad0[2];
    unsigned short row;
    int dest;
    char pad1[2];
    unsigned short col;
};
struct S44EE4D {
    char pad[0x48];
    int f48;
    void m402202(int, int, int, int);
    void f(unsigned char, unsigned char, unsigned short, unsigned short, unsigned short, unsigned short);
};
extern "C" int* ext4c0830_44EE4D;
void S44EE4D::f(unsigned char x, unsigned char y, unsigned short sourceRow, unsigned short destRow, unsigned short width, unsigned short height) {
    L44EE4D local;
    *ext4c0830_44EE4D = f48;
    local.sourceBase = sourceRow * 0x280;
    local.dest = (destRow + 5) * 0x280;
    for (local.row = 0; local.row < height; local.row++) {
        local.source = local.sourceBase;
        for (local.col = 0; local.col < width; local.col++) {
            m402202(x + local.col, y + local.row, local.source, local.dest);
            local.source += 0x280;
        }
        local.dest += 0x280;
    }
}

struct E44EF43 {
    int m401ef6(unsigned char);
};
struct G44EF43 {
    E44EF43* m402cb1(unsigned char, unsigned char);
};
extern G44EF43* g4d34d0_44EF43;
extern "C" int* ext4c0830_44EF43;
struct L44EF43 {
    int sourceBase;
    int source;
    char pad0[2];
    unsigned short row;
    int dest;
    char pad1;
    unsigned char mode;
    unsigned short col;
    E44EF43* cell;
    int found;
};
struct S44EF43 {
    char pad[0x48];
    int f48;
    void m402202(int, int, int, int);
    int f(unsigned char, unsigned char, unsigned short, unsigned short, unsigned short, unsigned short);
};
int S44EF43::f(unsigned char x, unsigned char y, unsigned short sourceRow, unsigned short destRow, unsigned short width, unsigned short height) {
    L44EF43 local;
    local.found = 0;
    local.mode = g562628.m401b2c();
    *ext4c0830_44EF43 = f48;
    local.sourceBase = sourceRow * 0x280;
    local.dest = (destRow + 5) * 0x280;
    for (local.row = 0; local.row < height; local.row++) {
        local.source = local.sourceBase;
        local.cell = g4d34d0_44EF43->m402cb1(x, y + local.row);
        for (local.col = 0; local.col < width; local.col++, local.cell = (E44EF43*)((char*)local.cell + 0x17)) {
            if (local.cell->m401ef6(local.mode)) {
                m402202(x + local.col, y + local.row, local.source, local.dest);
                local.found = 1;
            }
            local.source += 0x280;
        }
        local.dest += 0x280;
    }
    return local.found;
}

struct S44DA50 {
    char pad[0x14];
    int f14;
    int f18;
    char pad1c[0x20];
    int arr[8][2];
    char pad84[0x14];
    int f90;
    void m401221();
    int m402dba(int);
    void f();
};
struct L44DA50 {
    unsigned short i;
    unsigned short j;
};
struct P44DA50 { int m402dba(int); };
void S44DA50::f() {
    L44DA50 p;
    ext48BBDF(f14);
    ext48BBDF(f18);
    for (p.i = 0; p.i < 8; p.i++)
        for (p.j = 0; p.j < 2; p.j++)
            if (arr[p.i][p.j] != 0) ext48BBDF(arr[p.i][p.j]);
    P44DA50* a = (P44DA50*)f90;
    P44DA50* q = a;
    q ? q->m402dba(1) : 0;
    m401221();
}

struct S44DB3E {
    int f0;
    char pad4[0x10];
    int f14;
    int f18;
    char pad1c[0x20];
    int arr[8][2];
    char pad7c[0x14];
    int f90;
    unsigned char f94;
    void f();
};
struct L44DB3E {
    unsigned short i;
    unsigned short j;
};
void S44DB3E::f() {
    L44DB3E local;
    *(int*)((char*)this) = 0;
    *(int*)((char*)this + 0x18) = 0;
    *(int*)((char*)this + 0x14) = 0;
    *(int*)((char*)this + 0x90) = 0;
    for (local.i = 0; local.i < 4; local.i++)
        *(int*)((char*)this + local.i * 4 + 4) = 0;
    for (local.i = 0; local.i < 8; local.i++)
        *(int*)((char*)this + local.i * 4 + 0x1c) = 0;
    for (local.i = 0; local.i < 5; local.i++)
        *(int*)((char*)this + local.i * 4 + 0x7c) = 0;
    for (local.i = 0; local.i < 8; local.i++)
        for (local.j = 0; local.j < 2; local.j++)
            arr[local.i][local.j] = 0;
    f94 = 0;
}

struct S440E19 {
    char pad[0x381];
    void f();
};
void S440E19::f() {
    const char* path;
    if (((G440D80*)&g562628)->m401d48())
        path = "data\\save\\savesm.dat";
    else
        path = "data\\save\\saves.dat";
    File44E file(path);
    file.m48b786();
    file.m48b7c1((char*)this + 0x381, 0x4b0);
}

struct P44A02A { int m401442(int); };
struct S44A02A {
    char pad[0x4c];
    P44A02A* f4c;
    P44A02A* f50;
    P44A02A* f54;
    void m402b8a();
    void f();
};
void S44A02A::f() {
    P44A02A* a;
    P44A02A* q;
    P44A02A* b;
    P44A02A* r;
    P44A02A* c;
    P44A02A* s;
    a = f4c;
    q = a;
    q ? q->m401442(1) : 0;
    b = f50;
    r = b;
    r ? r->m401442(1) : 0;
    c = f54;
    s = c;
    s ? s->m401442(1) : 0;
    m402b8a();
}

struct S451477 {
    unsigned char values[0xc];
    unsigned short keys[0xc];
    unsigned char f(unsigned short);
};
unsigned char S451477::f(unsigned short key) {
    if (key == 0xffff) return 0xff;
    for (unsigned short i = 0; i < 0xc; i++) {
        if (keys[i] == 0xffff) return 0xff;
        if (keys[i] == key) return values[i];
    }
    return 0xff;
}

struct P45324F { int m401442(int); };
extern "C" void* __cdecl ext49939b_45324F(unsigned);
struct L45324F {
    P45324F* a;
    P45324F* q;
    P45324F** p;
    unsigned int i;
};
struct S45324F {
    P45324F** arr;
    unsigned int count;
    void m40152d();
    void f(unsigned int);
};
void S45324F::f(unsigned int n) {
    L45324F local;
    count = n;
    m40152d();
    local.p = (P45324F**)ext49939b_45324F(n * 4);
    arr = local.p;
    if (arr == 0) {
        local.a = (P45324F*)this;
        local.q = local.a;
        local.q ? local.q->m401442(1) : 0;
    } else {
        for (local.i = 0; local.i < count; local.i++) arr[local.i] = 0;
    }
}

struct Obj45336F {
    char pad[0x10];
    Obj45336F(int);
};
struct S45336F {
    void** arr;
    unsigned int count;
    int f(unsigned int, int);
};
int S45336F::f(unsigned int index, int arg) {
    if (index >= count) return 0;
    if (arr[index] != 0) return 0;
    arr[index] = new Obj45336F(arg);
    return 1;
}

struct E4C13D0 { int f0; int f4; char pad18[0x18]; };
extern "C" unsigned char g4c38a4_466142;
extern "C" E4C13D0 g4c13d0_466142[];
extern "C" char g4c2c58_466142[];
struct G566284_466142 { unsigned char m48f461(int, int, int); };
extern "C" G566284_466142* g566284_466142;
extern "C" void ext499afb4_466142(char*, char*, int, int);
extern "C" void ext499b50_466142(char*, char*);
struct S466142_ARG { void m402c4d(char*); };
struct S466142 {
    char pad140[0x140];
    char* m40297d(int);
    void f(S466142_ARG*);
};
void S466142::f(S466142_ARG* arg) {
    int a = g4c13d0_466142[g4c38a4_466142].f0;
    int b = g4c13d0_466142[g4c38a4_466142].f4;
    char buf[0x12c];
    if (g566284_466142->m48f461(a, b, 8)) {
        ext499afb4_466142(buf, g4c2c58_466142, a, b);
    } else {
        ext499b50_466142(buf, m40297d(0x15));
    }
    arg->m402c4d(buf);
}

struct T46BBA9_R { int m402699(); };
struct T46BBA9_47A { T46BBA9_R* m4034b8(); void m40106e(int); };
struct T46BBA9_3A0 { int m493c40(char*, int, int); };
struct S46BBA9 {
    char pad3a0[0x3a0];
    T46BBA9_3A0* f3a0;
    char pad47a[0x47a - 0x3a4];
    T46BBA9_47A* f47a;
    char pad7e0[0x7e0 - 0x47e];
    void f();
};
void S46BBA9::f() {
    char a[8];
    char buf[0x7d0];
    if (g56499c_45A7CC == 0) return;
    if (g56499c_45A7CC->m401c12(buf, 0x7d0)) {
        int c = f3a0->m493c40(buf, f47a->m4034b8()->m402699() - 4, 1);
        f47a->m40106e(c);
        ext48BBDF(c);
    }
}

struct P412C5C { char pad0[2]; unsigned char f2; char pad3[1]; char f4; };
struct S412C5C {
    P412C5C* m402cb1(unsigned char, unsigned char);
    void f(unsigned char, unsigned char);
};
void S412C5C::f(unsigned char a, unsigned char b) {
    P412C5C* q = m402cb1(a, b);
    int s = 0x28 - m402cb1(a, b + 1)->f2 + q->f2;
    int t = s / 2;
    int r = m402cb1(a + 1, b)->f2;
    int p = 0x28 - m402cb1(a + 1, b + 1)->f2 + r;
    int u = p / 2;
    q->f4 = (f499385(t) + f499385(u)) / 2;
    q->f4 += (q->f2 - r) / 2;
}

struct E46D833_5650F0 { int f0; int f4; char f8[0x2d]; int f35; char pad39[9]; };
extern "C" E46D833_5650F0 g5650f0_46D833[];
extern "C" void (*ext568ab0_46D833)(char*, char*, void*);
extern "C" unsigned int __cdecl f499a80_46D833(const char*);
extern "C" char* __cdecl f499c40_46D833(char*, const char*, unsigned int);
struct T46D833_476 { void m40234c(char*); };
struct S46D833 {
    char pad476[0x476];
    T46D833_476* f476;
    char* m40297d(int);
    void m402491(int, char*, int, int);
    void m401db6();
    void m401a69();
    void f(unsigned short);
};
void S46D833::f(unsigned short arg) {
    char a[8];
    char r[0x3e0];
    E46D833_5650F0* s = &g5650f0_46D833[arg];
    if (s->f0 != 0) {
        s->f0 = 0;
        s->f4 = 0;
        s->f35 = -1;
        ext568ab0_46D833(r, m40297d(0x5d), s->f8);
        m402491(0, r, f499a80_46D833(r) + 1, 0);
        f476->m40234c(r);
        f499c40_46D833(s->f8, m40297d(0x59), 0x18);
        m401db6();
        m401a69();
    }
}

extern "C" unsigned int g56527c_46E04A;
extern "C" unsigned char g565282_46E04A;
extern "C" void ext499afb3_46E04A(char*, char*, int);
struct T46E04A_401D16 { void m(char*); };
struct S46E04A {
    char pad45a[0x45a];
    T46E04A_401D16* f45a;
    T46E04A_401D16* f45e;
    char* m40297d(int);
    void f();
};
void S46E04A::f() {
    char p[0x190];
    if (g56527c_46E04A >= 0x32) {
        ext499afb3_46E04A(p, m40297d(0x6c), g56527c_46E04A - 0x31);
        f45a->m(p);
        ext499afb3_46E04A(p, m40297d(0x6d), g565282_46E04A);
        f45e->m(p);
    } else {
        f45a->m(m40297d(g56527c_46E04A + 0x96));
        f45e->m(m40297d(g56527c_46E04A + 0xc8));
    }
}

struct T465A66_491A24 { void m491a24(); };
struct T465A66_491951 { void m491951(); };
struct S465A66 {
    char pad384[0x384];
    int f384;
    char pad388[0x446 - 0x388];
    int f446;
    int f44a;
    char pad44e[0x45a - 0x44e];
    int f45a;
    int f45e;
    int f462;
    int f466;
    char pad46a[0x476 - 0x46a];
    int f476;
    char pad47a[4];
    unsigned int f47e[6];
    int f496;
    int f49a;
    void* m4012b2();
    void f();
};
void S465A66::f() {
    ((T465A66_491A24*)m4012b2())->m491a24();
    ((T465A66_491951*)m4012b2())->m491951();
    f44a = 0;
    f446 = 0;
    f49a = 0;
    f466 = 0;
    f462 = 0;
    f45e = 0;
    f45a = 0;
    f476 = 0;
    f496 = 0;
    for (unsigned short i = 0; i < 6; i++) {
        f47e[i] = 0;
    }
    f384 = 1;
}

struct V48904F {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23(int, int);
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41(int);
};
extern "C" V48904F* g5662bc_48904F;
struct S48904F {
    char pad0[0x3d413];
    unsigned char f3d413;
    unsigned char f3d414;
    void m402c43(int);
    void m402009(int);
    int m402897(int, int);
    int f(int, int);
};
int S48904F::f(int a, int b) {
    int p = 1;
    unsigned char q = 0;
    m402c43(5);
    q = f3d413;
    f3d414 = 0;
    m402009(5);
    m402c43(0);
    if (q) {
        g5662bc_48904F->v27();
        f3d413 = 0;
    } else {
        g5662bc_48904F->v40();
    }
    m402009(0);
    p = m402897(a, b);
    return p;
}

struct Local459DD6 { int f0; int f4; int f8; int fc; void m401591(int, int, int, int); int m4027b6(); };
struct E56497C { char pad8[8]; unsigned short f8; char padA[4]; unsigned short fe; char pad10[2]; unsigned short f12; unsigned short f14; };
struct G56497C { E56497C* m48f940(int); };
struct G5625C8 {
    unsigned short m4938d4(char*, int, int);
    void m49362f(void*, int, int, char*, unsigned short);
    void m493313(void*, int, int, char*, unsigned short, unsigned short, int);
};
struct A459DD6 { void m48d233(Local459DD6*, unsigned short); };
extern "C" G56497C* g56497c_459DD6;
extern "C" G5625C8* g5625c8_459DD6;
extern "C" char* g5649b0_459DD6;
extern "C" char* ext40145b_459DD6(unsigned short);
void f459DD6(A459DD6* p) {
    Local459DD6 local;
    local.m401591(0x118, 0x11d, 0x1a4, 0x3c);
    p->m48d233(&local, g56497c_459DD6->m48f940(0)->fe);
    g5625c8_459DD6->m49362f(p, local.m4027b6() - (unsigned short)g5625c8_459DD6->m4938d4(ext40145b_459DD6(0x1df), 0, 0) / 2, local.f4 + 2, ext40145b_459DD6(0x1df), g56497c_459DD6->m48f940(0)->f14);
    if (g5649b0_459DD6 != 0) {
        g5625c8_459DD6->m493313(p, local.f0 + 2, local.f4 + 0x14, g5649b0_459DD6, g56497c_459DD6->m48f940(0)->f8, g56497c_459DD6->m48f940(0)->f12, 0);
    }
}

struct T46B69F_M {
    void m402c4d(char*);
    void m490798(int);
};
struct S46B69F {
    char pad0[0x57a];
    unsigned char f57a;
    unsigned char f57b;
    T46B69F_M* f57c;
    T46B69F_M* f580;
    T46B69F_M* f584;
    T46B69F_M* f588;
    char* m40297d(int);
    void f();
};
void S46B69F::f() {
    if (f57a) {
        f584->m402c4d(m40297d(0x41));
        f588->m402c4d(m40297d(0x42));
        f588->m490798(f57b);
        f57c->m490798(0);
        f580->m490798(0);
    } else {
        f584->m402c4d(m40297d(0x3f));
        f588->m402c4d(m40297d(0x40));
        f588->m490798(1);
        f57c->m490798(1);
        f580->m490798(1);
    }
}

struct V495C70 {
    virtual void v0();
    virtual void v1();
    virtual void __stdcall v2();
};
struct S495C70 {
    char pad4[4];
    V495C70* f4;
    int f8;
    char padC[0x34 - 0xc];
    int f34;
    char pad38[0x40 - 0x38];
    int f40;
    void m49641b();
    void m4964bc();
    void m4961b7();
    void m495cfe();
    void f();
};
void ext48BBDF(int);
void S495C70::f() {
    m49641b();
    m4964bc();
    if (f4) {
        m4961b7();
        f4->v2();
    }
    if (f8) ext48BBDF(f8);
    if (f34) ext48BBDF(f34);
    if (f40) ext48BBDF(f40);
    m495cfe();
}

struct T49641B_SUB {
    char pad4[4];
    int f4;
    unsigned char m492e18();
    int m492f2b();
    int m492f4c();
    unsigned char m492e75();
    void m492ad6();
};
struct S49641B {
    char pad[0x10];
    unsigned short f10;
    char pad12[2];
    T49641B_SUB sub;
    void f();
};
void S49641B::f() {
    if (sub.m492e18()) {
        do {
            if ((bool)sub.f4) {
                if (sub.m492f2b()) ext48BBDF(sub.m492f2b());
                if (sub.m492f4c()) ext48BBDF(sub.m492f4c());
            }
        } while (sub.m492e75());
    }
    sub.m492ad6();
    f10 = 0;
}

struct E43522B_ROW {
    int f0;
    int f4;
    int f8;
    int fc;
    char pad10[8];
    int f18;
    int f1c;
};
struct E43522B_W {
    unsigned short f0;
    char pad2[8];
};
extern "C" E43522B_ROW g4c13d0_43522B[];
extern "C" E43522B_W g4c02c2_43522B[];
extern "C" unsigned char g4c38a4_43522B;
extern "C" unsigned int g5626ad_43522B;
extern "C" unsigned int g56262c_43522B;
Q48C021* ext4019dd_43522B(unsigned short);
struct S43522B {
    char pad388[0x388];
    int f388;
    void m4029b9(int);
    void f(int);
};
void S43522B::f(int arg) {
    unsigned char v = g4c38a4_43522B;
    if (f388) {
        ext4019dd_43522B(g4c02c2_43522B[v].f0)->m48c021(arg, g4c13d0_43522B[v].f8,
            g4c13d0_43522B[v].f4 - (g4c13d0_43522B[v].f18 + 0xaa - g4c13d0_43522B[v].f1c));
    }
    if (g5626ad_43522B > 1) {
        ext4019dd_43522B((unsigned short)(g56262c_43522B % 0x10 + 0x22b))->m48c021(arg,
            g4c13d0_43522B[v].f8 + 0x32, g4c13d0_43522B[v].fc + 0x32);
    }
    m4029b9(arg);
}

struct T47A51E {
    int m403337(int);
    int m40226b(int);
};
struct S47A51E {
    char pad37[0x37];
    void* f37;
    void* f3b;
    T47A51E* f3f;
    T47A51E* f43;
    void m401e60();
    void f();
};
void S47A51E::f() {
    void* p = f37;
    ext499390(p);
    void* a = f3b;
    ext499390(a);
    T47A51E* s = f3f;
    T47A51E* r = s;
    r ? r->m403337(1) : 0;
    T47A51E* u = f43;
    T47A51E* t = u;
    t ? t->m40226b(1) : 0;
    m401e60();
}

struct S477BA6 {
    char pad43[0x43];
    char* f43;
    unsigned short f47;
    unsigned short f49;
    void m402ab3();
    void f(char* arg);
};
void S477BA6::f(char* arg) {
    if (arg == 0) {
        *f43 = 0;
    } else {
        if (f499a80_46D833(arg) + 1 > f47) {
            f47 = f499a80_46D833(arg) + 1;
        }
        if (f43) ext48BBDF((int)f43);
        f43 = (char*)ext48BBCD(f47);
        ext499050(f43, arg, f499a80_46D833(arg) + 1);
    }
    f49 = 0;
    m402ab3();
}

struct T4676BE_A {
    void m49641b();
    int m4962f3(int, int);
    int m4022d9();
    unsigned short m401609();
    int m496705(unsigned short);
};
struct T4676BE_B {
    void m4019bf();
    void m40223e(unsigned short, int);
};
struct T4676BE_C {
    void m401d16(int);
};
struct S4676BE {
    char pad441[0x441];
    T4676BE_A* f441;
    char pad445[1];
    T4676BE_B* f446;
    char pad44a[0x49a - 0x44a];
    T4676BE_C* f49a;
    void f();
};
void S4676BE::f() {
    f441->m49641b();
    if (!f441->m4962f3(0, 0x41) && f49a != 0) {
        f49a->m401d16(f441->m4022d9());
    }
    f446->m4019bf();
    for (unsigned short i = 0; i < f441->m401609(); i++) {
        f446->m40223e(i, f441->m496705(i));
    }
}

struct T41078A_P {
    unsigned char m4022b1();
};
struct T41078A_G {
    int m4023bf(unsigned short, unsigned char);
    unsigned short m402d47(unsigned short, unsigned short, unsigned char);
};
extern "C" T41078A_G* g4d34b0_41078A;
struct S41078A {
    T41078A_P* m40337d(unsigned short);
    unsigned short m402b3f(unsigned short, unsigned char);
    int f(unsigned short arg);
};
int S41078A::f(unsigned short arg) {
    T41078A_P* p = m40337d(arg);
    unsigned char a = p->m4022b1();
    if (a != 0xff) {
        if (g4d34b0_41078A->m4023bf(arg, a)) return 1;
        unsigned short r = m402b3f(arg, a);
        if (r != 0xffff) {
            return g4d34b0_41078A->m402d47(arg, r, a) != 0xffff;
        }
    }
    return 0;
}

struct T42DA7E {
    char padA[0xa];
    unsigned char fa;
    char padB[0x24 - 0xb];
    unsigned short f24;
    char pad26[0x28 - 0x26];
    unsigned char f28;
    int m401505();
    int m4018de();
    unsigned short m401bf4();
    void m402a0e(unsigned short);
    int m4021c1(unsigned char);
    void m40155f(unsigned char, int);
    void m401546();
};
struct G42DA7E {
    void m402e87(unsigned short*);
};
extern "C" G42DA7E* g4d34b8_42DA7E;
struct S42DA7E {
    void f(int, T42DA7E* p);
};
void S42DA7E::f(int, T42DA7E* p) {
    unsigned short r;
    if (p->m401505() && !p->m4018de() && (r = p->m401bf4()) != 0xffff) {
        if (p->f24 != 0xffff) g4d34b8_42DA7E->m402e87(&p->f24);
        p->m402a0e(r);
    } else {
        if (p->m4021c1(p->f28)) p->m40155f(p->fa, 8);
    }
}
struct S428D49 {
    void f(int, T42DA7E* p);
};
void S428D49::f(int, T42DA7E* p) {
    unsigned short r;
    if (p->m401505() && !p->m4018de() && (r = p->m401bf4()) != 0xffff) {
        if (p->f24 != 0xffff) g4d34b8_42DA7E->m402e87(&p->f24);
        p->m402a0e(r);
    } else {
        unsigned char v = p->f28;
        if (p->m4021c1(v)) {
            p->m40155f(v, 2);
            p->m401546();
        }
    }
}

struct T420432 {
    unsigned short f0;
    unsigned char f2;
    unsigned short arr1[0x1c];
    unsigned short arr2[0x1c];
    void m402d38(unsigned char);
};
struct T420432_R {
    char f0;
    unsigned char f1;
    char pad2[0x21 - 2];
    unsigned short f21;
    unsigned short f23;
};
struct G420432 {
    T420432_R* m40337d(unsigned short);
};
extern "C" G420432* g4d34c8_420432;
struct S420432 {
    int m4012d5();
    T420432* m402b58(unsigned short);
    unsigned short f(unsigned short arg);
};
unsigned short S420432::f(unsigned short arg) {
    int s = m4012d5();
    if (s == -1) return -1;
    unsigned short a = (unsigned short)s;
    T420432* p = m402b58(a);
    p->f0 = arg;
    p->f2 = g4d34c8_420432->m40337d(arg)->f1;
    for (unsigned int r = 0; r < 0x1c; r++) {
        p->arr1[r] = 0;
        p->arr2[r] = 0;
        p->m402d38((unsigned char)r);
    }
    return a;
}

struct T438F0A {
    int f0;
    int f4;
    int f8;
    int fc;
    void m48bc50();
    unsigned int m402699();
};
struct S438F0A {
    char pad30[0x30];
    unsigned int f30;
    T438F0A* m4906b1(T438F0A*);
    unsigned int f(int param);
};
unsigned int S438F0A::f(int param) {
    T438F0A p;
    T438F0A q;
    p.m48bc50();
    p = *m4906b1(&q);
    p.f0 += 0x20;
    p.f8 -= 0xa;
    param -= p.f0;
    if (param < 0) return 0;
    if (param >= p.m402699()) return f30;
    return param * (f30 + 1) / p.m402699();
}

struct Q42D1B0 {
    char pad22[0x22];
    unsigned short f22;
    unsigned short f24;
    void m401316();
};
struct S42D1B0 {
    Q42D1B0* m401023(unsigned short);
    void f(unsigned short a, unsigned short b, unsigned short c);
};
void S42D1B0::f(unsigned short a, unsigned short b, unsigned short c) {
    T420432_R* p = g4d34c8_420432->m40337d(a);
    Q42D1B0* q;
    if (b == p->f21) {
        p->f21 = c;
        return;
    }
    q = m401023(p->f21);
    while (q->f22 != 0xffff) {
        if (q->f22 == b) {
            q->f22 = c;
            return;
        }
        q = m401023(q->f22);
    }
}

struct S42CFA1 {
    Q42D1B0* m401023(unsigned short);
    void m401dc5(unsigned short, unsigned short);
    void f(unsigned short x, unsigned short y);
};
void S42CFA1::f(unsigned short x, unsigned short y) {
    T420432_R* p = g4d34c8_420432->m40337d(x);
    Q42D1B0* t = m401023(y);
    unsigned short s = p->f23;
    Q42D1B0* r = m401023(s);
    unsigned short a = 0xffff;
    while (s != y) {
        if (r->f24 == y) a = s;
        s = r->f24;
        r = m401023(s);
    }
    if (a != 0xffff) {
        m401023(a)->f24 = r->f24;
    } else {
        p->f23 = r->f24;
    }
    t->m401316();
    m401dc5(x, y);
}

struct S48867A {
    char pad0[0x3f0];
    int f3f0;
    char pad2[0x15a75 - 0x3f4];
    int f15a75;
    void m402c43(int);
    void m402009(int);
    int f(void* a, int b, int* c, int d);
};
int S48867A::f(void* a, int b, int* c, int d) {
    int p = 0;
    int s;
    *c = 0;
    m402c43(0);
    if (f3f0 == 4) p = 2;
    m402009(0);
    if (p == 0) {
        m402c43(4);
        if (d < f15a75) {
            s = f15a75 - d;
            if (s > b) s = b;
            ext499050(a, (char*)this + 0x1275 + d * 0x148, s * 0x148);
            *c = s;
        }
        m402009(4);
    }
    g5662bc_48904F->v41(0);
    return p;
}

struct S4888B5 {
    char pad0[0x3f0];
    int f3f0;
    char pad2[0x3d203 - 0x3f4];
    int f3d203;
    void m402c43(int);
    void m402009(int);
    int f(void* a, int b, int* c, int d);
};
int S4888B5::f(void* a, int b, int* c, int d) {
    int p = 0;
    int s;
    *c = 0;
    m402c43(0);
    if (f3f0 == 4) p = 2;
    m402009(0);
    m402c43(3);
    if (f3f0 == 4) p = 2;
    if (p == 0) {
        if (d < f3d203) {
            s = f3d203 - d;
            if (s > b) s = b;
            ext499050(a, (char*)this + 0x17603 + d * 0x25c, s * 0x25c);
            *c = s;
        }
    }
    m402009(3);
    g5662bc_48904F->v23(0, 0);
    return p;
}

struct T48FF05 {
    unsigned short f0;
    unsigned short f2;
    char pad4[4];
};
struct S48FF05 {
    char pad0[0x340];
    unsigned short f340;
    void m48ffd5(unsigned short);
    int f();
};
int S48FF05::f() {
    int s = 0;
    unsigned short a;
    for (a = 0; a < f340; a++) {
        if (((T48FF05*)((char*)this + 0x304))[a].f2 == 0) {
            m48ffd5(a);
            s = 1;
            ((T48FF05*)((char*)this + 0x304))[a].f2 = ((T48FF05*)((char*)this + 0x304))[a].f0;
        } else {
            ((T48FF05*)((char*)this + 0x304))[a].f2--;
        }
    }
    return s;
}

struct T4817D9 {
    unsigned char f0;
    unsigned char f1;
    unsigned char f2;
    unsigned char f3;
    unsigned short f4;
    int f6;
};
struct S4817D9 {
    char pad0[0x29d];
    T4817D9 arr[0x14];
    int f365;
    unsigned char f369;
    void f(unsigned char a, unsigned char b, unsigned char c, unsigned char d, unsigned short e, int g);
};
void S4817D9::f(unsigned char a, unsigned char b, unsigned char c, unsigned char d, unsigned short e, int g) {
    if (f369 >= 0x14) return;
    f365 = 1;
    arr[f369].f0 = a;
    arr[f369].f1 = b;
    arr[f369].f2 = c;
    arr[f369].f3 = d;
    arr[f369].f6 = g;
    if (e < 0xc) arr[f369].f4 = 0xc;
    else arr[f369].f4 = e;
    f369++;
}

struct T49323D {
    void m48bfcd();
};
struct S49323D {
    char pad0[8];
    T49323D* arr[0x100];
    void m49303f();
    void f();
};
void S49323D::f() {
    T49323D* q;
    T49323D* r;
    for (unsigned short p = 0; p < 0x100; p++) {
        if (arr[p] != 0) {
            r = arr[p];
            q = r;
            q != 0 ? (((q->m48bfcd(), 1) & 1) ? ext499390(q) : (void)0, (void*)q) : (void*)0;
        }
    }
    m49303f();
}

extern "C" unsigned int ext499a80_4762DB(const char*);
extern "C" void* ext48bbcd_4762DB(int);
extern "C" void ext499b50_4762DB(void*, const char*);
extern "C" void ext48bbdf_4762DB(void*);
struct T4762DB_SUB {
    unsigned char m492a4c(int, char*);
};
struct S4762DB {
    char pad4b[0x4b];
    unsigned short f4b;
    T4762DB_SUB sub;
    void m402c25();
    int f(unsigned short a, const char* s);
};
int S4762DB::f(unsigned short a, const char* s) {
    if (s == 0) return 0;
    char* p = (char*)ext48bbcd_4762DB(ext499a80_4762DB(s) + 1);
    if (p == 0) return 0;
    ext499b50_4762DB(p, s);
    if (!sub.m492a4c(a, p)) {
        ext48bbdf_4762DB(p);
        return 0;
    }
    f4b++;
    m402c25();
    return 1;
}

struct S489412 {
    char pad0[0x3f0];
    int f3f0;
    char pad1[0xbc8 - 0x3f4];
    int fbc8;
    char pad2[0x3d414 - 0xbcc];
    unsigned char f3d414;
    unsigned char f3d415;
    void m402c43(int);
    void m402009(int);
    int f(int a, int b);
};
int S489412::f(int a, int b) {
    int p = 3;
    m402c43(5);
    if (f3d414 && f3d415) p = 2;
    m402009(5);
    if (p == 3) {
        m402c43(0);
        if (fbc8 == 0) {
            ext499c40(a, (char*)this + 0x15a79, b);
            p = 1;
            fbc8 = 7;
        }
        m402009(0);
    }
    if (p == 3) {
        m402c43(0);
        if (f3f0 == 4) p = 0;
        m402009(0);
    }
    return p;
}

struct S423E67 {
    char pad0[8];
    unsigned short f8;
    unsigned short arr[0x50];
    unsigned char faa;
    void m401f78();
    void f();
};
void S423E67::f() {
    if (faa != 8) {
        P4422A1* q;
        for (unsigned short p = 0; p < f8; p++) {
            q = g4d34cc->get(arr[p]);
            if (q->m401410()) {
                if (q->m402b7b() == 1 && q->f24 != 0xffff) g4d34b8->m402e87(&q->f24);
                q->m4024f5();
            }
        }
        m401f78();
        faa = 8;
    }
}

struct S4250D3 {
    char pad0[8];
    unsigned short f8;
    unsigned short arr[0x50];
    unsigned short f(unsigned char a1, unsigned char a2);
};
unsigned short S4250D3::f(unsigned char a1, unsigned char a2) {
    g4d34e4_4219d9->m403080(a1, a2);
    unsigned int r = 0xffffffff;
    unsigned short a = 0xffff;
    P4422A1* t;
    unsigned int p;
    for (unsigned short s = 0; s < f8; s++) {
        if (arr[s] == 0xffff) continue;
        t = g4d34cc->get(arr[s]);
        p = g4d34e4_4219d9->m402130(t->f8, t->f9);
        if (p < r) {
            r = p;
            a = arr[s];
        }
    }
    return a;
}

struct V490E1A {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual int __stdcall v7();
    virtual void __stdcall v8();
};
struct S490E1A {
    V490E1A* f0;
    char pad4[4];
    int f8;
    unsigned char arr[0x100];
    unsigned char f10c;
    unsigned char f10d;
    void f(int a);
};
void S490E1A::f(int a) {
    if (a != 0) {
        f8 = (f0->v7() == 0);
        f10c = 0;
        f10d = 0;
        for (unsigned short p = 0; p < 0x100; p++) arr[p] = 0;
    } else {
        f0->v8();
        f8 = 0;
    }
}

struct S4226BB {
    char pad0[8];
    unsigned short f8;
    unsigned short arr[0x50];
    char padAA[0xbe - 0xaa];
    unsigned short fbe;
    int f(unsigned short a);
};
int S4226BB::f(unsigned short a) {
    P4422A1* q = g4d34cc->get(a);
    if (f8 >= 0x50) return 0;
    f8++;
    for (unsigned short p = 0; p < 0x50; p++) {
        if (arr[p] == 0xffff) {
            arr[p] = a;
            break;
        }
    }
    q->f2f = fbe;
    return 1;
}

struct R49116E { int f0; int f4; int f8; int f0c; };
struct T49116E_SUB { unsigned short f0; unsigned short f2; int f4; int f8; };
struct S49116E {
    char pad0[0x10];
    R49116E f10;
    R49116E f20;
    char pad30[0x38 - 0x30];
    T49116E_SUB* f38;
    void m491613();
    void f(R49116E* a);
};
void S49116E::f(R49116E* a) {
    f20 = *a;
    if (f38 != 0) {
        int p = f38->f4;
        f10.f0 = a->f0 - p;
        int q = f38->f8;
        f10.f4 = a->f4 - q;
        unsigned short r = f38->f0;
        int s = f38->f4;
        f10.f8 = a->f8 - r / 3 - s;
        unsigned short t = f38->f2;
        int u = f38->f8;
        f10.f0c = a->f0c - t / 3 - u;
    } else {
        f10 = *a;
    }
    m491613();
}

struct T49127C { void m48bfcd(); };
struct V49127C {
    virtual void v0(); virtual void v1();
    virtual void __stdcall v2();
    virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void __stdcall v8();
};
struct S49127C {
    char pad3c[0x3c];
    T49127C* f3c;
    char pad40[0x5c - 0x40];
    V49127C* f5c;
    char pad60[0x64 - 0x60];
    int f64;
    void f();
};
void S49127C::f() {
    if (f3c) {
        T49127C* q = f3c;
        T49127C* p = q;
        p != 0 ? (((p->m48bfcd(), 1) & 1) ? ext499390(p) : (void)0, (void*)p) : (void*)0;
        f3c = 0;
    }
    if (f5c) {
        if (f64) f5c->v8();
        f5c->v2();
        f5c = 0;
    }
}

struct G4959F0 {
    int m48b7ea(void*, unsigned int);
    int m48b84e(char*, unsigned int);
};
struct S4959F0 {
    char pad1a[0x1a];
    char* f1a;
    char f1e[0x18];
    int f(G4959F0* a);
};
int S4959F0::f(G4959F0* a) {
    char buf[0x1f4];
    if (!a->m48b7ea(this, 0x1a)) return 0;
    if (!a->m48b7ea(f1e, 0x18)) return 0;
    if (!a->m48b84e(buf, 0x1f3)) return 0;
    f1a = (char*)ext48bbcd_4762DB(ext499a80_4762DB(buf) + 1);
    if (f1a != 0) ext499b50_4762DB(f1a, buf);
    return 1;
}

struct O477AE5 { void m401d16(char*); void m402b8f(unsigned short); };
struct S477AE5 {
    char pad43[0x43];
    char* f43;
    char pad47[2];
    unsigned short f49;
    O477AE5* f4b;
    char pad4f[0x51 - 0x4f];
    unsigned char f51;
    void f();
};
void S477AE5::f() {
    if (f43 != 0) {
        if (f51 != 0) {
            char o[0x3e8];
            int n = ext499a80_4762DB(f43);
            int i;
            for (i = 0; i < n; i++) o[i] = '*';
            o[i] = 0;
            f4b->m401d16(o);
        } else {
            f4b->m401d16(f43);
        }
    }
    f4b->m402b8f(f49);
}

extern "C" int (__stdcall *fn5687e8_45F1FC)(int, int, int);
extern "C" int (__stdcall *fn5687f4_45F1FC)(int, int, int, int, int);
struct T45F1FC_SUB {
    int m401c4e(int, int, int, int);
    int m402699();
    int m401f19();
    int m402b99();
};
struct S45F1FC {
    char pad0[8];
    int f8;
    int f0c;
    char pad10[0x444 - 0x10];
    int f444;
    char pad448[4];
    T45F1FC_SUB sub;
    int f();
};
int S45F1FC::f() {
    int p = fn5687e8_45F1FC(f0c, f444, 0);
    if (p != 0) {
        if (!fn5687f4_45F1FC(f0c, sub.m402b99(), sub.m401f19(), sub.m402699(), sub.m401c4e(f8, 0, 0, 0xcc0020))) return 0;
        fn5687e8_45F1FC(f0c, p, 0);
        return 1;
    }
    return 0;
}

struct T49346D { unsigned short f0; void m48c021(int, int, int); };
struct S49346D {
    unsigned short f0;
    char pad2[2];
    int f4;
    T49346D* arr[0x100];
    void f(int a1, int a2, int a3, char* a4);
};
void S49346D::f(int a1, int a2, int a3, char* a4) {
    int p = a2;
    int q = a3;
    while (*a4 != 0) {
        char r = *a4;
        switch (r) {
        case 0x20:
            p += f0;
            break;
        default:
            {
                T49346D* s = arr[(unsigned char)r];
                if (s != 0) {
                    s->m48c021(a1, p, q);
                    unsigned short t = s->f0;
                    p += t;
                }
                p += f4;
            }
        }
        a4++;
    }
}

struct T418EB7 { unsigned char f0; unsigned char f1; unsigned char f2; unsigned char f3; char pad4[1]; unsigned char f5; };
struct Q418EB7 { void m402e2d(unsigned char); };
struct S418EB7 {
    char pad20[0x20];
    int arr20[8];
    int arr40[8];
    T418EB7* m4029be(unsigned short);
    void m401460(unsigned char, unsigned char, unsigned char, unsigned char, int);
    void m401a55(int);
    void f(unsigned short* a);
};
void S418EB7::f(unsigned short* a) {
    T418EB7* q = m4029be(*a);
    Q418EB7* p = (Q418EB7*)g4d34d0->m402cb1(q->f1, q->f2);
    switch (q->f3) {
    case 2:
        arr40[q->f0]--;
        m401460(q->f1, q->f2, q->f5, q->f0, 0);
        break;
    default:
        p->m402e2d(q->f0);
    }
    arr20[q->f0]--;
    m401a55(*a);
    *a = 0xffff;
}

struct T48BAFF_A { void m49127c(); };
struct T48BAFF_B { void m490a33(); };
struct V48BAFF { virtual void v0(); virtual void v1(); virtual void __stdcall v2(); };
struct S48BAFF {
    V48BAFF* f0;
    T48BAFF_A* f4;
    T48BAFF_B* f8;
    void m48bad7();
    void f();
};
void S48BAFF::f() {
    T48BAFF_A* q = f4;
    T48BAFF_A* p = q;
    p != 0 ? (((p->m49127c(), 1) & 1) ? ext499390(p) : (void)0, (void*)p) : (void*)0;
    T48BAFF_B* s = f8;
    T48BAFF_B* r = s;
    r != 0 ? (((r->m490a33(), 1) & 1) ? ext499390(r) : (void)0, (void*)r) : (void*)0;
    f0->v2();
    m48bad7();
}

struct S434293 {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(int, Local412743*);
    char pad4[0x376 - 4];
    int f376;
    int f37a;
    void m48f872(int);
    void f(int arg);
};
void S434293::f(int arg) {
    if (f376 != 0) {
        Local412743 a;
        a.m401591(0, 0, g4c13d0_466142[g4c38a4_466142].f0, g4c13d0_466142[g4c38a4_466142].f4);
        v3(arg, &a);
        f376 = 0;
        f37a = 0;
    } else if (f37a != 0) {
        Local412743 b;
        b.m401591(0, 0, 0xd2, 0xc8);
        v3(arg, &b);
        f37a = 0;
    }
    m48f872(arg);
}

struct R44C1FA { void m48c021(); };
struct O44C1FA { R44C1FA* m402c70(int, int, int, int); };
struct T44C1FA {
    char pad0[1];
    unsigned char f1;
    int f2;
    int f6;
    char padA[0x1c - 0xa];
    unsigned char f1c;
    unsigned char f1d;
    char pad1e[0x22 - 0x1e];
    int m402fa4();
};
struct G44C1FA { int m402248(); T44C1FA* m402f54(int); };
extern G44C1FA* g4d34c0_44C1FA;
extern "C" unsigned char g4e3426_44C1FA[];
struct S44C1FA {
    char pad50[0x50];
    O44C1FA* f50;
    void f(int a1, int a2, int a3);
};
void S44C1FA::f(int a1, int a2, int a3) {
    unsigned short t = g4d34c0_44C1FA->m402248() + 1;
    T44C1FA* s = g4d34c0_44C1FA->m402f54(0);
    int p = a2 * 0x28;
    int q = a3 * 0x28;
    for (unsigned short r = 0; r < t; r++, s++) {
        if (!s->m402fa4()) continue;
        f50->m402c70(((unsigned short*)(g4e3426_44C1FA + s->f1 * 0x1eda + s->f1d * 0x46))[s->f1c], a1, s->f2 - p, s->f6 - q)->m48c021();
    }
}

struct T43AD57 { int f0; int f4; };
struct Q43AD57 { int m401b54(); };
struct S43AD57 {
    int m401186(int, int, unsigned char*, unsigned char*);
    unsigned short m401852(T43AD57*, unsigned char);
    int f(T43AD57* arg, int* b, unsigned char* c, unsigned char d);
};
int S43AD57::f(T43AD57* arg, int* b, unsigned char* c, unsigned char d) {
    unsigned short q, a;
    Q43AD57* r;
    unsigned char s, t;
    if (m401186(arg->f0, arg->f4, &s, &t)) {
        q = m401852(arg, d);
        if (q != 0xffff) {
            *c = 0;
            *b = q;
            return 1;
        }
        r = (Q43AD57*)g4d34d0->m402cb1(s, t);
        if (r->m401b54()) {
            a = g4d34d0->m402fb8(s, t);
            if (a != 0xffff) {
                *c = 1;
                *b = a;
                return 1;
            }
        }
    }
    return 0;
}

struct S489A2B {
    char pad[0xbd0];
    int fbd0;
    void m402c43(int);
    void m4028fb(int);
    void m402009(int);
    void f(int arg);
};
void S489A2B::f(int arg) {
    m402c43(0);
    fbd0 = 1;
    switch (arg) {
    case 0: fbd0 = 0; break;
    case 2: m4028fb(0xe); break;
    case 3: m4028fb(0xf); break;
    case 5: m4028fb(4); break;
    case 6: m4028fb(0x10); break;
    default: m4028fb(1); break;
    }
    m402009(0);
}

struct P412A3E { char pad[2]; unsigned char f2; };
struct S412A3E {
    P412A3E* m402cb1(unsigned char, unsigned char);
    unsigned short f(unsigned char, unsigned char);
};
unsigned short S412A3E::f(unsigned char a, unsigned char b) {
    unsigned short s = 0, c = 0;
    P412A3E* p = m402cb1(a, b);
    c = f499385(p->f2 - m402cb1(a + 1, b)->f2);
    s = f499385(p->f2 - m402cb1(a, b + 1)->f2);
    if (s > c) c = s;
    s = f499385(p->f2 - m402cb1(a + 1, b + 1)->f2);
    if (s > c) c = s;
    return c;
}

struct A412D63 { int f0; int f4; int f8; int fc; };
void ext401E3D(A412D63*);
struct S412D63 {
    void m4022e3(A412D63*);
    void m4016c7(unsigned char, unsigned char);
    void m4012cb(unsigned char, unsigned char);
    void m402be9(A412D63, unsigned char);
    void f(A412D63* a, unsigned char b);
};
void S412D63::f(A412D63* a, unsigned char b) {
    unsigned int j, i;
    m4022e3(a);
    for (j = a->f4; j < a->fc; j++) {
        for (i = a->f0; i < a->f8; i++) {
            m4016c7(i, j);
            m4012cb(i, j);
        }
    }
    ext401E3D(a);
    m4022e3(a);
    m402be9(*a, b);
}

struct T48FFD5 { unsigned short f0; unsigned char f2; };
struct E48FFD5 { unsigned short f0; unsigned short f2; char pad[4]; };
struct S48FFD5 {
    char pad[0x300];
    E48FFD5 arr[8];
    unsigned short f340;
    void f(unsigned short k);
};
void S48FFD5::f(unsigned short k) {
    if (k >= f340) return;
    E48FFD5* b = &arr[k];
    T48FFD5 a = ((T48FFD5*)this)[b->f0 + b->f2 - 1];
    unsigned short c = b->f2 - 1;
    for (; c > 0; c--) {
        ((T48FFD5*)this)[b->f0 + c] = ((T48FFD5*)this)[b->f0 + c - 1];
    }
    ((T48FFD5*)this)[b->f0] = a;
}

struct S47EA20 {
    void f(unsigned char a, unsigned short b);
};
void S47EA20::f(unsigned char a, unsigned short b) {
    unsigned char c;
    unsigned char i;
    for (i = 0; i < 4; i++) {
        c = g4BBDC8_40C36C[a][i];
        if (c != 0xff) {
            if (c != 0x1a) {
                if (((unsigned short*)((char*)this - 0x1f))[c] < 0xffff - b)
                    ((unsigned short*)((char*)this - 0x1f))[c] += b;
                else
                    ((unsigned short*)((char*)this - 0x1f))[c] = 0xffff;
            }
        }
    }
}

struct T42E048 {
    char pad[0x14];
    unsigned short f14;
    char pad2[0x24];
    int m403210();
    int m40213a();
};
struct S42E048 {
    T42E048* m401023(int);
    unsigned short m402248();
    void f(unsigned short a);
};
void S42E048::f(unsigned short a) {
    T42E048* o = m401023(0);
    unsigned short n = m402248();
    unsigned short i;
    for (i = 0; i <= n; i++, o++) {
        if (!o->m403210()) continue;
        if (o->m40213a()) continue;
        if (o->f14 == a) o->f14 = 0xffff;
    }
}

struct T458FEF {
    int f0;
    char pad4[4];
    unsigned char f8;
    int f9;
    char* fd;
    int m40196f();
    int m402ce3();
    void m40259f();
};
struct S458FEF {
    char pad[0x327];
    T458FEF o;
    unsigned char m401b2c();
    void m403076(T458FEF*, int, int);
    int f(char* a, void* b);
};
int S458FEF::f(char* a, void* b) {
    T458FEF* o = (T458FEF*)((char*)this + 0x327);
    if (o->m40196f() && o->m402ce3()) return 0;
    int n = ext499A80_438250(a) + 0x19;
    o->fd = (char*)ext48BBCD_46D38C(n);
    if (o->fd == 0) return 0;
    o->f9 = n;
    o->f0 = 0x14;
    o->f8 = m401b2c();
    ext499050(o->fd, b, 0x18);
    ext499050(o->fd + 0x18, a, ext499A80_438250(a) + 1);
    m403076(o, 0, 0);
    o->m40259f();
    return 1;
}

struct P48CDFD { int f0; int f4; };
struct R48CDFD { int m48b7ea(void*, int); };
struct S48CDFD {
    int f0;
    P48CDFD f4;
    int fc;
    int m48bf20(unsigned short, unsigned short, int);
    int f(R48CDFD* s);
};
int S48CDFD::f(R48CDFD* s) {
    P48CDFD p;
    unsigned short b, a;
    int t;
    if (!s->m48b7ea(&b, 2) || !s->m48b7ea(&a, 2) || !s->m48b7ea(&p, 8)) return 0;
    m48bf20(b, a, 0);
    f4 = p;
    t = a * b;
    if (fc != 0) {
        if (!s->m48b7ea((void*)fc, t)) return 0;
    }
    return 1;
}

struct U475C44 {
    unsigned char m492e18();
    int m492f2b();
    unsigned char m492e75();
};
struct S475C44 {
    char pad47[0x47];
    unsigned short f47;
    unsigned char f();
};
unsigned char S475C44::f() {
    if (((U475C44*)((char*)this + 0x4d))->m492e18()) {
        unsigned short i = 0;
        do {
            if (i == f47) {
                int n = ((U475C44*)((char*)this + 0x4d))->m492f2b();
                if (n == 0) return 0;
                int o = n;
                if (o == 0) return 0;
                ext499c40((int)((char*)this + 0x65), (void*)o, 0x12c);
                return 1;
            }
            i++;
        } while (((U475C44*)((char*)this + 0x4d))->m492e75());
    }
    return 0;
}

struct R47AD04 { int m48b7ea(void*, int); };
struct S47AD04 {
    int f(R47AD04* s);
};
int S47AD04::f(R47AD04* s) {
    return (s->m48b7ea(this, 1)
        && s->m48b7ea((char*)this + 1, 0x27)
        && s->m48b7ea((char*)this + 0x28, 1)
        && s->m48b7ea((char*)this + 0x29, 4)
        && s->m48b7ea((char*)this + 0x2d, 2)
        && s->m48b7ea((char*)this + 0x2f, 2)
        && s->m48b7ea((char*)this + 0x31, 2)) ? 1 : 0;
}

extern "C" void __stdcall ext48b64e(int);
extern "C" void __stdcall ext48b648();
extern "C" void __stdcall ext48b642(int);
extern "C" void __stdcall ext48b56a(int);
struct S4554C9 {
    char pad0[4];
    int f4;
    int f8;
    int fc;
    char pad10[0x128 - 0x10];
    int f128;
    int f12c;
    char pad130[0x134 - 0x130];
    int f134;
    int f138;
    char pad13c[0x4d4 - 0x13c];
    int f4d4;
    void m403486();
    void f();
};
void S4554C9::f() {
    if (f8) ext48b64e(f8);
    if (fc) ext48b64e(fc);
    ext48b648();
    if (f4) ext48b642(f4);
    if (f134) ext48BBDF(f134);
    if (f138) ext48BBDF(f138);
    if (f128) ext48BBDF(f128);
    if (f12c) ext48BBDF(f12c);
    if (f4d4) ext48b56a(f4d4);
    m403486();
}

extern "C" int __stdcall ext48b576(int, void*, int, int);
struct S45190C {
    char g0[0x34];
    void* arr[12];
    char g1[0x30];
    unsigned short count;
    int f(void* p, int a, int* out);
};
int S45190C::f(void* p, int a, int* out) {
    int h[9] = {0};
    int q;
    int r;
    int s;
    void* d = p;
    int e[8];
    unsigned short f;
    int g;
    int y;
    if (d == 0) return 0;
    for (f = 0; f < 0xc; f++) {
        if (arr[f] == 0) {
            arr[f] = (void*)ext48b576(-1, d, 0x8001, a);
            count++;
            *out = f;
            return (int)arr[f];
        }
    }
    return 0;
}

extern "C" int g4E2610_41A52B[];
struct S41A52B {
    char pad1[1];
    unsigned char f1;
    int f2;
    int f6;
    int fa;
    int fe;
    int f12;
    int f16;
    char pad1a[2];
    unsigned char f1c;
    char pad1d[1];
    unsigned short f1e;
    unsigned short f20;
    void f();
};
void S41A52B::f() {
    f1e++;
    int a = f12 * f1e / f20;
    int r = f16 * f1e / f20;
    int p;
    if (f1 != 0x1d) {
        p = g4E2610_41A52B[f1e * 0x1ff / f20];
        f1c = f1e * 5 / (f20 + 1);
    } else {
        p = 0;
        f1c = 2;
    }
    p = p * f20 >> 8;
    f2 = fa + a;
    f6 = fe + r - p;
}

struct S460587 {
    char pad388[0x388];
    int f388;
    int f38c;
    int f390;
    int f394;
    int f398;
    char pad39c[4];
    int arr3a0[5];
    int f3b4;
    int f3b8;
    unsigned char f3bc;
    int f3bd;
    int f3c1;
    char pad3c5[0x441 - 0x3c5];
    int f441;
    char pad445[0x4a2 - 0x445];
    int arr4a2[5];
    char pad4b6[0x4f2 - 0x4b6];
    int f4f2;
    char pad4f6[0x502 - 0x4f6];
    unsigned char f502;
    char pad503[0x566 - 0x503];
    int f566;
    int f56a;
    int f56e;
    int f572;
    int f576;
    void f();
};
void S460587::f() {
    f576 = -1;
    f572 = 0;
    f56e = 0;
    f56a = 0;
    f566 = 0;
    f388 = 0;
    f3b4 = 0;
    f3b8 = 0;
    f38c = 0;
    f394 = 0;
    f390 = 0;
    f398 = 0;
    f3c1 = 0;
    f3bc = 0;
    f3bd = 0;
    f441 = 0;
    f4f2 = 0;
    f502 = 0;
    for (unsigned short i = 0; i < 5; i++) arr3a0[i] = 0;
    for (i = 0; i < 5; i++) arr4a2[i] = 0;
}

struct S48E2F9 {
    void m48d1db(int, int, unsigned short);
    void f(int a, int b, unsigned short c, unsigned short d, unsigned short e);
};
void S48E2F9::f(int a, int b, unsigned short c, unsigned short d, unsigned short e) {
    int q = 0;
    int r = d;
    int t = 2 * d * d;
    int s = 2 * c * c;
    int u = 1;
    int v = s * d - 1;
    int p = v / 2;
    do {
        m48d1db(a - q, b - r, e);
        m48d1db(a + q, b - r, e);
        m48d1db(a - q, b + r, e);
        m48d1db(a + q, b + r, e);
        if (p >= 0) {
            p = p - u - 1;
            u = u + t;
            q++;
        }
        if (p < 0) {
            p = p + v - 1;
            v = v - s;
            r--;
        }
    } while (r > 0);
    m48d1db(a - q, b, e);
    m48d1db(a + q, b, e);
}

struct E4900CE { unsigned short f0; unsigned short f2; char pad[4]; };
struct S4900CE {
    char pad300[0x300];
    E4900CE arr[8];
    unsigned short f340;
    int f(unsigned short a);
};
int S4900CE::f(unsigned short a) {
    if (f340 == 0) return 0;
    for (unsigned short i = 0; i < f340; i++) {
        if (a >= arr[i].f0) {
            if (a <= arr[i].f0 + arr[i].f2) {
                return 1;
            }
        }
    }
    return 0;
}

struct B40AE54 { int m402f59(); };
struct S40AE54 {
    char pad12[0x12];
    unsigned char f12[4];
    P40B3EA* m402c1b();
    int m401d2f();
    B40AE54* m402c34(unsigned char);
    int f(unsigned char);
};
int S40AE54::f(unsigned char p1) {
    if (m401d2f()) {
        return m402c34(p1)->m402f59();
    }
    P40B3EA* p = m402c1b();
    for (unsigned short i = 0; i < 4; i++) {
        if (p->f66a[i] == p1) {
            if (f12[i]) {
                f12[i]--;
                return 1;
            }
        }
    }
    return 0;
}

struct B40B48D { void m4029af(); };
struct S40B48D {
    char pad16[0x16];
    unsigned char f16[4];
    P40B3EA* m402c1b();
    int m401d2f();
    B40B48D* m402c34(unsigned char);
    void f(unsigned char);
};
void S40B48D::f(unsigned char p1) {
    P40B3EA* p = m402c1b();
    if (m401d2f()) {
        m402c34(p1)->m4029af();
    } else {
        for (unsigned short i = 0; i < 4; i++) {
            if (p->f66a[i] == p1) {
                if (f16[i]) f16[i]--;
                break;
            }
        }
    }
}

struct S48FD47 {
    int m4900ce(unsigned short);
    unsigned char f(unsigned char a, unsigned char b, unsigned char c);
};
unsigned char S48FD47::f(unsigned char a, unsigned char b, unsigned char c) {
    int q = 0x7fffffff;
    unsigned char u = 0;
    unsigned char* p = (unsigned char*)this + 3;
    int t;
    int r;
    int v;
    unsigned short s;
    for (s = 1; s < 0xff; s++, p += 3) {
        if (m4900ce(s)) continue;
        t = f499385(a - p[0]);
        t = t * t;
        r = f499385(b - p[1]);
        r = r * r;
        v = f499385(c - p[2]);
        v = v * v;
        t = t + r + v;
        if (t < q) {
            q = t;
            u = s;
        }
    }
    return u;
}

struct P458D69 {
    char data[9];
    int f9;
    int f0d;
};
struct R458D69 {
    int m49687c(void*, int, int);
    int m49698a(void*, int, int);
};
struct S458D69 {
    char pad8f[0x8f];
    R458D69* f8f;
    int f(P458D69* a, int b, int c);
};
int S458D69::f(P458D69* a, int b, int c) {
    int q = 0x38;
    if (a->f0d != 0) {
        q += a->f9;
    } else {
        a->f9 = 0;
    }
    char* r = (char*)ext48BBCD_46D38C(q);
    if (r == 0) return 0;
    char* s = r;
    m499050((void*)s, (void*)a, 0x38);
    s += 0x38;
    if (a->f0d != 0) {
        m499050((void*)s, (void*)a->f0d, a->f9);
    }
    int p;
    if (b != 0) {
        p = f8f->m49698a((void*)r, q, c);
    } else {
        p = f8f->m49687c((void*)r, q, c);
    }
    ext48BBDF((int)r);
    return p;
}

struct S40CD52 {
    unsigned char f0;
    unsigned char pad1[1];
    unsigned char f2;
    unsigned char f3;
    void f();
};
void S40CD52::f() {
    unsigned short r = 0;
    switch (f0) {
    case 0xe: r = 0x122; break;
    case 6: r = 0x126; break;
    case 3: r = 0x123; break;
    case 5: r = 0x125; break;
    case 4: r = 0x124; break;
    }
    if (r != 0) {
        if (g564990_458A55->m401e97(ext40145b_458A55(r), 1, f2, f3) != 0xffff) {
            g56497c_458A55->m4031f7();
            g56628c_458A55->m402a59(0x20);
        }
    }
}

struct H491951 {
    unsigned char m492e18();
    int m492f2b();
    unsigned char m492e75();
    void m492ad6();
};
struct O491951 { char pad[0x36a]; int f36a; };
struct V491951 { virtual int m(int); };
struct S491951 {
    O491951* m4929cc();
    void m49284d();
    void f();
};
void S491951::f() {
    int p;
    int q;
    V491951* r;
    V491951* s;
    O491951* t;
    O491951* u;
    if (m4929cc()) {
        t = m4929cc();
        p = t->f36a;
    } else {
        p = 0;
    }
    if (((H491951*)((char*)this + 0x18))->m492e18()) {
        do {
            q = ((H491951*)((char*)this + 0x18))->m492f2b();
            if (q == p) {
                u = m4929cc();
                u->f36a = 0;
                p = 0;
            }
            s = (V491951*)q;
            r = s;
            r ? r->m(1) : 0;
        } while (((H491951*)((char*)this + 0x18))->m492e75());
        ((H491951*)((char*)this + 0x18))->m492ad6();
    }
    m49284d();
}

struct H491A24 {
    unsigned char m492e18();
    int m492f2b();
    unsigned char m492e75();
    void m492ad6();
};
struct O491A24 { char pad[0x36e]; int f36e; };
struct V491A24 { virtual int m(int); };
struct S491A24 {
    O491A24* m4929cc();
    void m49284d();
    void f();
};
void S491A24::f() {
    int p;
    int q;
    V491A24* r;
    V491A24* s;
    O491A24* t;
    O491A24* u;
    if (m4929cc()) {
        t = m4929cc();
        p = t->f36e;
    } else {
        p = 0;
    }
    if (((H491A24*)((char*)this + 0xc))->m492e18()) {
        do {
            q = ((H491A24*)((char*)this + 0xc))->m492f2b();
            if (p == q) {
                u = m4929cc();
                u->f36e = 0;
                p = 0;
            }
            s = (V491A24*)q;
            r = s;
            r ? r->m(1) : 0;
        } while (((H491A24*)((char*)this + 0xc))->m492e75());
        ((H491A24*)((char*)this + 0xc))->m492ad6();
    }
    m49284d();
}

struct N42D096 {
    char pad21[0x21];
    unsigned short f21;
};
struct P42D096 {
    char pad8[8];
    unsigned char f8;
    unsigned char f9;
    char pad10[0x22 - 0xa];
    unsigned short f22;
    unsigned short f24;
    unsigned short f26;
    void m401776(int);
    void m4012fd();
};
struct G42D096_A {
    N42D096* m40337d(unsigned short);
};
struct Q42D096 {
    char pad7[7];
    unsigned short f7;
};
struct G42D096_B {
    int m401d61(unsigned char, unsigned char);
    Q42D096* m402cb1(unsigned char, unsigned char);
};
extern G42D096_A* g4d34c8_42D096;
extern G42D096_B* g4d34d0_42D096;
struct S42D096 {
    P42D096* m401023(unsigned short);
    void f(unsigned short a, unsigned short b);
};
void S42D096::f(unsigned short a, unsigned short b) {
    N42D096* p;
    Q42D096* q;
    P42D096* r;
    P42D096* s;
    r = m401023(b);
    p = g4d34c8_42D096->m40337d(a);
    r->m401776(0xa);
    r->m4012fd();
    if (p->f21 != 0xffff) {
        s = m401023(p->f21);
        while (s->f22 != 0xffff) {
            s = m401023(s->f22);
        }
        s->f22 = b;
    } else {
        p->f21 = b;
    }
    r->f22 = 0xffff;
    r->f24 = a;
    r->f26 = 0xf;
    if (g4d34d0_42D096->m401d61(r->f8, r->f9)) {
        q = g4d34d0_42D096->m402cb1(r->f8, r->f9);
        if (q->f7 == b) q->f7 = 0xffff;
    }
}

struct N420FCF {
    int m401feb(unsigned char);
    void m4011f4(unsigned char);
    void m4031d9(unsigned char);
};
struct G420FCF_A {
    N420FCF* m40337d(unsigned short);
};
struct Q420FCF {
    unsigned char f0;
    unsigned short f1;
    char pad3[3];
    unsigned char f6;
    unsigned char f7;
};
struct G420FCF_B {
    Q420FCF* m401ee7(unsigned short);
    void m4021a3(unsigned short*);
};
extern G420FCF_A* g4d34c8_420FCF;
extern G420FCF_B* g4d34b0_420FCF;
struct S420FCF {
    char pad2d[0x2d];
    unsigned char f2d;
    unsigned short f2e;
    void f(unsigned short a);
};
void S420FCF::f(unsigned short a) {
    N420FCF* p;
    Q420FCF* q;
    p = g4d34c8_420FCF->m40337d(a);
    if (f2e != 0xffff) {
        q = g4d34b0_420FCF->m401ee7(f2e);
        if (q->f6 == 1) return;
        if (a == q->f1) {
            if (p->m401feb(q->f7)) {
                p->m4011f4(q->f7);
                f2d = q->f7;
                q->f1 = 0xffff;
                q->f0 = 0;
            } else {
                g4d34b0_420FCF->m4021a3(&f2e);
            }
        } else {
            p->m4031d9(q->f7);
            f2d = 0xff;
            g4d34b0_420FCF->m4021a3(&f2e);
        }
    }
}

struct P417170 {
    unsigned char m40114a();
    void m40299b(int);
    void m401d02(unsigned char);
};
struct G417170_D0 { P417170* m402cb1(unsigned char, unsigned char); };
extern G417170_D0* g4d34d0_417170;
struct H417170 {
    unsigned char f0;
    unsigned char f1;
    void m403080(unsigned char, unsigned char);
    int m401424(unsigned char);
    void m401681(unsigned char);
};
extern H417170* g4d34e4_417170;
extern "C" unsigned char g4bbf30_417170[];
struct S417170 {
    void f(int a1, unsigned char a2, unsigned char a3);
};
void S417170::f(int a1, unsigned char a2, unsigned char a3) {
    unsigned char p;
    P417170* q;
    unsigned char r;
    q = g4d34d0_417170->m402cb1(a2, a3);
    p = q->m40114a();
    if (p == 0) return;
    q->m40299b(0);
    g4d34e4_417170->m403080(a2, a3);
    for (r = 0; r < 4; r++) {
        if (g4d34e4_417170->m401424(g4bbf30_417170[r * 3])) {
            q = g4d34d0_417170->m402cb1(g4d34e4_417170->f0, g4d34e4_417170->f1);
            if (q->m40114a() == p) {
                q->m401d02(g4bbf30_417170[r * 3 + 2]);
            }
            g4d34e4_417170->m401681(g4bbf30_417170[r * 3]);
        }
    }
}

struct H4218F5 {
    unsigned char f0;
    unsigned char f1;
};
extern H4218F5* g4d34e4_4218f5;
struct T4218F5 {
    unsigned char f0;
    unsigned char f1;
    char pad2[0xa];
    void m4025f4(H4218F5*);
    void m403080(unsigned char, unsigned char);
    int m401424(unsigned char);
    void m401681(unsigned char);
};
struct P4218F5 { int m4018f2(unsigned char); };
struct G4218F5_CC { P4218F5* m401023(unsigned short); };
extern G4218F5_CC* g4d34cc_4218f5;
struct Q4218F5 { char pad7[7]; unsigned short f7; };
struct G4218F5_D0 { Q4218F5* m402cb1(unsigned char, unsigned char); };
extern G4218F5_D0* g4d34d0_4218f5;
extern "C" unsigned char g4c008c_4218f5[];
struct S4218F5 {
    char pad3[3];
    unsigned char f3;
    char pad4[4];
    unsigned char f8;
    unsigned char f9;
    unsigned short f();
};
unsigned short S4218F5::f() {
    T4218F5 t;
    unsigned char a;
    unsigned short q;
    P4218F5* u;
    t.m4025f4(g4d34e4_4218f5);
    t.m403080(f8, f9);
    for (a = 0; a < 8; a++) {
        if (t.m401424(g4c008c_4218f5[a])) {
            q = g4d34d0_4218f5->m402cb1(t.f0, t.f1)->f7;
            if (q != 0xffff) {
                u = g4d34cc_4218f5->m401023(q);
                if (u->m4018f2(f3)) return q;
            }
            t.m401681(g4c008c_4218f5[a]);
        }
    }
    return 0xffff;
}

struct V49151E {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual int __stdcall v9(int, void*);
};
struct B49151E {
    int f0;
    int f4;
    char pad8[4];
    unsigned char f12;
    unsigned char f13;
    unsigned char f14;
    char pad15[1];
};
struct S49151E {
    int f0;
    int f4;
    char pad8[0x30 - 8];
    int f30;
    int f34;
    char pad38[8];
    int f40;
    int f44;
    int f48;
    int f4c;
    char pad50[4];
    int f54;
    char pad58[4];
    V49151E* f5c;
    char pad60[4];
    int f64;
    unsigned short f68;
    void m491613();
    void f();
};
void S49151E::f() {
    B49151E buf;
    int v;
    if (f64 == 0) return;
    if (f5c->v9(0x10, &buf) == 0) {
        f30 = buf.f0 * f68 / 0x64;
        f34 = buf.f4 * f68 / 0x64;
        v = f54;
        if (v == 0) {
            f0 += f30;
            f4 += f34;
        }
        f40 = buf.f12 & 0x80;
        f44 = buf.f13 & 0x80;
        f48 = buf.f14 & 0x80;
    }
    m491613();
    f4c = 1;
}

struct T45A628 {
    unsigned char f0;
    unsigned char f1;
    char pad2[0xa];
    void m4025f4(H4218F5*);
    void m403080(int, int);
    int m402130(unsigned char, unsigned char);
};
struct G45A628_S { int m402725(void*); };
extern G45A628_S* g56628c_45A628;
struct F45A628 {
    int m402dfb();
    int m4028b5();
    int m40232e();
    int m4031ed();
};
extern F45A628* g548fbc_45A628;
struct K45A628 { void m403233(); };
extern K45A628 g562628_45A628;
struct L45A628 { void m40172b(); };
extern L45A628* g548fb4_45A628;
extern "C" int fn499834_45A628();
extern "C" char g4c1390_45A628[];
extern "C" int g5626a2_45A628;
extern "C" unsigned int g562630_45A628;
struct S45A628 {
    unsigned char f0;
    unsigned char f1;
    int f2;
    void f(unsigned char a, unsigned char b, unsigned char c);
};
void S45A628::f(unsigned char a, unsigned char b, unsigned char c) {
    T45A628 t;
    t.m4025f4(g4d34e4_4218f5);
    if (a == 0 && g5626a2_45A628 != 0) return;
    {
        if (g562630_45A628 > f2) {
            t.m403080(g548fbc_45A628->m40232e() + g548fbc_45A628->m4031ed() / 2,
                      g548fbc_45A628->m402dfb() + g548fbc_45A628->m4028b5() / 2);
            if (t.m402130(b, c) > 0x1c) {
                if (g56628c_45A628->m402725(&g4c1390_45A628[a * 0x14 + (fn499834_45A628() % 2) * 0xa]) != 0) {
                    f0 = b;
                    f1 = c;
                    f2 = g562630_45A628 + 0x12c;
                    g562628_45A628.m403233();
                    g548fb4_45A628->m40172b();
                }
            }
        }
    }
}

struct Q4366FE { char pad4[4]; unsigned char f4; };
struct G4366FE_990 { Q4366FE* m402419(unsigned short); };
extern G4366FE_990* g564990_4366FE;
struct V4366FE {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void vfunc(int, int);
};
extern V4366FE* g56497c_4366FE;
struct T4366FE_W { int f0; };
struct M4366FE {
    void m48c0ff(int, int, int, int);
    void m48c021(int, int, int);
};
extern "C" int __cdecl fn401d0c_4366FE(int);
extern "C" M4366FE* __cdecl fn4019dd_4366FE(int);
struct S4366FE {
    char pad0[0x20];
    unsigned short f20;
    Rect490614 m4906b1();
    R49086A m49086a(T49086A*);
    T4366FE_W* m49080b();
    int m4034b8();
    int m402cf7(int);
    void f(T49086A* p1);
};
void S4366FE::f(T49086A* p1) {
    Q4366FE* q;
    R49086A b;
    T4366FE_W* c;
    Rect490614 d;
    int e;
    d.m48bc50();
    b = m49086a(p1);
    d = m4906b1();
    g56497c_4366FE->vfunc((int)p1, m4034b8());
    if (f20 == 0xffff) return;
    c = m49080b();
    e = c->f0;
    q = g564990_4366FE->m402419(f20);
    if (m402cf7(2)) {
        fn4019dd_4366FE(q->f4 + 0x1ea)->m48c0ff((int)p1, d.f0, d.f4, fn401d0c_4366FE(3));
    } else {
        fn4019dd_4366FE(q->f4 + 0x1ea)->m48c021((int)p1, d.f0, d.f4);
    }
}

struct P48F1CE;
struct A48F1CE { void m40346d(P48F1CE*); };
struct P48F1CE {
    unsigned char* m48fc2c(int);
};
struct V48F1CE_A {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    virtual void __stdcall v22(int, int);
};
struct V48F1CE_B {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual int __stdcall v6(int, int, int, void*);
};
struct B48F1CE {
    unsigned char f0;
    unsigned char f1;
    unsigned char f2;
    unsigned char f3;
};
struct S48F1CE {
    unsigned short f0;
    A48F1CE* f2;
    char pad6[0x1a - 6];
    V48F1CE_A* f1a;
    char pad1e[0x26 - 0x1e];
    V48F1CE_B* f26;
    void f(P48F1CE* p1);
};
void S48F1CE::f(P48F1CE* p1) {
    unsigned char* p;
    unsigned short i;
    B48F1CE jbuf[0x100];
    if (f0 & 4) {
        f2->m40346d(p1);
    } else {
        p = p1->m48fc2c(0);
        for (i = 0; i < 0x100; i++) {
            jbuf[i].f0 = p[i * 3];
            jbuf[i].f1 = p[i * 3 + 1];
            jbuf[i].f2 = p[i * 3 + 2];
            jbuf[i].f3 = 0;
        }
        f1a->v22(1, 0);
        f26->v6(0, 0, 0x100, jbuf);
    }
}

extern "C" int (__cdecl* fn4b6c38_497B7B)(void*, void*, int);
extern "C" char g4cd35c_497B7B[];
extern "C" char g4cd364_497B7B[];
struct T497B7B {
    char pad0[4];
    int f4;
    char pad8[2];
    unsigned short fa;
    int fc;
    char pad10[6];
    unsigned short f16;
};
struct S497B7B {
    unsigned short f0;
    unsigned short f2;
    int f4;
    int f8;
    unsigned short fc;
    unsigned short fe;
    char pad10[2];
    int f12;
    void* f(void* p1);
};
void* S497B7B::f(void* p1) {
    T497B7B* p;
    T497B7B* q;
    q = (T497B7B*)((char*)p1 + 0xc);
    while (fn4b6c38_497B7B(q, g4cd35c_497B7B, 4)) {
        q = (T497B7B*)((char*)q + q->f4 + (q->f4 & 1) + 8);
    }
    f0 = 1;
    fe = q->f16;
    f2 = q->fa;
    f4 = q->fc;
    fc = (f2 * fe) / 8;
    f8 = f4 * fc;
    p = (T497B7B*)((char*)p1 + 0xc);
    while (fn4b6c38_497B7B(p, g4cd364_497B7B, 4)) {
        p = (T497B7B*)((char*)p + p->f4 + (p->f4 & 1) + 8);
    }
    f12 = p->f4;
    return (char*)p + 8;
}

// ---- 0x4393D3 ----
struct O4393D3 { unsigned short m4023f6(); unsigned short m401d89(); };
extern "C" O4393D3* __cdecl fn4019dd_4393D3(int);
struct S4393D3 {
    Rect490614* m4906b1(Rect490614*);
    int m401870();
    int f(int, int);
};
int S4393D3::f(int a, int b) {
    int p;
    O4393D3* q;
    Rect490614 r;
    Rect490614 s;
    r.m48bc50();
    r = *m4906b1(&s);
    r.f4 = r.m4020bd();
    if (!r.m401bef(&a)) return 0;
    p = r.f0 + m401870();
    q = fn4019dd_4393D3(0x83);
    r.m48bc6e(p - q->m401d89() / 2, r.m4020bd() - q->m4023f6() / 2, q->m401d89(), q->m4023f6());
    if (!r.m401bef(&a)) return 0;
    return 1;
}

// ---- 0x46D4E5 ----
struct E46D4E5 {
    int f0;
    int f4;
    char f8[0x2c];
    unsigned char f34;
    int f35;
    int f39;
    char pad3d[5];
};
extern "C" unsigned int g56527c_46D4E5;
extern "C" unsigned char g565280_46D4E5;
extern "C" unsigned char g565281_46D4E5;
extern "C" E46D4E5 g5650f0_46D4E5[];
extern "C" void* __cdecl f499c40_46D4E5(void*, const void*, unsigned int);
extern "C" void __cdecl f48bbdf_46D4E5(void*);
struct X46D4E5 {
    int m4015d7();
    int m403071();
    int m49659c(int, void**);
};
struct S46D4E5 {
    char pad441[0x441];
    X46D4E5* f441;
    char* m40297d(int);
    void m401db6();
    void m401a69();
    void f();
};
void S46D4E5::f() {
    unsigned short p;
    void* a;
    E46D4E5* b;
    g56527c_46D4E5 = 0;
    g565280_46D4E5 = 1;
    g565281_46D4E5 = 0;
    b = &g5650f0_46D4E5[0];
    for (p = 0; p < 6; p++, b++) {
        b->f0 = 0;
        b->f4 = 0;
        b->f34 = p;
        b->f35 = -1;
        f499c40_46D4E5((void*)((char*)b + 8), m40297d(0x59), 0x18);
    }
    if (f441->m4015d7()) {
        b = &g5650f0_46D4E5[0];
        b->f0 = 1;
        b->f39 = 1;
        b->f4 = 1;
        b->f34 = 0;
        b->f35 = f441->m403071();
        if (f441->m49659c(f441->m403071(), &a)) {
            f499c40_46D4E5((void*)((char*)b + 8), a, 0x18);
            f48bbdf_46D4E5(a);
        }
        m401db6();
    }
    m401a69();
}

// ---- 0x475D51 ----
extern "C" int __cdecl f4a6740_475D51(const char*, const char*);
struct S475D51 {
    char pad45[0x45];
    unsigned short f45;
    unsigned short f47;
    unsigned short f49;
    void f();
};
void S475D51::f() {
    int a;
    unsigned short p;
    if (((U475C44*)((char*)this + 0x4d))->m492e18()) {
        p = 0;
        do {
            a = ((U475C44*)((char*)this + 0x4d))->m492f2b();
            if (a && f4a6740_475D51((char*)this + 0x65, (char*)a) == 0) {
                f47 = p;
                if (f47 < f45) f45 = f47;
                else if (f47 > f45 + f49) f45 = f47 - 1;
                return;
            }
            p++;
        } while (((U475C44*)((char*)this + 0x4d))->m492e75());
    }
}

// ---- 0x4746B6 ----
struct T4746B6 {
    char pad0[4];
    unsigned short f4;
    int f6;
    void m48d2fa(Rect490614*, int);
};
struct V4746B6 {
    virtual void a();
    virtual void b();
    virtual void c();
    virtual void v();
};
struct Q4746B6 { V4746B6* m4929cc(); };
struct O4746B6_A {
    void m4932da(R49086A*, int, int, char*);
    void m493313(R49086A*, int, int, char*, unsigned short, unsigned short, int);
};
struct O4746B6_B {
    O4746B6_A* f0;
    int f4;
    char pad8[8];
    unsigned short f10;
    unsigned short f12;
};
struct X4746B6 { int m401ec9(int); };
extern "C" X4746B6* g566274_4746B6;
struct S4746B6 {
    char pad20[0x20];
    char* f20;
    Rect490614* m4906b1(Rect490614*);
    R49086A m49086a(T4746B6*);
    O4746B6_B* m49080b();
    Q4746B6* m402d2e(T4746B6*, Rect490614*);
    void f(T4746B6*);
};
void S4746B6::f(T4746B6* p0) {
    R49086A p;
    Rect490614 q;
    O4746B6_B* b;
    unsigned short s, c;
    Rect490614 t;
    q.m48bc50();
    q = *m4906b1(&t);
    m402d2e(p0, &q)->m4929cc()->v();
    p0->m48d2fa(&q, g566274_4746B6->m401ec9(0));
    if (f20) {
        p = m49086a(p0);
        b = m49080b();
        if (b == 0) return;
        c = b->f10;
        s = b->f12;
        if (b->f4) b->f0->m4932da(&p, 2, 3, f20);
        else b->f0->m493313(&p, 2, 3, f20, c, s, 0);
    }
}

// ---- 0x40F467 ----
struct B40F467;
struct A40F467 {
    char pad0[0xe];
    B40F467* f0e;
    char pad12[0x2a];
    int m403143();
    unsigned char m401df7();
};
struct B40F467 { int m4033a0(int); };
struct S40F467 {
    unsigned short m402248();
    A40F467* m40337d(int);
    void m401b9f();
    void m402351();
    void f();
};
void S40F467::f() {
    A40F467* p;
    unsigned short q;
    unsigned short a;
    B40F467* b;
    B40F467* s;
    a = m402248();
    p = m40337d(0);
    for (q = 0; q <= a; q++, p = (A40F467*)((char*)p + 0x3c)) {
        if (!p->m403143()) continue;
        if (p->m401df7() != 1) continue;
        s = p->f0e;
        b = s;
        b ? b->m4033a0(1) : 0;
    }
    m401b9f();
    m402351();
}

// ---- 0x45CB92 ----
struct P45CB92 { unsigned char* f0; int f4; };
struct S45CB92 {
    static unsigned char* f(P45CB92*, char*);
};
unsigned char* S45CB92::f(P45CB92* arg0, char* arg1) {
    unsigned char* p;
    unsigned short q;
    unsigned short a;
    int r;
    int s;
    p = arg0->f0;
    s = arg0->f4;
    for (r = 0; r < s; r++) {
        a = 0;
        for (q = 0; q < 4; q++) {
            if (*(p + r + q) == arg1[q]) a++;
        }
        if (a == 4) return arg0->f0 + r;
    }
    return 0;
}

// ---- 0x48C044 ----
struct T48C044 { unsigned short f0; unsigned short f2; };
struct S48C044 {
    int f(T48C044*, int*, int*, unsigned short*, unsigned short*);
};
__declspec(naked) int S48C044::f(T48C044*, int*, int*, unsigned short*, unsigned short*) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0x10
        push ebx
        push esi
        push edi
        mov dword ptr [ebp - 0x10], ecx
        mov dword ptr [ebp - 8], 1
        mov eax, dword ptr [ebp + 8]
        xor ecx, ecx
        mov cx, word ptr [eax]
        mov dword ptr [ebp - 4], ecx
        mov edx, dword ptr [ebp + 8]
        xor eax, eax
        mov ax, word ptr [edx + 2]
        mov dword ptr [ebp - 0xc], eax
        xor edx, edx
        xor ecx, ecx
        mov esi, dword ptr [ebp + 0x14]
        mov edi, dword ptr [ebp + 0x18]
        mov dx, word ptr [esi]
        mov cx, word ptr [edi]
        mov esi, dword ptr [ebp + 0xc]
        mov edi, dword ptr [ebp + 0x10]
        mov eax, dword ptr [esi]
        mov ebx, dword ptr [ebp - 4]
        cmp eax, ebx
        jge L48C044_fail
        add eax, edx
        cmp eax, 0
        jle L48C044_fail
        mov eax, dword ptr [edi]
        mov ebx, dword ptr [ebp - 0xc]
        cmp eax, ebx
        jge L48C044_fail
        add eax, ecx
        cmp eax, 0
        jle L48C044_fail
        mov eax, dword ptr [esi]
        cmp eax, 0
        jge L48C044_s1
        add edx, eax
        mov eax, 0
        mov dword ptr [esi], eax
    L48C044_s1:
        mov ebx, dword ptr [ebp - 4]
        add eax, edx
        cmp eax, ebx
        jle L48C044_s2
        sub eax, ebx
        sub edx, eax
    L48C044_s2:
        mov eax, dword ptr [edi]
        cmp eax, 0
        jge L48C044_s3
        add ecx, eax
        mov eax, 0
        mov dword ptr [edi], eax
    L48C044_s3:
        mov ebx, dword ptr [ebp - 0xc]
        add eax, ecx
        cmp eax, ebx
        jle L48C044_done
        sub eax, ebx
        sub ecx, eax
        jmp L48C044_done
    L48C044_fail:
        mov dword ptr [ebp - 8], 0
    L48C044_done:
        mov esi, dword ptr [ebp + 0x14]
        mov edi, dword ptr [ebp + 0x18]
        mov word ptr [esi], dx
        mov word ptr [edi], cx
        mov eax, dword ptr [ebp - 8]
        pop edi
        pop esi
        pop ebx
        mov esp, ebp
        pop ebp
        ret 0x14
    }
}

// ---- 0x46B8ED ----
struct E46B8ED { char pad[0x25c]; };
struct O46B8ED {
    unsigned char m402c93();
    unsigned short m401631();
    void m402ea0();
    void m40209a(unsigned short, int, void*, int, int, int);
    void m401762(unsigned short);
    void m403030();
    void m4010aa();
};
struct G46B8ED { int m403035(void*, int, int*, int); };
extern "C" G46B8ED* g56499c_46B8ED;
struct S46B8ED {
    char pad452[0x452];
    O46B8ED* f452;
    void f();
};
void S46B8ED::f() {
    int p;
    E46B8ED q[100];
    unsigned char r;
    E46B8ED* s;
    unsigned short t;
    int u;
    if (g56499c_46B8ED == 0) return;
    if (g56499c_46B8ED->m403035(q, 0x64, &p, 0) == 0) {
        r = f452->m402c93();
        t = f452->m401631();
        f452->m402ea0();
        s = q;
        u = 0;
        for (; u < p; u++, s++) {
            f452->m40209a((unsigned short)u, -1, (void*)((char*)s + 0x2c), -1, -1, 0);
        }
        if (r) {
            f452->m401762(t);
            f452->m403030();
        }
        f452->m4010aa();
    }
}

struct E46B789 { char pad140[0x140]; int f140; int f144; };
struct O46B789 {
    unsigned char m402c93();
    unsigned short m401631();
    void m402ea0();
    void m40209a(unsigned short, int, void*, int, int, int);
    void m401762(unsigned short);
    void m403030();
    void m4010aa();
};
struct G46B789 { int m402441(void*, int, int*, int); };
extern "C" G46B789* g56499c_46B789;
struct S46B789 {
    char pad44e[0x44e];
    O46B789* f44e;
    void f();
};
void S46B789::f() {
    E46B789 p[100];
    int q;
    unsigned char r;
    E46B789* s;
    unsigned short t;
    int u;
    if (g56499c_46B789 == 0) return;
    if (g56499c_46B789->m402441(p, 0x64, &q, 0) == 0) {
        r = f44e->m402c93();
        t = f44e->m401631();
        f44e->m402ea0();
        s = p;
        u = 0;
        for (; u < q; u++, s++) {
            if ((s->f140 & 4) == 0) {
                f44e->m40209a((unsigned short)u, -1, s, -1, s->f144, 0);
            }
        }
        if (r) {
            f44e->m401762(t);
            f44e->m403030();
        }
        f44e->m4010aa();
    }
}

struct G42DB16 {
    void m403080(unsigned char, unsigned char);
    int m401424(unsigned char);
    void m401681(unsigned char);
    unsigned char m40195b(unsigned char);
};
extern "C" G42DB16* g4d34e4_42DB16;
struct A42DB16 {
    char pad8[8];
    unsigned char f8; unsigned char f9; unsigned char fa;
    char padb[0x1b];
    unsigned char f26; char pad27[1];
    unsigned char f28; unsigned char f29; unsigned char f2a;
    int m402220(int);
    void m401c21(int);
};
struct S42DB16 {
    int m401037(unsigned short, A42DB16*, unsigned char);
    int f(unsigned short, A42DB16*);
};
int S42DB16::f(unsigned short arg0, A42DB16* arg1) {
    unsigned char a;
    unsigned short q;
    if (arg1->m402220(8) != 0) return 0;
    g4d34e4_42DB16->m403080(arg1->f8, arg1->f9);
    a = arg1->fa;
    q = 0;
    for (; q < 8; q++) {
        if (g4d34e4_42DB16->m401424((unsigned char)q)) {
            if (m401037(arg0, arg1, (unsigned char)q)) {
                arg1->f26 = 2;
                arg1->f28 = a;
                arg1->f29 = (unsigned char)q;
                arg1->f2a = g4d34e4_42DB16->m40195b((unsigned char)q);
                arg1->m401c21(8);
                return 1;
            }
            g4d34e4_42DB16->m401681((unsigned char)q);
        }
    }
    return 0;
}

struct E413040 { char pad[0x17]; void m4029c8(unsigned char); };
struct S413040 {
    char pad8[8];
    int f8;
    E413040* m402cb1(unsigned char, unsigned char);
    void f(Rect490614, unsigned char);
};
void S413040::f(Rect490614 rect, unsigned char x) {
    unsigned short p;
    E413040* a;
    unsigned short b;
    unsigned char c;
    int d;
    unsigned short e;
    unsigned short f;
    if (x != 0xff) c = (unsigned char)(0x100 << x);
    else c = 0xff;
    p = rect.m402699();
    f = rect.m401c4e();
    a = m402cb1(rect.f0, rect.f4);
    d = f8 - p;
    e = 0;
    for (; e < f; e++, a += d) {
        b = 0;
        for (; b < p; b++, a++) {
            a->m4029c8(c);
        }
    }
}

struct P416BA2 { int m403012(); };
struct G416BA2 {
    P416BA2* m402cb1(unsigned char, unsigned char);
    void m4022e3(Rect490614*);
    void m402149(Rect490614*);
};
extern "C" G416BA2* g4d34d0_416BA2;
extern "C" void ext401e3d_416ba2(Rect490614*);
struct S416BA2 {
    void m40204f(unsigned char, unsigned char, unsigned char);
    void f(unsigned char, unsigned char, unsigned char);
};
void S416BA2::f(unsigned char a, unsigned char b, unsigned char c) {
    Rect490614 p;
    int q;
    int r;
    p.m48bc50();
    m40204f(a, b, c);
    p.m48bc6e(a - 1, b - 1, 3, 3);
    g4d34d0_416BA2->m4022e3(&p);
    for (q = p.f4; q < p.fc; q++) {
        for (r = p.f0; r < p.f8; r++) {
            if (g4d34d0_416BA2->m402cb1((unsigned char)r, (unsigned char)q)->m403012()) {
                m40204f((unsigned char)r, (unsigned char)q, c);
            }
        }
    }
    p.f0 += 1;
    p.f4 += 1;
    g4d34d0_416BA2->m402149(&p);
    ext401e3d_416ba2(&p);
}

struct G405A85 {
    unsigned char m403314();
    int m401d48();
};
extern "C" G405A85 g562628_405a85;
struct E405A85 {
    unsigned char f0; unsigned char f1;
    int f2; int f6; int fa; int fe;
};
struct S405A85 {
    unsigned short f0;
    E405A85 arr2[0x1f4];
    unsigned short f232a;
    E405A85 arr232c[0x64];
    int f(unsigned char, unsigned char, int, int, int, int);
};
int S405A85::f(unsigned char a0, unsigned char a1, int a2, int a3, int a4, int a5) {
    E405A85* p;
    if (a0 >= g562628_405a85.m403314()) return 0;
    if (g562628_405a85.m401d48()) {
        if (f232a >= 0x64) return 0;
        p = &arr232c[f232a];
        f232a++;
    } else {
        if (f0 >= 0x1f4) return 0;
        p = &arr2[f0];
        f0++;
    }
    p->f0 = a0;
    p->f1 = a1;
    p->f2 = a2;
    p->f6 = a3;
    p->fa = a4;
    p->fe = a5;
    return 1;
}

extern "C" unsigned char g558137_418916[];
extern "C" unsigned char g561705_418916[];
struct S418916 {
    char pad5[5];
    unsigned char f5;
    int m401ea6();
    unsigned char m402734();
    unsigned char m401dac();
    int m401b54();
    int f();
};
int S418916::f() {
    if (!m401ea6()) return 0;
    if (f5 != 0xff && *(int*)(g558137_418916 + f5 * 0x63) == 0) return 0;
    switch (g561705_418916[m402734() * 0x180 + m401dac() * 6]) {
        case 0:
        case 2:
        case 3:
        case 8:
            return 1;
    }
    if (m401b54()) return 0;
    return 0;
}

struct P417E9A {
    int m402450();
    unsigned char m402734();
    unsigned char m401dac();
    void m40293c(unsigned char);
};
struct G417E9A_D0 { P417E9A* m402cb1(unsigned char, unsigned char); };
extern "C" G417E9A_D0* g4d34d0_417e9a;
struct G417E9A_C4 { unsigned short m401f55(int); };
extern "C" G417E9A_C4* g4d34c4_417e9a;
extern "C" unsigned char g561705_417e9a[];
extern "C" unsigned char g4bbf5c_417e9a[];
extern "C" unsigned char g4bbf68_417e9a[];
extern "C" unsigned char g4bbf74_417e9a[];
struct S417E9A {
    int f(unsigned char, unsigned char);
};
int S417E9A::f(unsigned char x, unsigned char y) {
    unsigned char p;
    P417E9A* a;
    a = g4d34d0_417e9a->m402cb1(x, y);
    if (!a->m402450()) return 0;
    switch (g561705_417e9a[a->m402734() * 0x180 + a->m401dac() * 6]) {
        case 0:
        case 3:
            p = g4bbf5c_417e9a[g4d34c4_417e9a->m401f55(0xc)];
            break;
        case 2:
            p = g4bbf68_417e9a[g4d34c4_417e9a->m401f55(0xb)];
            break;
        case 8:
            p = g4bbf74_417e9a[g4d34c4_417e9a->m401f55(4)];
            break;
        default:
            return 0;
    }
    a->m40293c(p);
    return 1;
}

struct E458EFA {
    char pad8[8];
    unsigned char f8;
    int f9;
    int fd;
    char pad11[0x27];
    int m40196f();
    int m402ce3();
    void m40259f();
};
extern "C" int ext48bbcd_458efa(int);
extern "C" int ext40145b_458efa(int);
extern "C" unsigned char g5650f8_458efa[];
extern "C" int (__cdecl* fn568ab0_458efa)(int, int, void*, int);
struct S458EFA {
    int f(int*);
};
int S458EFA::f(int* arg0) {
    unsigned short p;
    E458EFA* a;
    unsigned short b = 0x18;
    a = (E458EFA*)((char*)this + 0x247);
    p = 0;
    for (; p < 4; p++, a++) {
        if (a->m40196f()) {
            if (a->m402ce3()) {
                *arg0 = ext48bbcd_458efa(a->f9 + 0xc8 - b);
                if (*arg0 != 0) {
                    fn568ab0_458efa(*arg0, ext40145b_458efa(0x132), g5650f8_458efa + a->f8 * 0x42, b + a->fd);
                }
                a->m40259f();
                if (*arg0 != 0) return 1;
            }
        }
    }
    return 0;
}

// ---- 0x46BA2F ----
struct O46BA2F {
    unsigned char m402c93();
    unsigned short m401631();
    void m402ea0();
    void m40209a(unsigned short, int, void*, int, int, int);
    void m401762(unsigned short);
    void m403030();
    void m4010aa();
};
struct G46BA2F { int m401e79(void*, int, int*, int); };
extern "C" G46BA2F* g56499c_46BA2F;
struct E46BA2F {
    char pad64[0x64];
    int f64;
    char pad68[4];
    int f6c;
    char pad70[4];
    int f74;
    char pad78[1];
};
struct S46BA2F {
    char pad445[0x445];
    unsigned char f445;
    char pad446[0x10];
    O46BA2F* f456;
    void f();
};
void S46BA2F::f() {
    char p[0x130];
    int q;
    E46BA2F r[0x3c];
    unsigned char s;
    unsigned short t;
    int u;
    E46BA2F* v;
    if (g56499c_46BA2F == 0) return;
    if (g56499c_46BA2F->m401e79(r, 0x3c, &q, 0) == 0) {
        s = f456->m402c93();
        t = f456->m401631();
        f456->m402ea0();
        v = r;
        u = 0;
        for (; u < q; u++, v++) {
            f456->m40209a((unsigned short)u, v->f64, v, v->f6c, -1, v->f74);
        }
        if (f445 == 0 && s != 0) {
            f456->m401762(t);
            f456->m403030();
        }
        f456->m4010aa();
        f445 = 0;
    }
}

// ---- 0x425015 ----
struct P425015 {
    char pad10[0x10];
    unsigned char f10;
    char pad11[0x21];
    int f32;
    int m401410();
};
struct G425015_CC { P425015* m401023(unsigned short); };
extern "C" G425015_CC* g4d34cc_425015;
struct G425015_B0 { unsigned short m402987(unsigned short); };
extern "C" G425015_B0* g4d34b0_425015;
struct S425015 {
    char pad8[8];
    unsigned short f8;
    unsigned short f0a[0x100];
    void f();
};
void S425015::f() {
    unsigned short p;
    P425015* a;
    for (p = 0; p < f8; p++) {
        a = g4d34cc_425015->m401023(f0a[p]);
        if (!a->m401410()) continue;
        if (a->f10 > 0xc8) continue;
        if (a->f32 != 0) continue;
        if (g4d34b0_425015->m402987(f0a[p]) != 0xffff) a->f32 = 1;
    }
}

// ---- 0x40C7F2 ----
struct P40C7F2 {
    char pad24[0x24];
    unsigned short f24;
    int m40139d();
    void m401523(int);
    void m4031c0(int, int);
    void m402199(int, int);
};
struct G40C7F2_CC {
    P40C7F2* m401023(unsigned short);
    void m402095(unsigned short, unsigned short);
};
extern "C" G40C7F2_CC* g4d34cc_40c7f2;
struct S40C7F2 {
    char pad8[8];
    unsigned short f8;
    char pad0a[0x19];
    unsigned short f23;
    unsigned short m402338(unsigned char);
    void f();
};
void S40C7F2::f() {
    int p;
    unsigned short q;
    unsigned short r;
    P40C7F2* s;
    unsigned short t;
    q = f23;
    while (q != 0xffff) {
        s = g4d34cc_40c7f2->m401023(q);
        t = s->f24;
        p = 0;
        r = 0;
        for (; r < 6; r++) {
            if (m402338(r) == q) {
                p = 1;
                break;
            }
        }
        if (p == 0 && s->m40139d()) {
            s->m401523(1);
            s->m4031c0(0, 0xfa);
            s->m402199(0xff, 0xff);
            g4d34cc_40c7f2->m402095(f8, q);
        }
        q = t;
    }
}

// ---- 0x4223EE ----
extern "C" double g4b3060_4223ee;
extern "C" double g4b3050_4223ee;
extern "C" unsigned short g535de0_4223ee[];
extern "C" double sin(double);
struct S4223EE {
    static void f();
};
void S4223EE::f() {
    double p = 3.1415926535;
    double s = p / g4b3060_4223ee;
    double q;
    unsigned short r;
    for (r = 0; r < 0x40; r++) {
        q = sin(r * s);
        q = q * g4b3050_4223ee;
        g535de0_4223ee[r] = (unsigned short)q;
    }
}

// ---- 0x41A099 ----
extern "C" double g4b3040_41a099;
extern "C" double g4b3030_41a099;
extern "C" int g4e2610_41a099[];
extern "C" double sqrt(double);
struct S41A099 {
    void f();
};
void S41A099::f() {
    unsigned short i;
    for (i = 0; i < 0x100; i++) {
        g4e2610_41a099[i] = (int)(sqrt((double)(i + 1)) * g4b3040_41a099 / g4b3030_41a099);
    }
    for (i = 0; i < 0x100; i++) {
        g4e2610_41a099[0x1ff - i] = g4e2610_41a099[i];
    }
}

// ---- 0x4073B0 ----
extern "C" unsigned char g4bbd60_4073b0[];
struct S4073B0 {
    void f();
};
void S4073B0::f() {
    unsigned short q;
    unsigned short p;
    for (q = 0; q < 0x1d; q++) {
        for (p = 0; p < 0x1c; p++) {
            ((unsigned char*)this + q * 0x1c)[p] = 5;
        }
    }
    for (q = 0; q < 8; q++) {
        *((unsigned char*)this + g4bbd60_4073b0[q * 3] * 0x1c + g4bbd60_4073b0[q * 3 + 1]) = g4bbd60_4073b0[q * 3 + 2];
    }
}

// ---- 0x4123C8 ----
struct P4123C8 {
    char pad1[1];
    unsigned char f1;
    unsigned char f2;
};
extern "C" int abs(int);
struct S4123C8 {
    char pad8[8];
    unsigned int f8;
    unsigned int fc;
    P4123C8* m402cb1(unsigned char, unsigned char);
    void f(unsigned char, unsigned char);
};
void S4123C8::f(unsigned char x, unsigned char y) {
    P4123C8* p;
    int q;
    int r;
    int s;
    if (x == 0 || x >= f8 - 1 || y >= fc - 1 || y == 0) return;
    p = m402cb1(x, y);
    s = p->f2 - m402cb1(x - 1, y)->f2;
    q = p->f2 - m402cb1(x, y + 1)->f2;
    r = (s + q) / 2;
    if (abs(r) > 20) r = abs(r) / r * 20;
    p->f1 = (unsigned char)(r * 100 / 125 + 16);
}

// ---- 0x4164DB ----
struct P4164DB {
    void m40236a();
    void m402284(int);
    void m40115e(int);
};
struct G4164DB {
    int m401ef1(int, int);
    P4164DB* m402cb1(unsigned char, unsigned char);
};
extern "C" G4164DB* g4d34d0_4164db;
struct E4164DB {
    char pad[0x698];
    int m402392(int, int);
};
extern "C" E4164DB g4d3d30_4164db[];
struct S4164DB {
    void f(unsigned char, unsigned char, unsigned char);
};
void S4164DB::f(unsigned char x, unsigned char y, unsigned char z) {
    Rect490614 p;
    P4164DB* q;
    int r;
    int s;
    E4164DB* t;
    p.m48bc50();
    t = &g4d3d30_4164db[z];
    p.m48bc6e(x - 5, y - 5, 10, 10);
    for (s = p.f4; s < p.fc; s++) {
        for (r = p.f0; r < p.f8; r++) {
            if (g4d34d0_4164db->m401ef1(r, s)) {
                q = g4d34d0_4164db->m402cb1(r, s);
                if (t->m402392(r - p.f0, s - p.f4)) {
                    q->m40236a();
                    q->m402284(0);
                    q->m40115e(0xff);
                }
            }
        }
    }
    ext401e3d_416ba2(&p);
}


// ---- 0x40CB82 ----
struct P40CB82 { int m4018f2(unsigned char); };
struct G40CB82 { P40CB82* m401023(unsigned short); };
extern "C" G40CB82* g4d34cc_40cb82;
extern "C" unsigned short ext4020f9_40cb82(unsigned char, unsigned char, int, unsigned short*, int, unsigned char);
struct S40CB82 {
    char pad1[1];
    unsigned char f1;
    unsigned char f2;
    unsigned char f3;
    char pad4[0x25];
    unsigned short f29;
    int f();
};
int S40CB82::f() {
    unsigned short p;
    unsigned short q[0x14];
    P40CB82* r;
    unsigned short s;
    s = ext4020f9_40cb82(f2, f3, 8, q, 0x14, f1);
    if (s == 0) return 0;
    for (p = 0; p < s; p++) {
        if (q[p] == 0xffff) continue;
        r = g4d34cc_40cb82->m401023(q[p]);
        if (r->m4018f2(f1)) {
            f29 = q[p];
            return 1;
        }
    }
    return 0;
}

// ---- 0x423394 ----
struct P423394 {
    char pad8[8];
    unsigned char f8;
    unsigned char f9;
    char pad0a[0x1a];
    unsigned short f24;
    int m401410();
    int m402135();
    unsigned char m402b7b();
    void m4024f5();
};
struct G423394_CC { P423394* m401023(unsigned short); };
extern "C" G423394_CC* g4d34cc_423394;
struct G423394_B8 { void m402e87(unsigned short*); };
extern "C" G423394_B8* g4d34b8_423394;
struct S423394 {
    char pad1[1];
    unsigned char f1;
    unsigned short f2;
    char pad4[4];
    unsigned short f8;
    unsigned short f0a[0x50];
    char pad_aa[2];
    unsigned char fac;
    unsigned char fad;
    void m401f78();
    int f();
};
int S423394::f() {
    unsigned short p;
    unsigned short q;
    P423394* r;
    p = f8;
    q = 0;
    for (; q < 0x50; q++) {
        if (f0a[q] != 0xffff) {
            p--;
            r = g4d34cc_423394->m401023(f0a[q]);
            if (r->m401410() || (f1 == 2 && r->m402135())) {
                if (r->m402b7b() == 1 && r->f24 != 0xffff) {
                    g4d34b8_423394->m402e87(&r->f24);
                }
                r->m4024f5();
            }
        }
    }
    r = g4d34cc_423394->m401023(f2);
    fac = r->f8;
    fad = r->f9;
    m401f78();
    return 1;
}

// ---- 0x489514 ----
extern "C" int ext499a80_489514(char*);
extern "C" void ext499b60_489514(char*, char*);
extern "C" void ext49a080_489514(char*, char*, int);
struct S489514 {
    char pad[0x3d41a];
    char f3d41a;
    void m402c43(int);
    void m402009(int);
    bool f(char* arg0, int arg1);
};
bool S489514::f(char* arg0, int arg1) {
    bool p = false;
    int q;
    char* r;
    int s;
    int t;
    char* u;
    if (arg0 == 0) return false;
    *arg0 = 0;
    m402c43(1);
    if (f3d41a) {
        q = ext499a80_489514(&f3d41a);
        if (q < arg1) {
            ext499b60_489514(arg0, &f3d41a);
            f3d41a = 0;
        } else {
            ext49a080_489514(arg0, &f3d41a, arg1);
            r = &f3d41a + arg1;
            u = &f3d41a;
            s = q - arg1;
            t = 0;
            for (; t < s; t++, r++, u++) *u = *r;
            *u = 0;
        }
        p = true;
    }
    m402009(1);
    return p;
}

// ---- 0x42E0DE ----
struct P42E0DE {
    unsigned char f0;
    char pad1[2];
    unsigned char f3;
    char pad4[4];
    unsigned char f8;
    unsigned char f9;
    int m402590();
    unsigned char m4021da();
    int m4018b6();
    void m4024f5();
};
struct T42E0DE {
    char pad7[7];
    unsigned short f7;
};
struct G42E0DE_D0 { T42E0DE* m402cb1(unsigned char, unsigned char); };
extern "C" G42E0DE_D0* g4d34d0_42e0de;
struct G42E0DE_CC { void m401aaa(unsigned short*); };
extern "C" G42E0DE_CC* g4d34cc_42e0de;
extern "C" unsigned short ext402cbb_42e0de(int, unsigned char, unsigned char, void*, unsigned char);
struct R42E0DE { unsigned char b0; unsigned char b1; unsigned char pad[2]; };
struct S42E0DE {
    P42E0DE* m401023(unsigned short);
    int f(unsigned short a0, unsigned char a1, unsigned char a2);
};
int S42E0DE::f(unsigned short a0, unsigned char a1, unsigned char a2) {
    R42E0DE p;
    P42E0DE* q;
    q = m401023(a0);
    if (ext402cbb_42e0de(0, a1, a2, &p, q->f3) > 0) {
        q->f8 = p.b0;
        q->f9 = p.b1;
        g4d34d0_42e0de->m402cb1(q->f8, q->f9)->f7 = a0;
        if (q->f0 == 0 && q->m402590()) return 1;
        switch (q->m4021da()) {
        case 1:
            if (!q->m4018b6()) q->m4024f5();
            break;
        default:
            q->m4024f5();
        }
        return 1;
    } else {
        g4d34cc_42e0de->m401aaa(&a0);
        return 0;
    }
}

// ---- 0x433F39 ----
struct B433F39 {
    char pad[0x1c];
    void m48f9dd();
    void m48f9fb();
};
extern "C" B433F39 g548e80_433f39[];
extern "C" B433F39 g548dd8_433f39[];
struct S433F39 {
    char pad372[0x372];
    int f372;
    int f376;
    int f37a;
    char pad37e[4];
    int f382;
    unsigned short f386;
    int f388;
    int f38c;
    int f390[0xc];
    int f3c0;
    void f();
};
void S433F39::f() {
    unsigned short p;
    f3c0 = 0;
    f372 = 0;
    f37a = 0;
    f376 = 1;
    for (p = 0; p < 8; p++) g548e80_433f39[p].m48f9dd();
    for (p = 0; p < 6; p++) g548dd8_433f39[p].m48f9fb();
    for (p = 0; p < 0xc; p++) f390[p] = 0;
    f388 = 0;
    f38c = 0;
    f386 = 0xffff;
    f382 = 0;
}

// ---- 0x40EEEE ----
struct G40EEEE {
    unsigned short m401f55(unsigned short);
};
extern "C" G40EEEE* g4d34c4_40eeee;
struct S40EEEE {
    char pad0[0x590];
    char f590;
    char f591;
    char pad592[0x65c - 0x592];
    unsigned short f65c;
    int m402392(unsigned short, unsigned short);
    void f(unsigned char*, unsigned char*);
};
void S40EEEE::f(unsigned char* a0, unsigned char* a1) {
    unsigned short p;
    unsigned short q;
    unsigned short r;
    unsigned short s;
    q = 0;
    s = g4d34c4_40eeee->m401f55(f65c);
    for (r = 0; r < 0xa; r++) {
        for (p = 0; p < 0xa; p++) {
            if (m402392(p, r)) {
                if (q == s) {
                    *a0 = *a0 + p - 5 - f590;
                    *a1 = *a1 + r - 5 - f591;
                    return;
                }
                q++;
            }
        }
    }
}

// ---- 0x416400 ----
struct E416400 {
    char pad[0x698];
    int m402392(unsigned short, unsigned short);
};
extern "C" E416400 g4d3d30_416400[];
struct S416400 {
    void m4013c5(unsigned char, int, int, int);
    void m402bf3(unsigned char, int, int);
    void f(unsigned char a0, unsigned char a1, unsigned char a2, unsigned char a3, int a4);
};
void S416400::f(unsigned char a0, unsigned char a1, unsigned char a2, unsigned char a3, int a4) {
    Rect490614 p;
    int r;
    int s;
    E416400* t;
    p.m48bc50();
    t = &g4d3d30_416400[a0];
    p.m48bc6e(a2 - 5, a3 - 5, 10, 10);
    for (r = 0; r < 10; r++) {
        for (s = 0; s < 10; s++) {
            if (t->m402392(s, r)) {
                if (a4) {
                    m4013c5(a1, 3, p.f0 + s, p.f4 + r);
                } else {
                    m402bf3(a1, p.f0 + s, p.f4 + r);
                }
            }
        }
    }
}

// ---- 0x43F5D5 ----
struct E43F5D5 {
    char pad6[6];
    unsigned char f6;
    unsigned char f7;
};
struct T43F5D5 {
    unsigned char m401848(unsigned char, unsigned char);
};
struct G43F5D5 {
    char* m4024e1(unsigned char);
};
struct B43F5D5 {
    void m401b6d(unsigned int);
};
extern "C" E43F5D5 g4c03b0_43f5d5[];
extern "C" E43F5D5 g4c03e0_43f5d5[];
extern "C" E43F5D5 g4c0410_43f5d5[];
extern "C" E43F5D5 g4c0440_43f5d5[];
struct S43F5D5 {
    char pad0[0x43];
    unsigned char f43;
    unsigned char f44;
    char pad45[0x29d - 0x45];
    B43F5D5* f29d[8];
    void f();
};
void S43F5D5::f() {
    E43F5D5* p;
    unsigned short q;
    unsigned short r;
    B43F5D5* s;
    switch (f44) {
    case 10:
        r = 2;
        p = g4c03b0_43f5d5;
        break;
    case 11:
        r = 4;
        p = g4c03e0_43f5d5;
        break;
    case 12:
        r = 2;
        p = g4c0410_43f5d5;
        break;
    case 13:
        r = 3;
        p = g4c0440_43f5d5;
        break;
    }
    for (q = 0; q < r; q++, p++) {
        s = f29d[q];
        if (s) {
            s->m401b6d(((T43F5D5*)(((G43F5D5*)&g562628)->m4024e1(f43) + 0x32))->m401848(p->f7, p->f6));
        }
    }
}

// ---- 0x4095CD ----
struct S4095CD {
    char pad0[7];
    unsigned char f7;
    char pad8[2];
    unsigned char f0a[4];
    unsigned char f0e[4];
    unsigned char f12[4];
    unsigned char f16[4];
    char pad1a[3];
    unsigned short f1d;
    unsigned short f1f;
    unsigned short f21;
    unsigned short f23;
    char pad25[1];
    unsigned char f26;
    unsigned char f27;
    unsigned char f28;
    int m402658();
    void m4024d2(int);
    void f(unsigned char a0);
};
void S4095CD::f(unsigned char a0) {
    unsigned short p;
    f7 = a0;
    if (m402658()) {
        for (p = 0; p < 4; p++) {
            f0a[p] = 0;
            f0e[p] = 0;
        }
        for (p = 0; p < 4; p++) {
            f12[p] = 0;
            f16[p] = 0;
        }
        f1f = 0;
        f1d = 0;
        f21 = 0xffff;
        f23 = 0xffff;
        f28 = 0;
        if (a0 == 2) m4024d2(0);
        else m4024d2(1);
        f26 = 1;
        f27 = 0;
    }
}

// ---- 0x41FDEA ----
struct E41FDEA {
    unsigned short f0[0x74];
    char pad_e8[1];
    unsigned char f_e9[0x29];
    char pad_end[0x1d];
};
struct S41FDEA {
    char pad0[1];
    unsigned int f1;
    void f(unsigned char a0);
};
extern "C" unsigned char g4bfff0_41fdea[];
void S41FDEA::f(unsigned char a0) {
    unsigned short p;
    unsigned short q;
    E41FDEA* r;
    r = (E41FDEA*)(a0 * 0x12f + *(int*)((char*)this + 1));
    for (q = 0; q < 0x29; q++) {
        if (r->f_e9[q] == 0) {
            for (p = 0; p < 3; p++) {
                if (g4bfff0_41fdea[q * 3 + p] != 0xff && r->f0[g4bfff0_41fdea[q * 3 + p]] != 0) {
                    r->f_e9[q] = 1;
                    break;
                }
            }
        }
    }
}

// ---- 0x42276D ----
struct S42276D {
    char pad8[8];
    unsigned short f8;
    unsigned short f0a[0x50];
    int f(unsigned short a0);
};
int S42276D::f(unsigned short a0) {
    unsigned short* p;
    unsigned short q;
    unsigned short r;
    for (r = 0; r < 0x50; r++) {
        if (f0a[r] == a0) {
            f8--;
            p = &f0a[r];
            for (q = r; q < 0x4f; q++, p++) {
                *p = *(p + 1);
                if (*p == 0xffff) break;
            }
            return 1;
        }
    }
    return 0;
}

// ---- 0x440EA4 ----
extern "C" void ext499b50_440ea4(char*, char*);
extern "C" void ext499afb_440ea4(char*, char*, int, unsigned int, unsigned int);
extern "C" void ext499c40_440ea4(char*, char*, int);
extern "C" unsigned int g562630_440ea4;
extern "C" unsigned char g5626b6_440ea4;
struct G440EA4 {
    void m402c66(unsigned short);
    int m401d48();
};
struct S440EA4 {
    void m401cb2();
    void f(unsigned char a0);
};
void S440EA4::f(unsigned char a0) {
    char* p;
    char q[0x1f4];
    char r[0x258];
    char* s;
    char t[0x1f4];
    p = fn40145b(0xcd);
    s = fn40145b(0xce);
    ext499b50_440ea4(t, p);
    ext499b50_440ea4(q, s);
    ((G440EA4*)&g562628)->m402c66(a0);
    if (((G440EA4*)&g562628)->m401d48()) {
        ext499afb_440ea4(r, q, g5626b6_440ea4, g562630_440ea4 / 0x8ca0, (g562630_440ea4 % 0x8ca0) / 0x258);
    } else {
        ext499afb_440ea4(r, t, g5626b6_440ea4, g562630_440ea4 / 0x8ca0, (g562630_440ea4 % 0x8ca0) / 0x258);
    }
    ext499c40_440ea4((char*)this + a0 * 0x78 + 0x381, r, 0x76);
    m401cb2();
}

// ---- 0x4100A8 ----
struct B4100A8 { int m40205e(int); };
struct A4100A8 {
    char pad0[0xe];
    B4100A8* f0e;
    int m403143();
    unsigned char m401df7();
};
struct S4100A8 {
    int m402ad1(int);
    A4100A8* m40337d(int);
    unsigned short m402248();
    int f(int a0);
};
int S4100A8::f(int a0) {
    A4100A8* p;
    unsigned short q;
    unsigned short r;
    if (!m402ad1(a0)) return 0;
    p = m40337d(0);
    q = m402248();
    for (r = 0; r <= q; r++, p = (A4100A8*)((char*)p + 0x3c)) {
        if (!p->m403143()) continue;
        if (p->m401df7() != 1) continue;
        if (!p->f0e->m40205e(a0)) return 0;
    }
    return 1;
}

// ---- 0x42EA10 ----
struct T42EA10 {
    unsigned char f0;
    char pad1[2];
    unsigned char f3;
    char pad4[0x2a];
    unsigned short f2e;
    int m403210();
};
struct S42EA10 {
    T42EA10* m401023(int);
    unsigned short m402248();
    void f(unsigned char a0, unsigned short a1);
};
void S42EA10::f(unsigned char a0, unsigned short a1) {
    unsigned short p;
    unsigned short q;
    T42EA10* r;
    r = m401023(0);
    q = m402248();
    for (p = 0; p <= q; p++, r = (T42EA10*)((char*)r + 0x3a)) {
        if (!r->m403210()) continue;
        if (r->f0 != 0) continue;
        if (r->f3 != a0) continue;
        if (r->f2e == a1) {
            r->f2e = 0xffff;
            break;
        }
    }
}

// ---- 0x47CC2D ----
extern "C" unsigned short ext402d4c_47cc2d(unsigned char, unsigned char, int);
struct S47CC2D {
    char pad2[2];
    int f2;
    char pad6[1];
    unsigned char f7;
    char pad8[0x12];
    unsigned char f1a;
    unsigned char f1b;
    char pad1c[2];
    unsigned short f1e;
    unsigned short f20;
    int f();
};
int S47CC2D::f() {
    int p;
    p = 0;
    switch (f2) {
    case 3:
        f20 = 0;
        f1e = ext402d4c_47cc2d(f7, f1a, f1b + 1);
        switch (f1e) {
        case 0xffff:
            p = 2;
            break;
        case 0xfffe:
            p = 7;
            break;
        default:
            f2 = 4;
            p = 4;
            break;
        }
        break;
    case 4:
        if (f20 >= f1e) f2 = 5;
        else p = 2;
        break;
    }
    return p;
}

// ---- 0x47D61B ----
struct R47D61B { unsigned char b0; unsigned char b1; };
struct T47D61B {
    unsigned char f0;
    unsigned char f1;
    unsigned short f2;
    R47D61B arr[0x1e];
};
struct G47D61B { int m4026fd(unsigned char, unsigned char, int, int, int, int); };
extern "C" G47D61B* g4d34e8_47d61b;
extern "C" unsigned short ext402cbb_47d61b(unsigned char, unsigned char, unsigned char, R47D61B*, unsigned char);
struct S47D61B {
    char pad7[7];
    unsigned char f7;
    int f(unsigned char a0, unsigned char a1, int a2);
};
int S47D61B::f(unsigned char a0, unsigned char a1, int a2) {
    unsigned short q;
    T47D61B p;
    switch (a2) {
    case 1:
        p.f0 = 6;
        p.f1 = 3;
        break;
    case 2:
        p.f0 = 7;
        p.f1 = 4;
        break;
    default:
        p.f0 = 8;
        p.f1 = 5;
        break;
    }
    p.f2 = ext402cbb_47d61b(p.f0, a0, a1, p.arr, f7);
    if (p.f2 == 0) return 0;
    for (q = 0; q < p.f2; q++) {
        g4d34e8_47d61b->m4026fd(f7, 0x1d, p.arr[q].b0, p.arr[q].b1, p.f1, 0);
    }
    return 1;
}
// ---- 0x413284 ----
struct T413284 { int m401b54(); };
struct S413284 {
    T413284* m402cb1(unsigned char, unsigned char);
    unsigned char f(unsigned char a0, unsigned char a1, unsigned char a2, unsigned char a3);
};
unsigned char S413284::f(unsigned char a0, unsigned char a1, unsigned char a2, unsigned char a3) {
    int p;
    unsigned char q;
    int r;
    r = a0 - a2;
    p = a1 - a3;
    q = 0;
    if (r > 0 && m402cb1(a2 + 1, a3)->m401b54()) q = 2;
    else if (r < 0 && m402cb1(a2 - 1, a3)->m401b54()) q = 6;
    else if (p < 0 && m402cb1(a2, a3 - 1)->m401b54()) q = 0;
    else if (m402cb1(a2, a3 + 1)->m401b54()) q = 4;
    return q;
}

// ---- 0x4815EA ----
struct E4815EA {
    char pad[9];
    int m4027ac(unsigned short);
    void m4032b0();
    void m4028c9(unsigned char, unsigned char);
    int m401686();
    void m40189d(unsigned short, unsigned char, unsigned char);
};
struct S4815EA {
    char pad0[0x243];
    E4815EA arr[0xa];
    void f(unsigned short a0, unsigned char a1, unsigned char a2);
};
void S4815EA::f(unsigned short a0, unsigned char a1, unsigned char a2) {
    unsigned short p;
    for (p = 0; p < 0xa; p++) {
        if (arr[p].m4027ac(a0)) {
            arr[p].m4032b0();
            arr[p].m4028c9(a1, a2);
            return;
        }
    }
    for (p = 0; p < 0xa; p++) {
        if (!arr[p].m401686()) {
            arr[p].m40189d(a0, a1, a2);
            return;
        }
    }
}

// ---- 0x42DF58 ----
struct U42DF58 { unsigned short f0; };
struct T42DF58 {
    unsigned char f0;
    unsigned short f1;
    char pad3[0xd];
    unsigned char f10;
    char pad11[0x29];
    int m403210();
    int m40213a();
    unsigned char m402b7b();
    U42DF58* m4026da();
};
struct S42DF58 {
    T42DF58* m401023(int);
    unsigned short m402248();
    void f();
};
void S42DF58::f() {
    unsigned short p;
    unsigned short q;
    T42DF58* r;
    r = m401023(0);
    q = m402248();
    for (p = 0; p <= q; p++, r = (T42DF58*)((char*)r + 0x3a)) {
        if (!r->m403210()) continue;
        if (!r->m40213a()) {
            if (r->f0 != 0x1c) {
                if (r->f0 != 0x1d) {
                    if (r->f10 > 0) r->f10--;
                    if (r->m402b7b() != 9) {
                        if (r->f1 < r->m4026da()->f0) r->f1++;
                    }
                }
            }
        }
    }
}

// ---- 0x41915E ----
struct T41915E {
    unsigned char f0;
    unsigned char f1;
    unsigned char f2;
    char pad3[3];
    int m40153c();
    int m40327e(int);
};
struct R41915E { unsigned short f0; char pad2[2]; };
struct G41915E {
    void m403080(unsigned char, unsigned char);
    unsigned int m402130(unsigned char, unsigned char);
};
extern "C" G41915E* g4d34e4_41915e;
struct S41915E {
    char pad0[0x20];
    R41915E f20[1];
    T41915E* m4029be(int);
    unsigned short m402248();
    unsigned short f(unsigned char a0, unsigned char a1, unsigned char a2);
};
unsigned short S41915E::f(unsigned char a0, unsigned char a1, unsigned char a2) {
    unsigned int p;
    unsigned short q;
    unsigned int r;
    unsigned short s;
    unsigned short t;
    T41915E* u;
    unsigned short v;
    u = m4029be(0);
    v = m402248();
    q = f20[a0].f0;
    t = 0xffff;
    r = 0xffffffff;
    g4d34e4_41915e->m403080(a1, a2);
    for (s = 0; q > 0; s++, u = (T41915E*)((char*)u + 6)) {
        if (!u->m40153c()) continue;
        if (u->f0 != a0) continue;
        q--;
        if (u->m40327e(1)) continue;
        p = g4d34e4_41915e->m402130(u->f1, u->f2);
        if (p < r) {
            r = p;
            t = s;
        }
    }
    return t;
}

// ---- 0x4519D9 ----
struct U4519D9 {
    int m402298();
    unsigned short m40111d(void*);
    int m495631();
    int m4033b4();
};
struct S4519D9 {
    char pad0[0x24];
    int* f24;
    char pad28[4];
    void** f2c;
    int f30;
    char pad34[0x60];
    unsigned short f94;
    U4519D9* m4033a5(unsigned short);
    int m402117(int);
    int f(unsigned short a0);
};
extern "C" int __stdcall ext48b582_4519d9(int, int, int, int, int);
extern "C" int __stdcall ext48b57c_4519d9(int, int);
int S4519D9::f(unsigned short a0) {
    int p;
    int q;
    U4519D9* r;
    if (f30 == 0) return 0;
    if (f94 > 0xa) return 0;
    r = m4033a5(a0);
    if (r == 0) return 0;
    if (!r->m402298()) return 0;
    p = m402117(f24[r->m40111d(f2c[r->m40111d(&q)])]);
    if (p == 0) return 0;
    ext48b582_4519d9(p, r->m4033b4(), r->m495631(), 0, -1);
    ext48b57c_4519d9(q, p);
    return 1;
}

// ---- 0x40BFB7 ----
struct P40BFB7;
struct G40BFB7_CC {
    P40BFB7* m401023(unsigned short);
    void m402095(unsigned short, unsigned short);
};
extern "C" G40BFB7_CC* g4d34cc_40bfb7;
struct P40BFB7 {
    int m40139d();
    void m401523(int);
    void m4031c0(int, int);
    void m402199(int, int);
};
struct S40BFB7 {
    unsigned char f0;
    char pad1[7];
    unsigned short f8;
    unsigned short m402653(int);
    void m4024d2(int);
    void m401f8c();
    int f();
};
int S40BFB7::f() {
    int p;
    unsigned short q;
    P40BFB7* r;
    switch (f0) {
    case 0xd:
    case 0x12:
    case 0x1b:
        return 0;
    }
    p = 0;
    while ((q = m402653(1)) != 0xffff) {
        r = g4d34cc_40bfb7->m401023(q);
        if (r->m40139d()) {
            r->m401523(1);
            r->m4031c0(0, 0xfa);
            r->m402199(0xff, 0xff);
            g4d34cc_40bfb7->m402095(f8, q);
            if (f0 == 0x15) m401f8c();
            m4024d2(0);
            p = 1;
        } else break;
    }
    return p;
}

// ---- 0x47C2F5 ----
struct P47C2F5 { unsigned char f0; unsigned char m402b7b(); };
struct G47C2F5_CC { P47C2F5* m401023(unsigned short); };
extern "C" G47C2F5_CC* g4d34cc_47c2f5;
extern "C" unsigned char g5661e0_47c2f5;
struct T47C2F5 {
    char pad0[7];
    unsigned short f7;
    char pad9[2];
    unsigned short fb;
    int m401843(unsigned char);
    unsigned char m401028();
    int m401e15();
    int m4030c1();
};
struct S47C2F5 {
    static int f(T47C2F5* a0);
};
int S47C2F5::f(T47C2F5* a0) {
    if (a0->fb > 0) return 0;
    if (a0->m401843(g5661e0_47c2f5)) return 0;
    if (a0->m401028() == g5661e0_47c2f5) return 0;
    if (a0->m401e15()) return 0;
    if (a0->f7 != 0xffff && g4d34cc_47c2f5->m401023(a0->f7)->f0 == 9 &&
        g4d34cc_47c2f5->m401023(a0->f7)->m402b7b() == 8)
        return 0;
    return a0->m4030c1();
}

// ---- 0x4206C6 ----
struct T4206C6 {
    char pad0[2];
    unsigned char f2;
    int m402711();
    void m4013bb(unsigned char);
};
struct S4206C6 {
    unsigned short m402248();
    T4206C6* m402b58(int);
    void f(unsigned char a0, unsigned char a1, unsigned short a2, unsigned short a3);
};
void S4206C6::f(unsigned char a0, unsigned char a1, unsigned short a2, unsigned short a3) {
    unsigned short p;
    unsigned short q;
    T4206C6* r;
    unsigned short s;
    unsigned short t;
    q = m402248();
    r = m402b58(0);
    t = 0;
    for (s = 0; s <= q; s++, r = (T4206C6*)((char*)r + 0x73)) {
        if (!r->m402711()) continue;
        if (r->f2 == a0) {
            t++;
            if (t == a3) {
                for (p = 0; p < a2; p++) r->m4013bb(a1);
                return;
            }
        }
    }
}

// ---- 0x47C224 ----
struct P47C224 { unsigned char f0; unsigned char m402b7b(); };
struct G47C224_CC { P47C224* m401023(unsigned short); };
extern "C" G47C224_CC* g4d34cc_47c224;
extern "C" unsigned char g5661e0_47c224;
struct T47C224 {
    char pad0[7];
    unsigned short f7;
    char pad9[2];
    unsigned short fb;
    int m401843(unsigned char);
    unsigned char m401028();
    unsigned char m401b1d();
    int m4030c1();
};
struct S47C224 {
    static int f(T47C224* a0);
};
int S47C224::f(T47C224* a0) {
    unsigned char p;
    if (a0->m401843(g5661e0_47c224)) return 0;
    if (a0->m401028() == g5661e0_47c224) return 0;
    p = a0->m401b1d();
    if (p < 0x98) return 0;
    if (p >= 0x9c) return 0;
    if (a0->f7 != 0xffff && g4d34cc_47c224->m401023(a0->f7)->f0 == 9 &&
        g4d34cc_47c224->m401023(a0->f7)->m402b7b() == 8)
        return 0;
    return a0->m4030c1();
}

// ---- 0x416779 ----
struct Rect490614_41779 {
    int f0;
    int f4;
    int f8;
    int fc;
    void m48bc50();
    void m48bc6e(int, int, int, int);
};
struct P416779 {
    char pad0[2];
    unsigned char f2;
};
struct G416779_D0 { P416779* m402cb1(unsigned char, unsigned char); };
extern "C" G416779_D0* g4d34d0_416779;
struct E416779 {
    char pad[0x698];
    int m40282e(int, int);
};
extern "C" E416779 g4d3d30_416779[];
struct S416779 {
    unsigned char f(unsigned char a0, unsigned char a1, unsigned char a2);
};
unsigned char S416779::f(unsigned char a0, unsigned char a1, unsigned char a2) {
    Rect490614_41779 p;
    int q;
    int r;
    int s;
    int t;
    E416779* u;
    p.m48bc50();
    u = &g4d3d30_416779[a2];
    p.m48bc6e(a0 - 5, a1 - 5, 10, 10);
    q = 0;
    s = 0;
    for (t = p.f4; t < p.fc; t++) {
        for (r = p.f0; r < p.f8; r++) {
            if (u->m40282e(r - p.f0, t - p.f4)) {
                q += g4d34d0_416779->m402cb1(r, t)->f2;
                s++;
            }
        }
    }
    if (s == 0) return 0;
    return q / s;
}

// ---- 0x4818EC ----
struct R4818EC {
    char pad0[0x10];
    unsigned char f10;
    unsigned char f11;
};
struct G4818EC_562628 {
    R4818EC* m4024e1(unsigned char);
    int m402630(unsigned char, unsigned char);
};
extern "C" G4818EC_562628 g562628_4818ec;
struct H4818EC {
    unsigned char f0;
    unsigned char f1;
    void m4025f4(H4818EC*);
    void m403080(unsigned char, unsigned char);
    int m401424(unsigned char);
    void m401681(unsigned char);
};
extern "C" H4818EC* g4d34e4_4818ec;
struct T4818EC {
    unsigned char f0;
    unsigned char f1;
    char pad2[0xa];
    void m4025f4(H4818EC*);
    void m403080(unsigned char, unsigned char);
    int m401424(unsigned char);
    void m401681(unsigned char);
    unsigned int m402130(unsigned char, unsigned char);
};
struct Q4818EC {
    int f0;
    char pad4[0xc];
    unsigned char f10;
    unsigned char f11;
    char pad12[0x3fe - 0x12];
};
struct G4818EC_D0 { unsigned short m401983(unsigned char); };
extern "C" G4818EC_D0* g4d34b4_4818ec;
struct G4818EC_BC { unsigned short m4029e1(unsigned char); };
extern "C" G4818EC_BC* g4d34bc_4818ec;
struct S4818EC {
    unsigned char f0;
    unsigned char f();
};
unsigned char S4818EC::f() {
    unsigned char u;
    T4818EC r;
    unsigned short s;
    Q4818EC* t;
    unsigned int q;
    unsigned int p;
    r.m4025f4(g4d34e4_4818ec);
    q = 0xffffffff;
    u = 0xff;
    r.m403080(((G4818EC_562628*)&g562628_4818ec)->m4024e1(f0)->f10,
               ((G4818EC_562628*)&g562628_4818ec)->m4024e1(f0)->f11);
    t = (Q4818EC*)((G4818EC_562628*)&g562628_4818ec)->m4024e1(0);
    for (s = 0; s < 6; s++, t = (Q4818EC*)((char*)t + 0x3fe)) {
        if (t->f0 != 0) {
            if ((unsigned char)s != f0) {
                if (!((G4818EC_562628*)&g562628_4818ec)->m402630(f0, s)) {
                    if (((G4818EC_D0*)g4d34b4_4818ec)->m401983(s) > 0 ||
                        ((G4818EC_BC*)g4d34bc_4818ec)->m4029e1(s) > 0) {
                        p = r.m402130(t->f10, t->f11);
                        if (p < q) {
                            q = p;
                            u = s;
                        }
                    }
                }
            }
        }
    }
    return u;
}

// ---- 0x40BEFE ----
struct P40BEFE;
struct G40BEFE_CC { P40BEFE* m401023(unsigned short); };
extern "C" G40BEFE_CC* g4d34cc_40befe;
struct P40BEFE {
    char pad0[0x14];
    unsigned short f14;
    char pad16[0xe];
    unsigned short f24;
    int m40139d();
};
struct S40BEFE {
    char pad0[8];
    unsigned short f8;
    char padA[0x19];
    unsigned short f23;
    char pad25[1];
    unsigned short f(int a0);
};
unsigned short S40BEFE::f(int a0) {
    unsigned short p;
    P40BEFE* q;
    p = f23;
    if (p == 0xffff) return 0xffff;
    q = g4d34cc_40befe->m401023(p);
    while (1) {
        if (q->f14 == f8) {
            if (a0 != 0) {
                if (q->m40139d()) break;
            } else break;
        }
        p = q->f24;
        if (p == 0xffff) return 0xffff;
        q = g4d34cc_40befe->m401023(p);
    }
    return p;
}

// ---- 0x41CE9F ----
struct P41CE9F {
    unsigned char f0;
    unsigned char f1;
    char pad2[0x17];
    unsigned char f19[0x3c - 0x19];
    int m403143();
};
struct G41CE9F_D0 {
    unsigned short m402248();
    P41CE9F* m40337d(int);
};
extern "C" G41CE9F_D0* g4d34c8_41ce9f;
struct S41CE9F {
    int f(unsigned char a0, unsigned char a1, unsigned char a2);
};
int S41CE9F::f(unsigned char a0, unsigned char a1, unsigned char a2) {
    unsigned short r;
    unsigned short q;
    P41CE9F* p;
    r = g4d34c8_41ce9f->m402248();
    p = g4d34c8_41ce9f->m40337d(0);
    if (a1 < 0x10) return 0;
    for (q = 0; q <= r; q++, p = (P41CE9F*)((char*)p + 0x3c)) {
        if (!p->m403143()) continue;
        if (p->f0 != 0x15) continue;
        if (p->f1 != a0) continue;
        p->f19[a1] += a2;
        return 1;
    }
    return 0;
}

// ---- 0x4466D0 ----
struct R4466D0 {
    unsigned char m40340e();
};
struct G4466D0_E8 {
    int m4026fd(unsigned char, unsigned char, int, int, int, int);
};
extern "C" G4466D0_E8* g4d34e8_4466d0;
extern "C" unsigned char g4c03b0_4466d0[];
struct S4466D0 {
    char pad0[0x43];
    unsigned char f43;
    char pad44[0x29d - 0x44];
    R4466D0* arr29d[1];
    void f(unsigned char a0, unsigned char a1);
};
void S4466D0::f(unsigned char a0, unsigned char a1) {
    unsigned char p;
    unsigned char q;
    unsigned char r;
    switch (a0) {
    case 10:
        r = g4c03b0_4466d0[a1 * 8 + 7];
        p = g4c03b0_4466d0[a1 * 8 + 6];
        break;
    case 11:
        r = g4c03b0_4466d0[a1 * 8 + 0x37];
        p = g4c03b0_4466d0[a1 * 8 + 0x36];
        break;
    case 12:
        r = g4c03b0_4466d0[a1 * 8 + 0x67];
        p = g4c03b0_4466d0[a1 * 8 + 0x66];
        break;
    case 13:
        r = g4c03b0_4466d0[a1 * 8 + 0x97];
        p = g4c03b0_4466d0[a1 * 8 + 0x96];
        break;
    default:
        return;
    }
    if (arr29d[a1] == 0) return;
    q = arr29d[a1]->m40340e();
    g4d34e8_4466d0->m4026fd(f43, 0x1b, r, p, q, 0);
}

// ---- 0x4973BC ----
extern "C" __declspec(dllimport) unsigned int __stdcall mciSendCommandA(unsigned int, unsigned int, unsigned int, unsigned int);
struct Open4973BC {
    unsigned int dwCallback;
    unsigned int wDeviceID;
    void* lpstrDeviceType;
    char* lpstrElementName;
    void* lpstrAlias;
};
struct Play4973BC {
    unsigned int dwCallback;
    unsigned int dwFrom;
    unsigned int dwTo;
};
extern "C" char g4cd334_4973bc[];
struct S4973BC {
    unsigned int f0;
    char* f4;
    void* f8;
    unsigned int f0c;
    int m497870();
    int m497499();
    int f();
};
int S4973BC::f() {
    Open4973BC p;
    Play4973BC q;
    int r;
    if (!m497870()) return 0;
    if (f4 == 0) return 0;
    m497499();
    p.dwCallback = f0;
    p.lpstrDeviceType = (void*)0x20b;
    p.lpstrElementName = f4;
    p.lpstrAlias = g4cd334_4973bc;
    r = mciSendCommandA(0, 0x803, 0x3200, (unsigned int)&p);
    if (r != 0) {
        f0c = 0xfff;
        return 0;
    }
    f0c = p.wDeviceID;
    q.dwCallback = (unsigned short)f0;
    if (mciSendCommandA(f0c, 0x806, 1, (unsigned int)&q) != 0) {
        mciSendCommandA(f0c, 0x804, 0, 0);
        f0c = 0xfff;
        return 0;
    }
    return 1;
}

// ---- 0x468BF0 ----
struct P468BF0_441 { int m4015d7(); int m403071(); };
struct Q468BF0_46a { void m490798(int); };
struct S468BF0 {
    char pad0[0x441];
    P468BF0_441* f441;
    char pad445[0x25];
    Q468BF0_46a* f46a;
    void f();
};
extern "C" char g565129_468bf0[];
extern "C" char g5650f0_468bf0[];
extern "C" char g565125_468bf0[];
void S468BF0::f() {
    int p;
    unsigned short q;
    unsigned short r;
    p = 0;
    r = 0;
    f46a->m490798(0);
    if (!f441->m4015d7()) return;
    for (q = 0; q < 6; q++) {
        if (*(int*)(g565129_468bf0 + q * 0x42) != 0) {
            if (*(int*)(g5650f0_468bf0 + q * 0x42) != 0) {
                r++;
                if (*(int*)(g5650f0_468bf0 + q * 0x42 + 4) != 0) {
                    if (*(int*)(g565125_468bf0 + q * 0x42) == f441->m403071()) {
                        p = 1;
                    }
                }
            }
        }
    }
    f46a->m490798(r > 1 && p != 0);
}

// ---- 0x4515C5 ----
extern "C" void* ext48bbcd_4515c5(int);
extern "C" void fn401c5d();
extern "C" void fn4034b3();
struct S4515C5 {
    char pad0[0x20];
    unsigned short f20;
    unsigned short f22;
    int* f24;
    unsigned short* f28;
    int* f2c;
    void m401258();
    void m40349f(int, int, void*, void*);
    void f(unsigned short a0, unsigned short a1);
};
void S4515C5::f(unsigned short a0, unsigned short a1) {
    unsigned short p;
    m401258();
    f20 = a0;
    f22 = a1;
    m40349f(f20, 0x1a, (void*)fn401c5d, (void*)fn4034b3);
    f24 = (int*)ext48bbcd_4515c5(f22 * 4);
    for (p = 0; p < f22; p++) f24[p] = 0;
    f28 = (unsigned short*)ext48bbcd_4515c5(f22 * 2);
    for (p = 0; p < f22; p++) f28[p] = 0xffff;
    f2c = (int*)ext48bbcd_4515c5(f22 * 4);
    for (p = 0; p < f22; p++) f2c[p] = 0;
}

// ---- 0x41971D ----
struct Rect41971D {
    int f0;
    int f4;
    int f8;
    int fc;
    void m48bc50();
    void m48bc6e(int, int, int, int);
};
struct P41971D {
    void m402612();
    void m40312a(int);
    void m402e2d();
};
struct G41971D_D0 {
    P41971D* m402cb1(unsigned char, unsigned char, unsigned char, int);
    P41971D* m402cb1(unsigned char, unsigned char, unsigned char);
};
extern "C" G41971D_D0* g4d34d0_41971d;
struct E41971D {
    char pad0[0x590];
    signed char f590;
    signed char f591;
    char pad592[0x698 - 0x592];
    int m40282e(int, int);
};
extern "C" E41971D g4d3d30_41971d[];
struct G41971D_562628 {
    unsigned char m401b2c();
};
extern "C" G41971D_562628 g562628_41971d;
struct S41971D {
    int f(unsigned char a0, unsigned char a1, unsigned char a2, unsigned char a3, int a4);
};
int S41971D::f(unsigned char a0, unsigned char a1, unsigned char a2, unsigned char a3, int a4) {
    Rect41971D p;
    E41971D* q;
    P41971D* r;
    int s;
    int t;
    p.m48bc50();
    q = &g4d3d30_41971d[a2];
    p.m48bc6e(a0 - 5 - q->f590, a1 - 5 - q->f591, 10, 10);
    for (t = p.f4; t < p.fc; t++) {
        for (s = p.f0; s < p.f8; s++) {
            if (q->m40282e(s - p.f0, t - p.f4)) {
                if (a4 != 0) {
                    r = g4d34d0_41971d->m402cb1((unsigned char)s, (unsigned char)t, a3, 2);
                    r->m402612();
                    if (a3 == g562628_41971d.m401b2c()) r->m40312a(0xff);
                } else {
                    g4d34d0_41971d->m402cb1((unsigned char)s, (unsigned char)t, a3)->m402e2d();
                }
            }
        }
    }
    return 1;
}

// ---- 0x40EDC0 ----
struct P40EDC0 {
    int m401ea6();
};
struct G40EDC0_D0 {
    P40EDC0* m402cb1(unsigned char, unsigned char);
};
extern "C" G40EDC0_D0* g4d34d0_40edc0;
struct S40EDC0 {
    char pad0[0x590];
    signed char f590;
    signed char f591;
    int m40282e(unsigned short, unsigned short);
    int f(unsigned char* a0, unsigned char* a1, unsigned short a2);
};
int S40EDC0::f(unsigned char* a0, unsigned char* a1, unsigned short a2) {
    P40EDC0* p;
    unsigned short q;
    unsigned short r;
    unsigned char s;
    unsigned char t;
    unsigned short u;
    r = 0;
    for (u = 0; u < 10; u++) {
        for (q = 0; q < 10; q++) {
            if (m40282e(q, u)) {
                if (r == a2) {
                    s = *a0 + q - 5 - f590;
                    t = *a1 + u - 5 - f591;
                    p = g4d34d0_40edc0->m402cb1(s, t);
                    if (!p->m401ea6()) return 0;
                    *a0 = s;
                    *a1 = t;
                    return 1;
                }
                r++;
            }
        }
    }
    return 0;
}

// ---- 0x492614 ----
extern "C" void h492e18_492614();
extern "C" void h492f2b0_492614();
extern "C" void h492e75_492614();
extern "C" void h492e38_492614();
extern "C" void h492f2b1_492614();
extern "C" void h492eac_492614();
struct S492614 {
    void f(int a0);
};
__declspec(naked) void S492614::f(int a0) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0xc
        mov dword ptr [ebp-8], ecx
        mov eax, dword ptr [ebp-8]
        cmp dword ptr [eax+0x28], 0
        je Lafterv_492614
        mov ecx, dword ptr [ebp+8]
        push ecx
        mov edx, dword ptr [ebp-8]
        mov eax, dword ptr [edx]
        mov ecx, dword ptr [ebp-8]
        call dword ptr [eax+0xc]
        mov ecx, dword ptr [ebp-8]
        mov dword ptr [ecx+0x28], 0
    Lafterv_492614:
        mov ecx, dword ptr [ebp-8]
        add ecx, 0x18
        call h492e18_492614
        and eax, 0xff
        test eax, eax
        je Lafter1_492614
    Lloop1_492614:
        mov ecx, dword ptr [ebp-8]
        add ecx, 0x18
        call h492f2b0_492614
        mov dword ptr [ebp-4], eax
        mov edx, 0x20
        mov eax, dword ptr [ebp-4]
        xor ecx, ecx
        mov cx, word ptr [eax+0x15]
        and ecx, edx
        test ecx, ecx
        je Lnext1_492614
        mov edx, dword ptr [ebp+8]
        push edx
        mov eax, dword ptr [ebp-4]
        mov edx, dword ptr [eax]
        mov ecx, dword ptr [ebp-4]
        call dword ptr [edx+4]
        mov eax, 0x80
        mov ecx, dword ptr [ebp-4]
        xor edx, edx
        mov dx, word ptr [ecx+0x15]
        and edx, eax
        test edx, edx
        je Lelse1_492614
        mov eax, 0x80
        not eax
        mov ecx, dword ptr [ebp-4]
        xor edx, edx
        mov dx, word ptr [ecx+0x15]
        and edx, eax
        mov eax, dword ptr [ebp-4]
        mov word ptr [eax+0x15], dx
        jmp Lnext1_492614
    Lelse1_492614:
        mov ecx, 0x20
        not ecx
        mov edx, dword ptr [ebp-4]
        xor eax, eax
        mov ax, word ptr [edx+0x15]
        and eax, ecx
        mov ecx, dword ptr [ebp-4]
        mov word ptr [ecx+0x15], ax
    Lnext1_492614:
        mov ecx, dword ptr [ebp-8]
        add ecx, 0x18
        call h492e75_492614
        and eax, 0xff
        test eax, eax
        jne Lloop1_492614
    Lafter1_492614:
        mov ecx, dword ptr [ebp-8]
        add ecx, 0xc
        call h492e38_492614
        and eax, 0xff
        test eax, eax
        je Lend_492614
    Lloop2_492614:
        mov edx, dword ptr [ebp+8]
        push edx
        mov ecx, dword ptr [ebp-8]
        add ecx, 0xc
        call h492f2b1_492614
        mov dword ptr [ebp-0xc], eax
        mov eax, dword ptr [ebp-0xc]
        mov edx, dword ptr [eax]
        mov ecx, dword ptr [ebp-0xc]
        call dword ptr [edx+4]
        mov ecx, dword ptr [ebp-8]
        add ecx, 0xc
        call h492eac_492614
        and eax, 0xff
        test eax, eax
        jne Lloop2_492614
    Lend_492614:
        mov esp, ebp
        pop ebp
        ret 4
    }
}


struct S4779E5 {
    int m4019ab(int);
    int m4021d0(unsigned short);
    int m4927aa(unsigned short, unsigned short, int);
    char pad[0x4f];
    unsigned short f4f;
    int f(unsigned short a0, unsigned short a1, int a2);
};

extern "C" unsigned char g4b7058_4779e5[];
extern "C" int ext401f3c_4779e5(unsigned char, int);

int S4779E5::f(unsigned short a0, unsigned short a1, int a2)
{
    switch (a1) {
    case 9:
        if (a0 >= 0xc350 && a0 < 0xc380) {
            m4019ab(ext401f3c_4779e5(g4b7058_4779e5[a0], a2));
        } else {
            switch (a0) {
            case 0xc3b5:
            case 0xc3b7:
            case 0xc3b8:
            case 0xc3b9:
            case 0xc3ba:
            case 0xc3bb:
            case 0xc3bc:
            case 0xc3bd:
                m4021d0(a0);
                break;
            case 0xc3b4:
            case 0xc3b6:
                a0 = f4f;
            default:
                return m4927aa(a0, a1, a2);
            }
        }
        break;
    default:
        return m4927aa(a0, a1, a2);
    }
    return 1;
}

#pragma pack(1)
struct V4884FB {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34(int, int);
};

struct S4884FB {
    void m402c43(int);
    void m402009(int);
    char pad[0x3f0];
    int f3f0;
    int f3f4;
    char pad2[0xbd0 - 0x3f8];
    int fbd0;
    int f(int a0, int a1);
};
#pragma pack()

extern "C" V4884FB* g5662bc_4884fb;
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned int);

int S4884FB::f(int a0, int a1)
{
    int p;
    int q;
    p = 7;
    m402c43(0);
    if (f3f0 == 4) {
        p = 2;
    } else {
        fbd0 = 8;
    }
    m402009(0);
    q = 0xea60;
    g5662bc_4884fb->v34(a0, a1);
    while (p == 7 && q > 0) {
        Sleep(200);
        q -= 200;
        m402c43(0);
        switch (fbd0) {
        case 0:
            p = 0;
            break;
        case 1:
            p = f3f4;
            break;
        case 2:
            p = 2;
            break;
        }
        m402009(0);
    }
    m402c43(0);
    fbd0 = 7;
    m402009(0);
    return p;
}

#pragma pack(1)
struct P4658E6 {
    void m4913c4();
    void m491361();
    void m491320();
};

struct Q4658E6 {
    Q4658E6* m402c70(int, int, int, int);
    void m48c021();
};

struct G4658E6_566288 {
    P4658E6* m401ad2(int);
};

struct S4658E6 {
    char pad[0x373];
    int f373;
    char pad2[0x37c - 0x377];
    unsigned int f37c;
    char pad3[0x384 - 0x380];
    int f384;
    char pad4[0x3b8 - 0x388];
    Q4658E6* f3b8;
    char pad5[0x4fa - 0x3bc];
    int f4fa;
    int f4fe;
    void m48f872(int);
    void f(int a0);
};
#pragma pack()

extern "C" G4658E6_566288* g566288_4658e6;

void S4658E6::f(int a0)
{
    g566288_4658e6->m401ad2(a0)->m4913c4();
    if (f384 != 0) {
        switch (f373) {
        case 13:
        case 14:
            break;
        case 9:
        case 10:
            f3b8->m402c70(6, a0, 0, 0)->m48c021();
            break;
        case 11:
            if (f37c >= 0x64) {
                f3b8->m402c70(0x13, a0, 0, 0)->m48c021();
            } else {
                f3b8->m402c70(0xb, a0, 0, 0)->m48c021();
                f3b8->m402c70(0xe, a0, f4fa, f4fe)->m48c021();
            }
            break;
        default:
            f3b8->m402c70(1, a0, 0, 0)->m48c021();
            break;
        }
        f384 = 0;
    }
    m48f872(a0);
    g566288_4658e6->m401ad2(a0)->m491361();
    g566288_4658e6->m401ad2(a0)->m491320();
}

// ---- 0x4943F8 ----
extern "C" void h4906b1_4943f8();
extern "C" void h499385_4943f8();
extern "C" void h48c0ff_4943f8();
extern "C" void h48c845_4943f8();
struct S4943F8 {
    void f(int a0);
};
__declspec(naked) void S4943F8::f(int a0) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0x38
        mov dword ptr [ebp-0x34], ecx
        lea eax, [ebp-0x10]
        push eax
        mov ecx, dword ptr [ebp-0x34]
        call h4906b1_4943f8
        mov ecx, dword ptr [ebp-0x34]
        xor edx, edx
        mov dl, byte ptr [ecx+0x28]
        and edx, 0x80
        test edx, edx
        jne L494451_4943f8
        mov eax, dword ptr [ebp-0x34]
        mov cl, byte ptr [eax+4]
        mov byte ptr [ebp-0x11], cl
        mov edx, dword ptr [ebp-0x18]
        mov dword ptr [ebp-0x38], edx
        mov eax, dword ptr [ebp-0x34]
        mov ecx, dword ptr [eax+0x1c]
        mov dword ptr [ebp-0x38], ecx
        mov dl, byte ptr [ebp-0x11]
        push edx
        mov eax, dword ptr [ebp-0x34]
        add eax, 5
        push eax
        mov ecx, dword ptr [ebp+8]
        push ecx
        mov edx, dword ptr [ebp-0x38]
        mov eax, dword ptr [edx]
        mov ecx, dword ptr [ebp-0x38]
        call dword ptr [eax+8]
    L494451_4943f8:
        mov ecx, 4
        mov edx, dword ptr [ebp-0x34]
        xor eax, eax
        mov ax, word ptr [edx+0x15]
        and eax, ecx
        test eax, eax
        jne L494559_4943f8
        mov ecx, dword ptr [ebp-0x34]
        cmp dword ptr [ecx+0x20], 0
        je L494559_4943f8
        mov edx, dword ptr [ebp-0x34]
        xor eax, eax
        mov al, byte ptr [edx+0x28]
        and eax, 0x1f
        cmp eax, 1
        jne L4944d9_4943f8
        mov ecx, dword ptr [ebp-4]
        sub ecx, dword ptr [ebp-0xc]
        push ecx
        call h499385_4943f8
        add esp, 4
        shr eax, 1
        add eax, dword ptr [ebp-0xc]
        mov dword ptr [ebp-0x1c], eax
        mov edx, dword ptr [ebp-8]
        sub edx, dword ptr [ebp-0x10]
        push edx
        call h499385_4943f8
        add esp, 4
        shr eax, 1
        mov ecx, dword ptr [ebp-0x10]
        add ecx, eax
        mov dword ptr [ebp-0x20], ecx
        mov edx, dword ptr [ebp-0x34]
        mov eax, dword ptr [edx+0x24]
        push eax
        mov ecx, dword ptr [ebp-0x1c]
        push ecx
        mov edx, dword ptr [ebp-0x20]
        push edx
        mov eax, dword ptr [ebp+8]
        push eax
        mov ecx, dword ptr [ebp-0x34]
        mov ecx, dword ptr [ecx+0x20]
        call h48c0ff_4943f8
        jmp L494559_4943f8
    L4944d9_4943f8:
        mov edx, dword ptr [ebp-0x34]
        xor eax, eax
        mov al, byte ptr [edx+0x28]
        and eax, 0x1f
        cmp eax, 2
        jne L494535_4943f8
        mov ecx, dword ptr [ebp-8]
        sub ecx, dword ptr [ebp-0x10]
        push ecx
        call h499385_4943f8
        add esp, 4
        mov dword ptr [ebp-0x24], eax
        mov edx, dword ptr [ebp-0xc]
        mov dword ptr [ebp-0x28], edx
        mov eax, dword ptr [ebp-0x10]
        mov dword ptr [ebp-0x2c], eax
        mov ecx, dword ptr [ebp-4]
        sub ecx, dword ptr [ebp-0xc]
        push ecx
        call h499385_4943f8
        add esp, 4
        push eax
        mov dx, word ptr [ebp-0x24]
        push edx
        mov eax, dword ptr [ebp-0x28]
        push eax
        mov ecx, dword ptr [ebp-0x2c]
        push ecx
        mov edx, dword ptr [ebp+8]
        push edx
        mov eax, dword ptr [ebp-0x34]
        mov ecx, dword ptr [eax+0x20]
        call h48c845_4943f8
        jmp L494559_4943f8
    L494535_4943f8:
        mov ecx, dword ptr [ebp-0xc]
        mov dword ptr [ebp-0x30], ecx
        mov edx, dword ptr [ebp-0x34]
        mov eax, dword ptr [edx+0x24]
        push eax
        mov ecx, dword ptr [ebp-0x30]
        push ecx
        mov edx, dword ptr [ebp-0x10]
        push edx
        mov eax, dword ptr [ebp+8]
        push eax
        mov ecx, dword ptr [ebp-0x34]
        mov ecx, dword ptr [ecx+0x20]
        call h48c0ff_4943f8
    L494559_4943f8:
        mov esp, ebp
        pop ebp
        ret 4
    }
}

// ---- 0x4237A4 ----
struct P4237A4 {
    unsigned char m4022cf();
    unsigned char m402446();
    void m40124e();
    char pad[0xa];
    unsigned short arr[0x50];
};

struct G4237A4_4D34B4 {
    P4237A4* m401816(unsigned short);
    void m40141f(unsigned short*);
};

struct G4237A4_562628 {
    void m4015e1(unsigned short);
};

struct S4237A4 {
    unsigned char f0;
    unsigned char f1;
    int m402dab(unsigned short);
    void m40124e();
    int f(unsigned short a0);
};

extern "C" G4237A4_4D34B4* g4d34b4_4237a4;
static G4237A4_562628 g562628_4237a4;

int S4237A4::f(unsigned short a0)
{
    P4237A4* r;
    int q;
    unsigned short p;
    r = g4d34b4_4237a4->m401816(a0);
    if (f1 != r->m4022cf()) return 0;
    if (f0 != r->m402446()) return 0;
    q = 1;
    for (p = 0; p < 0x50; p++) {
        if (r->arr[p] == 0xffff) break;
        if (!m402dab(r->arr[p])) q = 0;
    }
    if (q != 0) {
        g562628_4237a4.m4015e1(a0);
        g4d34b4_4237a4->m40141f(&a0);
    } else {
        r->m40124e();
    }
    m40124e();
    return 1;
}

// ---- 0x493B37 ----
struct P493B37 {
    unsigned short f0;
};

struct S493B37 {
    unsigned short f0;
    char pad2[2];
    unsigned short f4;
    char pad6[2];
    P493B37* table[256];
    unsigned short f(unsigned short a0, char* a1);
};

unsigned short S493B37::f(unsigned short a0, char* a1)
{
    unsigned short p;
    char* q;
    unsigned short r;
    r = 0;
    p = 0;
    q = a1;
    while (*q != 0) {
        switch (*q) {
        case ' ':
            p += f0;
            break;
        case '|':
            r++;
            return r;
        case '~':
            break;
        default:
            if (table[(unsigned char)*q] != 0) {
                unsigned short s;
                s = table[(unsigned char)*q]->f0;
                p += s;
            }
            p += f4;
            break;
        }
        if (p > a0) return r;
        q++;
        r++;
    }
    return 0xffff;
}

// ---- 0x42E520 ----
struct P42E520 {
    unsigned char f0;
    char pad1[0x23];
    unsigned short f24;
    char pad2[0x2f - 0x26];
    unsigned short f2f;
    int m403210();
    unsigned char m4021da();
    unsigned char m402b7b();
    void m4024f5();
};

struct G42E520_4D34B8 {
    void m402e87(unsigned short*);
};

struct S42E520 {
    unsigned short m402248();
    P42E520* m401023(int);
    void f(unsigned short a0);
};

extern "C" G42E520_4D34B8* g4d34b8_42e520;

void S42E520::f(unsigned short a0)
{
    P42E520* r;
    unsigned short q;
    unsigned short p;
    r = m401023(0);
    q = m402248();
    for (p = 0; p <= q; p++, r = (P42E520*)((char*)r + 0x3a)) {
        if (!r->m403210()) continue;
        if (r->f0 != 9) continue;
        if (r->m4021da() != 5) continue;
        if (r->f2f != a0) continue;
        r->f2f = 0xffff;
        if (r->m402b7b() == 1) {
            if (r->f24 != 0xffff) {
                g4d34b8_42e520->m402e87(&r->f24);
            }
        }
        r->m4024f5();
    }
}

// ---- 0x467939 ----
#pragma pack(1)
struct A467939 {
    char pad[4];
    unsigned short f4;
    int f6;
};

struct B467939 {
    int f0;
    int f4;
    unsigned short m402699();
    unsigned short m401c4e();
};

struct L467939 {
    unsigned short f0;
    unsigned short f2;
    unsigned short f4;
    int f6;
};

struct Q467939 {
    Q467939* m402c70(int, L467939*, int, int);
    void m48c021();
};

struct S467939 {
    char pad[0x373];
    int f373;
    char pad2[0x37c - 0x377];
    unsigned int f37c;
    char pad3[0x3b8 - 0x380];
    Q467939* f3b8;
    char pad4[0x4fa - 0x3bc];
    int f4fa;
    int f4fe;
    void f(A467939* a0, B467939* a1);
};
#pragma pack()

void S467939::f(A467939* a0, B467939* a1)
{
    L467939 p;
    p.f0 = a1->m402699();
    p.f2 = a1->m401c4e();
    p.f4 = a0->f4;
    p.f6 = a0->f6 + a1->f0 + a1->f4 * a0->f4;
    switch (f373) {
    case 13:
    case 14:
        break;
    case 9:
    case 10:
        f3b8->m402c70(6, &p, -a1->f0, -a1->f4)->m48c021();
        break;
    case 11:
        if (f37c >= 0x64) {
            f3b8->m402c70(0x13, &p, -a1->f0, -a1->f4)->m48c021();
        } else {
            f3b8->m402c70(0xb, &p, -a1->f0, -a1->f4)->m48c021();
            f3b8->m402c70(0xe, &p, f4fa - a1->f0, f4fe - a1->f4)->m48c021();
        }
        break;
    default:
        f3b8->m402c70(1, &p, -a1->f0, -a1->f4)->m48c021();
        break;
    }
}

// ---- 0x421CDD ----
struct H421CDD {
    unsigned char f0;
    unsigned char f1;
};

struct T421CDD {
    unsigned char f0;
    unsigned char f1;
    char pad2[0xa];
    void m4025f4(H421CDD*);
    void m403080(unsigned char, unsigned char);
    int m401424(unsigned char);
};

struct P421CDD {
    int m401ea6();
};

struct G421CDD_D0 {
    P421CDD* m402cb1(unsigned char, unsigned char);
};

struct S421CDD {
    int f(unsigned char* a0, unsigned char* a1);
};

extern "C" H421CDD* g4d34e4_421cdd;
extern "C" G421CDD_D0* g4d34d0_421cdd;

int S421CDD::f(unsigned char* a0, unsigned char* a1)
{
    T421CDD t;
    unsigned short p;
    unsigned short q;
    unsigned short u;
    t.m4025f4(g4d34e4_421cdd);
    t.m403080(*a0, *a1);
    for (q = 2; q < 0xc; q += 2) {
        t.m401424(5);
        for (p = 0; p < 8; p += 2) {
            for (u = 0; u < q; u++) {
                if (t.m401424(p)) {
                    if (g4d34d0_421cdd->m402cb1(t.f0, t.f1)->m401ea6()) {
                        *a0 = t.f0;
                        *a1 = t.f1;
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

// ---- 0x47ABFB ----
struct H47ABFB_1 { int m402d15(void*); };
struct H47ABFB_2 { int m4016e5(void*); };
struct H47ABFB_3 { int m4010b4(void*); };
struct H47ABFB_4 { int m40331e(void*); };

struct A47ABFB {
    int m48b7c1(void*, int);
};

struct S47ABFB {
    char pad[0x37];
    H47ABFB_1* f37;
    H47ABFB_2* f3b;
    H47ABFB_3* f3f;
    H47ABFB_4* f43;
    int f(A47ABFB* a0);
};

int S47ABFB::f(A47ABFB* a0)
{
    if (!f37->m402d15(a0) || !f3b->m4016e5(a0) || !f3f->m4010b4(a0) || !f43->m40331e(a0))
        return 0;
    return a0->m48b7c1(this, 1)
        && a0->m48b7c1((char*)this + 1, 0x27)
        && a0->m48b7c1((char*)this + 0x28, 1)
        && a0->m48b7c1((char*)this + 0x29, 4)
        && a0->m48b7c1((char*)this + 0x2d, 2)
        && a0->m48b7c1((char*)this + 0x2f, 2)
        && a0->m48b7c1((char*)this + 0x31, 2);
}

// ---- 0x489C57 ----
struct E489C57 {
    char pad64[0x64];
    int f64;
    int f68;
    int f6c;
    int f70;
    int f74;
    unsigned char f78;
};

struct S489C57 {
    void m402c43(int);
    void m402009(int);
    void f(void* a0, int a1, int a2, int a3, int a4, int a5);
};

extern "C" int ext4a6740_489c57(E489C57*, void*);
extern "C" void ext499c40_489c57(E489C57*, void*, int);

void S489C57::f(void* a0, int a1, int a2, int a3, int a4, int a5)
{
    E489C57* q;
    int p;
    m402c43(2);
    q = (E489C57*)((char*)this + 0x15e61);
    for (p = 0; p < 0x32; p++, q++) {
        if (q->f78 != 0) {
            if (ext4a6740_489c57(q, a0) == 0) break;
        }
    }
    if (p == 0x32) {
        q = (E489C57*)((char*)this + 0x15e61);
        for (p = 0; p < 0x32; p++, q++) {
            if (q->f78 == 0) {
                q->f78 = 1;
                ext499c40_489c57(q, a0, 0x64);
                q->f70 = a4;
                q->f68 = a2;
                q->f6c = a3;
                q->f74 = a5;
                q->f64 = a1;
                break;
            }
        }
    }
    m402009(2);
}

// ---- 0x4296C1 ----
struct U4296C1 {
    unsigned char f0;
    char pad1[4];
    unsigned char f5;
    char pad6;
    unsigned char f7;
};

struct P4296C1 {
    int m401feb(unsigned char);
    void m4011f4(unsigned char);
};

struct B4296C1 {
    unsigned char f0;
    char pad1[0x21];
    unsigned short f22;
    unsigned short f24;
    unsigned short f26;
    char pad28[5];
    unsigned char f2d;
    unsigned short f2e;
    int m40139d();
};

struct G4296C1_B0 {
    unsigned short m4025bd(unsigned short);
    U4296C1* m401ee7(unsigned short);
};

struct G4296C1_C8 {
    P4296C1* m40337d(unsigned short);
};

struct S4296C1 {
    int m402eff(unsigned short, unsigned short);
    void m401da7(unsigned char, unsigned short);
    void m4025ae(unsigned short, unsigned short, unsigned short);
    void f(unsigned short a0, B4296C1* a1);
};

extern "C" G4296C1_B0* g4d34b0_4296c1;
extern "C" G4296C1_C8* g4d34c8_4296c1;

void S4296C1::f(unsigned short a0, B4296C1* a1)
{
    unsigned short s;
    unsigned short r;
    unsigned short t;
    P4296C1* p;
    unsigned char q;
    U4296C1* u;
    if (a1->f26 > 0) {
        a1->f26--;
        return;
    }
    s = a1->f22;
    r = a1->f24;
    if (m402eff(a0, a1->f24) == 0) {
        a1->f26 = 5;
        return;
    }
    if (a1->f0 == 0 && a1->f2e == 0xffff && !a1->m40139d()) {
        t = g4d34b0_4296c1->m4025bd(r);
        if (t != 0xffff) {
            u = g4d34b0_4296c1->m401ee7(t);
            if (u->f0 == 2) {
                m401da7(u->f5, t);
            }
            a1->f2e = t;
            u->f0 = 0;
            p = g4d34c8_4296c1->m40337d(r);
            q = u->f7;
            if (p->m401feb(q)) {
                p->m4011f4(q);
                a1->f2d = q;
            }
        }
    }
    m4025ae(r, a0, s);
}

// ---- 0x485955 ----
struct E485955 {
    int f0;
    int f4;
    char pad18[0x18];
};

struct T485955 {
    void m48d2fa(Rect490614*, int);
};

struct G485955_97C {
    virtual void v0(void*);
    void m402982(void*);
};

struct G485955_C {
    void m4016fe(void*);
    int m402dfb(void*);
    int m40232e(int);
    int m4031ed();
    int m4028b5();
};

struct G485955_B4 {
    int m401082(void*, int);
};

struct G485955_B8 {
    void m403099(void*, int);
};

struct G485955_E4 {
    int m402879(int);
};

struct G485955_614 {
    unsigned short m4938d4(char*, int, int);
    void m4932da(void*, int, int, char*);
};

struct S485955 {
    static void f(T485955* a0);
};

extern "C" unsigned char g562648_485955;
extern "C" unsigned char g562649_485955;
extern "C" G485955_97C* g56497c_485955;
extern "C" G485955_C* g548fbc_485955;
extern "C" G485955_B4* g548fb4_485955;
extern "C" G485955_B8* g548fb8_485955;
extern "C" G485955_E4* g5625e4_485955;
extern "C" G485955_614* g562614_485955;
extern "C" E485955 g4c13d0_485955[];
extern "C" unsigned char g4c38a4_485955;
extern "C" char* __cdecl ext40145b_485955(int);

void S485955::f(T485955* a0)
{
    Rect490614 p;
    int q;
    q = 0;
    p.m48bc50();
    if (g562649_485955) {
        g548fbc_485955->m4016fe(a0);
        g562649_485955 = 0;
        q = 1;
    }
    if (g562648_485955) {
        g56497c_485955->v0(a0);
        q = 1;
    }
    if (g548fb4_485955->m401082(a0, g548fbc_485955->m40232e(g548fbc_485955->m402dfb(&g562648_485955)))) {
        g548fb8_485955->m403099(a0, g548fbc_485955->m40232e(g548fbc_485955->m402dfb(0)));
        g56497c_485955->m402982(a0);
        q = 1;
    }
    if (q != 0) {
        p.m48bc6e(0, 0, g4c13d0_485955[g4c38a4_485955].f0, g4c13d0_485955[g4c38a4_485955].f4);
        a0->m48d2fa(&p, g5625e4_485955->m402879(0));
    }
    g562614_485955->m4932da(a0,
        (g4c13d0_485955[g4c38a4_485955].f0 - g562614_485955->m4938d4(ext40145b_485955(0x134), 0, 0)) / 2,
        g4c13d0_485955[g4c38a4_485955].f4 / 2 - 6,
        ext40145b_485955(0x134));
}

// ---- 0x49659C ----
struct I49659C {
    virtual long __stdcall v0() = 0;
    virtual long __stdcall v1() = 0;
    virtual long __stdcall v2() = 0;
    virtual long __stdcall v3() = 0;
    virtual long __stdcall v4() = 0;
    virtual long __stdcall v5() = 0;
    virtual long __stdcall v6() = 0;
    virtual long __stdcall v7() = 0;
    virtual long __stdcall v8() = 0;
    virtual long __stdcall v9() = 0;
    virtual long __stdcall v10() = 0;
    virtual long __stdcall v11() = 0;
    virtual long __stdcall v12() = 0;
    virtual long __stdcall v13() = 0;
    virtual long __stdcall v14() = 0;
    virtual long __stdcall v15() = 0;
    virtual long __stdcall v16() = 0;
    virtual long __stdcall v17() = 0;
    virtual long __stdcall v18() = 0;
    virtual long __stdcall v19() = 0;
    virtual long __stdcall v20() = 0;
    virtual long __stdcall v21(void*, void*, int*) = 0;
};

struct R49659C {
    char pad8[8];
    char* f8;
};

struct S49659C {
    void* f0;
    I49659C* f4;
    char pad8[0x30];
    long f38;
    void m495d74();
    int f(void* a0, char** out);
};

extern "C" void* ext48bbcd_49659c(int);
extern "C" void ext48bbdf_49659c(void*);
extern "C" int ext499a80_49659c(const char*);
extern "C" void ext499b50_49659c(char*, const char*);

int S49659C::f(void* a0, char** out)
{
    int p;
    void* q;
    R49659C* r;
    q = 0;
    p = 0;
    do {
        f38 = f4->v21(a0, q, &p);
        if (f38 == 0x8877001e) {
            if (q != 0) ext48bbdf_49659c(q);
            q = ext48bbcd_49659c(p);
            if (q == 0) {
                f38 = 0x8007000e;
                break;
            }
        }
    } while (f38 == 0x8877001e);
    if (f38 != 0) {
        m495d74();
        if (q != 0) ext48bbdf_49659c(q);
        return 0;
    }
    if (q == 0) return 0;
    r = (R49659C*)q;
    *out = (char*)ext48bbcd_49659c(ext499a80_49659c(r->f8) + 1);
    if (*out != 0) {
        ext499b50_49659c(*out, r->f8);
    }
    ext48bbdf_49659c(q);
    return *out != 0;
}

// ---- 0x47E5A3 ----
struct Q47E5A3 {
    char pad66a[0x66a];
    unsigned char arr6a[4];
};

struct E47E5A3 {
    unsigned char f0;
    char pad12[0x11];
    unsigned char arr12[4];
    char pad29[0x13];
    unsigned char arr29[4];
    int m403143();
    int m402658();
    Q47E5A3* m402c1b();
};

struct G47E5A3_C8 {
    E47E5A3* m40337d(unsigned short);
};

struct S47E5A3 {
    void f(unsigned short a0);
};

extern "C" G47E5A3_C8* g4d34c8_47e5a3;

void S47E5A3::f(unsigned short a0)
{
    E47E5A3* p;
    unsigned short q;
    unsigned short r;
    Q47E5A3* s;
    p = g4d34c8_47e5a3->m40337d(a0);
    if (p->m403143()) {
        if (p->m402658()) {
            switch (p->f0) {
            case 2:
            case 10:
            case 19:
            case 20:
                s = p->m402c1b();
                for (r = 0; r < 4; r++) {
                    if (s->arr6a[r] != 0xff) {
                        q = p->arr29[r];
                        q += p->arr12[r];
                        if (q > ((unsigned short*)((char*)this - 9))[s->arr6a[r]]) {
                            ((unsigned short*)((char*)this - 9))[s->arr6a[r]] = 0;
                        } else {
                            ((unsigned short*)((char*)this - 9))[s->arr6a[r]] -= q;
                        }
                    }
                }
                break;
            }
        }
    }
}

// ---- 0x42CE21 ----
struct R42CE21 {
    char pad7[7];
    unsigned short f7;
};

struct Q42CE21 {
    char pad8[8];
    unsigned short f8;
};

struct A42CE21 {
    char pad8[8];
    unsigned char f8;
    unsigned char f9;
    char pad10[0xa];
    unsigned short f14;
    char pad16[0xc];
    unsigned short f22;
    unsigned short f24;
    unsigned char m4021da();
    void m401776(int);
    void m4012fd();
};

struct P42CE21 {
    unsigned char f0;
    char pad1[0x22];
    unsigned short f23;
    char pad25[3];
    unsigned char f28;
    void m4024d2(int);
    void m4028ec();
};

struct G42CE21_C8 {
    P42CE21* m40337d(unsigned short);
};

struct G42CE21_B0 {
    unsigned short m401a28(unsigned short, int);
    Q42CE21* m401ee7(unsigned short);
};

struct G42CE21_D0 {
    R42CE21* m402cb1(unsigned char, unsigned char);
};

struct S42CE21 {
    A42CE21* m401023(unsigned short);
    void f(unsigned short a0, unsigned short a1);
};

extern "C" G42CE21_C8* g4d34c8_42ce21;
extern "C" G42CE21_B0* g4d34b0_42ce21;
extern "C" G42CE21_D0* g4d34d0_42ce21;

void S42CE21::f(unsigned short a0, unsigned short a1)
{
    P42CE21* p;
    A42CE21* q;
    R42CE21* r;
    unsigned short s;
    A42CE21* t;
    t = m401023(a1);
    p = g4d34c8_42ce21->m40337d(a0);
    if (t->f14 == a0) {
        if (p->f0 == 0x15) {
            if (t->m4021da() != 1) {
                s = g4d34b0_42ce21->m401a28(a0, 0xd);
                if (s != 0xffff) {
                    g4d34b0_42ce21->m401ee7(s)->f8 = 0;
                }
            }
            p->m4028ec();
        } else {
            p->m4024d2(1);
            p->f28 = 1;
        }
    }
    t->m401776(0xb);
    t->m4012fd();
    t->f22 = a0;
    t->f24 = 0xffff;
    if (p->f23 != 0xffff) {
        q = m401023(p->f23);
        while (q->f24 != 0xffff) {
            q = m401023(q->f24);
        }
        q->f24 = a1;
    } else {
        p->f23 = a1;
    }
    r = g4d34d0_42ce21->m402cb1(t->f8, t->f9);
    if (r->f7 == a1) {
        r->f7 = 0xffff;
    }
}

// ---- 0x410982 ----
struct E410982 {
    unsigned char f0;
    unsigned char f1;
    char pad2[0x27];
    unsigned char f29;
    char pad2a;
    unsigned char f2b;
    char pad2c[0x10];
    int m403143();
    int m402658();
    unsigned short m40323d(int);
};

struct S410982 {
    E410982* m40337d(unsigned short);
    unsigned short m402248();
    void f(unsigned char a0, unsigned char a1);
};

void S410982::f(unsigned char a0, unsigned char a1)
{
    E410982* p;
    unsigned short q;
    unsigned short r;
    p = m40337d(0);
    r = m402248();
    for (q = 0; q <= r; q++, p++) {
        if (!p->m403143()) continue;
        if (p->f1 != a0) continue;
        if (p->f0 != 0xd) continue;
        if (!p->m402658()) continue;
        if (p->m40323d(7) == 0) continue;
        if (p->f29 != 0) continue;
        p->f2b = a1;
        break;
    }
}

// ---- 0x49351F ----
struct T49351F {
    unsigned short f0;
    void m48c021(int, int, int);
};

struct S49351F {
    unsigned short f0;
    char pad2[2];
    int f4;
    T49351F* table[256];
    unsigned short m493ac3();
    int f(int a0, int a1, int* a2, int* a3, char* a4);
};

int S49351F::f(int a0, int a1, int* a2, int* a3, char* a4)
{
    int p;
    int q;
    int r;
    char s;
    T49351F* t;
    unsigned short u;
    p = 0;
    q = *a2;
    r = *a3;
    while (*a4) {
        s = *a4;
        switch (s) {
        case ' ':
            q += f0;
            break;
        case '|':
            q = a1;
            r += m493ac3();
            break;
        case '<':
            break;
        default:
            t = table[(unsigned char)s];
            if (t != 0) {
                t->m48c021(a0, q, r);
                u = t->f0;
                q += u;
            }
            q += f4;
            break;
        }
        if (s == '<') break;
        a4++;
        p++;
    }
    *a2 = q;
    *a3 = r;
    return p;
}

// ---- 0x40C8F1 ----
struct P40C8F1 {
    int m403440(unsigned short, unsigned short);
};

struct R40C8F1 {
    int m401ea6();
};

struct G40C8F1_D0 {
    int m401ef1(unsigned char*, unsigned char*);
    R40C8F1* m402cb1(unsigned char, unsigned char);
};

struct S40C8F1 {
    char pad[2];
    unsigned char f2;
    unsigned char f3;
    P40C8F1* m402c1b();
    unsigned short f(unsigned char* a0, unsigned short a1);
};

extern "C" G40C8F1_D0* g4d34d0_40c8f1;

unsigned short S40C8F1::f(unsigned char* a0, unsigned short a1)
{
    unsigned short p;
    Rect490614 q;
    R40C8F1* r;
    unsigned short s;
    unsigned short t;
    unsigned char* u;
    unsigned char* v;
    P40C8F1* w;
    q.m48bc50();
    w = m402c1b();
    p = 0;
    q.m48bc6e(f2, f3, 0xa, 0xa);
    q.m48bcce(-5, -5);
    for (s = 0; s < 0xa; s++) {
        for (t = 0; t < 0xa; t++) {
            if (w->m403440(t, s)) {
                u = (unsigned char*)(q.f0 + t);
                v = (unsigned char*)(q.f4 + s);
                if (g4d34d0_40c8f1->m401ef1(u, v)) {
                    r = g4d34d0_40c8f1->m402cb1((unsigned char)u, (unsigned char)v);
                    if (r->m401ea6()) {
                        a0[p * 2] = (unsigned char)u;
                        a0[p * 2 + 1] = (unsigned char)v;
                        p++;
                        if (p >= a1) return p;
                    }
                }
            }
        }
    }
    return p;
}

// ---- 0x41F828 ----
struct P41F828 {
    unsigned short arr0[0x1d];
    char pad3a[0x3a];
    unsigned short f74;
    unsigned short f76;
    unsigned short arr78[0x29];
    unsigned short fca;
    unsigned char arrcc[0x1d];
    unsigned char arre9[0x29];
    unsigned char arr112[0x1d];
};

struct S41F828 {
    unsigned char f0;
    P41F828* f1;
    void f();
};

void S41F828::f()
{
    unsigned short p;
    unsigned short q;
    if (f1 != 0) {
        for (q = 0; q < f0; q++) {
            f1[q].f74 = 0;
            f1[q].fca = 0;
            f1[q].f76 = 0;
            for (p = 0; p < 0x1d; p++) {
                f1[q].arr0[p] = 0;
                f1[q].arrcc[p] = 0;
                f1[q].arr112[p] = 0;
            }
            for (p = 0; p < 0x29; p++) {
                f1[q].arr78[p] = 0;
                f1[q].arre9[p] = 0;
            }
        }
    }
}

// ---- 0x492C0F ----
struct P492C0F {
    P492C0F* f0;
    P492C0F* f4;
    char pad8[4];
    int f0c;
};

struct S492C0F {
    P492C0F* f0;
    P492C0F* f4;
    unsigned char f(int a0);
};

extern "C" void ext48bbdf_492c0f(void*);

unsigned char S492C0F::f(int a0)
{
    P492C0F* p;
    p = f0;
    while (p != 0) {
        if (p->f0c == a0) {
            if (p->f4 != 0) {
                p->f4->f0 = p->f0;
            }
            if (p->f0 != 0) {
                p->f0->f4 = p->f4;
            }
            if (p == this->f0) {
                if (p->f0 != 0) {
                    this->f0 = p->f0;
                } else {
                    this->f0 = 0;
                }
            }
            if (p == this->f4) {
                if (p->f0 != 0) {
                    this->f4 = p->f0;
                } else if (p->f4 != 0) {
                    this->f4 = p->f4;
                } else {
                    this->f4 = 0;
                }
            }
            ext48bbdf_492c0f(p);
            return 1;
        }
        p = p->f0;
    }
    return 0;
}

// ---- 0x4071A7 ----
struct S4071A7 {
    unsigned char f0;
    unsigned char f1;
    unsigned char f(unsigned char a0, unsigned char a1);
};

unsigned char S4071A7::f(unsigned char a0, unsigned char a1)
{
    if (a0 > f0) {
        if (a1 > f1) return 3;
        if (a1 < f1) return 1;
        return 2;
    }
    if (a0 < f0) {
        if (a1 > f1) return 5;
        if (a1 < f1) return 7;
        return 6;
    }
    if (a1 > f1) return 4;
    return 0;
}

// ---- 0x4110BB ----
struct P4110BB {
    unsigned char f0;
    unsigned short f1;
    unsigned short f3;
    unsigned char pad5;
    unsigned char f6;
    char pad7[3];
    int m4028ab();
};

struct G4110BB_B0 {
    P4110BB* m401ee7(unsigned short);
    unsigned short m402248();
    void m401d66(unsigned short, unsigned short);
};

struct S4110BB {
    void f(unsigned short a0);
};

extern "C" G4110BB_B0* g4d34b0_4110bb;

void S4110BB::f(unsigned short a0)
{
    P4110BB* p;
    unsigned short q;
    unsigned short r;
    p = g4d34b0_4110bb->m401ee7(0);
    r = g4d34b0_4110bb->m402248();
    for (q = 0; q <= r; q++, p++) {
        if (!p->m4028ab()) continue;
        switch (p->f6) {
        case 0:
            if (p->f3 == a0 || p->f1 == a0) {
                g4d34b0_4110bb->m401d66(q, a0);
            }
            break;
        case 1:
            if (p->f3 == a0) {
                g4d34b0_4110bb->m401d66(q, a0);
            }
            break;
        case 2:
        case 3:
            if (p->f1 == a0) {
                g4d34b0_4110bb->m401d66(q, a0);
            }
            break;
        }
    }
}

// ---- 0x496D67 ----
struct I496D67 {
    virtual long __stdcall v0() = 0;
    virtual long __stdcall v1() = 0;
    virtual long __stdcall v2() = 0;
    virtual long __stdcall v3() = 0;
    virtual long __stdcall v4() = 0;
    virtual long __stdcall v5() = 0;
    virtual long __stdcall v6() = 0;
    virtual long __stdcall v7() = 0;
    virtual long __stdcall v8() = 0;
    virtual long __stdcall v9() = 0;
    virtual long __stdcall v10() = 0;
    virtual long __stdcall v11() = 0;
    virtual long __stdcall v12() = 0;
    virtual long __stdcall v13() = 0;
    virtual long __stdcall v14() = 0;
    virtual long __stdcall v15() = 0;
    virtual long __stdcall v16() = 0;
    virtual long __stdcall v17() = 0;
    virtual long __stdcall v18() = 0;
    virtual long __stdcall v19() = 0;
    virtual long __stdcall v20() = 0;
    virtual long __stdcall v21() = 0;
    virtual long __stdcall v22() = 0;
    virtual long __stdcall v23() = 0;
    virtual long __stdcall v24() = 0;
    virtual long __stdcall v25(int*, int*, int, void*, int*) = 0;
};

struct S496D67 {
    void* f0;
    I496D67* f4;
    char pad8[4];
    int f0c;
    char pad10[0x28];
    long f38;
    void m495d74();
    void m495dd8(const char*);
    void m496a0f(void**, int*);
    int f(void** a0, int* a1);
};

extern "C" void* ext48bbcd_496d67(int);
extern "C" void ext48bbdf_496d67(void*);
extern "C" char g4cd304_496d67[];

int S496D67::f(void** a0, int* a1)
{
    int p;
    int q;
    int r;
    *a0 = 0;
    *a1 = 0;
    r = f0c;
    do {
        f38 = f4->v25(&q, &r, 2, *a0, &p);
        if (f38 == 0x8877001e) {
            if (*a0 != 0) ext48bbdf_496d67(*a0);
            *a0 = ext48bbcd_496d67(p);
            if (*a0 == 0) {
                f38 = 0x8007000e;
                m495d74();
                return 0;
            }
        }
    } while (f38 == 0x8877001e);
    if (f38 != 0) {
        if (f38 != 0x887700be) {
            m495d74();
        }
        if (*a0 != 0) ext48bbdf_496d67(*a0);
        *a0 = 0;
        return 0;
    }
    if (p == 0) {
        m495dd8(g4cd304_496d67);
        return 0;
    }
    if (q == 0) {
        m496a0f(a0, &p);
    }
    *a1 = p;
    return 1;
}

// ---- 0x492D26 ----
struct P492D26 {
    P492D26* f0;
    P492D26* f4;
    int f8;
    int f0c;
};

struct S492D26 {
    P492D26* f0;
    P492D26* f4;
    unsigned char f(int a0, int a1);
};

extern "C" void ext48bbdf_492d26(void*);

unsigned char S492D26::f(int a0, int a1)
{
    P492D26* p;
    p = f0;
    while (p != 0) {
        if (p->f0c == a1) {
            if (p->f8 == a0) {
                if (p->f4 != 0) {
                    p->f4->f0 = p->f0;
                }
                if (p->f0 != 0) {
                    p->f0->f4 = p->f4;
                }
                if (p == this->f0) {
                    if (p->f0 != 0) {
                        this->f0 = p->f0;
                    } else {
                        this->f0 = 0;
                    }
                }
                if (p == this->f4) {
                    if (p->f0 != 0) {
                        this->f4 = p->f0;
                    } else if (p->f4 != 0) {
                        this->f4 = p->f4;
                    } else {
                        this->f4 = 0;
                    }
                }
                ext48bbdf_492d26(p);
                return 1;
            }
        }
        p = p->f0;
    }
    return 0;
}

// ---- 0x412B5A ----
struct S412B5A {
    char pad8[8];
    unsigned int f8;
    unsigned int fc;
    int f(int* a0);
};

int S412B5A::f(int* a0)
{
    if (a0[0] < 0) {
        a0[0] = 0;
    } else if (a0[0] >= f8 - 1) {
        return 0;
    }
    if (a0[1] < 0) {
        a0[1] = 0;
    } else if (a0[1] >= fc - 1) {
        return 0;
    }
    if (a0[2] >= f8 - 1) {
        a0[2] = f8 - 1;
    } else if (a0[2] <= 0) {
        return 0;
    }
    if (a0[3] >= fc - 1) {
        a0[3] = fc - 1;
    } else if (a0[3] <= 0) {
        return 0;
    }
    return 1;
}

// ---- 0x48C845 ----
struct B48C845 {
    char pad4[4];
    unsigned short f4;
    unsigned char* f6;
};

struct S48C845 {
    unsigned short f0;
    unsigned short f2;
    char pad4[8];
    unsigned char* f0c;
    void f(B48C845* a0, int a1, int a2, unsigned short a3, unsigned short a4);
};

void S48C845::f(B48C845* a0, int a1, int a2, unsigned short a3, unsigned short a4)
{
    unsigned char p;
    unsigned char* q;
    unsigned int r;
    unsigned int s;
    int t;
    unsigned short u;
    unsigned short v;
    int w;
    unsigned short x;
    unsigned char* y;
    t = f0 * 1000 / a3;
    w = f2 * 1000 / a4;
    r = 0;
    s = r;
    x = a0->f4 - a3;
    y = f0c;
    q = a0->f6 + a1 + a2 * a0->f4;
    for (v = 0; v < a4; v++, q += x) {
        for (u = 0; u < a3; u++, q++) {
            p = y[r / 1000];
            if (p != 0) {
                *q = p;
            }
            r += t;
        }
        r = 0;
        s += w;
        y = (s / 1000) * f0 + f0c;
    }
}

// ---- 0x474EA4 ----
struct P474EA4 {
    char pad2[2];
    unsigned short f2;
    unsigned short f4;
    unsigned char* f6;
};

struct B474EA4 {
    char pad4[4];
    unsigned short f4;
    unsigned char* f6;
};

struct S474EA4 {
    char pad2a[0x2a];
    P474EA4* f2a;
    unsigned char f(B474EA4* a0, int a1, int a2, unsigned int a3);
};

unsigned char S474EA4::f(B474EA4* a0, int a1, int a2, unsigned int a3)
{
    unsigned char* p;
    unsigned char* q;
    unsigned int r;
    unsigned short s;
    unsigned int t;
    unsigned char* u;
    unsigned short v;
    unsigned char* w;
    if (a3 == 0xffffffff) return 0;
    if (f2a != 0 && f2a->f6 != 0) {
        t = a3 * 0xe;
        if (t > f2a->f2 - 0xe) return 0;
        r = t * f2a->f4;
        q = f2a->f6 + r;
        p = a0->f6 + a1 + a2 * a0->f4;
        for (s = 0; s < 0xe; s++, q += f2a->f4, p += a0->f4) {
            w = q;
            u = p;
            for (v = 0; v < 0x1c; v++, w++, u++) {
                *u = *w;
            }
        }
    }
    return 1;
}

// ---- 0x48F375 ----
struct T48F375 { int f0; int f4; };
struct A48F375 { char pad4[4]; unsigned int f4; int f8; int fc; char pad10[0x3c]; unsigned int f4c; };
struct B48F375 { unsigned char f0; int f1; int f5; };
struct S48F375 { static int __stdcall f(A48F375* a0, B48F375* a1); };
extern "C" T48F375 g4c945c_48f375[4];
int S48F375::f(A48F375* a0, B48F375* a1)
{
    B48F375* p;
    int i;
    p = a1;
    if (!(a0->f4 & 4) || !(a0->f4 & 2) || !(a0->f4 & 0x1000)) return 1;
    for (i = 0; i < 4; i++) {
        if (g4c945c_48f375[i].f0 == a0->fc) {
            if (g4c945c_48f375[i].f4 == a0->f8) {
                if (a0->f4c & 0x20) {
                    for (i = 0; i < 6; i++, p = (B48F375*)((char*)p + 9)) {
                        if (p->f0 == 0) {
                            p->f1 = a0->fc;
                            p->f5 = a0->f8;
                            p->f0 = 1;
                            break;
                        }
                    }
                    break;
                }
            }
        }
    }
    return 1;
}

// ---- 0x40B068 ----
struct P40B068 { char pad666[0x666]; unsigned char f666[4]; };
struct S40B068 {
    char pad0[0xe];
    unsigned char f0e[4];
    char pad12[3];
    unsigned char f15[2];
    P40B068* m402c1b();
    int m402658();
    int m401d2f();
    int m401497();
    void f(unsigned char a0);
};
extern "C" unsigned char g4bbea8_40b068[2];
void S40B068::f(unsigned char a0)
{
    P40B068* p;
    unsigned short q;
    p = m402c1b();
    if (m402658() == 0) {
        for (q = 0; q < 2; q++) {
            if (a0 == g4bbea8_40b068[q]) {
                f15[q]++;
                break;
            }
        }
    } else {
        if (m401d2f() == 0) {
            if (m401497() == 0) {
                for (q = 0; q < 4; q++) {
                    if (p->f666[q] == a0) {
                        f0e[q]++;
                        break;
                    }
                }
            }
        }
    }
}

// ---- 0x42E1C1 ----
struct P42E1C1 {
    unsigned char f0;
    char pad1[2];
    unsigned char f3;
    char pad4[0x20];
    unsigned short f24;
    char pad26[7];
    unsigned char f2d;
    unsigned short f2e;
    char pad30[0xa];
    int m403210();
    unsigned char m402b7b();
};
struct G42E1C1 { void m402e87(unsigned short* a0); };
struct S42E1C1 {
    P42E1C1* m401023(int a0);
    unsigned short m402248();
    void f(unsigned short a0, unsigned char a1);
};
extern "C" G42E1C1* g4d34b8_42e1c1;
void S42E1C1::f(unsigned short a0, unsigned char a1)
{
    unsigned short p;
    unsigned short q;
    P42E1C1* r;
    r = m401023(0);
    q = m402248();
    for (p = 0; p <= q; p++, r = (P42E1C1*)((char*)r + 0x3a)) {
        if (!r->m403210()) continue;
        if (r->f0 != 0) continue;
        if (r->f3 != a1) continue;
        if (!r->m402b7b()) continue;
        if (r->f2e == a0) {
            r->f2e = 0xffff;
            r->f2d = 0xff;
            if (r->m402b7b() == 1 && r->f24 != 0xffff) {
                g4d34b8_42e1c1->m402e87(&r->f24);
            }
            break;
        }
    }
}

// ---- 0x4816EA ----
struct Q4816EA {
    char pad9[9];
    int m401686();
    unsigned short m401afa();
    void m401929();
};
struct R4816EA {
    char pad4[4];
    unsigned char f4;
    char pad5[8];
    unsigned short f0d;
    char padf[2];
    int m401bc2();
};
struct S4816EA {
    char pad[0x243];
    void f(unsigned short a0);
};
void S4816EA::f(unsigned short a0)
{
    unsigned short p;
    R4816EA* q;
    Q4816EA* r;
    unsigned short s;
    s = 0;
    r = (Q4816EA*)((char*)this + 0x243);
    for (; s < 0xa; s++, r = (Q4816EA*)((char*)r + 9)) {
        if (!r->m401686()) continue;
        if (r->m401afa() == a0) {
            r->m401929();
            p = 0;
            q = (R4816EA*)((char*)this + 0x45);
            for (; p < 0x1e; p++, q = (R4816EA*)((char*)q + 0x11)) {
                if (!q->m401bc2()) continue;
                if (q->f4 != 3) continue;
                if (q->f0d != s) continue;
                q->f4 = 0;
            }
        }
    }
}

// ---- 0x40B179 ----
struct P40B179 { char pad666[0x666]; unsigned char f666[4]; };
struct S40B179 {
    char pad0[0xe];
    unsigned char f0e[4];
    char pad12[3];
    unsigned char f15[2];
    P40B179* m402c1b();
    int m402658();
    int m401d2f();
    int m401497();
    void f(unsigned char a0);
};
extern "C" unsigned char g4bbea8_40b179[2];
void S40B179::f(unsigned char a0)
{
    P40B179* p;
    unsigned short q;
    p = m402c1b();
    if (m402658() == 0) {
        for (q = 0; q < 2; q++) {
            if (a0 == g4bbea8_40b179[q]) {
                f15[q]--;
                break;
            }
        }
    } else {
        if (m401d2f() == 0) {
            if (m401497() == 0) {
                for (q = 0; q < 4; q++) {
                    if (p->f666[q] == a0) {
                        if (f0e[q] > 0) {
                            f0e[q]--;
                        }
                        break;
                    }
                }
            }
        }
    }
}

// ---- 0x40AF17 ----
struct R40AF17 { void m4013bb(); };
struct P40AF17 { char pad666[0x666]; unsigned char f666[4]; };
struct S40AF17 {
    char pad0[0xa];
    unsigned char fa[4];
    char pad_e[5];
    unsigned char f13[2];
    P40AF17* m402c1b();
    int m402658();
    int m401d2f();
    int m401497();
    R40AF17* m402c34(unsigned char a0);
    void m402928(unsigned char a0);
    int f(unsigned char a0);
};
extern "C" unsigned char g4bbea8_40af17[2];
int S40AF17::f(unsigned char a0)
{
    P40AF17* p;
    unsigned short q;
    p = m402c1b();
    if (m402658() == 0) {
        for (q = 0; q < 2; q++) {
            if (a0 == g4bbea8_40af17[q]) {
                f13[q]++;
                return 1;
            }
        }
    } else {
        if (m401d2f() != 0) {
            m402c34(a0)->m4013bb();
            return 1;
        }
        if (m401497() != 0) {
            m402928(a0);
            return 1;
        }
        for (q = 0; q < 4; q++) {
            if (p->f666[q] == a0) {
                fa[q]++;
                return 1;
            }
        }
    }
    return 0;
}

// ---- 0x42E2C5 ----
struct P42E2C5 {
    unsigned char f0;
    char pad1[0x21];
    unsigned short f22;
    char pad24[0x16];
    int m403210();
    unsigned char m402b7b();
    unsigned char m4021da();
    int m4018b6();
    void m4024f5();
    int m402590();
};
struct S42E2C5 {
    P42E2C5* m401023(int a0);
    unsigned short m402248();
    void f(unsigned short a0);
};
void S42E2C5::f(unsigned short a0)
{
    unsigned short p;
    unsigned short q;
    P42E2C5* r;
    r = m401023(0);
    q = m402248();
    for (p = 0; p <= q; p++, r = (P42E2C5*)((char*)r + 0x3a)) {
        if (!r->m403210()) continue;
        if (r->m402b7b() != 3) continue;
        if (r->f22 == a0) {
            switch (r->m4021da()) {
            case 1:
            case 2:
                if (!r->m4018b6()) r->m4024f5();
                break;
            default:
                if (r->f0 == 0 && r->m402590()) continue;
                r->m4024f5();
                break;
            }
        }
    }
}

// ---- 0x42E3B2 ----
struct P42E3B2 {
    char pad1[1];
    unsigned char f1;
    void m401ffa(unsigned char* a0, unsigned char* a1);
};
struct E42E3B2 {
    char pad3[3];
    unsigned char f3;
    char pad4[0x1e];
    unsigned char f22;
    unsigned char f23;
    char pad24[0x16];
    int m403210();
    unsigned char m4021da();
    unsigned char m402b7b();
    int m4018b6();
    void m4024f5();
};
struct G42E3B2 { P42E3B2* m40337d(unsigned short a0); };
struct S42E3B2 {
    E42E3B2* m401023(int a0);
    unsigned short m402248();
    void f(unsigned short a0);
};
extern "C" G42E3B2* g4d34c8_42e3b2;
void S42E3B2::f(unsigned short a0)
{
    P42E3B2* p;
    unsigned char q;
    unsigned char r;
    unsigned short s;
    unsigned short t;
    E42E3B2* u;
    p = g4d34c8_42e3b2->m40337d(a0);
    p->m401ffa(&q, &r);
    u = m401023(0);
    t = m402248();
    for (s = 0; s <= t; s++, u = (E42E3B2*)((char*)u + 0x3a)) {
        if (!u->m403210()) continue;
        if (u->f3 != p->f1) continue;
        if (u->m4021da() != 1) continue;
        if (u->m402b7b() != 1) continue;
        if (u->f22 != q || u->f23 != r) continue;
        if (!u->m4018b6()) u->m4024f5();
    }
}

// ---- 0x479C60 ----
struct P479C60 {
    int m40134d();
    void m402b6c();
};
struct S479C60 {
    unsigned char f0;
    char pad1[2];
    unsigned char f3;
    char pad4;
    unsigned char f5;
    char pad6[0x5e];
    int f64;
    char f68;
    int m4033c8();
    void m4033aa(unsigned char a0, int a1);
    void m402e50();
    int f();
};
extern "C" void ext402892_479c60(unsigned char a0, void* a1);
int S479C60::f()
{
    int p;
    f3++;
    if (f3 >= 0x20) f3 = 0;
    f64 = 0;
    if (m4033c8()) {
        p = ((P479C60*)((char*)this + 4))->m40134d();
        switch (p) {
        case 1:
            ((P479C60*)((char*)this + 4))->m402b6c();
            break;
        case 5:
            m4033aa(f5, 0x46);
            ((P479C60*)((char*)this + 4))->m402b6c();
            break;
        case 3:
            m4033aa(f5, 0x190);
            ((P479C60*)((char*)this + 4))->m402b6c();
            break;
        case 4:
            f64 = 1;
            break;
        case 2:
            break;
        }
    }
    switch (f3 % 0x20) {
    case 0xf:
        m402e50();
        break;
    case 0x1e:
        if (f64 == 0) {
            ext402892_479c60(f0, (char*)this + 0x68);
        }
        break;
    }
    return 1;
}

// ---- 0x41E424 ----
struct T41E424 {
    unsigned char f0;
    unsigned short f1;
    char pad3[5];
    unsigned short f8;
    int m4028ab();
    int m4013f2();
};
struct S41E424 {
    unsigned short m402248();
    T41E424* m401ee7(int a0);
    unsigned short f(unsigned short a0);
};
unsigned short S41E424::f(unsigned short a0)
{
    unsigned short p;
    unsigned short q;
    unsigned short r;
    unsigned short s;
    T41E424* t;
    unsigned short u;
    r = 0xffff;
    p = 0;
    s = m402248();
    t = m401ee7(0);
    u = 0;
    for (; u <= s; u++, t = (T41E424*)((char*)t + 0xa)) {
        if (!t->m4028ab()) continue;
        if (!t->m4013f2()) continue;
        if (t->f1 != a0) continue;
        switch (t->f0) {
        case 1:
            q = t->f8 + 1;
            break;
        case 2:
            q = 0;
            break;
        default:
            continue;
        }
        if (q >= p) {
            r = u;
            p = t->f8;
        }
    }
    return r;
}

// ---- 0x4213C9 ----
struct R4213C9 { int m402572(); };
struct G4213C9 {
    unsigned short m403404();
    R4213C9* m402ec8(unsigned short a0, unsigned char a1, unsigned char a2, unsigned char a3, unsigned char a4, int a5, int a6, int a7);
    void m402e87(unsigned short* a0);
};
struct S4213C9 {
    char pad8[8];
    unsigned char f8;
    unsigned char f9;
    char pad10[0x18];
    unsigned char f22;
    unsigned char f23;
    unsigned short f24;
    unsigned char f26;
    int m401505();
    int m4020d6(unsigned char* a0, unsigned char* a1);
    int m401c85(unsigned char a0, unsigned char a1, int a2, int a3);
    int f();
};
extern "C" G4213C9* g4d34b8_4213c9;
int S4213C9::f()
{
    unsigned short p;
    p = g4d34b8_4213c9->m403404();
    if (p != 0xffff) {
        if (g4d34b8_4213c9->m402ec8(p, f8, f9, f22, f23, 2, 1, 0xfffd)->m402572()) {
            g4d34b8_4213c9->m402e87(&f24);
            f24 = p;
            f26 = 0;
        } else if (g4d34b8_4213c9->m402ec8(p, f8, f9, f22, f23, 3, 1, 0xfffd)->m402572()) {
            g4d34b8_4213c9->m402e87(&f24);
            f24 = p;
            f26 = 0;
        } else {
            g4d34b8_4213c9->m402e87(&p);
            if (m401505() && m4020d6(&f22, &f23) && m401c85(f22, f23, 0, 0)) return 1;
            return 0;
        }
        return 1;
    }
    return 0;
}

// ---- 0x43AE31 ----
struct R43AE31 { int f0; int f4; };
struct G43AE31_B4 { R43AE31* m401181(); };
struct G43AE31_BC {
    int m40232e();
    int m402dfb();
};
struct P43AE31 {
    char pad2[2];
    unsigned char f2;
};
struct G43AE31_D0 {
    unsigned int m40332d();
    P43AE31* m402cb1(unsigned char a0, unsigned char a1);
};
struct S43AE31 {
    int f(int a0, int a1, unsigned char* a2, unsigned char* a3);
};
extern "C" G43AE31_B4* g548fb4_43ae31;
extern "C" G43AE31_BC* g548fbc_43ae31;
extern "C" G43AE31_D0* g4d34d0_43ae31;
int S43AE31::f(int a0, int a1, unsigned char* a2, unsigned char* a3)
{
    P43AE31* p;
    int q;
    int r;
    int s;
    int t;
    int u;
    int v;
    int w;
    t = a0;
    u = a1;
    s = g548fb4_43ae31->m401181()->f0;
    r = g548fb4_43ae31->m401181()->f4;
    t -= s;
    u -= r;
    if (t < 0 || u < 0) return 0;
    v = t / 0x28 + g548fbc_43ae31->m40232e();
    w = u / 0x28 + g548fbc_43ae31->m402dfb();
    while (1) {
        if (w > g4d34d0_43ae31->m40332d() - 2) {
            *a2 = (unsigned char)v;
            *a3 = (unsigned char)w;
            return 1;
        }
        p = g4d34d0_43ae31->m402cb1(v, w);
        q = (w - g548fbc_43ae31->m402dfb()) * 0x28;
        if (u >= q - p->f2) {
            if (u < q + 0x28 - g4d34d0_43ae31->m402cb1(v, w + 1)->f2) {
                *a2 = (unsigned char)v;
                *a3 = (unsigned char)w;
                return 1;
            }
        }
        w++;
    }
    return 0;
}

// ---- 0x479D94 ----
struct Q479D94;
struct E479D94 {
    char pad0[1];
    unsigned char f1;
    char pad2[0x10];
    unsigned char arr12[4];
    char pad16[0x11];
    unsigned char f27;
    char pad28[0x14];
    int m403143();
    int m402658();
    int m401d2f();
    unsigned char m401df7();
    Q479D94* m402c1b();
};
struct Q479D94 {
    char pad66a[0x66a];
    unsigned char f66a[4];
};
struct G479D94 {
    E479D94* m40337d(int a0);
    unsigned short m402248();
};
struct G479D94_E8 {
    void m4026fd(unsigned char a0, int a1, int a2, int a3, int a4, int a5);
};
struct S479D94 {
    unsigned char f0;
    void f();
};
extern "C" G479D94* g4d34c8_479d94;
extern "C" G479D94_E8* g4d34e8_479d94;
void S479D94::f()
{
    E479D94* p;
    Q479D94* q;
    unsigned short r;
    unsigned short s;
    unsigned short t;
    p = g4d34c8_479d94->m40337d(0);
    t = g4d34c8_479d94->m402248();
    for (s = 0; s <= t; s++, p = (E479D94*)((char*)p + 0x3c)) {
        if (!p->m403143()) continue;
        if (p->f1 != f0) continue;
        if (!p->m402658()) continue;
        if (p->f27 == 0) {
            g4d34e8_479d94->m4026fd(f0, 1, s, 0, 0, 0);
        }
        if (p->m401d2f()) continue;
        if (p->m401df7() == 5) {
            q = p->m402c1b();
            for (r = 0; r < 4; r++) {
                if (q->f66a[r] != 0xff && p->arr12[r] > 0) break;
            }
            if (r >= 4) {
                g4d34e8_479d94->m4026fd(f0, 0x10, s, 0, 0, 0);
            }
        }
    }
}

// ---- 0x420A16 ----
struct P420A16 {
    int m403012();
};
struct R420A16 {
    int m402572(unsigned char a0, unsigned char a1, unsigned char a2, unsigned char a3, int a4, int a5, int a6);
};
struct G420A16 {
    unsigned short m403404();
    R420A16* m402ec8(unsigned short a0);
    void m402e87(unsigned short* a0);
};
struct G420A16_D0 {
    P420A16* m402cb1(unsigned char a0, unsigned char a1);
};
struct S420A16 {
    char pad8[8];
    unsigned char f8;
    unsigned char f9;
    char pad10[0x18];
    unsigned char f22;
    unsigned char f23;
    unsigned short f24;
    char pad26[0x10];
    unsigned char f36;
    int m4012fd();
    int f(unsigned char a0, unsigned char a1, int a2, int a3);
};
extern "C" G420A16* g4d34b8_420a16;
extern "C" G420A16_D0* g4d34d0_420a16;
int S420A16::f(unsigned char a0, unsigned char a1, int a2, int a3)
{
    unsigned short p;
    R420A16* q;
    p = g4d34b8_420a16->m403404();
    if (p == 0xffff) return 0;
    q = g4d34b8_420a16->m402ec8(p);
    if ((((g4d34d0_420a16->m402cb1(a0, a1)->m403012() &&
           g4d34d0_420a16->m402cb1(f8, f9)->m403012()) || a3) &&
         q->m402572(f8, f9, a0, a1, 0, a2, 0xfffd))) goto success;
    if (q->m402572(f8, f9, a0, a1, 1, a2, 0xfffd)) goto success;
    g4d34b8_420a16->m402e87(&p);
    p = 0xffff;
    return 0;
success:
    if (f36 == 1 && f24 != 0xffff) g4d34b8_420a16->m402e87(&f24);
    f36 = 1;
    m4012fd();
    f22 = a0;
    f23 = a1;
    f24 = p;
    return 1;
}

// ---- 0x4111FA ----
struct Q4111FA;
struct H4111FA {
    void m402031();
};
struct I4111FA {
    H4111FA* m401177(unsigned char a0);
};
struct R4111FA {
    char pad4[4];
    int f4;
    char pad8[4];
    I4111FA* f0c;
};
struct G4111FA {
    R4111FA* m4024e1(unsigned char a0);
};
struct P4111FA {
    unsigned char f0;
    unsigned char f1;
    char pad2[0x27];
    unsigned char arr29[256];
    int m403143();
    int m402658();
    Q4111FA* m402c1b(int a0);
};
struct Q4111FA {
    char pad66a[0x66a];
    unsigned char f66a[256];
};
struct S4111FA {
    P4111FA* m40337d(unsigned short a0);
    void f(unsigned short a0, unsigned char a1, unsigned char a2, int a3);
};
extern "C" G4111FA g562628_4111fa;
void S4111FA::f(unsigned short a0, unsigned char a1, unsigned char a2, int a3)
{
    P4111FA* p;
    R4111FA* q;
    p = m40337d(a0);
    if (!p->m403143()) return;
    if (!p->m402658()) return;
    if (p->f1 != a1) return;
    switch (p->f0) {
    case 2:
    case 10:
    case 19:
    case 20:
        break;
    case 23:
        if (a2 > 1) return;
        break;
    default:
        return;
    }
    if (a3 != 0) {
        if (p->arr29[a2] < 0xff) {
            p->arr29[a2]++;
            q = g562628_4111fa.m4024e1(a1);
            if (q->f4 != 0) {
                q->f0c->m401177(p->m402c1b(1)->f66a[a2])->m402031();
            }
        }
    } else {
        if (p->arr29[a2] > 0) {
            p->arr29[a2]--;
        }
    }
}

// ---- 0x41E2C9 ----
struct T41E2C9 {
    unsigned char f0;
    char pad1[4];
    unsigned char f5;
    unsigned char f6;
    unsigned char f7;
    unsigned short f8;
    int m4028ab();
};
struct S41E2C9 {
    unsigned int m402248();
    T41E2C9* m401ee7(unsigned short a0);
    int f(unsigned char a0, unsigned short* a1, unsigned short* a2);
};
int S41E2C9::f(unsigned char a0, unsigned short* a1, unsigned short* a2)
{
    unsigned int p;
    T41E2C9* q;
    unsigned int r;
    for (r = 0; r < 0x29; r++) a2[r] = 0xffff;
    p = m402248();
    q = m401ee7(0);
    for (r = 0; r <= p; r++, q = (T41E2C9*)((char*)q + 0xa)) {
        if (!q->m4028ab()) continue;
        if (q->f5 != a0) continue;
        if (q->f0 != 1) continue;
        if (q->f6 != 1) continue;
        if (a1[q->f7] == 0xffff) continue;
        if (a2[q->f7] == 0xffff) {
            a2[q->f7] = (unsigned short)r;
        } else {
            if (m401ee7(a2[q->f7])->f8 < q->f8) {
                a2[q->f7] = (unsigned short)r;
            } else {
                q->f8++;
            }
        }
    }
    return 1;
}

// ---- 0x411383 ----
struct Q411383;
struct H411383 {
    void m402031();
};
struct I411383 {
    H411383* m401177(unsigned char a0);
};
struct R411383 {
    char pad4[4];
    int f4;
    char pad8[4];
    I411383* f0c;
};
struct G411383 {
    R411383* m4024e1(unsigned char a0);
};
struct P411383 {
    unsigned char f0;
    unsigned char f1;
    char pad2[0x27];
    unsigned char arr29[256];
    int m403143();
    int m402658();
    Q411383* m402c1b(int a0);
};
struct Q411383 {
    char pad66a[0x66a];
    unsigned char f66a[256];
};
struct S411383 {
    P411383* m40337d(unsigned short a0);
    void f(unsigned short a0, unsigned char a1, unsigned char a2, int a3);
};
extern "C" G411383 g562628_411383;
void S411383::f(unsigned short a0, unsigned char a1, unsigned char a2, int a3)
{
    P411383* p;
    R411383* q;
    p = m40337d(a0);
    if (!p->m403143()) return;
    if (!p->m402658()) return;
    if (p->f1 != a1) return;
    switch (p->f0) {
    case 2:
    case 10:
    case 19:
    case 20:
        break;
    case 23:
        if (a2 > 1) return;
        break;
    default:
        return;
    }
    if (a3 != 0) {
        if (p->arr29[a2] < 0xf5) {
            p->arr29[a2] += 0xa;
            q = g562628_411383.m4024e1(a1);
            if (q->f4 != 0) {
                q->f0c->m401177(p->m402c1b(0xa)->f66a[a2])->m402031();
            }
        }
    } else {
        if (p->arr29[a2] > 0xa) {
            p->arr29[a2] -= 0xa;
        } else {
            p->arr29[a2] = 0;
        }
    }
}

// ---- 0x420566 ----
struct Q420566 {
    unsigned short f0;
    char pad2;
    unsigned short f3[0x1c];
    unsigned short m4017da(unsigned char a0);
};
struct P420566 {
    char pad0;
};
struct G420566_C8 {
    P420566* m40337d(unsigned short a0);
    unsigned short m402b3f(unsigned short a0, unsigned char a1);
};
struct G420566_B0 {
    int m4023bf(unsigned short a0, unsigned char a1);
    unsigned short m402d47(unsigned short a0, unsigned short a1, unsigned char a2);
};
struct S420566 {
    Q420566* m402b58(unsigned short a0);
    bool f(unsigned short a0);
};
extern "C" G420566_C8* g4d34c8_420566;
extern "C" G420566_B0* g4d34b0_420566;
bool S420566::f(unsigned short a0)
{
    P420566* p;
    Q420566* q;
    unsigned short r;
    unsigned short s;
    unsigned short t;
    t = 0;
    q = m402b58(a0);
    p = g4d34c8_420566->m40337d(q->f0);
    for (r = 0; r < 0x1c; r++) {
        if (q->m4017da(r) < q->f3[r]) {
            if (q->m4017da(r) <= 2) {
                if (g4d34b0_420566->m4023bf(q->f0, r)) {
                    t++;
                    if (t > 4) break;
                } else {
                    s = g4d34c8_420566->m402b3f(q->f0, r);
                    if (s != 0xffff) {
                        if (g4d34b0_420566->m402d47(q->f0, s, r) != 0xffff) {
                            t++;
                            if (t > 4) break;
                        }
                    }
                }
            }
        }
    }
    return t > 0;
}

// ---- 0x419544 ----
struct E419544 {
    unsigned char f0;
    char pad1[2];
    unsigned char f3;
    char pad4[0x20];
    unsigned short f24;
    char pad26[9];
    unsigned short f2f;
    char pad31[9];
    int m403210();
    unsigned char m4021da();
    unsigned char m402b7b();
    void m4024f5();
};
struct P419544 {
    char pad0;
};
struct G419544_CC {
    E419544* m401023(int a0);
    unsigned short m402248();
};
struct G419544_B8 {
    void m402e87(unsigned short* a0);
};
struct S419544 {
    P419544* m4029be(unsigned short a0);
    void f(unsigned char a0, unsigned short a1);
};
extern "C" G419544_CC* g4d34cc_419544;
extern "C" G419544_B8* g4d34b8_419544;
void S419544::f(unsigned char a0, unsigned short a1)
{
    unsigned short p;
    P419544* q;
    unsigned short r;
    E419544* s;
    s = g4d34cc_419544->m401023(0);
    r = g4d34cc_419544->m402248();
    q = m4029be(a1);
    for (p = 0; p <= r; p++, s = (E419544*)((char*)s + 0x3a)) {
        if (!s->m403210()) continue;
        if (s->f3 != a0) continue;
        if (s->f0 != 9) continue;
        if (s->m4021da() != 3) continue;
        if (s->f2f == a1) {
            s->f2f = 0xffff;
            if (s->m402b7b() == 1 && s->f24 != 0xffff) {
                g4d34b8_419544->m402e87(&s->f24);
            }
            s->m4024f5();
            break;
        }
    }
}

// ---- 0x41EA2A ----
struct E41EA2A {
    char pad3[3];
    unsigned char f3;
};
struct T41EA2A {
    unsigned char f0;
    unsigned short f1;
    unsigned short f3;
    unsigned char f5;
    unsigned char f6;
    unsigned char f7;
    char pad8[2];
    int m4028ab();
};
struct R41EA2A {
    void m4011f4();
};
struct G41EA2A_CC {
    E41EA2A* m401023(unsigned short a0);
    void m4014bf(unsigned short a0, unsigned char a1);
};
struct G41EA2A_C8 {
    R41EA2A* m40337d(unsigned short a0, unsigned char a1);
};
struct S41EA2A {
    unsigned short m402248();
    T41EA2A* m401ee7(int a0);
    void m4021a3(unsigned short* a0);
    void f(unsigned short a0);
};
extern "C" G41EA2A_CC* g4d34cc_41ea2a;
extern "C" G41EA2A_C8* g4d34c8_41ea2a;
void S41EA2A::f(unsigned short a0)
{
    unsigned short p;
    unsigned char q;
    T41EA2A* r;
    unsigned short s;
    q = g4d34cc_41ea2a->m401023(a0)->f3;
    p = m402248();
    r = m401ee7(0);
    for (s = 0; s <= p; s++, r = (T41EA2A*)((char*)r + 0xa)) {
        if (!r->m4028ab()) continue;
        if (r->f5 != q) continue;
        if (r->f6 != 3) continue;
        if (r->f3 != a0) continue;
        if (r->f1 != 0xffff) {
            g4d34c8_41ea2a->m40337d(r->f1, r->f7)->m4011f4();
        }
        switch (r->f0) {
        case 0:
        case 2:
            g4d34cc_41ea2a->m4014bf(s, r->f5);
            break;
        }
        m4021a3(&s);
    }
}
