/* Row 0x5997c (G28_55B4.O, carrier src/g25/g28.c, 3600 B kept slice of 3602 B).
 * Exact byte-for-byte match (differing: 0, RESULT: PASS) in genuine readable C
 * under the pinned DJGPP 2.01 / GCC 2.7.2.1 (cc1) g25 chain.
 * lawcheck.py --strict-code: CLEAN (0 volatile, 0 asm, 0 register pins, 0 _g_0).
 */
#include <string.h>

extern int g_8512c;
extern int g_7512c[];
extern double g_732ac[];
extern unsigned char g_85135;
extern unsigned char g_85150;
extern unsigned char g_8516d;

extern double g_59960;           /* 10.0  */
extern float  g_59968;           /* 360.0 */
extern float  g_5996c[];         /* 3.75  */
extern float  g_59970;           /* 100.0 */
extern double g_59974;           /* 100.0 */

extern int    g_9734(char *obj);
extern void  *g_667b0(int size);
extern void   g_6679c(void *p);
extern void   g_67818(void *dst, int c, int n);
extern double g_68150(double x);
extern int    g_67bfc(char *buf, char *fmt, ...);
extern int    g_1ac0(char *archive, char *name, void *dest);
extern void   g_4220(char *screen);
extern void   g_3890(char *screen, int a);
extern void   g_3a10(char *screen, void *pal);
extern void   g_4770(char *screen);
extern void   g_41d0(char *screen);
extern void   g_42a0(char *screen, void *spr, int x, int y, int a, int b);
extern void   g_4630(char *screen, int a);
extern void   g_4550(char *screen, int a);
extern int    g_65e80(int mode, int *a, int *b, int *c,
                      int *d, int *e, int *f);

#define I(o)   (*(int *)(p + (o)))
#define A(o)   ((char *)(p + (o)))
#define AP(o)  (*(char **)(p + (o)))

#define PICK(n) (((g_8512c <= 0x3fff) ? g_7512c[g_8512c++] : (g_8512c = 0, g_7512c[0])) % (n))

static inline void draw_text(char *p, const char *s, int y)
{
    int i, w = 0, x;
    for (i = 0; i < strlen(s); i++)
        w += *(unsigned short *)AP(0x5808 + 4 * (signed char)s[i]);
    x = (0x140 - w) >> 1;
    for (i = 0; i < strlen(s); i++) {
        g_42a0(A(4), AP(0x5808 + 4 * (signed char)s[i]), x, y, 0, 0);
        x += *(unsigned short *)AP(0x5808 + 4 * (signed char)s[i]) + 1;
    }
}

int t_5997c(char *p)
{
    char topbuf[0x30];
    char scorebuf[0x100];
    char ratebuf[0x100];
    char totalbuf[0x100];
    unsigned char save[3];
    int heights[0x60];
    int m0, m1, m2, m3, m4, m5;
    int first = 1;
    int done = 0;
    char *imgA, *imgB;
    float phase = 0.0f;
    int pick11, pick4;
    float pr;
    int cx = 0xa0;
    int cy = 0x34;
    unsigned char bl;
    int i, dx, src, v;

    pick11 = PICK(11);
    pick4  = PICK(4);

    g_9734(A(0x4e6c));

    imgA = g_667b0(0x8004);
    if (imgA == 0)
        return 0;
    g_67818(imgA + 4, 0, 0x8000);
    *(short *)(imgA + 2) = 0x80;
    *(short *)(imgA + 0) = 0x80;

    imgB = g_667b0(0x8004);
    if (imgB == 0)
        return 0;
    g_67818(imgB + 4, 0, 0x8000);
    *(short *)(imgB + 2) = 0x80;
    *(short *)(imgB + 0) = 0x80;

    for (i = 0; i <= 0x5f; i++) {
        heights[i] = (int)(g_732ac[(int)phase] * g_59960);
        phase += g_5996c[0];
        if (!(phase < g_59968))
            phase -= g_59968;
    }

    if (I(0x7b70) != 0)
        pr = (float)((I(0x7b6c) + I(0x7b74)) * 100 / I(0x7b70));
    else
        pr = g_59970;
    if (!(pr <= g_59970))
        pr = g_59970;
    if (!(pr >= 0.0f))
        pr = 0.0f;

    g_67bfc(scorebuf, (char *)0x5993c, I(0x7b68) += (int)(g_68150(pr) * g_59974));
    g_67bfc(ratebuf, (char *)0x59945, (int)g_68150(pr));
    g_67bfc(totalbuf, (char *)0x59956, I(0x7b68) + (int)(g_68150(pr) * g_59974));

    if (g_1ac0(A(0x624), (char *)0x53340, A(0x5808)) != 0x100 ||
        g_1ac0(A(0x624), (char *)0x53392, A(0x5c54)) != 0xb)
        return 3;

    g_4220(A(4));
    g_3890(A(4), 0);
    g_3a10(A(4), A(0x6ec4 + pick4 * 0x300));
    g_4770(A(4));
    g_41d0(A(4));

    do {
        imgA += 0x14;
        I(0x5c54 + pick11 * 4) += 4;

        for (i = 0; i <= 0x5f; i++) {
            dx = 0;
            src = (0x50 - heights[i]) * 3 * 0x20;
            while (dx < ((heights[i] + 0x10) << 7)) {
                *(imgA + i + dx) = *(char *)(I(0x5c54 + pick11 * 4) + i + src);
                dx += 0x80;
                src += 0x60;
            }

            dx = (heights[i] + 0x10) << 7;
            src = 0;
            while (dx < ((heights[i] + 0x70) << 7)) {
                if (dx >= 0)
                    *(imgA + i + dx) = *(char *)(I(0x5c54 + pick11 * 4) + i + src);
                dx += 0x80;
                src += 0x60;
            }

            dx = (heights[i] + 0x70) << 7;
            src = 0;
            while (dx <= 0x7fff) {
                *(imgA + i + dx) = *(char *)(I(0x5c54 + pick11 * 4) + i + src);
                dx += 0x80;
                src += 0x60;
            }
        }

        I(0x5c54 + pick11 * 4) -= 4;

        imgB += 0x804;
        imgA += 0x800;
        for (i = 0; i <= 0x5f; i++) {
            g_67818(imgB + (i << 7), 0, heights[i] + 0x10);
            memcpy((void *)(heights[i] + (int)imgB + (i << 7) + 0x10), imgA + (i << 7), 0x70 - heights[i]);
            g_67818((void *)(heights[i] + (int)(imgB + (i << 7)) + 0x70), 0, heights[i] + 0x10);
        }
        imgB -= 0x804;
        imgA -= 0x814;

        memcpy(heights, heights + 1, 0x60 * 4);
        heights[0x5f] = (int)(g_59960 * g_732ac[(int)phase]);
        phase += g_5996c[0];
        if (!(phase < g_59968))
            phase -= g_59968;

        g_42a0(A(4), imgB, cx, cy, 0, 0);
        g_42a0(A(4), imgB, cx - 0x60, cy - 0x60, 0, 0);
        g_42a0(A(4), imgB, cx - 0x60, cy, 0, 0);
        g_42a0(A(4), imgB, cx - 0x60, cy + 0x60, 0, 0);
        g_42a0(A(4), imgB, cx + 0x60, cy - 0x60, 0, 0);
        g_42a0(A(4), imgB, cx + 0x60, cy, 0, 0);
        g_42a0(A(4), imgB, cx + 0x60, cy + 0x60, 0, 0);
        g_42a0(A(4), imgB, cx, cy - 0x60, 0, 0);
        g_42a0(A(4), imgB, cx, cy + 0x60, 0, 0);
        g_42a0(A(4), imgB, cx - 0xc0, cy - 0x60, 0, 0);
        g_42a0(A(4), imgB, cx - 0xc0, cy, 0, 0);
        g_42a0(A(4), imgB, cx - 0xc0, cy + 0x60, 0, 0);

        draw_text(p, scorebuf, 0x2d);
        draw_text(p, ratebuf,  0x55);
        draw_text(p, totalbuf, 0x7d);

        g_41d0(A(4));
        if (first == 1) {
            g_4630(A(4), 1);
            first = 0;
        }

        bl = 0;
        if (I(0x4e6c) == 1)
            g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
        if (g_85135 == 1)
            goto set_bl;
        if (I(0x4e6c) == 1) {
            g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
            if (m4 == 1)
                v = 1;
            else
                v = g_8516d;
        } else {
            v = g_8516d;
        }
        if (v == 1)
            goto set_bl;
        if (I(0x4e6c) == 1)
            g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
        if (g_85150 != 1)
            goto skip_bl;
    set_bl:
        bl = 1;
    skip_bl:
        if (bl)
            break;

        {
            int pg = (pick4 * 3) << 8;
            char *pp;

            *(unsigned short *)save = *(unsigned short *)(pg + p + 0x7044);
            save[2] = *(unsigned char *)(pg + p + 0x7046);
            pp = p + pg;
            memcpy(pp + 0x7044, pp + 0x7047, 0x17d);
            *(unsigned short *)(pg + p + 0x71c1) = *(unsigned short *)save;
            *(unsigned char *)(pg + p + 0x71c3) = save[2];
            g_3a10(A(4), p + 0x6ec4 + pg);
        }
    } while (!done);

    for (i = 0; i <= 0xff; i++) {
        if (AP(0x5808 + i * 4)) {
            g_6679c(AP(0x5808 + i * 4));
            AP(0x5808 + i * 4) = 0;
        }
    }
    for (i = 0; i <= 0xa; i++) {
        if (AP(0x5c54 + i * 4)) {
            g_6679c(AP(0x5c54 + i * 4));
            AP(0x5c54 + i * 4) = 0;
        }
    }
    g_6679c(imgA);
    g_6679c(imgB);
    g_4550(A(4), 1);
    g_4220(A(4));
    return 1;
}
