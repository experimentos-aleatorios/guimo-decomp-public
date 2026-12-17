/* MATCHED -- row 0xfb10 (G24_6A33.O, 3508 B, carrier src/g24/g24.c).
 *
 * Five-way actor tile & sprite-mask collision probe (`t_0fb10(b)`).
 * Compiled with the G24 C++ chain (`extern "C"` selects cc1plus 2.7.2.1 with
 * src/g24/gcc.opt + src/g24/flags_sem.opt + -malign-jumps=4).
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
    char pad48[0xa4 - 0x48];
    int mode;                    /* +0xa4 */
    u16 timer;                   /* +0xa8 */
    char padaa[0xc9 - 0xaa];
    u8 foot_y;                   /* +0xc9 */
    char padca[0xcc - 0xca];
    u8 probe_x[5];               /* +0xcc..0xd0 */
    char padd1[0xd4 - 0xd1];
    int obj_enable;              /* +0xd4 */
    u32 obj_x0;                  /* +0xd8 */
    u32 obj_y0;                  /* +0xdc */
    u32 obj_x1;                  /* +0xe0 */
    u32 obj_y1;                  /* +0xe4 */
    Anim24 *obj;                 /* +0xe8 */
    char padec[0x118 - 0xec];
    int disabled;                /* +0x118 */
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

extern "C" int t_0fb10(Actor *b)
{
    int x0, y0;

    if (b->disabled == 1)
        return 0;
    if (b->mode == 3 || b->mode == 4)
        return 1;

    x0 = (int)(b->x >> 7);
    y0 = (int)(b->y >> 7) + b->foot_y;

    if (cell(b, x0 + b->probe_x[0], y0) == 0 &&
        cell(b, x0 + b->probe_x[1], y0) == 0 &&
        cell(b, x0 + b->probe_x[2], y0) == 0 &&
        cell(b, x0 + b->probe_x[3], y0) == 0 &&
        cell(b, x0 + b->probe_x[4], y0) == 0) {
        b->timer = 0;
        b->mode = 4;
        return 0;
    }
    return 1;
}
