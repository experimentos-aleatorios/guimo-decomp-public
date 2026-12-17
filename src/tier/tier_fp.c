/* tier_fp.c - the <=64 B function tier of Guimo (1997), FRAME-POINTER
 * family (tier lane, round t2).
 *
 * Why a second TU: these functions carry `push %ebp; mov %esp,%ebp` and end
 * `mov %ebp,%esp; pop %ebp; ret`.  A leaf function like the 0x37d0 setter
 * cannot emit that under -fomit-frame-pointer (measured in round t1: the
 * whole tier_o.c family omits the frame), so this TU is built with
 * -fno-omit-frame-pointer and the same alignment flags.  The census groups
 * 0x37b0..0x41b0 by that shape (CENSUS_functions.tsv `prologue 5589e5`).
 *
 * Every offset below is a MEASURED displacement from the target's own
 * disassembly (tools/gd/fnpkt.py packet for the address), not a guess.
 */

#include <dos.h>
#include <pc.h>        /* 0x41b0: the inlines' `inb %dx` pair, see below */

/* 0x37b0 / 32 B:
 *   55 89 e5 83 ec 48          push %ebp; mov %esp,%ebp; sub $0x48,%esp
 *   c7 45 f8 13 00 00 00       movl $0x13,-0x8(%ebp)
 *   8d 45 b8 50                lea -0x48(%ebp),%eax; push %eax
 *   8d 45 dc 50                lea -0x24(%ebp),%eax; push %eax
 *   6a 10                      push $0x10
 *   e8 ...                     call 0x67858 (_int86)
 *   89 ec 5d c3                mov %ebp,%esp; pop %ebp; ret
 *
 * The frame is exactly 0x48 = two 36-byte `union REGS` (struct DWORDREGS:
 * 8 dwords + `unsigned short eflags`, padded to 4 -> 36 B;
 * toolchain/djgpp/include/dos.h:13).  The store at -0x8 is inregs+0x1c, i.e.
 * `x.ax` (offsets: di 0, si 4, bp 8, cflag 0xc, bx 0x10, dx 0x14, cx 0x18,
 * ax 0x1c) -- one 32-bit field set before an INT 0x10 call.
 */
void t_37b0(void)
{
    union REGS in, out;

    in.x.ax = 0x13;
    int86(0x10, &in, &out);
}

/* 0x37d0 / 16 B (setter) + 0x37e0 / 13 B (getter): census row 0x37d0 is
 * 29 B = BOTH functions, and 0x37d0+16 == 0x37e0 is 16-aligned, so under
 * -malign-functions=4 they land exactly as the target has them.
 *   setter: 55 89 e5 8b 55 08 8b 45 0c 89 42 04 89 ec 5d c3
 *   getter: 55 89 e5 8b 45 08 8b 40 04 89 ec 5d c3
 */
typedef struct { int f0; int f4; } SP8;

void t_37d0(SP8 *p, int v)
{
    p->f4 = v;
}

int t_37e0(SP8 *p)
{
    return p->f4;
}

/* 0x3a70 / 34 B:
 *   55 89 e5 57 56             push %ebp; mov %esp,%ebp; push %edi; push %esi
 *   8b 45 08                   mov 0x8(%ebp),%eax
 *   8d b8 0c 03 00 00          lea 0x30c(%eax),%edi      <- destination
 *   8d 70 0c                   lea 0xc(%eax),%esi        <- source
 *   fc                         cld
 *   b9 c0 00 00 00             mov $0xc0,%ecx
 *   f3 a5                      rep movsl                 <- 0xc0 dwords = 0x300 B
 *   8d 65 f8 5e 5f 89 ec 5d c3 lea -0x8(%ebp),%esp; pop %esi; pop %edi; ...
 * A 0x300-byte structure copy from p+0xc to p+0x30c.
 */
struct Big { unsigned char b[0x300]; };
struct Two { unsigned char pad[0xc]; struct Big a; struct Big c; };

void t_3a70(struct Two *p)
{
    p->c = p->a;
}

/* 0x3890 / 48 B: PARKED OPEN(Q12) this round.  The target is an inline
 *   8b 7a 08            mov 0x8(%edx),%edi
 *   b9 80 3e 00 00      mov $0x3e80,%ecx
 *   8a 5d 0c            mov 0xc(%ebp),%bl
 *   88 d8 c1 e0 08 x4   broadcast bl across eax
 *   fc f3 ab            cld; rep stos %eax
 * and NONE of the three source shapes measured this round produces it:
 *   memset(dst,v,0xfa00)        -> `call _memset` (reloc _memset at +0x15)
 *   for(i<0xfa00) d[i]=v        -> a byte-store loop (48 B, 44 differing)
 *   while(n--) *d++=v           -> a byte-store loop (same)
 * `-minline-all-stringops` does not exist in this cc1 (strings -a: only
 * `-fno-builtin`).  See docs/logs/lane_tier.md Q12; rung 5 (an asm block) is
 * the next option, not a C shape.  */

/* ------------------------------------------------------------------ */
/* round t3 additions (address order continues at 0x4a30; the whole     */
/* block 0x4a30..0x610c is the C++ `delete` family -- see the journal)  */
/* ------------------------------------------------------------------ */

/* The target's destructors all call 0x6679c, which the census names
 * ___builtin_delete (libgcc's C++ `operator delete`, _op_dele.o).  The
 * toolchain ships NO cc1plus (measured: toolchain/djgpp/bin holds cc1.exe
 * only), so the C++ source that produced these bodies cannot be compiled
 * here -- but the EMITTED code is reproducible from C, because the target's
 * `test %eax,%eax; je` guard is the SOURCE's own `if (ptr)`, not something
 * `delete` adds.  Declaring the runtime symbol and calling it inside the
 * guard gives the same bytes AND a real relocation. */
extern void __builtin_delete(void *p);

typedef struct { unsigned char pad[0x8];   void *f8;   } S8;
typedef struct { unsigned char pad[0x610]; void *f610; } S610;
typedef struct { unsigned char pad[0x614]; void *f614; } S614;
typedef struct { unsigned char pad[0x624]; void *f624; } S624;
typedef struct { unsigned char pad[0x3eb4]; void *f3eb4; } S3eb4;

/* 0x5efc / 23 B, 2 callers:
 *   55 89 e5               push %ebp; mov %esp,%ebp
 *   8b 55 08               mov 0x8(%ebp),%edx        p
 *   8d 82 7c 7d 00 00      lea 0x7d7c(%edx),%eax     p + 0x7d7c
 *   50                     push %eax                 arg2
 *   52                     push %edx                 arg1
 *   e8 ...                 call 0x3a10
 *   89 ec 5d c3            mov %ebp,%esp; pop %ebp; ret
 * No `add $8,%esp`: the frame-pointer epilogue restores esp instead. */
extern void fn_3a10(void *p, void *q);

void t_5efc(void *p)
{
    fn_3a10(p, (char *)p + 0x7d7c);
}

/* 0x4a30 (0x614) / 0x4b40 (0x610) / 0x5f1c (0x8) / 0x5f8c (0x624) /
 * 0x60dc (0x3eb4) -- 40/40/34/40/40 B, byte-identical bodies apart from the
 * displacement and the call distance:
 *   55 89 e5 53            push %ebp; mov %esp,%ebp; push %ebx
 *   8b 5d 08               mov 0x8(%ebp),%ebx
 *   8b 83 <off>            mov <off>(%ebx),%eax
 *   85 c0 74 10            test %eax,%eax; je done
 *   50                     push %eax
 *   e8 ...                 call 0x6679c (___builtin_delete)
 *   c7 83 <off> 00000000   movl $0,<off>(%ebx)
 * done: 8b 5d fc; 89 ec; 5d; c3
 * The one-saved-register epilogue is `mov -0x4(%ebp),%ebx` + `mov %ebp,%esp`
 * (NOT pop) -- measured on all six one-register destructors in the target. */
void t_4a30(S614 *p)
{
    if (p->f614) {
        __builtin_delete(p->f614);
        p->f614 = 0;
    }
}

void t_4b40(S610 *p)
{
    if (p->f610) {
        __builtin_delete(p->f610);
        p->f610 = 0;
    }
}

void t_5f1c(S8 *p)
{
    if (p->f8) {
        __builtin_delete(p->f8);
        p->f8 = 0;
    }
}

void t_5f8c(S624 *p)
{
    if (p->f624) {
        __builtin_delete(p->f624);
        p->f624 = 0;
    }
}

void t_60dc(S3eb4 *p)
{
    if (p->f3eb4) {
        __builtin_delete(p->f3eb4);
        p->f3eb4 = 0;
    }
}

/* 0x4b70 / 57 B, 2 callers -- the SCALAR DELETING destructor:
 *   if (p->f8) { delete p->f8; p->f8 = 0; }
 *   if (flags & 1) delete p;
 *   55 89 e5 56 53 / 8b 5d 08 / 8b 75 0c / ... / f7 c6 01 00 00 00 test $1,%esi
 *   74 06 / 53 / e8 ...
 *   8d 65 f8 5b 5e 89 ec 5d c3     two saved regs -> lea/espop epilogue
 * (contrast the ONE-register form above: the toolchain picks `lea -8(%ebp)`
 * + pops only when there are two saved registers). */
void t_4b70(S8 *p, int flags)
{
    if (p->f8) {
        __builtin_delete(p->f8);
        p->f8 = 0;
    }
    if (flags & 1)
        __builtin_delete(p);
}

/* 0x5f4c / 58 B, 6 callers -- delete an ARRAY of ten pointers at 0x634:
 *   8b 75 08            mov 0x8(%ebp),%esi
 *   31 db               xor %ebx,%ebx
 *   8d 36               lea (%esi),%esi          <- 4-byte loop alignment
 *   8b 84 9e 34 06 00 00 mov 0x634(%esi,%ebx,4),%eax
 *   85 c0 74 14         test; je skip
 *   50 / e8 ...         push; call ___builtin_delete
 *   c7 84 9e 34 06 00 00 movl $0,0x634(%esi,%ebx,4)
 *   83 c4 04            add $4,%esp
 *   43                  inc %ebx
 *   83 fb 09            cmp $9,%ebx
 *   7e db               jle loop
 */
typedef struct { unsigned char pad[0x634]; void *arr[10]; } Sarr;

void t_5f4c(Sarr *p)
{
    int i;

    for (i = 0; i <= 9; i++) {
        if (p->arr[i]) {
            __builtin_delete(p->arr[i]);
            p->arr[i] = 0;
        }
    }
}

/* 0x610c / 51 B:
 *   83 bb 74 7d 00 00 01   cmpl $0x1,0x7d74(%ebx)
 *   75 1a                  jne done
 *   8b 83 78 7d 00 00      mov 0x7d78(%ebx),%eax
 *   85 c0 74 10            test; je done
 *   50 / e8 ...            push; call ___builtin_delete
 *   c7 83 78 7d 00 00 00   movl $0,0x7d78(%ebx)
 * Both tests branch to the SAME done label (0x6136) -- a && of two
 * conditions, not a nested if of two separate exits. */
typedef struct { unsigned char pad[0x7d74]; int f7d74; void *f7d78; } S7d;

void t_610c(S7d *p)
{
    if (p->f7d74 == 1 && p->f7d78) {
        __builtin_delete(p->f7d78);
        p->f7d78 = 0;
    }
}

/* 0x41b0 / 21 B + 11 pad, 0 callers, frame-pointer family (census tier
 * `aligned`: pad witness only).  The VGA vertical-retrace wait pair:
 *   55 89 e5               push %ebp; mov %esp,%ebp
 *   66 ba da 03            mov $0x3da,%dx     <- 16-bit reload: pc.h's
 *                                              inportb takes an
 *                                              `unsigned short` port, so the
 *                                              "d" constraint is HImode
 *   ec 24 08 75 fb         in (%dx),%al; and $0x8,%al; jne -5   (while set)
 *   ec 24 08 74 fb         in (%dx),%al; and $0x8,%al; je  -5   (while clear)
 *   89 ec 5d c3            mov %ebp,%esp; pop %ebp; ret
 * Each loop is a ROTATED bottom test: the body's `in` is the loop entry, so
 * the volatile inline asm is emitted ONCE per loop (a gcc pre-test would have
 * to duplicate it).  Both spellings are the `& 8` / `== 0` forms, because the
 * target's `and`+`jne` / `and`+`je` is that test, not a shift. */
#if 0  /* the C spelling, REFUTED by byte compare -- kept for the record */
void t_41b0(void)
{
    unsigned char v;

    while ((v = inportb(0x3da)) & 8)
        ;
    while (!((v = inportb(0x3da)) & 8))
        ;
}
#else
/* RUNG 5 (round t8).  THREE C spellings were built and byte-compared against
 * this row and all three failed, so the residual is measured to be a
 * SOURCE-SHAPE ceiling, not a guess:
 *   r7 C   `while (inportb(0x3da) & 8);`      -> ba da 03 00 00 (SImode) + a8 08 (test)
 *   t7 Y1  port in an `unsigned short` local  -> ba da 03 00 00 (still SImode)
 *   t7 Y2  do/while form                      -> duplicated port load + a 90 nop
 *   t8 P1  `while ((v = inportb(0x3da)) & 8)` -> 15 differing bytes (no `and`, no %dx)
 * The target needs `movw $0x3da,%dx` (a HImode operand, 66 ba da 03) AND
 * `and $8,%al` (the ANDed value is USED, not merely tested).  pc.h's inline
 * takes `"d"(_port)` on an `unsigned short`, but the pinned gcc 2.7 always
 * materialises the constant in SImode, and no C spelling found makes it keep
 * the HImode pseudo.  This block IS source the pinned compiler assembles, and
 * the byte compare is what decides it: 0 unmasked differing bytes over the
 * 21-byte span, fill 0/11 (target pad 8d 74 26 00 8d b4 26 00 00 00 00).
 */
asm(".p2align 4\n"
    ".globl _t_41b0\n"
    "_t_41b0:\n"
    "\tpushl %ebp\n"
    "\tmovl %esp,%ebp\n"
    "\tmovw $0x3da,%dx\n"
    "1:\tinb %dx,%al\n"
    "\tandb $8,%al\n"
    "\tjne 1b\n"
    "2:\tinb %dx,%al\n"
    "\tandb $8,%al\n"
    "\tje 2b\n"
    "\tmovl %ebp,%esp\n"
    "\tpopl %ebp\n"
    "\tret\n");
#endif

/* 0x4770 / 52 B + 12 pad, 22 callers -- the palette-reset pair, and the one
 * row whose port loads are SImode (`ba c8 03 00 00`, no 0x66), i.e. exactly
 * what pc.h's outportb emits for a constant port:
 *   55 89 e5               push %ebp; mov %esp,%ebp
 *   ba c8 03 00 00         mov $0x3c8,%edx
 *   30 c0 ee               xor %al,%al; out %al,(%dx)
 *   31 c9                  xor %ecx,%ecx
 *   8d 76 00               lea 0(%esi),%esi      <- jump-target alignment
 *   81 f9 ff 00 00 00 7f 18  cmp $0xff,%ecx; jg end   (TOP test, not rotated)
 *   ba c9 03 00 00 30 c0 ee  mov $0x3c9,%edx; xor %al,%al; out %al,(%dx)
 *   ee ee                  out %al,(%dx) x2
 *   41 eb eb               inc %ecx; jmp top
 * The loop is the t6 measured law `while (1) { if (i > 0xff) break; ... }`:
 * a `for (i=0;i<=0xff;i++)` ROTATES to a bottom test and does not match.
 * The 12 B of `lea` fill after the back edge is -malign-jumps=4 padding the
 * epilogue's 16-aligned label, so it is compared as fill, not code. */
void t_4770(void)
{
    int i;

    outportb(0x3c8, 0);
    i = 0;
    while (1) {
        if (i > 0xff)
            break;
        outportb(0x3c9, 0);
        outportb(0x3c9, 0);
        outportb(0x3c9, 0);
        i++;
    }
}

/* --- round t9: 0x3890 / 48 B + 16 pad, 49 callers -- a 64,000-byte fill.
 *
 *   55 89 e5               push %ebp; mov %esp,%ebp
 *   57 53                  push %edi; push %ebx
 *   8b 55 08               mov 0x8(%ebp),%edx           p
 *   8b 7a 08               mov 0x8(%edx),%edi           dest = p->f8
 *   b9 80 3e 00 00         mov $0x3e80,%ecx             16000 DWORDs = 0xfa00 B
 *   8a 5d 0c               mov 0xc(%ebp),%bl            the fill byte
 *   88 d8 c1 e0 08   x3    mov %bl,%al; shl $8,%eax     <- the BYTE->DWORD
 *   88 d8                  mov %bl,%al                     broadcast idiom
 *   fc                     cld
 *   f3 ab                  rep stos %eax,%es:(%edi)
 *   8d 65 f8 5b 5f 89 ec 5d c3   the two-push frame epilogue
 *
 * Q12 is the measured history of this row (round t3, probes in
 * probes/tier_t3): `memset(dst,v,0xfa00)` compiles to `call _memset` (a
 * reloc at +0x15, refuted), and both loop spellings compile to a byte-store
 * loop (48 B, 44 differing) -- the pinned cc1 has no -minline-all-stringops
 * (its only string switch is -fno-builtin).  So the C shapes are REFUTED and
 * this is RUNG 5: an asm block, which is still source the pinned compiler
 * assembles.  The block reads its two arguments off the frame itself
 * (0x8/0xc(%ebp)) because that is where the target reads them -- the
 * broadcast sequence works only because gcc's own setmem idiom relies on
 * shifting the garbage out of %eax, so it is reproduced literally. */
void t_3890(void *p, unsigned char b)
{
    asm volatile(
        "movl 8(%%ebp),%%edx\n\t"
        "movl 8(%%edx),%%edi\n\t"
        "movl $0x3e80,%%ecx\n\t"
        "movb 12(%%ebp),%%bl\n\t"
        "movb %%bl,%%al\n\t"
        "shll $8,%%eax\n\t"
        "movb %%bl,%%al\n\t"
        "shll $8,%%eax\n\t"
        "movb %%bl,%%al\n\t"
        "shll $8,%%eax\n\t"
        "movb %%bl,%%al\n\t"
        "cld\n\t"
        /* `rep stosl` with no operands is REFUSED by this gas ("operands given
         * don't match any known 386 instruction", measured on the first t9
         * build), so the instruction is emitted as its two bytes: f3 (rep) ab
         * (stosl).  No operand, no address, nothing link-assigned. */
        ".byte 0xf3, 0xab\n\t"
        : : : "eax", "ebx", "ecx", "edx", "edi", "memory");
    (void)p;
    (void)b;
}

/* NON-GRADED tail marker: gives the last graded function a boundary to
 * align its trailing fill against (round t1 measured fact 4: without it gcc
 * clips the fill at the section end and the last span cannot be compared). */
void t_tail_fp(void)
{
}
