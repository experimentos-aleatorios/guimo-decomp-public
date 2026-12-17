/* Row 0x2c3e4 (1,331 B, G26_2C3E.O) -- clean C++ refactor.
 *
 * Projectile/debris actor update (`t_2c3e4`):
 *   - Updates vertical velocity (rising deceleration with phase flip, or
 *     falling acceleration capped by `max_fall`) and horizontal step.
 *   - Bounds-checks actor center against map dimensions and probes solid
 *     geometry via `pointcheck` (optional sprite collision mask + tilemap
 *     pixel/flag lookup in `plain_tile`).
 *   - On survival, spawns a trailing particle (`ActiveParticle` or
 *     `InactiveParticle`, depending on world state) with 1-in-6 probability.
 */

struct SpriteFrame {
    unsigned short width;
    unsigned short height;
    unsigned char pixels[1];
};

struct FrameMeta {
    unsigned char f0;
    unsigned char xoff;
    unsigned char yoff;
    unsigned char f3;
};

struct FrameSet {
    SpriteFrame *p[125];         /* +0x000 */
    FrameMeta m[1];              /* +0x1f4 */
};

struct SpriteAnim {
    char pad0[0x60];
    FrameSet *frames;            /* +0x60 */
    int pad64;
    int cur_frame;               /* +0x68 */
};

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

struct WorldState {
    char pad0[0x14];
    int active;                  /* +0x14 */
};

struct WorldCtx {
    char pad0[0x1f5e8];
    WorldState *state;           /* +0x1f5e8 */
};

struct Actor {
    char pad00[0x4];
    int f04;                     /* +0x04 */
    MapGrid *map;                /* +0x08 */
    int f0c;                     /* +0x0c */
    int f10;                     /* +0x10 */
    WorldCtx *world;             /* +0x14 */
    char pad18[0x3e - 0x18];
    unsigned char gravity;       /* +0x3e */
    unsigned char pad3f;
    unsigned int x;              /* +0x40 */
    unsigned int y;              /* +0x44 */
    char pad48[0x52 - 0x48];
    unsigned short move_dx;      /* +0x52 */
    unsigned short max_fall;     /* +0x54 */
    char pad56[0x64 - 0x56];
    int anim_state;              /* +0x64 */
    char pad68[0x9c - 0x68];
    int move_dir;                /* +0x9c */
    int pada0;
    int state;                   /* +0xa4 */
    unsigned short fall_speed;   /* +0xa8 */
    unsigned short rise_speed;   /* +0xaa */
    char padac[0xc8 - 0xac];
    unsigned char width;         /* +0xc8 */
    unsigned char height;        /* +0xc9 */
    char padca[0xd4 - 0xca];
    int has_mask;                /* +0xd4 */
    unsigned int mask_x0;        /* +0xd8 */
    unsigned int mask_y0;        /* +0xdc */
    unsigned int mask_x1;        /* +0xe0 */
    unsigned int mask_y1;        /* +0xe4 */
    SpriteAnim *mask_anim;       /* +0xe8 */
    char padec[0x1c0 - 0xec];
    int rise_phase;              /* +0x1c0 */
};

enum ParticleVtable {
    VTABLE_PARTICLE_ACTIVE   = 0x2e084,
    VTABLE_PARTICLE_INACTIVE = 0x2e094
};

extern "C" {
extern int g_8512c;
extern int g_7512c[];
extern void g_9740(void *, WorldCtx *, int, MapGrid *, int, int);
extern void g_2c9f4(void *);
extern void g_2c944(void *);
extern void g_49840(WorldCtx *, void *, unsigned short, unsigned short, int);
int t_2c3e4(Actor *p);
}

#define RAND_12C() ((g_8512c <= 0x3fff) ? g_7512c[g_8512c++] : (g_8512c = 0, g_7512c[0]))

struct ParticleBase {
    char pad[0x1bc];
    ParticleBase(WorldCtx *world, int f4, MapGrid *map, int fc, int f10) {
        g_9740(this, world, f4, map, fc, f10);
    }
};

struct ActiveParticle : ParticleBase {
    unsigned int vptr;
    int extra;
    ActiveParticle(WorldCtx *world, int f4, MapGrid *map, int fc, int f10)
        : ParticleBase(world, f4, map, fc, f10) {
        vptr = VTABLE_PARTICLE_ACTIVE;
        g_2c9f4(this);
    }
};

struct InactiveParticle : ParticleBase {
    unsigned int vptr;
    InactiveParticle(WorldCtx *world, int f4, MapGrid *map, int fc, int f10)
        : ParticleBase(world, f4, map, fc, f10) {
        vptr = VTABLE_PARTICLE_INACTIVE;
        g_2c944(this);
    }
};

static inline short plain_tile(Actor *p, unsigned short cx, unsigned short cy)
{
    MapGrid *g = p->map;
    int idx = *(g->tiles + (cx >> 4) + (cy >> 4) * g->width);
    unsigned char f = ((unsigned char *)g)[idx + 0x3550];

    if (f & 1) {
        if (*(g->sub_ptr[((unsigned char *)g)[idx + 0x670]] + g->tile_off[idx] + (cx & 0xf) + ((cy & 0xf) << 4)) != 0 || (f & 0x40))
            return 1;
    }
    return 0;
}

static inline short pointcheck(Actor *p, unsigned short cx, unsigned short cy)
{
    if (p->has_mask == 1) {
        if ((unsigned int)cx << 7 >= p->mask_x0 && (unsigned int)cx << 7 <= p->mask_x1 &&
            (unsigned int)cy << 7 >= p->mask_y0 && (unsigned int)cy << 7 <= p->mask_y1) {
            SpriteAnim *a = p->mask_anim;
            FrameSet *fs = a->frames;
            int frame = a->cur_frame;
            SpriteFrame *bits = fs->p[frame];
            int x0 = (int)(p->mask_x0 >> 7) - fs->m[frame].xoff;
            int y0 = (int)(p->mask_y0 >> 7) - fs->m[frame].yoff;
            int dx = (int)cx - x0;
            int dy = (int)cy - y0;
            if (*(bits->pixels + dx + dy * bits->width) == 0)
                return plain_tile(p, cx, cy);
            else
                return plain_tile(p, cx, cy) | 1;
        }
    }
    return plain_tile(p, cx, cy);
}

int t_2c3e4(Actor *p)
{
    int i, j;

    if (p->world->state->active == 0)
        p->state = 4;
    p->anim_state = p->state;

    if (p->rise_phase < 0) {
        if (p->rise_speed > p->gravity) {
            p->rise_speed -= p->gravity;
        } else {
            p->rise_speed = 0;
            p->rise_phase = 1;
        }
        p->y -= p->rise_speed;
    } else {
        if (p->max_fall > p->fall_speed)
            p->fall_speed += p->gravity;
        p->y += p->fall_speed;
    }

    if (p->move_dir == 3)
        p->x += p->move_dx;
    if (p->move_dir == 0)
        p->x -= p->move_dx;

    i = (p->x >> 7) + (p->width >> 1);
    j = (p->y >> 7) + (p->height >> 1);

    if (j >= (int)(p->map->height << 4) || j < 0)
        return 0;
    if (i >= (int)(p->map->width << 4) || i < 0)
        return 0;

    if (pointcheck(p, i, j) == 1)
        return 0;

    if (p->world->state->active != 0) {
        if (RAND_12C() % 6 == 0)
            g_49840(p->world,
                    new ActiveParticle(p->world, p->f04, p->map, p->f0c, p->f10),
                    (unsigned short)(p->x >> 7),
                    (unsigned short)(p->y >> 7),
                    1);
    } else {
        if (RAND_12C() % 6 == 0)
            g_49840(p->world,
                    new InactiveParticle(p->world, p->f04, p->map, p->f0c, p->f10),
                    (unsigned short)(p->x >> 7),
                    (unsigned short)(p->y >> 7),
                    1);
    }

    return 1;
}
