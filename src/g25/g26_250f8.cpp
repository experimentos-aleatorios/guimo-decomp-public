extern "C" {
extern int g_8512c;
extern int g_7512c[];
extern void g_9740(void *, void *, void *, int, int, int);
extern void g_1d3f4(void *);
extern void g_267a8(void *);
extern void g_49840(void *, void *, unsigned short, unsigned short, int);
extern int g_1d114(void *);
extern void g_19540(void *, int, int);
extern void g_1d5e4(void);
extern void g_29090(void);
extern void g_28d00(void);
}

#define RAND_12C() ((g_8512c <= 0x3fff) ? g_7512c[g_8512c++] : (g_8512c = 0, g_7512c[0]))

struct BaseObj {
    char pad[0x1bc];
    void *f1bc;
    BaseObj(void *f14, void *f4, void *f8, int fc, int f10) {
        g_9740(this, f14, f4, f8, fc, f10);
        f1bc = (void *)g_1d5e4;
    }
};

struct Mid1 : BaseObj {
    Mid1(void *f14, void *f4, void *f8, int fc, int f10)
        : BaseObj(f14, f4, f8, fc, f10) {
        g_1d3f4(this);
    }
};

struct SubBase : Mid1 {
    char pad1c0[0x2a4 - 0x1c0];
    int f2a4;
    SubBase(void *f14, void *f4, void *f8, int fc, int f10)
        : Mid1(f14, f4, f8, fc, f10) {
        f1bc = (void *)g_29090;
        f2a4 = 0;
    }
};

struct Sub : SubBase {
    int f2a8;
    Sub(void *f14, void *f4, void *f8, int fc, int f10)
        : SubBase(f14, f4, f8, fc, f10) {
        f1bc = (void *)g_28d00;
        g_267a8(this);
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
    void *f4;
    void *f8;
    int fc;
    int f10;
    void *f14;
    char pad18[0x8];
    int f20;
    char pad24[0x1c];
    unsigned int f40;
    unsigned int f44;
    char pad48[0x18];
    B60 *b60;
    int f64;
    int f68;
    char pad6c[0x30];
    int f9c;
    int fa0;
    int fa4;
    char pada8[0xc];
    int fb4;
    char padb8[0x10];
    unsigned char fc8;
    unsigned char fc9;
    char padca[0xca];
    int f194;
    int f198;
    char pad19c[0x10];
    int f1ac;
    char pad1b0[0xc];
    void *f1bc;
    int f1c0;
    char pad1c4[0x8];
    int f1cc;
    int f1d0;
    int f1d4;
    int f1d8;
    int f1dc;
    char pad1e0[0x8];
    int f1e8;
    T *f1ec;
    char pad1f0[0x10];
    int f200;
    char pad204[0x20];
    int f224;
    int f228;
    char pad22c[0x4];
    int f230;
    int f234;
    int f238;
    int f23c;
    char pad240[0x8];
    unsigned int f248;
    int f24c;
    char pad250[0x4];
    int f254;
    char pad258[0x8];
    int f260;
    char pad264[0x44];
    int f2a8;
    int f2ac;
    int f2b0;
};

struct Rect {
    unsigned int y1, x1, y0, x0;
};

static inline void edges(T *m, Rect *r)
{
    r->x0 = (m->b60->p[m->f68].x1 << 7) + m->f40;
    r->y0 = ((m->b60->p[m->f68].x2 + m->f1ac) << 7) + m->f44;
    r->x1 = (((m->fc8 - 1) - m->b60->p[m->f68].x0) << 7) + m->f40;
    r->y1 = m->f44 + (((m->fc9 - 1) - m->b60->p[m->f68].x3) << 7);
}

extern "C" void t_250f8(T *b60)
{
    if (b60->f2ac == 1 && b60->f2b0 <= 9) {
        b60->f2b0++;
        b60->f1cc -= 3;
        b60->f1d0 -= 3;
        b60->f1d4 -= 3;
        b60->f1d8 -= 3;
        b60->f1dc -= 3;
    } else {
        b60->f2b0 = 0;
        b60->f2ac = 0;
    }

    if (b60->f44 > b60->f248 + 0x1000) {
        b60->f24c = 0;
    } else if (b60->f44 < b60->f248 - 0x1000) {
        b60->f24c = 2;
    } else {
        b60->f24c = 1;
    }

    if (b60->f200 == 1 && b60->f254 == 0 && (b60->f1ec->f20 == 0 || b60->f1ec->f20 == 5)) {
        if (RAND_12C() % 5 == 0) {
            Sub *o = new Sub(b60->f14, b60->f4, b60->f8, b60->fc, b60->f10);
            g_49840(b60->f14,
                    o,
                    (unsigned short)(b60->f40 >> 7),
                    (unsigned short)(b60->f44 >> 7),
                    b60->f9c);
        } else if (!((unsigned)RAND_12C() % 2)) {
            switch (RAND_12C() % 6) {
            case 0: b60->f194 = 0x32800; b60->f198 = 0x35c00; break;
            case 1: b60->f194 = 0x2d000; b60->f198 = 0x2a800; break;
            case 2: b60->f194 = 0x37800; b60->f198 = 0x2c000; break;
            case 3: b60->f194 = 0x2a800; b60->f198 = 0x2f800; break;
            case 4: b60->f194 = 0x3d000; b60->f198 = 0x2d000; break;
            default: b60->f194 = 0x31800; b60->f198 = 0x35800; break;
            }
            b60->f2a8 = 1;
        }
        b60->f2ac = 1;
        b60->f248 = b60->f44;
        b60->f1e8 = b60->f1ec->fa4;
        if (b60->f1c0 == 0)
            b60->f234 = *(int *)((char *)b60->f14 + 0x1f5c4);
        b60->f238 = 0;
        b60->fb4 = 0;
        b60->f230 = 1;
        if (b60->f9c == 0) {
            b60->f224 = 3;
            b60->f228 = 2;
        } else {
            b60->f224 = 2;
            b60->f228 = 3;
        }
        if (b60->f1e8 != 4 && b60->fa4 == 4 && b60->f23c == 0) {
            b60->f228 = 0;
        }
        if (b60->f1e8 == 4 && b60->fa4 != 4 && b60->f23c == 0) {
            Rect c, a;
            edges(b60, &c);
            edges(b60->f1ec, &a);
            if (a.y1 - 0x800 > c.y1)
                b60->f228 = 1;
        }
        b60->f1cc += 3;
    } else {
        b60->f2ac = 0;
        if (b60->f24c == 0) {
            b60->f228 = 0;
        } else if (b60->f24c == 2) {
            b60->f228 = 1;
        }
    }
    if (b60->f260 == 1 && b60->fa4 == 2) {
        b60->f1cc += 3;
    }
}

extern "C" int t_256b8(T *b60)
{
    if (g_1d114(b60) == 1) {
        if (b60->f2a8 == 1) {
            g_19540(b60, 0, 0);
            b60->f2a8 = 0;
        }
        return 1;
    }
    return 0;
}
