#pragma once
#pragma pack(1)
struct Obj {
    unsigned char kind;
    char f1;
    int x;
    int y;
    void setPos(int a2, int a3);
    void setFull(int a2, int a3, char a4, char a5);
    void setBytes(char a2, char a3);
    bool isKind11();
};
#pragma pack()
