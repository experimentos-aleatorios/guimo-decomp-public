/* g12.c -- round s44_twins: 0x5d890 in its OWN translation unit.
 *
 * MEASURED: while it lived in src/g11/g11.c, gcc INLINED it into 0x58ebc (which the
 * target CALLS), so 0x58ebc grew a `push %edi` and came out 5 B short
 * (probes/s44_twins/report.txt C0: 78/83 B).  `__attribute__((noinline))` did not
 * change the emission (gcc 2.7.2), so the TU boundary is the device.
 */
#define LI(s,o)  (*(int *)((char *)(s) + (o)))

extern void g_5d9b0(void *p);
extern void g_5de00(void *p);
extern void g_5d920(void *p);
extern void g_6679c(void *p);

void g12_pad0(void)
{
}

void g12_5d890(void *p, int flags)
{
    if (LI(p, 0x18)) g_5d9b0(p);
    g_5de00(p);
    if (LI(p, 0x8) == 1) g_5d920(p);
    if (flags & 1) g_6679c(p);
}

