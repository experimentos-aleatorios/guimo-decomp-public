/* MATCHED -- row 0x18ef0 (team_20261114-075309-eff8_18ef0, 1610 B, src/g25/g25.c).
 *
 * Vertical ground/collision probe on actor record `b` (`t_18ef0(b)`).
 * Compiled with the G25 C++ chain (`extern "C"` selects cc1plus 2.7.2.1 with
 * src/g25/gcc.opt + src/g25/flags_sem.opt).
 *
 * Key structural facts measured from the target slice 0x18ef0..0x1953a:
 *   1. Random-frequency gate `if (RAND_12C() % b->f50 != 0) return 0x45;`
 *      uses the G25 ternary `RAND_12C()` macro under `cc1plus`, distributing
 *      `% b->f50` across both arms and emitting `setne %al; test %al, %al`.
 *   2. Each cell probe (`cell`) checks an optional sprite collision mask
 *      (`b->d4 == 1`, bounding box `[d8..e0] x [dc..e4]`, `b->e8->frames->p[k]`)
 *      and falls through or ORs with `plain_tile(b, px, py)`:
 *      `bits[...] == 0 ? plain_tile(...) : (plain_tile(...) | 1)`, yielding
 *      the three inlined `plain_tile` expansions per `cell` call.
 *   3. `plain_tile` indexes 16-bit tile IDs via `*(g->tiles + (px >> 4) +
 *      (py >> 4) * g->width)` and tests `flags[tile]` bit 0, pixel nonzero in
 *      `sub_ptr[sub_idx[tile]] + tile_off[tile] + (px & 0xf) + ((py & 0xf) << 4)`,
 *      or `flags[tile]` bit 6 (`0x40`).
 */
extern "C" {
extern int g_8512c;
extern int g_7512c[];
}

#define RAND_12C() ((g_8512c <= 0x3fff) ? g_7512c[g_8512c++] : (g_8512c = 0, g_7512c[0]))

struct MapGrid {
    char pad0[0x624];
    unsigned short *tiles;       /* +0x624 */
    unsigned short width;        /* +0x628 */
    unsigned short height;       /* +0x62a */
    char pad62c[0x634 - 0x62c];
    unsigned char *sub_ptr[15];  /* +0x634 */
    unsigned char sub_idx[0x960];/* +0x670 */
    int tile_off[0x960];         /* +0xfd0 */
    unsigned char flags[1];      /* +0x3550 */
};

struct FrameMeta {
    unsigned char f0;
    unsigned char xoff;
    unsigned char yoff;
    unsigned char f3;
};

struct FrameSet {
    unsigned char *p[125];       /* +0x000 */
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
    char pad_c[0x34];
    unsigned int f40;            /* +0x40 */
    unsigned int f44;            /* +0x44 */
    char pad48[0x8];
    unsigned short f50;          /* +0x50 */
    char pad52[0x76];
    unsigned char c8;            /* +0xc8 */
    unsigned char c9;            /* +0xc9 */
    char padca[0xa];
    int d4;                      /* +0xd4 */
    unsigned int d8;             /* +0xd8 */
    unsigned int dc;             /* +0xdc */
    unsigned int e0;             /* +0xe0 */
    unsigned int e4;             /* +0xe4 */
    Anim25 *e8;                  /* +0xe8 */
};

static inline short plain_tile(Blk *b, unsigned short px, unsigned short py)
{
    MapGrid *g = b->p8;
    int tile = *(g->tiles + (px >> 4) + (py >> 4) * g->width);
    unsigned char fl = ((unsigned char *)g)[tile + 0x3550];

    if (fl & 1) {
        if (*(g->sub_ptr[((unsigned char *)g)[tile + 0x670]] + g->tile_off[tile] + (px & 0xf) + ((py & 0xf) << 4)) != 0 || (fl & 0x40))
            return 1;
    }
    return 0;
}

static inline short cell(Blk *b, unsigned short px, unsigned short py)
{
    if (b->d4 == 1) {
        if ((unsigned int)px << 7 >= b->d8 && (unsigned int)px << 7 <= b->e0 &&
            (unsigned int)py << 7 >= b->dc && (unsigned int)py << 7 <= b->e4) {
            Anim25 *a = b->e8;
            FrameSet *gr = a->frames;
            int k = a->cur_frame;
            unsigned char *bits = gr->p[k];
            int x0 = (int)(b->d8 >> 7) - gr->m[k].xoff;
            int y0 = (int)(b->dc >> 7) - gr->m[k].yoff;
            int dx = (int)px - x0;
            int dy = (int)py - y0;
            if (*(bits + 4 + dx + dy * *(unsigned short *)bits) == 0)
                return plain_tile(b, px, py);
            else
                return plain_tile(b, px, py) | 1;
        }
    }
    return plain_tile(b, px, py);
}

extern "C" int t_18ef0(Blk *b)
{
    int c_54, c_50, c_4c, c_48;
    char found;

    if (RAND_12C() % b->f50 != 0)
        return 0x45;

    c_50 = (int)(b->f44 >> 7) + (b->c9 >> 1);
    c_4c = c_50 + b->c9 * 3;
    c_48 = (int)(b->f40 >> 7) + (b->c8 >> 2);
    if (c_4c >= ((int)b->p8->height << 4))
        c_4c = ((int)b->p8->height << 4) - 1;

    for (c_54 = c_50; c_54 <= c_4c; c_54 += 8) {
        found = 0;
        if (cell(b, c_48, c_54) == 1)
            goto hit;
        if (cell(b, c_48 + (b->c8 >> 1), c_54) == 1) {
        hit:
            found = 1;
        }
        if (found) {
            if (c_54 - c_50 < b->c9 * 2)
                return 1;
            return 2;
        }
    }
    return 0;
}
