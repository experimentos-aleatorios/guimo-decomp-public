extern "C" {
extern void g_16410(void *);
extern int g_109a0(void *);
extern int g_150c0(void *);
extern void g_9900(void *, int, void *);
extern int g_15f30(void *, int, int);
extern void g_9740(void *, void *, int, int, int, int);
extern void g_2c9f4(void *);
extern void g_49840(void *, void *, unsigned short, unsigned short, int);
extern void g_4be20(void *, const char *);
extern void g_2e084(void);
extern int g_8512c;
extern int g_7512c[];
}

#define RAND_12C() ((g_8512c <= 0x3fff) ? g_7512c[g_8512c++] : (g_8512c = 0, g_7512c[0]))

struct BaseObj {
    char pad[0x1bc];
    BaseObj(void *f14, int f4, int f8, int fc, int f10) {
        g_9740(this, f14, f4, f8, fc, f10);
    }
};

struct Sub : BaseObj {
    void *f1bc;
    int f1c0;
    Sub(void *f14, int f4, int f8, int fc, int f10)
        : BaseObj(f14, f4, f8, fc, f10) {
        f1bc = (void *)g_2e084;
        g_2c9f4(this);
    }
};

struct B60Item {
    unsigned char x0;
    unsigned char x1;
    unsigned char x2;
    unsigned char x3;
};

struct B60 {
    char pad[0x1f4];
    B60Item p[1];
};

struct T {
    int f0;
    int f4;
    void *f8;
    int fc;
    int f10;
    void *f14;
    char pad18[0x4];
    T *f1c;
    int f20;
    int f24;
    char pad28[0x8];
    int f30;
    char pad34[2];
    unsigned short f36;
    unsigned short f38;
    unsigned short f3a;
    unsigned short f3c;
    unsigned char f3e;
    char pad3f;
    unsigned int f40;
    int f44;
    int f48;
    char pad4c[0x6];
    unsigned short f52;
    int f54;
    int f58;
    void **f5c;
    B60 *b60;
    int f64;
    int f68;
    char pad6c[0x30];
    int f9c;
    int fa0;
    int fa4;
    char pada8[0x4];
    T *fac;
    char padb0[0x4];
    int fb4;
    char padb8[0x10];
    unsigned char fc8;
    unsigned char fc9;
    char padca[0x22];
    int fec;
    int ff0;
    char padf4[0xb8];
    int f1ac;
    char pad1b0[0xc];
    void *f1bc;
    int f1c0;
    int f1c4;
    int f1c8;
};

static inline void edges(T *m, unsigned int *x0, unsigned int *y0, unsigned int *x1, unsigned int *y1)
{
    *x0 = (m->b60->p[m->f68].x1 << 7) + m->f40;
    *y0 = ((m->b60->p[m->f68].x2 + m->f1ac) << 7) + m->f44;
    *x1 = (((m->fc8 - 1) - m->b60->p[m->f68].x0) << 7) + m->f40;
    *y1 = (((m->fc9 - 1) - m->b60->p[m->f68].x3) << 7) + m->f44;
}

extern "C" void t_3ee5c(T *b)
{
    int v;
    b->f24 = 0x56;
    b->f1c0 = 1;
    b->f20 = 2;
    v = *(int *)(*(char **)((char *)b->f14 + 0x1f5e8) + 0x14);
    if (v >= 0) {
        if (v > 1) {
            if (v <= 3)
                b->f30 = 3;
        } else {
            b->f30 = 6;
        }
    }
    b->f36 = 0x3200;
    b->f38 = 1;
    b->f3a = 0x280;
    b->f3c = 0x100;
    b->f3e = 0;
    b->f9c = 3;
    b->fa0 = 1;
    b->fa4 = 5;
    b->fec = 0;
    b->f1c4 = 0xe100;
    b->f1c8 = 0x100 - RAND_12C() % 512;
}

extern "C" int t_3ef60(T *b)
{
    int m;
    unsigned int ax0, ay0, ax1, ay1;
    unsigned int cx0, cy0, cx1, cy1;

    b->f64 = b->fa4;
    if (b->ff0 != 0)
        return 1;
    if (b->fb4 == 3)
        return 0;

    if (**(int **)((char *)b->f14 + 0x1f5e8) == 2 && RAND_12C() % 6 == 0) {
        Sub *o = new Sub(b->f14, b->f4, (int)b->f8, b->fc, b->f10);
        if (b->f9c == 3) {
            g_49840(b->f14,
                    o,
                    (unsigned short)((b->f40 >> 7) - 8),
                    (unsigned short)(((unsigned int)b->f44 >> 7) - 2),
                    1);
        } else {
            g_49840(b->f14,
                    o,
                    (unsigned short)((b->f40 >> 7) + b->fc8),
                    (unsigned short)(((unsigned int)b->f44 >> 7) - 2),
                    1);
        }
    }

    if (b->f1c0 != 1) {
        if (g_109a0(b) == 0 || b->f1c4 <= 0) {
            b->fa4 = 6;
        } else {
            int i, t;
            b->f1c4 -= b->f52;
            i = b->f44 + b->f1c8;
            if (i >= 0 && (i >> 7) < (*(unsigned short *)((char *)b->f8 + 0x62a) << 4))
                b->f44 = i;
            t = b->f1c8;
            if (t != 0) {
                if (t < 0)
                    b->f1c8 = t + 6;
                else
                    b->f1c8 = t - 6;
            }
            if (b->f3a > b->f52)
                b->f52 += 6;
        }
    } else {
        b->f1c0 = 0;
        b->f52 = 0x100;
        if (*(int *)((char *)b->f14 + 0x16f4) == 0x14 && b->f1c->f20 == 0)
            g_4be20(b->f14, "That's funny!");
    }

    if (b->fa4 == 6) {
        g_16410(b);
        return 1;
    }

    if (g_150c0(b) == 1) {
        if (b->fac->f20 == 2)
            return 1;
        if (b->fac->f20 == 1 && b->fac->f48 < 0)
            return 1;
        if (b->fac == b->f1c)
            return 1;

        if (b->f9c == 0) {
            edges(b->f1c, &ax0, &ay0, &ax1, &ay1);
            edges(b->fac, &cx0, &cy0, &cx1, &cy1);
            if (((ay0 + ay1) >> 1) <= cy0) {
                g_9900(b, 3, b->fac);
                m = 0;
            } else {
                g_9900(b, 1, b->fac);
                m = 0;
            }
        } else {
            edges(b->f1c, &ax0, &ay0, &ax1, &ay1);
            edges(b->fac, &cx0, &cy0, &cx1, &cy1);
            if (((ay0 + ay1) >> 1) <= cy0) {
                g_9900(b, 2, b->fac);
                m = 3;
            } else {
                g_9900(b, 0, b->fac);
                m = 3;
            }
        }

        if (g_15f30(b->fac, b->f48, m) == 1)
            b->f1c->f58 += b->f48;
        else
            b->fec = 1;

        b->fa4 = 6;
    }
    return 1;
}
