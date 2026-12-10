extern void del(void *p);
struct A {
    void dtor();
    void *sdd(int flags);
};
struct B {
    void dtor();
    void *sdd(int flags);
};
void *A::sdd(int flags)
{
    dtor();
    if (flags & 1)
        del(this);
    return this;
}
void *B::sdd(int flags)
{
    dtor();
    if (flags & 1)
        del(this);
    return this;
}
