extern "C" void f0(void*);
extern "C" int f1(const char*);
extern "C" void* f2(unsigned int);
extern "C" void f3(void*, const char*);

struct P103 {
    char pad[0x20];
    void* p;
    void g();
    void set(char* s);
};
void P103::g() {}
void P103::set(char* s) {
    if (p) f0(p);
    p = f2(f1(s) + 1);
    if (p) f3(p, s);
    g();
}

struct L95 {
    int a, b;
    L95(int);
    ~L95();
};
struct P95 {
    void method(L95*);
    P95(int);
};
L95::L95(int) {}
L95::~L95() {}
void P95::method(L95*) {}
P95::P95(int x) {
    L95 tmp(x);
    method(&tmp);
}

typedef void (*FN)();
void fp0() {}
void fp1() {}
struct P64 {
    int f1(int);
    void g(FN);
    void h(FN);
    int go(int a);
};
int P64::f1(int) { return 0; }
void P64::g(FN) {}
void P64::h(FN) {}
int P64::go(int a) {
    if (!f1(a)) return 0;
    g(fp0);
    h(fp1);
    return 1;
}
