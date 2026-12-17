/* MATCHED -- row 0x53fcc (6448-B slice 0x53fcc..0x558fc, carrier src/g61/g61.c).
 * Compiled as C++ (extern "C") with the default g61 flag chain (no EXTRA_FLAGS).
 * Built .text: 6448 B (0 B tail), differing: 0, lawcheck --strict-code: CLEAN.
 *
 * Main game entry / CDROM.DAT write test / shareware registration / intro &
 * title-menu loop / shutdown & credits text screen (`t_53fcc`), followed by
 * the 131-B .text string pool (`tail_55877`) belonging to the next function
 * `0x558fc` and its 2-B `.align 4` (`8d 36`) alignment pad.
 */
struct Obj27820 {
    char pad[0x1f5c0];
    float f1f5c0;
};

extern "C" {
#include <string.h>

extern void g_69b88(int, void *);
extern int g_578dc(void *);
extern int g_6a050(void);
extern int g_2e30(void *, const char *, void *, int, int, int);
extern int g_6a0dc(const char *);
extern int g_1580(void *, void *);
extern char *g_67484(char *, const char *);
extern char *g_6810c(char *, const char *);
extern int g_2870(void *, const char *);
extern void *g_67134(const char *, const char *);
extern void *g_667b0(int);
extern int g_673d8(void *);
extern int g_67604(void *, int, int, void *);
extern void g_6679c(void *);
extern int g_6a0e4(const char *, unsigned int *);
extern int g_6a168(const char *, unsigned int);
extern int g_2fc0(void *, void *, void *, void *, int);
extern int g_1f60(void *, void *, void *, int, int);
extern int g_674b4(void *, int, int);
extern int g_675a4(void *);
extern void *g_667c0(int);
extern void *g_1550(void *);
extern void g_2f60(void *, int);
extern void g_1640(void *);
extern int g_6813c(const char *);
extern int g_4debc(void *, int, int, int, int, int);
extern void g_9234(void *);
extern void g_91e4(void *);
extern void g_683d0(int);
extern void g_683ac(int);
extern void g_68590(void);
extern int g_5310c(void *);
extern int g_534ac(void *);
extern int g_5a7bc(void *);
extern void g_5d990(void *);
extern void g_5d9e0(void *, int);
extern void g_5dbc0(void *, int);
extern void g_37d0(void *, int);
extern void g_3a10(void *, void *);
extern void g_4770(void *);
extern void g_37f0(void *, int, int);
extern void g_41d0(void *);
extern void g_4630(void *, int);
extern int g_51fcc(void *, int, int);
extern void g_4550(void *, int);
extern void g_3890(void *, int);
extern int g_522bc(void *);
extern void g_516fc(void *);
extern void g_5dc70(void *, int, int, int);
extern void g_65438(void);
extern void g_5397c(void *);
extern void g_9734(void *);
extern void g_65e80(int, int *, int *, int *, int *, int *, int *);
extern void g_5dbd0(void *, int, int, int);
extern void g_42a0(void *, int, int, int, int, int);
extern int g_558fc(void *);
extern void g_5da90(void *);
extern void g_4220(void *);
extern void g_537ec(void *);
extern void *g_420e0(void *, void *, void *, void *, void *, void *, int);
extern int g_46b10(void *, void *, void *);
extern void g_4b040(void *, int);
extern void g_525dc(void *);
extern unsigned int g_65448(void);
extern void g_58f3c(void *);
extern void g_5b08c(void *);
extern void g_5d920(void *);
extern void g_3930(void *);
extern void g_68264(int, int);
extern void g_68bb0(const char *, ...);

extern const char g_53c8b[];
extern const char g_53c93[];
extern const char g_53c9a[];
extern const char g_53ca0[];
extern const char g_53ca7[];

extern char g_7492c[];
extern char g_74a2c[];
extern char g_74b2c[];
extern char g_74c2c[];
extern char g_74d2c[];
extern char g_74f2c[];
extern char g_7502c[];

extern unsigned char g_85135;
extern unsigned char g_85150;
extern unsigned char g_8516d;
extern unsigned char g_8517c;
extern unsigned char g_85180;
extern unsigned char g_85184;
extern unsigned char g_851fc;
extern unsigned char g_85204;

struct RGB {
    unsigned char r, g, b;
};

struct Game {
    char pad0000[0x4];
    char gfx[0x620];            /* 0x0004 */
    char dat[0x4e6c - 0x624];   /* 0x0624 */
    int joy_enabled;            /* 0x4e6c */
    char pad4e70[0x1c];
    char snd[0x5c0c - 0x4e8c];  /* 0x4e8c */
    int spr_menu_bg;            /* 0x5c0c */
    int spr_item[4];            /* 0x5c10 */
    char pad5c20[0x30];
    int spr_intro;              /* 0x5c50 */
    char pad5c54[0x5fc4 - 0x5c54];
    struct RGB pal_intro[256];  /* 0x5fc4 */
    char pad62c4[0x65c4 - 0x62c4];
    struct RGB pal_cred[256];   /* 0x65c4 */
    struct RGB pal_menu[256];   /* 0x68c4 */
    char pad6bc4[0x7ac4 - 0x6bc4];
    int f7ac4;                  /* 0x7ac4 */
    char settings[0x98];        /* 0x7ac8 */
    int f7b60;                  /* 0x7b60 */
    int pad7b64;
    int f7b68;                  /* 0x7b68 */
    char pad7b6c[0xc];
    int flame_y;                /* 0x7b78 */
    float f7b7c;                /* 0x7b7c */
    char pad7b80[0x30];
    char map_names[5][0x30];    /* 0x7bb0 */
    int has_map[6];             /* 0x7ca0 */
    int is_full;                /* 0x7cb8 */
};

int t_53fcc(struct Game *ctx)
{
    char fname[48];
    int cdrom_val;
    unsigned int fattr;
    int serial_num;
    int j0, j1, j2, j3, j4, j5;
    int sel;
    int blink;
    int quit;
    int first;
    int fade_in;
    int state;
    int is_new;
    int flame_up;
    int reg_ret;
    unsigned char reg_byte;
    int order_saved;
    int mult;
    int i, j, k;
    int ret;
    void *fp;
    int fsize;
    int has_b;
    int has_9;
    int skipped;
    unsigned char bl;
    int v;
    int done_cnt;

    sel = 0;
    blink = 0;
    quit = 0;
    first = 1;
    serial_num = 0;
    mult = 1;
    reg_byte = 6;
    order_saved = 0;

    g_69b88(0x12d, (void *)0x5c8fc);
    g_69b88(0x120, (void *)0x5c8fc);
    g_69b88(0x125, (void *)0x5c8fc);
    g_69b88(0x128, (void *)0x5c8fc);
    g_69b88(0x12a, (void *)0x5c8fc);
    g_69b88(0x127, (void *)0x5c8fc);
    g_69b88(0x123, (void *)0x5c8fc);

    ret = g_578dc(ctx);
    if (ret != 1)
        return ret;

    cdrom_val = 0;
    for (i = 0; i <= 7; i++, mult *= 10)
        cdrom_val += (g_6a050() % 10) * mult;

    if (g_2e30(ctx->dat, (const char *)0x53c81, &cdrom_val, 0, 0, 4) != 1)
        return 9;

    g_6a0dc((const char *)0x53c81);
    if (g_1580(ctx->dat, g_74d2c) != 1)
        return 7;

    memcpy(ctx->map_names[0], g_53c8b, 8);
    memcpy(ctx->map_names[1], g_53c93, 7);
    memcpy(ctx->map_names[2], g_53c9a, 6);
    memcpy(ctx->map_names[3], g_53ca0, 7);
    memcpy(ctx->map_names[4], g_53ca7, 5);

    for (i = 5; i >= 0; i--)
        ctx->has_map[i] = 0;

    g_67484(fname, ctx->map_names[0]);
    g_6810c(fname, (const char *)0x53cac);
    if (g_2870(ctx->dat, fname) >= 0)
        ctx->has_map[1] = 1;

    g_67484(fname, ctx->map_names[1]);
    g_6810c(fname, (const char *)0x53cac);
    if (g_2870(ctx->dat, fname) >= 0)
        ctx->has_map[2] = 1;

    g_67484(fname, ctx->map_names[2]);
    g_6810c(fname, (const char *)0x53cac);
    if (g_2870(ctx->dat, fname) >= 0)
        ctx->has_map[3] = 1;

    g_67484(fname, ctx->map_names[3]);
    g_6810c(fname, (const char *)0x53cac);
    if (g_2870(ctx->dat, fname) >= 0)
        ctx->has_map[4] = 1;

    g_67484(fname, ctx->map_names[4]);
    g_6810c(fname, (const char *)0x53cac);
    if (g_2870(ctx->dat, fname) >= 0)
        ctx->has_map[5] = 1;

retry_reg:
    reg_ret = 0;
    if (ctx->has_map[2] == 1 &&
        ctx->has_map[3] == 1 &&
        ctx->has_map[1] == 1 &&
        ctx->has_map[4] == 1 &&
        ctx->has_map[5] == 1) {
        ctx->is_full = 1;
        goto full_version;
    }
    ctx->is_full = 0;

    fp = g_67134(g_7502c, (const char *)0x53cb1);
    if (fp == 0) {
        unsigned char *buf = (unsigned char *)g_667b0(0x15);
        if (buf == 0) {
            g_673d8(0);
            g_6a0dc(g_7502c);
            return 4;
        }
        for (i = 0; i <= 0x14; i++)
            buf[i] = g_6a050() % 0x100;

        fp = g_67134(g_7502c, (const char *)0x4d961);
        if (fp != 0) {
            if (g_67604(buf, 0x15, 1, fp) != 1) {
                g_6679c(buf);
                g_673d8(fp);
                g_6a0dc(g_7502c);
                return 5;
            }
            g_673d8(fp);
            g_6679c(buf);
            if (g_6a0e4(g_7502c, &fattr) != 0) {
                g_6a0dc(g_7502c);
                return 5;
            }
            fattr |= 2;
            g_6a168(g_7502c, fattr);
            do {
                mult = 1;
                for (i = 0; i <= 7; i++, mult *= 10)
                    serial_num += (g_6a050() % 10) * mult;
            } while (serial_num == 0);
            if (g_2fc0(ctx->dat, g_74d2c, g_74c2c, &serial_num, 4) != 1) {
                g_6a0dc(g_7502c);
                return 5;
            }
            is_new = 1;
        } else {
            return 5;
        }
    } else {
        g_673d8(fp);
        if (g_1f60(ctx->dat, g_74c2c, &serial_num, 0, -1) != 1)
            return 5;
        if (serial_num == 0) {
            g_6a0dc(g_7502c);
            goto retry_reg;
        }
        is_new = 0;
    }

    fp = g_67134(g_74a2c, (const char *)0x53cb1);
    if (fp != 0) {
        void *obj;
        int sz;
        char *tmpbuf;

        g_674b4(fp, 0, 2);
        fsize = g_675a4(fp);
        g_673d8(fp);
        obj = g_1550(g_667c0(0x4848));
        if (g_1580(obj, g_74a2c) != 1) {
            if (obj)
                g_2f60(obj, 3);
            return 5;
        }
        sz = g_2870(obj, g_74f2c);
        if (sz <= 0) {
            g_1640(obj);
            if (obj)
                g_2f60(obj, 3);
            return 5;
        }
        tmpbuf = (char *)g_667b0(sz);
        if (tmpbuf == 0) {
            g_1640(obj);
            if (obj)
                g_2f60(obj, 3);
            return 4;
        }
        if (g_1f60(obj, g_74f2c, tmpbuf, 0, sz) != 1) {
            g_6679c(tmpbuf);
            g_1640(obj);
            if (obj)
                g_2f60(obj, 3);
            return 5;
        }
        reg_byte = g_6813c(tmpbuf);
        g_6679c(tmpbuf);
        g_1640(obj);
        if (obj)
            g_2f60(obj, 3);
    } else {
        fsize = 0;
    }

    has_b = 1;
    fp = g_67134(g_74b2c, (const char *)0x53cb1);
    if (fp != 0)
        g_673d8(fp);
    else
        has_b = 0;

    has_9 = 1;
    fp = g_67134(g_7492c, (const char *)0x53cb1);
    if (fp != 0)
        g_673d8(fp);
    else
        has_9 = 0;

    if ((fsize != 0 || has_b == 1) && has_9 == 0) {
        void *reg = g_667c0(0x160);
        g_4debc(reg, serial_num, 0, 1, 0, reg_byte);
        g_6679c(reg);
    }

    if ((is_new == 1 && (fsize != 0 || has_b == 1)) || is_new == 0) {
        void *reg = g_667c0(0x160);
        g_9234(&ctx->joy_enabled);
        reg_ret = g_4debc(reg, serial_num, fsize, 0, has_b, reg_byte);
        if (reg_ret == 0) {
            g_1640(ctx->dat);
            order_saved = 1;
            goto exit_text_screen;
        }
        g_91e4(&ctx->joy_enabled);
        g_6679c(reg);
        g_683d0(0);
        g_683ac(7);
        g_68590();
    }

full_version:
    ret = g_5310c(ctx);
    if (ret != 1)
        return ret;
    ret = g_534ac(ctx);
    if (ret != 1)
        return ret;
    if (reg_ret == 1) {
        ret = g_5a7bc(ctx);
        if (ret != 1)
            return ret;
    }
    g_5d990(ctx->snd);
    g_5d9e0(ctx->snd, 100);
    g_5dbc0(ctx->snd, 100);

restart_menu:
    g_37d0(ctx->gfx, 0);
    if (first != 1) {
        g_5d990(ctx->snd);
        g_5d9e0(ctx->snd, 100);
        g_5dbc0(ctx->snd, 100);
    } else {
        first = 0;
    }
    g_3a10(ctx->gfx, ctx->pal_intro);
    g_4770(ctx->gfx);
    g_37f0(ctx->gfx, ctx->spr_intro, 0);
    g_41d0(ctx->gfx);
    g_4630(ctx->gfx, 1);

    skipped = g_51fcc(ctx, 5, 1);
    g_4550(ctx->gfx, 1);
    g_3890(ctx->gfx, 0);
    g_41d0(ctx->gfx);
    if (skipped != 1) {
        if (g_522bc(ctx) != 1)
            g_516fc(ctx);
    }

    g_3a10(ctx->gfx, ctx->pal_menu);
    g_5dc70(ctx->snd, sel, 0, 100);
    g_3890(ctx->gfx, 0);
    ctx->flame_y = 0xa0;
    flame_up = 1;
    state = 5;
    g_4770(ctx->gfx);
    fade_in = 1;
    g_65438();

    do {
        g_5397c(ctx);
        if (state == 0) {
            g_9734(&ctx->joy_enabled);

            bl = 0;
            if (ctx->joy_enabled == 1) {
                g_65e80(1, &j0, &j1, &j2, &j3, &j4, &j5);
                if (j0 == 1)
                    v = 1;
                else
                    v = g_851fc;
            } else {
                v = g_851fc;
            }
            if (v == 1)
                goto set_up;
            if (ctx->joy_enabled == 1)
                g_65e80(1, &j0, &j1, &j2, &j3, &j4, &j5);
            if (g_8517c != 1)
                goto skip_up;
        set_up:
            bl = 1;
        skip_up:
            if (bl) {
                sel--;
                if (sel < 0)
                    sel = 3;
                if (sel > 3)
                    sel = 0;
                state = 1;
                g_5dc70(ctx->snd, sel, 0, 100);
                g_65438();
            }

            bl = 0;
            if (ctx->joy_enabled == 1) {
                g_65e80(1, &j0, &j1, &j2, &j3, &j4, &j5);
                if (j1 == 1)
                    v = 1;
                else
                    v = g_85204;
            } else {
                v = g_85204;
            }
            if (v == 1)
                goto set_dn;
            if (ctx->joy_enabled == 1)
                g_65e80(1, &j0, &j1, &j2, &j3, &j4, &j5);
            if (g_85184 == 1)
                goto set_dn;
            if (ctx->joy_enabled == 1)
                g_65e80(1, &j0, &j1, &j2, &j3, &j4, &j5);
            if (g_85180 != 1)
                goto skip_dn;
        set_dn:
            bl = 1;
        skip_dn:
            if (bl) {
                sel++;
                if (sel < 0)
                    sel = 3;
                if (sel > 3)
                    sel = 0;
                state = 1;
                g_5dc70(ctx->snd, sel, 0, 100);
                g_65438();
            }

            if (ctx->joy_enabled == 1)
                g_65e80(1, &j0, &j1, &j2, &j3, &j4, &j5);
            if (g_85135 == 1 && sel != 3) {
                sel = 3;
                state = 1;
                g_5dc70(ctx->snd, 3, 0, 100);
                g_65438();
            }
        }

        if ((blink & 1) == 0)
            g_5dbd0(ctx->snd, sel, -25, 100);
        else
            g_5dbd0(ctx->snd, sel, 25, 100);
        blink++;
        if (blink == 2)
            blink = 0;

        if (state == 1) {
            j = 0;
            do {
                done_cnt = 0;
                k = 0x40;
                do {
                    if (ctx->pal_menu[k].r < ctx->pal_menu[k - 0x40].r)
                        ctx->pal_menu[k].r++;
                    else
                        done_cnt++;
                    if (ctx->pal_menu[k].b < ctx->pal_menu[k - 0x40].b)
                        ctx->pal_menu[k].b++;
                    else
                        done_cnt++;
                    k++;
                } while (k <= 0x7f);
                j++;
            } while (j <= 0x3f);
            g_3a10(ctx->gfx, ctx->pal_menu);
            if (done_cnt == 0x80)
                state = 2;
        }

        if (state == 2 || state == 5) {
            g_42a0(ctx->gfx, ctx->spr_menu_bg, 0x76, 6, 0, 0);
            switch (sel) {
            case 0:
                g_42a0(ctx->gfx, ctx->spr_item[0], 0x7b, 6, 0, 0);
                flame_up = 1;
                break;
            case 1:
                g_42a0(ctx->gfx, ctx->spr_item[1], 0x78, 0x3c, 0, 0);
                flame_up = 1;
                break;
            case 2:
                g_42a0(ctx->gfx, ctx->spr_item[2], 0x76, 0x6b, 0, 0);
                flame_up = 1;
                break;
            case 3:
                g_42a0(ctx->gfx, ctx->spr_item[3], 0x87, 0x97, 0, 0);
                flame_up = 0;
                break;
            }
            if (state == 2)
                state = 3;
            else
                state = 0;
        }

        if (state == 3) {
            j = 0;
            do {
                done_cnt = 0;
                k = 0x40;
                do {
                    if (ctx->pal_menu[k].r > 0)
                        ctx->pal_menu[k].r--;
                    else
                        done_cnt++;
                    if (ctx->pal_menu[k].g > ctx->pal_menu[k - 0x40].g)
                        ctx->pal_menu[k].g--;
                    else
                        done_cnt++;
                    if (ctx->pal_menu[k].b > 0)
                        ctx->pal_menu[k].b--;
                    else
                        done_cnt++;
                    k++;
                } while (k <= 0x7f);
                j++;
            } while (j <= 0x3f);
            g_3a10(ctx->gfx, ctx->pal_menu);
            if (done_cnt == 0xc0) {
                state = 4;
                if (quit == 0)
                    state = 0;
            }
        }

        g_41d0(ctx->gfx);
        if (fade_in == 1) {
            g_4630(ctx->gfx, 1);
            fade_in = 0;
        }

        g_9734(&ctx->joy_enabled);
        bl = 0;
        if (ctx->joy_enabled == 1) {
            g_65e80(1, &j0, &j1, &j2, &j3, &j4, &j5);
            if (j4 == 1)
                v = 1;
            else
                v = g_8516d;
        } else {
            v = g_8516d;
        }
        if (v == 1)
            goto set_ok;
        if (ctx->joy_enabled == 1)
            g_65e80(1, &j0, &j1, &j2, &j3, &j4, &j5);
        if (g_85150 != 1)
            goto skip_ok;
    set_ok:
        bl = 1;
    skip_ok:
        if (bl) {
            switch (sel) {
            case 0:
                ret = g_558fc(ctx);
                if (ret == 1)
                    goto restart_menu;
                return ret;
            case 1: {
                struct Obj27820 *obj;
                g_5da90(ctx->snd);
                g_4550(ctx->gfx, 1);
                g_4220(ctx->gfx);
                g_4770(ctx->gfx);
                g_3890(ctx->gfx, 0);
                g_41d0(ctx->gfx);
                g_5da90(ctx->snd);
                g_537ec(ctx);
                ctx->f7b68 = 0;
                obj = (struct Obj27820 *)g_420e0(g_667c0(0x27820), ctx->gfx, ctx->dat,
                              &ctx->joy_enabled, ctx->snd, ctx,
                              ctx->f7ac4);
                ctx->f7b60 = 0;
                ret = g_46b10(obj, &ctx->f7b60, ctx->settings);
                if (ret != 1)
                    return ret;
                g_2e30(ctx->dat, (const char *)0x530fb, ctx->settings, 0, 0, 0x98);
                ctx->f7b7c = obj->f1f5c0;
                if (obj)
                    g_4b040(obj, 3);
                ret = g_534ac(ctx);
                if (ret != 1)
                    return ret;
                g_37d0(ctx->gfx, 0);
                g_3890(ctx->gfx, 0);
                g_3a10(ctx->gfx, ctx->pal_menu);
                g_4770(ctx->gfx);
                fade_in = 1;
                state = 5;
                ctx->flame_y = 0xa0;
                g_5d990(ctx->snd);
                g_5d9e0(ctx->snd, 100);
                g_5dbc0(ctx->snd, 100);
                break;
            }
            case 2:
                g_4550(ctx->gfx, 1);
                g_4220(ctx->gfx);
                g_4770(ctx->gfx);
                g_3890(ctx->gfx, 0);
                g_3a10(ctx->gfx, ctx->pal_cred);
                g_525dc(ctx);
                g_37d0(ctx->gfx, 0);
                g_3890(ctx->gfx, 0);
                g_3a10(ctx->gfx, ctx->pal_menu);
                g_4770(ctx->gfx);
                fade_in = 1;
                state = 5;
                ctx->flame_y = 0xa0;
                break;
            case 3:
                quit = 1;
                break;
            }
            g_65438();
        }

        if (flame_up == 1) {
            if (ctx->flame_y <= 0xfe)
                ctx->flame_y++;
            if (ctx->flame_y <= 0xfe)
                ctx->flame_y++;
        } else {
            if (ctx->flame_y > 0xa0)
                ctx->flame_y--;
            if (ctx->flame_y > 0xa0)
                ctx->flame_y--;
        }

        if (g_65448() > 10000)
            flame_up = 0;

        if (g_65448() > 10000 && ctx->flame_y <= 0xa0) {
            g_58f3c(ctx);
            g_65438();
            g_37d0(ctx->gfx, 0);
            g_3890(ctx->gfx, 0);
            g_3a10(ctx->gfx, ctx->pal_menu);
            g_4770(ctx->gfx);
            fade_in = 1;
            state = 5;
            ctx->flame_y = 0xa0;
        }
    } while (quit == 0 && state != 4);

    g_4550(ctx->gfx, 1);
    if (ctx->is_full == 0)
        g_5b08c(ctx);
    g_5da90(ctx->snd);
    g_537ec(ctx);
    g_4220(ctx->gfx);
    g_5d920(ctx->snd);

exit_text_screen:
    g_3930(ctx->gfx);
    g_68590();
    g_683d0(1);
    g_683ac(14);
    g_68264(1, 1);
    g_68bb0((const char *)0x4ca23);
    g_68264(1, 2);
    g_68bb0((const char *)0x4ca76);
    g_68264(1, 3);
    g_68bb0((const char *)0x4ca23);
    g_683d0(0);
    g_683ac(9);
    g_68264(1, 5);
    if (ctx->is_full == 0) {
        g_68bb0((const char *)0x53cb5);
    } else {
        g_68bb0((const char *)0x53ce9);
        g_683ac(5);
        g_68bb0((const char *)0x53d12);
    }
    g_68264(1, 6);
    g_683ac(1);
    g_68bb0((const char *)0x4cafb);
    g_68264(1, 8);
    g_683ac(12);
    g_68bb0((const char *)0x53d24);
    g_68bb0((const char *)0x4d96f);
    g_683ac(13);
    g_68bb0((const char *)0x53d66);
    g_683ac(5);
    g_68bb0((const char *)0x53d8a);
    g_683ac(13);
    g_68bb0((const char *)0x53d9d);
    g_683ac(5);
    g_68bb0((const char *)0x53dbe);
    if (order_saved == 0) {
        g_683ac(13);
        g_68bb0((const char *)0x53dd2);
        g_683ac(5);
        g_68bb0((const char *)0x53df2);
    } else {
        g_683ac(13);
        g_68bb0((const char *)0x53e0b);
        g_683ac(5);
        g_68bb0((const char *)0x53e2d);
    }
    g_68264(1, 13);
    g_683ac(1);
    g_68bb0((const char *)0x4cafb);
    g_68264(1, 15);
    g_683ac(12);
    g_68bb0((const char *)0x53e42);
    g_68bb0((const char *)0x4d96f);
    g_683ac(5);
    g_68bb0((const char *)0x53e8a);
    g_683ac(13);
    g_68bb0((const char *)0x53ed3);
    g_683ac(5);
    g_68bb0((const char *)0x53ef6);
    g_683ac(13);
    g_68bb0((const char *)0x53f0d);
    g_683ac(5);
    g_68bb0((const char *)0x53f32);
    g_683ac(13);
    g_68bb0((const char *)0x53f42);
    g_683ac(5);
    g_68bb0((const char *)0x53f61);
    g_68264(1, 21);
    g_683ac(1);
    g_68bb0((const char *)0x4cafb);
    if (order_saved == 1) {
        g_68264(1, 22);
        g_683ac(13);
        g_68bb0((const char *)0x53f7e);
        g_68264(1, 23);
        g_683d0(0);
        g_683ac(7);
    } else {
        g_68264(1, 21);
        g_683d0(0);
        g_683ac(7);
    }
    g_1640(ctx->dat);
    return 1;
}

extern const char tail_55877[] =
    "select\0activate\0%sSELECT%d.RGB\0%sSELECT%d.SPR\0%sLOAD.RGB\0%sLOAD.SPR\0"
    "%sSAVE.RGB\0%sSAVE.SPR\0%sARROWS.RGB\0%sARROWS.SPR\0DATA\\BREAK.MOD";
__asm__(".align 4");
}
