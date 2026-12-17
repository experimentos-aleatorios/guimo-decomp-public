extern "C" {
extern int g_9940(void *);
extern void g_9740(void *, void *, void *, void *, int, int);
extern void g_2e0e4(void);
extern void g_2bcb4(void *);
extern void g_49840(void *, void *, unsigned short, unsigned short, int);
extern int g_14aa0(void *);
extern void g_15240(void *);
}

struct BaseObj {
    char pad[0x1bc];
    BaseObj(void *f14, void *f4, void *f8, int fc, int f10) {
        g_9740(this, f14, f4, f8, fc, f10);
    }
};

struct Sub : BaseObj {
    void *f1bc;
    Sub(void *f14, void *f4, void *f8, int fc, int f10)
        : BaseObj(f14, f4, f8, fc, f10) {
        f1bc = (void *)g_2e0e4;
        g_2bcb4(this);
    }
};

struct T {
    int f0;
    void *f4;
    void *f8;
    int fc;
    int f10;
    void *f14;
    char pad18[0x20 - 0x18];
    int f20;
    char pad24[0x40 - 0x24];
    unsigned int f40;
    unsigned int f44;
    char pad48[0x9c - 0x48];
    int f9c;
    int fa0;
    int fa4;
    int fa8;
    T *fac;
    char padb0[0x1c4 - 0xb0];
    int f1c4;
    char pad1c8[0x2a8 - 0x1c8];
    int f2a8;
};

extern "C" int t_22f48(T *p)
{
    if (!g_9940(p))
        return 0;

    if (p->fa4 == 6) {
        if (p->f2a8 == 1) {
            p->f2a8 = 0;
            Sub *o = new Sub(p->f14, p->f4, p->f8, p->fc, p->f10);
            g_49840(p->f14, o, (unsigned short)(p->f40 >> 7), (unsigned short)((p->f44 >> 7) - 0x22), p->f9c);
        }
        return 1;
    }

    int r = g_14aa0(p);
    if (r == 1 || r == 4 || r == 5) {
        if (p->f1c4 == p->fac->f20 || p->fac->f20 == 0)
            g_15240(p);
    }
    return 1;
}

__asm__(".align 4\n");
