/* g25menu.c -- M5 round m39_1b430: a CARRIER TU for ONE recovered function,
 * the 716-B two-stage menu/state dispatcher at 0x1b430.
 *
 * WHY ITS OWN TU.  The g25.c block sat at object offset 0xD2CA (0xA mod 16)
 * while the target function 0x1b430 is 0 mod 16 and the function's own
 * alignment fills are function-relative multiples of 0x10 (every jump-table
 * case body starts at +0xNN0).  Inside g25.c a C body would take its `.align`
 * from section offset 0xD2CA and re-pad at the wrong places.  The m06 carrier
 * law fixes it: an empty pad0 + `.balign 16` puts the function at object 0x10
 * (0 mod 16).  The target is FRAMELESS (`push %ebx; mov 0x8(%esp),%ebx`), so
 * this carrier uses the TU's own chain (gcc.opt + flags_sem.opt: -O3, no frame
 * pointer, -malign-functions=0), the same chain g25disp.c/g60sps.c use.
 *
 * THE C.  Stage 1 maps p->0x328 (0..3) to p->0x32c (0->2, 1->3, 2->1, 3->0),
 * default returns.  Stage 2 is a NINE-entry jump table on the unsigned byte
 * p[0x18 + p->0x32c] (case values 1..9; 4 and 5 are table gaps that fall to
 * the switch exit).  Source case order is the target body order
 * 7,6,8,9,2,3,1; cases 7/6/2 share the g_12a70/g_a790 continuation through
 * two source labels, case 3 has its own copy of the same block, and the switch
 * exit repeats the block once more with a leading p->0x338 test.
 *
 * THREE MEASURED SOURCE DEVICES (each reproduces ONE target window; see
 * probes/m39_1b430/report.txt):
 *   (a) the tile-byte load's SIB.  The target prints 0x18(%eax,%ebx,1)
 *       (base eax = p->0x32c, index ebx = p).  The natural spelling
 *       `p + 0x18 + *(int *)(p + 0x32c)` prints the reversed SIB
 *       (base ebx); `(char *)((int)p + *(int *)(p + 0x32c)) + 0x18` gives the
 *       target's order at no instruction cost.
 *   (b) the g_12a70 / g_a790 stack adjust.  The target flushes the pending
 *       `add $4,%esp` after g_12a70 BEFORE the g_a790 push.  A source label
 *       before the g_a790 call (expand_label -> do_pending_stack_adjust) is
 *       what flushes it; the two labels are also the case6/case2 jump targets.
 *   (c) the p->0x9c swap is written `if (x == 0) x = 3; else x = 0;` in ALL
 *       three copies.  The target's branches are `je` (cases 7/6/2 and case 3,
 *       whose set3/set0 blocks the compiler merges) and `jne` (the switch-exit
 *       copy); the opposite source polarity flips both bytes.
 *
 * Layout: the removed object slice is G25_D2CA.O (0xD2CA..0xD596, 716 B), so
 * the one later placed G25 name shifts -0x2CC (G25_D596.O -> G25_D2CA.O); the
 * 0x1b430 plan row names GM3_0010.O.  Split prefix GM3 (GM1/GM2 used).
 */
void g25menu_pad0(void)
{
}

__asm__(".balign 16");

extern int g_108d0(void *);
extern void g_12a70(void *);
extern int g_a790(void *);
extern int g_4be20(void *, void *);

void t_1b430(char *p)
{
    if (g_108d0(p) == 1)
        *(int *)(p + 0x314) = *(int *)(p + 0x18);
    if (*(int *)(p + 0xa4) == 3)
        g_12a70(p);
    switch (*(int *)(p + 0x328)) {
    case 0:
        *(int *)(p + 0x32c) = 2;
        break;
    case 1:
        *(int *)(p + 0x32c) = 3;
        break;
    case 2:
        *(int *)(p + 0x32c) = 1;
        break;
    case 3:
        *(int *)(p + 0x32c) = 0;
        break;
    default:
        return;
    }
    switch (*(unsigned char *)((char *)((int)p + *(int *)(p + 0x32c)) + 0x18)) {
    case 7:
        if (*(unsigned int *)(p + 0xa4) - 1 > 1)
            break;
        *(int *)(p + 0x9c) = 0;
    L12a70:
        g_12a70(p);
    La790:
        if (g_a790(p) == 0 && (*(unsigned int *)(p + 0xa4) - 1 <= 1)) {
            if (*(int *)(p + 0x9c) == 0)
                *(int *)(p + 0x9c) = 3;
            else
                *(int *)(p + 0x9c) = 0;
            *(int *)(p + 0x334) = 0;
            *(int *)(p + 0x328) = 4;
        }
        *(int *)(p + 0x338) = 1;
        break;
    case 6:
        if (*(unsigned int *)(p + 0xa4) - 1 > 1)
            break;
        *(int *)(p + 0x9c) = 3;
        goto L12a70;
    case 8:
        if (*(int *)(p + 0xa4) == 4)
            break;
        g_12a70(p);
        *(int *)(p + 0x338) = 1;
        break;
    case 9:
        if (*(int *)(p + 0xa4) == 3)
            *(int *)(p + 0xa4) = 4;
        *(int *)(p + 0x338) = 1;
        break;
    case 2:
        *(int *)(p + 0x9c) = 3;
        goto La790;
    case 3:
        *(int *)(p + 0x9c) = 0;
        if (g_a790(p) == 0 && (*(unsigned int *)(p + 0xa4) - 1 <= 1)) {
            if (*(int *)(p + 0x9c) == 0)
                *(int *)(p + 0x9c) = 3;
            else
                *(int *)(p + 0x9c) = 0;
            *(int *)(p + 0x334) = 0;
            *(int *)(p + 0x328) = 4;
        }
        *(int *)(p + 0x338) = 1;
        break;
    case 1:
        *(int *)(p + 0x334) = 0;
        *(int *)(p + 0x328) = 4;
        g_4be20(*(void **)(p + 0x14), (void *)0x1b420);
        break;
    }
    if (*(int *)(p + 0x338) == 0) {
        if (g_a790(p) != 0)
            return;
        if (*(unsigned int *)(p + 0xa4) - 1 > 1)
            return;
        if (*(int *)(p + 0x9c) == 0)
            *(int *)(p + 0x9c) = 3;
        else
            *(int *)(p + 0x9c) = 0;
        *(int *)(p + 0x334) = 0;
        *(int *)(p + 0x328) = 4;
    } else {
        *(int *)(p + 0x338) = 0;
    }
}
