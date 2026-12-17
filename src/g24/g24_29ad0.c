/* 0x29ad0: h5 exact readable C (screen PASS, 2284/0).  C linkage for
 * the helper calls and globals; the full S layout is local to this block. */
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

typedef struct S {
    char pad0[0x14];
    void *f14;            /* 0x14 */
    u8 f18[4];
    char pad1c[0x4];
    s32 f20;              /* 0x20 */
    char pad24[0x38];
    struct S2 { void *p[0x0d]; } *f5c; /* 0x5c, use as array of ptrs */
    char pad60[0x3c];
    s32 f9c;              /* 0x9c */
    char padA0[4];
    s32 fa4;              /* 0xa4 */
    char padA8[0xc];
    s32 fb4;              /* 0xb4 */
    char padB8[0x108];
    s32 f1c0;             /* 0x1c0 */
    s32 f1c4;             /* 0x1c4 */
    s32 f1c8;             /* 0x1c8 */
    s32 f1cc;             /* 0x1cc */
    s32 f1d0;             /* 0x1d0 */
    s32 f1d4;             /* 0x1d4 */
    s32 f1d8;             /* 0x1d8 */
    char pad1dc[0x10];
    struct S *f1ec;       /* 0x1ec */
    struct S *f1f0;       /* 0x1f0 */
    struct S *f1f4;       /* 0x1f4 */
    struct S *f1f8;       /* 0x1f8 */
    char pad1fc[4];
    s32 f200;             /* 0x200 */
    char pad204[4];
    struct S *f208;       /* 0x208 */
    struct S *f20c;       /* 0x20c */
    s32 f210;             /* 0x210 */
    s32 f214;             /* 0x214 */
    char pad218[8];
    s32 f220;             /* 0x220 */
    s32 f224;             /* 0x224 */
    s32 f228;             /* 0x228 */
    s32 f22c;             /* 0x22c */
    char pad230[4];
    s32 f234;             /* 0x234 */
    s32 f238;             /* 0x238 */
    char pad23c[4];
    s32 f240;             /* 0x240 */
    s32 f244;             /* 0x244 */
    char pad248[0x60];
    s32 f2a8;             /* 0x2a8 */
    s32 f2ac;             /* 0x2ac */
    s32 f2b0;             /* 0x2b0 */
    char pad2b4[0x6c];
    s32 f320;             /* 0x320 */
} S;

extern s32 g_98c0(S *s, s32 x);
extern void g_9900(S *s, s32 x, S *o);
extern void g_165f0(S *s, void *p);
extern void g_4be20(void *a, const char *s);
extern s32 g_8512c;
extern s32 g_7512c[];

void t_29ad0(S *s)
{
    s32 r4, r5, r6, r7;
    S *p;
    s32 ec;

    if (s->f224 == 4 && s->f2ac == 1) {
        s->f1d8 += -2;
        s->fb4 = 1;
    }
    if (s->f2ac == 0) {
        s->f2b0++;
        if (s->f2b0 > 300) {
            s->f2ac = 1;
            s->f2b0 = 0;
        }
    }
    if (g_98c0(s, 9) == 1) s->f1cc += 2;
    if (g_98c0(s, 8) == 1) s->f1d0 += 2;

    if (s->f200 == 1) {
        p = s->f1ec;
        if (p->f20 == 0 && s->f2ac == 1) {
            s->f20c = p;
            if (s->f220 == 0) {
                u32 a = (u32)(s->fa4 - 1);
                if (a <= 1) {
                    u32 b = (u32)(p->fa4 - 1);
                    if (b <= 1) {
                        if (s->f9c != p->f9c && s->f2ac == 1) {
                            if (s->f2a8 == 0) {
                                switch (((g_8512c <= 0x3fff) ? g_7512c[g_8512c++] : (g_8512c = 0, g_7512c[0])) % 4) {
                                case 0: g_4be20(s->f14, (const char *)0x29a8d); break;
                                case 1: g_4be20(s->f14, (const char *)0x29a91); break;
                                case 2: g_4be20(s->f14, (const char *)0x29a98); break;
                                case 3: g_4be20(s->f14, (const char *)0x29aa1); break;
                                }
                                s->f2a8 = 1;
                            }
                            switch (s->f20c->f320) {
                            case 0:
                                s->f224 = 0;
                                if (s->f2ac == 1) {
                                    g_9900(s, 4, s->f20c);
                                    g_4be20(s->f14, (const char *)0x29aac);
                                }
                                break;
                            case 1:
                                s->f224 = 1;
                                if (s->f2ac == 1) {
                                    g_9900(s, 5, s->f20c);
                                    g_4be20(s->f14, (const char *)0x29ab3);
                                }
                                break;
                            case 2:
                                s->f224 = 2;
                                if (s->f2ac == 1) {
                                    g_9900(s, 7, s->f20c);
                                    g_4be20(s->f14, (const char *)0x29abc);
                                }
                                break;
                            case 3:
                                s->f224 = 3;
                                if (s->f2ac == 1) {
                                    g_9900(s, 6, s->f20c);
                                    g_4be20(s->f14, (const char *)0x29ac5);
                                }
                                break;
                            default:
                                goto after_interact;
                            }
                            s->f2ac = 0;
                        }
                    }
                }
            }
        }
    }
after_interact:
    r4 = g_98c0(s, 4);
    r5 = g_98c0(s, 5);
    r6 = g_98c0(s, 6);
    r7 = g_98c0(s, 7);

    if (s->f210 == 0 || (s->f210 == 1 && (((S*)s->f208)->f20 == s->f1c8 || ((S*)s->f208)->f20 == 0))) {
        if (r4 == 1) {
            if (s->f238 > 1) { s->f228 = 4; s->f240 = 0; s->f244 = 0; }
            s->f238++;
            g_165f0(s, ((void**)s->f5c)[9]);
        }
        if (r5 == 1) {
            if (s->f238 > 1) { s->f228 = 4; s->f240 = 0; s->f244 = 0; }
            s->f238++;
            g_165f0(s, ((void**)s->f5c)[10]);
        }
        if (r7 == 1) {
            if (s->f238 > 1) { s->f228 = 4; s->f240 = 0; s->f244 = 0; }
            s->f238++;
            g_165f0(s, ((void**)s->f5c)[11]);
        }
        if (r6 == 1) {
            if (s->f238 > 1) { s->f228 = 4; s->f240 = 0; s->f244 = 0; }
            s->f238++;
            g_165f0(s, ((void**)s->f5c)[12]);
        }
    }

    if (s->f200 == 1) {
        S *p2 = s->f1ec;
        s32 f20 = p2->f20;
        if (f20 != s->f1c4 && f20 != 0) {
            s->f1f0 = p2;
            if (p2->fb4 != 1 && s->f220 == 0 && p2->f1ec == s) {
                s32 f228 = p2->f228;
                if (f228 != 4 && p2->f234 > s->f234 + 30 && s->f224 != f228) {
                    s->f224 = f228;
                    s->f228 = f228;
                    if (s->f1c0 == 0) s->f234 = s->f1f0->f234;
                    s->f1c0 = 1;
                    s->f238 = 0;
                    switch (s->f228) {
                    case 0: g_9900(s, 4, s->f1f0); break;
                    case 1: g_9900(s, 5, s->f1f0); break;
                    case 3: g_9900(s, 6, s->f1f0); break;
                    case 2: g_9900(s, 7, s->f1f0); break;
                    default: break;
                    }
                }
            }
        }
    }

    if (s->f210 == 1) {
        S *edx = s->f208;
        s32 ea = edx->f20;
        if (ea == s->f1c8 && ea != 0) {
            if (edx->fb4 == 6) {
                s->f1f4 = edx;
                ec = edx->f228;
                if (ec != 4 && s->f1f8 != edx && edx->f234 > s->f234 + 30 && s->f224 != ec) {
                    s->f224 = ec;
                    s->f228 = ec;
                    if (s->f1c0 == 0) s->f234 = s->f1f4->f234;
                    s->f1c0 = 1;
                    s->f238 = 0;
                    s->f1f8 = s->f1f4;
                    switch (s->f228) {
                    case 0: g_9900(s, 4, s->f1f4); break;
                    case 1: g_9900(s, 5, s->f1f4); break;
                    case 3: g_9900(s, 6, s->f1f4); break;
                    case 2: g_9900(s, 7, s->f1f4); break;
                    default: break;
                    }
                }
            }
        }
    }

    if (s->f214 != 1) return;

    {
        s32 base;
        switch (s->f224) {
        case 0: base = 2; break;
        case 1: base = 3; break;
        case 2: base = 1; break;
        case 3: base = 0; break;
        default: return;
        }
        {
            u8 vbyte = s->f18[base];
            if ((u32)(vbyte - 1) > 8) return;
            switch (vbyte) {
            case 7:
                if ((u32)(s->fa4 - 1) <= 1) {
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
                if ((u32)(s->fa4 - 1) <= 1) {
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
                if (s->fa4 == 4) return;
                s->f1cc -= 2;
                s->f1d0 += 2;
                s->f1d8 -= 2;
                break;
            case 9:
                s->f1d4 += 2;
                s->f1d8 -= 2;
                if ((u32)(s->fa4 - 1) > 1) {
                    s->f1cc -= 2;
                }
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
            case 4:
            case 5:
            default:
                return;
            }
        }
    }
}


