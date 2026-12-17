extern "C" {
int g_98c0(void *, int);
void g_4be20(void *, const char *);
void g_165f0(void *, void *);
}

struct Frame {
    unsigned char x0, x1, x2, x3;
};

struct B60 {
    unsigned char pad[0x1f4];
    struct Frame p[1];
    unsigned char pad1f8[0x3fc - 0x1f8];
    unsigned char f3fc;     /* 0x3fc */
    unsigned char f3fd;     /* 0x3fd */
};

struct Obj {
    unsigned char pad0[0x14];
    void *f14;              /* 0x14 */
    unsigned char pad18[0x20 - 0x18];
    int f20;                /* 0x20 */
    unsigned char pad24[0x40 - 0x24];
    unsigned int x40;       /* 0x40 */
    unsigned int x44;       /* 0x44 */
    unsigned char pad48[0x52 - 0x48];
    unsigned short f52;     /* 0x52 */
    unsigned char pad54[0x5c - 0x54];
    void *f5c;              /* 0x5c */
    struct B60 *b60;        /* 0x60 */
    int x64;                /* 0x64 */
    int frame68;            /* 0x68 */
    unsigned char pad6c[0xa4 - 0x6c];
    int fa4;                /* 0xa4 */
    unsigned char padA8[0xac - 0xa8];
    struct Obj *fac;        /* 0xac */
    unsigned char padB0[0xc8 - 0xb0];
    unsigned char c8;       /* 0xc8 */
    unsigned char c9;       /* 0xc9 */
    unsigned char padCA[0x174 - 0xca];
    int f174;               /* 0x174 */
    unsigned char pad178[0x1ac - 0x178];
    unsigned int x1ac;      /* 0x1ac */
    unsigned char pad1b0[0x1c8 - 0x1b0];
    int f1c8;               /* 0x1c8 */
};

static inline void l_1aee0(struct Obj *b, unsigned int *o1, unsigned int *o2, unsigned int *o3, unsigned int *o4)
{
    *o1 = (b->b60->p[b->frame68].x1 << 7) + b->x40;
    *o2 = ((b->b60->p[b->frame68].x2 + b->x1ac) << 7) + b->x44;
    *o3 = (((b->c8 - 1) - b->b60->p[b->frame68].x0) << 7) + b->x40;
    *o4 = (((b->c9 - 1) - b->b60->p[b->frame68].x3) << 7) + b->x44;
}

extern "C" void t_32948(struct Obj *s)
{
    unsigned int x1, y1, x2, y2;
    unsigned int left, top, right, bottom;
    unsigned int mid, h;

    if (s->fac->f20 == 2)
        return;
    if (s->f52 == 0) {
        if (s->fac->f20 != 0)
            return;
        if (g_98c0(s->fac, 0xd) != 1) {
            g_4be20(s->f14, "It's locked!");
            return;
        }
        s->f52 = 0x80;
        s->fac->f174 = 0xc8;
        g_165f0(s, *(void **)s->f5c);
    }

    l_1aee0(s, &left, &top, &right, &bottom);
    l_1aee0(s->fac, &x1, &y1, &x2, &y2);

    x1 += (s->fac->b60->f3fc >> 2) << 7;
    x2 -= (s->fac->b60->f3fc >> 2) << 7;

    if ((x2 >> 7) < (left >> 7))
        return;
    if ((x1 >> 7) > (right >> 7))
        return;

    mid = s->fac->x44 >> 7;
    h = s->fac->b60->f3fd;
    if ((mid + h) >= ((top >> 7) - 1) && (mid + h) < ((bottom >> 7) - 1)) {
        s->fac->x44 = s->x44 - (h << 7);
        return;
    }

    if ((s->fac->x44 >> 7) < (top >> 7))
        return;
    if (s->f1c8 != 1)
        return;
    s->fa4 = 3;
    s->f1c8 = 0;
}
