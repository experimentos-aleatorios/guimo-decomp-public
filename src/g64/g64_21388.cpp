extern "C" {
extern void g_a750(void *);
extern int g_a790(void *);
extern int g_15240(void *);
extern void g_12a70(void *);
extern int g_8512c;
extern int g_7512c[];
}

struct T {
    char pad0[0x34];
    unsigned short f34;
    char pad36[0x4c - 0x36];
    unsigned short f4c;
    char pad4e[0xa4 - 0x4e];
    int fa4;
    char pada8[0x1cc - 0xa8];
    int f1cc;
    int f1d0;
    int f1d4;
    int f1d8;
    int f1dc;
    char pad1e0[0x260 - 0x1e0];
    int f260;
    char pad264[0x2a8 - 0x264];
    int f2a8;
};

extern "C" void t_21388(T *b)
{
    if (b->f1d4 > 0 && b->fa4 == 3)
        b->fa4 = 4;

    if (b->f1cc > 0)
        g_a750(b);

    if (b->f1d8 > 0) {
        if (g_a790(b) == 0 && b->f260 == 0)
            b->f260 = 1;
        else
            b->f260 = 0;
    } else if (b->fa4 == 2) {
        b->fa4 = 1;
    }

    if (b->f1dc > 0 && g_15240(b) == 1) {
        if (b->f2a8 == 1) {
            int n = (unsigned short)(b->f34 >> 2);
            b->f4c = (g_8512c <= 0x3fff) ? (g_7512c[g_8512c++] % n + 1)
                                         : (g_8512c = 0, g_7512c[0] % n + 1);
            b->f2a8 = 0;
        } else {
            b->f2a8 = 1;
        }
    }

    if (b->f1d0 > 0 && b->fa4 != 3)
        g_12a70(b);

    b->f1cc = 0;
    b->f1d0 = 0;
    b->f1d4 = 0;
    b->f1d8 = 0;
    b->f1dc = 0;
}

__asm__(".align 4\n");
