/* MATCHED -- row 0x14aa0 (1,565 B, src/g25/g25_14aa0.cpp, G25_14AA.O).
 *
 * Horizontal line-of-sight target scanner on actor `p` (`t_14aa0(p)`).
 * Compiled with the G25 C++ chain (`cc1plus 2.7.2.1` with
 * `src/g25/gcc.opt` + `B1.OPT` + `src/g25/flags_sem.opt`).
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

struct Actor;

struct EntityNode {
    int pad0;
    int x0;                       /* +0x04 */
    int y0;                       /* +0x08 */
    int x1;                       /* +0x0c */
    int y1;                       /* +0x10 */
    Actor *actor;                 /* +0x14 */
    EntityNode *next;             /* +0x18 */
};

struct World {
    char pad0[0x1f58c];
    EntityNode *entities;         /* +0x1f58c */
};

struct Actor {
    char pad0[0x8];
    MapGrid *map;                 /* +0x08 */
    char pad0c[0x14 - 0x0c];
    World *world;                 /* +0x14 */
    char pad18[0x20 - 0x18];
    int kind;                     /* +0x20 */
    char pad24[0x40 - 0x24];
    int x;                        /* +0x40 */
    int y;                        /* +0x44 */
    char pad48[0x4e - 0x48];
    unsigned short sight_range;   /* +0x4e */
    unsigned short rand_mod;      /* +0x50 */
    char pad52[0x9c - 0x52];
    int facing;                   /* +0x9c */
    char pada0[0xa4 - 0xa0];
    int state;                    /* +0xa4 */
    char pada8[0xac - 0xa8];
    Actor *target_primary;        /* +0xac */
    Actor *target_secondary;      /* +0xb0 */
    char padb4[0xc8 - 0xb4];
    unsigned char width;          /* +0xc8 */
    unsigned char height;         /* +0xc9 */
    char padca[0xd4 - 0xca];
    int mask_active;              /* +0xd4 */
    unsigned int mask_x0;         /* +0xd8 */
    unsigned int mask_y0;         /* +0xdc */
    unsigned int mask_x1;         /* +0xe0 */
    unsigned int mask_y1;         /* +0xe4 */
    Anim25 *anim;                 /* +0xe8 */
    char padec[0x168 - 0xec];
    int dead;                     /* +0x168 */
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

extern "C" int t_14aa0(Actor *p)
{
    int bx0, by0, bx1, by1, rx;
    unsigned int d1, d2;
    int state = 0;
    EntityNode *e;
    int i, x_end, y_mid, found;
    int x_start;
    unsigned int dist;

    if (RAND_12C() % p->rand_mod != 0)
        return 0x45;

    if (p->facing != 0) {
        if (p->facing == 3) {
            bx0 = (p->width << 7) + p->x;
            by0 = p->y;
            bx1 = p->sight_range + bx0;
            by1 = (p->height << 7) + by0;
            rx = bx0;
        }
    } else {
        bx0 = p->x - p->sight_range;
        by0 = p->y;
        bx1 = p->x - 0x80;
        by1 = (p->height << 7) + by0;
        rx = bx1;
    }

    e = p->world->entities;
    while (e != 0) {
        if (e->x1 > bx0 && e->x0 < bx1 && e->y1 > by0 && e->y0 < by1) {
            if (e->actor->dead == 1 || e->actor->state == 6) {
                e = e->next;
                continue;
            }
            x_start = ((unsigned int)p->x >> 7) + (p->width >> 1);
            x_end = (unsigned int)(e->x0 + e->x1) >> 8;
            y_mid = (by0 + by1) >> 8;
            if (x_end < x_start) {
                i = x_start;
                x_start = x_end;
                x_end = i;
            }
            found = 0;
            for (i = x_start; i < x_end; i += 8) {
                if (cell(p, i, y_mid) == 1) {
                    found = 1;
                    break;
                }
            }
            if (found == 1) {
                e = e->next;
                continue;
            }
            dist = (e->x0 - rx) * (e->x0 - rx) + (e->y0 - by0) * (e->y0 - by0);
            if (e->actor->kind != 2) {
                if (((state == 1 || state == 3) && d1 > dist) ||
                    state == 2 || state == 0) {
                    d1 = dist;
                    p->target_primary = e->actor;
                    if (state == 2)
                        state = 3;
                    if (state == 0)
                        state = 1;
                }
            } else {
                if (e->actor->facing == p->facing) {
                    e = e->next;
                    continue;
                }
                if (((state == 2 || state == 3) && d2 > dist) ||
                    state == 1 || state == 0) {
                    d2 = dist;
                    p->target_secondary = e->actor;
                    if (state == 1)
                        state = 3;
                    if (state == 0)
                        state = 2;
                }
            }
        }
        e = e->next;
    }

    if (state == 3) {
        state = 4;
        if (d2 < d1)
            state = 5;
    }
    return state;
}
