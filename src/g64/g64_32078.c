/* MATCHED -- row 0x32078 (192 B, 0x32078..0x32138, carrier src/g64/g64.c).
 *
 * Trapdoor switch tick `t_32078(struct Obj *s)` and its static interaction
 * callback `l_320c8(struct Obj *s)` with in-.text string literal
 * "Trapdoor ON!" (0x320ac..0x320b8 + 15-B alignment pad to 0x320c8).
 *
 * Compiled with plain C (cc1 2.7.2.1) and the default `--tu g64` flag chain
 * (no EXTRA_FLAGS).  Trailing `__asm__(".align 4");` reproduces the 14-B
 * inter-function 16-B alignment pad (`0x3212a..0x32137`: two 7-B
 * `lea 0x0(%esi,%eiz,1),%esi`).
 */

int g_9940(void *);
void g_169f0(void *, void *);
void g_9e60(void *);
void g_165f0(void *, void *);
void g_9900(void *, int, void *);
void g_4be20(void *, const char *);

struct Obj {
    unsigned char pad0[0x14];
    void *f14;              /* 0x14 */
    unsigned char pad18[0x20 - 0x18];
    int f20;                /* 0x20 */
    unsigned char pad24[0x5c - 0x24];
    void **f5c;             /* 0x5c */
    unsigned char pad60[0xa4 - 0x60];
    int fa4;                /* 0xa4 */
    unsigned char padA8[0xac - 0xa8];
    struct Obj *fac;        /* 0xac */
    unsigned char padB0[0x174 - 0xb0];
    int f174;               /* 0x174 */
};

static void l_320c8(struct Obj *s);

int t_32078(struct Obj *s)
{
    if (g_9940(s)) {
        g_169f0(s, (void *)l_320c8);
        g_9e60(s);
        return 1;
    }
    return 0;
}

static void l_320c8(struct Obj *s)
{
    if (s->fac->f20 == 0 && s->fa4 == 1) {
        s->fa4 = 2;
        g_165f0(s, s->f5c[0]);
        g_9900(s, 0xb, s->fac);
        g_4be20(s->f14, "Trapdoor ON!");
        s->fac->f174 = 200;
    }
}
__asm__(".align 4");
