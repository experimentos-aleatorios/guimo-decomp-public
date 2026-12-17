/* EXTRA_FLAGS: -fno-omit-frame-pointer */
/* Row 0x4630..0x4770 (320 B, src/g64/g64.c carrier) -- palette fade-in from
 * black (`t_4630`, 0x4630..0x476c + 3-B align-4 pad to 0x4770).
 *
 * Zeroes a local 256-entry RGB palette, then runs 256 steps ramping each
 * R/G/B channel up toward `p->pal[i]`, writing the 6-bit VGA DAC via
 * ports 0x3c8/0x3c9 and calling `g_65508(ms)` (delay) after each step.
 *
 * Compiled as C++ (`-x c++`, triggered by `extern "C"`) under the g64 flag
 * chain plus `-fno-omit-frame-pointer`:
 *   built 320 B target 320 B; compared 320 B after call-mask, 0 DIR32 reloc(s)
 *   applied, differing: 0; lawcheck.py --strict-code CLEAN.
 */
#include <pc.h>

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

void t_4630(G64 *p, int ms)
{
    RGB cur[256];
    int i, j;

    for (i = 0; i <= 255; i++)
        cur[i].r = cur[i].g = cur[i].b = 0;

    for (j = 0; j <= 255; j++) {
        outportb(0x3c8, 0);
        for (i = 0; i <= 255; i++) {
            if (p->pal[i].r > cur[i].r)
                cur[i].r++;
            if (p->pal[i].g > cur[i].g)
                cur[i].g++;
            if (p->pal[i].b > cur[i].b)
                cur[i].b++;
            outportb(0x3c9, cur[i].r >> 2);
            outportb(0x3c9, cur[i].g >> 2);
            outportb(0x3c9, cur[i].b >> 2);
        }
        g_65508(ms);
    }
}

__asm__(".align 4");

}
