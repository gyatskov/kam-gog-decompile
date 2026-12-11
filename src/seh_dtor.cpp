struct Base {
    virtual ~Base();
    void nf();
};

struct Derived : Base {
    virtual ~Derived();
};

Base::~Base() {}
void Base::nf() {}
Derived::~Derived() { nf(); }
