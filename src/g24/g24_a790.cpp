/* MATCHED -- row 0xa790 (G24_0001.O, 21365 B, kept 21364 B + 1 B tail at 0xfb04,
 * carrier src/g24/g24.c).
 *
 * Horizontal actor movement, wall collision, slope step-up / step-down, and
 * ground-support check (`t_0a790(b)`).  Inlines `cell()` 29 times (87 copies of
 * `plain_tile()`).  Compiled with the G24 C++ chain (`extern "C"` selects
 * pinned native cc1plus 2.7.2.1 with `src/g24/gcc.opt` + `src/g24/flags_sem.opt`).
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct MapGrid {
    char pad0[0x624];
    u16 *tiles;                  /* +0x624 */
    u16 width;                   /* +0x628 */
    u16 height;                  /* +0x62a */
    char pad62c[0x634 - 0x62c];
    u8 *sub_ptr[15];             /* +0x634 */
    u8 sub_idx[0x960];           /* +0x670 */
    int tile_off[0x960];         /* +0xfd0 */
    u8 flags[1];                 /* +0x3550 */
};

struct FrameMeta {
    u8 f0;
    u8 xoff;
    u8 yoff;
    u8 f3;
};

struct FrameSet {
    u8 *p[125];                  /* +0x000 */
    FrameMeta m[1];              /* +0x1f4 */
};

struct Anim24 {
    char pad0[0x60];
    FrameSet *frames;            /* +0x60 */
    int pad64;
    int cur_frame;               /* +0x68 */
};

struct Actor {
    char pad0[0x8];
    MapGrid *map;                /* +0x8 */
    char pad_c[0x40 - 0xc];
    u32 x;                       /* +0x40 */
    u32 y;                       /* +0x44 */
    char pad48[0x52 - 0x48];
    u16 speed;                   /* +0x52 */
    char pad54[0x9c - 0x54];
    int dir;                     /* +0x9c */
    int pada0;
    int mode;                    /* +0xa4 */
    u16 timer;                   /* +0xa8 */
    char padaa[0xc8 - 0xaa];
    u8 width;                    /* +0xc8 */
    u8 foot_y;                   /* +0xc9 */
    u8 right_x;                  /* +0xca */
    u8 left_x;                   /* +0xcb */
    u8 probe_x[5];               /* +0xcc..0xd0 */
    char padd1[0xd4 - 0xd1];
    int obj_enable;              /* +0xd4 */
    u32 obj_x0;                  /* +0xd8 */
    u32 obj_y0;                  /* +0xdc */
    u32 obj_x1;                  /* +0xe0 */
    u32 obj_y1;                  /* +0xe4 */
    Anim24 *obj;                 /* +0xe8 */
    char padec[0x100 - 0xec];
    int disabled;                /* +0x100 */
};

static inline short plain_tile(Actor *b, u16 px, u16 py)
{
    MapGrid *g = b->map;
    int tile = *(g->tiles + (px >> 4) + (py >> 4) * g->width);
    u8 fl = ((u8 *)g)[tile + 0x3550];

    if (fl & 1) {
        if (*(g->sub_ptr[((u8 *)g)[tile + 0x670]] + g->tile_off[tile] + (px & 0xf) + ((py & 0xf) << 4)) != 0 || (fl & 0x40))
            return 1;
    }
    return 0;
}

static inline short cell(Actor *b, u16 px, u16 py)
{
    if (b->obj_enable == 1) {
        if ((u32)px << 7 >= b->obj_x0 && (u32)px << 7 <= b->obj_x1 &&
            (u32)py << 7 >= b->obj_y0 && (u32)py << 7 <= b->obj_y1) {
            Anim24 *a = b->obj;
            FrameSet *b60 = a->frames;
            int frame68 = a->cur_frame;
            u8 *bits = b60->p[frame68];
            int x0 = (int)(b->obj_x0 >> 7) - b60->m[frame68].xoff;
            int y0 = (int)(b->obj_y0 >> 7) - b60->m[frame68].yoff;
            int dx = (int)px - x0;
            int dy = (int)py - y0;
            if (*(bits + 4 + dx + dy * *(u16 *)bits) == 0)
                return plain_tile(b, px, py);
            else
                return plain_tile(b, px, py) | 1;
        }
    }
    return plain_tile(b, px, py);
}

extern "C" int t_0a790(Actor *b)
{
    int x0, y0;
    int i;
    u8 max_step;
    int ret = 1;
    int probe_x;
    int half_h;

    if (b->disabled == 1)
        return 0;

    x0 = (int)(b->x >> 7);
    y0 = (int)(b->y >> 7);

    switch (b->dir) {
    case 3:
        if ((int)(((b->width << 7) + b->x + b->speed) >> 7) >= (b->map->width << 4))
            return 0;
        break;
    case 0:
        if ((int)(b->x - b->speed) < 0)
            return 0;
        break;
    }

    if (b->mode == 1)
        b->mode = 2;

    max_step = 0;
    if (b->mode == 2)
        max_step = b->left_x;

    switch (b->dir) {
    case 3: {
        u32 edge_x = (b->right_x << 7) + b->x;
        u32 step = b->speed + 0x100;
        probe_x = (int)((edge_x + step) >> 7);
        half_h = (b->foot_y - max_step) >> 1;
        if (cell(b, probe_x, y0 + 1) == 0 &&
            cell(b, probe_x, y0 + ((u32)half_h >> 1)) == 0 &&
            cell(b, probe_x, y0 + half_h) == 0 &&
            cell(b, probe_x, y0 + half_h + (half_h >> 1)) == 0 &&
            cell(b, probe_x - 2, y0 + (half_h + half_h)) == 0) {
            b->x += b->speed;
            x0 = (int)(b->x >> 7);
            y0 += b->foot_y;
            if (b->mode == 2) {
                for (i = 0; i <= max_step; i++) {
                    if (cell(b, x0 + b->right_x, (y0 - i) - 1) == 0) {
                        if (i != 0) {
                            b->y -= i << 7;
                            return 1;
                        }
                        break;
                    }
                }
                for (i = 0; i <= max_step; i++) {
                    if (cell(b, x0 + b->left_x, y0 + i) == 1) {
                        if (i == 0)
                            return 1;
                        if (cell(b, x0 + b->probe_x[0], y0) != 0 ||
                            cell(b, x0 + b->probe_x[1], y0) != 0 ||
                            cell(b, x0 + b->probe_x[2], y0) != 0 ||
                            cell(b, x0 + b->probe_x[3], y0) != 0 ||
                            cell(b, x0 + b->probe_x[4], y0) != 0) {
                        } else {
                            b->y += i << 7;
                        }
                        return 1;
                    }
                }
            }
        } else {
            y0 += b->foot_y;
            ret = 0;
        }
        break;
    }
    case 0: {
        u32 edge_x = (b->left_x << 7) + b->x;
        u32 step = b->speed + 0x100;
        probe_x = (int)((edge_x - step) >> 7);
        half_h = (b->foot_y - max_step) >> 1;
        if (cell(b, probe_x, y0 + 1) == 0 &&
            cell(b, probe_x, y0 + ((u32)half_h >> 1)) == 0 &&
            cell(b, probe_x, y0 + half_h) == 0 &&
            cell(b, probe_x, y0 + half_h + (half_h >> 1)) == 0 &&
            cell(b, probe_x + 2, y0 + (half_h + half_h)) == 0) {
            b->x -= b->speed;
            x0 = (int)(b->x >> 7);
            y0 += b->foot_y;
            if (b->mode == 2) {
                for (i = 0; i <= max_step; i++) {
                    if (cell(b, x0 + b->left_x, (y0 - i) - 1) == 0) {
                        if (i != 0) {
                            b->y -= i << 7;
                            return 1;
                        }
                        break;
                    }
                }
                for (i = 0; i <= max_step; i++) {
                    if (cell(b, x0 + b->right_x, y0 + i) == 1) {
                        if (i == 0)
                            return 1;
                        if (cell(b, x0 + b->probe_x[0], y0) != 0 ||
                            cell(b, x0 + b->probe_x[1], y0) != 0 ||
                            cell(b, x0 + b->probe_x[2], y0) != 0 ||
                            cell(b, x0 + b->probe_x[3], y0) != 0 ||
                            cell(b, x0 + b->probe_x[4], y0) != 0) {
                        } else {
                            b->y += i << 7;
                        }
                        return 1;
                    }
                }
            }
        } else {
            y0 += b->foot_y;
            ret = 0;
        }
        break;
    }
    }

    if (b->mode == 1 || b->mode == 2) {
        if (cell(b, x0 + b->probe_x[0], y0) == 0 &&
            cell(b, x0 + b->probe_x[1], y0) == 0 &&
            cell(b, x0 + b->probe_x[2], y0) == 0 &&
            cell(b, x0 + b->probe_x[3], y0) == 0 &&
            cell(b, x0 + b->probe_x[4], y0) == 0) {
            b->timer = 0;
            b->mode = 4;
        }
    }

    return ret;
}
