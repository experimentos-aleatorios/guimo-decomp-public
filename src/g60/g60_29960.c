extern int g_7512c[];
extern int g_8512c;

extern int g_98c0(void *obj, int a);
extern void g_9900(void *a, int b, void *c);
extern void g_165f0(void *a, void *b);
extern void g_4be20(void *a, const char *b);

#define RND() (g_8512c <= 0x3fff ? g_7512c[g_8512c++] : (g_8512c = 0, g_7512c[0]))

struct S5c {
    char pad0[0x24];
    void *f24;
    void *f28;
    void *f2c;
    void *f30;
};

struct S29960 {
    char pad0[0x14];
    void *p14;              /* 0x14 */
    unsigned char f18[4];   /* 0x18 */
    char pad1c[0x20 - 0x1c];
    int f20;                /* 0x20 */
    char pad24[0x5c - 0x24];
    struct S5c *p5c;        /* 0x5c */
    char pad60[0x9c - 0x60];
    int f9c;                /* 0x9c */
    char pada0[0xa4 - 0xa0];
    int fa4;                /* 0xa4 */
    char pada8[0xb4 - 0xa8];
    int fb4;                /* 0xb4 */
    char padb8[0x1c0 - 0xb8];
    int f1c0;               /* 0x1c0 */
    int f1c4;               /* 0x1c4 */
    int f1c8;               /* 0x1c8 */
    int f1cc;               /* 0x1cc */
    int f1d0;               /* 0x1d0 */
    int f1d4;               /* 0x1d4 */
    int f1d8;               /* 0x1d8 */
    char pad1dc[0x1ec - 0x1dc];
    struct S29960 *f1ec;    /* 0x1ec */
    struct S29960 *f1f0;    /* 0x1f0 */
    struct S29960 *f1f4;    /* 0x1f4 */
    struct S29960 *f1f8;    /* 0x1f8 */
    char pad1fc[0x200 - 0x1fc];
    int f200;               /* 0x200 */
    char pad204[0x208 - 0x204];
    struct S29960 *f208;    /* 0x208 */
    struct S29960 *f20c;    /* 0x20c */
    int f210;               /* 0x210 */
    int f214;               /* 0x214 */
    char pad218[0x220 - 0x218];
    int f220;               /* 0x220 */
    int f224;               /* 0x224 */
    int f228;               /* 0x228 */
    int f22c;               /* 0x22c */
    char pad230[0x234 - 0x230];
    int f234;               /* 0x234 */
    int f238;               /* 0x238 */
    char pad23c[0x240 - 0x23c];
    int f240;               /* 0x240 */
    int f244;               /* 0x244 */
    char pad248[0x264 - 0x248];
    int f264;               /* 0x264 */
    int f268;               /* 0x268 */
    char pad26c[0x2a8 - 0x26c];
    int f2a8;               /* 0x2a8 */
    int f2ac;               /* 0x2ac */
    int f2b0;               /* 0x2b0 */
    char pad2b4[0x320 - 0x2b4];
    int f320;               /* 0x320 */
};

void t_29960(struct S29960 *s)
{
    if (s->f264 == 1) {
        if (s->fa4 != 3 && s->fa4 != 4) {
            s->f1cc++;
            s->f1d8++;
        }
        s->f268 = RND() % 0x15e;
        s->f264 = 0;
        if (s->f224 == 4) {
            int m;

            s->f224 = s->f22c;
            m = s->f22c;
            if (m == s->f224) {
                int want = m;
                int v;

                for (;;) {
                    v = RND() % 4;
                    s->f224 = v;
                    if (want != v)
                        break;
                }
            }
        }
    } else {
        s->f1d8++;
        if (s->f224 != 4 || s->f2ac == 0)
            s->f268--;
        else
            s->f268 -= 4;
        if (s->f268 <= 0)
            s->f264 = 1;
    }
}

void l_29ad0(struct S29960 *s)
{
    int a, b, c, d;
    int v;

    if (s->f224 == 4 && s->f2ac == 1) {
        s->f1d8 -= 2;
        s->fb4 = 1;
    }
    if (s->f2ac == 0) {
        if (++s->f2b0 > 0x12c) {
            s->f2ac = 1;
            s->f2b0 = 0;
        }
    }
    if (g_98c0(s, 9) == 1)
        s->f1cc += 2;
    if (g_98c0(s, 8) == 1)
        s->f1d0 += 2;

    if (s->f200 == 1 && s->f1ec->f20 == 0 && s->f2ac == 1) {
        s->f20c = s->f1ec;
        if (s->f220 == 0 &&
            (s->fa4 == 1 || s->fa4 == 2) &&
            (s->f20c->fa4 == 1 || s->f20c->fa4 == 2) &&
            s->f9c != s->f20c->f9c &&
            s->f2ac == 1) {
            if (s->f2a8 == 0) {
                switch (RND() % 4) {
                case 0: g_4be20(s->p14, "Hi!"); break;
                case 1: g_4be20(s->p14, "Hello!"); break;
                case 2: g_4be20(s->p14, "Bonjour!"); break;
                case 3: g_4be20(s->p14, "Good luck!"); break;
                }
                s->f2a8 = 1;
            }
            switch (s->f20c->f320) {
            case 0:
                s->f224 = 0;
                if (s->f2ac == 1) {
                    g_9900(s, 4, s->f20c);
                    g_4be20(s->p14, "Go up!");
                }
                s->f2ac = 0;
                break;
            case 1:
                s->f224 = 1;
                if (s->f2ac == 1) {
                    g_9900(s, 5, s->f20c);
                    g_4be20(s->p14, "Go down!");
                }
                s->f2ac = 0;
                break;
            case 2:
                s->f224 = 2;
                if (s->f2ac == 1) {
                    g_9900(s, 7, s->f20c);
                    g_4be20(s->p14, "Go left!");
                }
                s->f2ac = 0;
                break;
            case 3:
                s->f224 = 3;
                if (s->f2ac == 1) {
                    g_9900(s, 6, s->f20c);
                    g_4be20(s->p14, "Go right!");
                }
                s->f2ac = 0;
                break;
            }
        }
    }

    a = g_98c0(s, 4);
    b = g_98c0(s, 5);
    c = g_98c0(s, 6);
    d = g_98c0(s, 7);

    if (s->f210 == 0 || (s->f210 == 1 && (s->f208->f20 == s->f1c8 || s->f208->f20 == 0))) {
        if (a == 1) {
            if (s->f238 > 1) {
                s->f228 = 4;
                s->f240 = 0;
                s->f244 = 0;
            }
            s->f238++;
            g_165f0(s, s->p5c->f24);
        }
        if (b == 1) {
            if (s->f238 > 1) {
                s->f228 = 4;
                s->f240 = 0;
                s->f244 = 0;
            }
            s->f238++;
            g_165f0(s, s->p5c->f28);
        }
        if (d == 1) {
            if (s->f238 > 1) {
                s->f228 = 4;
                s->f240 = 0;
                s->f244 = 0;
            }
            s->f238++;
            g_165f0(s, s->p5c->f2c);
        }
        if (c == 1) {
            if (s->f238 > 1) {
                s->f228 = 4;
                s->f240 = 0;
                s->f244 = 0;
            }
            s->f238++;
            g_165f0(s, s->p5c->f30);
        }
    }

    if (s->f200 == 1 && s->f1ec->f20 != s->f1c4 && s->f1ec->f20 != 0) {
        s->f1f0 = s->f1ec;
        if (s->f1f0->fb4 != 1 && s->f220 == 0 && s->f1f0->f1ec == s &&
            s->f1f0->f228 != 4 && s->f1f0->f234 > s->f234 + 0x1e &&
            s->f224 != s->f1f0->f228) {
            s->f224 = s->f1f0->f228;
            s->f228 = s->f224;
            if (s->f1c0 == 0)
                s->f234 = s->f1f0->f234;
            s->f1c0 = 1;
            s->f238 = 0;
            switch (s->f228) {
            case 0: g_9900(s, 4, s->f1f0); break;
            case 1: g_9900(s, 5, s->f1f0); break;
            case 3: g_9900(s, 6, s->f1f0); break;
            case 2: g_9900(s, 7, s->f1f0); break;
            }
        }
    }

    if (s->f210 == 1 && s->f208->f20 == s->f1c8 && s->f208->f20 != 0 && s->f208->fb4 == 6) {
        s->f1f4 = s->f208;
        if (s->f1f4->f228 != 4 && s->f1f8 != s->f1f4 &&
            s->f1f4->f234 > s->f234 + 0x1e &&
            s->f224 != s->f1f4->f228) {
            s->f224 = s->f1f4->f228;
            s->f228 = s->f224;
            if (s->f1c0 == 0)
                s->f234 = s->f1f4->f234;
            s->f1c0 = 1;
            s->f238 = 0;
            s->f1f8 = s->f1f4;
            switch (s->f228) {
            case 0: g_9900(s, 4, s->f1f4); break;
            case 1: g_9900(s, 5, s->f1f4); break;
            case 3: g_9900(s, 6, s->f1f4); break;
            case 2: g_9900(s, 7, s->f1f4); break;
            }
        }
    }

    if (s->f214 == 1) {
        switch (s->f224) {
        case 0: v = 2; break;
        case 1: v = 3; break;
        case 2: v = 1; break;
        case 3: v = 0; break;
        default: return;
        }
        switch (s->f18[v]) {
        case 7:
            if (s->fa4 == 1 || s->fa4 == 2) {
                if (s->f9c == 3) {
                    s->f1cc += 2;
                    s->f1d0 += 2;
                } else {
                    s->f1cc -= 2;
                    s->f1d0 += 2;
                }
            }
            break;
        case 6:
            if (s->fa4 == 1 || s->fa4 == 2) {
                if (s->f9c == 0) {
                    s->f1cc += 2;
                    s->f1d0 += 2;
                } else {
                    s->f1cc -= 2;
                    s->f1d0 += 2;
                }
            }
            break;
        case 8:
            if (s->fa4 != 4) {
                s->f1cc -= 2;
                s->f1d0 += 2;
                s->f1d8 -= 2;
            }
            break;
        case 9:
            s->f1d4 += 2;
            s->f1d8 -= 2;
            if (s->fa4 != 1 && s->fa4 != 2)
                s->f1cc -= 2;
            break;
        case 2:
            if (s->f9c == 0) {
                s->f1cc += 2;
                s->f1d0 -= 2;
                s->f1d8 += 2;
            } else {
                s->f1cc -= 2;
                s->f1d0 -= 2;
                s->f1d8 += 2;
            }
            break;
        case 3:
            if (s->f9c == 3) {
                s->f1cc += 2;
                s->f1d0 -= 2;
                s->f1d8 += 2;
            } else {
                s->f1cc -= 2;
                s->f1d0 -= 2;
                s->f1d8 += 2;
            }
            break;
        case 1:
            s->f22c = s->f224;
            if (s->fb4 == 6) {
                s->f224 = s->f228;
            } else {
                s->f224 = 4;
                s->f228 = 4;
            }
            break;
        }
    }
}
