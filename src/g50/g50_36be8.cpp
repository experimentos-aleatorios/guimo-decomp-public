/* Recovered readable C++ source for row 0x36be8 (G50_1180.O, 368 B).
 *
 * The four message literals (0x36bb3 / 0x36bba / 0x36bc8 / 0x36bd6) sit before
 * the row start in .text, so the target passes them as un-relocated immediates.
 * _pad_36d58 follows t_36be8 so cc1plus emits the 15-B .align 4 tail pad
 * (0x36d49..0x36d57: jmp 0x36d58 + 13 NOPs) inside G5E_0000.O.
 */

struct Sub2_36be8 {
    char pad00[0x20];
    int f20;
    char pad24[0x174 - 0x24];
    int f174;
};

struct Sub_36be8 {
    char pad00[0x1708];
    int f1708;
};

struct Obj_36be8 {
    char pad00[0x14];
    Sub_36be8 *f14;
    char pad18[0x5c - 0x18];
    int *f5c;
    char pad60[0x64 - 0x60];
    int f64;
    char pad68[0xa4 - 0x68];
    int fa4;
    char padA8[0xac - 0xa8];
    Sub2_36be8 *fac;
    char padb0[0x1c0 - 0xb0];
    int f1c0;
};

extern "C" int g_150c0(void *);
extern "C" void g_9900(void *, int, void *);
extern "C" void g_4be20(void *, void *);
extern "C" void g_165f0(void *, int);
extern "C" int t_36be8(Obj_36be8 *b);
extern "C" void _pad_36d58(void);

extern "C" int t_36be8(Obj_36be8 *b)
{
    b->f64 = b->fa4;
    if (b->fa4 > 3)
        return 1;
    if (b->f1c0 != 1) {
        if (g_150c0(b) == 1) {
            if (b->fac->f20 != 0)
                return 1;
            switch (b->fa4) {
            case 0: g_9900(b, 0xb, b->fac); break;
            case 1: g_9900(b, 0xc, b->fac); break;
            case 2: g_9900(b, 0xd, b->fac); break;
            case 3: g_9900(b, 0xe, b->fac); break;
            }
            switch (b->f14->f1708) {
            case 1: g_4be20(b->f14, (void *)0x36bb3); break;
            case 2: g_4be20(b->f14, (void *)0x36bba); break;
            case 3: g_4be20(b->f14, (void *)0x36bc8); break;
            case 4: g_4be20(b->f14, (void *)0x36bd6); break;
            }
            g_165f0(b, *b->f5c);
            b->fac->f174 = 0xc8;
            return 0;
        }
    } else {
        b->f1c0 = 0;
    }
    return 1;
}

extern "C" void _pad_36d58(void) {}
