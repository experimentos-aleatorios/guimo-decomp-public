/* EXTRA_FLAGS:  */
/* MATCHED -- row 0xa6e0 (112 B: 104 B function + 8 B align pad, G19_016F.O,
 * carrier src/g19/g19.c).
 *
 * Trigger split-body one-shot / override animation `t_a6e0(b, anim_id)`
 * (called from sibling `0xa650` when `b->b60->split_body != 0`):
 *   - No-op when `b->f104 == 1` (special entity).
 *   - Computes `half = b->b60->total_frames >> 1` (second half of split sprite
 *     sheet).
 *   - No-op when an override animation is already active (`b->f8c != 0`).
 *   - Otherwise sets `b->f88 = anim_id`, resets `b->f7c = 0`, sets `b->f84 = 1`,
 *     loads the initial frame delay `b->b60->delay[half + b->b60->anim[anim_id].start]`
 *     into `b->f80`, and latches `b->f8c = 1`.
 *
 * Compiled as plain C (cc1 2.7.2.1) with the default G19 flag chain
 * (`-O3 -Wall -fomit-frame-pointer -malign-jumps=2` + B1
 * `-fomit-frame-pointer -m486 -malign-functions=4 -malign-loops=2 -malign-jumps=4`),
 * no extra flags required.  Trailing `__asm__(".align 4");` reproduces the 8-B
 * inter-function 16-B alignment pad (`90 8d b4 26 00 00 00 00`, 0xa748..0xa750).
 */

typedef struct {
    int start;
    int end;
    int mode;
} Anim;

typedef struct {
    void *p[0x64];              /* +0x000 */
    unsigned char delay[0x1f4]; /* +0x190 */
    Anim anim[10];              /* +0x384 */
    unsigned char w;            /* +0x3fc */
    unsigned char h;            /* +0x3fd */
    char pad3fe[2];
    int total_frames;           /* +0x400 */
    int split_body;             /* +0x404 */
} B60;

typedef struct {
    char pad00[0x60];
    B60 *b60;                   /* +0x060 */
    char pad64[0x18];
    int f7c;                    /* +0x07c */
    unsigned char f80;          /* +0x080 */
    char pad81[3];
    int f84;                    /* +0x084 */
    int f88;                    /* +0x088 */
    int f8c;                    /* +0x08c */
    char pad90[0x74];
    int f104;                   /* +0x104 */
} Actor;

void t_a6e0(Actor *b, int anim_id)
{
    int half;

    if (b->f104 == 1)
        return;

    half = b->b60->total_frames >> 1;

    if (b->f8c != 0)
        return;

    b->f88 = anim_id;
    b->f7c = 0;
    b->f84 = 1;
    b->f80 = b->b60->delay[half + b->b60->anim[anim_id].start];
    b->f8c = 1;
}

__asm__(".align 4");
