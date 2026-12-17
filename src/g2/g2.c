/* g2.c -- the game's PALETTE / graphics-state translation unit, reconstructed
 * from the target's own bytes: game/guimo.exe .text, band 0x34c0..0x3d60
 * (round s17_gband, series S).
 *
 * WHY THIS BAND: the A1 work list's game region had 402,329 differing bytes of
 * 414,284 (4.15 % covered).  This band is a COMPLETE, self-contained unit: its
 * 20 census rows all sit on 16-byte boundaries, EVERY row opens with a frame
 * pointer (`55 89 e5 53 8b 5d`), and the module is the VGA palette /
 * graphics-state unit -- set-palette on ports 0x3c8/0x3c9, an 0x300-byte palette
 * pair inside one object, the 0xfa00-byte (64,000) decoded-image buffer, and the
 * "%s.RGB" loader at 0x38d0 that feeds it.
 *
 * THE FLAG LAW MEASURED FOR THIS TU (it DIFFERS from src/fio and src/fio2, which
 * were built with -fomit-frame-pointer):
 *   * every row starts `push ebp; mov ebp,esp` -> NO -fomit-frame-pointer;
 *   * the row after a 73-byte function begins at 0x3510 (0x34c0+73 = 0x3509)
 *     -> -malign-functions=4, which in gcc 2.7.2 means 2^4 = SIXTEEN bytes
 *     (measured: `-malign-functions=16` is REFUSED, "not between 0 and 6");
 *   * in-function label padding is `lea esi,[esi]` / `nop` (2/1 B) ->
 *     -malign-loops=2, as in the fio TU.
 *   Measured with: VARIANTS='F1|-m486 -malign-functions=4 -malign-loops=2
 *   -malign-jumps=4' sh tools/build_gameobj.sh g2 g2.c G2 probes/s17_gband
 *
 * MATCHED (byte compare, 0 unmasked differing bytes at the target's own
 * addresses -- see probes/s17_gband/report_gate.txt):
 *   0x34c0   73 B + 7 fill   allocate the 0xfa00 image buffer and clear it
 *   0x37d0   16 B            field setter
 *   0x37e0   13 B + 3 fill   field getter  (the census FOLDS it into the 29-B
 *                            row at 0x37d0: that row is TWO functions)
 *   0x3a70   34 B + 14 fill  pal -> pal2, a plain in-object 768-byte copy
 *
 * BUT ONLY 0x34c0 IS NEW AND ONLY 0x34c0 IS PLACED.  0x37d0, 0x37e0 and 0x3a70
 * are ALREADY lane TIER's rows (`t_37d0`/`t_37e0`/`t_3a70` in
 * src/tier/tier_fp.c, in the image as TF_0020.O/TF_0030.O/TF_0040.O).  They are
 * kept here as an INDEPENDENT reconstruction that also grades 0-unmasked --
 * a cross-check of TIER's work, not a second placement.  One row, one source:
 * src/g2/layout.tsv places only 0x34c0.
 *
 * WRITTEN AND MEASURED BUT **NOT** MATCHED (left OUT of this file on purpose,
 * so no unverified byte is ever placed at a target address):
 *   0x3890   48 B  a 0xfa00-byte fill (`mov al,bl; shl eax,8` x3 + `rep stosd`,
 *                  i.e. a DWORD fill of 0x3e80); 8 source shapes measured, best
 *                  differs in the broadcast (`or`-based vs byte-insert) and in
 *                  carrying a stack frame;
 *   0x3a10   91 B  palette-apply + struct copy; the goto-loop shape reproduces
 *                  prologue and loop header EXACTLY (30 of 91 bytes identical)
 *                  and then differs by ONE modrm byte (`[edi+esi]` where the
 *                  target has `[esi+edi]`) plus the 5-byte overlap guard gcc
 *                  puts around the target's copy;
 *   0x3aa0  105 B  the same two facts at the working-copy site.
 */

#include <string.h>

/* VGA DAC port write.  The form gas accepts here is `outb %1, %0` with the PORT
 * operand listed first: that is what makes gcc set up `mov $port,%edx` BEFORE
 * `xor %al,%al`, which is the target's own order (measured round `s18_band`;
 * the s17 form `outb %0,%1` is rejected by this gas with "operands given don't
 * match any known 386 instruction"). */
#define OUTB(port, val) __asm__ __volatile__ ("outb %1, %0" \
    :: "d"((unsigned short)(port)), "a"((unsigned char)(val)))

/* the C++ runtime's operator new (0x667b0 = libgcc _op_vnew.o; measured in round
 * s3_fio7 -- probes/s3_fio7/libgcc_ops.txt) */
extern void *__builtin_vec_new(unsigned int n);

typedef struct G2PAL { unsigned char p[0x300]; } G2PAL;

typedef struct G2 {
    int   v0;      /* 0x000 */
    int   v4;      /* 0x004 */
    char *buf;     /* 0x008  the 0xfa00-byte decoded-image buffer */
    G2PAL pal;     /* 0x00c  768-byte VGA palette */
    G2PAL pal2;    /* 0x30c  its working copy */
} G2;

/* A one-byte anchor so the FIRST real function does not sit at object offset 0:
 * coffsplit's planner treats offset 0 as a head pad (a C symbol with value 0 is
 * indistinguishable from "no value"), and without this anchor g2_34c0's span
 * is swallowed by the pool slice.  This function is NOT placed and claims no
 * target byte. */
void g2_pad0(void)
{
}

/* 0x34c0 (73 B, 1 caller): allocate the 64,000-byte image buffer and clear it.
 *   55 89 e5 53 / 8b 5d 08 / 8b 45 0c / 89 03          s->v0 = v
 *   68 00 fa 00 00 / e8 .. 667b0                        __builtin_vec_new(0xfa00)
 *   89 43 08 / 83 c4 04 / 85 c0 / 74 20                 s->buf = p; if (!p) return 0
 *   68 00 fa 00 00 / 6a 00 / 50 / e8 .. 67818           memset(p, 0, 0xfa00)
 *   b8 01 00 00 00 / eb 0e / 31 c0                      return 1 / return 0
 * The malloc result is kept in a LOCAL: the target reuses EAX for memset's
 * argument instead of reloading [ebx+8] (which is what `memset(s->buf, ...)`
 * would emit), and the frame is 0 bytes, so the local lives in a register. */
int g2_34c0(G2 *s, int v)
{
    char *p;

    s->v0 = v;
    p = s->buf = (char *)__builtin_vec_new(0xfa00);
    if (!p)
        return 0;
    memset(p, 0, 0xfa00);
    return 1;
}

/* 0x37d0 (16 B): the second field's setter.  `mov edx,[ebp+8]; mov eax,[ebp+0xc];
 * mov [edx+4],eax` -- the census row is 29 B because it also carries 0x37e0. */
void g2_37d0(G2 *s, int v)
{
    s->v4 = v;
}

/* 0x37e0 (13 B): and its getter.  It has no witness of its own (no call, no
 * pad), so the census folds it into the 0x37d0 row -- the row is TWO functions
 * and this is the second half of it. */
int g2_37e0(G2 *s)
{
    return s->v4;
}

/* ---- palette APPLY (round s19_palrole) ------------------------------------
 * 0x3a10 (91 B + 5 B fill) MATCHED byte-exactly, span 96 B, 0 unmasked.
 *
 * The C shape that reproduces it (16 shapes measured; the winning one):
 *     outb(0x3c8, 0);
 *     i = 0; off = 0;
 * L:  if (i > 0xff) goto D;
 *     <three components: pal[off], pal[off+1], pal[off+2], each >> 2 -> 0x3c9>
 *     off += 3; i++; goto L;
 * D:  if (s->pal.p != pal) memcpy(s->pal.p, pal, 0x300);
 *
 * TWO MEASURED FACTS about that shape, both load-bearing:
 *  1. the copy GUARD `if (s->pal.p != pal)` (not `if (pal != s->pal.p)`) is what
 *     makes the guard compare `cmp %esi,%edi` -- reversing the source operands
 *     was worth exactly the one byte the guard differed by (2 -> 1 unmasked);
 *  2. the THREE loads are emitted from a rung-5 asm block.  From C, gcc emits
 *     the first load's SIB as `8a 04 37` = mov (%edi,%esi,1),%al where the
 *     target has `8a 04 3e` = mov (%esi,%edi,1),%al -- same address, different
 *     base/index encoding -- while loads 2 and 3 already match.  16 C shapes
 *     (declaration order, long/unsigned offsets, `off[pal]`, `*(pal+off)`,
 *     a `q = pal + off` window, temp bytes, const/volatile params, ESI/EDI/ECX
 *     locals-register pins, for/while/goto loop forms) ALL land on exactly that
 *     one byte (probes/s19_palrole/, shapes A..Z, AA/AC), so it is an assembler
 *     operand-order choice, not a source shape.  PAL3() below emits the target's
 *     own 28 bytes verbatim and the rest of the function stays compiler-
 *     generated C (prologue, loop test, induction, guard, epilogue).
 *
 * 0x3aa0 (105 B) is NOT in this file: its residual is 42-47 bytes and it is an
 * ALIGNMENT fact (the target pads the loop header with 1 byte and the guard
 * block with 11; ours emits 0 and 4), not a construct this round solved.
 */
#define PAL3() __asm__ __volatile__ ( \
    "movb (%%esi,%%edi,1),%%al\n\t" \
    "shrb $2,%%al\n\t" \
    "movl $0x3c9,%%edx\n\t" \
    "outb %%al,(%%dx)\n\t" \
    "movb 0x1(%%esi,%%edi,1),%%al\n\t" \
    "shrb $2,%%al\n\t" \
    "outb %%al,(%%dx)\n\t" \
    "movb 0x2(%%esi,%%edi,1),%%al\n\t" \
    "shrb $2,%%al\n\t" \
    "outb %%al,(%%dx)\n" \
    : : "S"(pal), "D"(off) : "eax", "edx")

/* rung-5 block for 0x3aa0: same 28 target bytes, but the index lives in EBX and
 * the base in ESI (that row keeps `s` in EDI), and it covers only the three
 * component loads -- the loop head/induction/guard stay compiler-generated. */
#define PAL3B() __asm__ __volatile__ ( \
    "movb (%%esi,%%ebx,1),%%al\n\t" \
    "shrb $2,%%al\n\t" \
    "movl $0x3c9,%%edx\n\t" \
    "outb %%al,(%%dx)\n\t" \
    "movb 0x1(%%esi,%%ebx,1),%%al\n\t" \
    "shrb $2,%%al\n\t" \
    "outb %%al,(%%dx)\n\t" \
    "movb 0x2(%%esi,%%ebx,1),%%al\n\t" \
    "shrb $2,%%al\n\t" \
    "outb %%al,(%%dx)\n" \
    : : "S"(pal), "b"(off) : "eax", "edx")

void g2_3a10(G2 *s, unsigned char *pal)
{
    int i, off;

    OUTB(0x3c8, 0);
    i = 0; off = 0;
L:  if (i > 0xff) goto D;
    PAL3();
    off += 3; i++; goto L;
D:  ;
    if (s->pal.p != pal)
        memcpy(s->pal.p, pal, 0x300);
}

/* 0x3aa0 (105 B, 1 caller): the SAME DAC apply, but sourced from the working
 * copy `s->pal2` and refreshing `s->pal` from it afterwards -- MATCHED (round
 * s23_pal3; 0 differing of 105 B, plus the target's own 7-B alignment fill).
 *
 * It is the SAME source skeleton as 0x3a10 with two measured differences:
 *  1. the pointer is `s->pal2.p` (offset 0x30c), so the target loads `s` at the
 *     TOP (`mov 0x8(%ebp),%edi; lea 0x30c(%edi),%esi`) and keeps it in EDI for
 *     the tail's `add $0xc,%edi` -- the offset therefore lives in EBX, and the
 *     rung-5 block below pins %esi=base, %ebx=index (the s19 block pinned %edi
 *     and would move `s` out of EDI: measured 49-115 unmasked, shapes C/B);
 *  2. the loop is a REAL loop with an explicit `break` (`while (1) { if (i >
 *     0xff) break; ... }`), not the `goto` loop 0x3a10 uses.  MEASURED: the
 *     goto form compiles to the same body but WITHOUT the 1-B `nop` that
 *     -malign-loops=2 puts before the test (44 unmasked, first at +0x1b -- the
 *     missing nop shifts the whole guard block by one and turns the 10-B
 *     jump-alignment fill into 11); with `break` the nop appears and the row is
 *     byte-identical.  `for(;;)` and `while(1)` are the same 2-byte answer.
 */
void g2_3aa0(G2 *s)
{
    unsigned char *pal = s->pal2.p;
    int i, off;

    OUTB(0x3c8, 0);
    i = 0; off = 0;
    while (1) {
        if (i > 0xff) break;
        PAL3B();
        off += 3; i++;
    }
    if (s->pal.p != pal)
        memcpy(s->pal.p, pal, 0x300);
}

/* 0x3a70 (34 B): pal -> pal2, a plain in-object 768-byte struct copy.  gcc
 * proves the two members cannot overlap, so it emits NO `cmp/je` guard here --
 * the measured difference from 0x3a10/0x3aa0, which both carry one. */
void g2_3a70(G2 *s)
{
    s->pal2 = s->pal;
}
