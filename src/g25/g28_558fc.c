/* Row 0x558fc (G28_18AC.O, carrier src/g25/g28.c, 8048 B exact slice).
 * Exact byte-for-byte match (differing: 0, RESULT: PASS) in genuine readable C
 * under the pinned DJGPP 2.01 / GCC 2.7.2.1 (cc1) g25/g28 chain.
 * lawcheck.py --strict-code: CLEAN (0 volatile, 0 asm, 0 register pins, 0 _g_0).
 *
 * Level-select / save / load / stage-launch loop: loads SELECT1..5, LOAD, SAVE,
 * and ARROWS palettes and sprites, loads select/activate WAVs and BREAK.MOD,
 * runs horizontal/vertical slide transitions with stereo pan updates, handles
 * keyboard/joystick navigation, save/load of GUIMO.SET, stage unlock checks,
 * level object construction/execution, post-stage bonus/high-score screens,
 * and teardown.
 */
#include <string.h>

extern unsigned char g_85135;
extern unsigned char g_85150;
extern unsigned char g_8516d;
extern unsigned char g_8517c;
extern unsigned char g_8517f;
extern unsigned char g_85180;
extern unsigned char g_85181;
extern unsigned char g_85184;
extern unsigned char g_851fc;
extern unsigned char g_851ff;
extern unsigned char g_85201;
extern unsigned char g_85204;

extern int   g_1f60(void *, const char *, void *, int, int);
extern int   g_2490(void *, const char *, void *);
extern int   g_2e30(void *, const char *, void *, int, int, int);
extern void  g_37f0(void *, void *, int);
extern void  g_3890(void *, int);
extern void  g_3a10(void *, void *);
extern void  g_41d0(void *);
extern void  g_4220(void *);
extern void  g_42a0(void *, void *, int, int, int, int);
extern void  g_4550(void *, int);
extern void  g_4630(void *, int);
extern void  g_4770(void *);
extern void  g_9734(void *);
extern void *g_420e0(void *, void *, void *, void *, void *, void *, int);
extern int   g_46b10(void *, void *, void *);
extern void  g_4b040(void *, int);
extern int   g_51fcc(void *, int, int);
extern int   g_534ac(void *);
extern void  g_537ec(void *);
extern void  g_57c4c(void *);
extern int   g_5997c(void *);
extern void  g_5b8dc(void *);
extern int   g_5d950(void *, const char *);
extern void  g_5d990(void *);
extern void  g_5d9b0(void *);
extern void  g_5d9e0(void *, int);
extern void  g_5da90(void *);
extern void  g_5dab0(void *);
extern int   g_5db00(void *, int, const char *);
extern void  g_5dbc0(void *, int);
extern void  g_5dbd0(void *, int, int, int);
extern void  g_5dc70(void *, int, int, int);
extern void  g_5de00(void *);
extern void  g_5de40(void *);
extern int   g_65e80(int, int *, int *, int *, int *, int *, int *);
extern void  g_6679c(void *);
extern void *g_667c0(int);
extern int   g_67bfc(char *, const char *, ...);
extern char *g_6810c(char *, const char *);

#define I(o)   (*(int *)(p + (o)))
#define A(o)   ((char *)(p + (o)))

#define POLL_JOY(field, key) \
    ({ \
        int _v; \
        if (I(0x4e6c) == 1) { \
            g_65e80(1, &h1, &h2, &h3, &h4, &h5, &h6); \
            _v = ((field) == 1) ? 1 : (key); \
        } else \
            _v = (key); \
        _v; \
    })

#define NOT_POLL_JOY(field, key) \
    (!((I(0x4e6c) == 1 && (g_65e80(1, &h1, &h2, &h3, &h4, &h5, &h6), (field) == 1)) || (key) != 0))

#define POLL_KEY(key) \
    ({ if (I(0x4e6c) == 1) g_65e80(1, &h1, &h2, &h3, &h4, &h5, &h6); (key); })

int t_558fc(char *p)
{
    unsigned char pal_sel[5][0x300];
    unsigned char pal_load[0x300];
    unsigned char pal_save[0x300];
    unsigned char pal_arrows[0x300];
    void *spr_sel[5];
    char fname[0x30];
    int cleared[5];
    int spr_w, spr_h;
    int sel = 1;
    int music_on = 0;
    int cleared_cnt = 0;
    int played = 0;
    const char *sfx[2] = { (const char *)0x55877, (const char *)0x5587e };
    void *spr_load, *spr_save, *spr_arrows;
    int h1, h2, h3, h4, h5, h6;
    int dir;
    int cx = 0xa0;
    int i, x, y, dx;
    unsigned char flag;

    for (i = 4; i >= 0; i--)
        cleared[i] = 0;

    g_5da90(A(0x4e8c));
    g_4550(A(4), 1);
    g_4220(A(4));
    g_4770(A(4));
    g_5da90(A(0x4e8c));
    g_3890(A(4), 0);
    g_41d0(A(4));
    g_537ec(p);
    I(0x7b68) = 0;

top:
    if (cleared_cnt == 5)
        goto quit;
        for (i = 0; i <= 4; i++) {
            g_67bfc(fname, (const char *)0x55887, (const char *)0x53437, i + 1);
            if (g_1f60(A(0x624), fname, pal_sel[i], 0, -1) != 1)
                return 3;
            g_67bfc(fname, (const char *)0x55896, (const char *)0x53437, i + 1);
            if (g_2490(A(0x624), fname, &spr_sel[i]) != 1)
                return 3;
        }

        g_5de40(A(0x4e8c));
        for (i = 0; i <= 1; i++) {
            memcpy(fname, (void *)0x53437, 6);
            g_6810c(fname, sfx[i]);
            g_6810c(fname, (const char *)0x5343d);
            if (g_5db00(A(0x4e8c), i, fname) != 1)
                return 3;
        }

        g_67bfc(fname, (const char *)0x558a5, (const char *)0x53437);
        if (g_1f60(A(0x624), fname, pal_load, 0, -1) != 1)
            return 3;
        g_67bfc(fname, (const char *)0x558b0, (const char *)0x53437);
        if (g_2490(A(0x624), fname, &spr_load) != 1)
            return 3;
        g_67bfc(fname, (const char *)0x558bb, (const char *)0x53437);
        if (g_1f60(A(0x624), fname, pal_save, 0, -1) != 1)
            return 3;
        g_67bfc(fname, (const char *)0x558c6, (const char *)0x53437);
        if (g_2490(A(0x624), fname, &spr_save) != 1)
            return 3;
        g_67bfc(fname, (const char *)0x558d1, (const char *)0x53437);
        if (g_1f60(A(0x624), fname, pal_arrows, 0, -1) != 1)
            return 3;
        g_67bfc(fname, (const char *)0x558de, (const char *)0x53437);
        if (g_2490(A(0x624), fname, &spr_arrows) != 1)
            return 3;

        if (!music_on) {
            if (g_5d950(A(0x4e8c), (const char *)0x558eb) != 1)
                return 3;
            g_5d990(A(0x4e8c));
            g_5d9e0(A(0x4e8c), I(0x7ad0));
            g_5dbc0(A(0x4e8c), I(0x7ad4));
            if (I(0x7ad0) == 0)
                g_5dab0(A(0x4e8c));
        } else {
            music_on = 0;
        }

        while (cleared[sel] == 1) {
            sel++;
            if (sel > 4)
                sel = 0;
        }

        g_3a10(A(4), pal_arrows);
        g_5dc70(A(0x4e8c), 0, 0, 0x64);
        spr_w = *(unsigned short *)spr_arrows;
        spr_h = *(unsigned short *)((char *)spr_arrows + 2);
        y = (0xc8 - spr_h) / 2;
        x = 0x140;
        while (x > (0x140 - spr_w) / 2) {
            dx = (x - (0x140 - spr_w) / 2) / 14;
            if (dx <= 0)
                dx = 1;
            x -= dx;
            g_3890(A(4), 0);
            g_42a0(A(4), spr_arrows, x, y, 0, 0);
            g_41d0(A(4));
            g_5dbd0(A(0x4e8c), 0, (x - cx) * 100 / cx, 0x64);
        }

        dir = g_51fcc(p, 1, 1);
        if (dir != 3) {
            while (x > -spr_w) {
                dx = ((0x140 - spr_w) / 2 - x) / 14;
                if (dx <= 0)
                    dx = 1;
                x -= dx;
                g_3890(A(4), 0);
                g_42a0(A(4), spr_arrows, x, y, 0, 0);
                g_41d0(A(4));
                g_5dbd0(A(0x4e8c), 0, (x - cx) * 100 / cx, 0x64);
            }
        } else {
            while (x <= 0x13f) {
                dx = (x - (0x140 - spr_w) / 2) / 14;
                if (dx <= 0)
                    dx = 1;
                x += dx;
                g_3890(A(4), 0);
                g_42a0(A(4), spr_arrows, x, y, 0, 0);
                g_41d0(A(4));
                g_5dbd0(A(0x4e8c), 0, (x - cx) * 100 / cx, 0x64);
            }
        }

        g_5dc70(A(0x4e8c), 0, 0, 0x64);
        g_3a10(A(4), pal_sel[sel]);
        spr_w = *(unsigned short *)spr_sel[sel];
        spr_h = *(unsigned short *)((char *)spr_sel[sel] + 2);
        y = (0xc8 - spr_h) / 2;
        if (dir != 3) {
            x = 0x140;
            while (x > (0x140 - spr_w) / 2) {
                dx = (x - (0x140 - spr_w) / 2) / 14;
                if (dx <= 0)
                    dx = 1;
                x -= dx;
                g_3890(A(4), 0);
                g_42a0(A(4), spr_sel[sel], x, y, 0, 0);
                g_41d0(A(4));
                g_5dbd0(A(0x4e8c), 0, (x - cx) * 100 / cx, 0x64);
            }
        } else {
            x = -spr_w;
            while (x < (0x140 - spr_w) / 2) {
                dx = ((0x140 - spr_w) / 2 - x) / 14;
                if (dx <= 0)
                    dx = 1;
                x += dx;
                g_3890(A(4), 0);
                g_42a0(A(4), spr_sel[sel], x, y, 0, 0);
                g_41d0(A(4));
                g_5dbd0(A(0x4e8c), 0, (x - cx) * 100 / cx, 0x64);
            }
        }

        for (;;) {
            g_42a0(A(4), spr_sel[sel], x, y, 0, 0);
            g_41d0(A(4));
            g_9734(A(0x4e6c));

            flag = 0;
            if (POLL_JOY(h3, g_851ff) == 1 || POLL_KEY(g_8517f) == 1)
                flag = 1;
            if (flag && cleared_cnt != 4) {
                g_5dc70(A(0x4e8c), 0, 0, 0x64);
                while (x <= 0x13f) {
                    dx = (x - (0x140 - spr_w) / 2) / 14;
                    if (dx <= 0)
                        dx = 1;
                    x += dx;
                    g_3890(A(4), 0);
                    g_42a0(A(4), spr_sel[sel], x, y, 0, 0);
                    g_41d0(A(4));
                    g_5dbd0(A(0x4e8c), 0, (x - cx) * 100 / cx, 0x64);
                }
                do {
                    sel--;
                    if (sel < 0)
                        sel = 4;
                } while (cleared[sel] == 1);
                g_3a10(A(4), pal_sel[sel]);
                spr_w = *(unsigned short *)spr_sel[sel];
                spr_h = *(unsigned short *)((char *)spr_sel[sel] + 2);
                y = (0xc8 - spr_h) / 2;
                x = -spr_w;
                while (x < (0x140 - spr_w) / 2) {
                    dx = ((0x140 - spr_w) / 2 - x) / 14;
                    if (dx <= 0)
                        dx = 1;
                    x += dx;
                    g_3890(A(4), 0);
                    g_42a0(A(4), spr_sel[sel], x, y, 0, 0);
                    g_41d0(A(4));
                    g_5dbd0(A(0x4e8c), 0, (x - cx) * 100 / cx, 0x64);
                }
            }

            flag = 0;
            if (POLL_JOY(h4, g_85201) == 1 || POLL_KEY(g_85181) == 1)
                flag = 1;
            if (flag && cleared_cnt != 4) {
                g_5dc70(A(0x4e8c), 0, 0, 0x64);
                while (x > -spr_w) {
                    dx = ((0x140 - spr_w) / 2 - x) / 14;
                    if (dx <= 0)
                        dx = 1;
                    x -= dx;
                    g_3890(A(4), 0);
                    g_42a0(A(4), spr_sel[sel], x, y, 0, 0);
                    g_41d0(A(4));
                    g_5dbd0(A(0x4e8c), 0, (x - cx) * 100 / cx, 0x64);
                }
                do {
                    sel++;
                    if (sel > 4)
                        sel = 0;
                } while (cleared[sel] == 1);
                g_3a10(A(4), pal_sel[sel]);
                spr_w = *(unsigned short *)spr_sel[sel];
                spr_h = *(unsigned short *)((char *)spr_sel[sel] + 2);
                y = (0xc8 - spr_h) / 2;
                x = 0x140;
                while (x > (0x140 - spr_w) / 2) {
                    dx = (x - (0x140 - spr_w) / 2) / 14;
                    if (dx <= 0)
                        dx = 1;
                    x -= dx;
                    g_3890(A(4), 0);
                    g_42a0(A(4), spr_sel[sel], x, y, 0, 0);
                    g_41d0(A(4));
                    g_5dbd0(A(0x4e8c), 0, (x - cx) * 100 / cx, 0x64);
                }
            }

            flag = 0;
            if (POLL_JOY(h1, g_851fc) == 1 || POLL_KEY(g_8517c) == 1)
                flag = 1;
            if (flag) {
                g_5dc70(A(0x4e8c), 0, 0, 0x64);
                while (y <= 0xc7) {
                    dx = (y - (0xc8 - spr_h) / 2) / 14;
                    if (dx <= 0)
                        dx = 1;
                    y += dx;
                    g_3890(A(4), 0);
                    g_42a0(A(4), spr_sel[sel], x, y, 0, 0);
                    g_41d0(A(4));
                }
                g_3a10(A(4), pal_save);
                spr_w = *(unsigned short *)spr_save;
                spr_h = *(unsigned short *)((char *)spr_save + 2);
                x = (0x140 - spr_w) / 2;
                y = -spr_h;
                while (y < (0xc8 - spr_h) / 2) {
                    dx = ((0xc8 - spr_h) / 2 - y) / 14;
                    if (dx <= 0)
                        dx = 1;
                    y += dx;
                    g_3890(A(4), 0);
                    g_42a0(A(4), spr_save, x, y, 0, 0);
                    g_41d0(A(4));
                }
                g_9734(A(0x4e6c));
                do {
                    g_42a0(A(4), spr_save, x, y, 0, 0);
                    g_41d0(A(4));
                    flag = 0;
                    if (POLL_JOY(h5, g_8516d) == 1 || POLL_KEY(g_85150) == 1)
                        flag = 1;
                    if (flag) {
                        g_5dc70(A(0x4e8c), 1, 0, 0x64);
                        while (POLL_JOY(h5, g_8516d) == 1)
                            ;
                        while (POLL_KEY(g_85150) == 1)
                            ;
                        I(0x7b5c) = sel;
                        I(0x7b44) = I(0x7b68);
                        for (i = 0; i <= 4; i++)
                            I(0x7b48 + i * 4) = cleared[i];
                        g_2e30(A(0x624), (const char *)0x530fb, A(0x7ac8), 0, 0, 0x98);
                        break;
                    }
                    {
                        unsigned char cont = 0;
                        if (NOT_POLL_JOY(h2, g_85204) && POLL_KEY(g_85180) == 0 && POLL_KEY(g_85184) == 0)
                            cont = 1;
                        if (!cont)
                            break;
                    }
                } while (1);

                g_5dc70(A(0x4e8c), 0, 0, 0x64);
                while (y > -spr_h) {
                    dx = ((0xc8 - spr_h) / 2 - y) / 14;
                    if (dx <= 0)
                        dx = 1;
                    y -= dx;
                    g_3890(A(4), 0);
                    g_42a0(A(4), spr_save, x, y, 0, 0);
                    g_41d0(A(4));
                }
                g_3a10(A(4), pal_sel[sel]);
                spr_w = *(unsigned short *)spr_sel[sel];
                spr_h = *(unsigned short *)((char *)spr_sel[sel] + 2);
                x = (0x140 - spr_w) / 2;
                y = 0xc8;
                while (y > (0xc8 - spr_h) / 2) {
                    dx = (y - (0xc8 - spr_h) / 2) / 14;
                    if (dx <= 0)
                        dx = 1;
                    y -= dx;
                    g_3890(A(4), 0);
                    g_42a0(A(4), spr_sel[sel], x, y, 0, 0);
                    g_41d0(A(4));
                }
            }

            flag = 0;
            if (POLL_JOY(h2, g_85204) == 1 || POLL_KEY(g_85180) == 1 || POLL_KEY(g_85184) == 1)
                flag = 1;
            if (flag) {
                g_5dc70(A(0x4e8c), 0, 0, 0x64);
                while (y > -spr_h) {
                    dx = ((0xc8 - spr_h) / 2 - y) / 14;
                    if (dx <= 0)
                        dx = 1;
                    y -= dx;
                    g_3890(A(4), 0);
                    g_42a0(A(4), spr_sel[sel], x, y, 0, 0);
                    g_41d0(A(4));
                }
                g_3a10(A(4), pal_load);
                spr_w = *(unsigned short *)spr_load;
                spr_h = *(unsigned short *)((char *)spr_load + 2);
                x = (0x140 - spr_w) / 2;
                y = 0xc8;
                while (y > (0xc8 - spr_h) / 2) {
                    dx = (y - (0xc8 - spr_h) / 2) / 14;
                    if (dx <= 0)
                        dx = 1;
                    y -= dx;
                    g_3890(A(4), 0);
                    g_42a0(A(4), spr_load, x, y, 0, 0);
                    g_41d0(A(4));
                }
                g_9734(A(0x4e6c));
                do {
                    g_42a0(A(4), spr_load, x, y, 0, 0);
                    g_41d0(A(4));
                    flag = 0;
                    if (POLL_JOY(h5, g_8516d) == 1 || POLL_KEY(g_85150) == 1)
                        flag = 1;
                    if (flag) {
                        g_5dc70(A(0x4e8c), 1, 0, 0x64);
                        while (POLL_JOY(h5, g_8516d) == 1)
                            ;
                        while (POLL_KEY(g_85150) == 1)
                            ;
                        sel = I(0x7b5c);
                        I(0x7b68) = I(0x7b44);
                        cleared_cnt = 0;
                        for (i = 0; i <= 4; i++) {
                            cleared[i] = I(0x7b48 + i * 4);
                            if (cleared[i] == 1)
                                cleared_cnt++;
                        }
                        played = 0;
                        break;
                    }
                    {
                        unsigned char cont = 0;
                        if (NOT_POLL_JOY(h1, g_851fc) && POLL_KEY(g_8517c) == 0)
                            cont = 1;
                        if (!cont)
                            break;
                    }
                } while (1);

                g_5dc70(A(0x4e8c), 0, 0, 0x64);
                while (y <= 0xc7) {
                    dx = (y - (0xc8 - spr_h) / 2) / 14;
                    if (dx <= 0)
                        dx = 1;
                    y += dx;
                    g_3890(A(4), 0);
                    g_42a0(A(4), spr_load, x, y, 0, 0);
                    g_41d0(A(4));
                }
                g_3a10(A(4), pal_sel[sel]);
                spr_w = *(unsigned short *)spr_sel[sel];
                spr_h = *(unsigned short *)((char *)spr_sel[sel] + 2);
                x = (0x140 - spr_w) / 2;
                y = -spr_h;
                while (y < (0xc8 - spr_h) / 2) {
                    dx = ((0xc8 - spr_h) / 2 - y) / 14;
                    if (dx <= 0)
                        dx = 1;
                    y += dx;
                    g_3890(A(4), 0);
                    g_42a0(A(4), spr_sel[sel], x, y, 0, 0);
                    g_41d0(A(4));
                }
            }

            if (POLL_KEY(g_85135) == 1) {
            quit:
                if (played == 1)
                    g_57c4c(p);
                for (sel = 0; sel <= 4; sel++)
                    g_6679c(spr_sel[sel]);
                g_6679c(spr_load);
                g_6679c(spr_save);
                g_6679c(spr_arrows);
                g_5de40(A(0x4e8c));
                g_5de00(A(0x4e8c));
                g_5da90(A(0x4e8c));
                g_4550(A(4), 1);
                g_5dab0(A(0x4e8c));
                g_5d9b0(A(0x4e8c));
                g_4220(A(4));
                if (cleared_cnt == 5)
                    g_5b8dc(p);
                {
                    int res = g_534ac(p);
                    if (res != 1)
                        return res;
                }
                return 1;
            }

            flag = 0;
            if (NOT_POLL_JOY(h5, g_8516d) && POLL_KEY(g_85150) == 0)
                flag = 1;
            if (flag)
                continue;

            switch (sel) {
            case 0: I(0x7b60) = 1; break;
            case 1: I(0x7b60) = 2; break;
            case 2: I(0x7b60) = 3; break;
            case 3: I(0x7b60) = 4; break;
            case 4: I(0x7b60) = 5; break;
            }
            if (I(0x7ca0 + I(0x7b60) * 4) != 0)
                break;
        }

        g_5dc70(A(0x4e8c), 1, 0, 0x64);
        g_5da90(A(0x4e8c));
        g_4550(A(4), 1);
        g_5dab0(A(0x4e8c));
        g_5d9b0(A(0x4e8c));
        g_4220(A(4));
        if (g_2490(A(0x624), (const char *)0x53352, A(0x5c08)) != 1)
            return 3;
        g_4220(A(4));
        g_3890(A(4), 0);
        g_37f0(A(4), *(void **)(p + 0x5c08), 0);
        g_3a10(A(4), A(0x6bc4));
        g_4770(A(4));
        g_41d0(A(4));
        g_4630(A(4), 1);
        g_6679c(*(void **)(p + 0x5c08));
        for (i = 0; i <= 4; i++)
            g_6679c(spr_sel[i]);
        g_6679c(spr_load);
        g_6679c(spr_save);
        g_6679c(spr_arrows);
        g_5de00(A(0x4e8c));

        {
            char *lvl;
            int res;
            lvl = (char *)g_420e0(g_667c0(0x27820), A(4), A(0x624), A(0x4e6c), A(0x4e8c), p, I(0x7ac4));
            if (cleared_cnt == 4)
                *(int *)(lvl + 0x1f788) = 1;
            res = g_46b10(lvl, A(0x7b60), A(0x7ac8));
            if (res != 1)
                return res;
            *(float *)(p + 0x7b7c) = *(float *)(lvl + 0x1f5c0);
            if (lvl)
                g_4b040(lvl, 3);
        }

        played = 1;
        if (I(0x7b64) == 2) {
            int res;
            if (g_5d950(A(0x4e8c), (const char *)0x558eb) != 1)
                return 3;
            g_5d990(A(0x4e8c));
            g_5d9e0(A(0x4e8c), I(0x7ad0));
            g_5dbc0(A(0x4e8c), I(0x7ad4));
            if (I(0x7ad0) == 0)
                g_5dab0(A(0x4e8c));
            res = g_5997c(p);
            if (res != 1)
                return res;
            music_on = 1;
            cleared[sel] = 1;
            cleared_cnt++;
            goto top;
        } else {
            g_57c4c(p);
            I(0x7b68) = 0;
            goto top;
        }
}
