/* MATCHED -- row 0x34448 (768 B, src/g64/g64.c).
 *
 * Locked-barrier / sliding-door interaction handler `t_34448(s)`:
 *   0x34448..0x34457 holds the in-.text string literal "Locked...\0" (10 B) +
 *   6-B `.align 4` pad (`8d b6 00 00 00 00`); the function begins at 0x34458.
 *   - Returns early if `s->fac->f20` is 1 or 2.
 *   - If locked (`s->f1c4 == 1`): requires `s->fac->f20 == 0` and checks key
 *     0xf via `g_98c0(s->fac, 0xf) == 1`.  On success unlocks (`s->f1c4 = 0`)
 *     and plays sound 0x54 via `g_5daf0(s->f10, 0x54)` when
 *     `*(int *)((char *)s->f14 + 0x1f630) == 4`; on failure displays
 *     "Locked..." via `g_4be20(s->f14, "Locked...")` (if `s->fac->f20 == 0`)
 *     and returns.
 *   - Dispatches on `s->fa4`:
 *       case 1: computes sprite bounding boxes for `s` and `s->fac` via inline
 *               `l_1aee0`, transitions `s->fa4` to 2 if `x1 < left` else 7,
 *               and triggers `g_165f0(s, s->f5c[0])` + `s->f1c0 = 50` when
 *               `s->f1c0 == 0`.
 *       case 7: clears `s->fac->fd4` and shifts `s->fac->x40` left by 0x200
 *               (if `s->fac->fa4 == 1`) or 0x100.
 *       case 2: clears `s->fac->fd4` and shifts `s->fac->x40` right by 0x200
 *               (if `s->fac->fa4 == 1`) or 0x100.
 *
 * Compiled with plain C (cc1 2.7.2.1; C++ with C linkage also matches) and the
 * default g64 flag chain (no EXTRA_FLAGS, no inline asm).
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
    unsigned char padD8[0x1ac - 0xd8];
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

void t_34448(struct Obj *s)
{
    unsigned int left, top, right, bottom;
    unsigned int x1, y1, x2, y2;

    if (s->fac->f20 == 1 || s->fac->f20 == 2)
        return;

    if (s->f1c4 == 1) {
        if (s->fac->f20 != 0)
            return;
        if (g_98c0(s->fac, 0xf) == 1) {
            s->f1c4 = 0;
            if (*(int *)((char *)s->f14 + 0x1f630) == 4)
                g_5daf0(s->f10, 0x54);
        } else {
            if (s->fac->f20 == 0)
                g_4be20(s->f14, "Locked...");
            return;
        }
    }

    switch (s->fa4) {
    case 1:
        l_1aee0(s, &left, &top, &right, &bottom);
        l_1aee0(s->fac, &x1, &y1, &x2, &y2);
        if (x1 < left)
            s->fa4 = 2;
        else
            s->fa4 = 7;
        if (s->f1c0 == 0) {
            g_165f0(s, s->f5c[0]);
            s->f1c0 = 50;
        }
        break;
    case 7:
        s->fac->fd4 = 0;
        if (s->fac->fa4 == 1)
            s->fac->x40 -= 0x200;
        else
            s->fac->x40 -= 0x100;
        break;
    case 2:
        s->fac->fd4 = 0;
        if (s->fac->fa4 == 1)
            s->fac->x40 += 0x200;
        else
            s->fac->x40 += 0x100;
        break;
    }
}
