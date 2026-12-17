/* MATCHED -- row 0x177e0 (g64_177e0, 976 B, carrier src/g64/g64.c).
 *
 * Bounding-box collision / walkability test `t_177e0(p, x, y)`:
 *   Checks that the actor's fixed-point (<< 7) bounding box at (x, y) with
 *   pixel dimensions (p+0xc8, p+0xc9) lies within the map bounds
 *   (map_w << 11, map_h << 11) and that no pixel in [x>>7, (x>>7)+w) x
 *   [y/128, (y>>7)+h) collides according to the shared inline `pointcheck` /
 *   `cellcheck` helpers (identical to adjacent sibling `src/g25/g25_17bb0.cpp`
 *   and `src/g25/g25_188b0.cpp`).  Returns 1 if clear, 0 if out of bounds or
 *   blocked.
 *
 * Compiled with the pinned G64/G25 C++ chain (`extern "C"` selects cc1plus
 * 2.7.2.1 with default flags; no EXTRA_FLAGS needed).
 */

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
int t_177e0(char *p, int x, int y);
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

int t_177e0(char *p, int x, int y)
{
    int i, j;

    if (x < 0 || y < 0)
        return 0;
    if (x + (*(u8 *)(p + 0xc8) << 7) > ((int)*(u16 *)(*(char **)(p + 8) + 0x628) << 11))
        return 0;
    if (y + (*(u8 *)(p + 0xc9) << 7) > ((int)*(u16 *)(*(char **)(p + 8) + 0x62a) << 11))
        return 0;

    for (i = x >> 7; i < (x >> 7) + *(u8 *)(p + 0xc8); i++) {
        for (j = y / 128; j < (y >> 7) + *(u8 *)(p + 0xc9); j++) {
            if (pointcheck(p, i, j))
                return 0;
        }
    }
    return 1;
}
