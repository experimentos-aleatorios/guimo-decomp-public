/* Reconstruction of row 0x1a450 (2427 B), object G25_A8C7.O, carrier src/g25/g25.c */

extern void *g_667b0(unsigned int);      /* malloc-like */
extern void g_6679c(void *);             /* free-like   */
extern void g_19540(void *, int, int);   /* helper      */
extern int g_8512c;                      /* random index */
extern int g_7512c[];                    /* random table */

struct VP {
    unsigned char pad0[0x8];
    char *buf;
    unsigned char pad_c[0x60c - 0xc];
    int pitch;
    unsigned char pad610[0x668 - 0x610];
    short x0;
    short y0;
    short x1;
    short y1;
};

struct B60 {
    char *p[256];
    int count;
    int flag;
};

struct S {
    unsigned char pad0[0x8];
    struct VP *f8;
    unsigned char pad_c[0x14 - 0xc];
    int f14;
    unsigned char pad18[0x40 - 0x18];
    int f40;
    int f44;
    int f48;
    unsigned char pad4c[0x60 - 0x4c];
    struct B60 *f60;
    unsigned char pad64[0x68 - 0x64];
    int f68;
    unsigned char pad6c[0x9c - 0x6c];
    int f9c;
    unsigned char padA0[0xc8 - 0xa0];
    unsigned char fc8;
    unsigned char fc9;
    unsigned char padCa[0xf0 - 0xca];
    int ff0;
    unsigned char padF4[0xf8 - 0xf4];
    int ff8;
    int ffc;
    int f100;
    int f104;
    int f108;
    int f10c;
    int f110;
    int f114;
    int f118;
    unsigned char pad11c[0x168 - 0x11c];
    int f168;
    unsigned char pad16c[0x178 - 0x16c];
    int *f178;
    int *f17c;
    int *f180;
    int *f184;
    char *f188;
    int f18c;
    int f190;
};

extern int t_1a450(struct S *p, int mode, int arg)
{
    int col0, x, row0, stride, w;
    char *s;
    int n, k, i;
    unsigned char v;

    switch (mode) {
    case 0:
        if (p->ff0 != 0)
            return 0;

        n = p->fc8;
        n *= p->fc9;

        if (p->f178) { g_6679c(p->f178); p->f178 = 0; }
        if (p->f17c) { g_6679c(p->f17c); p->f17c = 0; }
        if (p->f180) { g_6679c(p->f180); p->f180 = 0; }
        if (p->f184) { g_6679c(p->f184); p->f184 = 0; }
        if (p->f188) { g_6679c(p->f188); p->f188 = 0; }

        p->f178 = (int *)g_667b0(n * 4);
        if (!p->f178)
            return 0;
        p->f17c = (int *)g_667b0(n * 4);
        if (!p->f17c) {
            g_6679c(p->f178);
            p->f178 = 0;
            return 0;
        }
        p->f180 = (int *)g_667b0(n * 4);
        if (!p->f180) {
            g_6679c(p->f178);
            g_6679c(p->f17c);
            p->f178 = 0;
            p->f17c = 0;
            return 0;
        }
        p->f184 = (int *)g_667b0(n * 4);
        if (!p->f184) {
            g_6679c(p->f178);
            g_6679c(p->f17c);
            g_6679c(p->f180);
            p->f178 = 0;
            p->f17c = 0;
            p->f180 = 0;
            return 0;
        }
        p->f188 = (char *)g_667b0(n);
        if (!p->f188) {
            g_6679c(p->f178);
            g_6679c(p->f17c);
            g_6679c(p->f180);
            g_6679c(p->f184);
            p->f178 = 0;
            p->f17c = 0;
            p->f180 = 0;
            p->f184 = 0;
            return 0;
        }

        switch (**(int **)(p->f14 + 0x1f5e8)) {
        case 2: x = 1; break;
        case 1: x = 2; break;
        case 0: x = 3; break;
        }

        if (p->f9c == 3) {
            col0 = 0;
            stride = x;
        } else {
            col0 = p->fc8 - 1;
            stride = -x;
        }

        if (p->f48 < 0)
            w = 0x80 - (p->f48 << 2);
        else
            w = 0x80;

        s = p->f60->p[p->f68];

        row0 = 0;
        k = 0;
        while (row0 < (int)p->fc8) {
            i = 0;
            while (i < (int)p->fc9) {
                v = *(char *)((col0 + (int)s) + p->fc8 * i + 4);
                if (v) {
                    p->f188[k] = v;
                    p->f180[k] = (g_8512c <= 0x3fff)
                        ? (g_7512c[g_8512c++] % (w << 1) - w)
                        : (g_8512c = 0, g_7512c[0] % (w << 1) - w);
                    if (p->f180[k] == 0)
                        p->f180[k] = 0x80;

                    p->f184[k] = (g_8512c <= 0x3fff)
                        ? -(g_7512c[g_8512c++] % (w << 1))
                        : (g_8512c = 0, -(g_7512c[0] % (w << 1)));
                    if (p->f184[k] == 0)
                        p->f184[k] = -0x80;

                    p->f178[k] = row0 << 7;
                    p->f17c[k] = i << 7;
                    k++;
                }
                i += x;
            }
            row0 += x;
            col0 += stride;
        }

        if (p->f60->flag != 0) {
            if (p->f9c == 3)
                col0 = 0;
            else
                col0 = p->fc8 - 1;

            s = p->f60->p[(p->f60->count >> 1) + p->f68];

            row0 = 0;
            while (row0 < (int)p->fc8) {
                i = 0;
                while (i < (int)p->fc9) {
                    v = *(char *)((col0 + (int)s) + p->fc8 * i + 4);
                    if (v) {
                        p->f188[k] = v;
                        p->f180[k] = (g_8512c <= 0x3fff)
                            ? (g_7512c[g_8512c++] % (w << 1) - w)
                            : (g_8512c = 0, g_7512c[0] % (w << 1) - w);
                        if (p->f180[k] == 0)
                            p->f180[k] = 0x80;

                        p->f184[k] = (g_8512c <= 0x3fff)
                            ? -(g_7512c[g_8512c++] % (w << 1))
                            : (g_8512c = 0, -(g_7512c[0] % (w << 1)));
                        if (p->f184[k] == 0)
                            p->f184[k] = -0x80;

                        p->f178[k] = row0 << 7;
                        p->f17c[k] = i << 7;
                        k++;
                    }
                    i += x;
                }
                row0 += x;
                col0 += stride;
            }
        }

        if (k != 0) {
            p->f18c = k;
            p->f190 = 0;
            p->ff0  = 5;
            p->ffc  = 1;
            p->ff8  = 1;
            p->f100 = 1;
            p->f104 = 1;
            p->f118 = 1;
            p->f10c = 1;
            p->f114 = 1;
            p->f108 = 1;
            p->f110 = 1;
            p->f168 = 1;
        } else {
            g_19540(p, 2, 0);
        }
        break;

    case 2:
        g_6679c(p->f178);
        g_6679c(p->f17c);
        g_6679c(p->f184);
        g_6679c(p->f180);
        g_6679c(p->f188);
        p->f178 = 0;
        p->f17c = 0;
        p->f180 = 0;
        p->f184 = 0;
        p->f188 = 0;
        p->ffc  = 0;
        p->ff8  = 0;
        p->f100 = 0;
        p->f118 = 0;
        p->f10c = 0;
        p->f114 = 0;
        p->f108 = 0;
        p->f110 = 0;
        p->ff0  = 0;
        break;

    case 1:
        p->f190 = 0;
        if (arg == 0) {
            for (k = 0; ; k++) {
                int px, py;
                if (k >= p->f18c)
                    break;
                if (p->f184[k] <= 0xff) {
                    char *arr;
                    struct VP *vp;
                    unsigned char c;
                    int x0;
                    px = ((unsigned int)(p->f40 + p->f178[k])) >> 7;
                    py = ((unsigned int)(p->f44 + p->f17c[k])) >> 7;
                    arr = p->f188;
                    vp = p->f8;
                    c = arr[k];
                    x0 = vp->x0;
                    if (px >= x0 && px <= vp->x1) {
                        int y0 = vp->y0;
                        if (py >= y0 && py <= vp->y1) {
                            int xx = (vp->x0 & 0xf) + px - x0;
                            int yy = (vp->y0 & 0xf) + py - y0;
                            *(vp->buf + xx + yy * vp->pitch) = c;
                        }
                    }
                    p->f178[k] -= p->f180[k];
                    p->f17c[k] += p->f184[k];
                    p->f184[k] += 0x10;
                    p->f190++;
                }
            }
        } else {
            for (k = 0; k < p->f18c; k++) {
                if (p->f184[k] <= 0xff) {
                    p->f178[k] -= p->f180[k];
                    p->f17c[k] += p->f184[k];
                    p->f184[k] += 0x10;
                    p->f190++;
                }
            }
        }
        if (p->f190 <= 0)
            g_19540(p, 2, 0);
        break;
    }

    return 1;
}
