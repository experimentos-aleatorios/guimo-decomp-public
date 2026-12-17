/* Row 0x57c4c (G28_394A.O, carrier src/g25/g28.c, 4712 B kept slice of 4715 B).
 * Exact byte-for-byte match (differing: 0, RESULT: PASS) in genuine readable C
 * under the pinned DJGPP 2.01 / GCC 2.7.2.1 (cc1) g25 chain.
 * lawcheck.py --strict-code: CLEAN (0 volatile, 0 asm, 0 register pins, 0 _g_0).
 *
 * High-score / name-entry screen: picks a plasma frame and palette tile from
 * the scrolling table, checks whether the player's score enters the top 6,
 * loads sound effects, shifts lower records down, allocates two 128x128 sprite
 * buffers, initializes the 96-column sine height field, loads WATPLASM.SPB and
 * JACKFONT.SPB, runs the per-frame plasma / 12-tile blit / centered text /
 * palette-rotate / keyboard name-entry loop, saves GUIMO.SET, and tears down.
 */
#include <string.h>

extern int g_8512c;
extern int g_7512c[];
extern char g_4c01c[];
extern double g_732ac[];
extern double g_57c30;      /* 10.0  */
extern float g_57c38;       /* 360.0 */
extern float g_57c3c[];     /* 3.75  */

extern int   g_1ac0(char *archive, char *name, void *dest);
extern int   g_2e30(char *archive, char *name, void *data, int a, int b, int size);
extern void  g_42a0(char *screen, void *spr, int x, int y, int a, int b);
extern void  g_41d0(char *screen);
extern void  g_4220(char *screen);
extern void  g_3890(char *screen, int a);
extern void  g_3a10(char *screen, void *pal);
extern void  g_4550(char *screen, int a);
extern void  g_4630(char *screen, int a);
extern void  g_4770(char *screen);
extern int   g_9734(char *obj);
extern int   g_9234(char *obj);
extern int   g_91e4(char *obj);
extern int   g_687e4(void);
extern int   g_68784(void);
extern int   g_67bfc(char *buf, char *fmt, ...);
extern int   g_674ac(char *a, char *b);
extern char *g_67484(char *dst, char *src);
extern char *g_6810c(char *dst, char *src);
extern int   g_5de50(char *snd);
extern int   g_5db00(char *snd, int id, char *name);
extern int   g_5dc70(char *snd, int id, int a, int b);
extern int   g_5ddd0(char *snd, int id);
extern int   g_5de40(char *snd);
extern void *g_667b0(int size);
extern void  g_6679c(void *p);
extern void  g_67818(void *dst, int c, int n);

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

void t_57c4c(char *p)
{
    char sbuf[32];
    char name[32];
    char disp[32];
    unsigned char save[3];
    int heights[0x60];
    int found = 0;
    int slot, s0, off, s1;
    unsigned char lastkey = 0;
    unsigned char key = 0;
    int first = 1;
    int exitnow = 0;
    char *img1, *img2;
    float phase = 0.0f;
    int pick11, pick4;
    int snd1, snd2;
    int cx = 0xa0;
    int cy = 0x34;
    int i, dx, src;

    pick11 = PICK(11);
    pick4 = PICK(4);

    {
        int hi, off;
        slot = 0;
        hi = I(0x7b68);
        off = 0;
        for (; slot <= 5; off += 16, slot++)
            if (*(int *)(off + p + 0x7af0) <= hi) {
                found = 1;
                break;
            }
    }
    if (!found)
        return;
    if (I(0x7b68) <= 0)
        return;

    snd1 = -1;
    snd2 = -1;
    snd1 = g_5de50(A(0x4e8c));
    if (snd1 != -1) {
        if (g_5db00(A(0x4e8c), snd1, (char *)0x57bea) != 1)
            snd1 = -1;
    }
    snd2 = g_5de50(A(0x4e8c));
    if (snd2 != -1) {
        if (g_5db00(A(0x4e8c), snd2, (char *)0x57bf5) != 1)
            snd2 = -1;
    }

    for (s0 = 5; s0 > slot; s0--) {
        off = s0 << 4;
        s1 = s0 - 1;
        *(int *)((off + p) + 0x7af0) = *(int *)(((s1 << 4) + p) + 0x7af0);
        g_67484(A(0x7ae4 + off), A(0x7ae4 + off - 16));
    }
    s0 = slot;

    g_9734(A(0x4e6c));

    img1 = g_667b0(0x8004);
    if (img1 == 0) {
        g_5de40(A(0x4e8c));
        if (snd1 != -1)
            g_5ddd0(A(0x4e8c), snd1);
        if (snd2 != -1)
            g_5ddd0(A(0x4e8c), snd2);
        return;
    }
    g_67818(img1 + 4, 0, 0x8000);
    *(short *)(img1 + 2) = 0x80;
    *(short *)(img1 + 0) = 0x80;

    img2 = g_667b0(0x8004);
    if (img2 == 0) {
        g_5de40(A(0x4e8c));
        if (snd1 != -1)
            g_5ddd0(A(0x4e8c), snd1);
        if (snd2 != -1)
            g_5ddd0(A(0x4e8c), snd2);
        g_6679c(img1);
        return;
    }
    g_67818(img2 + 4, 0, 0x8000);
    *(short *)(img2 + 2) = 0x80;
    *(short *)(img2 + 0) = 0x80;

    for (i = 0; i <= 0x5f; i++) {
        heights[i] = (int)(g_732ac[(int)phase] * g_57c30);
        phase += g_57c3c[0];
        if (!(phase < g_57c38))
            phase -= g_57c38;
    }

    g_1ac0(A(0x624), (char *)0x53392, A(0x5c54));   /* WATPLASM.SPB */
    g_1ac0(A(0x624), (char *)0x53340, A(0x5808));   /* JACKFONT.SPB */
    g_4220(A(4));
    g_3890(A(4), 0);
    g_3a10(A(4), A(0x6ec4 + pick4 * 0x300));
    g_4770(A(4));
    g_41d0(A(4));
    g_67bfc(sbuf, (char *)0x57c01, I(0x7b68));
    name[0] = *(char *)0x57c04;
    g_9234(A(0x4e6c));

    for (;;) {
        img1 += 0x14;
        I(0x5c54 + pick11 * 4) += 4;

        for (i = 0; i <= 0x5f; i++) {
            dx = 0;
            src = (0x50 - heights[i]) * 3 * 0x20;
            while (dx < ((heights[i] + 0x10) << 7)) {
                *(img1 + i + dx) = *(char *)(I(0x5c54 + pick11 * 4) + i + src);
                dx += 0x80;
                src += 0x60;
            }

            dx = (heights[i] + 0x10) << 7;
            src = 0;
            while (dx < ((heights[i] + 0x70) << 7)) {
                if (dx >= 0)
                    *(img1 + i + dx) = *(char *)(I(0x5c54 + pick11 * 4) + i + src);
                dx += 0x80;
                src += 0x60;
            }

            dx = (heights[i] + 0x70) << 7;
            src = 0;
            while (dx <= 0x7fff) {
                *(img1 + i + dx) = *(char *)(I(0x5c54 + pick11 * 4) + i + src);
                dx += 0x80;
                src += 0x60;
            }
        }

        I(0x5c54 + pick11 * 4) -= 4;

        img2 += 0x804;
        img1 += 0x800;
        for (i = 0; i <= 0x5f; i++) {
            g_67818(img2 + (i << 7), 0, heights[i] + 0x10);
            memcpy((void *)(heights[i] + (int)img2 + (i << 7) + 0x10), img1 + (i << 7), 0x70 - heights[i]);
            g_67818((void *)(heights[i] + (int)(img2 + (i << 7)) + 0x70), 0, heights[i] + 0x10);
        }
        img2 -= 0x804;
        img1 -= 0x814;

        memcpy(heights, heights + 1, 0x60 * 4);
        heights[0x5f] = (int)(g_57c30 * g_732ac[(int)phase]);
        phase += g_57c3c[0];
        if (!(phase < g_57c38))
            phase -= g_57c38;

        g_42a0(A(4), img2, cx, cy, 0, 0);
        g_42a0(A(4), img2, cx - 0x60, cy - 0x60, 0, 0);
        g_42a0(A(4), img2, cx - 0x60, cy, 0, 0);
        g_42a0(A(4), img2, cx - 0x60, cy + 0x60, 0, 0);
        g_42a0(A(4), img2, cx + 0x60, cy - 0x60, 0, 0);
        g_42a0(A(4), img2, cx + 0x60, cy, 0, 0);
        g_42a0(A(4), img2, cx + 0x60, cy + 0x60, 0, 0);
        g_42a0(A(4), img2, cx, cy - 0x60, 0, 0);
        g_42a0(A(4), img2, cx, cy + 0x60, 0, 0);
        g_42a0(A(4), img2, cx - 0xc0, cy - 0x60, 0, 0);
        g_42a0(A(4), img2, cx - 0xc0, cy, 0, 0);
        g_42a0(A(4), img2, cx - 0xc0, cy + 0x60, 0, 0);

        draw_text(p, (char *)0x57c05, 0x14);   /* "Your Score:"      */
        draw_text(p, sbuf, 0x32);              /* the score digits   */
        draw_text(p, (char *)0x57c11, 0x64);   /* "Enter your name!" */

        g_67484(disp, name);
        if (strlen(disp) <= 9)
            g_6810c(disp, (char *)0x57c22);    /* "_"                */
        draw_text(p, disp, 0x82);

        g_41d0(A(4));
        if (first == 1) {
            first = 0;
            g_4630(A(4), 1);
        }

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

        if (g_687e4())
            key = (unsigned char)g_68784();
        if ((key >= 'a' && key <= 'z')
            || (key >= 'A' && key <= 'Z')
            || (key >= '0' && key <= '9')
            || key == ' ' || key == 0x0d || key == 0x08 || key == 0x1b
                 || key == 0x21 || key == '.' || key == '?'
                 || key == '#' || key == '$' || key == '@' || key == '%'
                 || key == '/' || key == '+' || key == '-' || key == '<'
                 || key == '>' || key == ':' || key == ';' || key == ','
                 || key == '|' || key == '[' || key == ']' || key == '{'
                 || key == '}' || key == '&' || key == '*' || key == '('
                 || key == ')' || key == '\\')
            lastkey = key;

        if (lastkey == 0x1b) {
            g_5dc70(A(0x4e8c), snd2, 0, 0x64);
            *(int *)name = *(int *)0x57c24;
            *(int *)(name + 4) = *(int *)0x57c28;
            *(short *)(name + 8) = *(short *)0x57c2c;
            goto save;
        }
        if (lastkey == 0x0d) {
            if (g_674ac(name, (char *)0x57c04) != 0) {
                g_5dc70(A(0x4e8c), snd2, 0, 0x64);
                exitnow = 1;
            }
        }
        if (lastkey == 0x08) {
            if (strlen(name) > 0) {
                name[strlen(name) - 1] = 0;
                g_5dc70(A(0x4e8c), snd2, 0, 0x64);
            }
        } else if (lastkey != 0) {
            if (strlen(name) <= 9) {
                g_4c01c[0] = lastkey;
                g_6810c(name, g_4c01c);
                g_5dc70(A(0x4e8c), snd1, 0, 0x64);
            }
        }
        key = 0;
        lastkey = 0;
        if (!exitnow)
            continue;
        break;
    }

save:
    g_91e4(A(0x4e6c));
    g_67484(A(0x7ae4 + s0 * 16), name);
    *(int *)((s0 << 4) + p + 0x7af0) = I(0x7b68);
    g_2e30(A(0x624), (char *)0x530fb, A(0x7ac8), 0, 0, 0x98);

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
    g_6679c(img1);
    g_6679c(img2);
    g_5de40(A(0x4e8c));
    if (snd1 != -1)
        g_5ddd0(A(0x4e8c), snd1);
    if (snd2 != -1)
        g_5ddd0(A(0x4e8c), snd2);
    g_4550(A(4), 1);
    g_4220(A(4));
    g_3890(A(4), 0);
    g_41d0(A(4));
}
