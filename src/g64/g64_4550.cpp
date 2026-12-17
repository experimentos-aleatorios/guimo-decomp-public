/* EXTRA_FLAGS: -fno-omit-frame-pointer */
/* Row 0x4550..0x4630 (224 B, src/g64/g64.c carrier) -- palette fade-out to
 * black (`t_4550`, 0x4550..0x462c + 3-B align-4 pad to 0x4630).
 *
 * Copies `p->pal` into a local 256-entry RGB palette, then runs 256 steps
 * decrementing each non-zero R/G/B channel toward 0, writing the 6-bit VGA
 * DAC via ports 0x3c8/0x3c9 and calling `g_65508(ms)` (delay) after each step.
 *
 * Compiled as C++ (`-x c++`, triggered by `extern "C"`) under the g64 flag
 * chain plus `-fno-omit-frame-pointer`:
 *   built 224 B target 224 B; compared 224 B after call-mask, 0 DIR32 reloc(s)
 *   applied, differing: 0; lawcheck.py --strict-code CLEAN.
 */
#include <pc.h>
#include <string.h>

extern "C" {

extern void g_65508(int ms);

struct RGB {
    unsigned char r, g, b;
};

struct G64 {
    void *fh;                       /* +0x000 file handle */
    char pad004[8];                 /* +0x004 */
    RGB pal[256];                   /* +0x00c 768-byte VGA palette */
};

void t_4550(G64 *p, int ms)
{
    RGB cur[256];
    int i, j;

    memcpy(cur, p->pal, sizeof(cur));

    for (j = 0; j <= 255; j++) {
        outportb(0x3c8, 0);
        for (i = 0; i <= 255; i++) {
            if (cur[i].r > 0)
                cur[i].r--;
            if (cur[i].g > 0)
                cur[i].g--;
            if (cur[i].b > 0)
                cur[i].b--;
            outportb(0x3c9, cur[i].r >> 2);
            outportb(0x3c9, cur[i].g >> 2);
            outportb(0x3c9, cur[i].b >> 2);
        }
        g_65508(ms);
    }
}

__asm__(".align 4");

}
