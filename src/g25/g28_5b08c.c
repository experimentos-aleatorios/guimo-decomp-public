/* Reconstruction of 0x5b08c (t_5b08c) -- src/g25/g28.c carrier. */

extern unsigned int strlen(const char *);

extern unsigned char g_85135;
extern unsigned char g_85150;
extern unsigned char g_8516d;
extern int g_8512c;
extern int g_7512c[];

extern void g_67bfc(void *, const char *, int);
extern int g_2490(void *, const char *, void *);
extern int g_1f60(void *, const char *, void *, int, int);
extern void g_6679c(void *);
extern void g_4220(void *);
extern void g_3890(void *, int);
extern void g_3a10(void *, void *);
extern void g_4770(void *);
extern void g_42a0(void *, void *, int, int, int, int);
extern void g_41d0(void *);
extern void g_4630(void *, int);
extern void g_9734(void *);
extern int g_65e80(int, void *, void *, void *, void *, void *, void *);
extern int g_51fcc(void *, int, int);
extern void g_4550(void *, int);

extern const char g_5b03c[];
extern const char g_5b049[];
extern const char g_5b056[];
extern const char g_5b064[];
extern const char g_5b071[];
extern const char g_5b07e[];

static inline void draw_text(char *ctx, const char *s, int x, int y)
{
    unsigned int i;
    int w = 0;

    if (x < 0) {
        for (i = 0; i < strlen(s); i++)
            w += **(unsigned short **)(ctx + 0x5808 + s[i] * 4);
        x = (320 - w) >> 1;
    }
    for (i = 0; i < strlen(s); i++) {
        g_42a0(ctx + 4, *(void **)(ctx + 0x5808 + s[i] * 4), x, y, 0, 0);
        x += **(unsigned short **)(ctx + 0x5808 + s[i] * 4) + 1;
    }
}

void t_5b08c(char *p)
{
    char pal[0x300];
    char buf1[0x100];
    char buf2[0x100];
    void *spr;
    int m0, m1, m2, m3, m4, m5;
    int n;
    unsigned char bl;
    unsigned char bl2;
    int v;

    n = ((g_8512c <= 0x3fff) ? g_7512c[g_8512c++] : (g_8512c = 0, g_7512c[0])) % 8;

    g_67bfc(buf1, g_5b03c, n);
    g_67bfc(buf2, g_5b049, n);

    if (g_2490(p + 0x624, buf1, &spr) != 1)
        return;

    if (g_1f60(p + 0x624, buf2, pal, 0, -1) != 1) {
        g_6679c(spr);
        return;
    }

    g_4220(p + 4);
    g_3890(p + 4, 0);
    g_3a10(p + 4, pal);
    g_4770(p + 4);
    g_42a0(p + 4, spr, 0, 4, 0, 0);
    g_41d0(p + 4);
    g_4630(p + 4, 1);
    g_9734(p + 0x4e6c);

    do {
        bl = 0;
        if (*(int *)(p + 0x4e6c) == 1) {
            g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
            if (m4 == 1)
                v = 1;
            else
                v = g_8516d;
        } else
            v = g_8516d;
        if (v == 1)
            goto set_bl1;
        if (*(int *)(p + 0x4e6c) == 1)
            g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
        if (g_85150 != 1)
            goto skip_bl1;
    set_bl1:
        bl = 1;
    skip_bl1:;
    } while (bl);

    if (!g_51fcc(p, 3, 1)) {
        switch (n) {
        case 0:
        case 1:
            draw_text(p, g_5b056, -1, 0x51);
            break;
        case 2:
        case 3:
            draw_text(p, g_5b064, -1, 0x51);
            break;
        case 4:
        case 5:
            draw_text(p, g_5b071, -1, 0x51);
            break;
        case 6:
        case 7:
            draw_text(p, g_5b07e, -1, 0x51);
            break;
        }

        g_41d0(p + 4);
        if (!g_51fcc(p, 5, 1)) {
            g_3890(p + 4, 0);
            g_42a0(p + 4, spr, 0, 4, 0, 0);
            g_41d0(p + 4);

            do {
                bl2 = 0;
                if (*(int *)(p + 0x4e6c) == 1) {
                    g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
                    if (m4 == 1)
                        goto skip_bl2;
                }
                if (g_8516d != 0)
                    goto skip_bl2;
                if (*(int *)(p + 0x4e6c) == 1)
                    g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
                if (g_85150 != 0)
                    goto skip_bl2;
                if (*(int *)(p + 0x4e6c) == 1)
                    g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
                if (g_85135 != 0)
                    goto skip_bl2;
                bl2 = 1;
            skip_bl2:;
            } while (bl2);
        }
    }

    g_4550(p + 4, 1);
    g_6679c(spr);
}
