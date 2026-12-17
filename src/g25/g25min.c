/* g25min.c -- M5 round m06_g17: a CARRIER TU for ONE recovered function, the
 * "%s.MIN" map loader at 0x5e0c (152 B).
 *
 * WHY IT IS ITS OWN TU, AND WHY THAT IS A FINDING RATHER THAN A CONVENIENCE.
 * The target's bytes at 0x5e0c keep a FRAME POINTER (`push %ebp; mov %esp,%ebp`,
 * and the epilogue rebuilds esp from ebp).  gcc 2.7.2.1 honours that only under
 * `-fno-omit-frame-pointer`, and NOTHING IN SOURCE forces it: measured in
 * probes/m06_g17 by five source variants -- `__builtin_return_address(0)`,
 * `__builtin_frame_address(0)`, `__builtin_alloca(0)`, taking a parameter's
 * address, `volatile` on the buffer -- every one of them compiles to the
 * frameless 168-B body.  And the flag cannot go on src/g25/g25.c: that TU already
 * carries the m01_first recovered C function at 0x9ec0, whose TARGET bytes are
 * frameless (`53 8b 5c 24 08`), and adding -fno-omit-frame-pointer re-codes it
 * (+2 B, measured: the build shifted every later label by 3).
 *
 * Two functions in one synthetic TU, one frameless and one framed, therefore
 * cannot have come from one original translation unit: the row belongs to a
 * module the ORIGINAL build compiled with the frame pointer on.  This file is
 * that module's carrier -- one function, its own flags file, one plan row.
 *
 * The flags file (src/g25/flags_min.opt) is `-fno-omit-frame-pointer`.
 */
/* coffsplit's offset-0 POOL slice eats a TU's first function (s33/s38/s43 law),
 * so a one-byte anchor keeps the recovered function off object offset 0. */
void g25min_pad0(void)
{
}

/* ---- 0x5e0c / 152 B: load the ".MIN" map ----------------------------------
 * M5 round m06_g17: retired from the s65_reloc GENERATED transcription into C.
 * The bytes are the referee's (A1 = 0 on the rebuilt image, sha256 equal); this
 * is READABLE C, not recovered original source -- two C programs can compile to
 * one 152-B body, so no claim is made about the author's text.
 *
 * WHAT IT DOES.  Compose "<name>.MIN" into a 0x30-byte buffer, size a run buffer
 * from the two 16-bit counts the game struct carries (n = rows * width + 4),
 * allocate it with the runtime's operator new[], load the file into it, and
 * record in s->loaded whether the load answered 1 (deleting the buffer when it
 * did not).  The return value is 1 on BOTH paths: the answer is the flag.
 *
 * THREE SHAPE FACTS ARE MEASURED, not stylistic (probes/m06_g17/screen6.py, the
 * PINNED gas, every variant kept in the round report):
 *   - the FRAME IS KEPT, which is the flags file's whole reason (above);
 *   - there is NO local holding the allocation.  The target keeps it in ECX for
 *     the load call and RE-LOADS it from s+0x7d78 in the cold delete arm; a
 *     `void *p` local costs a third callee-saved register (`push %edi`, s in
 *     EDI) and 8 bytes;
 *   - the success arm is the TAKEN branch (`cmp $1,%eax; je`), so the source
 *     tested `!= 1` and fell through to the delete, which is how gcc threads the
 *     shared epilogue through one jump.
 * The ".MIN" format literal is NOT re-emitted here: it already exists at 0x5df9
 * in .text, emitted by another slice, so its address is used directly (a C
 * literal in this TU would emit a duplicate and break the image).
 *
 * SYMBOLS: a C identifier `g_<hex>` assembles to the link script's absolute
 * `_g_<hex>` (s44/s55 law), which keeps all four calls REAL relocations -- the
 * plan row's 4-reloc clause is satisfied by construction, not by a pinned
 * immediate.
 */
extern int   g_67bfc();                   /* sprintf           0x67bfc */
extern void *g_667b0();                   /* operator new[]    0x667b0 */
extern void  g_6679c();                   /* operator delete   0x6679c */
extern int   g_1f60();                    /* the 5-arg loader  0x1f60 */

/* `.balign 16` -- MEASURED PLACEMENT LAW (m05's, sharpened here).  gas aligns
 * inside the OBJECT, so the `.align 4,0x90` gcc emits before the cold block
 * below (B1.OPT's -malign-jumps=4, which THIS gas reads as 2**4 = 16 B) is
 * computed from the object offset, not from the vaddr: the body reaches that
 * directive exactly 0x90 B in, so the function must start at an object offset
 * 0 mod 16 for the pad to come out the target's ZERO bytes.  Without it the body
 * measures 153 B with the cold block one byte late -- and no source variant can
 * fix that, because the pad is a layout fact.  The pad bytes land in the pad0
 * slice above, which no plan row names. */
__asm__(".balign 16");

int g25_load_min(unsigned char *s, char *name)
{
    char buf[0x30];
    int n;

    g_67bfc(buf, (const char *)0x5df9, name);        /* "<name>.MIN" */
    n = *(unsigned short *)(s + 0x628) * *(unsigned short *)(s + 0x62a) + 4;
    *(void **)(s + 0x7d78) = g_667b0(n);
    n = *(unsigned short *)(s + 0x628) * *(unsigned short *)(s + 0x62a) + 4;
    if (g_1f60(*(void **)s, buf, *(void **)(s + 0x7d78), 0, n) != 1) {
        g_6679c(*(void **)(s + 0x7d78));
        *(int *)(s + 0x7d74) = 0;
    } else
        *(int *)(s + 0x7d74) = 1;
    return 1;
}
