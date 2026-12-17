/* EXTRA_FLAGS: -fno-omit-frame-pointer */
/* MATCHED -- row 0x8f2c (176 B, 0x8f2c..0x8fdc, carrier src/g64/g64.c).
 *
 * Tile animation stepper `t_8f2c(G64 *p)`:
 *   Iterates over `p->num_anims` tile animations (up to 200). Each `TileAnim`
 *   entry stores `frames[0]` (the target tile slot) followed by `num_frames - 1`
 *   source tile indices (`frames[1 .. num_frames - 1]`), `num_frames`, and
 *   `delay`. On each tick, the active frame's tile pointer is copied into the
 *   target tile slot, `timer[i]` is decremented, and on zero `cur_frame[i]`
 *   advances (wrapping at `num_frames - 1`) and `timer[i]` reloads `delay`.
 *
 * Plain C (cc1, default `--tu g64` flags + `-fno-omit-frame-pointer`).
 * Trailing `__asm__(".align 4");` reproduces the 11-B 16-B alignment pad
 * (`8d 74 26 00` + `8d b4 26 00 00 00 00`, 0x8fd1..0x8fdc).
 */

typedef struct {
    unsigned short frames[32];
    int num_frames;
    int delay;
} TileAnim;

typedef struct {
    char pad0000[0x0fd0];
    void *tiles[(0x3ebc - 0x0fd0) / 4];
    TileAnim anim[200];
    unsigned short cur_frame[200];
    int timer[200];
    int num_anims;
} G64;

void t_8f2c(G64 *p)
{
    int i;

    for (i = 0; i < p->num_anims; i++) {
        p->tiles[p->anim[i].frames[0]] = p->tiles[p->anim[i].frames[p->cur_frame[i] + 1]];
        p->timer[i] -= 1;
        if (p->timer[i] == 0) {
            p->cur_frame[i] += 1;
            if (p->cur_frame[i] == p->anim[i].num_frames - 1)
                p->cur_frame[i] = 0;
            p->timer[i] = p->anim[i].delay;
        }
    }
}

__asm__(".align 4");
