/* MATCHED -- row 0xa2f0 (864 B, src/g64/g64.c).
 *
 * Split-body (lower + upper) sprite animation draw and frame stepper `t_a2f0(b, flag)`.
 * Compiled with plain C (cc1 2.7.2.1) and the default g64 flag chain
 * (`src/g25/gcc.opt` + B1: `-O3 -Wall -fomit-frame-pointer -m486
 *  -malign-functions=4 -malign-loops=2 -malign-jumps=4`), no EXTRA_FLAGS.
 *
 * Key structural facts verified against game/guimo.exe 0xa2f0..0xa650:
 *   - Upper-body animation uses `b->f88` when `b->f8c == 1 && b->fa4 != 6`,
 *     otherwise clears `b->f8c = 0` and uses `b->fa4`; lower body uses `b->fa4`.
 *   - Two separate `if (!flag)` draw guards produce the exact repeated test at
 *     0xa401 / 0xa44f and cross-jumped `b->f9c == 3` calls to `g_652c` at
 *     0xa447 and 0xa4bc (upper sprite index clamped to `total - 1`).
 *   - Declaration order (`l_*`, `u_*`, `total, half`) places spilled locals at
 *     the exact stack slots (`l_end` at 0x20, `u_start/end/mode` at 0x1c/0x18/0x14,
 *     `half` at 0x10).
 *   - Trailing `__asm__(".align 4");` reproduces the 5-B inter-function 16-B
 *     alignment pad (`90 8d 74 26 00`, 0xa64b..0xa650) before the next TU row.
 */

extern void g_652c(void *screen, void *sprite, int x, int y, int dir, int remap);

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
    char pad00[0x08];
    void *f8;
    char pad0c[0x34];
    unsigned int f40;
    unsigned int f44;
    char pad48[0x18];
    B60 *b60;
    int f64;
    int f68;
    int f6c;
    int f70;
    unsigned char f74;
    char pad75[3];
    int f78;
    int f7c;
    unsigned char f80;
    char pad81[3];
    int f84;
    int f88;
    int f8c;
    char pad90[0x0c];
    int f9c;
    int fa0;
    int fa4;
    char pada8[0xbc];
    int f164;
    char pad168[0x44];
    int f1ac;
} Actor;

void t_a2f0(Actor *b, int flag)
{
    int l_start, l_end, l_mode;
    int u_start, u_end, u_mode;
    int total, half;

    total = b->b60->total_frames;
    half = total >> 1;

    b->f70 = 0;

    if (b->f8c == 1 && b->fa4 != 6) {
        u_start = b->b60->anim[b->f88].start;
        u_end = b->b60->anim[b->f88].end;
        u_mode = b->b60->anim[b->f88].mode;
    } else {
        b->f8c = 0;
        u_start = b->b60->anim[b->fa4].start;
        u_end = b->b60->anim[b->fa4].end;
        u_mode = b->b60->anim[b->fa4].mode;
    }

    l_start = b->b60->anim[b->fa4].start;
    l_end = b->b60->anim[b->fa4].end;
    l_mode = b->b60->anim[b->fa4].mode;

    if (b->f64 != b->fa4) {
        b->f6c = 0;
        b->f78 = 1;
        b->f74 = b->b60->delay[l_start];
        if (b->f8c == 0) {
            b->f7c = 0;
            b->f84 = 1;
            b->f80 = b->b60->delay[half + u_start];
        }
    }

    b->f68 = b->f6c + l_start;

    if (!flag) {
        if (b->f9c == 3)
            g_652c(b->f8, b->b60->p[l_start + b->f6c],
                   b->f40 >> 7, b->f44 >> 7, 0, b->f164);
        else
            g_652c(b->f8, b->b60->p[l_start + b->f6c],
                   b->f40 >> 7, b->f44 >> 7, 1, b->f164);
    }

    if (!flag) {
        if (b->f9c == 3) {
            int idx = half + u_start + b->f7c;
            if (idx >= total)
                idx = total - 1;
            g_652c(b->f8, b->b60->p[idx],
                   b->f40 >> 7, (b->f44 >> 7) + b->f1ac, 0, b->f164);
        } else {
            int idx = half + u_start + b->f7c;
            if (idx >= total)
                idx = total - 1;
            g_652c(b->f8, b->b60->p[idx],
                   b->f40 >> 7, (b->f44 >> 7) + b->f1ac, 1, b->f164);
        }
    }

    if (l_mode != 0) {
        b->f74--;
        if (b->f74 == 0) {
            b->f6c += b->f78;
            b->f74 = b->b60->delay[b->f6c + l_start];
        }
    }

    if (u_mode != 0) {
        b->f80--;
        if (b->f80 == 0) {
            b->f7c += b->f84;
            b->f80 = b->b60->delay[half + u_start + b->f7c];
        }
    }

    if (b->f6c > l_end - l_start || b->f6c < 0) {
        switch (l_mode) {
        case 1:
            b->f6c = l_end - l_start;
            break;
        case 2:
            b->f6c = 0;
            break;
        case 3:
            b->f78 = -b->f78;
            b->f6c += b->f78;
            break;
        }
        b->f74 = b->b60->delay[l_start + b->f6c];
    }

    if (b->f7c > u_end - u_start || b->f7c < 0) {
        switch (u_mode) {
        case 1:
            b->f7c = u_end - u_start;
            break;
        case 2:
            b->f7c = 0;
            break;
        case 3:
            b->f84 = -b->f84;
            b->f7c += b->f84;
            break;
        }
        b->f70 = 1;
        if (b->f8c == 1)
            b->f8c = 0;
        b->f80 = b->f74;
        b->f7c = b->f6c;
        b->f84 = b->f78;
    }
}

__asm__(".align 4");
