/* g28ctor.c -- M5 round m15_5d9e0: a CARRIER TU for ONE recovered function,
 * the float routine at 0x5d9e0 (168 B).
 *
 * WHY ITS OWN TU AND ITS OWN FLAGS (measured this round).  The g28.c block
 * _t_5d9e0 spans 0x5d9e0..0x5db00 (288 B) but the plan's live slice is only
 * the first 168 B; the inner functions 0x5da90/0x5dab0/0x5dad0 are placed by
 * TO_11B0.O/TO_1070.O/TO_1090.O, so the rest of the block is dead.  The live
 * 168 B is this routine.
 *
 * At -O3 the pinned cc1 hoists the volatile limit load above the x/y stack
 * cleanup (`flds _g_5d9d4; add $0x10,%esp`); the target has the cleanup first
 * (`add $0x10,%esp; flds _g_5d9d4`).  At -O1 the same C body emits the
 * target's order byte-for-byte (screen: 168 B, only the two `call _g_6a348`
 * rel32s differ, which the linker fills).  So this carrier TU is compiled
 * with flags_o1.opt, while g28.c stays -O3.
 *
 * The `pad0` + `.balign 16` are the m06 law: coffsplit's offset-0 POOL eats a
 * TU's first function, so the recovered function starts at object offset 0x10.
 */
void g28ctor_pad0(void)
{
}

__asm__(".balign 16");

/* ---- 0x5d9e0 / 168 B: log(12800/n)/log(2), clamped to [0,14) ---------------
 * The second int argument is the live one (target reads [esp+0x1c] after
 * `sub $0x14`); the first is unused.  g_5d9d4 is volatile: the target reads it
 * with `flds _g_5d9d4` + `fcomp %st(1)`, which the pinned cc1 only emits for a
 * volatile operand.  The `goto fail` layout is load-bearing for the branch
 * direction (`jb fail` / `je fail`, success falls through).
 */
extern double g_6a348(double);
extern float g_5d9d0;
extern volatile float g_5d9d4;
extern int g_859cc;

int t_5d9e0(int a, int n)
{
    double x, y;
    float r;

    if (n == 0) {
        g_859cc = 0x1f;
        return 1;
    }
    x = g_6a348(g_5d9d0 / n);
    y = g_6a348(2.0);
    r = (float)(x / y);
    if (r >= g_5d9d4)
        goto fail;
    if (r < 0.0f)
        goto fail;
    g_859cc = (int)r;
    return 1;
fail:
    return 0;
}
