/* MATCHED -- row 0x35278 (752 B, 0x35278..0x35568, carrier src/g64/g64.c).
 *
 * Game semantics:
 *   Paired tick wrapper `t_35278(T *b)` + interaction callback `cb_352c8(T *b)`
 *   with in-.text string literal `"Let's finish it!"` at `0x352ac`:
 *   - `t_35278`: checks visibility/activity via `g_9940(b)` (returning 0 if
 *     inactive), dispatches `cb_352c8` via `g_169f0`, advances animation via
 *     `g_9e60`, and returns 1.
 *   - `cb_352c8`:
 *     - Early-returns if `b->f1c4 == 0`.
 *     - If `b->fac->f20 == 0 && b->f1c0 == 1`, calls `g_5daf0(b->f10, 0x46)`,
 *       clears `b->f1c4 = 0`, shows `"Let's finish it!"` via `g_4be20`, and
 *       returns.
 *     - Resets `b->fac->f1a8 = 0` if latched (`== 1`) and `b->fac->fa4` is
 *       neither 4 nor 5.
 *     - When `b->fac->fa4` is 4 or 5 and `b->fac->f1a8 == 0`, computes bounding
 *       boxes for `b->fac` and `b` via `edges()`, tests horizontal midpoint
 *       `(ax1 + ax0) >> 1` within `[cx0, cx1]` and `ay0 >= cy0`, and when
 *       `b->fac->ff0 == 0` transfers offset coordinates using `b->f1c`, sets
 *       `b->fac->f1a8 = 1`, calls `g_19540(b->fac, 0, 0)`, and on `== 1`
 *       triggers `g_a650(b, 7)` and `g_165f0(b, b->f5c[0])`.
 *
 * Compiled as C++ (`extern "C"`, pinned `cc1plus` 2.7.2.1), default `g64`
 * flag chain (`src/g25/gcc.opt` + `B1`), no EXTRA_FLAGS.
 */

extern "C" {
extern int g_9940(void *);
extern void g_169f0(void *, void *);
extern void g_9e60(void *);
extern void g_5daf0(int, int);
extern void g_4be20(void *, const char *);
extern int g_19540(void *, int, int);
extern void g_a650(void *, int);
extern void g_165f0(void *, int);
}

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
    char pad0[0x10];
    int f10;
    void *f14;
    char pad18[0x4];
    T *f1c;
    int f20;
    char pad24[0x1c];
    unsigned int f40;
    unsigned int f44;
    char pad48[0x14];
    int *f5c;
    B60 *b60;
    int f64;
    int f68;
    char pad6c[0x38];
    int fa4;
    char pada8[0x4];
    T *fac;
    char padb0[0x18];
    unsigned char fc8;
    unsigned char fc9;
    char padca[0x26];
    int ff0;
    char padf4[0xa0];
    unsigned int f194;
    unsigned int f198;
    char pad19c[0xc];
    int f1a8;
    int f1ac;
    char pad1b0[0x10];
    int f1c0;
    int f1c4;
};

static inline void edges(T *m, unsigned int *o1, unsigned int *o2, unsigned int *o3, unsigned int *o4)
{
    *o1 = (m->b60->p[m->f68].x1 << 7) + m->f40;
    *o2 = ((m->b60->p[m->f68].x2 + m->f1ac) << 7) + m->f44;
    *o3 = (((m->fc8 - 1) - m->b60->p[m->f68].x0) << 7) + m->f40;
    *o4 = (((m->fc9 - 1) - m->b60->p[m->f68].x3) << 7) + m->f44;
}

static void cb_352c8(T *b);

extern "C" int t_35278(T *b)
{
    if (!g_9940(b))
        return 0;
    g_169f0(b, (void *)cb_352c8);
    g_9e60(b);
    return 1;
}

static void cb_352c8(T *b)
{
    unsigned int ax0, ay0, ax1, ay1;
    unsigned int cx0, cy0, cx1, cy1;

    if (b->f1c4 == 0)
        return;

    if (b->fac->f20 == 0 && b->f1c0 == 1) {
        g_5daf0(b->f10, 0x46);
        b->f1c4 = 0;
        g_4be20(b->f14, "Let's finish it!");
        return;
    }

    if (b->fac->f1a8 == 1 && b->fac->fa4 != 4 && b->fac->fa4 != 5)
        b->fac->f1a8 = 0;

    if ((b->fac->fa4 == 4 || b->fac->fa4 == 5) && b->fac->f1a8 == 0) {
        edges(b->fac, &ax0, &ay0, &ax1, &ay1);
        edges(b, &cx0, &cy0, &cx1, &cy1);
        if (((ax1 + ax0) >> 1) >= cx0 &&
            ((ax1 + ax0) >> 1) <= cx1 &&
            ay0 >= cy0) {
            if (b->fac->ff0 == 0) {
                b->fac->f194 = b->f1c->f40 + (b->fac->f40 - b->f40);
                b->fac->f198 = b->f1c->f44 + (b->fac->f44 - b->f44);
                b->fac->f1a8 = 1;
                if (g_19540(b->fac, 0, 0) == 1) {
                    g_a650(b, 7);
                    g_165f0(b, b->f5c[0]);
                }
            }
        }
    }
}

__asm__(".align 4");
