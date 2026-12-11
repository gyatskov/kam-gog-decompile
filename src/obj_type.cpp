#include "types.h"
void Obj::setPos(int a2, int a3)
{
    x = a2 - 2;
    y = a3 - 2;
}
void Obj::setFull(int a2, int a3, char a4, char a5)
{
    x = a2 - 2;
    y = a3 - 2;
    kind = a4;
    f1 = a5;
}
void Obj::setBytes(char a2, char a3)
{
    kind = a2;
    f1 = a3;
}
bool Obj::isKind11()
{
    return kind == 11;
}
