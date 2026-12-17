/* g25steer.c -- M5 round m32_6dfc: a CARRIER TU for ONE recovered function,
 * the 556-B wheel stepper at 0x6dfc.
 *
 * WHY ITS OWN TU.  The target keeps a FRAME POINTER (`push %ebp; mov %esp,%ebp`,
 * epilogue `lea -8(%ebp),%esp; ...; mov %ebp,%esp; pop %ebp`); gcc emits that
 * only under -fno-omit-frame-pointer (src/g25/flags_min.opt), and g25.c itself
 * must stay frameless (the m01_first recovered 0x9ec0 body there is frameless).
 * The function starts at object offset 0x10 via the m06 carrier law (pad0 +
 * .balign 16), which also reproduces the target's own `.align` fills (the two
 * 6-B `lea 0x0(%esi),%esi` before the first table-reset arm, the 4-B
 * `lea 0x0(%esi,%eiz,1),%esi` before the second, and the 8-B barrier fill
 * before the else loop): the block in g25.c sat at object 0x2942, and the
 * target's original function sat 16-aligned in ITS object.
 *
 * WHAT IT DOES (read off the target's own bytes at 0x6dfc..0x7028):
 * the per-tick wheel stepper, the sibling of the row retired in m31 (0x6bcc).
 * Depending on `mode`:
 *   mode == 1: for each of the four wheels, draw it (g_652c) at
 *     (p->x + p+0x7c20[i], p->y + p+0x7c30[i]) with the table entry
 *     p+0x7c54[p+0x7c40[i]], then move the wheel by (-4,+4), pick a new
 *     frame index from the scrolling table at 0x7512c modulo p+0x7c50, and
 *     clamp: x < -25 wraps to p+0x60c-1; y > 199 drops the wheel back into
 *     the field at a table-picked x - 25 with y = 0;
 *   otherwise: the same move / pick / clamp without the draw.
 * No stack slots: the frame is only the saved ebp/esi/ebx.
 *
 * PICK is the scrolling-table generator: PICK(divisor, bias) returns
 * (table[index] % divisor) - bias and advances the index, wrapping it to 0
 * (and the table to [0]) once it passes 0x3fff.  A GNU statement expression
 * is used because the pinned cc1 then emits the divisor load, the two arms and
 * the join in the target's own order (measured in v2 -> v3: without it the
 * same 556 B come out with the `add $0x18,%esp` slot and the `- 25` in the
 * joined block).
 *
 * THE SCREEN (probes/m32_6dfc/v3.c, pinned cc1 + pinned gas): 556 B, 0
 * differing after the ONE `e8` call rel32 at +0x47 is masked (verify.py;
 * the row has no other 0xe8 byte, asserted).  The plant (shift 1) bites.
 *
 * Removing the g25.c block (object slice 556 B = 0x22C, G25_2942.O) shifts
 * every later G25 object offset by -0x22C; probes/m32_6dfc/layout_m32.tsv and
 * trim_m32.tsv carry that shift, and the 0x6dfc row names this carrier's
 * GWS_0010.O slice (prefix GWS; G25C/GM2 are g25ctor, GWH is g25wheel).
 *
 * READABLE C, NOT recovered original source.
 */
void g25steer_pad0(void)
{
}

__asm__(".balign 16");

extern int g_8512c;             /* scrolling index into the table at 0x7512c */
extern int g_7512c[];           /* 0x4000-entry word table */
extern void g_652c();

#define PICK(n, c) ({ int _d = (n); int _r; \
    if (g_8512c <= 0x3fff) _r = g_7512c[g_8512c++] % _d - (c); \
    else { g_8512c = 0; _r = g_7512c[0] % _d - (c); } \
    _r; })

void t_6dfc(char *p, int mode)
{
    int i;

    if (mode == 1) {
        for (i = 0; i <= 3; i++) {
            g_652c(p,
                   ((int *)(p + 0x7c54))[((int *)(p + 0x7c40))[i]],
                   *(short *)(p + 0x668) + ((int *)(p + 0x7c20))[i],
                   *(short *)(p + 0x66a) + ((int *)(p + 0x7c30))[i],
                   0, 0);
            ((int *)(p + 0x7c20))[i] -= 4;
            ((int *)(p + 0x7c30))[i] += 4;
            ((int *)(p + 0x7c40))[i] = PICK(*(int *)(p + 0x7c50), 0);
            if (((int *)(p + 0x7c20))[i] < -0x19)
                ((int *)(p + 0x7c20))[i] = *(int *)(p + 0x60c) - 1;
            if (((int *)(p + 0x7c30))[i] > 0xc7) {
                ((int *)(p + 0x7c20))[i] = PICK(*(int *)(p + 0x60c) + 0x19, 0x19);
                ((int *)(p + 0x7c30))[i] = 0;
            }
        }
    } else {
        for (i = 0; i <= 3; i++) {
            ((int *)(p + 0x7c20))[i] -= 4;
            ((int *)(p + 0x7c30))[i] += 4;
            ((int *)(p + 0x7c40))[i] = PICK(*(int *)(p + 0x7c50), 0);
            if (((int *)(p + 0x7c20))[i] < -0x19)
                ((int *)(p + 0x7c20))[i] = *(int *)(p + 0x60c) - 1;
            if (((int *)(p + 0x7c30))[i] > 0xc7) {
                ((int *)(p + 0x7c20))[i] = PICK(*(int *)(p + 0x60c) + 0x19, 0x19);
                ((int *)(p + 0x7c30))[i] = 0;
            }
        }
    }
}
