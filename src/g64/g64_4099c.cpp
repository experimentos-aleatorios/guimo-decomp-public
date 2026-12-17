extern "C" {
extern void g_9740(void *, void *, int, int, int, int);
extern void g_40a4c(void *);
extern void g_49840(void *, void *, unsigned short, unsigned short, int);
extern void g_417ec(void);
}

struct BaseObj {
    char pad0[0x1c];
    void *f1c;
    char pad20[0x19c];
    BaseObj(void *f14, int f4, int f8, int fc, int f10) {
        g_9740(this, f14, f4, f8, fc, f10);
    }
};

struct Sub : BaseObj {
    void *f1bc;
    int f1c0;
    int f1c4;
    Sub(void *f14, int f4, int f8, int fc, int f10)
        : BaseObj(f14, f4, f8, fc, f10) {
        f1bc = (void *)g_417ec;
        g_40a4c(this);
    }
};

struct T {
    char pad0[0x4];
    int f4;
    int f8;
    int fc;
    int f10;
    void *f14;
    char pad18[0x4];
    void *f1c;
    char pad20[0x20];
    unsigned int f40;
    unsigned int f44;
    char pad48[0x54];
    int f9c;
};

extern "C" void t_4099c(T *b)
{
    Sub *s = new Sub(b->f14, b->f4, b->f8, b->fc, b->f10);
    s->f1c = b->f1c;
    g_49840(b->f14,
            s,
            (unsigned short)((b->f40 >> 7) + 4),
            (unsigned short)((b->f44 >> 7) - 16),
            b->f9c);
}

__asm__(".align 4");
