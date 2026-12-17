typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct guimo_pad4 {
    u8 f1f4, f1f5, f1f6, f1f7;
};

struct guimo_bank {
    char pad000[0x1f4];
    struct guimo_pad4 p[1];
};

extern "C" {
extern void g_4be20(int, int);
extern void g_165f0(void *, int);
int t_11b60(char *p);
}

static inline int cellcheck(char *p, u16 cx, u16 cy)
{
    char *b = *(char **)(p + 8);
    int idx;
    u8 f;
    int e;
    int cx0, cy0;

    idx = *(u16 *)(*(int *)(b + 0x624) +
                   ((cx >> 4) * 2) + ((cy >> 4) * *(u16 *)(b + 0x628) * 2));
    f = *(u8 *)(b + 0x3550 + idx);
    if (f & 1) {
        e = *(int *)(b + 0x634 + 4 * *(u8 *)(b + 0x670 + idx));
        cx0 = cx & 0xf;
        cy0 = (cy & 0xf) * 16;
        e += *(int *)(b + 0xfd0 + idx * 4);
        e += cx0;
        if (*(u8 *)(e + cy0) != 0)
            goto r1;
        if (f & 0x40)
            goto r1;
        goto r0;
    }
    goto r0;
r1:
    return 1;
r0:
    return 0;
}

static inline short pointcheck(char *p, u16 cx, u16 cy)
{
    unsigned x, y, dc;
    short r;
    char *a;
    struct guimo_bank *b60;
    int frame68, map, c, d;

    if (*(int *)(p + 0xd4) != 1)
        goto C;
    x = cx;
    if (x << 7 < *(u32 *)(p + 0xd8) ||
        x << 7 > *(u32 *)(p + 0xe0))
        goto C;
    y = cy;
    if (y << 7 < (dc = *(u32 *)(p + 0xdc)) ||
        y << 7 > *(u32 *)(p + 0xe4))
        goto C;
    a = *(char **)(p + 0xe8);
    b60 = *(struct guimo_bank **)(a + 0x60);
    frame68 = *(int *)(a + 0x68);
    map = ((int *)b60)[frame68];
    c = (*(u32 *)(p + 0xd8) >> 7) - b60->p[frame68].f1f5;
    d = (dc >> 7) - b60->p[frame68].f1f6;
    if (*(u8 *)((x - c) + map + (y - d) * *(u16 *)map + 4) == 0) {
        r = cellcheck(p, cx, cy);
        goto test;
    }
    r = cellcheck(p, cx, cy);
    if ((char)r) r = 1;
    r = 1;
    goto test;
C:
    r = cellcheck(p, cx, cy);
test:
    return r;
}

int t_11b60(char *p)
{
    int x0, y0, i;

    if (*(int *)(p + 0xfc) == 1)
        return 0;

    x0 = (*(u32 *)(p + 0x40) >> 7);
    y0 = (*(u32 *)(p + 0x44) >> 7) + *(u8 *)(p + 0xc9);

    if (((*(u32 *)(p + 0x44) + ((u32)*(u8 *)(p + 0xc9) << 7) + *(u16 *)(p + 0xa8)) >> 7) >=
        ((u32)*(u16 *)(*(char **)(p + 8) + 0x62a) << 4)) {
        *(u16 *)(p + 0xa8) = 0;
        *(int *)(p + 0xa4) = 6;
        if (*(int *)(p + 0x20) == 0)
            g_4be20(*(int *)(p + 0x14), 0x11b54);
        g_165f0(p, *(int *)(*(char **)(p + 0x5c) + 0x20));
        return 0;
    }

    for (i = 0; i < (*(u16 *)(p + 0xa8) >> 7); i++) {
        if (pointcheck(p, x0 + *(u8 *)(p + 0xcc), y0 + i) == 0 &&
            pointcheck(p, x0 + *(u8 *)(p + 0xcd), y0 + i) == 0 &&
            pointcheck(p, x0 + *(u8 *)(p + 0xce), y0 + i) == 0 &&
            pointcheck(p, x0 + *(u8 *)(p + 0xcf), y0 + i) == 0 &&
            pointcheck(p, x0 + *(u8 *)(p + 0xd0), y0 + i) == 0) {
            *(int *)(p + 0x44) += 0x80;
        } else {
            *(u16 *)(p + 0xa8) = 0;
            if (*(int *)(p + 0xa4) == 4)
                *(int *)(p + 0xa4) = 2;
            g_165f0(p, *(int *)(*(char **)(p + 0x5c) + 0x20));
            return 0;
        }
    }

    if (*(u16 *)(p + 0x54) > *(u16 *)(p + 0xa8))
        *(u16 *)(p + 0xa8) += *(u8 *)(p + 0x3e);
    return 1;
}
