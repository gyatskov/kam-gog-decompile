struct W0 {
    unsigned short v;
    bool neFFFF();
    void setFFFF();
};
bool W0::neFFFF() { return v != 0xFFFF; }
void W0::setFFFF() { v = 0xFFFF; }

struct W18 {
    char pad[0x18];
    unsigned short v;
    bool ne0();
};
bool W18::ne0() { return v != 0; }

struct B36 {
    char pad[0x36];
    char v;
    void set(char c);
};
void B36::set(char c) { v = c; }

struct B37 {
    char pad[0x37];
    char v;
    void set(char c);
};
void B37::set(char c) { v = c; }

struct B5 {
    char pad[5];
    unsigned char v;
    void setFF();
    bool neFF();
};
void B5::setFF() { v = 0xFF; }
bool B5::neFF() { return v != 0xFF; }

struct B11 {
    char pad[0xb];
    unsigned char v;
    bool neFF();
};
bool B11::neFF() { return v != 0xFF; }

struct BAA {
    char pad[0xaa];
    unsigned char v;
    unsigned char get();
};
unsigned char BAA::get() { return v; }

struct BAB {
    char pad[0xab];
    unsigned char v;
    unsigned char get();
};
unsigned char BAB::get() { return v; }

struct M4 {
    void m(int, int, int, int);
    void c4();
    void ca();
    void cc();
};
void M4::m(int, int, int, int) {}
void M4::c4() { m(4, 0, 0, 0); }
void M4::ca() { m(0xa, 0, 0, 0); }
void M4::cc() { m(0xc, 0, 0, 0); }
