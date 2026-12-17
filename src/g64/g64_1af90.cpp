/* MATCHED -- row 0x1af90 (g64_1af90, 640 B, object G64_1C01.O, carrier src/g64/g64.c).
 *
 * Pixel-level solid/collision query `t_1af90(b, px, py)`:
 *   Standalone out-of-line version of the actor/map `cell()` / `pointcheck()`
 *   helper inlined across the 0x0a790..0x1c000 actor/tile-collision bank
 *   (identical semantics to `cell()` + `plain_tile()` in `src/g24/g24_a790.cpp`
 *   and `src/g64/g64_177e0.cpp`).
 *
 *   If `b->obj_enable == 1` and `(px << 7, py << 7)` falls inside the active
 *   overlay sprite's bounding box `[obj_x0..obj_x1] x [obj_y0..obj_y1]`, tests
 *   the overlay frame pixel at `(px - x0, py - y0)`:
 *     - zero pixel -> `plain_tile(b, px, py)`
 *     - non-zero pixel -> `plain_tile(b, px, py) | 1` (always 1)
 *   Otherwise returns `plain_tile(b, px, py)`.
 *
 * Compiled with the pinned G64/G25 C++ chain (`extern "C"` selects cc1plus
 * 2.7.2.1 with default flags; no EXTRA_FLAGS needed).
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
    char pad_c[0xd4 - 0xc];
    int obj_enable;              /* +0xd4 */
    u32 obj_x0;                  /* +0xd8 */
    u32 obj_y0;                  /* +0xdc */
    u32 obj_x1;                  /* +0xe0 */
    u32 obj_y1;                  /* +0xe4 */
    Anim24 *obj;                 /* +0xe8 */
};

static inline u16 plain_tile(Actor *b, u16 px, u16 py)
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

extern "C" u16 t_1af90(Actor *b, u16 px, u16 py)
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
