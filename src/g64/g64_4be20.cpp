/* Readable C++ reconstruction of row 0x4be20 (176-B slice 0x4be20..0x4bed0,
 * carrier src/g64/g64.c): set banner/scroll text `t_4be20`.
 *
 * Computes total rendered pixel width of `s` from `w->font[c]->width + 1`,
 * stores `320 - width` in `w->f1f780`, initializes `w->f1f784` when `w->f1f77c`
 * is 1, sets `w->f1f778 = (w->font_height >> 1) + 120`, and copies `s` into
 * `w->text` via `g_67484` (strcpy).
 *
 * Compiled with pinned GCC 2.7.2.1 cc1plus (`extern "C"`) and default `--tu g64`
 * flags (`src/g25/gcc.opt` + B1, no EXTRA_FLAGS).  Zero volatile, zero inline
 * asm barriers, zero register pins, zero `_g_0`.  Trailing `__asm__(".align 4");`
 * reproduces the 6-B `.align 4` `lea 0x0(%esi),%esi` tail pad (0x4beca..0x4becf).
 */

#include <string.h>

extern "C" {
extern char *g_67484(char *, const char *);
}

struct Glyph {
    unsigned short width;
};

struct World {
    char pad0[0x1dd18];
    Glyph *font[256];                   /* 0x1dd18..0x1e118 */
    char pad1[0x1e11d - 0x1e118];
    unsigned char font_height;          /* 0x1e11d */
    char pad2[0x1f678 - 0x1e11e];
    char text[0x100];                   /* 0x1f678..0x1f778 */
    int f1f778;                         /* 0x1f778 */
    int f1f77c;                         /* 0x1f77c */
    int f1f780;                         /* 0x1f780 */
    int f1f784;                         /* 0x1f784 */
};

extern "C" void t_4be20(World *w, const char *s)
{
    unsigned int i;
    int width = 0;

    for (i = 0; i < strlen(s); i++) {
        width += w->font[(int)s[i]]->width + 1;
    }

    w->f1f780 = 320 - width;
    if (w->f1f77c == 1) {
        w->f1f77c = 0;
        w->f1f784 = -(int)w->font_height;
    }
    w->f1f778 = (w->font_height >> 1) + 120;
    g_67484(w->text, s);
}

__asm__(".align 4");
