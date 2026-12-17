extern "C" {
extern void g_165f0(void *, int);
extern void g_a650(void *, int);
}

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
    char pad18[0x8];
    int f20;
    char pad24[0x10];
    unsigned short f34;
    char pad36[0xa];
    unsigned int f40;
    unsigned int f44;
    char pad48[0x4];
    short f4c;
    char pad4e[0xe];
    int *f5c;
    B60 *b60;
    int f64;
    int f68;
    char pad6c[0x30];
    int f9c;
    int fa0;
    int fa4;
    char pada8[0xc];
    int fb4;
    char padb8[0x10];
    unsigned char fc8;
    unsigned char fc9;
    char padca[0x92];
    int f15c;
    char pad160[0xc];
    int f16c;
    int f170;
    char pad174[0x38];
    int f1ac;
    char pad1b0[0x10];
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
    int f290;
    int f294;
    char pad298[0xc];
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

extern "C" void t_25968(T *b)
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
        if (b->f200 == 1 && b->f254 == 0) {
            if (b->f1c4 == b->f1ec->f20 || b->f1ec->f20 == 0) {
                b->f1dc += 3;
                if (b->f1ec->fa4 == 3 || b->f1ec->fa4 == 4) {
                    if (b->f15c != 0x5d) {
                        b->f170 = 8;
                        b->f16c = -0x10;
                        b->f34 = 3;
                        b->f4c = 3;
                        b->f15c = 0x5d;
                    }
                } else {
                    if (b->f15c != 0x5e) {
                        b->f170 = 0x18;
                        b->f16c = -0x10;
                        b->f34 = 0x32;
                        b->f4c = 0x32;
                        b->f15c = 0x5e;
                    }
                }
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

        if (b->f210 == 1 && (b->f1c4 == b->f208->f20 || b->f208->f20 == 0)) {
            g_a650(b, 5);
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
                    if (b->f200 == 1 && b->f1c4 != b->f1e0 && b->f1e0 != 0 && b->f1c8 == b->f1e0 && b->f220 == 0)
                        b = 0;
                }
            } else if (b->f270 - 0x80 > b->f40) {
                if (b->f9c != 3) {
                    b->f1cc += 3;
                    b->f1d8 += 3;
                } else {
                    b->f1cc -= 3;
                    if (b->f200 == 1 && b->f1c4 != b->f1e0 && b->f1e0 != 0 && b->f1c8 == b->f1e0)
                        b = 0;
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
