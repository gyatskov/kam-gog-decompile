struct P22 { void f(); void *m(); };
void *P22::m() { f(); return this; }

struct P28a { void f(int); void *m(int); };
void *P28a::m(int a) { f(a); return this; }

extern void __cdecl f43(int);
struct P43 { char pad[32]; int d; int g(); int m(); };
int P43::m() { if (d) f43(d); return g(); }

struct P17a { char pad[12]; int d; int m(); };
int P17a::m() { return d; }

struct P28b { void f(char); void *m(char); };
void *P28b::m(char a) { f(a); return this; }

struct P17b { int pad; int d; int m(); };
int P17b::m() { return d; }

struct P29 { unsigned char b; bool m(); };
bool P29::m() { return b != 255; }

extern int __cdecl g10();
int __cdecl p10() { return g10(); }

struct P17c { char b; void m(); };
void P17c::m() { b = -1; }

struct P20 { int d; void m(); };
void P20::m() { d = 0; }

struct P18 { char pad[2]; unsigned short w; unsigned short m(); };
unsigned short P18::m() { return w; }
