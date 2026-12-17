extern "C" {
extern void g_16410(void *);
extern int g_150c0(void *);
extern void g_9900(void *, int, void *);
extern int g_15f30(void *, int, int);

typedef struct {
    unsigned char x0, x1, x2, x3;
} Frame;

typedef struct {
    char pad[0x1f4];
    Frame p[1];
} B60;

typedef struct {
    char pad0[0x20];
    int f20;             /* 0x20 */
    char pad24[0x1c];
    int f40;             /* 0x40 */
    int f44;             /* 0x44 */
    int f48;             /* 0x48 */
    char pad4c[0xc];
    int f58;             /* 0x58 */
    char pad5c[0x4];
    B60 *b60;            /* 0x60 */
    int f64;             /* 0x64 */
    int f68;             /* 0x68 */
    char pad6c[0x5c];
    unsigned char fc8;   /* 0xc8 */
    unsigned char fc9;   /* 0xc9 */
    char padca[0xe2];
    int f1ac;            /* 0x1ac */
} M;

typedef struct {
    char pad0[0x1c];
    M *p1c;              /* 0x1c */
    char pad20[0x28];
    int f48;             /* 0x48 */
    char pad4c[0x18];
    int f64;             /* 0x64 */
    char pad68[0x34];
    int f9c;             /* 0x9c */
    char pada0[0x04];
    int fa4;             /* 0xa4 */
    char pada8[0x04];
    M *fac;              /* 0xac */
    char padb0[0x04];
    int fb4;             /* 0xb4 */
    char padb8[0x108];
    int f1c0;            /* 0x1c0 */
} S;

static inline void edges(M *m, unsigned int *x0, unsigned int *y0, unsigned int *x1, unsigned int *y1)
{
    *x0 = (m->b60->p[m->f68].x1 << 7) + m->f40;
    *y0 = ((m->b60->p[m->f68].x2 + m->f1ac) << 7) + m->f44;
    *x1 = (((m->fc8 - 1) - m->b60->p[m->f68].x0) << 7) + m->f40;
    *y1 = (((m->fc9 - 1) - m->b60->p[m->f68].x3) << 7) + m->f44;
}

int t_2cf94(S *c)
{
    unsigned int x0, y0, x1, y1;
    unsigned int mx, my, mx1, my1;
    int r;

    c->f64 = c->fa4;
    if (c->fb4 == 3)
        return 0;
    g_16410(c);
    if (c->f1c0 == 0) {
        if (g_150c0(c) == 1) {
            if (c->fac->f20 == 1 && c->fac->f48 < 0)
                return 1;
            if (c->fac->f20 == 2)
                return 1;
            if (c->p1c == c->fac)
                return 1;
            c->f1c0 = 1;
            if (c->f9c == 0) {
                edges(c->p1c, &mx, &my, &mx1, &my1);
                edges(c->fac, &x0, &y0, &x1, &y1);
                if (((my + my1) >> 1) <= y0) {
                    g_9900(c, 3, c->fac);
                    r = 0;
                } else {
                    g_9900(c, 1, c->fac);
                    r = 0;
                }
            } else {
                edges(c->p1c, &mx, &my, &mx1, &my1);
                edges(c->fac, &x0, &y0, &x1, &y1);
                if (((my + my1) >> 1) <= y0) {
                    g_9900(c, 2, c->fac);
                    r = 3;
                } else {
                    g_9900(c, 0, c->fac);
                    r = 3;
                }
            }
            if (g_15f30(c->fac, 0x28, r) == 1)
                c->p1c->f58 += c->f48;
        }
    }
    return 1;
}
}
