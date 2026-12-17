/* MATCHED -- row 0x34f78 (624 B, 0x34f78..0x351e8, carrier src/g64/g64.c).
 *
 * Interactive lock/gate tick `t_34f78(struct Obj *s)` and its static
 * interaction callback `l_34fd8(struct Obj *s)` with in-.text string literal
 * "Unlocked!" (0x34fcd..0x34fd6 + 1-B align nop at 0x34fd7).
 *
 * Compiled with C++ (`extern "C"`, pinned cc1plus 2.7.2.1) and the default
 * `--tu g64` flag chain (`src/g25/gcc.opt` + B1: `-O3 -Wall
 * -fomit-frame-pointer -m486 -malign-functions=4 -malign-loops=2
 * -malign-jumps=4`), no EXTRA_FLAGS.
 *
 * Trailing `__asm__(".align 4");` reproduces the 6-B inter-function 16-B
 * alignment pad (`8d b6 00 00 00 00`, 0x351e2..0x351e8).
 */

extern "C" {
extern void g_169f0(void *, void *);
extern int g_98c0(void *, int);
extern void g_9900(void *, int, void *);
extern void g_4be20(void *, const char *);
extern void g_165f0(void *, int);
}

struct Frame {
    unsigned char x0, x1, x2, x3;
};

struct B60 {
    unsigned char pad[0x1f4];
    struct Frame p[1];
};

struct World {
    unsigned char pad[0x1f634];
    int f1f634;
};

struct Obj {
    unsigned char pad0[0x14];
    struct World *f14;      /* 0x14 */
    unsigned char pad18[0x20 - 0x18];
    int f20;                /* 0x20 */
    unsigned char pad24[0x40 - 0x24];
    unsigned int x40;       /* 0x40 */
    unsigned int x44;       /* 0x44 */
    unsigned char pad48[0x52 - 0x48];
    unsigned short f52;     /* 0x52 */
    unsigned char pad54[0x5c - 0x54];
    int *f5c;               /* 0x5c */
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
    unsigned char padCA[0x1ac - 0xca];
    unsigned int x1ac;      /* 0x1ac */
    unsigned char pad1b0[0x1c0 - 0x1b0];
    int f1c0;               /* 0x1c0 */
};

static inline void get_bounds(struct Obj *b, unsigned int *o1, unsigned int *o2, unsigned int *o3, unsigned int *o4)
{
    *o1 = (b->b60->p[b->frame68].x1 << 7) + b->x40;
    *o2 = ((b->b60->p[b->frame68].x2 + b->x1ac) << 7) + b->x44;
    *o3 = b->x40 + (((b->c8 - 1) - b->b60->p[b->frame68].x0) << 7);
    *o4 = (((b->c9 - 1) - b->b60->p[b->frame68].x3) << 7) + b->x44;
}

static void l_34fd8(struct Obj *s);

extern "C" int t_34f78(struct Obj *s)
{
    g_169f0(s, (void *)l_34fd8);
    if (s->fa4 == 4) {
        if (s->f1c0 == s->c9)
            return 0;
        s->f1c0++;
        s->x44 += s->f52;
    }
    return 1;
}

static void l_34fd8(struct Obj *s)
{
    unsigned int fx0, fy0, fx1, fy1;
    unsigned int sx0, sy0, sx1, sy1;

    if (s->fac->f20 != 0)
        return;

    get_bounds(s->fac, &fx0, &fy0, &fx1, &fy1);
    get_bounds(s, &sx0, &sy0, &sx1, &sy1);

    if (fx0 >= sx0 && fx1 <= sx1 && fy1 >= sy0 - 0x100) {
        if (s->fac->fa4 == 4) {
            if (g_98c0(s->fac, 12) == 0) {
                g_9900(s, 12, s->fac);
                g_4be20(s->f14, "Unlocked!");
                g_165f0(s, s->f5c[0]);
                s->fa4 = 4;
                s->f14->f1f634 += s->c9;
            } else {
                g_9900(s, 12, s->fac);
            }
        }
    }
}
__asm__(".align 4");
