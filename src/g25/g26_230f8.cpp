extern "C" {
extern void g_165f0(void *, int);
extern void g_9740(void *, void *, void *, int, int, int);
extern void g_3bf0c(void *);
extern void g_49840(void *, void *, unsigned short, unsigned short, int);
extern void g_418ac(void);
}

struct BaseObj {
    char pad[0x1bc];
    BaseObj(void *f14, void *f4, void *f8, int fc, int f10) {
        g_9740(this, f14, f4, f8, fc, f10);
    }
};

struct Sub : BaseObj {
    void *f1bc;
    char pad1c0[0x7c8 - 0x1c0];
    Sub(void *f14, void *f4, void *f8, int fc, int f10)
        : BaseObj(f14, f4, f8, fc, f10) {
        f1bc = (void *)g_418ac;
        g_3bf0c(this);
    }
};

struct B60Item {
    unsigned char x0;
    unsigned char x1;
    unsigned char x2;
    unsigned char x3;
};

struct B60 {
    char pad[0x1f4];
    B60Item p[1];
};

struct T {
    int f0;
    void *f4;
    void *f8;
    int fc;
    int f10;
    void *f14;
    char pad18[0x8];
    int f20;
    char pad24[0x1c];
    unsigned int f40;
    unsigned int f44;
    char pad48[0x14];
    int *f5c;
    B60 *b60;
    int f64;
    int f68;
    char pad6c[0x30];
    int f9c;
    int fa0;
    int fa4;
    char pada8[0x4];
    T *fac;
    int fb0;
    int fb4;
    char padb8[0x10];
    unsigned char fc8;
    unsigned char fc9;
    char padca[0xe2];
    int f1ac;
    char pad1b0[0xc];
    void *f1bc;
    int f1c0;
    int f1c4;
    int f1c8;
    int f1cc;
    int f1d0;
    int f1d4;
    int f1d8;
    int f1dc;
    int f1e0;
    int f1e4;
    int f1e8;
    T *f1ec;
    char pad1f0[0x10];
    int f200;
    char pad204[0x4];
    T *f208;
    int f20c;
    int f210;
    char pad214[0x10];
    int f224;
    int f228;
    int f22c;
    int f230;
    int f234;
    int f238;
    int f23c;
    char pad240[0x8];
    unsigned int f248;
    int f24c;
    int f250;
    int f254;
    char pad258[0x8];
    int f260;
    char pad264[0xc];
    unsigned int f270;
    unsigned int f274;
    int f278;
    int f27c;
    int f280;
    int f284;
    int f288;
    int f28c;
};

struct Rect {
    unsigned int y1, x1, y0, x0;
};

static inline void edges(T *m, Rect *r)
{
    r->x0 = (m->b60->p[m->f68].x1 << 7) + m->f40;
    r->y0 = ((m->b60->p[m->f68].x2 + m->f1ac) << 7) + m->f44;
    r->x1 = (((m->fc8 - 1) - m->b60->p[m->f68].x0) << 7) + m->f40;
    r->y1 = m->f44 + (((m->fc9 - 1) - m->b60->p[m->f68].x3) << 7);
}

extern "C" void t_230f8(T *b)
{
    if (b->fb4 == 1) {
        b->f1d8 -= 3;
        b->f1d0 -= 3;
        b->f1cc -= 3;
        if (b->f200 == 1 && b->f254 == 0 && (b->f1c4 == b->f1ec->f20 || b->f1ec->f20 == 0)) {
            g_165f0(b, b->f5c[0x34 / 4]);
        }
    }

    if (b->f44 > b->f248 + 0x1000)
        b->f24c = 0;
    else if (b->f44 < b->f248 - 0x1000)
        b->f24c = 2;
    else
        b->f24c = 1;

    if (b->f210 == 1 && (b->f1c4 == b->f208->f20 || b->f208->f20 == 0)) {
        Sub *o = new Sub(b->f14, b->f4, b->f8, b->fc, b->f10);
        g_49840(b->f14, o, (unsigned short)(b->f40 >> 7), (unsigned short)(b->f44 >> 7), 3);
        ((T *)o)->fac = b->f208;
        b->fa4 = 6;
        b->f248 = b->f44;
        b->f1e0 = b->f208->f20;
        b->f1e4 = b->f208->f9c;
        b->f1e8 = b->f208->fa4;
        b->f270 = b->f208->f40;
        b->f274 = b->f208->f44;
        b->f234 = *(int *)((char *)b->f14 + 0x1f5c4);
        b->f238 = 0;
        b->f224 = 4;
        b->f228 = 4;
        if ((b->f1e4 == 3 && b->f9c == 0) || (b->f1e4 == 0 && b->f9c == 3))
            b->f1cc -= 3;
        else
            b->f1cc += 3;
        b->f278 = 1;
        b->f27c = 0;
        b->f280 = 1;
        b->fb4 = 6;
        b->f230 = 1;
    }

    if (b->f200 == 1 && b->f254 == 0) {
        if (b->f1c4 == b->f1ec->f20 || b->f1ec->f20 == 0) {
            b->f1dc += 3;
            b->f278 = 1;
            b->f27c = 0;
            b->f280 = 1;
            b->fb4 = 6;
            b->f230 = 1;
            b->f248 = b->f44;
            b->f1e0 = b->f1ec->f20;
            b->f1e4 = b->f1ec->f9c;
            b->f1e8 = b->f1ec->fa4;
            b->f270 = b->f1ec->f40;
            b->f274 = b->f1ec->f44;
            if (b->f1e8 == 4 && b->fa4 == 3)
                b->f284 = 1;
            if (b->f1e8 != 4 && b->fa4 == 4 && b->f23c == 0)
                goto chest_a;
            if (b->f1e8 == 4 && b->fa4 != 4 && b->f23c == 0)
                goto chest_b;
            if (b->f9c == 0)
                goto chest_c0;
            else
                goto chest_c1;
        } else {
            b->f1e0 = b->f1ec->f20;
            if (b->f230 == 0)
                b->fb4 = 1;
            else
                b->fb4 = 0;
            if (b->f280 != 1 && b->f1ec->fb4 == 6) {
                b->f248 = b->f44;
                b->f1e0 = b->f1ec->f20;
                b->f1e4 = b->f1ec->f9c;
                b->f1e8 = b->f1ec->fa4;
                b->f270 = b->f1ec->f40;
                b->f274 = b->f1ec->f44;
                b->f278 = 1;
                b->f27c = 0;
                if (b->f1e8 != 4 && b->fa4 == 4 && b->f23c == 0) {
                chest_a:
                    b->f224 = 0;
                    b->f228 = 0;
                } else if (b->f1e8 == 4 && b->fa4 != 4 && b->f23c == 0) {
                chest_b:
                    Rect c, a;
                    edges(b, &c);
                    edges(b->f1ec, &a);
                    if (a.y1 - 0x800 > c.y1) {
                        b->f224 = 1;
                        b->f228 = 1;
                    }
                } else {
                    if (b->f9c == 0) {
                    chest_c0:
                        b->f224 = 2;
                        b->f228 = 2;
                    } else {
                    chest_c1:
                        b->f224 = 3;
                        b->f228 = 3;
                    }
                }
                b->f234 = *(int *)((char *)b->f14 + 0x1f5c4);
                b->f238 = 0;
            }
        }
    }

    if (b->f260 == 1 && b->fa4 == 2) {
        b->f1cc += 3;
        if (b->f278 == 1) {
            if (b->f230 == 0)
                b->fb4 = 1;
            else
                b->fb4 = 0;
            b->f278 = 0;
            b->f27c = 0;
        }
    }

    if (b->f284 == 1) {
        b->f1cc -= 3;
        if (b->f280 == 0 && b->fa4 == 3)
            b->f1d4 += 3;
        if (--b->f28c <= 0) {
            b->f278 = 0;
            b->f284 = 0;
            b->f28c = 4;
        }
    }

    if (b->f27c == 1) {
        b->f1cc -= 3;
        if (--b->f288 <= 0) {
            b->f278 = 0;
            b->f27c = 0;
            b->f288 = 0x14;
        }
    }

    if (b->f278 == 1 && b->f27c == 0) {
        if (b->f270 + 0x80 < b->f40) {
            if (b->f9c != 0) {
            lbl_add3:
                b->f1cc += 3;
                b->f1d8 += 3;
                return;
            } else {
            lbl_sub3:
                b->f1cc -= 3;
                return;
            }
        } else if (b->f270 - 0x80 > b->f40) {
            if (b->f9c != 3)
                goto lbl_add3;
            else
                goto lbl_sub3;
        } else {
            if (b->f230 == 0)
                b->fb4 = 1;
            else
                b->fb4 = 0;
            b->f27c = 1;
            b->f280 = 0;
            switch (b->f1e8) {
            case 3:
                if ((b->f1e4 == 3 && b->f9c == 0) || (b->f1e4 == 0 && b->f9c == 3))
                    b->f1cc += 3;
                else
                    b->f1cc -= 3;
                b->f1d0 += 3;
                b->f238 = 0;
                b->f224 = 0;
                b->f228 = 0;
                b->f234 = *(int *)((char *)b->f14 + 0x1f5c4);
                b->f238 = 0;
                break;
            case 4:
                if (b->fa4 == 4) {
                    if ((b->f1e4 == 3 && b->f9c == 0) || (b->f1e4 == 0 && b->f9c == 3))
                        b->f1cc += 3;
                    else
                        b->f1cc -= 3;
                }
                b->f238 = 0;
                b->f224 = 1;
                b->f228 = 1;
                b->f234 = *(int *)((char *)b->f14 + 0x1f5c4);
                b->f238 = 0;
                break;
            case 1:
            case 2:
                if ((b->f1e4 == 3 && b->f9c == 0) || (b->f1e4 == 0 && b->f9c == 3))
                    b->f1cc += 3;
                else
                    b->f1cc -= 3;
                b->f1d8 += 3;
                b->f238 = 0;
                if (b->f24c == 0)
                    b->f224 = 0;
                else if (b->f24c == 2)
                    b->f224 = 1;
                else
                    b->f224 = 4;
                b->f228 = b->f224;
                break;
            }
        }
    }
}
