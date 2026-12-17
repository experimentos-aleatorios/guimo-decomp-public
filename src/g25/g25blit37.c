/* g25blit37.c -- recovered C body for row 0x37f0 (160 B, 0 relocs).
 *
 * Separate TU on purpose: the target keeps a frame pointer (`push %ebp;
 * mov %esp,%ebp; sub $4,%esp`) and gcc 2.7.2.1 emits that only under
 * -fno-omit-frame-pointer.  The G25 TU (src/g25/g25.c) cannot take that flag:
 * recompiling it at -fno-omit changes _g25_pad0, _t_09940 and _t_09ec0
 * (probes/m63_37f0/instruments/frameflag_m63.py measures 3 functions /
 * 501 assembly lines), so this row is carried by its own module compiled with
 * src/g25/flags_min.opt, exactly like g25min.c / g25ctor.c.
 *
 * The only assembly here is the two `loop` sequences the pinned cc1 cannot
 * emit (no loop template; docs/ASM_POLICY.md authorizes these two bytes).
 * Everything else -- prologue, mode dispatch, frame and epilogue -- is C.
 * Target row 0x37f0..0x3890, 160 B, 0 relocs:
 *   mode 0 (+0x20): mov 0x8(%ebp),%edx / mov -0x4(%ebp),%esi /
 *                   mov 0x8(%edx),%edi / mov $0x3e80,%ecx / cld /
 *                   rep movsl (f3 a5) / jmp epilogue
 *   mode 1 (+0x40): mov 0x8(%ebp),%edx / mov -0x4(%ebp),%esi /
 *                   mov 0x8(%edx),%edi / mov $0x0,%eax /
 *                   mov $0x3e80,%ecx / <byte-chain loop, +0x53..+0x85>
 * The two `loop` opcodes are e2 f2 (+0x5f) and e2 bd (+0x94).
 *
 * Authority: probes/m63_37f0/screen.py -> RESULT: PASS, differing: 0.
 */
void t_037f0(char * volatile p, char *q, int mode)
{
    register int md __asm__("eax");
    unsigned char * volatile s = (unsigned char *)q + 4;
    md = mode;
    switch (md) {
    case 0: {
        register char *pp __asm__("edx");
        register unsigned char *t __asm__("esi");
        register unsigned char *d __asm__("edi");
        pp = p;
        t = s;
        d = *(unsigned char **)(pp + 8);
        /* target +0x19: mov $0x3e80,%ecx ; cld ; rep movsl (f3 a5) */
        __asm__ volatile (
            "movl $16000, %%ecx\n\t"
            "cld\n\t"
            ".byte 0xf3, 0xa5\n\t"
            : "=S" (t), "=D" (d)
            : "0" (t), "1" (d)
            : "ecx", "memory");
        __asm__ volatile ("" : : "r" (t), "r" (d));
        break;
    }
    case 1: {
        register char *pp __asm__("edx");
        register unsigned char *t __asm__("esi");
        register unsigned char *d __asm__("edi");
        pp = p;
        t = s;
        d = *(unsigned char **)(pp + 8);
        /* target +0x39: mov $0x0,%eax ; mov $0x3e80,%ecx ; byte-chain loop */
        __asm__ volatile (
            "movl $0, %%eax\n\t"
            "movl $16000, %%ecx\n\t"
            ".Lm63_head:\n\t"
            "movl (%%esi), %%ebx\n\t"
            "cmpl %%eax, %%ebx\n\t"
            "jne .Lm63_test0\n\t"
            "addl $4, %%esi\n\t"
            "addl $4, %%edi\n\t"
            "loop .Lm63_head\n\t"
            "jmp .Lm63_done\n\t"
            ".Lm63_store0:\n\t"
            "movb %%bl, (%%edi)\n\t"
            "jmp .Lm63_inc1\n\t"
            ".Lm63_store1:\n\t"
            "movb %%bl, (%%edi)\n\t"
            "jmp .Lm63_inc2\n\t"
            ".Lm63_store2:\n\t"
            "movb %%bl, (%%edi)\n\t"
            "jmp .Lm63_inc3\n\t"
            ".Lm63_store3:\n\t"
            "movb %%bl, (%%edi)\n\t"
            "jmp .Lm63_inc4\n\t"
            ".Lm63_test0:\n\t"
            "cmpb %%al, %%bl\n\t"
            "jne .Lm63_store0\n\t"
            ".Lm63_inc1:\n\t"
            "incl %%edi\n\t"
            "incl %%esi\n\t"
            "shrl $8, %%ebx\n\t"
            "cmpb %%al, %%bl\n\t"
            "jne .Lm63_store1\n\t"
            ".Lm63_inc2:\n\t"
            "incl %%edi\n\t"
            "incl %%esi\n\t"
            "shrl $8, %%ebx\n\t"
            "cmpb %%al, %%bl\n\t"
            "jne .Lm63_store2\n\t"
            ".Lm63_inc3:\n\t"
            "incl %%edi\n\t"
            "incl %%esi\n\t"
            "shrl $8, %%ebx\n\t"
            "cmpb %%al, %%bl\n\t"
            "jne .Lm63_store3\n\t"
            ".Lm63_inc4:\n\t"
            "incl %%edi\n\t"
            "incl %%esi\n\t"
            "loop .Lm63_head\n\t"
            ".Lm63_done:\n\t"
            : "=S" (t), "=D" (d)
            : "0" (t), "1" (d)
            : "eax", "ebx", "ecx", "memory");
        __asm__ volatile ("" : : "r" (t), "r" (d));
        break;
    }
    }
}
