extern "C" {
void g_4be20(void *, const char *);
int g_67bfc(char *, const char *, int);
void g_1add0(void *, void *);
}

struct pad4_36d78 {
    unsigned char f1f4, f1f5, f1f6, f1f7;
};

struct bank_36d78 {
    char pad[0x1f4];
    struct pad4_36d78 p[1];
};

struct world_36d78 {
    char pad[0x16e0];
    int f16e0;
};

struct obj_36d78 {
    char pad00[0x14];
    struct world_36d78 *f14;        /* 0x14 */
    char pad18[4];
    struct obj_36d78 *f1c;          /* 0x1c */
    int f20;                        /* 0x20 */
    int f24;                        /* 0x24 */
    char pad28[8];
    int f30;                        /* 0x30 */
    char pad34[2];
    short f36;                      /* 0x36 */
    short f38;                      /* 0x38 */
    short f3a;                      /* 0x3a */
    short f3c;                      /* 0x3c */
    char f3e;                       /* 0x3e */
    char pad3f[1];
    unsigned int screen_x;          /* 0x40 */
    unsigned int screen_y;          /* 0x44 */
    char pad48[0x18];
    struct bank_36d78 *b60;         /* 0x60 */
    int f64;                        /* 0x64 */
    int frame68;                    /* 0x68 */
    char pad6c[0x30];
    int f9c;                        /* 0x9c */
    int fa0;                        /* 0xa0 */
    int fa4;                        /* 0xa4 */
    char pada8[4];
    struct obj_36d78 *ac;           /* 0xac */
    char padb0[4];
    int fb4;                        /* 0xb4 */
    char padb8[0x10];
    unsigned char pad_x;            /* 0xc8 */
    unsigned char pad_y;            /* 0xc9 */
    char padca[0x9a];
    int f164;                       /* 0x164 */
    int f168;                       /* 0x168 */
    char pad16c[0x40];
    int scroll1ac;                  /* 0x1ac */
    char pad1b0[0xc];
    int f1bc;                       /* 0x1bc */
    int f1c0;                       /* 0x1c0 */

    inline void get_bbox(unsigned int &x0, unsigned int &y0, unsigned int &x1, unsigned int &y1) {
        x0 = (b60->p[frame68].f1f5 << 7) + screen_x;
        y0 = ((b60->p[frame68].f1f6 + scroll1ac) << 7) + screen_y;
        int w = pad_x;
        int r = b60->p[frame68].f1f4 + 1;
        x1 = ((w - r) << 7) + screen_x;
        int h = pad_y;
        int b = b60->p[frame68].f1f7 + 1;
        y1 = ((h - b) << 7) + screen_y;
    }
};

extern "C" void t_36d78(struct obj_36d78 *b)
{
    b->f24 = 0x51;
    b->f1c0 = 1;
    b->f20 = 7;
    b->f30 = -1;
    b->f36 = 0x3200;
    b->f38 = 1;
    b->f3a = 0x200;
    b->f3c = 0x100;
    b->f3e = 0;
    b->f9c = 3;
    b->fa0 = 1;
    b->fa4 = 1;
    b->f164 = 1;
    b->f168 = 1;
}

extern "C" int t_36d78_2(struct obj_36d78 *b)
{
    char buf[0x20];
    unsigned int x0, y0, x1, y1;

    b->f64 = b->fa4;
    if (b->fb4 == 3)
        return 0;

    if (b->f1c0 == 1) {
        b->ac = b->f1c;
        b->f1c0 = 0;
        b->ac->get_bbox(x0, y0, x1, y1);
        b->screen_x = ((x0 + x1) >> 1) - (b->pad_x << 6) + 0x80;
        b->screen_y = y0 - (b->pad_y << 7);
    }

    if (b->ac->fa4 == 6) {
        if (b->f14->f16e0 == 1) {
            g_4be20(b->f14, "All done!");
        } else {
            g_67bfc(buf, "%d more to go!", b->f14->f16e0 - 1);
            g_4be20(b->f14, buf);
        }
        return 0;
    }
    return 1;
}

extern "C" void t_36d78_3(struct obj_36d78 *a, void *b)
{
    a->f1bc = 0x1aecc;
    g_1add0(a, b);
}

extern "C" const int tbl_36fb8[43][4] = {
    { 0x0, 0x0, 0x0, 0x36e08 },
    { 0x0, 0x0, 0x0, 0x36be8 },
    { 0x0, 0x0, 0x0, 0x368d8 },
    { 0x0, 0x0, 0x0, 0x36658 },
    { 0x0, 0x0, 0x0, 0x363b8 },
    { 0x0, 0x0, 0x0, 0x36118 },
    { 0x0, 0x0, 0x0, 0x36048 },
    { 0x0, 0x0, 0x0, 0x358a8 },
    { 0x0, 0x0, 0x0, 0x35618 },
    { 0x0, 0x0, 0x0, 0x35278 },
    { 0x0, 0x0, 0x0, 0x34f78 },
    { 0x0, 0x0, 0x0, 0x34cf8 },
    { 0x0, 0x0, 0x0, 0x34b08 },
    { 0x0, 0x0, 0x0, 0x347d8 },
    { 0x0, 0x0, 0x0, 0x343a8 },
    { 0x0, 0x0, 0x0, 0x34118 },
    { 0x0, 0x0, 0x0, 0x33f88 },
    { 0x0, 0x0, 0x0, 0x33e38 },
    { 0x0, 0x0, 0x0, 0x33768 },
    { 0x0, 0x0, 0x0, 0x332b8 },
    { 0x0, 0x0, 0x0, 0x31458 },
    { 0x0, 0x0, 0x0, 0x32608 },
    { 0x0, 0x0, 0x0, 0x32488 },
    { 0x0, 0x0, 0x0, 0x321e8 },
    { 0x0, 0x0, 0x0, 0x32078 },
    { 0x0, 0x0, 0x0, 0x31eb8 },
    { 0x0, 0x0, 0x0, 0x327e8 },
    { 0x0, 0x0, 0x0, 0x31088 },
    { 0x0, 0x0, 0x0, 0x30f38 },
    { 0x0, 0x0, 0x0, 0x30dd8 },
    { 0x0, 0x0, 0x0, 0x308b8 },
    { 0x0, 0x0, 0x0, 0x303d8 },
    { 0x0, 0x0, 0x0, 0x30288 },
    { 0x0, 0x0, 0x0, 0x30018 },
    { 0x0, 0x0, 0x0, 0x2fdb8 },
    { 0x0, 0x0, 0x0, 0x2fb78 },
    { 0x0, 0x0, 0x0, 0x2f918 },
    { 0x0, 0x0, 0x0, 0x2f638 },
    { 0x0, 0x0, 0x0, 0x2f348 },
    { 0x0, 0x0, 0x0, 0x2f0f8 },
    { 0x0, 0x0, 0x0, 0x2ed88 },
    { 0x0, 0x0, 0x0, 0x2e938 },
    { 0x0, 0x0, 0x0, 0x2e768 }
};
