extern "C" {
extern void g_a750(void *);
extern int g_a790(void *);
extern int g_15240(void *);
extern void g_9740(void *, void *, void *, void *, int, int);
extern void g_2e044(void);
extern void g_2d434(void *);
extern void g_49840(void *, void *, unsigned short, unsigned short, int);
extern void g_12a70(void *);
}

struct BaseObj {
    char pad[0x1bc];
    BaseObj(void *f14, void *f4, void *f8, int fc, int f10) {
        g_9740(this, f14, f4, f8, fc, f10);
    }
};

struct Sub : BaseObj {
    void *f1bc;
    char pad1c0[0x1c4 - 0x1c0];
    Sub(void *f14, void *f4, void *f8, int fc, int f10)
        : BaseObj(f14, f4, f8, fc, f10) {
        f1bc = (void *)g_2e044;
        g_2d434(this);
    }
};

struct T {
    int f0;
    void *f4;
    void *f8;
    int fc;
    int f10;
    void *f14;
    char pad18[0x28];
    unsigned int f40;
    unsigned int f44;
    char pad48[0x54];
    int f9c;
    int fa0;
    int fa4;
    char pada8[0x124];
    int f1cc;
    int f1d0;
    int f1d4;
    int f1d8;
    int f1dc;
    char pad1e0[0x80];
    int f260;
};

extern "C" void t_216b8(T *b)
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
        Sub *o = new Sub(b->f14, b->f4, b->f8, b->fc, b->f10);
        if (b->f9c == 3)
            g_49840(b->f14, o, (unsigned short)((b->f40 >> 7) + 8), (unsigned short)((b->f44 >> 7) + 0x1b), 3);
        else
            g_49840(b->f14, o, (unsigned short)((b->f40 >> 7) + 0x23), (unsigned short)((b->f44 >> 7) + 0x1b), 0);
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
