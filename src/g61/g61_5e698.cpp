/* Row 0x5e698..0x5e9eb (852 B = 0x354) -- Object A of slice 0x5e698..0x5ecbc.
 *
 * Original TU #1 (`detect.o` tail, 0 mod 16 anchored at 0x5e368 / 0x5e698):
 *   0x5e698  t_5e698  -- Sound Blaster detect + BLASTER env parse (624 B)
 *   0x5e908  l_5e908  -- DMA channel override (32 B)
 *   0x5e928  l_5e928  -- DPMI lock_end marker (16 B)
 *   0x5e938  l_5e938  -- IRQ 10 detect handler (48 B)
 *   0x5e968  l_5e968  -- IRQ 7 detect handler (32 B)
 *   0x5e988  l_5e988  -- IRQ 5 detect handler (32 B)
 *   0x5e9a8  l_5e9a8  -- IRQ 3 detect handler (32 B)
 *   0x5e9c8  l_5e9c8  -- IRQ 2 detect handler (32 B)
 *   0x5e9e8  l_5e9e8  -- DPMI lock_start marker + 3-B COFF pad `8d 76 00` (4 B)
 *
 * Exact byte-for-byte match (852/852 B, differing: 0 unmasked & call-masked,
 * 0 B tail) under default g61 C++ flags (`src/g25/gcc.opt` + B1).
 * Zero EXTRA_FLAGS, zero __asm__, zero -Wall warnings, lawcheck --strict-code CLEAN.
 */
#include <pc.h>

extern "C" {

extern int g_6a3ac(void *);
extern int g_67c3c(void *, int);
extern void g_6a408(int);
extern int g_6a430(int, int);
extern void g_6a458(int, const char *, void *);
extern int g_5de90(void);
extern int g_5e368(void);

extern int g_86c14;
extern int g_86c18;
extern unsigned short g_8528c;
extern unsigned short g_8528e;
extern unsigned short g_85290;
extern unsigned short g_85292;
extern int g_85294;
extern int g_85298;
extern short g_8527c[];
extern int g_85278;

int t_5e698(void)
{
    int ret;
    int x;
    int i;
    int r;
    short buf;

    g_86c14 = g_6a3ac((void *)0x5e688);
    if (g_67c3c((void *)0x8528c, 0x14))
        return 1;
    if (g_86c14) {
        g_6a408(g_86c14);
        r = g_6a430(g_86c14, 'A');
        if (r) {
            r++;
            g_6a458(r, (const char *)0x5e690, &buf);
            if (buf == 0x210 || buf == 0x220 || buf == 0x230 || buf == 0x240 ||
                buf == 0x250 || buf == 0x260 || buf == 0x280) {
                g_8528c = buf + 6;
                g_8528e = buf + 10;
                g_85290 = buf + 12;
                g_85292 = buf + 14;
                r = g_6a430(g_86c14, 'I');
                if (r) {
                    r++;
                    g_6a458(r, (const char *)0x5e694, &g_85294);
                    if (g_85294 == 2 || g_85294 == 3 || g_85294 == 5 ||
                        g_85294 == 7 || g_85294 == 10) {
                        r = g_6a430(g_86c14, 'D');
                        if (r) {
                            r++;
                            g_6a458(r, (const char *)0x5e694, &g_85298);
                            if (g_85298 == 0 || g_85298 == 1 || g_85298 == 3) {
                                if (g_5de90()) {
                                    if (g_85294 == g_5e368())
                                        x = 0;
                                    else
                                        x = 4;
                                } else
                                    return 3;
                            } else
                                return 5;
                        } else
                            return 2;
                    } else
                        return 4;
                } else
                    return 2;
            } else
                return 3;
        } else
            return 2;
    } else {
        ret = 1;
        for (i = 0; i <= 6; i++) {
            g_8528c = g_8527c[i] + 6;
            g_8528e = g_8527c[i] + 10;
            g_85290 = g_8527c[i] + 12;
            g_85292 = g_8527c[i] + 14;
            if (g_5de90()) {
                i = 7;
                g_85294 = g_5e368();
                if (g_85294) {
                    if (!g_85278)
                        g_85298 = 1;
                    ret = 0;
                }
            }
        }
        x = ret;
    }
    return x;
}

void l_5e908(int level)
{
    g_85298 = level;
    g_85278 = 1;
}

void l_5e928(void)
{
}

void l_5e938(void)
{
    g_86c18 = 10;
    inportb(g_85292);
    outportb(0x20, 0x20);
    outportb(0xa0, 0x20);
}

void l_5e968(void)
{
    g_86c18 = 7;
    inportb(g_85292);
    outportb(0x20, 0x20);
}

void l_5e988(void)
{
    g_86c18 = 5;
    inportb(g_85292);
    outportb(0x20, 0x20);
}

void l_5e9a8(void)
{
    g_86c18 = 3;
    inportb(g_85292);
    outportb(0x20, 0x20);
}

void l_5e9c8(void)
{
    g_86c18 = 2;
    inportb(g_85292);
    outportb(0x20, 0x20);
}

void l_5e9e8(void)
{
}

}
