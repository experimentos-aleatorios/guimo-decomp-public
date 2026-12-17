/* EXTRA_FLAGS: -fno-omit-frame-pointer */
/* Row 0x3b10..0x3c30 (288 B, src/g64/g64.c carrier) -- convert current VGA
 * palette to luminance grayscale (`t_3b10`, 0x3b10..0x3c21 + 14-B align-4
 * pad to 0x3c30).
 *
 * Computes `(21*r + 72*g + 7*b) / 100` for each of the 256 RGB palette
 * entries into a local `cur[256]` buffer, then applies it via the inlined
 * `G64::set_palette(cur)` member helper (writes 6-bit VGA DAC via ports
 * 0x3c8/0x3c9 and copies `cur` back into `this->pal` when `this->pal != pal`).
 *
 * Compiled as C++ (`-x c++`, triggered by `extern "C"`) under the g64 flag
 * chain plus `-fno-omit-frame-pointer`.
 */
#include <pc.h>
#include <string.h>

extern "C" {

struct RGB {
    unsigned char r, g, b;
};

struct G64 {
    void *fh;                       /* +0x000 file handle */
    char pad004[8];                 /* +0x004 */
    RGB pal[256];                   /* +0x00c 768-byte VGA palette */

    void set_palette(RGB *p) {
        int i;
        outportb(0x3c8, 0);
        for (i = 0; i <= 255; i++) {
            outportb(0x3c9, p[i].r >> 2);
            outportb(0x3c9, p[i].g >> 2);
            outportb(0x3c9, p[i].b >> 2);
        }
        if (pal != p)
            memcpy(pal, p, sizeof(pal));
    }
};

void t_3b10(G64 *p)
{
    RGB cur[256];
    int i;

    for (i = 0; i <= 255; i++) {
        cur[i].r = cur[i].g = cur[i].b =
            (p->pal[i].r * 21 + p->pal[i].g * 72 + p->pal[i].b * 7) / 100;
    }

    p->set_palette(cur);
}

__asm__(".align 4");

}
