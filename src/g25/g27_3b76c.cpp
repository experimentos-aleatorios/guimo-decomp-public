extern "C" {
extern void g_16410(void *);
extern int g_188b0(void *);
extern int g_18ef0(void *);
extern int g_17bb0(void *);
extern int g_109a0(void *);
extern int g_150c0(void *);
extern void g_9900(void *, int, void *);
extern int g_15f30(void *, int, int);

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    unsigned char x0, x1, x2, x3;
} Frame;

typedef struct {
    char pad[0x1f4];
    Frame p[1];
} B60;

typedef struct obj {
    char pad00[0x8];
    char *f8;                /* 0x8 */
    char pad0c[0x1c - 0xc];
    struct obj *f1c;         /* 0x1c */
    int f20;                 /* 0x20 */
    char pad24[0x3a - 0x24];
    unsigned short f3a;      /* 0x3a */
    char pad3c[0x40 - 0x3c];
    unsigned int f40;        /* 0x40 */
    unsigned int f44;        /* 0x44 */
    int f48;                 /* 0x48 */
    char pad4c[0x52 - 0x4c];
    unsigned short f52;      /* 0x52 */
    char pad54[0x58 - 0x54];
    int f58;                 /* 0x58 */
    char pad5c[0x60 - 0x5c];
    B60 *b60;                /* 0x60 */
    int f64;                 /* 0x64 */
    int f68;                 /* 0x68 */
    char pad6c[0x9c - 0x6c];
    int f9c;                 /* 0x9c */
    char pada0[0xa4 - 0xa0];
    int fa4;                 /* 0xa4 */
    char pada8[0xac - 0xa8];
    struct obj *fac;         /* 0xac */
    char padb0[0xb4 - 0xb0];
    int fb4;                 /* 0xb4 */
    char padb8[0xc8 - 0xb8];
    unsigned char fc8;       /* 0xc8 */
    unsigned char fc9;       /* 0xc9 */
    char padca[0xd4 - 0xca];
    int fd4;                 /* 0xd4 */
    unsigned int fd8;        /* 0xd8 */
    unsigned int fdc;        /* 0xdc */
    unsigned int fe0;        /* 0xe0 */
    unsigned int fe4;        /* 0xe4 */
    struct obj *fe8;         /* 0xe8 */
    int fec;                 /* 0xec */
    int ff0;                 /* 0xf0 */
    char padf4[0x1ac - 0xf4];
    int f1ac;                /* 0x1ac */
    char pad1b0[0x1c0 - 0x1b0];
    int f1c0;                /* 0x1c0 */
    struct obj *f1c4;        /* 0x1c4 */
    unsigned int f1c8;       /* 0x1c8 */
    unsigned int f1cc;       /* 0x1cc */
    int f1d0;                /* 0x1d0 */
} OBJ;

static inline int cellcheck(OBJ *p, u16 cx, u16 cy)
{
    char *b = p->f8;
    int idx;
    u8 f;
    int e;
    int cx0, cy0;

    idx = *(u16 *)(*(int *)(b + 0x624) +
                   ((cx >> 4) * 2) + ((cy >> 4) * *(u16 *)(b + 0x628) * 2));
    f = *(u8 *)(b + 0x3550 + idx);
    if (f & 1) {
        e = *(int *)(b + 0x634 + 4 * *(u8 *)(b + 0x670 + idx));
        cx0 = cx & 0xf;
        cy0 = (cy & 0xf) * 16;
        e += *(int *)(b + 0xfd0 + idx * 4);
        e += cx0;
        if (*(u8 *)(e + cy0) != 0)
            goto r1;
        if (f & 0x40)
            goto r1;
        goto r0;
    }
    goto r0;
r1:
    return 1;
r0:
    return 0;
}

static inline short pointcheck(OBJ *p, u16 cx, u16 cy)
{
    unsigned x, y, dc;
    short r;
    OBJ *a;
    B60 *b60;
    int frame68, map, c, d;

    if (p->fd4 != 1)
        goto C;
    x = cx;
    if (x << 7 < p->fd8 ||
        x << 7 > p->fe0)
        goto C;
    y = cy;
    if (y << 7 < (dc = p->fdc) ||
        y << 7 > p->fe4)
        goto C;
    a = p->fe8;
    b60 = a->b60;
    frame68 = a->f68;
    map = ((int *)b60)[frame68];
    c = (p->fd8 >> 7) - b60->p[frame68].x1;
    d = (dc >> 7) - b60->p[frame68].x2;
    if (*(u8 *)((x - c) + map + (y - d) * *(u16 *)map + 4) == 0) {
        r = cellcheck(p, cx, cy);
        goto test;
    }
    r = cellcheck(p, cx, cy);
    if ((char)r) r = 1;
    r = 1;
    goto test;
C:
    r = cellcheck(p, cx, cy);
test:
    return r;
}

static inline void edges(OBJ *m, unsigned int *x0, unsigned int *y0, unsigned int *x1, unsigned int *y1)
{
    *x0 = (m->b60->p[m->f68].x1 << 7) + m->f40;
    *y0 = ((m->b60->p[m->f68].x2 + m->f1ac) << 7) + m->f44;
    *x1 = (((m->fc8 - 1) - m->b60->p[m->f68].x0) << 7) + m->f40;
    *y1 = (((m->fc9 - 1) - m->b60->p[m->f68].x3) << 7) + m->f44;
}

int t_3b76c(OBJ *s)
{
    int i, j;
    int dx, dy;
    int u, d, r, l;
    int flag;
    int k;
    unsigned int tx0, ty0, tx1, ty1;
    unsigned int sx0, sy0, sx1, sy1;

    s->f64 = s->fa4;
    if (s->ff0 != 0)
        return 1;
    if (s->fa4 == 6)
        g_16410(s);
    if (s->fb4 == 3)
        return 0;

    if (s->f1c0 == 0) {
        i = (s->f40 >> 7) + (s->fc8 >> 1);
        j = (s->f44 >> 7) + (s->fc9 >> 1);
        if (j >= (int)(*(u16 *)(s->f8 + 0x62a) << 4) || j < 0)
            return 0;
        if (i >= (int)(*(u16 *)(s->f8 + 0x628) << 4) || i < 0)
            return 0;
        if (pointcheck(s, i, j) == 1)
            s->fa4 = 6;
    } else {
        s->f1c4 = s->f1c->fac;
        s->f1c0 = 0;
        s->f1c8 = -1;
        s->f1cc = -1;
        s->f52 = 0xc0;
    }

    if (s->fa4 == 6)
        return 1;

    if (s->f1d0 == 0) {
        u = g_188b0(s);
        d = g_18ef0(s);
        s->f9c = 0;
        l = g_17bb0(s);
        s->f9c = 3;
        r = g_17bb0(s);

        edges(s->f1c4, &tx0, &ty0, &tx1, &ty1);
        edges(s, &sx0, &sy0, &sx1, &sy1);

        dx = ((tx0 + tx1) >> 1) - ((sx0 + sx1) >> 1);
        dy = ((ty0 + ty1) >> 1) - ((sy0 + sy1) >> 1);

        if ((dx >> 6) > 0) {
            if (r != 1)
                s->f40 += (dx >> 6);
        }
        if ((dx >> 6) < 0) {
            if (l != 1)
                s->f40 += (dx >> 6);
        }

        flag = 0;
        if ((dy >> 6) > 0) {
            if (d != 1)
                s->f44 += (dy >> 6);
            else
                flag = 1;
        }
        if ((dy >> 6) < 0) {
            if (u != 1)
                s->f44 += (dy >> 6);
            else
                flag = 1;
        }

        if (s->f1c8 == s->f40 && s->f1cc == s->f44)
            s->fa4 = 6;
        if (s->f1cc == s->f44 && flag == 0) {
            if (dx > 0)
                s->f9c = 3;
            else
                s->f9c = 0;
            s->f1d0 = 1;
        }
        s->f1c8 = s->f40;
        s->f1cc = s->f44;
    } else {
        if (g_109a0(s) == 0) {
            s->fa4 = 6;
        } else {
            if (s->f3a > s->f52)
                s->f52 += 4;
        }
    }

    if (g_150c0(s) == 1) {
        if (s->fac->f20 == 2)
            return 1;
        if (s->fac->f20 == 1 && s->fac->f48 < 0)
            return 1;
        if (s->f1c == s->fac)
            return 1;

        if (dx < 0) {
            g_9900(s, 1, s->fac);
            k = 0;
        } else {
            g_9900(s, 0, s->fac);
            k = 3;
        }

        if (g_15f30(s->fac, s->f48, k) == 1)
            s->f1c->f58 += s->f48;
        else
            s->fec = 1;
        s->fa4 = 6;
    }
    return 1;
}
}

__asm__(".align 4");
