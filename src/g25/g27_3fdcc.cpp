extern "C" {
extern int g_8512c;
extern int g_7512c[];

extern void g_16410(void *);
extern int g_109a0(void *);
extern int g_150c0(void *);
extern void g_9900(void *, int, void *);
extern int g_15f30(void *, int, int);
extern void g_1add0(void *, void *);
extern void g_1aecc(void);

#define RAND_12C() ((g_8512c <= 0x3fff) ? g_7512c[g_8512c++] : (g_8512c = 0, g_7512c[0]))

typedef struct {
    unsigned char x0, x1, x2, x3;
} Frame;

typedef struct {
    char pad[0x1f4];
    Frame p[1];
} B60;

typedef struct S {
    char pad00[0x1c];
    struct S *f1c;           /* 0x1c */
    int f20;                 /* 0x20 */
    char pad24[0x40 - 0x24];
    int f40;                 /* 0x40 */
    int f44;                 /* 0x44 */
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
    struct S *fac;           /* 0xac */
    char padb0[0xb4 - 0xb0];
    int fb4;                 /* 0xb4 */
    char padb8[0xc8 - 0xb8];
    unsigned char fc8;       /* 0xc8 */
    unsigned char fc9;       /* 0xc9 */
    char padca[0xf0 - 0xca];
    int ff0;                 /* 0xf0 */
    char padf4[0x1ac - 0xf4];
    int f1ac;                /* 0x1ac */
    char pad1b0[0x1bc - 0x1b0];
    void *f1bc;              /* 0x1bc */
    int f1c0;                /* 0x1c0 */
    int f1c4;                /* 0x1c4 */
    int f1c8;                /* 0x1c8 */
} S;

static inline void edges(S *m, unsigned int *x0, unsigned int *y0, unsigned int *x1, unsigned int *y1)
{
    *x0 = (m->b60->p[m->f68].x1 << 7) + m->f40;
    *y0 = ((m->b60->p[m->f68].x2 + m->f1ac) << 7) + m->f44;
    *x1 = (((m->fc8 - 1) - m->b60->p[m->f68].x0) << 7) + m->f40;
    *y1 = (((m->fc9 - 1) - m->b60->p[m->f68].x3) << 7) + m->f44;
}

int t_3fdcc(S *b)
{
    unsigned int ax0, ay0, ax1, ay1;
    unsigned int bx0, by0, bx1, by1;
    int ret;

    b->f64 = b->fa4;
    if (b->ff0 != 0)
        return 1;

    b->f52 += RAND_12C() % 0x20;
    {
        int r = RAND_12C() % 0x80;
        int d = b->f44 - r;
        if (d < 0)
            b->f44 = 0;
        else
            b->f44 = d;
    }

    if (b->fb4 == 3)
        return 0;

    if (b->fa4 == 6)
        g_16410(b);

    if (b->f1c8 == 1)
        return 1;

    if (b->f1c0 != 1) {
        if (g_109a0(b) == 0 || b->f1c4 <= 0)
            b->fa4 = 6;
        else
            b->f1c4 -= b->f52;
    } else {
        b->f1c0 = 0;
    }

    if (g_150c0(b) == 1) {
        if (b->fac->f20 == 2)
            return 1;
        if (b->f1c == b->fac)
            return 1;
        if (b->fac->f20 == 1 && b->fac->f48 < 0)
            return 1;

        if (b->f9c == 0) {
            edges(b->f1c, &ax0, &ay0, &ax1, &ay1);
            edges(b->fac, &bx0, &by0, &bx1, &by1);
            if (((ay0 + ay1) >> 1) <= by0) {
                g_9900(b, 3, b->fac);
                ret = 0;
            } else {
                g_9900(b, 1, b->fac);
                ret = 0;
            }
        } else {
            edges(b->f1c, &ax0, &ay0, &ax1, &ay1);
            edges(b->fac, &bx0, &by0, &bx1, &by1);
            if (((ay0 + ay1) >> 1) <= by0) {
                g_9900(b, 2, b->fac);
                ret = 3;
            } else {
                g_9900(b, 0, b->fac);
                ret = 3;
            }
        }

        if (g_15f30(b->fac, b->f48, ret) == 1)
            b->f1c->f58 += b->f48;

        b->f1c8 = 1;
    }
    return 1;
}

void t_402bc(S *d, void *a)
{
    d->f1bc = (void *)g_1aecc;
    g_1add0(d, a);
}
}
