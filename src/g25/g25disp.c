/* g25disp.c -- M5 round m33_16410: a CARRIER TU for ONE recovered function,
 * the 472-B state dispatcher at 0x16410.
 *
 * WHY ITS OWN TU.  The g25.c block sat at object offset 0x8FAA (0xA mod 16),
 * while every jump target the body 16-aligns (the four switch arms and the two
 * post-switch joins) is at a FUNCTION-relative multiple of 0x10 in the target:
 * the target's own fills are the 4-B `lea 0x0(%esi,%eiz,1),%esi` before +0x70,
 * the 1-B nops before +0x80/+0x90, the 6-B `lea 0x0(%esi),%esi` before +0xA0,
 * the 4-B + 7-B pair before +0xE0 and the 2-B + 7-B pair before +0x170.  Inside
 * g25.c a C body would take its `.align` from section offset 0x8FAA and re-pad
 * at the wrong places.  The m06 carrier law fixes it: an empty pad0 + `.balign
 * 16` puts the function at object 0x10 (0 mod 16), so every function-relative
 * 0x10 boundary is also a section 0x10 boundary.  The target is FRAMELESS
 * (`push %ebx; mov 0x8(%esp),%ebx`), so this carrier uses the TU's own chain
 * (gcc.opt + flags_sem.opt: -O3, no frame pointer, -malign-functions=0), not
 * flags_min.
 *
 * WHAT IT DOES (read off the target's own bytes at 0x16410..0x165e8):
 * a per-tick state dispatcher on p->f0.  When p->c0 is already set it skips to
 * the common tail and only clears p->bc if p->70 == 1.  On the first entry it
 * seeds c0=1, 6c=0, 78=1, bc=1, fc=0, 1b0=5, then calls one of four handlers
 * by state: state 3 -> g_16c60(p,2,0), 4 -> g_19540(p,2,0), 1 -> g_16780(p,2),
 * 2 -> g_168b0(p,2); state 0 and out-of-range fall straight through.  It then
 * reads p->20: for 2/7/9 with p->ec==0 it clears b8 and jumps to the final
 * g_165f0; otherwise it sets b8=1, clears the 16-bit a8 when p->64==3, calls
 * g_1a450(p,0,0), and when p->20==3 && p->1b8==1 calls g_4b6b0(p->14,
 * p->40>>7, p->44>>7) (the shifts are logical: the fields are unsigned).  When
 * p->20 != 2 it follows p->14's tables: if the int at +0x1f5e8's +0xc is
 * nonzero it calls g_165f0(p, *(int *)(p->14 + 0x1f550) + 1).  Every path
 * reaches g_165f0(p, *(int *)(p->5c + 8)).  The common tail then turns off
 * b8/bc and arms 104=1 when b8==1 && f0==0, sets a4=6, and sets b4=3 when both
 * bc and b8 are zero.
 *
 * THE SCREEN (probes/m33_16410/v2.c, pinned cc1 + pinned gas): 472 B, 0
 * differing after the eight `e8` call rel32s are masked (verify.py); the plant
 * (shift 1) bites.  Two measured source laws: (a) the leading `test %eax,%eax;
 * je join` is a guard `if (f0 != 0)` around a four-case switch -- the switch
 * alone (count 4 < CASE_VALUES_THRESHOLD 5) emits the compare tree but with no
 * zero test, and the five-case form would pass the threshold; (b) the switch
 * bodies are laid out in SOURCE order, and the target's order is 3, 4, 1, 2
 * (gcc hoists the decision tree but emits the bodies where they are parsed,
 * stmt.c expand_end_case -> reorder_insns).  The two 3-argument handlers take
 * (p, 2, 0): the target pushes 0 first, then 2, then p (cdecl right-to-left).
 *
 * Removing the g25.c block (object slice 472 B = 0x1D8, G25_8FAA.O) shifts
 * every later G25 object offset by -0x1D8; probes/m33_16410/layout_m33.tsv and
 * trim_m33.tsv carry that shift, and the 0x16410 row names this carrier's
 * GDX_0010.O slice (prefix GDX).
 *
 * READABLE C, NOT recovered original source.
 */
void g25disp_pad0(void)
{
}

__asm__(".balign 16");

extern void g_16c60(char *p, int a, int b);
extern void g_19540(char *p, int a, int b);
extern void g_16780(char *p, int a);
extern void g_168b0(char *p, int a);
extern void g_1a450(char *p, int a, int b);
extern void g_4b6b0(int a, unsigned b, unsigned c);
extern void g_165f0(char *p, int a);

void t_16410(char *p)
{
    if (*(int *)(p + 0xc0) == 0) {
        *(int *)(p + 0xc0) = 1;
        *(int *)(p + 0x6c) = 0;
        *(int *)(p + 0x78) = 1;
        *(int *)(p + 0xbc) = 1;
        *(int *)(p + 0xfc) = 0;
        *(int *)(p + 0x1b0) = 5;

        if (*(int *)(p + 0xf0) != 0)
            switch (*(int *)(p + 0xf0)) {
            case 3:
                g_16c60(p, 2, 0);
                break;
            case 4:
                g_19540(p, 2, 0);
                break;
            case 1:
                g_16780(p, 2);
                break;
            case 2:
                g_168b0(p, 2);
                break;
            }

        {
            int v = *(int *)(p + 0x20);

            if ((v == 2 || v == 7 || v == 9) && *(int *)(p + 0xec) == 0) {
                *(int *)(p + 0xb8) = 0;
            } else {
                *(int *)(p + 0xb8) = 1;
                if (*(int *)(p + 0x64) == 3)
                    *(short *)(p + 0xa8) = 0;
                g_1a450(p, 0, 0);
                if (*(int *)(p + 0x20) == 3 && *(int *)(p + 0x1b8) == 1)
                    g_4b6b0(*(int *)(p + 0x14),
                            *(unsigned int *)(p + 0x40) >> 7,
                            *(unsigned int *)(p + 0x44) >> 7);
                if (*(int *)(p + 0x20) != 2) {
                    char *q = *(char **)(p + 0x14);

                    if (*(int *)(*(char **)(q + 0x1f5e8) + 0xc) != 0)
                        g_165f0(p, *(int *)(q + 0x1f550) + 1);
                }
            }
        }
        g_165f0(p, *(int *)(*(char **)(p + 0x5c) + 8));
    } else if (*(int *)(p + 0x70) == 1) {
        *(int *)(p + 0xbc) = 0;
    }

    if (*(int *)(p + 0xb8) == 1 && *(int *)(p + 0xf0) == 0) {
        *(int *)(p + 0xb8) = 0;
        *(int *)(p + 0xbc) = 0;
        *(int *)(p + 0x104) = 1;
    }
    *(int *)(p + 0xa4) = 6;
    if (*(int *)(p + 0xbc) == 0 && *(int *)(p + 0xb8) == 0)
        *(int *)(p + 0xb4) = 3;
}
