typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct SpriteOffset {
    u8 f0;
    u8 ox;
    u8 oy;
    u8 f3;
};

struct SpriteFrame {
    u16 width;
    u16 height;
    u8 pixels[1];
};

struct SpriteBank {
    SpriteFrame *frames[125];
    SpriteOffset offsets[1];
};

struct WeaponSpec {
    u8 width;
    u8 height;
    u8 pad[1030];
};

struct WorldState {
    u8 pad[0x35c4];
    WeaponSpec weapons[1];
};

struct TileMap {
    u8 pad000[0x624];
    u16 *tile_grid;
    u16 map_width;
    u8 pad62a[0x0a];
    u8 *bank_data[15];
    u8 tile_bank[2400];
    int tile_offset[2400];
    u8 tile_flags[1];
};

struct ColliderObj {
    u8 pad000[0x60];
    SpriteBank *bank;
    u8 pad064[0x04];
    int frame;
};

struct ActorAnim {
    u8 pad000[0x190];
    u8 frame_table[0x248];
    int anim_index;
    u8 pad3dc[0x28];
    int use_alt_anim;
};

struct GuimoActor {
    u8 pad000[0x04];
    int ctx_a2;
    TileMap *map;
    int ctx_a4;
    int ctx_a5;
    WorldState *world;
    u8 pad018[0x1c];
    u16 fire_delay;
    u8 pad036[0x0a];
    u32 x;
    int y;
    u8 pad048[0x04];
    u16 fire_cooldown;
    u8 pad04e[0x0e];
    int *sound_ptr;
    ActorAnim *anim;
    u8 pad064[0x08];
    int anim_frame;
    u8 pad070[0x04];
    u8 anim_byte;
    u8 pad075[0x03];
    int anim_flag;
    u8 pad07c[0x0c];
    int anim_state;
    int anim_override;
    int saved_frame;
    u8 saved_byte;
    u8 pad095[0x03];
    int saved_flag;
    int facing;
    u8 pad0a0[0x28];
    u8 width;
    u8 height;
    u8 pad0ca[0x0a];
    int collider_active;
    u32 col_min_x;
    u32 col_min_y;
    u32 col_max_x;
    u32 col_max_y;
    ColliderObj *collider;
    u8 pad0ec[0x18];
    int skip_anim;
    u8 pad108[0x08];
    int fire_disabled;
    u8 pad114[0x48];
    int weapon_id;
    u8 pad160[0x0c];
    int muzzle_dy1;
    int muzzle_dx;
    u8 pad174[0x38];
    int muzzle_dy2;
};

struct Projectile {
    u8 pad000[0x1c];
    GuimoActor *owner;
    u8 pad020[0x19c];
    int vtable;
};

struct Projectile11 : Projectile {
    u8 pad1c0[0xe4];
    int timer;
    int f2a8;
    int f2ac;
    int f2b0;
};

static inline int cellcheck(GuimoActor *p, u16 cx, u16 cy)
{
    TileMap *b = p->map;
    int idx = (b->tile_grid + (cx >> 4))[(cy >> 4) * b->map_width];
    u8 f = *(b->tile_flags + idx);
    if (f & 1) {
        u8 *e = b->bank_data[*(b->tile_bank + idx)];
        int cx0 = cx & 0xf;
        int cy0 = (cy & 0xf) * 16;
        e += b->tile_offset[idx];
        e += cx0;
        if (e[cy0] != 0 || (f & 0x40))
            return 1;
    }
    return 0;
}

static inline short pointcheck(GuimoActor *p, u16 cx, u16 cy)
{
    unsigned x, y, dc;
    short r;

    if (p->collider_active == 1) {
        x = cx;
        if (x << 7 >= p->col_min_x && x << 7 <= p->col_max_x) {
            y = cy;
            if (y << 7 >= (dc = p->col_min_y) && y << 7 <= p->col_max_y) {
                ColliderObj *a = p->collider;
                SpriteBank *b60 = a->bank;
                int frame68 = a->frame;
                SpriteFrame *map = b60->frames[frame68];
                int c = (p->col_min_x >> 7) - b60->offsets[frame68].ox;
                int d = (dc >> 7) - b60->offsets[frame68].oy;
                if (*((map->pixels + (x - c)) + (y - d) * map->width) == 0) {
                    r = cellcheck(p, cx, cy);
                } else {
                    r = cellcheck(p, cx, cy);
                    if ((char)r) r = 1;
                    r = 1;
                }
                return r;
            }
        }
    }
    return cellcheck(p, cx, cy);
}

extern "C" {
extern Projectile *g_667c0(int, ...);
extern void g_9740(void *, WorldState *, int, TileMap *, int, int);
extern void g_49840(WorldState *, Projectile *, u16, u16, int);
extern void g_165f0(GuimoActor *, int);
extern void g_a6e0(GuimoActor *, int);
extern void g_1d3f4(void *);
extern void g_2b110(void *);
extern void g_2cc04(void *);
extern void g_37ffc(void *);
extern void g_38abc(void *);
extern void g_38fcc(void *);
extern void g_394ac(void *);
extern void g_39a7c(void *);
extern void g_39f9c(void *);
extern void g_3a50c(void *);
extern void g_3acdc(void *);
extern void g_3b1ec(void *);
extern void g_3b6ec(void *);
extern void g_3c22c(void *);
extern void g_3c73c(void *);
extern void g_3ce5c(void *);
extern void g_3dacc(void *);
extern void g_3dcdc(void *);
extern void g_3ee5c(void *);
extern void g_3f58c(void *);
extern void g_3fd4c(void *);
extern void g_402dc(void *);
int t_15240(GuimoActor *p);
}

static inline void init_base(void *o, WorldState *w, int a2,
                             TileMap *m, int a4, int a5)
{
    g_9740(o, w, a2, m, a4, a5);
    return;
}

static inline void call_init(void (*fn)(void *), void *o)
{
    fn(o);
    return;
}

#define DEF_INIT(name, vptr, fn)                                        \
static inline Projectile *name(Projectile *o, WorldState *w, int a2,    \
                               TileMap *m, int a4, int a5)              \
{                                                                       \
    init_base(o, w, a2, m, a4, a5);                                     \
    o->vtable = (vptr);                                                 \
    call_init(fn, o);                                                   \
    return o;                                                           \
}

static inline Projectile *init_11(Projectile *base, WorldState *w, int a2,
                                  TileMap *m, int a4, int a5)
{
    Projectile11 *o = (Projectile11 *)base;
    g_9740(o, w, a2, m, a4, a5);
    o->vtable = 0x1d5e4;
    call_init(g_1d3f4, o);
    o->vtable = 0x2b248;
    o->f2ac = 1;
    o->f2b0 = 0;
    o->f2a8 = 0;
    o->timer = 0x3c;
    o->vtable = 0x2b210;
    call_init(g_2b110, o);
    return base;
}

DEF_INIT(init_56, 0x4182c, g_3ee5c)
DEF_INIT(init_3b, 0x4188c, g_3c73c)
DEF_INIT(init_13, 0x4193c, g_38abc)
DEF_INIT(init_26, 0x418dc, g_3acdc)
DEF_INIT(init_45, 0x4187c, g_3ce5c)
DEF_INIT(init_4d, 0x2e074, g_2cc04)
DEF_INIT(init_53, 0x4184c, g_3dcdc)
DEF_INIT(init_58, 0x4181c, g_3f58c)
DEF_INIT(init_21, 0x418ec, g_3a50c)
DEF_INIT(init_12, 0x4194c, g_37ffc)
DEF_INIT(init_14, 0x4192c, g_38fcc)
DEF_INIT(init_15, 0x4191c, g_394ac)
DEF_INIT(init_19, 0x4190c, g_39a7c)
DEF_INIT(init_1e, 0x418fc, g_39f9c)
DEF_INIT(init_32, 0x418cc, g_3b1ec)
DEF_INIT(init_33, 0x418bc, g_3b6ec)
DEF_INIT(init_48, 0x4185c, g_3dacc)
DEF_INIT(init_5d, 0x4180c, g_3fd4c)
DEF_INIT(init_5e, 0x417fc, g_402dc)
DEF_INIT(init_39, 0x4189c, g_3c22c)

#define CALL_INIT(fn, sz) \
    obj = fn(g_667c0(sz), p->world, p->ctx_a2, p->map, p->ctx_a4, p->ctx_a5)

int t_15240(GuimoActor *p)
{
    int x, y;
    Projectile *obj;

    if (p->fire_disabled == 1)
        return 0;
    if (p->fire_cooldown != 0)
        return 0;
    p->fire_cooldown = p->fire_delay;

    if (p->facing != 0) {
        if (p->facing == 3) {
            u32 t40 = p->x;
            if ((t40 >> 7) + p->world->weapons[p->weapon_id].width + p->width + 2 >=
                ((u32)p->map->map_width << 4))
                return 0;
            x = t40 + ((p->width - p->muzzle_dx) << 7) + 0x100;
            y = (p->height << 6) + p->y
                - (p->world->weapons[p->weapon_id].height << 6)
                + ((p->muzzle_dy1 + p->muzzle_dy2) << 7);
        }
    } else {
        int d = p->world->weapons[p->weapon_id].width;
        int ds = d << 7;
        int t40 = (int)p->x;
        if ((t40 - ds) - 0x100 < 0)
            return 0;
        x = (t40 - ((d - p->muzzle_dx) << 7)) - 0x100;
        y = (p->height << 6) + p->y
            - (p->world->weapons[p->weapon_id].height << 6)
            + ((p->muzzle_dy1 + p->muzzle_dy2) << 7);
    }

    {
        u16 sx = (u32)x >> 7;
        u16 qa = p->world->weapons[p->weapon_id].width >> 1;
        u32 sy = (u32)y >> 7;
        u16 qb = p->world->weapons[p->weapon_id].height >> 1;
        qa &= 0x7f;
        qb &= 0x7f;
        if (pointcheck(p, (u16)(qa + sx), (u16)(qb + sy)) == 1)
            return 0;
    }

    switch (p->weapon_id) {
    case 0x56: CALL_INIT(init_56, 0x1cc); break;
    case 0x3b: CALL_INIT(init_3b, 0x1cc); break;
    case 0x13: CALL_INIT(init_13, 0x1c8); break;
    case 0x26: CALL_INIT(init_26, 0x1c8); break;
    case 0x45: CALL_INIT(init_45, 0x1c8); break;
    case 0x4d: CALL_INIT(init_4d, 0x1c8); break;
    case 0x53: CALL_INIT(init_53, 0x1c8); break;
    case 0x58: CALL_INIT(init_58, 0x1c4); break;
    case 0x21: CALL_INIT(init_21, 0x1c4); break;
    case 0x12: CALL_INIT(init_12, 0x1c8); break;
    case 0x14: CALL_INIT(init_14, 0x1c4); break;
    case 0x15: CALL_INIT(init_15, 0x1d0); break;
    case 0x19: CALL_INIT(init_19, 0x1c4); break;
    case 0x1e: CALL_INIT(init_1e, 0x1c4); break;
    case 0x11: CALL_INIT(init_11, 0x2b8); break;
    case 0x32: CALL_INIT(init_32, 0x1c8); break;
    case 0x33: CALL_INIT(init_33, 0x1d4); break;
    case 0x48: CALL_INIT(init_48, 0x1c8); break;
    case 0x5d: CALL_INIT(init_5d, 0x1cc); break;
    case 0x5e: CALL_INIT(init_5e, 0x1c4); break;
    case 0x39: CALL_INIT(init_39, 0x1c8); break;
    default:
        return 0;
    }

    obj->owner = p;
    g_49840(p->world, obj, (u16)((u32)x >> 7), (u16)((u32)y >> 7), p->facing);

    if (p->skip_anim != 1) {
        if (p->anim->use_alt_anim != 0) {
            g_a6e0(p, 7);
        } else if (p->anim_override == 0) {
            p->saved_frame = p->anim_frame;
            p->saved_flag = p->anim_flag;
            p->saved_byte = p->anim_byte;
            p->anim_frame = 0;
            p->anim_flag = 1;
            p->anim_state = 7;
            {
                ActorAnim *e = p->anim;
                p->anim_byte = e->frame_table[e->anim_index];
            }
            p->anim_override = 1;
        }
    }

    g_165f0(p, *p->sound_ptr);
    return 1;
}
