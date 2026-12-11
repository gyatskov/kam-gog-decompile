int tr_ret1() { return 1; }

struct E {
    void m8(int, int);
    void m12(int, int, int);
    void m16(int, int, int, int);
};
void E::m8(int, int) {}
void E::m12(int, int, int) {}
void E::m16(int, int, int, int) {}

struct F {
    int g();
};
int F::g() { return 0; }

struct F2 {
    F2* h();
};
F2* F2::h() { return this; }
