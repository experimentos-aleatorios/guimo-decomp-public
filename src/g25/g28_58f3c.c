/* Row 0x58f3c (G28_4BB5.O, carrier src/g25/g28.c, 2556 B kept slice of 2559 B).
 * Exact byte-for-byte match (differing: 0, RESULT: PASS) in genuine readable C
 * under the pinned DJGPP 2.01 / GCC 2.7.2.1 (cc1) g25 chain.
 * lawcheck.py --strict-code: CLEAN (0 volatile, 0 asm, 0 register pins, 0 _g_0).
 */
#include <string.h>

#define LI(o)  (*(int *)(p + (o)))
#define LW(o)  (*(unsigned short *)(p + (o)))
#define LU(o)  (*(unsigned char *)(p + (o)))
#define GLYPH(c)  (*(char **)(p + 0x5808 + (c) * 4))
#define GW(c)     (*(unsigned short *)GLYPH(c))

extern int g_8512c;
extern int g_7512c[];

extern double g_58f28;          /* 10.0 */
extern float g_58f30;           /* 360.0 */
extern float g_58f34[];         /* 3.75 */
extern double g_732ac[];        /* sin/cos table, 8-byte stride */

extern char g_85135;
extern unsigned char g_8516d;
extern char g_85150;

extern int g_9734(void *);
extern void *g_667b0(int);
extern void g_6679c(void *);
extern int g_67818(void *, int, int);
extern int g_3a10(void *, void *);
extern int g_4550(void *, int);
extern int g_4220(void *);
extern int g_3890(void *, int);
extern int g_4770(void *);
extern int g_41d0(void *);
extern int g_4630(void *, int);
extern int g_65e80(int, int *, int *, int *, int *, int *, int *);
extern int g_42a0(void *, void *, int, int, int, int);
extern int g_6810c(void *, void *);
extern int g_67bfc(void *, const void *, ...);

int t_58f3c(char *p)
{
    char text[0x1000];
    char line[0x100];
    unsigned char save[3];
    int sinv[0x60];
    int h1, h2, h3, h4, h5, h6;
    int first;
    int height;
    int remain;
    char *bufA, *bufB;
    float angle;
    int pick, page;
    int x0, y0;
    int i;
    int dx, src;
    int ybase, end, start, w, xpos;
    unsigned char flag;

    first = 1;
    remain = 0;
    angle = 0;
    x0 = 0xa0;
    y0 = 0x34;

    if (g_8512c <= 0x3fff)
        pick = g_7512c[g_8512c++] % 11;
    else {
        g_8512c = 0;
        pick = g_7512c[0] % 11;
    }
    if (g_8512c <= 0x3fff)
        page = g_7512c[g_8512c++] % 4;
    else {
        g_8512c = 0;
        page = g_7512c[0] % 4;
    }

    g_9734(p + 0x4e6c);
    bufA = g_667b0(0x8004);
    if (bufA == 0)
        return 0;
    g_67818(bufA + 4, 0, 0x8000);
    *(unsigned short *)(bufA + 2) = 0x80;
    *(unsigned short *)(bufA + 0) = 0x80;

    bufB = g_667b0(0x8004);
    if (bufB == 0) {
        g_6679c(bufA);
        return 0;
    }
    g_67818(bufB + 4, 0, 0x8000);
    *(unsigned short *)(bufB + 2) = 0x80;
    *(unsigned short *)(bufB + 0) = 0x80;

    for (i = 0; i <= 0x5f; i++) {
        sinv[i] = (int)(g_732ac[(int)angle] * g_58f28);
        angle += g_58f34[0];
        if (!(angle < g_58f30))
            angle -= g_58f30;
    }

    *(int *)(text + 0) = *(int *)0x58f0f;
    *(int *)(text + 4) = *(int *)0x58f13;
    *(int *)(text + 8) = *(int *)0x58f17;
    for (i = 0; i <= 5; i++) {
        int off = i * 0x10;
        g_6810c(text, p + 0x7ae4 + off);
        g_6810c(text, (void *)0x58f1b);
        g_67bfc(line, (void *)0x58f1d, *(int *)(off + p + 0x7af0));
        g_6810c(text, line);
        g_6810c(text, (void *)0x58f21);
    }
    g_6810c(text, (void *)0x58f25);

    g_4550(p + 4, 1);
    g_4220(p + 4);
    g_3890(p + 4, 0);
    g_3a10(p + 4, p + 0x6ec4 + page * 0x300);
    g_4770(p + 4);
    g_41d0(p + 4);

    height = 0xc8;

    while (1) {
        if (height <= remain)
            break;
        bufA += 0x14;
        LI(0x5c54 + pick * 4) += 4;

        for (i = 0; i <= 0x5f; i++) {
            dx = 0;
            src = (0x50 - sinv[i]) * 3 * 0x20;
            while (dx < ((sinv[i] + 0x10) << 7)) {
                *(bufA + i + dx) = *(char *)(LI(0x5c54 + pick * 4) + i + src);
                dx += 0x80;
                src += 0x60;
            }

            dx = (sinv[i] + 0x10) << 7;
            src = 0;
            while (dx < ((sinv[i] + 0x70) << 7)) {
                if (dx >= 0)
                    *(bufA + i + dx) = *(char *)(LI(0x5c54 + pick * 4) + i + src);
                dx += 0x80;
                src += 0x60;
            }

            dx = (sinv[i] + 0x70) << 7;
            src = 0;
            while (dx <= 0x7fff) {
                *(bufA + i + dx) = *(char *)(LI(0x5c54 + pick * 4) + i + src);
                dx += 0x80;
                src += 0x60;
            }
        }

        LI(0x5c54 + pick * 4) -= 4;

        bufB += 0x804;
        bufA += 0x800;
        for (i = 0; i <= 0x5f; i++) {
            g_67818(bufB + (i << 7), 0, sinv[i] + 0x10);
            memcpy(bufB + sinv[i] + (i << 7) + 0x10, bufA + (i << 7), 0x70 - sinv[i]);
            g_67818((void *)(sinv[i] + (int)(bufB + (i << 7)) + 0x70), 0, sinv[i] + 0x10);
        }
        bufB -= 0x804;
        bufA -= 0x814;

        memcpy(sinv, sinv + 1, 0x60 * 4);
        sinv[0x5f] = (int)(g_58f28 * g_732ac[(int)angle]);
        angle += g_58f34[0];
        if (!(angle < g_58f30))
            angle -= g_58f30;

        g_42a0(p + 4, bufB, x0, y0, 0, 0);
        g_42a0(p + 4, bufB, x0 - 0x60, y0 - 0x60, 0, 0);
        g_42a0(p + 4, bufB, x0 - 0x60, y0, 0, 0);
        g_42a0(p + 4, bufB, x0 - 0x60, y0 + 0x60, 0, 0);
        g_42a0(p + 4, bufB, x0 + 0x60, y0 - 0x60, 0, 0);
        g_42a0(p + 4, bufB, x0 + 0x60, y0, 0, 0);
        g_42a0(p + 4, bufB, x0 + 0x60, y0 + 0x60, 0, 0);
        g_42a0(p + 4, bufB, x0, y0 - 0x60, 0, 0);
        g_42a0(p + 4, bufB, x0, y0 + 0x60, 0, 0);
        g_42a0(p + 4, bufB, x0 - 0xc0, y0 - 0x60, 0, 0);
        g_42a0(p + 4, bufB, x0 - 0xc0, y0, 0, 0);
        g_42a0(p + 4, bufB, x0 - 0xc0, y0 + 0x60, 0, 0);

        ybase = height;
        {
            int next = 0;
            if (*(unsigned char *)text != 0x5f) {
                do {
                    end = next;
                    start = end;
                    w = 0;
                    while (text[end] != 0x0a && text[end] != 0x0d && text[end] != 0) {
                        w += GW(text[end]) + 1;
                        end++;
                    }
                    xpos = (0x140 - w) / 2;
                    for (i = start; i < end; i++) {
                        g_42a0(p + 4, GLYPH(text[i]), xpos, ybase, 0, 0);
                        xpos += GW(text[i]) + 1;
                    }
                    if (start != end)
                        ybase += 0x1e;
                    next = end + 1;
                } while (text[next] != '_');
            }
        }

        remain = height - ybase;
        g_41d0(p + 4);
        if (first == 1) {
            g_4630(p + 4, 1);
            first = 0;
        }

        {
            int pg = (page * 3) << 8;
            char *pp;

            *(unsigned short *)save = *(unsigned short *)(pg + p + 0x7044);
            save[2] = *(unsigned char *)(pg + p + 0x7046);
            pp = p + pg;
            memcpy(pp + 0x7044, pp + 0x7047, 0x17d);
            *(unsigned short *)(pg + p + 0x71c1) = *(unsigned short *)save;
            *(unsigned char *)(pg + p + 0x71c3) = save[2];
            g_3a10(p + 4, p + 0x6ec4 + pg);
        }

        flag = 0;
        if (({ if (LI(0x4e6c) == 1) g_65e80(1, &h1, &h2, &h3, &h4, &h5, &h6); g_85135; }) == 1 ||
            ({
                int v;
                if (LI(0x4e6c) == 1) {
                    g_65e80(1, &h1, &h2, &h3, &h4, &h5, &h6);
                    v = (h5 == 1) ? 1 : g_8516d;
                } else
                    v = g_8516d;
                v;
            }) == 1 ||
            ({ if (LI(0x4e6c) == 1) g_65e80(1, &h1, &h2, &h3, &h4, &h5, &h6); g_85150; }) == 1)
            flag = 1;
        if (flag)
            break;
        height--;
    }
    g_4550(p + 4, 1);
    g_4220(p + 4);
    g_6679c(bufA);
    g_6679c(bufB);
    return 1;
}
