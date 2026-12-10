struct T { int c(); int m1(); int m2(); };
int T::m1() { int a; unsigned short b; a = c(); b = 2; return a + b; }
int T::m2() { unsigned short b; int a; a = c(); b = 2; return a + b; }
