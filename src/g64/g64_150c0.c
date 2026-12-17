/* MATCHED -- row 0x150c0 (384 B, carrier src/g64/g64.c).
 *
 * Periodic actor bounding-box collision scan (`t_150c0(p)`):
 *   1. Draw from the global RNG table (`g_7512c[g_8512c++]` with wrap at
 *      0x3fff) modulo `p->f50`; if non-zero, return 0x45 (skip scan).
 *   2. Compute `p`'s 1/128-subpixel bounding box `(x0, y0, x1, y1)` from
 *      `p->b60->p[p->frame68]` insets, `p->scroll1ac`, `p->pad_x/pad_y`,
 *      and `p->screen_x/screen_y`.
 *   3. Walk `p->world->head` (`+0x1f58c`); for the first node whose box
 *      overlaps `(x0, y0, x1, y1)` and whose actor has `f168 == 0` and
 *      `actor != p`, record `p->target = e->actor` and return 1.
 *   4. Otherwise return 0.
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct guimo_pad4 {
    u8 f1f4, f1f5, f1f6, f1f7;
};

struct guimo_bank {
    char pad000[0x1f4];
    struct guimo_pad4 p[1];
};

struct Actor;

struct Node {
    int f0;
    u32 x0;
    u32 y0;
    u32 x1;
    u32 y1;
    struct Actor *actor;
    struct Node *next;
};

struct World {
    char pad[0x1f58c];
    struct Node *head;
};

struct Actor {
    char pad00[0x14];
    struct World *world;
    char pad18[0x28];
    u32 screen_x;
    u32 screen_y;
    char pad48[0x8];
    u16 f50;
    u16 pad52;
    char pad54[0xc];
    struct guimo_bank *b60;
    int pad64;
    int frame68;
    char pad6c[0x40];
    struct Actor *target;
    char padb0[0x18];
    u8 pad_x;
    u8 pad_y;
    char padca[0x9e];
    int f168;
    char pad16c[0x40];
    int scroll1ac;
};

extern int g_8512c;
extern int g_7512c[];

static inline void get_bbox(struct Actor *p, u32 *x0, u32 *y0, u32 *x1, u32 *y1)
{
    int w, r, h, b;
    *x0 = p->screen_x + (p->b60->p[p->frame68].f1f5 << 7);
    *y0 = p->screen_y + ((p->b60->p[p->frame68].f1f6 + p->scroll1ac) << 7);
    w = p->pad_x;
    r = p->b60->p[p->frame68].f1f4 + 1;
    *x1 = p->screen_x + ((w - r) << 7);
    h = p->pad_y;
    b = p->b60->p[p->frame68].f1f7 + 1;
    *y1 = p->screen_y + ((h - b) << 7);
}

int t_150c0(struct Actor *p)
{
    u32 x0, y0, x1, y1;
    int w;
    u8 nz;
    struct Node *e;

    w = p->f50;
    if (g_8512c <= 0x3fff) {
        nz = (g_7512c[g_8512c++] % w) != 0;
    } else {
        g_8512c = 0;
        nz = (g_7512c[0] % w) != 0;
    }
    if (nz)
        return 0x45;

    get_bbox(p, &x0, &y0, &x1, &y1);

    e = p->world->head;
    while (e != 0) {
        if (e->x1 >= x0 && e->x0 <= x1 && e->y1 >= y0 && e->y0 <= y1) {
            if (e->actor->f168 == 0 && e->actor != p) {
                p->target = e->actor;
                return 1;
            }
        }
        e = e->next;
    }
    return 0;
}

__asm__(".align 4");
