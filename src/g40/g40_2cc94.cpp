/* Row 0x2cc98 (636 B, G40_1059.O, src/g40/g40.c) -- exact C++ reconstruction
 * of the 640-B function at true entry 0x2cc94..0x2cf14.
 *
 * Boundary note (verified in game/guimo.exe):
 *   - The function's true entry is 0x2cc94 (referenced by the vtable dword at
 *     .text 0x2e880 = 0x2cc94; nothing references 0x2cc98).
 *   - Its 4-byte prologue head `83 ec 2c 55` (`sub $0x2c,%esp; push %ebp`) at
 *     0x2cc94..0x2cc97 lies at the end of the preceding 20-B layout slice
 *     `0x2cc84..0x2cc98` (`G61_0C7D.O`, probes/bw16_2cc84).
 *   - Row `0x2cc98..0x2cf14` (636 B) is the remaining 623-B function body
 *     (`0x2cc98..0x2cf06`, starting at `push %edi; push %esi; push %ebx;
 *     mov 0x40(%esp),%ebp` and returning via `pop %ebx; pop %esi; pop %edi;
 *     pop %ebp; add $0x2c,%esp; ret`) plus the 13-B `.align 4` inter-function
 *     pad (`0x2cf07..0x2cf13`: `lea 0x0(%esi),%esi; lea 0x0(%esi,%eiz,1),%esi`)
 *     before `_t_2cf14` at `0x2cf14`.
 *
 * Compiled with pinned cc1plus 2.7.2.1 (`--tu g40`), this source produces:
 *   - built[0:4]   == target 0x2cc94..0x2cc98 (4/4 B, 0 differing)
 *   - built[4:640] == target 0x2cc98..0x2cf14 (636/636 B, 0 differing)
 *   - built[0:640] == target 0x2cc94..0x2cf14 (640/640 B, 0 differing)
 *   - lawcheck.py --strict-code: volatile=0 asm=0 asm_data=0 register_asm=0
 *     _g_0=0 byte_blob=0 -> CLEAN
 */
extern "C" {
int g_9940(void *);
void g_165f0(void *, int);
void g_4be20(void *, void *);
void *g_667c0(int);
void g_9740(void *, int, int, int, int, int);
void g_2d9b4(void *);
void g_49840(void *, void *, int, int, int);
void g_2cc80(void);
}

struct pad4_2cc98 {
    unsigned char f1f4, f1f5, f1f6, f1f7;
};

struct bank_2cc98 {
    char pad[0x1f4];
    struct pad4_2cc98 p[1];
};

typedef struct base base_t;
struct base {
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
    int f14;
    int f18;
    base_t *f1c;
    int f20;
    int r24[7];
    int f40;
    int f44;
    int r48[5];
    int *p5c;
    struct bank_2cc98 *b60;
    int f64;
    int frame68;
    int r6c[14];
    int a4;
    int ra8[8];
    unsigned char fc8;
    unsigned char fc9;
    char rca[0xe2];
    int f1ac;
    int f1b0;
    int f1b4;
    int f1b8;
    int f1bc;
    int f1c0;
    int f1c4;

    inline void get_bbox(int &x0, int &y0, int &x1, int &y1) {
        x0 = (b60->p[frame68].f1f5 << 7) + f40;
        y0 = ((b60->p[frame68].f1f6 + f1ac) << 7) + f44;
        int w = fc8;
        int r = b60->p[frame68].f1f4 + 1;
        x1 = ((w - r) << 7) + f40;
        int h = fc9;
        int b = b60->p[frame68].f1f7 + 1;
        y1 = ((h - b) << 7) + f44;
    }
};

static inline void finish_2d9b4(base_t *c) {
    c->f1bc = 0x2e034;
    g_2d9b4(c);
}

static inline base_t *ctor_2d9b4(void *c, int a1, int a2, int a3, int a4, int a5) {
    g_9740(c, a1, a2, a3, a4, a5);
    finish_2d9b4((base_t *)c);
    return (base_t *)c;
}

extern "C" int t_2cc98(base_t *b)
{
    int x1, y1, x2, y2;

    if (!g_9940(b))
        return 0;

    b->f1c->get_bbox(x1, y1, x2, y2);

    b->f40 = ((unsigned)(x1 + x2) >> 1) - (b->fc8 << 6);
    b->f44 = ((unsigned)(y1 + y2) >> 1) - (b->fc9 << 6);

    if (b->a4 == 6)
        return 1;

    if (b->f1c0 == 1) {
        b->f1c0 = 0;
        if (b->f1c->f1b4 == 0) {
            b->f1c->f1b4 = 400;
        } else {
            b->f1c->f1b4 += 400;
            b->a4 = 6;
        }
        base_t *n = ctor_2d9b4(g_667c0(0x1c0), b->f14, b->f4, b->f8, b->fc, b->f10);
        n->f1c = b;
        g_49840((void *)b->f14, n, (unsigned short)((unsigned)b->f40 >> 7),
                (unsigned short)((unsigned)b->f44 >> 7), 3);
    }

    if (b->f1c->f1b4 == 0) {
        g_165f0(b, b->p5c[2]);
        b->a4 = 6;
    }

    if (b->f1c->f1b4 <= 99 && b->f1c->f1b4 % 25 == 0) {
        g_165f0(b, b->p5c[0]);
        if (b->f1c4 == 0) {
            b->f1c4 = 1;
            if (b->f20 == 0)
                g_4be20((void *)b->f14, (void *)g_2cc80);
        }
    }

    if (b->f1c->a4 == 6)
        b->a4 = 6;

    return 1;
}

extern "C" void t_2cf14(void)
{
}
