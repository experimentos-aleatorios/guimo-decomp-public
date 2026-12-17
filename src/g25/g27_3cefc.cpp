extern "C" {
extern void g_16410(void *);
extern int g_109a0(void *);
extern int g_14aa0(void *);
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

typedef struct obj {
    char pad00[0x1c];
    struct obj *f1c;         /* 0x1c */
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
    char padA0[0xa4 - 0xa0];
    int fa4;                 /* 0xa4 */
    char padA8[0xac - 0xa8];
    struct obj *fac;         /* 0xac */
    char padB0[0xb4 - 0xb0];
    int fb4;                 /* 0xb4 */
    char padB8[0xc8 - 0xb8];
    unsigned char fc8;       /* 0xc8 */
    unsigned char fc9;       /* 0xc9 */
    char padCA[0xec - 0xca];
    int fec;                 /* 0xec */
    int ff0;                 /* 0xf0 */
    char padF4[0x1ac - 0xf4];
    int f1ac;                /* 0x1ac */
    char pad1b0[0x1c0 - 0x1b0];
    int f1c0;                /* 0x1c0 */
    int f1c4;                /* 0x1c4 */
} OBJ;

static inline void edges(OBJ *m, unsigned int *x0, unsigned int *y0, unsigned int *x1, unsigned int *y1)
{
    *x0 = (m->b60->p[m->f68].x1 << 7) + m->f40;
    *y0 = ((m->b60->p[m->f68].x2 + m->f1ac) << 7) + m->f44;
    *x1 = (((m->fc8 - 1) - m->b60->p[m->f68].x0) << 7) + m->f40;
    *y1 = (((m->fc9 - 1) - m->b60->p[m->f68].x3) << 7) + m->f44;
}

int t_3cefc(OBJ *s)
{
    int mode;
    int k;

    s->f64 = s->fa4;
    if (s->ff0)
        return 1;

    if (s->fa4 == 6)
        g_16410(s);

    if (s->fb4 == 3)
        return 0;

    if (s->f1c0 != 1) {
        if (g_109a0(s) == 0 || s->f1c4 <= 0)
            s->fa4 = 6;
        else
            s->f1c4 -= s->f52;
    } else {
        s->f1c0 = 0;
    }

    mode = g_14aa0(s);
    if (mode == 1 || mode == 4 || mode == 5) {
        unsigned int ml, mt, mr, mb;
        unsigned int pl, pt, pr, pb;
        edges(s->fac, &ml, &mt, &mr, &mb);
        edges(s, &pl, &pt, &pr, &pb);
        s->f44 += (int)(((mt + mb) >> 1) - ((pt + pb) >> 1)) / 2;
    }

    if (s->fa4 != 6) {
        if (g_150c0(s) == 1) {
            unsigned int ml, mt, mr, mb;
            unsigned int pl, pt, pr, pb;
            if (s->fac->f20 == 2)
                return 1;
            if (s->fac->f20 == 1 && s->fac->f48 < 0)
                return 1;
            if (s->f1c == s->fac)
                return 1;

            if (s->f9c == 0) {
                edges(s->f1c, &pl, &pt, &pr, &pb);
                edges(s->fac, &ml, &mt, &mr, &mb);
                if (((pt + pb) >> 1) <= mt) {
                    g_9900(s, 3, s->fac);
                    k = 0;
                } else {
                    g_9900(s, 1, s->fac);
                    k = 0;
                }
            } else {
                edges(s->f1c, &pl, &pt, &pr, &pb);
                edges(s->fac, &ml, &mt, &mr, &mb);
                if (((pt + pb) >> 1) <= mt) {
                    g_9900(s, 2, s->fac);
                    k = 3;
                } else {
                    g_9900(s, 0, s->fac);
                    k = 3;
                }
            }

            if (g_15f30(s->fac, s->f48, k) == 1)
                s->f1c->f58 += s->f48;
            else
                s->fec = 1;

            s->fa4 = 6;
        }
    }
    return 1;
}
}
