/* MATCHED -- row 0x16780 (g64_16780, 304 B, carrier src/g64/g64.c).
 *
 * Three-mode state/animation stepper `t_16780(p, mode)` on actor record `p`:
 *   mode 0: if active (ff0 == 1), tear down via t_16780(p, 2); if ff0 != 0
 *           return 0; otherwise arm state (ff0 = 1), double f54, set fa4 = 3,
 *           copy f54 to faa, and step via t_16780(p, 1).
 *   mode 2: clear ff0, halve f54 when (f54 >> 1) != 0, and clear ffc/ff8.
 *   mode 1: clear ffc/ff8, call g_12a70(p) when fa4 == 3, and when fa4 == 4
 *           and !g_11b60(p) tear down via t_16780(p, 2); otherwise set
 *           ffc = ff8 = 1.
 *
 * Compiled with the pinned G64 C chain (plain C / cc1 2.7.2.1, default flags,
 * no EXTRA_FLAGS). Trailing `__asm__(".align 4")` reproduces the 5-byte
 * inter-function alignment pad (`0x168ab..0x168b0`).
 */

extern void g_12a70(void *);
extern int g_11b60(void *);

struct S {
    unsigned char pad0[0x54];
    unsigned short f54;
    unsigned char pad56[0xa4 - 0x56];
    int fa4;
    unsigned char padA8[0xaa - 0xa8];
    unsigned short faa;
    unsigned char padAC[0xf0 - 0xac];
    int ff0;
    unsigned char padF4[0xf8 - 0xf4];
    int ff8;
    int ffc;
};

int t_16780(struct S *p, int mode)
{
    switch (mode) {
    case 0:
        if (p->ff0 == 1)
            t_16780(p, 2);
        if (p->ff0 != 0)
            return 0;
        p->ff0 = 1;
        p->f54 <<= 1;
        p->fa4 = 3;
        p->faa = p->f54;
        t_16780(p, 1);
        break;
    case 2:
        p->ff0 = 0;
        if (p->f54 >> 1)
            p->f54 >>= 1;
        p->ffc = 0;
        p->ff8 = 0;
        break;
    case 1:
        p->ffc = 0;
        p->ff8 = 0;
        if (p->fa4 == 3)
            g_12a70(p);
        if (p->fa4 == 4 && !g_11b60(p)) {
            t_16780(p, 2);
            break;
        }
        p->ffc = 1;
        p->ff8 = 1;
        break;
    }
    return 1;
}

__asm__(".align 4");
