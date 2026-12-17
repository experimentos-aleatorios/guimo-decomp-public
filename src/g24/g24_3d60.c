/* EXTRA_FLAGS: -fno-omit-frame-pointer */
/* EXACT MATCH: 0x3d60 (1,098-B G24_8374.O slice; 1,096-B layout row + 2-B
 * pop %ebp; ret tail), rectangle-outline drawer for src/g24/g24.c.
 *
 * Clean, lawcheck --strict-code CLEAN readable C (0 volatile, 0 asm,
 * 0 asm_data, 0 register_asm, 0 _g_0, 0 byte_blob).
 *
 * Draws the four axis-aligned sides of a rectangle by calling the static
 * inline Bresenham `line()` helper four times (top, bottom, left, right),
 * which in turn calls `putpixel(p, x, y, color)` with an `unsigned char`
 * colour parameter.  Under the G24 compiler chain (`-O3 -m486 -malign-loops=2
 * -malign-jumps=4 -malign-functions=0 -fno-omit-frame-pointer`), GCC 2.7.2.1
 * inlines both helpers, hoists each arm's `unsigned char` colour truncation
 * out of its loop, preserves the single-copy loop structure (early `return`
 * exits instead of loop-header duplication), and reproduces all 1,098 bytes
 * of 0x3d60..0x41aa (including all 1,096 bytes of 0x3d60..0x41a8) with 0
 * differing bytes and 0 relocations/calls.
 */
typedef struct G24 {
    char pad[8];
    unsigned char *buf;              /* +0x8   framebuffer base */
    char pad2[0x60c - 0xc];
    int stride;                      /* +0x60c row stride in bytes */
} G24;

static inline void putpixel(G24 *p, int x, int y, unsigned char color)
{
    *(p->buf + x + y * p->stride) = color;
}

static inline void line(G24 *p, int x0, int y0, int x1, int y1, int color)
{
    int x, y, dx, dy, sy, err, incr, incr2;

    if (x0 > x1) {
        x = x1; x1 = x0; x0 = x;
        y = y1; y1 = y0; y0 = y;
    } else {
        x = x0;
        y = y0;
    }

    dx = x1 - x0;
    dy = y1 - y0;
    if (dy < 0) {
        dy = -dy;
        sy = -1;
    } else {
        sy = 1;
    }

    if (dx >= dy) {
        err = (dy << 1) - dx;
        incr2 = dy << 1;
        incr = (dy << 1) - (dx << 1);
        for (;;) {
            putpixel(p, x, y, color);
            if (x == x1)
                return;
            x++;
            if (err >= 0) {
                y += sy;
                err += incr;
            } else {
                err += incr2;
            }
        }
    } else {
        err = (dx << 1) - dy;
        incr = dx << 1;
        incr2 = (dx << 1) - (dy << 1);
        for (;;) {
            putpixel(p, x, y, color);
            if (y == y1)
                return;
            y += sy;
            if (err >= 0) {
                x++;
                err += incr2;
            } else {
                err += incr;
            }
        }
    }
}

void rect_outline(G24 *p, int x0, int y0, int x1, int y1, int color)
{
    line(p, x0, y0, x1, y0, color);
    line(p, x0, y1, x1, y1, color);
    line(p, x0, y0, x0, y1, color);
    line(p, x1, y0, x1, y1, color);
}
