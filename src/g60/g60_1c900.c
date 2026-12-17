/* READABLE reconstruction of row 0x1c900 (1,012 B, carrier TU src/g60/g60.c).
 *
 * This file is the row's own input section: `t_1c900`, `l_1cc80`,
 * `vtbl_1cca0`, `l_1ccb0`, byte-exact through +0x3f3 (its .text ends at
 * +0x3f4 with gas's own 2-B section-tail pad `8d 36`).
 */

typedef unsigned char u8;
typedef unsigned int u32;

struct VtableSlot {
    short delta;
    short pad;
    void (*fn)(void *);
};

struct GameObject {
    u8 pad000[0x1bc];
    const VtableSlot *vtable;
};

struct Actor {
    u8 pad000[0x04];
    void *ctx_a2;
    void *map;
    void *ctx_a4;
    void *ctx_a5;
    void *world;
    u8 pad018[0x28];
    u32 x;
    u32 y;
    u8 pad048[0x174];
    const VtableSlot *vtable;
    int weapon_ids[16];
    int weapon_ammo[64];
    int weapon_count;
};

extern "C" {

extern GameObject *g_667c0(int);
extern void g_9740(GameObject *, void *, void *, void *, void *, void *);
extern void g_2ff88(GameObject *);
extern void g_32158(GameObject *);
extern void g_34088(GameObject *);
extern void g_34c68(GameObject *);
extern void g_35588(GameObject *);
extern void g_36098(GameObject *);
extern void g_36328(GameObject *);
extern void g_365c8(GameObject *);
extern void g_49840(void *, GameObject *, int, int, int);
extern void g_1add0(GameObject *, void *);
extern void g_1b210(GameObject *);
extern void g_1b7a0(void *);

extern const VtableSlot vtbl_1cca0[2];

}

static inline void init_base(GameObject *o, void *a1, void *a2, void *a3,
                             void *a4, void *a5)
{
    g_9740(o, a1, a2, a3, a4, a5);
    return;
}

static inline void init_base_vt(GameObject *o, void *a1, void *a2, void *a3,
                                void *a4, void *a5, const VtableSlot *vt)
{
    g_9740(o, a1, a2, a3, a4, a5);
    o->vtable = vt;
    return;
}

static inline void call_init(void (*fn)(GameObject *), GameObject *o)
{
    fn(o);
    return;
}

#define CALL_VFN1(o)                                                    \
    {                                                                   \
        const VtableSlot *vt = (o)->vtable;                             \
        vt[1].fn((char *)(o) + vt[1].delta);                            \
    }

#define DEF_INIT(name, vptr, fn)                                        \
static inline GameObject *name(GameObject *o, void *a1, void *a2,       \
                               void *a3, void *a4, void *a5)            \
{                                                                       \
    init_base(o, a1, a2, a3, a4, a5);                                   \
    o->vtable = (const VtableSlot *)(vptr);                             \
    call_init(fn, o);                                                   \
    return o;                                                           \
}

DEF_INIT(init_c2, 0x371c8, g_2ff88)
DEF_INIT(init_c3, 0x37128, g_32158)
DEF_INIT(init_c4, 0x370a8, g_34088)
DEF_INIT(init_c5, 0x37068, g_34c68)
DEF_INIT(init_c6, 0x37038, g_35588)
DEF_INIT(init_c7, 0x37008, g_36098)
DEF_INIT(init_c8, 0x36ff8, g_36328)
DEF_INIT(init_c9, 0x36fe8, g_365c8)

#define SPAWN_CHILD(fn) \
    o = fn(g_667c0(0x1c4), self->world, self->ctx_a2, self->map, self->ctx_a4, self->ctx_a5)

extern "C" void t_1c900(Actor *self)
{
    int i;
    GameObject *o;

    for (i = 2; i <= 9; i++) {
        switch (i) {
        case 2: SPAWN_CHILD(init_c2); break;
        case 3: SPAWN_CHILD(init_c3); break;
        case 4: SPAWN_CHILD(init_c4); break;
        case 5: SPAWN_CHILD(init_c5); break;
        case 6: SPAWN_CHILD(init_c6); break;
        case 7: SPAWN_CHILD(init_c7); break;
        case 8: SPAWN_CHILD(init_c8); break;
        case 9: SPAWN_CHILD(init_c9); break;
        }
        g_49840(self->world, o,
                (int)((self->x >> 7) & 0xffff),
                (int)((self->y >> 7) & 0xffff), 3);
        CALL_VFN1(o);
        CALL_VFN1(o);
    }

    i = 1;
    goto l_test;
l_body:
    {
        int v = self->weapon_ids[i];
        if (v == 0x11 || v == 0x4d)
            self->weapon_ammo[i] = 0xa;
        else
            self->weapon_ammo[i] = 0x3e7;
    }
    i++;
l_test:
    if (i < self->weapon_count)
        goto l_body;
}

/* tail functions from 0x1cc80 */
extern "C" void l_1cc80(GameObject *th, void *a2)
{
    th->vtable = vtbl_1cca0;
    g_1add0(th, a2);
}

const VtableSlot vtbl_1cca0[2] = {
    { 0, 0, 0 },
    { 0, 0, &g_1b7a0 }
};

extern "C" GameObject *l_1ccb0(GameObject *o, void *a, void *b, void *c, void *d, void *e)
{
    init_base_vt(o, a, b, c, d, e, vtbl_1cca0);
    call_init(g_1b210, o);
    return o;
}
