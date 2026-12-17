extern "C" {
extern int g_9940(void *);
extern int g_11b60(void *);
extern int g_a790(void *);
extern void g_9740(void *, void *, void *, void *, int, int);
extern void g_3d4cc(void *);
extern void g_49840(void *, void *, unsigned short, unsigned short, int);
extern void g_4186c(void);
}

struct BaseObj {
    char pad[0x1bc];
    BaseObj(void *f14, void *f4, void *f8, int fc, int f10) {
        g_9740(this, f14, f4, f8, fc, f10);
    }
};

struct Sub : BaseObj {
    void *f1bc;
    int f1c0;
    Sub(void *f14, void *f4, void *f8, int fc, int f10)
        : BaseObj(f14, f4, f8, fc, f10) {
        f1bc = (void *)g_4186c;
        g_3d4cc(this);
    }
};

struct T {
    int f0;
    void *f4;
    void *f8;
    int fc;
    int f10;
    void *f14;
    char pad18[0x4];
    T *f1c;
    char pad20[0x20];
    unsigned int f40;
    unsigned int f44;
    char pad48[0x54];
    int f9c;
    char pada0[0x4];
    int fa4;
    char pada8[0x20];
    unsigned char fc8;
    unsigned char fc9;
    char padca[0xf6];
    int f1c0;
    int f1c4;
};

extern "C" int t_3db5c(T *b)
{
    if (!g_9940(b))
        return 0;

    if (b->fa4 == 4) {
        if (!g_11b60(b))
            b->fa4 = 2;
    }

    if (b->fa4 == 2) {
        if (g_a790(b) != 1)
            return 0;

        if (b->f1c0 == 0) {
            b->f1c0 = 10;
            Sub *o = new Sub(b->f14, b->f4, b->f8, b->fc, b->f10);
            ((T *)o)->f1c = b->f1c;
            g_49840(b->f14, o,
                    (unsigned short)((b->f40 >> 7) + (b->fc8 >> 1)),
                    (unsigned short)((b->f44 >> 7) + (unsigned short)(b->fc9 - 79)),
                    b->f9c);
            if (++b->f1c4 > 6)
                return 0;
        } else {
            b->f1c0--;
        }

        if (b->fa4 != 2)
            return 0;
    }

    return 1;
}
