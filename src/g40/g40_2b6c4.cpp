/* Row 0x2b6c8 (972 B, G40_0C9C.O, src/g40/g40.c) -- exact C++ reconstruction
 * of the 976-B function at true entry 0x2b6c4..0x2ba94.
 *
 * Boundary note (verified in game/guimo.exe and src/g61/g61.c:823-831):
 *   - The function's true entry is 0x2b6c4 (referenced by the vtable dword at
 *     .text 0x2e110 = 0x2b6c4; nothing references 0x2b6c8).
 *   - Its 4-byte prologue head `83 ec 18 55` (`sub $0x18,%esp; push %ebp`) at
 *     0x2b6c4..0x2b6c7 lies at the end of the preceding 52-B layout slice
 *     `0x2b694..0x2b6c8` (`G61_0C49.O`, `src/g61/g61.c:828-831`).
 *   - Row `0x2b6c8..0x2ba94` (972 B) is the remaining 968-B function body
 *     (`0x2b6c8..0x2ba8f`, starting at `push %edi; push %esi; push %ebx;
 *     mov 0x2c(%esp),%ebp` and returning via `pop %ebx; pop %esi; pop %edi;
 *     pop %ebp; add $0x18,%esp; ret`) plus the 4-B `.align 4` inter-function
 *     pad (`0x2ba90..0x2ba93`: `lea 0x0(%esi,%eiz,1),%esi`) before `_t_2ba94`.
 *
 * Compiled with pinned cc1plus 2.7.2.1 (`--tu g40`), this source produces:
 *   - built[0:4]   == target 0x2b6c4..0x2b6c8 (4/4 B, 0 differing)
 *   - built[4:976] == target 0x2b6c8..0x2ba94 (972/972 B, 0 differing)
 *   - built[0:976] == target 0x2b6c4..0x2ba94 (976/976 B, 0 differing)
 *   - lawcheck.py --strict-code: volatile=0 asm=0 asm_data=0 register_asm=0
 *     _g_0=0 byte_blob=0 -> CLEAN (no `(void)&` hacks)
 */
extern "C" {
int g_150c0(void *);
int g_98c0(void *, int);
void g_5daf0(int, int);
void g_4be20(void *, const char *);
void *g_667c0(int);
void g_9740(void *, void *, int, int, int, int);
void g_36ae8(void *);
void g_49840(void *, void *, int, int, int);
void g_165f0(void *, void *);
void g_9900(void *, int, void *);

extern const char g_2b68c[];
extern const char g_2b699[];
extern const char g_2b6a7[];
}

struct World {
    char pad0[0x1708];
    int f1708;
    char pad170c[0x1f630 - 0x170c];
    int f1f630;
};

struct Sub {
    char pad0[0x20];
    int f20;
    char pad24[0x80];
    int fa4;
};

struct Thing {
    char pad0[0x4];
    int f4;
    int f8;
    int fc;
    int f10;
    World *f14;
    char pad18[0x28];
    unsigned int f40;
    unsigned int f44;
    char pad48[0x14];
    void **f5c;
    char pad60[0x44];
    int fa4;
    int fa8;
    Sub *fac;
    char padb0[0x10c];
    int f1bc;
    int f1c0;
};

static inline void finish_36ae8(Thing *c) {
    c->f1bc = 0x36fc8;
    g_36ae8(c);
}

static inline Thing *ctor_36ae8(void *c, World *a1, int a2, int a3, int a4, int a5) {
    g_9740(c, a1, a2, a3, a4, a5);
    finish_36ae8((Thing *)c);
    return (Thing *)c;
}

extern "C" int t_2b6c8(Thing *b)
{
    int flags[4];
    int i;
    int any;

    if (g_150c0(b) == 1) {
        switch (b->f14->f1f630) {
        case 1:
            if (b->fac->f20 == 0) {
                g_5daf0(b->f10, 0x70);
                g_4be20(b->f14, g_2b68c);
                return 0;
            }
            break;
        case 3:
            if (b->fac->f20 == 0) {
                if (g_98c0(b->fac, 0xb) == 1) {
                    g_5daf0(b->f10, 0x5f);
                    g_4be20(b->f14, g_2b699);
                } else {
                    b->fac->fa4 = 6;
                }
                return 0;
            } else if (b->fac->f20 == 5) {
                b->fac->fa4 = 6;
            }
            break;
        case 4:
            if (b->fac->f20 == 0) {
                for (i = 3; i >= 0; i--)
                    flags[i] = 0;
                if (g_98c0(b->fac, 0xb) == 1)
                    flags[0] = 1;
                if (g_98c0(b->fac, 0xc) == 1)
                    flags[1] = 1;
                if (g_98c0(b->fac, 0xd) == 1)
                    flags[2] = 1;
                if (g_98c0(b->fac, 0xe) == 1)
                    flags[3] = 1;
                any = 0;
                for (i = 0; i < 4; i++) {
                    if (flags[i] != 1)
                        continue;
                    any = 1;
                    Thing *obj = ctor_36ae8(g_667c0(0x1c4), b->f14, b->f4, b->f8, b->fc, b->f10);
                    switch (i) {
                    case 0:
                        g_49840(b->f14, obj,
                                (unsigned short)((b->f40 >> 7) + 0x21),
                                (unsigned short)((b->f44 >> 7) + 1),
                                3);
                        obj->fa4 = 4;
                        b->f1c0++;
                        b->f14->f1708--;
                        break;
                    case 1:
                        g_49840(b->f14, obj,
                                (unsigned short)((b->f40 >> 7) + 0x21),
                                (unsigned short)((b->f44 >> 7) + 0x11),
                                3);
                        obj->fa4 = 5;
                        b->f1c0++;
                        b->f14->f1708--;
                        break;
                    case 2:
                        g_49840(b->f14, obj,
                                (unsigned short)((b->f40 >> 7) + 0x31),
                                (unsigned short)((b->f44 >> 7) + 1),
                                3);
                        obj->fa4 = 6;
                        b->f1c0++;
                        b->f14->f1708--;
                        break;
                    case 3:
                        g_49840(b->f14, obj,
                                (unsigned short)((b->f40 >> 7) + 0x31),
                                (unsigned short)((b->f44 >> 7) + 0x11),
                                3);
                        obj->fa4 = 7;
                        b->f1c0++;
                        b->f14->f1708--;
                        break;
                    }
                }
                if (any == 1)
                    g_165f0(b, *b->f5c);
                if (b->f1c0 == 4) {
                    g_9900(b, 0xf, b->fac);
                    g_4be20(b->f14, g_2b6a7);
                }
            }
            break;
        }
    }
    return 1;
}

extern "C" void t_2ba94(void)
{
}
