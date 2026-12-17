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
extern int g_8512c;
extern int g_7512c[];
int t_17bb0(char *p);
}

#define RAND_12C() ((g_8512c <= 0x3fff) ? g_7512c[g_8512c++] : (g_8512c = 0, g_7512c[0]))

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

int t_17bb0(char *p)
{
    int i, x0, x1, y0;

    if (RAND_12C() % *(u16 *)(p + 0x50))
        return 0x45;

    y0 = (*(u32 *)(p + 0x44) >> 7) + (*(u8 *)(p + 0xc9) >> 2);
    x0 = (*(u32 *)(p + 0x40) >> 7) + (*(u8 *)(p + 0xc8) >> 1);

    if (*(int *)(p + 0x9c) != 0) {
        if (*(int *)(p + 0x9c) == 3) {
            x1 = x0 + *(u8 *)(p + 0xc8) * 3;
            if (x1 >= ((int)*(u16 *)(*(char **)(p + 8) + 0x628) << 4))
                x1 = ((int)*(u16 *)(*(char **)(p + 8) + 0x628) << 4) - 1;
            for (i = x0; i <= x1; i += 8) {
                if (pointcheck(p, i, y0) == 1 ||
                    pointcheck(p, i, y0 + (*(u8 *)(p + 0xc9) >> 1)) == 1) {
                    if (i - x0 < *(u8 *)(p + 0xc8) * 2)
                        return 1;
                    return 2;
                }
            }
        }
    } else {
        x1 = x0 - *(u8 *)(p + 0xc8) * 3;
        if (x1 < 0)
            x1 = 0;
        for (i = x0; i > x1; i -= 8) {
            if (pointcheck(p, i, y0) == 1 ||
                pointcheck(p, i, y0 + (*(u8 *)(p + 0xc9) >> 1)) == 1) {
                if (x0 - i > *(u8 *)(p + 0xc8) * 2)
                    return 2;
                return 1;
            }
        }
    }
    return 0;
}
