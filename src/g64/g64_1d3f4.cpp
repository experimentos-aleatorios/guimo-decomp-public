/* Row 0x1d3f4..0x1d5c4 (464 B = 0x1d0, carrier TU src/g64/g64.c).
 *
 * Base actor state initializer called from `ctor_1d624` (`src/g30/g30_1d5c4.cpp`).
 * Resets AI/navigation/combat timers and flags on `Actor *self` and picks an
 * initial direction `f224 = RAND_12C() % 4` using the shared RNG table
 * `g_7512c[g_8512c++]` (wrapping at 0x3fff).
 *
 * Compiled as C++ (`extern "C"` selects pinned cc1plus) under default g64
 * flags (`src/g25/gcc.opt` + B1), no EXTRA_FLAGS, zero asm / zero volatile.
 */
extern "C" {
extern int g_8512c;
extern int g_7512c[];
}

#define RAND_12C() ((g_8512c <= 0x3fff) ? g_7512c[g_8512c++] : (g_8512c = 0, g_7512c[0]))

struct Actor {
    char pad0[0xb4];
    int fb4;
    char padb8[0x108];
    int f1c0;
    char pad1c4[0x8];
    int f1cc;
    int f1d0;
    int f1d4;
    int f1d8;
    int f1dc;
    char pad1e0[0x18];
    int f1f8;
    char pad1fc[0x4];
    int f200;
    int f204;
    char pad208[0x8];
    int f210;
    int f214;
    char pad218[0xc];
    int f224;
    char pad228[0x4];
    int f22c;
    int f230;
    int f234;
    int f238;
    int f23c;
    int f240;
    int f244;
    char pad248[0x4];
    int f24c;
    int f250;
    int f254;
    int f258;
    int f25c;
    int f260;
    int f264;
    int f268;
    int f26c;
    char pad270[0x8];
    int f278;
    int f27c;
    int f280;
    int f284;
    int f288;
    int f28c;
    int f290;
    int f294;
    int f298;
    int f29c;
    int f2a0;
};

extern "C" void t_1d3f4(Actor *self)
{
    self->f1c0 = 0;
    self->fb4 = 1;
    self->f1cc = 0;
    self->f1d0 = 0;
    self->f1d4 = 0;
    self->f1d8 = 0;
    self->f1dc = 0;
    self->f200 = 0;
    self->f204 = 0;
    self->f210 = 0;
    self->f214 = 0;
    self->f224 = RAND_12C() % 4;
    self->f22c = 4;
    self->f230 = 0;
    self->f238 = 0;
    self->f23c = 0;
    self->f1f8 = 0;
    self->f240 = 0;
    self->f244 = 0;
    self->f24c = 1;
    self->f250 = 0;
    self->f234 = 0;
    self->f254 = 0;
    self->f260 = 0;
    self->f258 = 0;
    self->f25c = 0;
    self->f264 = 0;
    self->f268 = 350;
    self->f26c = 0;
    self->f278 = 0;
    self->f27c = 0;
    self->f280 = 0;
    self->f284 = 0;
    self->f288 = 20;
    self->f28c = 4;
    self->f290 = 0;
    self->f294 = 0;
    self->f298 = 0;
    self->f29c = 10;
    self->f2a0 = 0;
}
