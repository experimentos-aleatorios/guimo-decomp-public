typedef unsigned char u8;
typedef unsigned int u32;

struct guimo_pad4 {
    u8 f1f4, f1f5, f1f6, f1f7;
};

struct guimo_bank {
    char pad000[0x1f4];
    struct guimo_pad4 p[1];
};

struct Obj {
    char pad00[0x40];
    u32 f40;
    u32 f44;
    char pad48[0x18];
    struct guimo_bank *f60;
    int f64;
    int f68;
    char pad6c[0x30];
    int f9c;
    int fa0;
    int fa4;
    int fa8;
    struct Obj *fac;
    int fb0;
    int fb4;
    char padb8[0x10];
    u8 fc8;
    u8 fc9;
    char padca[0x1ac - 0xca];
    int f1ac;
    char pad1b0[0x10];
    int f1c0;
};

extern "C" {
int g_150c0(void *);
int t_2bb34(struct Obj *p);
}

static inline void get_box(struct Obj *s, u32 *x1, u32 *y1, u32 *x2, u32 *y2)
{
    int w, r, h, b;
    *x1 = s->f40 + (s->f60->p[s->f68].f1f5 << 7);
    *y1 = s->f44 + ((s->f60->p[s->f68].f1f6 + s->f1ac) << 7);
    w = s->fc8;
    r = s->f60->p[s->f68].f1f4 + 1;
    *x2 = s->f40 + ((w - r) << 7);
    h = s->fc9;
    b = s->f60->p[s->f68].f1f7 + 1;
    *y2 = s->f44 + ((h - b) << 7);
}

int t_2bb34(struct Obj *p)
{
    u32 x1, y1, x2, y2;

    p->f64 = p->fa4;
    if (p->fb4 == 3)
        return 0;
    if (p->f1c0 == 1) {
        if (!g_150c0(p))
            return 0;
        p->f1c0 = 0;
    }
    if (p->fac->fa4 == 6)
        return 0;
    get_box(p->fac, &x1, &y1, &x2, &y2);
    p->f9c = p->fac->f9c;
    if (p->f9c == 3)
        p->f40 = (x1 + x2) >> 1;
    else
        p->f40 = ((x1 + x2) >> 1) - (p->fc8 << 7);
    p->f44 = y1 - (p->fc9 << 6);
    return 1;
}

__asm__(".align 4");
