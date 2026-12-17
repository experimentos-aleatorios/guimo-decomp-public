/* Row 0x1d024..0x1d104 (224 B = 0xe0, carrier TU src/g64/g64.c).
 *
 * Applies accumulated actor action votes (`f1cc..f1dc`) and resets them:
 * transitions `fa4` from 3->4 when `f1d4 > 0`, calls `g_a750` when `f1cc > 0`,
 * checks `g_a790` / sets `f260` (or resets `fa4` 2->1 and `f260 = 0`) based on
 * `f1d8 > 0`, calls `g_15240` when `f1dc > 0`, calls `g_12a70` when
 * `f1d0 > 0 && fa4 != 3`, and clears `f1cc..f1dc`.  Same vote-application
 * body that appears inlined at the tail of `t_1d114` (`src/g64/g64_1d114.cpp`).
 *
 * Compiled as C++ (`extern "C"` selects pinned cc1plus) under default g64
 * flags, no EXTRA_FLAGS, trailing `__asm__(".align 4")` for the 2-byte
 * inter-function pad (`8d 36`, `lea (%esi),%esi`) at `0x1d102..0x1d104`.
 */
extern "C" {
extern void g_a750(void *);
extern int g_a790(void *);
extern void g_15240(void *);
extern void g_12a70(void *);
}

struct Actor {
    char pad0[0xa4];
    int fa4;
    char pada8[0x124];
    int f1cc;
    int f1d0;
    int f1d4;
    int f1d8;
    int f1dc;
    char pad1e0[0x80];
    int f260;
};

extern "C" void t_1d024(Actor *self)
{
    if (self->f1d4 > 0 && self->fa4 == 3)
        self->fa4 = 4;
    if (self->f1cc > 0)
        g_a750(self);
    if (self->f1d8 > 0) {
        if (g_a790(self) == 0)
            self->f260 = 1;
        else
            self->f260 = 0;
    } else {
        if (self->fa4 == 2)
            self->fa4 = 1;
        self->f260 = 0;
    }
    if (self->f1dc > 0)
        g_15240(self);
    if (self->f1d0 > 0 && self->fa4 != 3)
        g_12a70(self);

    self->f1cc = 0;
    self->f1d0 = 0;
    self->f1d4 = 0;
    self->f1d8 = 0;
    self->f1dc = 0;
}

__asm__(".align 4");
