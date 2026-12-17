/* 0x4bed0 -- HUD sliding banner renderer and animator (332 B: 0x4bed0..0x4c01c).
 *
 * Original TU A tail (330 B function + 2 B gas section-end 4-byte alignment
 * pad `8d 36`).  The remaining 16 B of the old 348-B `G6D_0010.O` layout row
 * (`0x4c01c..0x4c02c`: `"?"\0` + 14-B `.align 4` fill) are the head of the
 * next 1997 COFF TU (`src/g61/g61_4c02c.c`); see `PORT_NOTES.md` and
 * `g61_4c02c_with_q.c` for the full 348/348 B (`332 + 16 B`) byte-exact split.
 *
 * Compiled with standard `src/g25/gcc.opt` + `B1.OPT` (plain C, cc1, no extra
 * flags needed):
 *   -O3 -Wall -fomit-frame-pointer -m486 -malign-functions=4 -malign-loops=2 -malign-jumps=4
 *
 * EXTRA_FLAGS:
 */
#include <string.h>

extern int g_652c(void *surface, void *glyph, int x, int y, int clip_x, int clip_y);

struct font_glyph {
    unsigned short width;               /* +0x00: glyph pixel width */
};

struct hud_banner_ctx {
    char pad0[0x1dd18];
    struct font_glyph *glyph_table[256];/* +0x1dd18: 256-entry bitmap font table */
    char pad1[0x1e11d - 0x1e118];
    unsigned char font_height;          /* +0x1e11d: line height in pixels */
    char pad2[0x1f678 - 0x1e11e];
    char banner_text[0x100];            /* +0x1f678: NUL-terminated banner text */
    int banner_timer;                   /* +0x1f778: frames remaining before retract */
    int pad3;
    int banner_x;                       /* +0x1f780: banner X offset from viewport */
    int banner_y;                       /* +0x1f784: banner Y slide position */
    char pad4[0x1f7a0 - 0x1f788];
    char render_surface[0x1fe08 - 0x1f7a0]; /* +0x1f7a0: destination surface */
    short origin_x;                     /* +0x1fe08: viewport X origin */
    short origin_y;                     /* +0x1fe0a: viewport Y origin */
};

void t_4bed0(struct hud_banner_ctx *hud, int draw)
{
    int x;
    int i;

    if (draw == 1 && hud->banner_y > -(int)hud->font_height) {
        x = hud->origin_x + hud->banner_x;
        for (i = 0; i < strlen(hud->banner_text); i++) {
            g_652c(hud->render_surface,
                   hud->glyph_table[(signed char)hud->banner_text[i]],
                   x, hud->origin_y + hud->banner_y, 0, 0);
            x += 1 + hud->glyph_table[(signed char)hud->banner_text[i]]->width;
        }
    }
    if (hud->banner_timer > 0) {
        if (hud->banner_y <= 3)
            hud->banner_y += 2;
    } else {
        if (hud->banner_y > -(int)hud->font_height)
            hud->banner_y -= 2;
    }
    hud->banner_timer--;
}
