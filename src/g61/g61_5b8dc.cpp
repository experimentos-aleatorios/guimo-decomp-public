/* Row 0x5b8dc..0x5cadf (4,612 B) -- Part 1 of slice 0x5b8dc..0x5d020 (original TU #1).
 * Exact byte-for-byte match (4,612/4,612 B, differing: 0, 0 B tail) under default g61 C++ flags
 * (-x c++ -O3 -Wall -fomit-frame-pointer -m486 -malign-functions=4 -malign-loops=2 -malign-jumps=4).
 * Zero EXTRA_FLAGS, zero __asm__, lawcheck --strict-code CLEAN.
 */
extern "C" {

extern int g_8512c;
extern int g_7512c[];
extern const double g_73dec[];
extern unsigned char g_85135;
extern const char g_74d2c[];

extern int g_2490(void *, const char *, void *);
extern int g_1ac0(void *, const char *, void *);
extern void g_4ad0(void *, const char *);
extern int g_1f60(void *, const char *, void *, int, int);
extern int g_5de50(void *);
extern int g_5db00(void *, int, const char *);
extern int g_2870(void *, const char *);
extern void *g_667b0(int);
extern void g_6679c(void *);
extern void g_5d950(void *, const char *);
extern void g_65438(void);
extern unsigned int g_65448(void);
extern void g_5d990(void *);
extern void g_5d9e0(void *, int);
extern void g_5dbc0(void *, int);
extern void g_4220(void *);
extern void g_3890(void *, int);
extern void g_41d0(void *);
extern void g_3a10(void *, void *);
extern void g_4770(void *);
extern void g_37f0(void *, void *, int);
extern void g_4630(void *, int);
extern void g_4550(void *, int);
extern void g_42a0(void *, void *, int, int, int, int);
extern void g_5dab0(void *);
extern void g_5d9b0(void *);
extern void g_3b10(void *);
extern void g_5dc70(void *, int, int, int);
extern void g_65e80(int, int *, int *, int *, int *, int *, int *);
extern void g_5de40(void *);
extern void g_5ddd0(void *, int);
extern void g_4b40(void *);

extern void g_9234(void *);
extern void g_65368(void);
extern void g_3930(void *);
extern void g_68590(void);
extern void g_6939c(const char *);
extern void g_693c4(int) __attribute__((noreturn));

extern void g_3d60(void *, int, int, int, int, int);
extern int g_67bfc(char *, const char *, ...);
extern int g_2e30(void *, const char *, void *, int, int, int);
extern int g_1570(void *, const char *, const char *);

#define RND(d)   ((g_8512c <= 0x3fff) ? (g_7512c[g_8512c++] % (d)) : (g_8512c = 0, g_7512c[0] % (d)))
#define GLYPH(c) (*(void **)(p + 0x5808 + (c) * 4))
#define GW(c)    (*(unsigned short *)GLYPH(c))

void t_5b8dc(char *p)
{
    char pal1[0x300];
    char pal2[0x300];
    int x[4];
    int y[4];
    int amp[4];
    int dy[4];
    int ang[4];
    int dang[4];
    int c[4];
    int dc[4];
    void *spr0;
    void *spr1;
    int h1, h2, h3, h4, h5, h6;
    int first;
    int start;
    int ybase;
    int height;
    char *final_txt;
    char *credits_txt;
    int frames;
    int wait_frames;
    int sfx;
    int sz;
    int remain;
    int end, w, xpos, next;
    int i, j;
    int c0c = 0xc;
    int cb7 = 0xb7;
    int c4b = 0x4b;

    g_2490(p + 0x624, (const char *)0x5b83d, &spr0);
    g_2490(p + 0x624, (const char *)0x5b849, &spr1);
    g_2490(p + 0x624, (const char *)0x5b855, p + 0x5c80);
    g_1ac0(p + 0x624, (const char *)0x5b861, p + 0x5c84);
    g_4ad0(p + 4, (const char *)0x5b86d);
    g_1f60(p + 0x624, (const char *)0x5b875, p + 0x5cc4, 0, -1);
    g_1f60(p + 0x624, (const char *)0x5b881, pal1, 0, -1);
    g_1f60(p + 0x624, (const char *)0x5b88d, pal2, 0, -1);
    g_1ac0(p + 0x624, (const char *)0x5b899, p + 0x5808);

    sfx = g_5de50(p + 0x4e8c);
    if (sfx != -1) {
        if (g_5db00(p + 0x4e8c, sfx, (const char *)0x5b8a6) != 1)
            sfx = -1;
    }

    sz = g_2870(p + 0x624, (const char *)0x5b8b0);
    final_txt = (char *)g_667b0(sz);
    g_1f60(p + 0x624, (const char *)0x5b8b0, final_txt, 0, sz);

    sz = g_2870(p + 0x624, (const char *)0x5b8ba);
    credits_txt = (char *)g_667b0(sz);
    g_1f60(p + 0x624, (const char *)0x5b8ba, credits_txt, 0, sz);

    g_5d950(p + 0x4e8c, (const char *)0x5b8c6);
    g_65438();
    g_5d990(p + 0x4e8c);
    g_5d9e0(p + 0x4e8c, 100);
    g_5dbc0(p + 0x4e8c, 100);

    g_4220(p + 4);
    g_3890(p + 4, 0);
    g_41d0(p + 4);
    g_3a10(p + 4, pal1);
    g_4770(p + 4);
    g_37f0(p + 4, spr0, 0);
    g_41d0(p + 4);
    g_4630(p + 4, 1);

    frames = 0;
    do {
        g_41d0(p + 4);
        frames++;
    } while (g_65448() <= 0x3a98);

    g_4550(p + 4, 1);
    g_3890(p + 4, 0);
    g_41d0(p + 4);
    g_3a10(p + 4, pal2);
    g_4770(p + 4);

    wait_frames = 1;
    first = 1;
    height = 0xc8;
    do {
        g_3890(p + 4, 0);
        g_42a0(p + 4, spr1, 0x54, 4, 0, 0);
        ybase = height;
        next = 0;
        if (final_txt[0] != '_') {
            do {
                end = next;
                start = end;
                w = 0;
                while (final_txt[end] != '\n' && final_txt[end] != '\r' && final_txt[end] != 0) {
                    w += GW(final_txt[end]) + 1;
                    end++;
                }
                xpos = (0x140 - w) / 2;
                for (i = start; i < end; i++) {
                    g_42a0(p + 4, GLYPH(final_txt[i]), xpos, ybase, 0, 0);
                    xpos += GW(final_txt[i]) + 1;
                }
                if (start != end)
                    ybase += 0x1e;
                next = end + 1;
            } while (final_txt[next] != '_');
        }
        height--;
        remain = height - ybase;
        for (i = 0; i < wait_frames; i++)
            g_41d0(p + 4);
        if (first == 1) {
            int total = (frames * 70) / 15;
            wait_frames = total / ybase;
            if (wait_frames <= 0)
                wait_frames = 1;
            g_4630(p + 4, 1);
            first = 0;
        }
    } while (height > remain);

    while (g_65448() <= 0x19258)
        ;

    g_4550(p + 4, 1);
    g_5dab0(p + 0x4e8c);
    g_5d9b0(p + 0x4e8c);
    g_5d950(p + 0x4e8c, (const char *)0x5b8d0);

    for (i = 0; i <= 3; i++) {
        int cnt;
        ang[i] = 0;
        dang[i] = RND(10) + 1;
        amp[i] = RND(c0c << 7);
        dy[i] = RND(0x60) + 0x40;
        x[i] = cb7 << 7;
        y[i] = c4b << 7;
        c[i] = 0;
        dc[i] = RND(12) + 0x18;
        cnt = dc[i] >> 7;
        if (cnt != 0) {
            int dv = 16 / cnt;
            cnt = RND(dv);
        }
        for (j = 0; j < cnt; j++) {
            c[i] += dc[i];
            if (c[i] > 0x7ff) {
                ang[i] = 0;
                dang[i] = RND(10) + 1;
                amp[i] = RND(c0c << 7);
                dy[i] = RND(0x60) + 0x40;
                x[i] = cb7 << 7;
                y[i] = c4b << 7;
                c[i] = 0;
                dc[i] = RND(12) + 0x18;
                break;
            } else {
                ang[i] += dang[i];
                if (ang[i] > 0x167)
                    ang[i] -= 0x168;
                x[i] = (int)(g_73dec[ang[i]] * amp[i]) + (cb7 << 7);
                y[i] -= dy[i];
            }
        }
    }

    g_65438();
    g_5d990(p + 0x4e8c);
    g_5d9e0(p + 0x4e8c, 100);
    g_5dbc0(p + 0x4e8c, 100);
    g_3890(p + 4, 0);
    g_41d0(p + 4);
    g_3a10(p + 4, p + 0x5cc4);
    g_4770(p + 4);

    wait_frames = 1;
    first = 1;
    height = 0xc8;
    do {
        g_3890(p + 4, 0);
        g_42a0(p + 4, *(void **)(p + 0x5c80), 0x53, 5, 0, 0);
        for (i = 0; i <= 3; i++) {
            g_42a0(p + 4, *(void **)(p + 0x5c84 + (c[i] >> 7) * 4),
                   x[i] >> 7, y[i] >> 7, 0, 1);
            c[i] += dc[i];
            if (c[i] > 0x7ff) {
                ang[i] = 0;
                dang[i] = RND(10) + 1;
                amp[i] = RND(c0c << 7);
                dy[i] = RND(0x60) + 0x40;
                x[i] = cb7 << 7;
                y[i] = c4b << 7;
                c[i] = 0;
                dc[i] = RND(12) + 0x18;
            } else {
                ang[i] += dang[i];
                if (ang[i] > 0x167)
                    ang[i] -= 0x168;
                x[i] = (cb7 << 7) + (int)(g_73dec[ang[i]] * amp[i]);
                y[i] -= dy[i];
            }
        }
        ybase = height;
        next = 0;
        if (credits_txt[0] != '_') {
            do {
                end = next;
                start = end;
                w = 0;
                while (credits_txt[end] != '\n' && credits_txt[end] != '\r' && credits_txt[end] != 0) {
                    w += GW(credits_txt[end]) + 1;
                    end++;
                }
                xpos = (0x140 - w) / 2;
                for (i = start; i < end; i++) {
                    g_42a0(p + 4, GLYPH(credits_txt[i]), xpos, ybase, 0, 0);
                    xpos += GW(credits_txt[i]) + 1;
                }
                if (start != end)
                    ybase += 0x1e;
                next = end + 1;
            } while (credits_txt[next] != '_');
        }
        height--;
        remain = height - ybase;
        for (i = 0; i < wait_frames; i++)
            g_41d0(p + 4);
        if (first == 1) {
            wait_frames = (frames * 8) / ybase;
            if (wait_frames <= 0)
                wait_frames = 1;
            g_4630(p + 4, 1);
            first = 0;
        }
    } while (height > remain);

    g_3b10(p + 4);
    g_5dc70(p + 0x4e8c, sfx, 0, 100);

    while (g_65448() <= 0x3d090) {
        if (*(int *)(p + 0x4e6c) == 1)
            g_65e80(1, &h1, &h2, &h3, &h4, &h5, &h6);
        if (g_85135 == 1)
            break;
    }

    g_4550(p + 4, 1);
    g_5dab0(p + 0x4e8c);
    g_5d9b0(p + 0x4e8c);
    g_3890(p + 4, 0);
    g_41d0(p + 4);
    g_4220(p + 4);

    if (*(void **)(p + 0x5c80)) {
        g_6679c(*(void **)(p + 0x5c80));
        *(void **)(p + 0x5c80) = 0;
    }
    for (i = 0; i <= 0xf; i++) {
        if (((void **)(p + 0x5c84))[i]) {
            g_6679c(((void **)(p + 0x5c84))[i]);
            ((void **)(p + 0x5c84))[i] = 0;
        }
    }
    for (i = 0; i <= 0xff; i++) {
        if (((void **)(p + 0x5808))[i]) {
            g_6679c(((void **)(p + 0x5808))[i]);
            ((void **)(p + 0x5808))[i] = 0;
        }
    }

    g_5de40(p + 0x4e8c);
    if (sfx != -1)
        g_5ddd0(p + 0x4e8c, sfx);
    g_4b40(p + 4);
    g_6679c(spr0);
    g_6679c(spr1);
    g_6679c(final_txt);
}

void f_5c8fc(char *p)
{
    g_9234(p + 0x4e6c);
    g_65368();
    g_3930(p + 4);
    g_68590();
    g_6939c("Out of memory! Please, read your user's manual...\n");
    g_693c4(1);
}

void *f_5c93c(char *s, void *a1, void *a2, void *a3)
{
    *(short *)(s + 0x14) = 10;
    *(short *)(s + 0x16) = 6;
    *(int *)(s + 0x08) = 8;
    *(int *)(s + 0x0c) = 6;
    *(int *)(s + 0x10) = 2;
    *(int *)(s + 0x18) = 0;
    *(int *)(s + 0x194) = 0;
    *(void **)(s + 0x1a0) = a1;
    *(void **)(s + 0x19c) = a2;
    *(void **)(s + 0x198) = a3;
    return s;
}

void f_5c99c(void)
{
}

void f_5c9ac(char *s, int x, int y, int w, int h, int col)
{
    if (*(int *)(s + 0x18) <= 10)
        col = 0;
    else if (*(int *)(s + 0x18) == 20)
        *(int *)(s + 0x18) = 0;
    (*(int *)(s + 0x18))++;
    g_3d60(*(void **)(s + 0x19c),
           x << 4, y << 4,
           ((x + w) << 4) - 1, ((y + h) << 4) - 1,
           col);
}

void f_5ca1c(void)
{
}

int f_5ca2c(char *s, const char *name)
{
    char buf[0x30];
    char *m;

    g_67bfc(buf, "%s.MAT", name);
    m = *(char **)(s + 0x19c);
    if (g_2e30(*(void **)(s + 0x1a0), buf, *(void **)(m + 0x3eb0), 0, 0,
               (*(unsigned short *)(m + 0x628) * *(unsigned short *)(m + 0x62a)) * 4) != 1)
        return 5;
    if (g_1570(*(void **)(s + 0x1a0), g_74d2c, buf) != 1)
        return 5;
    return 1;
}

void f_5cadc(void)
{
}

}
