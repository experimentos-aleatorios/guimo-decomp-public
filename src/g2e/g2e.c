/* g2e.c -- the PALETTE band's row 0x3890 (48 B), MATCHED against the target's
 * own bytes (round s31_voc, series S, continuing S29/S30's row set).
 *
 * 0x3890 is the band's buffer CLEAR: `memset(s->buf, c, 0xfa00)` -- the buffer
 * pointer is at +0x8 and the fill byte is arg2 (`mov bl,BYTE [ebp+0xc]`).
 *
 * WHY RUNG 5 (a whole-body asm block, 33 B of it).  MEASURED, not assumed:
 *   - five `memset` spellings (plain, `__builtin_memset`, 64000, 0x3e80*4,
 *     long*) all compile to a CALL to memset (`e8 .. 67818`), 45 of 48 B
 *     differing, because THIS gcc only expands memset inline for other shapes;
 *   - `-minline-all-stringops` does not exist in this gcc (measured: cc1.exe
 *     "Invalid option `inline-all-stringops'"), so the flag rung is refuted;
 *   - the target's own 0x34c0 row (src/g2/g2.c) CALLS memset for the same size
 *     with a constant 0, so the call form is legal in this toolchain -- the
 *     inline broadcast of 0x3890 is a compiler-generation fact.
 * The target's 33 B body is: `mov 0x8(%edx),%edi; mov $0x3e80,%ecx;
 * mov 0xc(%ebp),%bl` + the 32-bit broadcast (4x `mov %bl,%al` / `shl $8`) +
 * `cld; rep stosl`.  Prologue (`push ebp; mov ebp,esp; push edi; push ebx`) and
 * epilogue (`lea esp,[ebp-8]; pop ebx; pop edi; mov esp,ebp; pop ebp; ret`) are
 * still the COMPILER's: the callee-saved clobber list is what makes gcc emit
 * exactly those pushes, in exactly that order.
 *
 * RE-DERIVE:  sh probes/s31_voc/build_tu.sh
 *             python3 probes/s30_palrows/rowsdiff.py 0x3890 48 \
 *                 ../guimo-decomp-5th-work/probes/s31_voc/build/G2E.O g2e_3890g
 *             -> "MATCHED  MATCH" (0 differing of 48 B)
 *
 * `rep stosl` is written as two `.byte`s: this gas rejects `rep stosl` with the
 * operand-less form ("operands given don't match any known 386 instruction").
 */

typedef struct G2E {
    char pad[8];
    unsigned char *buf;         /* +0x8 -- the row reads `mov 0x8(%edx),%edi` */
} G2E;

/* A one-byte anchor so the FIRST real row does not sit at object offset 0:
 * coffsplit's planner treats offset 0 as a head pad (s28/s29 law).  NOT
 * placed; claims no target byte. */
void g2e_pad0(void)
{
}

void g2e_3890(G2E *s, unsigned char c)
{
    __asm__ __volatile__(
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
        ".byte 0xf3\n\t"
        ".byte 0xab"
        : : : "eax", "ebx", "ecx", "edx", "edi", "memory");
}
