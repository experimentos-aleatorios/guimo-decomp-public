/* MATCHED -- row 0x336a8 (192 B, 0x336a8..0x33768, carrier src/g64/g64.c).
 *
 * Entity initializer `t_336a8(struct Obj *s)`:
 *   Initializes entity fields (f24=0x2d, f20=1, f30=-1, f36=0x3200, f38=1,
 *   f3a=0x100, f3c=0x270, f3e=0x10, f9c=3, fa0=1, fa4=1, f1c0=100) and picks
 *   `s->f1c4 = rand % 100` from the 16,384-entry scrolling RNG table `g_7512c`
 *   indexed by `g_8512c`.
 *
 * Compiled with plain C (pinned cc1 2.7.2.1) and the default `--tu g64` flag
 * chain (no EXTRA_FLAGS).  Trailing `__asm__(".align 4");` reproduces the
 * 10-B inter-function 16-B alignment pad (0x3375e..0x33768).
 */

extern int g_8512c;
extern int g_7512c[];

struct Obj {
    unsigned char pad0[0x20];
    int f20;                /* 0x20 */
    int f24;                /* 0x24 */
    unsigned char pad28[0x30 - 0x28];
    int f30;                /* 0x30 */
    unsigned short f34;     /* 0x34 */
    unsigned short f36;     /* 0x36 */
    unsigned short f38;     /* 0x38 */
    unsigned short f3a;     /* 0x3a */
    unsigned short f3c;     /* 0x3c */
    unsigned char f3e;      /* 0x3e */
    unsigned char pad3f[0x9c - 0x3f];
    int f9c;                /* 0x9c */
    int fa0;                /* 0xa0 */
    int fa4;                /* 0xa4 */
    unsigned char padA8[0x1c0 - 0xa8];
    int f1c0;               /* 0x1c0 */
    int f1c4;               /* 0x1c4 */
};

void t_336a8(struct Obj *s)
{
    s->f24 = 0x2d;
    s->f20 = 1;
    s->f30 = -1;
    s->f36 = 0x3200;
    s->f38 = 1;
    s->f3a = 0x100;
    s->f3c = 0x270;
    s->f3e = 0x10;
    s->f9c = 3;
    s->fa0 = 1;
    s->fa4 = 1;
    s->f1c0 = 100;
    s->f1c4 = (g_8512c <= 0x3fff)
        ? (g_7512c[g_8512c++] % 100)
        : (g_8512c = 0, g_7512c[0] % 100);
}
__asm__(".align 4");
