extern "C" {
extern void g_9740(void *, void *, void *, int, int, int);
extern void g_2cf34(void *);
extern void g_49840(void *, void *, unsigned short, unsigned short, int);
extern int g_1d114(void *);
extern void g_2e064(void);
}

struct BaseObj {
    char pad0[0x1c];
    void *f1c;
    char pad20[0x19c];
    void *f1bc;
    BaseObj(void *f14, void *f4, void *f8, int fc, int f10) {
        g_9740(this, f14, f4, f8, fc, f10);
    }
};

struct Sub : BaseObj {
    int f1c0;
    Sub(void *f14, void *f4, void *f8, int fc, int f10)
        : BaseObj(f14, f4, f8, fc, f10) {
        f1bc = (void *)g_2e064;
        g_2cf34(this);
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
    char pad48[0x28];
    int f70;
    char pad74[0x14];
    int f88;
    char pad8c[0x10];
    int f9c;
};

extern "C" int t_257d8(T *self)
{
    if (self->f88 == 5 && self->f70 == 1) {
        Sub *o = new Sub(self->f14, self->f4, self->f8, self->fc, self->f10);
        o->f1c = self;
        if (self->f9c == 3) {
            g_49840(self->f14,
                    o,
                    (unsigned short)((self->f40 >> 7) + 0x1b),
                    (unsigned short)((self->f44 >> 7) + 0x30),
                    3);
        } else {
            g_49840(self->f14,
                    o,
                    (unsigned short)((self->f40 >> 7) + 0x0d),
                    (unsigned short)((self->f44 >> 7) + 0x30),
                    0);
        }

        o = new Sub(self->f14, self->f4, self->f8, self->fc, self->f10);
        o->f1c = self;
        if (self->f9c == 3) {
            g_49840(self->f14,
                    o,
                    (unsigned short)((self->f40 >> 7) + 0x13),
                    (unsigned short)((self->f44 >> 7) + 0x30),
                    3);
        } else {
            g_49840(self->f14,
                    o,
                    (unsigned short)((self->f40 >> 7) + 0x15),
                    (unsigned short)((self->f44 >> 7) + 0x30),
                    0);
        }
    }

    if (g_1d114(self) == 1)
        return 1;
    return 0;
}

__asm__(".align 4");
