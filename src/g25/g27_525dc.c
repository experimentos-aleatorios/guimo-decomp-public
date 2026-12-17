/* cand_argon.c -- bw21_525dc (0x525dc, src/g25/g27.c)
 * Zero-steering candidate: 0 volatile, 0 asm, 0 register pins, 0 _g_0.
 */

typedef unsigned char  u8;
typedef unsigned short u16;

typedef struct { u8 r, g, b; } save3_t;
typedef struct { u8 pad[0x6ec4]; save3_t pal[4][256]; } ctx_pal_t;
typedef struct { int b[0x60]; } wave_t;

extern int g_8512c;
extern int g_7512c[];
extern double g_732ac[];

extern double g_525c8;
extern float  g_525d0;
extern float g_525d4[];

extern u8 g_85135, g_8516d, g_85150, g_8517c;
extern u8 g_85180, g_85184, g_851fc, g_85204;

extern "C" {
extern void  g_9734(void *p);
extern void *g_667b0(int size);
extern void  g_67818(void *dst, int c, int n);
extern int   g_2870(void *path, void *name);
extern int   g_1f60(void *path, void *name, void *buf, int, int);
extern void  g_4550(void *obj, int on);
extern void  g_4220(void *obj);
extern void  g_3890(void *obj, int zero);
extern void  g_3a10(void *obj, void *rec);
extern void  g_4770(void *obj);
extern void  g_41d0(void *obj);
extern void  g_6942c(void *dst, void *src, int n);
extern void  g_42a0(void *obj, void *src, int x, int y, int a, int b);
extern void  g_4630(void *obj, int on);
extern void  g_65e80(int on, int *a, int *b, int *c, int *d, int *e, int *f);
extern void  g_6679c(void *p);
}

#define STR_INFO ((void *)0x525b7)

extern "C" void t_525dc(char *ctx)
{
    int   col_mode;
    int   i0;
    int   txt_y;
    int   ypos;
    char *txtbuf;
    char *colbuf;
    char *rowbuf;
    float phase;
    int   pickb;
    int   pick4;
    int   cx = 0xa0;
    int   cy = 0x34;
    save3_t rot;
    int   wave[96];
    int   i, k, x, y;
    unsigned char bl;
    int   v14, endy;
    char *q;
    int   i1, w, end, gx;

    col_mode = 1;
    ypos = 0xc8;
    phase = 0.0f;

    if (g_8512c <= 0x3fff)
        pickb = g_7512c[g_8512c++] % 0xb;
    else {
        g_8512c = 0;
        pickb = g_7512c[0] % 0xb;
    }
    if (g_8512c <= 0x3fff)
        pick4 = g_7512c[g_8512c++] % 4;
    else {
        g_8512c = 0;
        pick4 = g_7512c[0] % 4;
    }

    g_9734(ctx + 0x4e6c);

    colbuf = (char *)g_667b0(0x8004);
    if (!colbuf) goto fail;
    g_67818(colbuf + 4, 0, 0x8000);
    *(u16 *)(colbuf + 2) = 0x80;
    *(u16 *)(colbuf + 0) = 0x80;

    rowbuf = (char *)g_667b0(0x8004);
    if (!rowbuf) goto fail;
    g_67818(rowbuf + 4, 0, 0x8000);
    *(u16 *)(rowbuf + 2) = 0x80;
    *(u16 *)(rowbuf + 0) = 0x80;

    for (i = 0; i < 96; i++) {
        wave[i] = (int)(g_732ac[(int)phase] * g_525c8);
        phase += g_525d4[0];
        if (!(phase < g_525d0)) phase -= g_525d0;
    }

    k = g_2870(ctx + 0x624, STR_INFO);
    if (k <= 0) goto fail;
    txtbuf = (char *)g_667b0(k);
    if (!txtbuf) goto fail;
    if (g_1f60(ctx + 0x624, STR_INFO, txtbuf, 0, k) != 1) goto fail;

    g_4550(ctx + 4, 1);
    g_4220(ctx + 4);
    g_3890(ctx + 4, 0);
    g_3a10(ctx + 4, ctx + 0x6ec4 + pick4 * 0x300);
    g_4770(ctx + 4);
    g_41d0(ctx + 4);

    do {
        int m0, m1, m2, m3, m4, m5;
        int v;

        colbuf += 0x14;
        *(int *)(ctx + 0x5c54 + pickb * 4) += 4;
        i = 0;
        v14 = (int)colbuf;
        for (; i < 96; i++) {
            x = 0;
            y = (0x50 - wave[i]) * 0x60;
            if (x < (wave[i] + 0x10) * 0x80) {
                q = (char *)v14;
                do {
                    q[x] = *(char *)(*(int *)(ctx + 0x5c54 + pickb * 4) + i + y);
                    x += 0x80;
                    y += 0x60;
                } while (x < (wave[i] + 0x10) * 0x80);
            }
            x = (wave[i] + 0x10) * 0x80;
            y = 0;
            if (x < (wave[i] + 0x70) * 0x80) {
                q = (char *)v14;
                do {
                    if (x >= 0)
                        q[x] = *(char *)(*(int *)(ctx + 0x5c54 + pickb * 4) + i + y);
                    x += 0x80;
                    y += 0x60;
                } while (x < (wave[i] + 0x70) * 0x80);
            }
            x = (wave[i] + 0x70) * 0x80;
            y = 0;
            if (x <= 0x7fff) {
                q = (char *)v14;
                do {
                    q[x] = *(char *)(*(int *)(ctx + 0x5c54 + pickb * 4) + i + y);
                    x += 0x80;
                    y += 0x60;
                } while (x <= 0x7fff);
            }
            v14++;
        }
        *(int *)(ctx + 0x5c54 + pickb * 4) -= 4;

        rowbuf += 0x804;
        colbuf += 0x800;
        {
            char *pp, *qq;
            char *dst;
            i = 0;
            pp = colbuf;
            qq = rowbuf;
            v14 = 0;
            for (; i < 96; pp += 0x80, qq += 0x80, v14 += 0x80, i++) {
                g_67818(qq, 0, wave[i] + 0x10);
                dst = rowbuf + wave[i];
                dst = v14 + dst + 0x10;
                __builtin_memcpy(dst, pp, 0x70 - wave[i]);
                g_67818(qq + (wave[i] + 0x70), 0, wave[i] + 0x10);
            }
        }
        rowbuf -= 0x804;
        colbuf -= 0x814;

        *(wave_t *)wave = *(wave_t *)(wave + 1);
        wave[95] = (int)(g_525c8 * g_732ac[(int)phase]);
        phase += g_525d4[0];
        if (!(phase < g_525d0)) phase -= g_525d0;

        g_42a0(ctx + 4, rowbuf, cx,        cy,        0, 0);
        g_42a0(ctx + 4, rowbuf, cx - 0x60, cy - 0x60, 0, 0);
        g_42a0(ctx + 4, rowbuf, cx - 0x60, cy,        0, 0);
        g_42a0(ctx + 4, rowbuf, cx - 0x60, cy + 0x60, 0, 0);
        g_42a0(ctx + 4, rowbuf, cx + 0x60, cy - 0x60, 0, 0);
        g_42a0(ctx + 4, rowbuf, cx + 0x60, cy,        0, 0);
        g_42a0(ctx + 4, rowbuf, cx + 0x60, cy + 0x60, 0, 0);
        g_42a0(ctx + 4, rowbuf, cx,        cy - 0x60, 0, 0);
        g_42a0(ctx + 4, rowbuf, cx,        cy + 0x60, 0, 0);
        g_42a0(ctx + 4, rowbuf, cx - 0xc0, cy - 0x60, 0, 0);
        g_42a0(ctx + 4, rowbuf, cx - 0xc0, cy,        0, 0);
        g_42a0(ctx + 4, rowbuf, cx - 0xc0, cy + 0x60, 0, 0);

        txt_y = ypos;
        end = 0;
        if (*txtbuf != 0x5f) {
            for (;;) {
                i1 = end;
                i0 = end;
                w = 0;
                while (txtbuf[i1] != 0x0a && txtbuf[i1] != 0x0d && txtbuf[i1] != 0) {
                    w += *(u16 *)(*(char **)(ctx + 0x5808 + (int)(signed char)txtbuf[i1] * 4)) + 1;
                    i1++;
                }
                gx = (0x140 - w) / 2;
                for (i = i0; i < i1; i++) {
                    g_42a0(ctx + 4,
                           *(char **)(ctx + 0x5808 + (int)(signed char)txtbuf[i] * 4),
                           gx, txt_y, 0, 0);
                    gx += *(u16 *)(*(char **)(ctx + 0x5808 + (int)(signed char)txtbuf[i] * 4)) + 1;
                }
                if (i0 != i1) txt_y += 0x1e;
                end = i1 + 1;
                if (txtbuf[end] == 0x5f) break;
            }
        }
        endy = ypos - txt_y;

        g_41d0(ctx + 4);
        if (col_mode == 1) {
            g_4630(ctx + 4, 1);
            col_mode = 0;
        }

        rot = ((ctx_pal_t *)ctx)->pal[pick4][0x80];
        __builtin_memcpy(&((ctx_pal_t *)ctx)->pal[pick4][0x80],
                         &((ctx_pal_t *)ctx)->pal[pick4][0x81], 0x17d);
        ((ctx_pal_t *)ctx)->pal[pick4][0xff] = rot;
        g_3a10(ctx + 4, ((ctx_pal_t *)ctx)->pal[pick4]);

        bl = 0;
        if (*(int *)(ctx + 0x4e6c) == 1)
            g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
        if (g_85135 == 1)
            goto set_bl1;
        if (*(int *)(ctx + 0x4e6c) == 1) {
            g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
            if (m4 == 1) v = 1;
            else v = g_8516d;
        } else {
            v = g_8516d;
        }
        if (v == 1)
            goto set_bl1;
        if (*(int *)(ctx + 0x4e6c) == 1)
            g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
        if (g_85150 != 1)
            goto skip_bl1;
    set_bl1:
        bl = 1;
    skip_bl1:;
        if (bl) goto finish;

        {
            unsigned char bl2 = 0;
            if (*(int *)(ctx + 0x4e6c) == 1) {
                g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
                if (m0 == 1) v = 1;
                else v = g_851fc;
            } else {
                v = g_851fc;
            }
            if (v == 1)
                goto set_bl2;
            if (*(int *)(ctx + 0x4e6c) == 1)
                g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
            if (g_8517c != 1)
                goto skip_bl2;
        set_bl2:
            bl2 = 1;
        skip_bl2:;
            if (bl2) {
                ypos += 3;
            } else {
                unsigned char bl3 = 0;
                if (*(int *)(ctx + 0x4e6c) == 1) {
                    g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
                    if (m1 == 1) v = 1;
                    else v = g_85204;
                } else {
                    v = g_85204;
                }
                if (v == 1)
                    goto set_bl3;
                if (*(int *)(ctx + 0x4e6c) == 1)
                    g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
                if (g_85180 == 1)
                    goto set_bl3;
                if (*(int *)(ctx + 0x4e6c) == 1)
                    g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
                if (g_85184 != 1)
                    goto skip_bl3;
            set_bl3:
                bl3 = 1;
            skip_bl3:;
                if (bl3) ypos -= 3;
                else     ypos -= 1;
            }
        }

        if (ypos > 0xc8) ypos = 0xc8;
        g_9734(ctx + 0x4e6c);
    } while (ypos > endy);

finish:
    g_4550(ctx + 4, 1);
    g_4220(ctx + 4);
    g_6679c(colbuf);
    g_6679c(rowbuf);
    g_6679c(txtbuf);

fail:
    return;
}
