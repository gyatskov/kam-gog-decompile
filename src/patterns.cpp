struct P19 { int f(); int m(); };
int P19::m() { return f(); }

struct P11 { void m(); };
void P11::m() {}

struct P13T { int f(); };
int __cdecl p13wrap(P13T *p) { return p->f(); }

struct P13b { void m(int); };
void P13b::m(int) {}

struct P30 { int f(int); int m(unsigned short); };
int P30::m(unsigned short a) { return f(a); }

struct P27 { int f(); int g(); int m(); };
int P27::m() { f(); return g(); }

struct P25 { int f(int); int m(int); };
int P25::m(int a) { return f(a); }

struct P36 { void f(); void g(int); void *m(int); };
void *P36::m(int a) { f(); g(a); return this; }

struct P21 { char pad[32]; int d; void m(); };
void P21::m() { d = 0; }
