void fn1_49F(void*, int*, int, int, int, int, int);
void fn2_49F(void*, int);
void f49FBD9(int a1, int a2) { char buf[12]; fn1_49F(buf, &a2, a2, 0, 0, 0, 0); fn2_49F(buf, a1); }
void f49FC34(int a1, int a2) { char buf[12]; fn1_49F(buf, &a2, a2, 0, 0, 0, 0); fn2_49F(buf, a1); }
void fnW(int, int, int);
static int g49FB; void fnP(int, int, int*);
void f49FB33(int a1, int a2) { fnP(a1, a2, &g49FB); }
void f49FB49(int a1, int a2) { fnP(a1, a2, &g49FB); }
void f4A0B10(int a1) { fnW(a1, 0x107, 1); }
void f4A0B38(int a1) { fnW(a1, 0x117, 3); }
void f49C6FB() { fnW(0, 0, 1); }
void f49C70A() { fnW(0, 1, 1); }
void f4A0B24(int a1) { fnW(a1, 0x103, 1); }
void f4A0B4C(int a1) { fnW(a1, 0x157, 3); }
void f49C6D9(int a1) { fnW(a1, 0, 0); }
void f49C6EA(int a1) { fnW(a1, 1, 0); }
void f4A0AEE(int a1) { fnW(a1, 0, 3); }
void f4A0AFF(int a1) { fnW(a1, 0, 2); }
void f4A0B60(int a1) { fnW(a1, 0x10, 2); }
void f4A0B71(int a1) { fnW(a1, 0, 4); }
void f4A0B82(int a1) { fnW(a1, 0, 8); }
void fnW4(int, int, int, int);
void f4A0FEF(int a1, int a2, int a3) { fnW4(a1, a2, a3, 0); }
int fnR();
int f49C50A() { return fnR() + 0xc; }
int f4A169D() { return fnR() + 0x54; }
int f49C501() { return fnR() + 8; }
void fnV(int);
void f49C7BE() { fnV(0xd); }
void f49C7C7() { fnV(0xd); }
void f4A3710() { fnV(1); }
static int gArg49E, gRes49E; static int (__stdcall *gFnA49E)(int*);
void f49EF2D() { gRes49E = gFnA49E(&gArg49E); }
static int gVal49E; static void (__stdcall *gFnB49E)(int);
void f49EF3E() { gFnB49E(gVal49E); }
