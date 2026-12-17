typedef struct Hero {
    unsigned char pad_00[0x30];
    int max_hp;
    unsigned char pad_34[0x14];
    int hp;
    unsigned char pad_4c[0x174];
    int item_id[16];
    int item_qty[64];
    int num_items;
} Hero;

typedef struct HeroHolder {
    unsigned char pad_00[0x14];
    Hero *hero;
} HeroHolder;

typedef struct DifficultyConfig {
    unsigned char pad_00[0x14];
    unsigned int level;
} DifficultyConfig;

typedef struct World {
    unsigned char pad_00000[0x1f58c];
    HeroHolder *hero_slot;
    unsigned char pad_1f590[0x38];
    int disable_drops;
    unsigned char pad_1f5cc[0x1c];
    DifficultyConfig *config;
    unsigned char pad_1f5ec[0x1a8];
    int spawn_param0;
    int spawn_param1;
    int spawn_param2;
    unsigned char spawn_ctx[4];
} World;

typedef struct Pickup {
    unsigned char base[0x1bc];
    int vptr;
    unsigned char pad_1c0[4];
} Pickup;

enum {
    PICKUP_COUNT = 10,
    WEIGHT_SCALE = 1000,
    RNG_TABLE_LAST = 0x3fff
};

enum {
    ITEM_ID_PICKUP_2 = 0x11,
    ITEM_ID_PICKUP_3 = 0x26,
    ITEM_ID_PICKUP_4 = 0x3b,
    ITEM_ID_PICKUP_5 = 0x45,
    ITEM_ID_PICKUP_6 = 0x4d,
    ITEM_ID_PICKUP_7 = 0x53,
    ITEM_ID_PICKUP_8 = 0x56,
    ITEM_ID_PICKUP_9 = 0x58
};

enum {
    VPTR_PICKUP_1 = 0x37258,
    VPTR_PICKUP_2 = 0x371c8,
    VPTR_PICKUP_3 = 0x37128,
    VPTR_PICKUP_4 = 0x370a8,
    VPTR_PICKUP_5 = 0x37068,
    VPTR_PICKUP_6 = 0x37038,
    VPTR_PICKUP_7 = 0x37008,
    VPTR_PICKUP_8 = 0x36ff8,
    VPTR_PICKUP_9 = 0x36fe8
};

extern int g_8512c;
extern int g_7512c[];
extern void *g_667c0(int);
extern void g_9740(Pickup *, World *, int, void *, int, int);
extern void g_2e6f8(Pickup *);
extern void g_2ff88(Pickup *);
extern void g_32158(Pickup *);
extern void g_34088(Pickup *);
extern void g_34c68(Pickup *);
extern void g_35588(Pickup *);
extern void g_36098(Pickup *);
extern void g_36328(Pickup *);
extern void g_365c8(Pickup *);
extern void g_49840(World *, Pickup *, int, int, int);

typedef void (*PickupInitFn)(Pickup *);

static __inline__ void init_pickup_base(Pickup *obj, World *world,
                                        int p0, void *ctx, int p1, int p2)
{
    g_9740(obj, world, p0, ctx, p1, p2);
}

static __inline__ void finish_pickup(Pickup *obj, int vptr, PickupInitFn init_fn)
{
    obj->vptr = vptr;
    init_fn(obj);
}

static __inline__ Pickup *create_pickup(World *world, int vptr, PickupInitFn init_fn)
{
    Pickup *t = g_667c0(sizeof(Pickup));
    init_pickup_base(t, world,
                     world->spawn_param0,
                     world->spawn_ctx,
                     world->spawn_param1,
                     world->spawn_param2);
    finish_pickup(t, vptr, init_fn);
    return t;
}

void t_4b6b0(World *world, int x, int y)
{
    int weight[PICKUP_COUNT];
    int stock[PICKUP_COUNT];
    int i;
    int roll;
    int best;
    Pickup *obj;

    if (world->disable_drops == 1)
        return;

    if (world->config->level == 3)
        weight[0] = 1600;
    else
        weight[0] = 1500;

    if (world->config->level <= 1)
        weight[1] = 1600;
    else
        weight[1] = 1300;

    weight[2] = 900;
    weight[3] = 850;
    weight[4] = 1000;
    weight[5] = 1000;
    weight[6] = 800;
    weight[7] = 900;
    weight[8] = 1000;
    weight[9] = 850;

    for (i = 0; i < PICKUP_COUNT; i++)
        stock[i] = 0;

    stock[0] = weight[0];

    if (world->hero_slot->hero->hp >= 0)
        stock[1] = world->hero_slot->hero->hp * WEIGHT_SCALE / world->hero_slot->hero->max_hp;
    else
        stock[1] = WEIGHT_SCALE;

    for (i = 0; i < world->hero_slot->hero->num_items; i++) {
        if (world->hero_slot->hero->item_id[i] == ITEM_ID_PICKUP_2)
            stock[2] = world->hero_slot->hero->item_qty[i] * 100;
        if (world->hero_slot->hero->item_id[i] == ITEM_ID_PICKUP_3)
            stock[3] = world->hero_slot->hero->item_qty[i];
        if (world->hero_slot->hero->item_id[i] == ITEM_ID_PICKUP_4)
            stock[4] = world->hero_slot->hero->item_qty[i];
        if (world->hero_slot->hero->item_id[i] == ITEM_ID_PICKUP_5)
            stock[5] = world->hero_slot->hero->item_qty[i];
        if (world->hero_slot->hero->item_id[i] == ITEM_ID_PICKUP_6)
            stock[6] = world->hero_slot->hero->item_qty[i] * 100;
        if (world->hero_slot->hero->item_id[i] == ITEM_ID_PICKUP_7)
            stock[7] = world->hero_slot->hero->item_qty[i] * 100;
        if (world->hero_slot->hero->item_id[i] == ITEM_ID_PICKUP_8)
            stock[8] = world->hero_slot->hero->item_qty[i];
        if (world->hero_slot->hero->item_id[i] == ITEM_ID_PICKUP_9)
            stock[9] = world->hero_slot->hero->item_qty[i] * WEIGHT_SCALE / 30;
    }

    for (i = 0; i < PICKUP_COUNT; i++) {
        if (stock[i] > WEIGHT_SCALE)
            stock[i] = WEIGHT_SCALE;
        roll = weight[i] - (weight[i] >> 1) * stock[i] / WEIGHT_SCALE;
        if (g_8512c <= RNG_TABLE_LAST) {
            roll = g_7512c[g_8512c++] % roll;
        } else {
            g_8512c = 0;
            roll = g_7512c[0] % roll;
        }
        weight[i] = roll;
    }

    best = -1;
    roll = -1;
    for (i = 0; i < PICKUP_COUNT; i++) {
        if (weight[i] > roll) {
            roll = weight[i];
            best = i;
        }
    }

    switch (best) {
    case 0:
        return;
    case 1:
        obj = create_pickup(world, VPTR_PICKUP_1, g_2e6f8);
        break;
    case 2:
        obj = create_pickup(world, VPTR_PICKUP_2, g_2ff88);
        break;
    case 3:
        obj = create_pickup(world, VPTR_PICKUP_3, g_32158);
        break;
    case 4:
        obj = create_pickup(world, VPTR_PICKUP_4, g_34088);
        break;
    case 5:
        obj = create_pickup(world, VPTR_PICKUP_5, g_34c68);
        break;
    case 6:
        obj = create_pickup(world, VPTR_PICKUP_6, g_35588);
        break;
    case 7:
        obj = create_pickup(world, VPTR_PICKUP_7, g_36098);
        break;
    case 8:
        obj = create_pickup(world, VPTR_PICKUP_8, g_36328);
        break;
    case 9:
        obj = create_pickup(world, VPTR_PICKUP_9, g_365c8);
        break;
    }

    g_49840(world, obj, (unsigned short)x, (unsigned short)y, 3);
}
