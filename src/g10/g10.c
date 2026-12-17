/* g10.c -- round s43_twins: two rows of the LOW band, matched at the OBJECT
 * level on the first build (only the `call rel32` operands differ, i.e. exactly
 * the object's relocation bytes).
 *
 *   0x1ce24  67 B   guard g_150c0 -> a 3-way dispatch on its result
 *   0x1b3c0  96 B   guard g_a790   -> a range test on +0xa4, then field writes
 *
 * Both are `push %ebx; mov %ebx,[esp+8]; push %ebx; call X; add $4,%esp` --
 * the s41 guard-call shape with a different callee -- and both CLOSE with two
 * written-out epilogues (each `pop %ebx; ret`), so the source has a `return`
 * after the first block and a fall-through at the end.
 */
#define LI(s,o)   (*(int *)((char *)(s) + (o)))
#define SI(s,o,v) (*(int *)((char *)(s) + (o)) = (v))

/* A one-byte anchor so the FIRST real function does not sit at object offset 0:
 * coffsplit treats offset 0 as a head pad, and without this the first function
 * is swallowed by the pool slice (the s38/s33 device; measured again here --
 * the first run's G10.SPLIT carried a 0x50-B pool and NO _g10_1ce24 slice). */
void g10_pad0(void)
{
}

extern int g_a790(void *s);
extern int g_150c0(void *s);

void g10_1ce24(void *p)
{
    int r = g_150c0(p);

    if (r == 1) {
        LI(p, 0x208) = LI(p, 0xac);
        LI(p, 0x210) = 1;
        return;
    }
    if (r != 0x45) LI(p, 0x210) = 0;
}

void g10_1b3c0(void *p)
{
    if (g_a790(p)) return;
    if ((unsigned)(LI(p, 0xa4) - 1) > 1) return;
    if (LI(p, 0x9c) == 0) LI(p, 0x9c) = 3;
    else LI(p, 0x9c) = 0;
    LI(p, 0x334) = 0;
    LI(p, 0x328) = 4;
}
