/* Object B of row 0x1d5c4: 0x1d668..0x1f024 (6,589 B; 6,588 B kept before 0x1f024).
 * Next original object starting at 8-mod-16 (section base 0x1d668):
 *   0x1d668..0x1d824  t_1d668     wander/timer AI update
 *   0x1d828..0x1de82  t_1d828     collision/group/tile AI update
 *   0x1de88..0x1ede4  t_1de88     combat/chase/flee AI update
 *   0x1ede8..0x1f006  t_1ede8     hazard/jump AI update
 *   0x1f008..0x1f024  dtor_1f008  derived destructor (vptr -> 0x29090, call g_1d5c4)
 */
extern "C" {
extern int g_8512c;
extern int g_7512c[];
extern int g_98c0(void *, int);
extern void g_9900(void *, int, void *);
extern void g_165f0(void *, int);
extern void g_1d5c4(void *, int);
}

#define PICK(n) ((g_8512c <= 0x3fff) ? (g_7512c[g_8512c++] % (n)) : (g_8512c = 0, g_7512c[0] % (n)))
#define RAND_12C() ((g_8512c <= 0x3fff) ? g_7512c[g_8512c++] : (g_8512c = 0, g_7512c[0]))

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
    char pad0[0x14];
    void *f14;
    unsigned char f18[4];
    char pad1c[0x4];
    int f20;
    int f24;
    char pad28[0xc];
    unsigned short f34;
    char pad36[0xa];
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
    char pada8[0x8];
    T *fb0;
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
    T *f1f0;
    T *f1f4;
    T *f1f8;
    int f1fc;
    int f200;
    int f204;
    T *f208;
    int f20c;
    int f210;
    int f214;
    int f218;
    int f21c;
    int f220;
    int f224;
    int f228;
    int f22c;
    int f230;
    int f234;
    int f238;
    int f23c;
    int f240;
    int f244;
    unsigned int f248;
    int f24c;
    int f250;
    int f254;
    char pad258[0x8];
    int f260;
    int f264;
    int f268;
    int f26c;
    unsigned int f270;
    unsigned int f274;
    int f278;
    int f27c;
    int f280;
    int f284;
    int f288;
    int f28c;
    int f290;
    int f294;
    int f298;
    int f29c;
    int f2a0;
    int f2a4;

    inline void get_bbox(unsigned int &x0, unsigned int &y0, unsigned int &x1, unsigned int &y1) {
        x0 = (b60->p[f68].x1 << 7) + f40;
        y0 = ((b60->p[f68].x2 + f1ac) << 7) + f44;
        int w = fc8;
        int r = b60->p[f68].x0 + 1;
        x1 = ((w - r) << 7) + f40;
        int h = fc9;
        int bt = b60->p[f68].x3 + 1;
        y1 = ((h - bt) << 7) + f44;
    }
};

extern "C" void t_1d668(T *b)
{
    if (b->f264 == 1) {
        if (b->fa4 != 3 && b->fa4 != 4) {
            b->f1cc++;
            b->f1d8++;
        }
        b->f268 = PICK(350);
        b->f264 = 0;
        if (b->f224 == 4) {
            b->f22c = b->f224;
            while (b->f22c == b->f224)
                b->f224 = RAND_12C() % 4;
        } else if (b->fb4 == 1) {
            if (b->f26c > 2) {
                int old = b->f224;
                while (old == b->f224)
                    b->f224 = RAND_12C() % 4;
                b->f26c = 0;
            } else {
                b->f26c++;
            }
        }
    } else {
        b->f1d8++;
        if (b->f224 != 4)
            b->f268--;
        else
            b->f268 -= 4;
        if (b->f268 <= 0)
            b->f264 = 1;
    }
}

extern "C" void t_1d828(T *b)
{
    if (b->f224 == 4) {
        b->f1d8 -= 2;
        b->fb4 = 1;
    }
    if (g_98c0(b, 9) == 1)
        b->f1cc += 2;
    if (g_98c0(b, 8) == 1)
        b->f1d0 += 2;
    int v4 = g_98c0(b, 4);
    int v5 = g_98c0(b, 5);
    int v6 = g_98c0(b, 6);
    int v7 = g_98c0(b, 7);

    if (b->f210 == 0 || (b->f210 == 1 && b->f208->f20 == b->f1c8)) {
        if (v4 == 1) {
            if (b->f238 > 1) {
                b->f228 = 4;
                b->f240 = 0;
                b->f244 = 0;
            }
            b->f238++;
            g_165f0(b, b->f5c[0x24 / 4]);
        }
        if (v5 == 1) {
            if (b->f238 > 1) {
                b->f228 = 4;
                b->f240 = 0;
                b->f244 = 0;
            }
            b->f238++;
            g_165f0(b, b->f5c[0x28 / 4]);
        }
        if (v7 == 1) {
            if (b->f238 > 1) {
                b->f228 = 4;
                b->f240 = 0;
                b->f244 = 0;
            }
            b->f238++;
            g_165f0(b, b->f5c[0x2c / 4]);
        }
        if (v6 == 1) {
            if (b->f238 > 1) {
                b->f228 = 4;
                b->f240 = 0;
                b->f244 = 0;
            }
            b->f238++;
            g_165f0(b, b->f5c[0x30 / 4]);
        }
    }

    if (b->f200 == 1 && b->f1ec->f20 == b->f1c8) {
        b->f1f0 = b->f1ec;
        if (b->f1f0->fb4 == 0 && b->f220 == 0 && b->f1f0->f1ec == b &&
            b->f1f0->f228 != 4 && b->f1f0->f234 > b->f234 && b->f1c0 == 0) {
            b->f228 = b->f224 = b->f1f0->f228;
            b->f234 = b->f1f0->f234;
            b->f1c0 = 1;
            b->f238 = 0;
            switch (b->f228) {
            case 0: g_9900(b, 4, b->f1f0); break;
            case 1: g_9900(b, 5, b->f1f0); break;
            case 3: g_9900(b, 6, b->f1f0); break;
            case 2: g_9900(b, 7, b->f1f0); break;
            }
        }
    }

    if (b->f210 == 1 && b->f208->f20 == b->f1c8 && b->f208->fb4 == 6) {
        b->f1f4 = b->f208;
        if (b->f1f4->f228 != 4 && b->f1f4 != b->f1f8 &&
            b->f1f4->f234 > b->f234 && b->f1c0 == 0) {
            b->f228 = b->f224 = b->f1f4->f228;
            b->f234 = b->f1f4->f234;
            b->f1c0 = 1;
            b->f238 = 0;
            b->f1f8 = b->f1f4;
            switch (b->f228) {
            case 0: g_9900(b, 4, b->f1f4); break;
            case 1: g_9900(b, 5, b->f1f4); break;
            case 3: g_9900(b, 6, b->f1f4); break;
            case 2: g_9900(b, 7, b->f1f4); break;
            }
        }
    }

    if (b->f214 == 1) {
        int dir;
        switch (b->f224) {
        case 0: dir = 2; break;
        case 1: dir = 3; break;
        case 2: dir = 1; break;
        case 3: dir = 0; break;
        default: return;
        }
        switch (b->f18[dir]) {
        case 7:
            if (b->fa4 == 1 || b->fa4 == 2) {
                if (b->f9c == 3) {
                    b->f1cc += 2;
                    b->f1d0 += 2;
                } else {
                    b->f1cc -= 2;
                    b->f1d0 += 2;
                }
            }
            break;
        case 6:
            if (b->fa4 == 1 || b->fa4 == 2) {
                if (b->f9c == 0) {
                    b->f1cc += 2;
                    b->f1d0 += 2;
                } else {
                    b->f1cc -= 2;
                    b->f1d0 += 2;
                }
            }
            break;
        case 8:
            if (b->fa4 != 4) {
                b->f1cc -= 2;
                b->f1d0 += 2;
                b->f1d8 -= 2;
            }
            break;
        case 9:
            b->f1d4 += 2;
            b->f1d8 -= 2;
            if (b->fa4 != 1 && b->fa4 != 2)
                b->f1cc -= 2;
            break;
        case 2:
            if (b->f9c == 0) {
                b->f1cc += 2;
                b->f1d0 -= 2;
                b->f1d8 += 2;
            } else {
                b->f1cc -= 2;
                b->f1d0 -= 2;
                b->f1d8 += 2;
            }
            break;
        case 3:
            if (b->f9c == 3) {
                b->f1cc += 2;
                b->f1d0 -= 2;
                b->f1d8 += 2;
            } else {
                b->f1cc -= 2;
                b->f1d0 -= 2;
                b->f1d8 += 2;
            }
            break;
        case 1:
            b->f22c = b->f224;
            if (b->fb4 == 6)
                b->f224 = b->f228;
            else
                b->f224 = 4;
            b->f228 = 4;
            if (++b->f290 > 3)
                b->f250 = 1;
            break;
        }
    }
}

extern "C" void t_1de88(T *b)
{
    unsigned int x0, y0, x1, y1, ax0, ay0, ax1, ay1;

    if (b->f2a4 > 0)
        b->f2a4--;

    if (b->f44 > b->f248 + 0x1000)
        b->f24c = 0;
    else if (b->f44 < b->f248 - 0x1000)
        b->f24c = 2;
    else
        b->f24c = 1;

    if (b->f250 == 1) {
        if (b->f294 == 0) {
            b->f34 >>= 1;
            b->f294 = 1;
        }
        if (b->f218 != 2) {
            b->f250 = 0;
            if (b->f294 == 1) {
                b->f34 <<= 1;
                b->f294 = 0;
            }
        }
    }

    if (b->f218 == 2 && b->f250 == 0) {
        if (b->f200 == 1 && b->f254 == 0 && (b->f1c4 == b->f1ec->f20 || b->f1ec->f20 == 0)) {
            if (b->f2a4 == 0) {
                g_165f0(b, b->f5c[0x3c / 4]);
                b->f2a4 = 0x78;
            }
            if (++b->f290 > 3)
                b->f250 = 1;
            b->f248 = b->f44;
            b->f1e8 = b->f1ec->fa4;
            b->f278 = 0;
            b->f27c = 0;
            b->f280 = 0;
            if (b->f1c0 == 0)
                b->f234 = *(int *)((char *)b->f14 + 0x1f5c4);
            b->f238 = 0;
            b->fb4 = 0;
            b->f230 = 1;
            if (b->f9c == 0) {
                b->f224 = 3;
                b->f228 = 2;
            } else {
                b->f224 = 2;
                b->f228 = 3;
            }
            if (b->f1e8 != 4 && b->fa4 == 4 && b->f23c == 0)
                b->f228 = 0;
            if (b->f1e8 == 4 && b->fa4 != 4 && b->f23c == 0) {
                b->get_bbox(x0, y0, x1, y1);
                b->f1ec->get_bbox(ax0, ay0, ax1, ay1);
                if (ay1 - 0x800 > y1)
                    b->f228 = 1;
            }
            b->f1cc += 3;
        } else {
            if (b->f24c == 0)
                b->f228 = 0;
            else if (b->f24c == 2)
                b->f228 = 1;
        }
        if (b->f260 == 1 && b->fa4 == 2) {
            b->f1cc += 3;
            if (++b->f290 > 3)
                b->f250 = 1;
            if (b->f278 == 1) {
                if (b->f230 == 0)
                    b->fb4 = 1;
                else
                    b->fb4 = 0;
                b->f278 = 0;
                b->f27c = 0;
            }
        }
    } else {
        if (b->f210 == 1 && (b->f1c4 == b->f208->f20 || b->f208->f20 == 0)) {
            b->f248 = b->f44;
            b->f1e0 = b->f208->f20;
            b->f1e4 = b->f208->f9c;
            b->f1e8 = b->f208->fa4;
            b->f270 = b->f208->f40;
            b->f274 = b->f208->f44;
            if (b->f1c0 == 0)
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
            if (b->f1ec->f20 == 6 && b->f218 != 0) {
                b->f278 = 1;
                b->f27c = 0;
                b->f280 = 0;
                b->f248 = b->f44;
                b->f1e4 = b->f1ec->f9c;
                b->f1e8 = b->f1ec->fa4;
                b->f270 = b->f1ec->f40;
                b->f274 = b->f1ec->f44;
                if (b->f9c == 0)
                    b->f224 = 2;
                else
                    b->f224 = 3;
            } else if (b->f1c4 == b->f1ec->f20 || b->f1ec->f20 == 0) {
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
                if (b->f220 == 0) {
                    if (b->f1e8 == 3) {
                        if (PICK(3) == 0)
                            b->f1d0 += 3;
                    } else if (b->f1e8 == 4) {
                        if (PICK(3) == 0)
                            b->f1d4 += 3;
                    }
                }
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
                    b->fb4 = 6;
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
                        b->get_bbox(x0, y0, x1, y1);
                        b->f1ec->get_bbox(ax0, ay0, ax1, ay1);
                        if (ay1 - 0x800 > y1) {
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
                    if (b->f1c0 == 0)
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
                    b->f1cc += 3;
                    b->f1d8 += 3;
                } else {
                    b->f1cc -= 3;
                    if (b->f200 == 1 &&
                        (b->f1c4 == b->f1e0 || b->f1e0 == 0 ||
                         (b->f1c8 == b->f1e0 && b->f1ec->fb4 == 6 &&
                          b->f1ec->f24 != 0xb && b->f1ec->f9c == b->f9c)) &&
                        b->f220 == 0 && (b->fa4 == 1 || b->fa4 == 2))
                        b->f1d8 -= 3;
                }
            } else if (b->f270 - 0x80 > b->f40) {
                if (b->f9c != 3) {
                    b->f1cc += 3;
                    b->f1d8 += 3;
                } else {
                    b->f1cc -= 3;
                    if (b->f200 == 1 &&
                        (b->f1c4 == b->f1e0 || b->f1e0 == 0 ||
                         (b->f1c8 == b->f1e0 && b->f1ec->fb4 == 6)) &&
                        b->f220 == 0 && (b->fa4 == 1 || b->fa4 == 2))
                        b->f1d8 -= 3;
                }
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
                    if (b->f1c0 == 0)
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
                    if (b->f1c0 == 0)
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
}

extern "C" void t_1ede8(T *b)
{
    int v1 = g_98c0(b, 1);
    int v0 = g_98c0(b, 0);
    int v3 = g_98c0(b, 3);
    int v2 = g_98c0(b, 2);

    if ((b->f200 == 1 && (b->f1ec->f20 != b->f1c4 || b->f1ec->f20 != 0)) || b->f200 == 0) {
        if (((v1 == 1 || v3 == 1) && b->f9c == 0) ||
            ((v0 == 1 || v2 == 1) && b->f9c == 3)) {
            b->f1cc += 0x28;
            if (++b->f290 > 3)
                b->f250 = 1;
        }
        if (v0 == 1 || v2 == 1) {
            b->f224 = 2;
            if (b->f1c0 == 0)
                b->f234 = *(int *)((char *)b->f14 + 0x1f5c4);
            b->f238 = 0;
            b->f228 = b->f224;
        }
        if (v1 == 1 || v3 == 1) {
            b->f224 = 3;
            if (b->f1c0 == 0)
                b->f234 = *(int *)((char *)b->f14 + 0x1f5c4);
            b->f238 = 0;
            b->f228 = b->f224;
        }
        if ((v3 == 1 && b->f9c == 0) || (v2 == 1 && b->f9c == 3))
            b->f1d0 += 4;
    }

    if (b->f204 == 1) {
        if (b->fb0->f24 == 0x53 || g_98c0(b, 10) == 1) {
            b->f2a0 = 0x12c;
        } else if (b->f21c == 0 && (b->fa4 == 1 || b->fa4 == 2)) {
            b->f1d0 += 4;
            b->f298 = 1;
            b->f23c = 1;
        }
    }

    if (b->f23c == 1 && (b->fa4 == 1 || b->fa4 == 2))
        b->f23c = 0;

    if (b->f298 == 1) {
        if (--b->f29c <= 0) {
            b->f1d4 += 4;
            b->f298 = 0;
            b->f29c = 10;
        }
    }
}

extern "C" void dtor_1f008(char *self, int flags)
{
    *(void **)(self + 0x1bc) = (void *)0x29090;
    g_1d5c4(self, flags);
}
