/* EXTRA_FLAGS: -fno-omit-frame-pointer */
typedef struct G64 {
    char pad[8];
    unsigned char *buf;              /* +0x8   framebuffer base */
    char pad2[0x60c - 0xc];
    int stride;                      /* +0x60c row stride in bytes */
} G64;

static inline void putpixel(G64 *p, int x, int y, unsigned char color)
{
    *(p->buf + x + y * p->stride) = color;
}

void t_3c30(G64 *p, int x0, int y0, int x1, int y1, int color)
{
    int x, y, dx, dy, incr2, sy, err, incr;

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

__asm__(".align 4");
