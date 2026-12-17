extern "C" {
extern int g_9940(void *);
extern void g_9740(void *, void *, void *, void *, int, int);
extern void g_2e134(void);
extern void g_2b3a4(void *);
extern void g_1d5e4(void);
extern void g_1d3f4(void *);
extern void g_29090(void);
extern void g_29058(void);
extern void g_1f028(void *);
extern void g_2e124(void);
extern void g_2b494(void *);
extern void g_49840(void *, void *, int, int, int);
}

struct BaseObj {
    char pad[0x1bc];
    BaseObj() {}
    BaseObj(void *f14, void *f4, void *f8, int fc, int f10) {
        g_9740(this, f14, f4, f8, fc, f10);
    }
};

struct SubA : BaseObj {
    void *f1bc;
    SubA(void *f14, void *f4, void *f8, int fc, int f10)
        : BaseObj(f14, f4, f8, fc, f10) {
        f1bc = (void *)g_2e134;
        g_2b3a4(this);
    }
};

struct Mid0 : BaseObj {
    void *f1bc;
    Mid0(void *f14, void *f4, void *f8, int fc, int f10) {
        g_9740(this, f14, f4, f8, fc, f10);
        f1bc = (void *)g_1d5e4;
    }
};

struct Mid1 : Mid0 {
    char pad1c0[0x2a4 - 0x1c0];
    Mid1(void *f14, void *f4, void *f8, int fc, int f10)
        : Mid0(f14, f4, f8, fc, f10) {
        g_1d3f4(this);
    }
};

struct Mid2 : Mid1 {
    int f2a4;
    Mid2(void *f14, void *f4, void *f8, int fc, int f10)
        : Mid1(f14, f4, f8, fc, f10) {
        f1bc = (void *)g_29090;
        f2a4 = 0;
    }
};

struct SubB : Mid2 {
    SubB(void *f14, void *f4, void *f8, int fc, int f10)
        : Mid2(f14, f4, f8, fc, f10) {
        f1bc = (void *)g_29058;
        g_1f028(this);
    }
};

struct SubC : BaseObj {
    void *f1bc;
    SubC(void *f14, void *f4, void *f8, int fc, int f10)
        : BaseObj(f14, f4, f8, fc, f10) {
        f1bc = (void *)g_2e124;
        g_2b494(this);
    }
};

struct T {
    int f0;
    void *f4;
    void *f8;
    int fc;
    int f10;
    void *f14;
    char pad18[0x1c];
    unsigned short f34;
    char pad36[0x12];
    int f48;
    unsigned short f4c;
    char pad4e[0x2a8 - 0x4e];
    int f2a8;
};

extern "C" int t_22b08(T *p)
{
    if (!g_9940(p))
        return 0;
    if (p->f4c != 0)
        return 1;
    p->f4c = p->f34;
    BaseObj *o;
    if (p->f2a8 == p->f48) {
        o = new SubA(p->f14, p->f4, p->f8, p->fc, p->f10);
    } else {
        p->f2a8 = p->f48;
        o = new SubB(p->f14, p->f4, p->f8, p->fc, p->f10);
    }
    g_49840(p->f14, o, 0x20, 0xb30, 3);
    SubC *o2 = new SubC(p->f14, p->f4, p->f8, p->fc, p->f10);
    g_49840(p->f14, o2, 0x94, 0x940, 3);
    return 1;
}

__asm__(".align 4\n");
