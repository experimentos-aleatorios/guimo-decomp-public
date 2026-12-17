/* g25wheel.c -- M5 round m31_6bcc: a CARRIER TU for ONE recovered function,
 * the 556-B wheel stepper at 0x6bcc.
 *
 * WHY ITS OWN TU.  The target keeps a FRAME POINTER (`push %ebp; mov %esp,%ebp`,
 * epilogue `mov %ebp,%esp; pop %ebp`); gcc emits that only under
 * -fno-omit-frame-pointer (src/g25/flags_min.opt), and g25.c itself must stay
 * frameless (the m01_first recovered 0x9ec0 body there is frameless).  The
 * function starts at object offset 0x10 via the m06 carrier law (pad0 +
 * .balign 16; coffsplit's offset-0 POOL eats the pad), which also reproduces
 * the target's own `.align` fills (the 2-B `lea (%esi),%esi` before the first
 * loop, the `jmp`+nops barrier fill before the second, the 2-B `lea` before
 * the second loop body: the block in g25.c sat at object 0x2942, 2 mod 4).
 *
 * WHAT IT DOES (read off the target's own bytes at 0x6bcc..0x6df7):
 * the per-tick wheel stepper.  It scales one table entry by 128.0 and
 * truncates it into p+0x7be0, advances a 0..0x167 rotation counter at
 * p+0x7be8 (wrapping to 0), and then, depending on `mode`:
 *   mode == 1: for each of the four wheels, draw it (g_652c) at
 *     (p->x + dx/128, p->y + dy/128) with the table entry at
 *     p+0x7bf0[p+0x7bd0[i]], advance dx/dy by the scaled deltas, reset the
 *     frame timer at p+0x7c1c every fourth tick and advance/wrap the frame
 *     index at p+0x7bd0[i] (compared with p+0x7bec), then clamp both
 *     coordinates into the play field (p+0x60c is the field width, 0x6400 /
 *     -0xc80 the vertical limits);
 *   otherwise: only the advance and the clamp.
 * The two `(int)double` temporaries are the frame's only locals: -4(%ebp)
 * keeps the control word and -8(%ebp) the truncating copy gcc loads back.
 *
 * THE SCREEN (probes/m31_6bcc/v5.c, pinned cc1 + pinned gas): 556 B, 0
 * differing after the ONE `e8` call rel32 at +0xa0 is masked (verify.py; the
 * other five 0xe8 bytes in the row are compared).  The plant (shift 1) bites.
 * The measured source detail: the index advance is an ASSIGNMENT statement
 * (`x += 1; if (x >= count) x = 0;`) -- written as `if (++x >= count)` the
 * pinned cc1 computes x+1 twice (`lea`+`inc`), 2 B longer than the target.
 *
 * Removing the g25.c block (object slice 556 B = 0x22C, G25_2942.O) shifts
 * every later G25 object offset by -0x22C; probes/m31_6bcc/layout_m31.tsv and
 * trim_m31.tsv carry that shift, and the 0x6bcc row names this carrier's
 * GWH_0010.O slice (prefix GWH; G25C/GM2 are already g25ctor).
 *
 * READABLE C, NOT recovered original source.
 */
void g25wheel_pad0(void)
{
}

__asm__(".balign 16");

extern double g_6bb8;
extern double g_732ac[];
extern void g_652c(char *, int, int, int, int, int);

void t_6bcc(char *p, int mode)
{
    int i;

    *(int *)(p + 0x7be0) = (int)(g_6bb8 * g_732ac[*(int *)(p + 0x7be8)]);
    if (++*(int *)(p + 0x7be8) > 0x167)
        *(int *)(p + 0x7be8) = 0;

    if (mode == 1) {
        for (i = 0; i <= 3; i++) {
            g_652c(p,
                   ((int *)(p + 0x7bf0))[((int *)(p + 0x7bd0))[i]],
                   *(short *)(p + 0x668) + (((int *)(p + 0x7bb0))[i] >> 7),
                   *(short *)(p + 0x66a) + (((int *)(p + 0x7bc0))[i] >> 7),
                   0, 0);
            ((int *)(p + 0x7bb0))[i] += *(int *)(p + 0x7be0);
            ((int *)(p + 0x7bc0))[i] += *(int *)(p + 0x7be4);
            if (*(int *)(p + 0x7c1c) == 0) {
                *(int *)(p + 0x7c1c) = 4;
                ((int *)(p + 0x7bd0))[i] += 1;
                if (((int *)(p + 0x7bd0))[i] >= *(int *)(p + 0x7bec))
                    ((int *)(p + 0x7bd0))[i] = 0;
            } else {
                *(int *)(p + 0x7c1c) -= 1;
            }
            if (((int *)(p + 0x7bb0))[i] >= *(int *)(p + 0x60c) << 7)
                ((int *)(p + 0x7bb0))[i] = -0xc80;
            if (((int *)(p + 0x7bb0))[i] < -0xc80)
                ((int *)(p + 0x7bb0))[i] = (*(int *)(p + 0x60c) - 1) << 7;
            if (((int *)(p + 0x7bc0))[i] > 0x63ff)
                ((int *)(p + 0x7bc0))[i] = -0xc80;
            if (((int *)(p + 0x7bc0))[i] < -0xc80)
                ((int *)(p + 0x7bc0))[i] = 0x6400;
        }
    } else {
        for (i = 0; i <= 3; i++) {
            ((int *)(p + 0x7bb0))[i] += *(int *)(p + 0x7be0);
            ((int *)(p + 0x7bc0))[i] += *(int *)(p + 0x7be4);
            if (((int *)(p + 0x7bb0))[i] >= *(int *)(p + 0x60c) << 7)
                ((int *)(p + 0x7bb0))[i] = -0xc80;
            if (((int *)(p + 0x7bb0))[i] < -0xc80)
                ((int *)(p + 0x7bb0))[i] = (*(int *)(p + 0x60c) - 1) << 7;
            if (((int *)(p + 0x7bc0))[i] > 0x63ff)
                ((int *)(p + 0x7bc0))[i] = -0xc80;
            if (((int *)(p + 0x7bc0))[i] < -0xc80)
                ((int *)(p + 0x7bc0))[i] = 0x6400;
        }
    }
}
