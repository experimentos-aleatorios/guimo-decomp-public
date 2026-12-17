/* MATCHED -- row 0x31158 (608 B, 0x31158..0x313b8, carrier src/g64/g64.c).
 *
 * Keyed interactive object/door handler `t_31158(struct Obj *s)`:
 *   0x31158..0x31167 holds two in-.text string literals:
 *     - `0x31158`: "Action!\0" (8 B, LC0)
 *     - `0x31160`: "No key!\0" (8 B, LC1)
 *   The function `_t_31158` begins directly at `0x31168`.
 *   - Dispatches on `s->fa4`:
 *       case 1:
 *         - Returns early if `s->fac->f20 == 2`.
 *         - If not yet activated (`s->f1c4 == 0`): requires `s->fac->f20 == 0`
 *           and checks key `0xc` via `g_98c0(s->fac, 0xc) == 1`.  On success
 *           sets `s->f1c4 = 1`, triggers `g_165f0(s, s->f5c[1])`, plays sound
 *           `0x47` via `g_5daf0(s->f10, 0x47)`, sets `s->fac->f174 = 200`,
 *           and displays `"Action!"` via `g_4be20(s->f14, "Action!")`.
 *           On failure displays `"No key!"` via `g_4be20(s->f14, "No key!")`
 *           and returns.
 *         - Computes sprite bounding boxes for `s` and `s->fac` via inline
 *           `l_1aee0`; if `x2 > right` (unsigned), transitions `s->fa4 = 7`
 *           and calls `g_165f0(s, s->f5c[0])`.
 *       case 2:
 *         - Sets `s->f1c0 = 50` and clears `s->fac->fd4 = 0`.
 *
 * Compiled with plain C (cc1 2.7.2.1) and the default `--tu g64` flag chain
 * (no EXTRA_FLAGS).  Trailing `__asm__(".align 4");` reproduces the 14-B
 * inter-function 16-B alignment pad (`0x313aa..0x313b7`: two 7-B
 * `lea 0x0(%esi,%eiz,1),%esi`).
 */

int g_98c0(void *, int);
void g_4be20(void *, const char *);
void g_5daf0(void *, int);
void g_165f0(void *, void *);

struct Frame {
    unsigned char x0, x1, x2, x3;
};

struct B60 {
    unsigned char pad[0x1f4];
    struct Frame p[1];
};

struct Obj {
    unsigned char pad0[0x10];
    void *f10;              /* 0x10 */
    void *f14;              /* 0x14 */
    unsigned char pad18[0x20 - 0x18];
    int f20;                /* 0x20 */
    unsigned char pad24[0x40 - 0x24];
    unsigned int x40;       /* 0x40 */
    unsigned int x44;       /* 0x44 */
    unsigned char pad48[0x5c - 0x48];
    void **f5c;             /* 0x5c */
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
    unsigned char padCA[0xd4 - 0xca];
    int fd4;                /* 0xd4 */
    unsigned char padD8[0x174 - 0xd8];
    int f174;               /* 0x174 */
    unsigned char pad178[0x1ac - 0x178];
    unsigned int x1ac;      /* 0x1ac */
    unsigned char pad1b0[0x1c0 - 0x1b0];
    int f1c0;               /* 0x1c0 */
    int f1c4;               /* 0x1c4 */
};

static inline void l_1aee0(struct Obj *b, unsigned int *o1, unsigned int *o2,
                           unsigned int *o3, unsigned int *o4)
{
    *o1 = (b->b60->p[b->frame68].x1 << 7) + b->x40;
    *o2 = ((b->b60->p[b->frame68].x2 + b->x1ac) << 7) + b->x44;
    *o3 = (((b->c8 - 1) - b->b60->p[b->frame68].x0) << 7) + b->x40;
    *o4 = (((b->c9 - 1) - b->b60->p[b->frame68].x3) << 7) + b->x44;
}

void t_31158(struct Obj *s)
{
    unsigned int left, top, right, bottom;
    unsigned int x1, y1, x2, y2;

    switch (s->fa4) {
    case 1:
        if (s->fac->f20 == 2)
            return;
        if (s->f1c4 == 0) {
            if (s->fac->f20 != 0)
                return;
            if (g_98c0(s->fac, 0xc) == 1) {
                s->f1c4 = 1;
                g_165f0(s, s->f5c[1]);
                g_5daf0(s->f10, 0x47);
                s->fac->f174 = 200;
                g_4be20(s->f14, "Action!");
            } else {
                g_4be20(s->f14, "No key!");
                return;
            }
        }
        l_1aee0(s, &left, &top, &right, &bottom);
        l_1aee0(s->fac, &x1, &y1, &x2, &y2);
        if (x2 > right) {
            s->fa4 = 7;
            g_165f0(s, s->f5c[0]);
        }
        break;
    case 2:
        s->f1c0 = 50;
        s->fac->fd4 = 0;
        break;
    }
}
__asm__(".align 4");
