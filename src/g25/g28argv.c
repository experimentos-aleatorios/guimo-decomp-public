/* g28argv.c -- M5 round m35_578dc: a CARRIER TU for ONE recovered function,
 * the 476-B argv option scanner at 0x578dc.
 *
 * WHY ITS OWN TU.  The g28.c block sat at object offset 0x381C (0xC mod 16),
 * while every aligned label inside the target is a multiple of 16 RELATIVE TO
 * THE FUNCTION: the 3-B `lea 0x0(%esi),%esi` ends +0x20, the 9-B
 * `lea (%esi),%esi` + `lea 0x0(%esi,%eiz,1),%esi` ends +0x1B0, and the 2-B
 * `lea (%esi),%esi` ends +0x1D0.  Under the build's -malign-loops=2 /
 * -malign-jumps=4 those are gas `.align 2` / `.align 4` directives relative to
 * the SECTION, so the original function must have been 16-aligned in its
 * object.  The m06 carrier law fixes it: an empty pad0 + `.balign 16` puts the
 * function at object 0x10 (0 mod 16).  The target is FRAMELESS (`sub $4,%esp;
 * push %edi; push %esi; push %ebx`), so this carrier uses the TU's own chain
 * (gcc.opt + flags_sem.opt: -O3, no frame pointer, -malign-functions=0), not
 * flags_min.
 *
 * WHAT IT DOES (read off the target's own bytes at 0x578dc..0x57ab8):
 * g_732a4/g_732a8 are argv/argc and g_674ac is the strcmp-like helper (0 on
 * equal).  Over argv[1..argc-1] it sets p->[0x4e90] on "-NOSOUND" and g_85130
 * on "-LOWMEM"; if the argument is any of the help spellings ("-HELP",
 * "/HELP", "-H", "/H", "-O", "/O", "-?", "/?", "?" or "-OPTIONS") it sets a
 * local flag, then prints the usage line with g_6939c, calls g_65368 and
 * g_693c4(1) (the DJGPP exit() path at 0x693c4, which does not return --
 * see the noreturn declaration).  The second `if (ret == 1)` block is dead in
 * the bytes (`edi` is zeroed and never written) and is transcribed as-is.  The
 * string literals live at 0x5786c.. (the `_t_5786c` data row of g61.c), so the
 * addresses are written as constants.
 *
 * THE SCREEN (probes/m35_578dc/v1.c, pinned cc1 + pinned gas): 476 B, 0
 * differing after the SEVENTEEN `e8` call rel32s are masked (verify.py); the
 * plant (drop one object byte) bites (475 vs 476).  The measured source facts:
 * (a) the loop condition is `i < g_732a8` (the entry `cmp %ebx,_g_732a8;
 * jle` skips when argc <= i); `i <= argc` changes the entry and bottom
 * branches to jl/jge;
 * (b) g_693c4 is exit() and must be declared noreturn, or gcc emits the
 * pending `add $8,%esp` / `add $4,%esp` after the calls and loses the two
 * 16-byte jump-align fills (compare with -fomit-frame-pointer,
 * clear_pending_stack_adjust in expr.c:8749 only clears when the frame
 * pointer is kept);
 * (c) the help test is a single `||` chain over the ten spellings, which is
 * exactly the target's one shared `movb $1,0xc(%esp)` block (the last
 * condition inverts to `jne` over it).
 *
 * Removing the g28.c block (object slice 476 B = 0x1DC, G28_381C.O) shifts
 * every later G28 object offset by -0x1DC (12 placed names in layout_m35.tsv);
 * the 0x578dc row names this carrier's G8A_0010.O slice (prefix G8A).
 *
 * READABLE C, NOT recovered original source.
 */
void g28argv_pad0(void)
{
}

__asm__(".balign 16");

extern char **g_732a4;
extern int g_732a8;
extern int g_85130;
extern int g_674ac(char *, char *);
extern void g_6939c(char *);
extern void g_65368(void);
extern void g_693c4(int) __attribute__((noreturn));

int t_578dc(char *p)
{
    int ret = 0;
    int i;
    char help;

    for (i = 1; i < g_732a8; i++) {
        if (g_674ac(g_732a4[i], (char *)0x5786c) == 0)
            *(int *)(p + 0x4e90) = 1;
        if (g_674ac(g_732a4[i], (char *)0x57875) == 0)
            g_85130 = 1;
        help = 0;
        if (g_674ac(g_732a4[i], (char *)0x5787d) == 0
            || g_674ac(g_732a4[i], (char *)0x57883) == 0
            || g_674ac(g_732a4[i], (char *)0x57889) == 0
            || g_674ac(g_732a4[i], (char *)0x5788c) == 0
            || g_674ac(g_732a4[i], (char *)0x5788f) == 0
            || g_674ac(g_732a4[i], (char *)0x57892) == 0
            || g_674ac(g_732a4[i], (char *)0x57895) == 0
            || g_674ac(g_732a4[i], (char *)0x57898) == 0
            || g_674ac(g_732a4[i], (char *)0x4c01c) == 0
            || g_674ac(g_732a4[i], (char *)0x5789b) == 0)
            help = 1;
        if (help != 0) {
            g_6939c((char *)0x578a4);
            g_65368();
            g_693c4(1);
        }
    }
    if (ret == 1) {
        g_65368();
        g_693c4(1);
    }
    return 1;
}
