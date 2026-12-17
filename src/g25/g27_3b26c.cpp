extern "C" {
extern int g_109a0(void *);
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
    char pad0[0x40];
    int p_40;            /* 0x40 */
    int p_44;            /* 0x44 */
    char pad48[0x58 - 0x48];
    int p_58;            /* 0x58 */
    char pad5c[0x60 - 0x5c];
    B60 *b60;            /* 0x60 */
    char pad64[0x68 - 0x64];
    int p_68;            /* 0x68 */
    char pad6c[0xc8 - 0x6c];
    unsigned char p_c8;  /* 0xc8 */
    unsigned char p_c9;  /* 0xc9 */
    char padca[0x1ac - 0xca];
    int p_1ac;           /* 0x1ac */
} M;

typedef struct {
    char pad0[0x20];
    int p_20;            /* 0x20 */
    char pad24[0x48 - 0x24];
    int p_48;            /* 0x48 */
} U;

typedef struct {
    char pad0[0x1c];
    M *p_1c;             /* 0x1c */
    char pad20[0x48 - 0x20];
    int p_48;            /* 0x48 */
    char pad4c[0x52 - 0x4c];
    unsigned short p_52; /* 0x52 */
    char pad54[0x64 - 0x54];
    int p_64;            /* 0x64 */
    char pad68[0x9c - 0x68];
    int p_9c;            /* 0x9c */
    char pada0[0xa4 - 0xa0];
    int p_a4;            /* 0xa4 */
    char pada8[0xac - 0xa8];
    M *p_ac;             /* 0xac */
    char padb0[0xb4 - 0xb0];
    int p_b4;            /* 0xb4 */
    char padb8[0xec - 0xb8];
    int p_ec;            /* 0xec */
    int p_f0;            /* 0xf0 */
    char padf4[0x1c0 - 0xf4];
    int p_1c0;           /* 0x1c0 */
    int p_1c4;           /* 0x1c4 */
} S;

static inline void edges(M *m, unsigned int *x0, unsigned int *y0, unsigned int *x1, unsigned int *y1)
{
    *x0 = (m->b60->p[m->p_68].x1 << 7) + m->p_40;
    *y0 = ((m->b60->p[m->p_68].x2 + m->p_1ac) << 7) + m->p_44;
    *x1 = (((m->p_c8 - 1) - m->b60->p[m->p_68].x0) << 7) + m->p_40;
    *y1 = (((m->p_c9 - 1) - m->b60->p[m->p_68].x3) << 7) + m->p_44;
}

int t_3b26c(S *s)
{
    U *u;
    unsigned int x0, y0, x1, y1;
    unsigned int mx, my, mx1, my1;
    int r;

    s->p_64 = s->p_a4;
    if (s->p_f0 != 0)
        return 1;
    if (s->p_b4 == 3)
        return 0;
    if (s->p_1c0 != 1) {
        if (g_109a0(s) == 0 || s->p_1c4 <= 0)
            s->p_a4 = 6;
        else
            s->p_1c4 -= s->p_52;
    } else {
        s->p_1c0 = 0;
    }
    if (s->p_a4 == 6) {
        g_16410(s);
        return 1;
    }
    if (g_150c0(s) == 1) {
        u = (U *)s->p_ac;
        if (u->p_20 == 2)
            return 1;
        if (s->p_1c == s->p_ac)
            return 1;
        if (u->p_20 == 1 && u->p_48 < 0)
            return 1;
        if (s->p_9c == 0) {
            edges(s->p_1c, &x0, &y0, &x1, &y1);
            edges(s->p_ac, &mx, &my, &mx1, &my1);
            if (((y0 + y1) >> 1) <= my) {
                g_9900(s, 3, s->p_ac);
                r = 0;
            } else {
                g_9900(s, 1, s->p_ac);
                r = 0;
            }
        } else {
            edges(s->p_1c, &x0, &y0, &x1, &y1);
            edges(s->p_ac, &mx, &my, &mx1, &my1);
            if (((y0 + y1) >> 1) <= my) {
                g_9900(s, 2, s->p_ac);
                r = 3;
            } else {
                g_9900(s, 0, s->p_ac);
                r = 3;
            }
        }
        if (g_15f30(s->p_ac, s->p_48, r) == 1)
            s->p_1c->p_58 += s->p_48;
        else
            s->p_ec = 1;
        s->p_a4 = 6;
    }
    return 1;
}
}
