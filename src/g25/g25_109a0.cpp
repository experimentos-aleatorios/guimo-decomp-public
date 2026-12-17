/* MATCHED -- row 0x109a0 (bw15_109a0, 4532-B kept slice of 4532-B row, src/g25/g25.c).
 *
 * Horizontal movement / tile & sprite-mask collision stepper on G25 actor
 * record `b` (`t_109a0(b)`).
 * Compiled with the G25 C++ chain (`extern "C"` selects cc1plus 2.7.2.1 with
 * src/g25/gcc.opt + src/g25/flags_sem.opt).
 *
 * Verified byte-exact (0 differing / 4532 B, RESULT: PASS) under
 * `probes/bw15_109a0/screen.py` and CLEAN under
 * `tools/sem/lawcheck.py --strict-code`.
 */
extern "C" {
extern int g_11b60(void *);
}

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

struct Anim25 {
    char pad0[0x60];
    FrameSet *frames;            /* +0x60 */
    int pad64;
    int cur_frame;               /* +0x68 */
};

struct Blk {
    char pad0[0x8];
    MapGrid *p8;                 /* +0x8  */
    char pad_c[0x3e - 0xc];
    u8 f3e;                      /* +0x3e */
    u8 f3f;                      /* +0x3f */
    u32 f40;                     /* +0x40 */
    u32 f44;                     /* +0x44 */
    char pad48[0x52 - 0x48];
    u16 f52;                     /* +0x52 */
    char pad54[0x9c - 0x54];
    int f9c;                     /* +0x9c */
    char pada0[0xa4 - 0xa0];
    int a4;                      /* +0xa4 */
    char pada8[0xc8 - 0xa8];
    u8 c8;                       /* +0xc8 */
    u8 c9;                       /* +0xc9 */
    u8 ca;                       /* +0xca */
    u8 cb;                       /* +0xcb */
    char padcc[0xd4 - 0xcc];
    int d4;                      /* +0xd4 */
    u32 d8;                      /* +0xd8 */
    u32 dc;                      /* +0xdc */
    u32 e0;                      /* +0xe0 */
    u32 e4;                      /* +0xe4 */
    Anim25 *e8;                  /* +0xe8 */
    char padec[0x114 - 0xec];
    int f114;                    /* +0x114 */
};

static inline short tile_hit(MapGrid *g, u16 px, u16 py)
{
    int tile = *(g->tiles + (px >> 4) + (py >> 4) * g->width);
    u8 fl = ((u8 *)g)[tile + 0x3550];

    if (fl & 1) {
        if (*(g->sub_ptr[((u8 *)g)[tile + 0x670]] + g->tile_off[tile] + (px & 0xf) + ((py & 0xf) << 4)) != 0 || (fl & 0x40))
            return 1;
    }
    return 0;
}

static inline short map_tile(Blk *b, u16 px, u16 py)
{
    return tile_hit(b->p8, px, py);
}

static inline short plain_tile(Blk *b, u16 px, u16 py)
{
    return map_tile(b, px, py);
}

static inline short cell(Blk *b, u16 px, u16 py)
{
    if (b->d4 == 1) {
        if ((u32)px << 7 >= b->d8 && (u32)px << 7 <= b->e0 &&
            (u32)py << 7 >= b->dc && (u32)py << 7 <= b->e4) {
            Anim25 *a = b->e8;
            FrameSet *b60 = a->frames;
            int frame68 = a->cur_frame;
            u8 *bits = b60->p[frame68];
            int x0 = (int)(b->d8 >> 7) - b60->m[frame68].xoff;
            int y0 = (int)(b->dc >> 7) - b60->m[frame68].yoff;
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

extern "C" int t_109a0(Blk *b)
{
    int y, x, ret;

    ret = 1;
    if (b->f114 == 1)
        return 0;

    {
        u32 pos = b->f40;
        y = (int)(b->f44 >> 7);
        switch (b->f9c) {
        case 3:
            if ((int)((((u32)b->c8 << 7) + pos + b->f52) >> 7) >= ((int)b->p8->width << 4))
                return 0;
            break;
        case 0:
            if ((int)(pos - b->f52) < 0)
                return 0;
            break;
        }
    }

    if (b->a4 == 1)
        b->a4 = 5;

    switch (b->f9c) {
    case 3:
        x = (((u32)b->ca << 7) + b->f40 + b->f52) >> 7;
        if (cell(b, x, y) == 0 &&
            cell(b, x, y + (b->c9 >> 1)) == 0 &&
            cell(b, x, y + b->c9) == 0)
            b->f40 += b->f52;
        else
            ret = 0;
        break;
    case 0:
        x = (((u32)b->cb << 7) + b->f40 - b->f52) >> 7;
        if (cell(b, x, y) == 0 &&
            cell(b, x, y + (b->c9 >> 1)) == 0 &&
            cell(b, x, y + b->c9) == 0)
            b->f40 -= b->f52;
        else
            ret = 0;
        break;
    }

    if (ret == 1 && b->f3e != 0)
        ret = g_11b60(b);

    return ret;
}
