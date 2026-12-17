/* Row 0x1cd74..0x1ce24 (176 B = 0xb0, carrier TU src/g64/g64.c).
 *
 * Actor health-tier update helper (same logic inlined into `t_1d114`,
 * `src/g64/g64_1d114.cpp`): decrements panic timer `f2a0` and sets health
 * tier `f218 = 2` while `f2a0 > 0`; otherwise sets `f218 = 0` when
 * `f48 == -1`, `2` when `f48 <= f30 / 3`, `1` when `!(f48 > g_1cd6c * f30)`
 * (`g_1cd6c` = 2.0/3.0 at `0x1cd6c`), and `0` otherwise.
 *
 * Compiled as C++ (`extern "C"` selects pinned cc1plus) under default g64
 * flags, no EXTRA_FLAGS, trailing `__asm__(".align 4")` for the 2-byte
 * inter-function pad (`8d 36`, `lea (%esi),%esi`) at `0x1ce22..0x1ce24`.
 */
extern "C" {
extern double g_1cd6c;
}

struct Actor {
    char pad0[0x30];
    int f30;
    char pad34[0x14];
    int f48;
    char pad4c[0x1cc];
    int f218;
    char pad21c[0x84];
    int f2a0;
};

extern "C" void t_1cd74(Actor *self)
{
    if (self->f2a0 > 0) {
        self->f2a0--;
        self->f218 = 2;
    } else if (self->f48 == -1) {
        self->f218 = 0;
    } else if (self->f48 <= self->f30 / 3) {
        self->f218 = 2;
    } else if (!(self->f48 > g_1cd6c * self->f30)) {
        self->f218 = 1;
    } else {
        self->f218 = 0;
    }
}

__asm__(".align 4");
