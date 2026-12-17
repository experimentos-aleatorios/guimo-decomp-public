/* MATCHED -- row 0x9740 (384 B, src/g64/g64.c).
 *
 * Base actor constructor `Actor::Actor(int a1, int a2, int a3, int a4, int a5)`.
 * Compiled as C++ (`extern "C"` selects pinned cc1plus 2.7.2.1) with the
 * default g64 flag chain (no EXTRA_FLAGS).
 *
 * Key structural facts verified against game/guimo.exe 0x9740..0x98c0:
 *   - C++ constructor semantics explain both the vtable store
 *     (`vptr = (void *)0x1aecc` at `+0x1bc`) and the epilogue ordering
 *     (`add $0x4,%esp` for `g_9920(this)` emitted before `mov %edi,%eax`
 *     returning `this`, which plain C / non-constructor `return b;` reverses).
 *   - Trailing `__asm__(".align 4");` reproduces the 7-B 16-B alignment pad
 *     (`8d b4 26 00 00 00 00`, 0x98b9..0x98c0) before the next row.
 */

extern "C" void g_9920(void *b);

struct Actor {
    int f00;
    int f04;
    int f08;
    int f0c;
    int f10;
    int f14;
    char pad18[0xb4 - 0x18];
    int fb4;
    char padb8[0xc0 - 0xb8];
    int fc0;
    int fc4;
    char padc8[0xd4 - 0xc8];
    int fd4;
    char padd8[0xec - 0xd8];
    int fec;
    int ff0;
    int ff4;
    int ff8;
    int ffc;
    int f100;
    int f104;
    int f108;
    int f10c;
    int f110;
    int f114;
    int f118;
    char pad11c[0x160 - 0x11c];
    int f160;
    int f164;
    int f168;
    int f16c;
    int f170;
    int f174;
    int f178;
    int f17c;
    int f180;
    int f184;
    int f188;
    char pad18c[0x1a8 - 0x18c];
    int f1a8;
    int f1ac;
    int f1b0;
    int f1b4;
    int f1b8;
    void *vptr;

    Actor(int a1, int a2, int a3, int a4, int a5);
};

Actor::Actor(int a1, int a2, int a3, int a4, int a5)
{
    vptr = (void *)0x1aecc;
    f04 = a2;
    f08 = a3;
    f0c = a4;
    f10 = a5;
    f14 = a1;
    g_9920(this);
    fb4 = 1;
    ff0 = 0;
    f1a8 = 0;
    fc4 = 0;
    f168 = 0;
    f164 = 0;
    f118 = 0;
    f114 = 0;
    f110 = 0;
    f10c = 0;
    f108 = 0;
    f104 = 0;
    f100 = 0;
    ff8 = 0;
    ffc = 0;
    fd4 = 0;
    fc0 = 0;
    f1b4 = 0;
    f174 = 0;
    f1b0 = 0;
    f1ac = 0;
    f16c = 0;
    f170 = 0;
    f160 = 0;
    fec = 1;
    f1b8 = 1;
    f184 = 0;
    f180 = 0;
    f17c = 0;
    f178 = 0;
    f188 = 0;
}

__asm__(".align 4");
