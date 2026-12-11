struct S48BC50 { void SetRectBounds(int, int, int, int); S48BC50* f(); };
S48BC50* S48BC50::f() { SetRectBounds(0, 0, 0, 0); return this; }

static int gA4848C2;
static char gB4848C2;
char f4848C2() { if (!gA4848C2) gB4848C2 = 1; return 1; }

static int t488260;
struct S488260 { void ConnectToGameNet(void*); int f(); };
int S488260::f() { ConnectToGameNet(&t488260); return 0; }

static unsigned char gFlag484BD1;
struct S484BD1 { void h(); void f(); };
void S484BD1::f() { if (gFlag484BD1) h(); gFlag484BD1 = 0; }
