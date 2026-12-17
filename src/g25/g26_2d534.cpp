typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct SpriteFrame {
    u16 width;
    u16 height;
    u8 pixels[1];
};

struct FrameMeta {
    u8 f0;
    u8 xoff;
    u8 yoff;
    u8 f3;
};

struct FrameSet {
    SpriteFrame *frames[125]; /* +0x000 */
    FrameMeta meta[1];        /* +0x1f4 */
};

struct AnimObj {
    char pad00[0x60];
    FrameSet *frameset;       /* +0x60 */
    int pad64;
    int cur_frame;            /* +0x68 */
};

struct MapGrid {
    char pad00[0x624];
    u16 *tiles;               /* +0x624 */
    u16 width;                /* +0x628 */
    u16 height;               /* +0x62a */
    char pad62c[0x634 - 0x62c];
    u8 *sub_ptr[15];          /* +0x634 */
    u8 sub_idx[0x960];        /* +0x670 */
    int tile_off[0x960];      /* +0xfd0 */
    u8 flags[1];              /* +0x3550 */
};

struct Actor {
    int pad00;
    int f04;                  /* +0x04 */
    MapGrid *map;             /* +0x08 */
    int f0c;                  /* +0x0c */
    int f10;                  /* +0x10 */
    void *world;              /* +0x14 */
    char pad18[0x3e - 0x18];
    u8 accel_y;               /* +0x3e */
    u8 pad3f;
    u32 x;                    /* +0x40 */
    u32 y;                    /* +0x44 */
    char pad48[0x52 - 0x48];
    u16 speed_x;              /* +0x52 */
    u16 max_fall;             /* +0x54 */
    char pad56[0x5c - 0x56];
    int *sfx_table;           /* +0x5c */
    int pad60;
    int prev_state;           /* +0x64 */
    char pad68[0x9c - 0x68];
    int dir;                  /* +0x9c */
    int pad_a0;
    int state;                /* +0xa4 */
    u16 fall_vel;             /* +0xa8 */
    u16 rise_vel;             /* +0xaa */
    char pad_ac[0xc8 - 0xac];
    u8 width;                 /* +0xc8 */
    u8 height;                /* +0xc9 */
    char pad_ca[0xd4 - 0xca];
    int has_sprite_mask;      /* +0xd4 */
    u32 mask_x0;              /* +0xd8 */
    u32 mask_y0;              /* +0xdc */
    u32 mask_x1;              /* +0xe0 */
    u32 mask_y1;              /* +0xe4 */
    AnimObj *mask_anim;       /* +0xe8 */
    char pad_ec[0x1c0 - 0xec];
    int phase;                /* +0x1c0 */
};

extern "C" {
extern int g_8512c;
extern int g_7512c[];
extern void g_165f0(Actor *, int);
extern void g_9740(void *, void *, int, MapGrid *, int, int);
extern void g_2c9f4(void *);
extern void g_49840(void *, void *, u16, u16, int);
int t_2d534(Actor *p);
}

#define RAND_12C() ((g_8512c <= 0x3fff) ? g_7512c[g_8512c++] : (g_8512c = 0, g_7512c[0]))

enum {
    kSubVtableAddr = 0x2e084
};

struct BaseObj {
    char pad[0x1bc];
    BaseObj(void *world, int f04, MapGrid *map, int f0c, int f10) {
        g_9740(this, world, f04, map, f0c, f10);
    }
};

struct Sub : BaseObj {
    u32 vptr;
    int phase;
    Sub(void *world, int f04, MapGrid *map, int f0c, int f10)
        : BaseObj(world, f04, map, f0c, f10) {
        vptr = kSubVtableAddr;
        g_2c9f4(this);
    }
};

static inline int cellcheck(Actor *p, u16 cx, u16 cy)
{
    MapGrid *g = p->map;
    int idx = (g->tiles + (cx >> 4))[(cy >> 4) * g->width];
    u8 fl = *(g->flags + idx);

    if (fl & 1) {
        u8 *e = g->sub_ptr[*(g->sub_idx + idx)];
        int cx0 = cx & 0xf;
        int cy0 = (cy & 0xf) * 16;
        e += g->tile_off[idx];
        e += cx0;
        if (e[cy0] != 0 || (fl & 0x40))
            return 1;
    }
    return 0;
}

static inline short pointcheck(Actor *p, u16 cx, u16 cy)
{
    if (p->has_sprite_mask == 1) {
        u32 x = cx;
        if ((x << 7) >= p->mask_x0 && (x << 7) <= p->mask_x1) {
            u32 y = cy;
            u32 dc;
            if ((y << 7) >= (dc = p->mask_y0) && (y << 7) <= p->mask_y1) {
                AnimObj *a = p->mask_anim;
                FrameSet *fs = a->frameset;
                int k = a->cur_frame;
                SpriteFrame *sf = fs->frames[k];
                int x0 = (int)(p->mask_x0 >> 7) - fs->meta[k].xoff;
                int y0 = (int)(dc >> 7) - fs->meta[k].yoff;
                if ((sf->pixels + (x - x0))[(y - y0) * sf->width] == 0)
                    return cellcheck(p, cx, cy);
                else
                    return cellcheck(p, cx, cy) | 1;
            }
        }
    }
    return cellcheck(p, cx, cy);
}

int t_2d534(Actor *p)
{
    int i, j;

    p->prev_state = p->state;
    if (p->phase < 0) {
        if (p->rise_vel > p->accel_y) {
            p->rise_vel -= p->accel_y;
        } else {
            p->rise_vel = 0;
            p->phase = 1;
        }
        p->y -= p->rise_vel;
    } else {
        if (p->max_fall > p->fall_vel) {
            p->fall_vel += p->accel_y;
        }
        p->y += p->fall_vel;
    }
    if (p->dir == 0) {
        p->x += p->speed_x;
    }
    if (p->dir == 3) {
        p->x -= p->speed_x;
    }
    i = (p->x >> 7) + (p->width >> 1);
    j = (p->y >> 7) + (p->height >> 1);
    if (j >= (int)(p->map->height << 4) || j < 0) {
        g_165f0(p, p->sfx_table[0]);
        return 0;
    }
    if (i >= (int)(p->map->width << 4) || i < 0) {
        g_165f0(p, p->sfx_table[0]);
        return 0;
    }
    if (pointcheck(p, i, j) == 1) {
        g_165f0(p, p->sfx_table[0]);
        return 0;
    }
    if (RAND_12C() % 6 == 0) {
        g_49840(p->world,
                new Sub(p->world, p->f04, p->map, p->f0c, p->f10),
                (u16)(p->x >> 7),
                (u16)(p->y >> 7),
                1);
    }
    return 1;
}
