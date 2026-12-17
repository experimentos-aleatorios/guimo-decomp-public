/* MATCHED -- row 0x12a70 (team_20261114-092902-742c_12a70, 2415 B, src/g25/g25.c).
 *
 * Upward movement / ceiling collision probe on actor record `b` (`t_12a70(b)`).
 * Compiled with the G25 C++ chain (`extern "C"` selects cc1plus 2.7.2.1 with
 * src/g25/gcc.opt + src/g25/flags_sem.opt).
 *
 * Key structural facts measured from the target slice 0x12a70..0x133df:
 *   1. Each probe point calls `cell(b, px, py)` which tests the optional sprite
 *      collision mask (`b->d4 == 1`, bounding box `[d8..e0] x [dc..e4]`,
 *      `b60->p[frame68]`) and returns `plain_tile(b, px, py)` on transparent
 *      or `plain_tile(b, px, py) | 1` on opaque, yielding three inlined
 *      `plain_tile` expansions per `cell` call (9 total across the 3 horizontal
 *      sample offsets `b->cc`, `b->ce`, `b->d0`).
 *   2. Inside the `for (i = 0; i < (b->aa >> 7); i++)` loop, the three probes
 *      are combined in a single `&&` condition (`cell(...) == 0 && cell(...) == 0
 *      && cell(...) == 0`), for which `cc1plus` allocates the 1-byte boolean
 *      temporary at `0x60(%esp)`.
 *   3. On collision (the `else` branch of the three-probe test) or when
 *      `(int)(b->f44 - b->aa) < 0`, it calls `g_165f0(b, b->f5c[7])`, resets
 *      `b->aa = b->f54`, `b->a4 = 4`, `b->a8 = 0`, and returns 0 (the `else`
 *      branch cross-jumps into `0x12ac7`).
 */
extern "C" {
extern void g_165f0(void *, int);
}

struct MapGrid {
    char pad0[0x624];
    unsigned short *tiles;       /* +0x624 */
    unsigned short width;        /* +0x628 */
    unsigned short height;       /* +0x62a */
    char pad62c[0x634 - 0x62c];
    unsigned char *sub_ptr[15];  /* +0x634 */
    unsigned char sub_idx[0x960];/* +0x670 */
    int tile_off[0x960];         /* +0xfd0 */
    unsigned char flags[1];      /* +0x3550 */
};

struct FrameMeta {
    unsigned char f0;
    unsigned char xoff;
    unsigned char yoff;
    unsigned char f3;
};

struct FrameSet {
    unsigned char *p[125];       /* +0x000 */
    FrameMeta m[1];              /* +0x1f4 */
};

struct Anim25 {
    char pad0[0x60];
    FrameSet *frames;            /* +0x60 */
    int pad64;
    int cur_frame;               /* +0x68 */
};

struct Blk {
    char pad0[0x8];
    MapGrid *p8;                 /* +0x8  */
    char pad_c[0x3e - 0xc];
    unsigned char f3e;           /* +0x3e */
    unsigned char f3f;           /* +0x3f */
    unsigned int f40;            /* +0x40 */
    unsigned int f44;            /* +0x44 */
    char pad48[0x54 - 0x48];
    unsigned short f54;          /* +0x54 */
    char pad56[0x6];
    int *f5c;                    /* +0x5c */
    char pad60[0xa4 - 0x60];
    int a4;                      /* +0xa4 */
    unsigned short a8;           /* +0xa8 */
    unsigned short aa;           /* +0xaa */
    char padac[0xcc - 0xac];
    unsigned char cc;            /* +0xcc */
    unsigned char cd;            /* +0xcd */
    unsigned char ce;            /* +0xce */
    unsigned char cf;            /* +0xcf */
    unsigned char d0;            /* +0xd0 */
    char padd1[0x3];
    int d4;                      /* +0xd4 */
    unsigned int d8;             /* +0xd8 */
    unsigned int dc;             /* +0xdc */
    unsigned int e0;             /* +0xe0 */
    unsigned int e4;             /* +0xe4 */
    Anim25 *e8;                  /* +0xe8 */
    char padec[0xf8 - 0xec];
    int f8;                      /* +0xf8 */
};

static inline short plain_tile(Blk *b, unsigned short px, unsigned short py)
{
    MapGrid *g = b->p8;
    int tile = *(g->tiles + (px >> 4) + (py >> 4) * g->width);
    unsigned char fl = ((unsigned char *)g)[tile + 0x3550];

    if (fl & 1) {
        if (*(g->sub_ptr[((unsigned char *)g)[tile + 0x670]] + g->tile_off[tile] + (px & 0xf) + ((py & 0xf) << 4)) != 0 || (fl & 0x40))
            return 1;
    }
    return 0;
}

static inline short cell(Blk *b, unsigned short px, unsigned short py)
{
    if (b->d4 == 1) {
        if ((unsigned int)px << 7 >= b->d8 && (unsigned int)px << 7 <= b->e0 &&
            (unsigned int)py << 7 >= b->dc && (unsigned int)py << 7 <= b->e4) {
            Anim25 *a = b->e8;
            FrameSet *b60 = a->frames;
            int frame68 = a->cur_frame;
            unsigned char *bits = b60->p[frame68];
            int x0 = (int)(b->d8 >> 7) - b60->m[frame68].xoff;
            int y0 = (int)(b->dc >> 7) - b60->m[frame68].yoff;
            int dx = (int)px - x0;
            int dy = (int)py - y0;
            if (*(bits + 4 + dx + dy * *(unsigned short *)bits) == 0)
                return plain_tile(b, px, py);
            else
                return plain_tile(b, px, py) | 1;
        }
    }
    return plain_tile(b, px, py);
}

extern "C" int t_12a70(Blk *b)
{
    int xb, yb, i;

    if (b->f8 == 1)
        return 0;
    if (b->a4 == 4)
        return 0;

    xb = (int)(b->f40 >> 7);
    yb = (int)(b->f44 >> 7);
    if ((int)(b->f44 - b->aa) < 0) {
        g_165f0(b, b->f5c[7]);
        b->aa = b->f54;
        b->a4 = 4;
        b->a8 = 0;
        return 0;
    }
    if (b->a4 != 3) {
        b->a4 = 3;
        b->aa = b->f54;
    }

    for (i = 0; i < (b->aa >> 7); i++) {
        if (cell(b, xb + b->cc, yb - i) == 0 &&
            cell(b, xb + b->ce, yb - i) == 0 &&
            cell(b, xb + b->d0, yb - i) == 0) {
            b->f44 -= 0x80;
        } else {
            g_165f0(b, b->f5c[7]);
            b->aa = b->f54;
            b->a4 = 4;
            b->a8 = 0;
            return 0;
        }
    }

    if (b->aa - b->f3e > 0) {
        b->aa -= b->f3e;
        return 1;
    } else {
        b->aa = b->f54;
        b->a4 = 4;
        b->a8 = 0;
        return 0;
    }
}
