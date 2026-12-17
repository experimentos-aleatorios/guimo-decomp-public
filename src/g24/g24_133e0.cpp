/* MATCHED -- row 0x133e0 (5,820 B, src/g24/g24_133e0.cpp, G24_133E.O).
 *
 * Vertical collision probes (`t_133e0` downward step, `t_14220` upward step).
 * Compiled with the G24 C++ chain (`cc1plus 2.7.2.1` with
 * `src/g24/gcc.opt` + `B1.OPT` + `src/g24/flags_sem.opt`).
 */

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

struct Anim {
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
    char pad48[0xc9 - 0x48];
    unsigned char height;         /* +0xc9 */
    char padca[0xcc - 0xca];
    unsigned char probe_x[5];     /* +0xcc..+0xd0 */
    char padd1[0xd4 - 0xd1];
    int mask_active;              /* +0xd4 */
    unsigned int mask_x0;         /* +0xd8 */
    unsigned int mask_y0;         /* +0xdc */
    unsigned int mask_x1;         /* +0xe0 */
    unsigned int mask_y1;         /* +0xe4 */
    Anim *anim;                   /* +0xe8 */
    char padec[0x114 - 0xec];
    int move_locked;              /* +0x114 */
};

static inline int plain_tile(Actor *p, unsigned short cx, unsigned short cy)
{
    MapGrid *g = p->map;
    int tile = *(g->tiles + (cx >> 4) + (cy >> 4) * g->width);
    unsigned char fl = ((unsigned char *)g)[tile + 0x3550];

    if (fl & 1) {
        if (*(g->sub_ptr[((unsigned char *)g)[tile + 0x670]] + g->tile_off[tile] + (cx & 0xf) + ((cy & 0xf) << 4)) != 0 ||
            (fl & 0x40))
            return 1;
    }
    return 0;
}

static inline short cell(Actor *p, unsigned short cx, unsigned short cy)
{
    if (p->mask_active == 1) {
        if (((unsigned int)cx << 7) >= p->mask_x0 && ((unsigned int)cx << 7) <= p->mask_x1 &&
            ((unsigned int)cy << 7) >= p->mask_y0 && ((unsigned int)cy << 7) <= p->mask_y1) {
            Anim *a = p->anim;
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

extern "C" int t_133e0(Actor *p, int a1)
{
    int x0, y0, i;

    if (p->move_locked == 1)
        return 0;

    x0 = p->x >> 7;
    y0 = p->y >> (7 + p->height);

    if ((a1 >> 7) + y0 > (p->map->height << 4))
        return 0;

    for (i = 0; i < (a1 >> 7); i++) {
        if (cell(p, x0 + p->probe_x[0], y0 + i) == 0 &&
            cell(p, x0 + p->probe_x[1], y0 + i) == 0 &&
            cell(p, x0 + p->probe_x[2], y0 + i) == 0 &&
            cell(p, x0 + p->probe_x[3], y0 + i) == 0 &&
            cell(p, x0 + p->probe_x[4], y0 + i) == 0) {
            p->y += 0x80;
        } else {
            return 0;
        }
    }
    return 1;
}

extern "C" int t_14220(Actor *p, int a1)
{
    int x0, y0, i;

    if (p->move_locked == 1)
        return 0;

    x0 = p->x >> 7;
    y0 = p->y >> 7;

    if (y0 - (a1 >> 7) < 0)
        return 0;

    for (i = 0; i < (a1 >> 7); i++) {
        if (cell(p, x0 + p->probe_x[0], y0 - i) == 0 &&
            cell(p, x0 + p->probe_x[2], y0 - i) == 0 &&
            cell(p, x0 + p->probe_x[4], y0 - i) == 0) {
            p->y -= 0x80;
        } else {
            return 0;
        }
    }
    return 1;
}
