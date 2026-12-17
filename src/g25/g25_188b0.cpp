/* MATCHED -- row 0x188b0 (1,594 B, src/g25/g25_188b0.cpp, G25_188B.O).
 *
 * Vertical upward/ceiling collision probe on actor `p` (`t_188b0(p)`).
 * Compiled with the G25 C++ chain (`cc1plus 2.7.2.1` with
 * `src/g25/gcc.opt` + `B1.OPT`).
 */

extern "C" {
extern int g_8512c;
extern int g_7512c[];
}

#define RAND_12C() ((g_8512c <= 0x3fff) ? g_7512c[g_8512c++] : (g_8512c = 0, g_7512c[0]))

struct MapGrid {
    char pad0[0x624];
    unsigned short *tiles;        /* +0x624 */
    unsigned short width;         /* +0x628 */
    unsigned short height;        /* +0x62a */
    char pad62c[0x634 - 0x62c];
    unsigned char *sub_ptr[15];   /* +0x634 */
    unsigned char sub_idx[0x960]; /* +0x670 */
    int tile_off[0x960];          /* +0xfd0 */
    unsigned char flags[1];       /* +0x3550 */
};

struct SpriteFrame {
    unsigned short stride;        /* +0x00 */
    unsigned short height;        /* +0x02 */
    unsigned char pixels[1];      /* +0x04 */
};

struct FrameMeta {
    unsigned char f0;
    unsigned char xoff;
    unsigned char yoff;
    unsigned char f3;
};

struct FrameSet {
    SpriteFrame *p[125];          /* +0x000 */
    FrameMeta m[1];               /* +0x1f4 */
};

struct Anim25 {
    char pad0[0x60];
    FrameSet *frames;             /* +0x60 */
    int pad64;
    int cur_frame;                /* +0x68 */
};

struct Actor {
    char pad0[0x8];
    MapGrid *map;                 /* +0x08 */
    char pad0c[0x40 - 0x0c];
    unsigned int x;               /* +0x40 */
    unsigned int y;               /* +0x44 */
    char pad48[0x50 - 0x48];
    unsigned short rand_mod;      /* +0x50 */
    char pad52[0xc8 - 0x52];
    unsigned char width;          /* +0xc8 */
    unsigned char height;         /* +0xc9 */
    char padca[0xd4 - 0xca];
    int mask_active;              /* +0xd4 */
    unsigned int mask_x0;         /* +0xd8 */
    unsigned int mask_y0;         /* +0xdc */
    unsigned int mask_x1;         /* +0xe0 */
    unsigned int mask_y1;         /* +0xe4 */
    Anim25 *anim;                 /* +0xe8 */
};

static inline short plain_tile(Actor *p, unsigned short cx, unsigned short cy)
{
    MapGrid *g = p->map;
    int tile = *(g->tiles + (cx >> 4) + (cy >> 4) * g->width);
    unsigned char fl = ((unsigned char *)g)[tile + 0x3550];

    if (fl & 1) {
        if (*(g->sub_ptr[((unsigned char *)g)[tile + 0x670]] + g->tile_off[tile] + (cx & 0xf) + ((cy & 0xf) << 4)) != 0 || (fl & 0x40))
            return 1;
    }
    return 0;
}

static inline short cell(Actor *p, unsigned short cx, unsigned short cy)
{
    if (p->mask_active == 1) {
        if ((unsigned int)cx << 7 >= p->mask_x0 && (unsigned int)cx << 7 <= p->mask_x1 &&
            (unsigned int)cy << 7 >= p->mask_y0 && (unsigned int)cy << 7 <= p->mask_y1) {
            Anim25 *a = p->anim;
            FrameSet *fs = a->frames;
            int k = a->cur_frame;
            SpriteFrame *bits = fs->p[k];
            int x0 = (int)(p->mask_x0 >> 7) - fs->m[k].xoff;
            int y0 = (int)(p->mask_y0 >> 7) - fs->m[k].yoff;
            int dx = (int)cx - x0;
            int dy = (int)cy - y0;
            if (*(bits->pixels + dx + dy * bits->stride) == 0)
                return plain_tile(p, cx, cy);
            else
                return plain_tile(p, cx, cy) | 1;
        }
    }
    return plain_tile(p, cx, cy);
}

extern "C" int t_188b0(Actor *p)
{
    int i, y0, y1, x0;

    if (RAND_12C() % p->rand_mod != 0)
        return 0x45;

    y0 = (int)(p->y >> 7) + (p->height >> 1);
    y1 = y0 - p->height * 3;
    x0 = (int)(p->x >> 7) + (p->width >> 2);
    if (y1 < 0)
        y1 = 0;

    for (i = y0; i > y1; i -= 8) {
        if (cell(p, x0, i) == 1 ||
            cell(p, x0 + (p->width >> 1), i) == 1) {
            if (y0 - i > p->height * 2)
                return 2;
            return 1;
        }
    }
    return 0;
}
