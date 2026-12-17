/* EXTRA_FLAGS: -malign-functions=4 */
/* MATCHED -- row 0x3952c (556-B slice 0x3952c..0x39758; full 1328-B function
 * 0x3952c..0x39a5c also 0/1328 differing).
 *
 * VERIFIED with the pinned toolchain:
 *   python3 probes/team_20261114-075309-eff8_3952c/screen.py \
 *       --src probes/team_20261114-075309-eff8_3952c/READABLE.c
 *   -> object .text 1328 B; 772 B section-alignment tail ignored
 *      built 556 B target 556 B; compared 556 B after call-mask,
 *      0 DIR32 reloc(s) applied, differing: 0
 *      RESULT: PASS
 *   python3 tools/sem/lawcheck.py --strict-code \
 *       --src probes/team_20261114-075309-eff8_3952c/READABLE.c
 *   -> volatile=0 asm=0 asm_data=0 register_asm=0 _g_0=0 byte_blob=0 -> CLEAN
 *
 * The graded 556-B window (0x3952c..0x39758) is the head of a 1328-B function
 * running to 0x39a5c (the 772-B tail 0x39758..0x39a5c is _t_39758).  The entry
 * t_3952c starts at +0x10 after the 2-B string literal "." and 14 B of
 * .align 4 lea fill.  Under -fomit-frame-pointer, %ebp is allocated to `s`.
 *
 * Root causes that closed the 450-B residual (from first diff at +0x47 to 0):
 *  1. Direct `s->pac` / `s->p1c` dereferences throughout (no cached `m`/`u`
 *     locals across labels or calls), so only `s` lives across calls (%ebp)
 *     and `0xac(%ebp)` is reloaded at 0x395ce (+6 B instruction + 6 B .align 4
 *     pad = +12 B, shifting the mode-6 branch displacement from 0x77 to 0x83
 *     and promoting `75 77` to the 6-B `0f 85 83 00 00 00` at +0x47).
 *  2. Mode-6 position latch copies obstacle -> state (`s->p40 = s->pac->p40;
 *     s->p44 = s->pac->p44;`), using %eax only.
 *  3. `p3a`, `p52`, `p54` are `unsigned short` (`shrw $1,%ax` / `shrw $1,%dx`).
 *  4. `if (g_150c0(s) == 1) { ... } return 1;` wraps the main push logic so
 *     its `jne 0x39a4c` jumps to the bottom epilogue while inner `return 1;`
 *     statements jump to the top epilogue at 0x39559.
 *  5. `if (s->p9c == 0)` precedes `get_bbox`, duplicating `s->p1c->get_bbox`
 *     and `s->pac->get_bbox` in both branches (`unsigned int` coordinates +
 *     mid-block `w/r/h/b` temps for `inc %eax; sub %eax,%ecx` and unsigned
 *     `shr $1,%edi; cmp %ebx,%edi; ja`).
 *  6. `if (((y0 + y1) >> 1) <= oy0)` puts the `<=` branch (`dir=3` / `dir=2`)
 *     first and places `side = 0` / `side = 3` inside each branch before the
 *     deferred stack pop, allowing GCC's cross-jump pass to merge `add $0xc,%esp`
 *     at 0x39970 (and `push %ebp; call _g_9900; mov $3,%eax` at 0x39965).
 *  7. `if (g_15f30(s->pac, s->p48, side) == 1) { ... } else { s->pec = 1;
 *     goto tail0; }` places the failure block at 0x39a3c..0x39a4b before the
 *     final `return 1;` at 0x39a4c.
 */

extern "C" {
extern const char lit_3952c[] = ".";

int g_109a0(void *s);
int g_150c0(void *s);
void g_165f0(void *s, int v);
int g_9900(void *s, int dir, void *m);
int g_15f30(void *m, int dist, int side);
void g_4be20(void *ctx, void *msg);
}

/* "It's locked!" lives at 0x3951e, before this row: measured absolute. */
#define MSG_LOCKED ((void *)0x3951eL)

struct pad4_3952c {
    unsigned char f1f4, f1f5, f1f6, f1f7;
};

struct bank_3952c {
    char pad[0x1f4];
    struct pad4_3952c p[1];
};

struct M {
    char pad00[0x20];
    int p20;                        /* 0x20  kind */
    char pad24[0x3a - 0x24];
    unsigned short p3a;             /* 0x3a  base x speed */
    char pad3c[0x40 - 0x3c];
    int p40;                        /* 0x40  world x origin */
    int p44;                        /* 0x44  world y origin */
    int p48;                        /* 0x48  step distance */
    char pad4c[0x52 - 0x4c];
    unsigned short p52;             /* 0x52  sprite x speed */
    unsigned short p54;             /* 0x54  sprite y speed */
    int p58;                        /* 0x58  accumulated progress */
    char pad5c[0x60 - 0x5c];
    struct bank_3952c *b60;         /* 0x60  cell bank */
    char pad64[0x68 - 0x64];
    int frame68;                    /* 0x68  cell row */
    char pad6c[0xa4 - 0x6c];
    int pa4;                        /* 0xa4  mode */
    char pada8[0xc8 - 0xa8];
    unsigned char pad_x;            /* 0xc8  cell width  */
    unsigned char pad_y;            /* 0xc9  cell height */
    char padca[0xf0 - 0xca];
    int pf0;                        /* 0xf0  movement locked */
    char padf4[0x1ac - 0xf4];
    int scroll1ac;                  /* 0x1ac  vertical scroll */

    /* Cell-derived edges: the 0x60/0x68 pair is reloaded per coordinate. */
    inline void get_bbox(unsigned int &x0, unsigned int &y0, unsigned int &x1, unsigned int &y1) {
        x0 = (b60->p[frame68].f1f5 << 7) + p40;
        y0 = ((b60->p[frame68].f1f6 + scroll1ac) << 7) + p44;
        int w = pad_x;
        int r = b60->p[frame68].f1f4 + 1;
        x1 = ((w - r) << 7) + p40;
        int h = pad_y;
        int b = b60->p[frame68].f1f7 + 1;
        y1 = ((h - b) << 7) + p44;
    }
};

struct S {
    char pad00[0x14];
    void *p14;                      /* 0x14  message context */
    char pad18[0x1c - 0x18];
    M *p1c;                         /* 0x1c  the mover */
    int p20;                        /* 0x20 */
    char pad24[0x40 - 0x24];
    int p40;                        /* 0x40 */
    int p44;                        /* 0x44 */
    int p48;                        /* 0x48  step distance */
    char pad4c[0x5c - 0x4c];
    int *p5c;                       /* 0x5c  sound table */
    char pad60[0x64 - 0x60];
    int p64;                        /* 0x64  saved mode */
    char pad68[0x9c - 0x68];
    int p9c;                        /* 0x9c  free-run flag */
    char pada0[0xa4 - 0xa0];
    int pa4;                        /* 0xa4  mode */
    char pada8[0xac - 0xa8];
    M *pac;                         /* 0xac  the obstacle */
    char padb0[0xec - 0xb0];
    int pec;                        /* 0xec  failure flag */
    int pf0;                        /* 0xf0  movement locked */
    char padf4[0x1c0 - 0xf4];
    int p1c0;                       /* 0x1c0  skip-update flag */
    int p1c4;                       /* 0x1c4  end-of-move countdown */
    int p1c8;                       /* 0x1c8  end-of-move latch */
    int p1cc;                       /* 0x1cc  speed-scaled latch */
};

extern "C" int t_3952c(S *s)
{
    unsigned int x0, y0, x1, y1;
    unsigned int ox0, oy0, ox1, oy1;
    int side;

    s->p64 = s->pa4;
    if (s->pf0)
        return 1;

    if (s->pa4 == 6) {
        if (s->p1c8 == 1) {
            s->p40 = s->pac->p40;
            s->p44 = s->pac->p44;
            if (--s->p1c4)
                return 1;
            if (s->pac->p3a != s->pac->p52)
                s->pac->p52 <<= 1;
            if (s->p1cc == 1)
                s->pac->p54 <<= 1;
        }
    } else {
        goto main0;
    }

tail0:
    g_165f0(s, s->p5c[2]);
    return 0;

main0:
    if (s->p1c0 == 1)
        goto set0;
    if (g_109a0(s) != 0)
        goto cont;
    goto tail0;

set0:
    s->p1c0 = 0;

cont:
    if (g_150c0(s) == 1) {
        if (s->pac->p20 == 2)
            return 1;
        if (s->pac->pa4 == 6)
            return 1;
        if (s->pac->p20 == 1 && s->pac->p48 < 0)
            return 1;

        if (s->p9c == 0) {
            s->p1c->get_bbox(x0, y0, x1, y1);
            s->pac->get_bbox(ox0, oy0, ox1, oy1);
            if (((y0 + y1) >> 1) <= oy0) {
                g_9900(s, 3, s->pac);
                side = 0;
            } else {
                g_9900(s, 1, s->pac);
                side = 0;
            }
        } else {
            s->p1c->get_bbox(x0, y0, x1, y1);
            s->pac->get_bbox(ox0, oy0, ox1, oy1);
            if (((y0 + y1) >> 1) <= oy0) {
                g_9900(s, 2, s->pac);
                side = 3;
            } else {
                g_9900(s, 0, s->pac);
                side = 3;
            }
        }

        if (g_15f30(s->pac, s->p48, side) == 1) {
            s->p1c->p58 += s->p48;
            if (s->pac->p20 == 0)
                g_4be20(s->p14, MSG_LOCKED);
            s->p1c4 = 100;
            s->p1c8 = 1;
            if ((s->pac->p52 >> 1) != 0)
                s->pac->p52 >>= 1;
            if ((s->pac->p54 >> 1) != 0 && s->pac->pf0 == 0) {
                s->pac->p54 >>= 1;
                s->p1cc = 1;
            } else {
                s->p1cc = 0;
            }
            s->pa4 = 6;
            g_165f0(s, s->p5c[0]);
        } else {
            s->pec = 1;
            goto tail0;
        }
    }
    return 1;
}
