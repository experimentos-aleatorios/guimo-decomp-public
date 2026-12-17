/* EXTRA_FLAGS: -malign-functions=2 -fno-defer-pop */
/* Readable C++ reconstruction of row 0x2dab4 (0x2dab4..0x2e6f5, 3137 B,
 * carrier TU src/g25/g26.c).
 *
 * Slice layout (3137 B + 3-B COFF .text pad `8d 76 00` to 0x2e6f8):
 *   0x2dab4..0x2dbc5  t_2dab4     entity init (PICK random table 0x7512c/0x8512c)
 *   0x2dbd4..0x2dffd  tick_2dbd4  virtual tick (gravity, horiz step, pointcheck)
 *   0x2e004..0x2e020  dtor_2e004  derived destructor -> restores vptr 0x1aecc, calls 0x1add0
 *   0x2e024..0x2e143  vtbls_2e024 18 x 16-B C++ vtables for g26 entity subclasses
 *   0x2e144..0x2e6d5  ctor_2e144..ctor_2e694  18 deferred inline constructors (0x50 B stride)
 *   0x2e6d6..0x2e6d7  2-B COFF .text pad (`8d 36`) at end of 4-mod-16 original object
 *   0x2e6d8..0x2e6f4  dtor_2e6d8  first function (8-mod-16) of next original object
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct SpriteBitmap {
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
    SpriteBitmap *p[125];        /* +0x000 */
    FrameMeta m[1];              /* +0x1f4 */
};

struct Anim25 {
    char pad0[0x60];
    FrameSet *frames;            /* +0x60 */
    int pad64;
    int cur_frame;               /* +0x68 */
};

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

struct Entity {
    char pad00[0x08];
    MapGrid *map;                /* +0x08 */
    char pad0c[0x20 - 0x0c];
    int f20;                     /* +0x20 */
    int f24;                     /* +0x24 */
    char pad28[0x30 - 0x28];
    int f30;                     /* +0x30 */
    char pad34[2];
    short f36;                   /* +0x36 */
    short f38;                   /* +0x38 */
    short f3a;                   /* +0x3a */
    short f3c;                   /* +0x3c */
    u8 gravity;                  /* +0x3e */
    u8 pad3f;
    u32 x;                       /* +0x40 */
    u32 y;                       /* +0x44 */
    char pad48[0x52 - 0x48];
    u16 hspeed;                  /* +0x52 */
    u16 max_fall_speed;          /* +0x54 */
    char pad56[0x64 - 0x56];
    int cur_state;               /* +0x64 */
    char pad68[0x9c - 0x68];
    int dir;                     /* +0x9c */
    int fa0;                     /* +0xa0 */
    int next_state;              /* +0xa4 */
    u16 fall_speed;              /* +0xa8 */
    u16 jump_speed;              /* +0xaa */
    char padac[0xc8 - 0xac];
    u8 width;                    /* +0xc8 */
    u8 height;                   /* +0xc9 */
    char padca[0xd4 - 0xca];
    int mask_active;             /* +0xd4 */
    u32 mask_x0;                 /* +0xd8 */
    u32 mask_y0;                 /* +0xdc */
    u32 mask_x1;                 /* +0xe0 */
    u32 mask_y1;                 /* +0xe4 */
    Anim25 *mask_anim;           /* +0xe8 */
    int fec;                     /* +0xec */
    char padf0[0x164 - 0xf0];
    int f164;                    /* +0x164 */
    int f168;                    /* +0x168 */
    char pad16c[0x1bc - 0x16c];
    const void *vptr;            /* +0x1bc */
    int init_dir_pending;        /* +0x1c0 */
    int vert_dir;                /* +0x1c4 */
};

extern "C" {
extern int g_8512c;
extern int g_7512c[];
extern void g_9740(void *, void *, void *, int, int, int);
extern void g_1add0(void *, int);
extern void g_1aecc(void);

extern void g_2d9b4(void *);
extern void g_2d434(void *);
extern void g_2d394(void *);
extern void g_2cf34(void *);
extern void g_2cc04(void *);
extern void g_2c9f4(void *);
extern void g_2c944(void *);
extern void g_2c2e4(void *);
extern void g_2c1d4(void *);
extern void g_2bf84(void *);
extern void g_2bd74(void *);
extern void g_2bcb4(void *);
extern void g_2bab4(void *);
extern void g_2b624(void *);
extern void g_2b584(void *);
extern void g_2b494(void *);
extern void g_2b3a4(void *);

extern int g_2da34(void *);
extern int g_2d534(void *);
extern int g_2d3e4(void *);
extern int g_2cf94(void *);
extern int g_2cc94(void *);
extern int g_2cb04(void *);
extern int g_2c994(void *);
extern int g_2c3e4(void *);
extern int g_2c254(void *);
extern int g_2c0c4(void *);
extern int g_2be84(void *);
extern int g_2bd24(void *);
extern int g_2bb34(void *);
extern int g_2b6c4(void *);
extern int g_2b5f4(void *);
extern int g_2b504(void *);
extern int g_2b414(void *);

void t_2dab4(Entity *p);
}

#define RAND_12C() ((g_8512c <= 0x3fff) ? g_7512c[g_8512c++] : (g_8512c = 0, g_7512c[0]))

static inline short cellcheck(Entity *p, u16 cx, u16 cy)
{
    MapGrid *g = p->map;
    int tile = *(g->tiles + (cx >> 4) + (cy >> 4) * g->width);
    u8 fl = *(g->flags + tile);

    if (fl & 1) {
        if (*(g->sub_ptr[*(g->sub_idx + tile)] + g->tile_off[tile] + (cx & 0xf) + ((cy & 0xf) << 4)) != 0 || (fl & 0x40))
            return 1;
    }
    return 0;
}

static inline short pointcheck(Entity *p, u16 cx, u16 cy)
{
    if (p->mask_active == 1) {
        if ((u32)cx << 7 >= p->mask_x0 && (u32)cx << 7 <= p->mask_x1 &&
            (u32)cy << 7 >= p->mask_y0 && (u32)cy << 7 <= p->mask_y1) {
            Anim25 *a = p->mask_anim;
            FrameSet *fs = a->frames;
            int k = a->cur_frame;
            SpriteBitmap *bmp = fs->p[k];
            int x0 = (int)(p->mask_x0 >> 7) - fs->m[k].xoff;
            int y0 = (int)(p->mask_y0 >> 7) - fs->m[k].yoff;
            int dx = (int)cx - x0;
            int dy = (int)cy - y0;
            if (*(bmp->pixels + dx + dy * bmp->width) == 0)
                return cellcheck(p, cx, cy);
            else
                return cellcheck(p, cx, cy) | 1;
        }
    }
    return cellcheck(p, cx, cy);
}

void t_2dab4(Entity *p)
{
    p->f24 = 0x69;
    p->f20 = 9;
    p->f30 = -1;
    p->f36 = 0x3200;
    p->f38 = 1;
    p->f3a = (short)(0x40 + RAND_12C() % 64);
    p->f3c = (short)(0x80 + RAND_12C() % 64);
    p->gravity = 0x10;
    p->fec = 0;
    p->fa0 = 1;
    p->next_state = 6;
    p->f168 = 1;
    p->f164 = 1;
    p->init_dir_pending = 1;
    p->vert_dir = -1;
}

__asm__(".align 4");

static int tick_2dbd4(Entity *p)
{
    int i, j;

    if (p->init_dir_pending == 1) {
        p->init_dir_pending = 0;
        if (!((unsigned)RAND_12C() % 2))
            p->dir = 3;
        else
            p->dir = 0;
    }

    p->cur_state = p->next_state;
    if (p->vert_dir < 0) {
        if (p->jump_speed > p->gravity) {
            p->jump_speed -= p->gravity;
        } else {
            p->jump_speed = 0;
            p->vert_dir = 1;
        }
        p->y -= p->jump_speed;
    } else {
        if (p->max_fall_speed > p->fall_speed) {
            p->fall_speed += p->gravity;
        }
        p->y += p->fall_speed;
    }
    if (p->dir == 3)
        p->x += p->hspeed;
    if (p->dir == 0)
        p->x -= p->hspeed;

    i = (p->x >> 7) + (p->width >> 1);
    j = (p->y >> 7) + (p->height >> 1);
    if (j >= (int)(p->map->height << 4) || j < 0)
        return 0;
    if (i >= (int)(p->map->width << 4) || i < 0)
        return 0;
    if (pointcheck(p, i, j) == 1)
        return 0;
    return 1;
}

__asm__(".align 4");

extern "C" void dtor_2e004(Entity *a, int b)
{
    a->vptr = (const void *)g_1aecc;
    g_1add0(a, b);
}

extern "C" void * const vtbls_2e024[18][4] = {
    { 0, 0, 0, (void *)&tick_2dbd4 },
    { 0, 0, 0, (void *)&g_2da34 },
    { 0, 0, 0, (void *)&g_2d534 },
    { 0, 0, 0, (void *)&g_2d3e4 },
    { 0, 0, 0, (void *)&g_2cf94 },
    { 0, 0, 0, (void *)&g_2cc94 },
    { 0, 0, 0, (void *)&g_2cb04 },
    { 0, 0, 0, (void *)&g_2c994 },
    { 0, 0, 0, (void *)&g_2c3e4 },
    { 0, 0, 0, (void *)&g_2c254 },
    { 0, 0, 0, (void *)&g_2c0c4 },
    { 0, 0, 0, (void *)&g_2be84 },
    { 0, 0, 0, (void *)&g_2bd24 },
    { 0, 0, 0, (void *)&g_2bb34 },
    { 0, 0, 0, (void *)&g_2b6c4 },
    { 0, 0, 0, (void *)&g_2b5f4 },
    { 0, 0, 0, (void *)&g_2b504 },
    { 0, 0, 0, (void *)&g_2b414 },
};

#define DEF_CTOR(NAME, IDX, INIT_FN) \
__asm__(".align 4"); \
extern "C" Entity *NAME(Entity *p, void *a1, void *a2, int a3, int a4, int a5) \
{ \
    g_9740(p, a1, a2, a3, a4, a5); \
    p->vptr = vtbls_2e024[IDX]; \
    INIT_FN(p); \
    return p; \
}

DEF_CTOR(ctor_2e144,  0, t_2dab4)
DEF_CTOR(ctor_2e194,  1, g_2d9b4)
DEF_CTOR(ctor_2e1e4,  2, g_2d434)
DEF_CTOR(ctor_2e234,  3, g_2d394)
DEF_CTOR(ctor_2e284,  4, g_2cf34)
DEF_CTOR(ctor_2e2d4,  5, g_2cc04)
DEF_CTOR(ctor_2e324,  6, g_2c9f4)
DEF_CTOR(ctor_2e374,  7, g_2c944)
DEF_CTOR(ctor_2e3c4,  8, g_2c2e4)
DEF_CTOR(ctor_2e414,  9, g_2c1d4)
DEF_CTOR(ctor_2e464, 10, g_2bf84)
DEF_CTOR(ctor_2e4b4, 11, g_2bd74)
DEF_CTOR(ctor_2e504, 12, g_2bcb4)
DEF_CTOR(ctor_2e554, 13, g_2bab4)
DEF_CTOR(ctor_2e5a4, 14, g_2b624)
DEF_CTOR(ctor_2e5f4, 15, g_2b584)
DEF_CTOR(ctor_2e644, 16, g_2b494)
DEF_CTOR(ctor_2e694, 17, g_2b3a4)

extern "C" void dtor_2e6d8(Entity *a, int b)
{
    a->vptr = (const void *)g_1aecc;
    g_1add0(a, b);
}
