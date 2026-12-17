/* MATCHED -- row 0x35cc8 (768 B, src/g64/g64.c).
 *
 * Vertical upward-movement / overhead-clearance step `t_35cc8(b)`:
 *   Probes a single collision point at horizontal sprite center
 *   `(b->x >> 7) + (b->frames->w >> 1)` and `(b->y >> 7) - 78` via the shared
 *   inline `cell` / `plain_tile` collision helper.  If clear, advances the
 *   actor upward (`b->y -= b->speed`); otherwise transitions `b->mode = 4`.
 *
 * Compiled with plain C (cc1 2.7.2.1) and the default g64 flag chain
 * (`src/g25/gcc.opt` + B1: `-O3 -Wall -fomit-frame-pointer -m486
 *  -malign-functions=4 -malign-loops=2 -malign-jumps=4`), no EXTRA_FLAGS.
 *
 * Trailing `__asm__(".align 4");` reproduces the 10-B inter-function 16-B
 * alignment pad (`8d 76 00 8d b4 26 00 00 00 00`, 0x35fbe..0x35fc8).
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x624];
    u16 *tiles;                  /* +0x624 */
    u16 width;                   /* +0x628 */
    u16 height;                  /* +0x62a */
    char pad62c[0x634 - 0x62c];
    u8 *sub_ptr[15];             /* +0x634 */
    u8 sub_idx[0x960];           /* +0x670 */
    int tile_off[0x960];         /* +0xfd0 */
    u8 flags[1];                 /* +0x3550 */
} MapGrid;

typedef struct {
    u8 f0;
    u8 xoff;
    u8 yoff;
    u8 f3;
} FrameMeta;

typedef struct {
    u8 *p[125];                  /* +0x000 */
    FrameMeta m[125];            /* +0x1f4 */
    char pad3e8[0x3fc - 0x3e8];
    u8 w;                        /* +0x3fc */
    u8 h;                        /* +0x3fd */
} FrameSet;

typedef struct {
    char pad0[0x60];
    FrameSet *frames;            /* +0x60 */
    int pad64;
    int cur_frame;               /* +0x68 */
} Anim;

typedef struct {
    char pad0[0x8];
    MapGrid *map;                /* +0x8 */
    char pad_c[0x40 - 0xc];
    u32 x;                       /* +0x40 */
    u32 y;                       /* +0x44 */
    char pad48[0x52 - 0x48];
    u16 speed;                   /* +0x52 */
    char pad54[0x60 - 0x54];
    FrameSet *frames;            /* +0x60 */
    char pad64[0xa4 - 0x64];
    int mode;                    /* +0xa4 */
    char pada8[0xd4 - 0xa8];
    int obj_enable;              /* +0xd4 */
    u32 obj_x0;                  /* +0xd8 */
    u32 obj_y0;                  /* +0xdc */
    u32 obj_x1;                  /* +0xe0 */
    u32 obj_y1;                  /* +0xe4 */
    Anim *obj;                   /* +0xe8 */
} Actor;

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
            Anim *a = b->obj;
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

void t_35cc8(Actor *b)
{
    if (cell(b, (b->x >> 7) + (b->frames->w >> 1), (b->y >> 7) - 78) == 0) {
        b->y -= b->speed;
    } else {
        b->mode = 4;
    }
}
__asm__(".align 4");
