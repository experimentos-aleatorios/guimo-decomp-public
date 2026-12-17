/* MATCHED -- row 0xa650 (144 B, src/g64/g64.c).
 *
 * Trigger one-shot / override animation `t_a650(b, anim_id)`:
 *   - No-op when `b->f104 == 1` (special entity).
 *   - Delegates to `g_a6e0(b, anim_id)` when `b->b60->split_body != 0`.
 *   - Otherwise, if no override animation is currently active (`b->f8c == 0`),
 *     saves `f6c/f78/f74` into `f90/f98/f94`, resets `f6c = 0`, `f78 = 1`,
 *     sets `f88 = anim_id`, loads initial frame delay
 *     `b->b60->delay[b->b60->anim[anim_id].start]` into `f74`, and sets
 *     `f8c = 1`.
 * Compiled as plain C (cc1 2.7.2.1) with the default g64 flag chain
 * (no EXTRA_FLAGS). Trailing `__asm__(".align 4");` reproduces the 5-B
 * inter-function 16-B alignment pad (`90 8d 74 26 00`, 0xa6db..0xa6e0).
 */

extern void g_a6e0(void *b, int anim_id);

typedef struct {
    int start;
    int end;
    int mode;
} Anim;

typedef struct {
    void *p[0x64];
    unsigned char delay[0x1f4];
    Anim anim[10];
    unsigned char w;
    unsigned char h;
    char pad3fe[2];
    int total_frames;
    int split_body;
} B60;

typedef struct {
    char pad00[0x60];
    B60 *b60;
    int f64;
    int f68;
    int f6c;
    int f70;
    unsigned char f74;
    char pad75[3];
    int f78;
    char pad7c[0x0c];
    int f88;
    int f8c;
    int f90;
    unsigned char f94;
    char pad95[3];
    int f98;
    char pad9c[0x68];
    int f104;
} Actor;

void t_a650(Actor *b, int anim_id)
{
    if (b->f104 == 1)
        return;

    if (b->b60->split_body != 0) {
        g_a6e0(b, anim_id);
        return;
    }

    if (b->f8c != 0)
        return;

    b->f90 = b->f6c;
    b->f98 = b->f78;
    b->f94 = b->f74;
    b->f6c = 0;
    b->f78 = 1;
    b->f88 = anim_id;
    b->f74 = b->b60->delay[b->b60->anim[anim_id].start];
    b->f8c = 1;
}

__asm__(".align 4");
