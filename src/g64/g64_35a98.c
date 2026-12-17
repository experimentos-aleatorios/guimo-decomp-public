/* MATCHED -- row 0x35a98 (560 B, src/g64/g64.c).
 *
 * Platform landing / actor-attachment callback `t_35a98(s)`:
 *   Early-returns if `s->other->f20 == 2`.  Computes fixed-point (<< 7)
 *   bounding boxes for the platform `s` and the actor `s->other` via the
 *   shared inline `get_bounds()` helper, narrows `s->other`'s horizontal
 *   bounds inward by `(s->other->frames->w >> 2) << 7`, and checks for
 *   horizontal overlap with `s` plus the actor's foot line
 *   `(s->other->y >> 7) + s->other->frames->h` lying within
 *   `[(sy0 >> 7) - 1, (sy1 >> 7) + 2]`.  When in range, transitions
 *   `s->mode` from 1 to 3 (triggering the platform) and snaps the actor's
 *   vertical position to `s->y - ((s->other->frames->h - 5) << 7)`.
 *
 * Compiled with plain C (cc1 2.7.2.1) and the default g64 flag chain
 * (`src/g25/gcc.opt` + B1: `-O3 -Wall -fomit-frame-pointer -m486
 *  -malign-functions=4 -malign-loops=2 -malign-jumps=4`), no EXTRA_FLAGS.
 *
 * Trailing `__asm__(".align 4");` reproduces the 11-B inter-function 16-B
 * alignment pad (`8d 74 26 00 8d b4 26 00 00 00 00`, 0x35cbd..0x35cc8).
 */

typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 x0, x1, x2, x3;
} Frame;

typedef struct {
    u8 pad[0x1f4];
    Frame p[125];
    u8 pad3e8[0x3fc - 0x3e8];
    u8 w;
    u8 h;
} FrameSet;

typedef struct Actor {
    u8 pad0[0x20];
    int f20;
    u8 pad24[0x40 - 0x24];
    u32 x;
    u32 y;
    u8 pad48[0x60 - 0x48];
    FrameSet *frames;
    int pad64;
    int cur_frame;
    u8 pad6c[0xa4 - 0x6c];
    int mode;
    u8 pada8[0xac - 0xa8];
    struct Actor *other;
    u8 padb0[0xc8 - 0xb0];
    u8 c8;
    u8 c9;
    u8 padca[0x1ac - 0xca];
    u32 x1ac;
} Actor;

static inline void get_bounds(Actor *b, u32 *o1, u32 *o2, u32 *o3, u32 *o4)
{
    *o1 = (b->frames->p[b->cur_frame].x1 << 7) + b->x;
    *o2 = ((b->frames->p[b->cur_frame].x2 + b->x1ac) << 7) + b->y;
    *o3 = (((b->c8 - 1) - b->frames->p[b->cur_frame].x0) << 7) + b->x;
    *o4 = (((b->c9 - 1) - b->frames->p[b->cur_frame].x3) << 7) + b->y;
}

void t_35a98(Actor *s)
{
    u32 sx0, sy0, sx1, sy1;
    u32 fx0, fy0, fx1, fy1;

    if (s->other->f20 == 2)
        return;

    get_bounds(s, &sx0, &sy0, &sx1, &sy1);
    get_bounds(s->other, &fx0, &fy0, &fx1, &fy1);

    fx0 += (s->other->frames->w >> 2) << 7;
    fx1 -= (s->other->frames->w >> 2) << 7;

    if ((fx1 >> 7) >= (sx0 >> 7) && (fx0 >> 7) <= (sx1 >> 7)) {
        u32 foot_y = (s->other->y >> 7) + s->other->frames->h;
        if (foot_y >= (sy0 >> 7) - 1 && foot_y <= (sy1 >> 7) + 2) {
            if (s->mode == 1)
                s->mode = 3;
            s->other->y = s->y - ((s->other->frames->h - 5) << 7);
        }
    }
}
__asm__(".align 4");
