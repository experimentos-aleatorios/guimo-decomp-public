#ifndef GUIMO_DECOMP_H
#define GUIMO_DECOMP_H

/*
 * guimo_decomp.h -- shared declarations, proven codegen macros, and struct
 * offset reference for guimo-decomp-5th (DJGPP 2.01 / GCC 2.7.2.1).
 *
 * IMPORTANT SYMBOL RULE (measured bw41_202e8):
 *   Always spell link-script globals with ONE leading `g_` in C (`g_7512c`,
 *   `g_8512c`, `g_0`), NEVER `_g_7512c`.  The i386-coff assembler prepends `_`,
 *   turning `g_7512c` into `_g_7512c` (matching src/link/djgpp.djl).
 */

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

/* Raw byte-offset access helpers when struct layout is partial */
#define GUIMO_FIELD(base, type, off) (*(type *)((char *)(base) + (off)))
#define GUIMO_PTR(base, type, off)   ((type *)((char *)(base) + (off)))

/*
 * THE SPRITE BANK / BOUNDING-BOX LAW (measured 2026-11-11 on 0x49840 & 0x202e8):
 *   There is NO `_g_0` array at address 0 in the original game!
 *   - `s->b60` (+0x60) is a POINTER (`struct guimo_bank *`), NOT a column int!
 *   - `s->frame68` (+0x68) is the frame index (`int frame68`)!
 *   - `+0x1f4` inside `struct guimo_bank` is an array of 4-byte frame-pad
 *     structs (`struct guimo_pad4 p[1];` at offset 0x1f4)!
 *   - Writing `b60->p[frame68].f1f5` makes GCC 2.7.2.1 (`cc1` and `cc1plus`)
 *     automatically emit:
 *       mov 0x60(%s), %edx
 *       mov 0x68(%s), %ecx
 *       lea 0x0(,%ecx,4), %eax          ; 8d 04 8d 00 00 00 00 (no _g_0!)
 *       movzbl 0x1f5(%eax,%edx,1), %reg ; base=%eax (frame*4), index=%edx (b60)!
 *     with ZERO `volatile`, ZERO inline `asm`, and ZERO `_g_0`!
 *   - Furthermore, in C++ (`cc1plus`, activated automatically by `screen2.py`
 *     and `build_rebuild.sh` whenever a `.c` file contains `extern "C"`),
 *     an inline method `q->get_bbox(int &x1, int &y1, int &x2, int &y2)` with
 *     mid-block `int w = w_c8; int r = b60->p[frame68].f1f4 + 1;` reproduces
 *     the 4 stack slots and `inc %eax; sub %eax, %reg` with 0 differing bytes
 *     on `0x49840`!
 */
struct guimo_pad4 {
    unsigned char f1f4; /* right inset */
    unsigned char f1f5; /* left inset */
    unsigned char f1f6; /* top inset */
    unsigned char f1f7; /* bottom inset */
};

struct guimo_bank {
    char pad000[0x1f4];
    struct guimo_pad4 p[1]; /* 0x1f4: 4-byte-stride per-frame inset table */
};

/* Legacy link-script base 0 (only for old transcriptions) */
extern unsigned char g_0[];

/* Scrolling 16,384-int pseudo-random lookup table (0x7512c) & cursor (0x8512c) */
extern int g_7512c[];
extern int g_8512c;

/* Command-line / startup globals */
extern int g_732a4; /* argv */
extern int g_732a8; /* argc */
extern int g_85130; /* lowmem flag */

/*
 * Proven RNG lookup idioms:
 *   1. G4_RND: ternary form (s39_preset6) -- increments g_8512c in memory.
 *   2. GUIMO_PICK_CONST(N): statement-expression form (m32_6dfc / m55_9940) --
 *      flushes pending stack adjust at expand_start_stmt_expr (stmt.c:1888)
 *      and keeps the fast table-walk arm inline (idx <= 0x3fff).
 *   3. GUIMO_PICK_VAR(D): variable divisor form (m55_9940).
 */
#define G4_RND \
    ((g_8512c <= 0x3fff) ? g_7512c[g_8512c++] : (g_8512c = 0, g_7512c[0]))

#define GUIMO_PICK_CONST(N) \
    ({ \
        int _r; \
        if (g_8512c <= 0x3fff) { \
            _r = g_7512c[g_8512c] % (N); \
            g_8512c++; \
        } else { \
            g_8512c = 0; \
            _r = g_7512c[0] % (N); \
        } \
        _r; \
    })

#define GUIMO_PICK_VAR(D) \
    ({ \
        int _d = (D); \
        int _r; \
        if (g_8512c <= 0x3fff) { \
            _r = g_7512c[g_8512c] % _d; \
            g_8512c++; \
        } else { \
            g_8512c = 0; \
            _r = g_7512c[0] % _d; \
        } \
        _r; \
    })

/* DJGPP exit() -- MUST be noreturn so cc1 omits post-call add $N,%esp (m35) */
void g_693c4(int status) __attribute__((noreturn));

/*
 * Canonical sprite / actor record (shared by p->player at +0x5c, p->self at
 * +0x1ec, and spawned entities).  Verified across m31..m58 and bw01..bw42.
 */
struct guimo_sprite {
    int pad00[2];               /* 0x00..0x07 */
    void *world_map;            /* 0x08  q: +0x624 map, +0x628 stride, +0x3550 flags */
    int pad0c[2];               /* 0x0c..0x13 */
    void *level_ctx;            /* 0x14  -> +0x1f550, +0x1f5e8 */
    int pad18[2];               /* 0x18..0x1f */
    int id;                     /* 0x20  entity type/mode */
    int pad24[4];               /* 0x24..0x33 */
    int sub34;                  /* 0x34 */
    int pad38;                  /* 0x38 */
    int sub3c;                  /* 0x3c */
    int screen_x;               /* 0x40  fixed-point (>>7 = tile x) */
    int screen_y;               /* 0x44  fixed-point (>>7 = tile y) */
    int pad48;                  /* 0x48 */
    short timer4c;              /* 0x4c */
    short pad4e;                /* 0x4e */
    short pad50;                /* 0x50 */
    short miss_ret52;           /* 0x52  returned on miss in 0x31808/0x31b18 */
    int pad54[2];               /* 0x54..0x5b */
    struct guimo_sprite *owner; /* 0x5c */
    struct guimo_bank *b60;     /* 0x60  sprite bank pointer (+0x1f4 = pad4[]) */
    int state64;                /* 0x64 */
    int frame68;                /* 0x68  animation frame index (scaled *4) */
    int pad6c;                  /* 0x6c */
    int flag70;                 /* 0x70 */
    int pad74[10];              /* 0x74..0x9b */
    int phase9c;                /* 0x9c */
    int pada0;                  /* 0xa0 */
    int action_a4;              /* 0xa4 */
    short timer_a8;             /* 0xa8 */
    short padaa;                /* 0xaa */
    int padac[2];               /* 0xac..0xb3 */
    int status_b4;              /* 0xb4 */
    int flag_b8;                /* 0xb8 */
    int flag_bc;                /* 0xbc */
    int init_c0;                /* 0xc0 */
    int dir_c4;                 /* 0xc4 */
    unsigned char pad_x;        /* 0xc8 */
    unsigned char pad_y;        /* 0xc9 */
    unsigned char off_ca;       /* 0xca */
    unsigned char off_cb;       /* 0xcb */
    unsigned char padcc[0x20];  /* 0xcc..0xeb */
    int flag_ec;                /* 0xec */
    int mode_f0;                /* 0xf0 */
    int prev_a4_f4;             /* 0xf4 */
    int padf8[3];               /* 0xf8..0x103 */
    int armed_104;              /* 0x104 */
    int pad108[23];             /* 0x108..0x163 */
    int timer_160_pad;          /* placeholder alignment */

#ifdef __cplusplus
    inline void get_bbox(int &x1, int &y1, int &x2, int &y2) {
        x1 = (b60->p[frame68].f1f5 << 7) + screen_x;
        y1 = ((b60->p[frame68].f1f6 + GUIMO_FIELD(this, int, 0x1ac)) << 7) + screen_y;
        int w = pad_x;
        int r = b60->p[frame68].f1f4 + 1;
        x2 = ((w - r) << 7) + screen_x;
        int h = pad_y;
        int b = b60->p[frame68].f1f7 + 1;
        y2 = ((h - b) << 7) + screen_y;
    }
#endif
};

/* FIO archive context (0x4830+ bytes, verified in fio/fio2/m42_2fc0) */
struct guimo_fio_entry {
    char name[16];              /* 0x00..0x0f */
    int ofs;                    /* 0x10 */
    int end;                    /* 0x14 */
};

struct guimo_fio {
    struct guimo_fio_entry dir[0x300]; /* 0x0000..0x47ff (18,432 B) */
    void *fp;                          /* 0x4800 */
    int open;                          /* 0x4804 */
    int cur;                           /* 0x4808 */
    int pos;                           /* 0x480c */
    int end;                           /* 0x4810 */
    int size;                          /* 0x4814 */
    char name[24];                     /* 0x4818..0x482f */
};

#endif /* GUIMO_DECOMP_H */
