/* g4.c -- three level-preset initialisers of the 0x38abc band (round s33_lvpreset).
 *
 * The rows are three 150-B functions whose census rows are
 *   0x38abc, 0x3acdc, 0x3ce5c   (pad 10 B each, 3 callers each)
 * and whose instruction streams are one shape with per-level constants:
 *   a prologue-less body taking ONE argument (`mov 0x4(%esp),%edx`, no frame),
 *   three dword stores at +0x24/+0x1c0/+0x20, one indirect read chain
 *   (+0x14 -> +0x1f5e8 -> +0x14) whose value selects ONE of two constants for
 *   +0x30 when it is in 0..3 (negative skips the store), then the fixed block
 *   +0x36/+0x38/+0x3a/+0x3c (16-bit), +0x3e (byte), +0x9c/+0xa0/+0xa4/+0xec,
 *   +0x1c4 and `ret`.
 *
 * FIELD LAW from the target's own operands (all displacements, no relocations):
 *   +0x014  void *  owner            (dereferenced twice to reach the selector)
 *   +0x020  int
 *   +0x024  int
 *   +0x030  int     selected preset value
 *   +0x036  u16
 *   +0x038  u16
 *   +0x03a  u16
 *   +0x03c  u16
 *   +0x03e  u8
 *   +0x09c  int
 *   +0x0a0  int
 *   +0x0a4  int
 *   +0x0ec  int
 *   +0x1c0  int
 *   +0x1c4  int
 *
 * The store ORDER differs per row (0x3acdc writes +0xec before +0x9c; the other
 * two write it after +0xa4), so each function is written in its own row's order.
 *
 * Flag family: the 0x3xxxx band (src/g2c is the nearest proven TU).
 */

typedef struct LV4 LV4;
struct LV4 {
    char p000[0x14];
    void *owner;                /* +0x014 */
    char p018[0x20 - 0x18];
    int f20;                    /* +0x020 */
    int f24;                    /* +0x024 */
    char p028[0x30 - 0x28];
    int f30;                    /* +0x030 */
    unsigned short f34;         /* +0x034 */
    unsigned short f36;         /* +0x036 */
    unsigned short f38;         /* +0x038 */
    unsigned short f3a;         /* +0x03a */
    unsigned short f3c;         /* +0x03c */
    unsigned char f3e;          /* +0x03e */
    char p03f[0x9c - 0x3f];
    int f9c;                    /* +0x09c */
    int fa0;                    /* +0x0a0 */
    int fa4;                    /* +0x0a4 */
    char p0a8[0xec - 0xa8];
    int fec;                    /* +0x0ec */
    char p0f0[0x164 - 0xf0];
    int f164;                   /* +0x164 */
    int f168;                   /* +0x168 */
    char p16c[0x1c0 - 0x16c];
    int f1c0;                   /* +0x1c0 */
    int f1c4;                   /* +0x1c4 */
    char p1c8[0xa18 - 0x1c8];
    unsigned char buf[0xa24 - 0xa18];   /* +0xa18: 12-byte array */
};

/* the two hops of the selector chain (offsets from the target's operands) */
typedef struct G4A G4A;
struct G4A {
    char p[0x1f5e8];
    void *next;                 /* +0x1f5e8 */
};
typedef struct G4B G4B;
struct G4B {
    char p[0x14];
    int sel;                    /* +0x014 */
};

#define SEL(s) (((G4B *)((G4A *)(s)->owner)->next)->sel)

/* ANCHOR, not a placed row: coffsplit's pool slice eats whatever sits at object
 * offset 0, so without a function here the 0x38abc row is swallowed by the
 * literal-pool slice (measured in this round's first build: the split carried
 * G4POOL 0..0x1d8 and NO `_g4_38abc`).  Same device as src/g2b/g2b.c's
 * g2b_pad0.  Claims no target byte. */
void g4_pad0(void)
{
}

void g4_38abc(LV4 *s)
{
    int v;

    s->f24 = 0x13;
    s->f1c0 = 1;
    s->f20 = 2;
    v = SEL(s);
    if (v >= 0) {
        if (v > 1) {
            if (v <= 3)
                s->f30 = 7;
        } else {
            s->f30 = 0xf;
        }
    }
    s->f36 = 0x3200;
    s->f38 = 1;
    s->f3a = 0x200;
    s->f3c = 0x100;
    s->f3e = 0;
    s->f9c = 3;
    s->fa0 = 1;
    s->fa4 = 5;
    s->fec = 0;
    s->f1c4 = 0x5a00;
}

void g4_3acdc(LV4 *s)
{
    int v;

    s->f24 = 0x26;
    s->f1c0 = 1;
    s->f20 = 2;
    v = SEL(s);
    if (v >= 0) {
        if (v > 1) {
            if (v <= 3)
                s->f30 = 0xf;
        } else {
            s->f30 = 0x1e;
        }
    }
    s->f36 = 0x3200;
    s->f38 = 1;
    s->f3a = 0x200;
    s->f3c = 0x100;
    s->f3e = 0;
    s->fec = 0;
    s->f9c = 3;
    s->fa0 = 1;
    s->fa4 = 5;
    s->f1c4 = 0x5a00;
}

void g4_3ce5c(LV4 *s)
{
    int v;

    s->f24 = 0x45;
    s->f1c0 = 1;
    s->f20 = 2;
    v = SEL(s);
    if (v >= 0) {
        if (v > 1) {
            if (v <= 3)
                s->f30 = 0xa;
        } else {
            s->f30 = 0x12;
        }
    }
    s->f36 = 0x3200;
    s->f38 = 1;
    s->f3a = 0x280;
    s->f3c = 0x100;
    s->f3e = 0;
    s->f9c = 3;
    s->fa0 = 1;
    s->fa4 = 5;
    s->fec = 0;
    s->f1c4 = 0x6e00;
}

/* ---- round s34_presetswitch: the same family's SWITCH-shaped rows ----
 * The rows below take the same ONE argument and write the same fixed block,
 * but read a DIFFERENT dword of the selector chain (0x04/0x08/0x0c/0x10/0x14)
 * and then dispatch on its value with a compare tree, not the 3-way test:
 *   cmp A / je / jg / test 0 / cmp B / jne end ...
 * i.e. a `switch` lowered by gcc 2.7.2 over the case values in ASCENDING order.
 * `SEL_AT` names the per-row selector offset from the target's own operand. */
#define SEL_AT(s, o) (*(int *)((char *)((G4A *)(s)->owner)->next + (o)))

void g4_2fae8(LV4 *s)
{
    int v;

    s->f24 = 9;
    s->f20 = 8;
    s->f30 = -1;
    s->f36 = 0x3200;
    s->f38 = 1;
    s->f3a = 0x200;
    s->f3c = 0x100;
    s->f3e = 0x10;
    s->f9c = 3;
    s->fa0 = 1;
    s->fa4 = 1;
    v = SEL_AT(s, 0x10);
    s->f1c0 = v;
    switch (v) {
    case 0:
        s->fa4 = 1;
        break;
    case 1:
        s->fa4 = 2;
        break;
    }
}

void g4_2f298(LV4 *s)
{
    int v;

    s->f24 = 6;
    s->f20 = 8;
    s->f30 = -1;
    s->f36 = 0x3200;
    s->f38 = 1;
    s->f3a = 0x200;
    s->f3c = 0x100;
    s->f3e = 0x10;
    s->f9c = 3;
    s->fa0 = 1;
    v = SEL_AT(s, 0x04);
    s->f1c0 = v;
    switch (v) {
    case 0xac44:
        s->fa4 = 1;
        break;
    case 0x5622:
        s->fa4 = 2;
        break;
    case 0x2b11:
        s->fa4 = 3;
        break;
    }
}

void g4_2f578(LV4 *s)
{
    int v;

    s->f24 = 7;
    s->f20 = 8;
    s->f30 = -1;
    s->f36 = 0x3200;
    s->f38 = 1;
    s->f3a = 0x200;
    s->f3c = 0x100;
    s->f3e = 0x10;
    s->f9c = 3;
    s->fa0 = 1;
    v = SEL_AT(s, 0x08);
    s->f1c0 = v;
    switch (v) {
    case 0x64:
        s->fa4 = 1;
        break;
    case 0x28:
        s->fa4 = 2;
        break;
    case 0xf:
        s->fa4 = 3;
        break;
    case 0:
        s->fa4 = 5;
        break;
    }
}

void g4_2f858(LV4 *s)
{
    int v;

    s->f24 = 8;
    s->f20 = 8;
    s->f30 = -1;
    s->f36 = 0x3200;
    s->f38 = 1;
    s->f3a = 0x200;
    s->f3c = 0x100;
    s->f3e = 0x10;
    s->f9c = 3;
    s->fa0 = 1;
    v = SEL_AT(s, 0x0c);
    s->f1c0 = v;
    switch (v) {
    case 0x64:
        s->fa4 = 1;
        break;
    case 0x4b:
        s->fa4 = 2;
        break;
    case 0x1e:
        s->fa4 = 3;
        break;
    case 0:
        s->fa4 = 5;
        break;
    }
}

void g4_2fce8(LV4 *s)
{
    int v;

    s->f24 = 0xa;
    s->f20 = 8;
    s->f30 = -1;
    s->f36 = 0x3200;
    s->f38 = 1;
    s->f3a = 0x200;
    s->f3c = 0x100;
    s->f3e = 0x10;
    s->f9c = 3;
    s->fa0 = 1;
    s->fa4 = 1;
    v = SEL_AT(s, 0x14);
    s->f1c0 = v;
    switch (v) {
    case 3:
        s->fa4 = 1;
        break;
    case 2:
        s->fa4 = 2;
        break;
    case 1:
        s->fa4 = 3;
        break;
    case 0:
        s->fa4 = 4;
        break;
    }
}

/* ---- round s34_presetswitch, part 2: the two large straight-line presets ----
 * Same family, but their fixed block extends past +0x2c0, and 0x247f8 also
 * clears a 10-byte array at +0xa18 and copies f9c into +0x30c.  Stores are
 * written in the target's OWN order (`+0x2ac` comes before `+0x2a4`), because
 * gcc keeps the source order of independent stores. */
#define SI(s, o, v) (*(int *)((char *)(s) + (o)) = (v))
#define SW(s, o, v) (*(unsigned short *)((char *)(s) + (o)) = (v))
#define SB(s, o, v) (*(unsigned char *)((char *)(s) + (o)) = (v))

void g4_1b210(LV4 *s)
{
    int v;

    s->f24 = 0;
    s->f20 = 0;
    SI(s, 0x15c, 0x13);
    s->f1c0 = 0x13;
    SI(s, 0x200, -1);
    SI(s, 0x240, 0xf);
    SI(s, 0x280, 0);
    SI(s, 0x2c0, 0);
    SI(s, 0x300, 1);
    SI(s, 0x304, 0);
    SI(s, 0x31c, 0);
    SI(s, 0x320, 4);
    SI(s, 0x324, 0);
    v = SEL_AT(s, 0x14);
    switch (v) {
    case 3:
    case 2:
        s->f30 = 0x1f4;
        break;
    case 1:
        s->f30 = 0x3e8;
        break;
    case 0:
        s->f30 = 0x5dc;
        break;
    }
    s->f34 = 0xf;
    s->f36 = 0x6400;
    s->f38 = 4;
    s->f3a = 0x100;
    s->f3c = 0x280;
    s->f3e = 0x10;
    s->f9c = 3;
    s->fa0 = 1;
    s->fa4 = 4;
    SI(s, 0x310, 0);
    SI(s, 0x318, 0);
    SI(s, 0x328, 4);
    SI(s, 0x330, 0);
    SI(s, 0x334, 0);
    SI(s, 0x338, 0);
    SI(s, 0x30c, 1);
    SI(s, 0x374, 0);
    SI(s, 0x378, 0);
    SI(s, 0x370, 0);
    SI(s, 0x36c, 0);
    SI(s, 0x368, 0);
    SI(s, 0x364, 0);
    SI(s, 0x360, 0);
    SI(s, 0x308, 0);
    SI(s, 0x33c, 0);
}

/* ---- round s35_famresid: the family's LAST five rows -----------------------
 * All five take the same ONE argument and write the same fixed block; what
 * differs is the SELECTOR CHAIN (0x2f058 and 0x3c73c/0x3f58c reach the dword
 * through owner+0x1f5e8, 0x268c8 through owner+0x1728, 0x36ae8 through
 * owner+0x1708) and the dispatch that follows it.
 *
 * Sizes are the FAMILY part of each census row, read off the target's own `ret`
 * (the census rows 0x3c73c and 0x36ae8 are OVER-MERGED: they also contain the
 * next function and its literal pool, which are not part of this family):
 *   0x2f058 155 B (row ends 0x2f0f3)   0x268c8 356 B (ends 0x26a2c)
 *   0x36ae8 203 B (ends 0x36bb3)       0x3c73c 160 B (ends 0x3c7dc)
 *   0x3f58c 166 B (ends 0x3f632)
 *
 * CASE ORDER: the s34 law -- gcc 2.7.2 emits the case BODIES in the reverse of
 * the source order while building the compare tree by value, so a target whose
 * bodies ascend by constant was written DESCENDING.  Each switch below is
 * written in the target's own descending order.
 *
 * 0x268c8's out-of-range path jumps to the LAST body (case 5), i.e. the source
 * shares that body with `default:` -- written as `case 5: default:`.
 */
typedef struct G4C G4C;                 /* 0x268c8: owner -> +0x1728 */
struct G4C {
    char p[0x1728];
    int v;
};
typedef struct G4D G4D;                 /* 0x36ae8: owner -> +0x1708 */
struct G4D {
    char p[0x1708];
    int v;
};
typedef struct G4E G4E;                 /* 0x3f58c: owner -> +0x16fc */
struct G4E {
    char p[0x16fc];
    int v;
};

/* 0x3f58c calls 0x4be20 (unwritten game code) with (owner, "Eat this!").  Both
 * symbols are ABSOLUTE in src/link/djgpp.djl, the same device the 22 `_g_*`
 * stubs use: the call's pcrel field and the literal's absolute immediate then
 * carry the target's own addresses, and no byte of either is claimed. */
extern int g_4be20(void *o, const char *msg);
extern char g_3f579[];

void g4_2f058(LV4 *s)
{
    int v;

    s->f24 = 5;
    s->f20 = 8;
    s->f30 = -1;
    s->f36 = 0x3200;
    s->f38 = 1;
    s->f3a = 0x200;
    s->f3c = 0x100;
    s->f3e = 0x10;
    s->f9c = 3;
    s->fa0 = 1;
    v = SEL_AT(s, 0);
    s->f1c0 = v;
    switch (v) {
    case 2:
        s->fa4 = 1;
        break;
    case 1:
        s->fa4 = 2;
        break;
    case 0:
        s->fa4 = 3;
        break;
    }
}

void g4_268c8(LV4 *s)
{
    int v;

    s->f24 = 0x63;
    s->f20 = 3;
    v = ((G4C *)s->owner)->v;
    switch (v) {
    case 0:
        SI(s, 0x15c, 0x58);
        s->f34 = 0x64;
        break;
    case 1:
        SI(s, 0x15c, 0x26);
        s->f34 = 0x14;
        break;
    case 2:
        SI(s, 0x15c, 0x53);
        s->f34 = 0xc8;
        break;
    case 3:
        SI(s, 0x15c, 0x56);
        s->f34 = 5;
        break;
    case 4:
        SI(s, 0x15c, 0x12);
        s->f34 = 0x32;
        break;
    case 5:
    default:
        SI(s, 0x15c, 0x19);
        s->f34 = 7;
        break;
    }
    SI(s, 0x1c4, 5);
    SI(s, 0x1c8, 3);
    s->f30 = 0x96;
    s->f36 = 0x6400;
    s->f38 = 3;
    s->f3a = 0xc0;
    s->f3c = 0x280;
    s->f3e = 0x10;
    SI(s, 0x6c, 0);
    SI(s, 0x78, 1);
    s->f9c = 3;
    s->fa0 = 1;
    s->fa4 = 4;
}

void g4_36ae8(LV4 *s)
{
    int v;

    s->f24 = 0x5b;
    s->f1c0 = 1;
    s->f20 = 7;
    s->f30 = -1;
    s->f36 = 0x3200;
    s->f38 = 1;
    s->f3a = 0x200;
    s->f3c = 0x100;
    s->f3e = 4;
    s->fec = 0;
    s->f9c = 3;
    s->fa0 = 1;
    v = ((G4D *)s->owner)->v;
    switch (v) {
    case 0:
        s->fa4 = 0;
        break;
    case 1:
        s->fa4 = 1;
        break;
    case 2:
        s->fa4 = 2;
        break;
    case 3:
        s->fa4 = 3;
        break;
    }
}

void g4_3c73c(LV4 *s)
{
    int v;

    s->f24 = 0x3b;
    s->f1c0 = 1;
    s->f20 = 2;
    v = SEL_AT(s, 0x14);
    if (v >= 0) {
        if (v > 1) {
            if (v <= 3)
                s->f30 = 2;
        } else {
            s->f30 = 4;
        }
    }
    s->f36 = 0x3200;
    s->f38 = 1;
    s->f3a = 0x180;
    s->f3c = 0x100;
    s->f3e = 0;
    s->f9c = 3;
    s->fa0 = 1;
    s->fa4 = 6;
    s->fec = 0;
    SI(s, 0x1c4, 0x3c00);
    SI(s, 0x1c8, 0);
}

void g4_3f58c(LV4 *s)
{
    int v;

    s->f24 = 0x58;
    s->f1c0 = 1;
    s->f20 = 2;
    v = SEL_AT(s, 0x14);
    if (v >= 0) {
        if (v > 1) {
            if (v <= 3)
                s->f30 = 8;
        } else {
            s->f30 = 0xa;
        }
    }
    s->f36 = 0x3200;
    s->f38 = 1;
    s->f3a = 0x258;
    s->f3c = 0x100;
    s->f3e = 0;
    s->f9c = 3;
    s->fa0 = 1;
    s->fa4 = 5;
    s->fec = 0;
    if (((G4E *)s->owner)->v > 1)
        g_4be20(s->owner, g_3f579);
}

void g4_247f8(LV4 *s)
{
    int i;

    s->f24 = 0x38;
    s->f20 = 3;
    SI(s, 0x15c, 0x39);
    SI(s, 0x1c4, 0);
    SI(s, 0x1c8, 3);
    s->f30 = 0x64;
    s->f34 = 0x32;
    s->f36 = 0xffff;
    s->f38 = 3;
    s->f3a = 0x1c2;
    s->f3c = 0x1b8;
    s->f3e = 4;
    SI(s, 0x6c, 0);
    SI(s, 0x78, 1);
    s->f9c = 3;
    s->fa0 = 1;
    s->fa4 = 4;
    SI(s, 0x2ac, 0);
    SI(s, 0x2a4, 0);
    SI(s, 0x2a8, 0);
    SI(s, 0x2bc, 0);
    SI(s, 0x2c4, 0xa);
    SI(s, 0x2c8, 3);
    SI(s, 0x2cc, 3);
    SI(s, 0x2d0, 3);
    SI(s, 0x2d4, 3);
    SI(s, 0x2d8, 2);
    SI(s, 0x2dc, 2);
    SI(s, 0x2e0, 5);
    SI(s, 0x2e4, 5);
    SI(s, 0x2e8, 3);
    SI(s, 0x2ec, 3);
    SI(s, 0x2f0, 2);
    SI(s, 0x2f4, 2);
    SI(s, 0x2f8, 2);
    SI(s, 0x2fc, 2);
    SI(s, 0x300, 2);
    SI(s, 0x304, 0xa);
    SI(s, 0x308, 2);
    for (i = 9; i >= 0; i--)
        s->buf[i] = 0;
    SI(s, 0x30c, s->f9c);
    SI(s, 0xa24, 1);
}

/* ================= round s39_preset6: SIX more preset rows, all of the =======
 * same LV4 struct and the same fixed-block shape as s33/s34/s35, whose NEW
 * element is a PSEUDO-RANDOM LOOKUP: every row reads a 16,384-entry int table
 * at 0x7512c through a global int index at 0x8512c (the two operations are
 * `[0x8512c]` as index and `[0x8512c]++`, with `0 > 0x3fff` resetting it to 0),
 * then folds the signed dword into the field's range with `% N` and an offset.
 *
 * The target's own bytes fix both globals (no relocation: both are absolute
 * moffs in the target, so both are ABSOLUTE symbols in src/link/djgpp.djl):
 *   mov 0x8512c,%eax / cmp $0x3fff,%eax / jg  <reset>      the index and its cap
 *   mov 0x7512c(,%eax,4),%edx                             the 4-byte table element
 *   movl $0x0,0x8512c                                     the reset
 * The table is 16,384 entries: 0x8512c - 0x7512c = 0x10000 = 16384 * 4.
 *
 * The `% N` fold is the target's own: `% 256`, `% 128` and `% 16` lower WITHOUT
 * an idiv (gcc's power-of-two remainder: add N-1 when negative, clear the low
 * byte/nibble with a `mov $imm,%al`, subtract), while `% 3`, `% 100`, `% 0x10a`
 * and `% 0x180` go through `cltd; idiv`.  Reproducing that split is what decides
 * these rows, so the source states the divisor per field, never a mask.
 *
 * Sizes are each census row's own `ret`:
 *   0x2bd74 258 B  0x2c9f4 258 B  0x39a7c 182 B
 *   0x39f9c 248 B  0x3e76c 237 B  0x402dc 248 B
 * ========================================================================== */
extern int g_8512c;             /* the table index (int; 0x8512c) */
extern int g_7512c[];           /* 16384 x int pseudo-random table (0x7512c) */

/* the lookup as ONE conditional expression: the target's own shape carries the
 * value home in eax (the return register) and increments the global IN MEMORY
 * after the load, which only the ternary spelling reproduces -- a helper
 * function body makes gcc increment through a register instead. */
#define G4_RND ((g_8512c <= 0x3fff) ? g_7512c[g_8512c++] : (g_8512c = 0, g_7512c[0]))

void g4_2bd74(LV4 *s)
{
    s->f24 = 0x40;
    s->f20 = 9;
    s->f30 = -1;
    s->f36 = 0x3200;
    s->f38 = 1;
    s->f3a = (G4_RND) % 256 + 0x80;
    s->f3c = 0x100;
    s->f3e = (G4_RND) % 16 + 4;
    s->fec = 0;
    s->fa0 = 1;
    s->fa4 = 6;
    s->f168 = 1;
    s->f1c0 = s->f3a;
    s->f164 = 1;
}

void g4_2c9f4(LV4 *s)
{
    s->f24 = 0x4c;
    s->f20 = 9;
    s->f30 = -1;
    s->f36 = 0x3200;
    s->f38 = 1;
    s->f3a = (G4_RND) % 128 + 0x80;
    s->f3c = 0x100;
    s->f3e = (G4_RND) % 16 + 4;
    s->fa0 = 1;
    s->fa4 = 6;
    s->fec = 0;
    s->f168 = 1;
    s->f1c0 = s->f3a;
    s->f164 = 1;
}

void g4_39a7c(LV4 *s)
{
    s->f24 = 0x19;
    s->f1c0 = 1;
    s->f20 = 2;
    s->f30 = 0xa;
    s->f36 = 0x3200;
    s->f38 = 1;
    s->f3a = 0x200;
    s->f3c = 0x100;
    s->f3e = (G4_RND) % 3;
    s->f9c = 3;
    s->fa0 = 1;
    s->fa4 = 5;
    s->fec = 0;
}

void g4_39f9c(LV4 *s)
{
    s->f24 = 0x1e;
    s->f1c0 = 1;
    s->f20 = 2;
    s->f30 = 5;
    s->f36 = 0x3200;
    s->f38 = 1;
    s->f3a = (G4_RND) % 100 + 0xfa;
    s->f3c = 0x100;
    s->f3e = (G4_RND) % 3 + 2;
    s->f9c = 3;
    s->fa0 = 1;
    s->fa4 = 5;
    s->fec = 0;
}

void g4_3e76c(LV4 *s)
{
    s->f24 = 0x55;
    s->f1c0 = 1;
    s->f20 = 2;
    s->f30 = 0x19;
    s->f36 = 0x3200;
    s->f38 = 1;
    s->f3a = (G4_RND) % 256;
    s->f3c = (G4_RND) % 0x10a + 0x100;
    s->f3e = 0x10;
    s->f9c = 3;
    s->fa0 = 1;
    s->fa4 = 3;
    s->fec = 0;
}

void g4_402dc(LV4 *s)
{
    s->f24 = 0x5e;
    s->f1c0 = 1;
    s->f20 = 2;
    s->f30 = 0x1e;
    s->f36 = 0x3200;
    s->f38 = 1;
    s->f3a = (G4_RND) % 0x180 + 0x10;
    s->f3c = (G4_RND) % 256 + 0x180;
    s->f3e = 0x10;
    s->fec = 0;
    s->f9c = 3;
    s->fa0 = 1;
    s->fa4 = 3;
}
