/* Readable C++ reconstruction of row 0x4a8f0 (256-B slice 0x4a8f0..0x4a9f0,
 * carrier src/g64/g64.c): scale end-of-level score/stats counters by difficulty
 * mode (`w->f1f5e8->mode`) and copy summary fields into output struct `s`.
 *
 * Compiled with pinned GCC 2.7.2.1 cc1plus (`extern "C"`) and default `--tu g64`
 * flags (no EXTRA_FLAGS).  Zero volatile, zero inline-asm barriers, zero
 * register pins, zero `_g_0`.  Trailing `__asm__(".align 4");` reproduces the
 * 1-B `nop` tail pad (`0x4a9ef`) that originally aligned the following function
 * in the carrier TU.
 */

struct Cfg {
    char pad0[0x14];
    int mode;           /* 0x14 */
};

struct World {
    char pad0[0x1f5e8];
    Cfg *f1f5e8;        /* 0x1f5e8 */
    char pad1[0x1f650 - 0x1f5ec];
    int f1f650;         /* 0x1f650 */
    char pad2[0x1f66c - 0x1f654];
    int f1f66c;         /* 0x1f66c */
    int f1f670;         /* 0x1f670 */
    int f1f674;         /* 0x1f674 */
};

struct Stats {
    char pad0[0x08];
    int f08;            /* 0x08 */
    int f0c;            /* 0x0c */
    int f10;            /* 0x10 */
    int f14;            /* 0x14 */
};

extern "C" void t_4a8f0(World *w, Stats *s)
{
    switch (w->f1f5e8->mode) {
    case 2:
        w->f1f650 <<= 1;
        w->f1f66c = (w->f1f66c + w->f1f66c) * 10;
        w->f1f670 = (w->f1f670 + w->f1f670) * 10;
        break;
    case 3:
        w->f1f650 <<= 2;
        w->f1f66c = (w->f1f66c << 2) * 10;
        w->f1f670 = (w->f1f670 << 2) * 10;
        break;
    case 0:
    case 1:
        w->f1f66c *= 10;
        w->f1f670 *= 10;
        break;
    }
    s->f08 = w->f1f650;
    s->f0c = w->f1f650 - w->f1f674;
    s->f10 = w->f1f66c;
    s->f14 = w->f1f670;
}

__asm__(".align 4");
