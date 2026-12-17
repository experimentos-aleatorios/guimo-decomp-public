/* g2c.c -- the PALETTE band's remaining rows, reconstructed from the target's
 * own bytes: game/guimo.exe .text band 0x34c0..0x3d60 (round s29_palband2,
 * series S, continuing S28's row set).
 *
 * Row map (sizes are the FUNCTION extents from the census, measured from the
 * target's own next-function start):
 *   0x3720  143 B   an RLE decompressor: control byte n; n <= 0x7f repeats the
 *                   next literal n+1 times, n > 0x7f copies (n-0x80)+1 literal
 *                   bytes; returns the number of SOURCE bytes consumed.
 *   0x37f0  160 B   a 0x3e80-dword (64,000 B) block mover with modes: 0 = plain
 *                   `rep movsl` copy, 1 = a byte-wise copy that SKIPS zero
 *                   bytes (leaves the destination byte untouched).
 *
 * The band's flag family is measured in src/g2b (the same band):
 * -fno-omit-frame-pointer -m486 -malign-functions=4 -malign-loops=2
 * -malign-jumps=4, and -O3 from src/g2c/gcc.opt -- every row here opens
 * `push ebp; mov ebp,esp`.
 *
 * The struct is shared with src/g2b/g2b.c's G2B: the buffer pointer sits at
 * +0x8 (both rows read it there: `mov 0x8(%edx),%eax`), and 0x3b10 in the same
 * band reads RGB triples at +0xc, i.e. +0xc is a 256-entry 3-byte palette.
 */

typedef struct G2C {
    char pad[8];
    unsigned char *buf;
} G2C;

/* A one-byte anchor so the FIRST row does not sit at object offset 0:
 * coffsplit's planner treats offset 0 as a head pad (measured in s28:
 * "place: G2B_0000.O is 48 B but its slot to 0x37d0 is 32 B").  Same device,
 * same reason, as g2b_pad0().  NOT placed; claims no target byte. */
void g2c_pad0(void)
{
}

/* 0x3720 (143 B, 1 inline-call site -- the row has no direct `call` operand:
 * the census witness is `pad`).  The RLE decoder.  The measured details:
 *   - `out` is zeroed BEFORE `src[0]` is loaded and `i = 1` after it, i.e. the
 *     declaration order below is the target's own instruction order;
 *   - the control byte is UNSIGNED (`cmp $0x7f,%al; ja`), so `unsigned char`;
 *   - the loops are `for (j = 0; j <= n; j++)` (entry test + bottom test, which
 *     is what gcc 2.7 emits here), NOT do/while;
 *   - branch 2's `add $0x80,%al` is BYTE arithmetic: `c += 0x80` on an
 *     unsigned char is the count (c - 0x80);
 *   - the buffer pointer is re-loaded from the object on every store in both
 *     branches (gcc cannot prove `src` does not alias it), which is what the
 *     target does at 0x3757 and 0x377f.
 */
int g2c_3720(G2C *d, unsigned char *src)
{
    int out = 0;
    unsigned char c = src[0];
    int i = 1;

    while (c) {
        int j;

        if (c <= 0x7f) {
            unsigned char v = src[i];

            i++;
            for (j = 0; j <= (int)c; j++)
                d->buf[out++] = v;
        } else {
            c += 0x80;
            for (j = 0; j <= (int)c; j++) {
                d->buf[out] = src[i];
                i++;
                out++;
            }
        }
        c = src[i];
        i++;
    }
    return i;
}

/* 0x37f0 (160 B, 4 callers: 0x52272, 0x54978, 0x5761d, 0x5bb27 -- all four
 * pass mode = 0).  arg2 is `unsigned char *` and the body reads it at +4, so
 * the payload pointer is `src + 4`.  0x3e80 dwords = 16000 * 4 = 64,000 B.
 * The mode-1 branch writes each NON-ZERO byte of the dword and always advances
 * both pointers, i.e. a zero byte leaves the destination byte untouched. */
void g2c_37f0(G2C *d, unsigned char *src, int mode)
{
    unsigned char *s = src + 4;

    if (mode == 0) {
        memcpy(d->buf, s, 0x3e80 * 4);
    } else if (mode == 1) {
        unsigned char *q = d->buf;
        int i;

        for (i = 0; i < 0x3e80; i++) {
            unsigned long v = *(unsigned long *)s;

            if (v == 0) {
                s += 4;
                q += 4;
                continue;
            }
            if ((unsigned char)v != 0)
                *q = (unsigned char)v;
            q++;
            s++;
            v >>= 8;
            if ((unsigned char)v != 0)
                *q = (unsigned char)v;
            q++;
            s++;
            v >>= 8;
            if ((unsigned char)v != 0)
                *q = (unsigned char)v;
            q++;
            s++;
            v >>= 8;
            if ((unsigned char)v != 0)
                *q = (unsigned char)v;
            q++;
            s++;
        }
    }
}

/* 0x3c30 (298 B, census witness `pad/aligned`).  A Bresenham line draw into a
 * packed byte buffer.  Measured from the target's own bytes:
 *   args  0x8 = object, 0xc = x0, 0x10 = y0, 0x14 = x1, 0x18 = y1, 0x1c = the
 *         COLOUR as a BYTE (`mov 0x1c(%ebp),%bl`), so the parameter is a char;
 *   the swap at 0x3c44 writes the ARGUMENT SLOTS themselves (0x14/0x18), i.e.
 *         the source ASSIGNS to x1/y1 (a temp swap), it is not a copy;
 *   the destination is `s->buf[y * s->stride + x]` -- the target computes
 *         `imul 0x60c(%ebx),%edx` then `mov 0x8(%ebx),%eax; add %esi,%eax`
 *         then stores at `(%edx,%eax,1)`, so the object holds the stride at
 *         +0x60c and the buffer pointer at +0x8;
 *   the loop has NO counter: it tests `x == x1` (0x3cc0) / `y == y1` (0x3d27)
 *         after the store, so it is a `for (;;) { plot; if (major == end)
 *         break; ... }` form;
 *   `dx >= dy` selects the x-major loop (0x3c8b, err = 2*dy - dx at 0x3c8f)
 *         and `dx < dy` the y-major one (0x3cf0, err = 2*dx - dy) -- the
 *         classic two-loop Bresenham, each branch its own loop in the source.
 */
typedef struct G2S {
    char pad[8];
    unsigned char *buf;          /* +0x8 */
    char pad2[0x60c - 0xc];
    int stride;                  /* +0x60c */
} G2S;

void g2c_3c30(G2S *s, int x0, int y0, int x1, int y1, unsigned char color)
{
    int x, y, dx, dy, sy, err;

    if (x1 < x0) {
        int t;

        t = x0;
        x0 = x1;
        x1 = t;
        t = y0;
        y0 = y1;
        y1 = t;
    }
    dx = x1 - x0;
    dy = y1 - y0;
    if (dy < 0) {
        dy = -dy;
        sy = -1;
    } else {
        sy = 1;
    }
    x = x0;
    y = y0;
    if (dx >= dy) {
        err = 2 * dy - dx;
        for (;;) {
            s->buf[y * s->stride + x] = color;
            if (x == x1)
                break;
            x++;
            if (err >= 0) {
                y += sy;
                err -= 2 * dx;
            }
            err += 2 * dy;
        }
    } else {
        err = 2 * dx - dy;
        for (;;) {
            s->buf[y * s->stride + x] = color;
            if (y == y1)
                break;
            y += sy;
            if (err >= 0) {
                x++;
                err -= 2 * dy;
            }
            err += 2 * dx;
        }
    }
}
