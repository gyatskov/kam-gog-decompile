struct C {
    int c402C1B();
    int c402658();
    char m40B2A4(unsigned char a2);
};
extern unsigned char byte_4BBEA8[];
char C::m40B2A4(unsigned char a2)
{
    unsigned short i;
    int v6;
    v6 = c402C1B();
    if (!c402658())
    {
        for (i = 0; i < 2; ++i)
        {
            if (a2 == byte_4BBEA8[i])
                return *((unsigned char *)this + i + 21);
        }
    }
    else
    {
        for (i = 0; i < 4; ++i)
        {
            if (*(unsigned char *)(v6 + i + 1638) == a2)
                return *((unsigned char *)this + i + 14);
        }
    }
    return 0;
}
