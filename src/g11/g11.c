/* g11.c -- round s44_twins: eight small rows of the unplaced game pool, picked by
 * MEASUREMENT (probes/s38_small/rowscan.py on the s43 layout, then decoded one by
 * one from the target's own bytes).  Every row is a whole function whose census
 * size ends at its own `ret`, so the slice is the row.
 *
 *   0x9e60   90 B   state re-entry: the +0xf4 copy, then two (a4,64) pairs
 *   0x26858  71 B   a +0x2a8 == 1 teardown, then `return g_1d114(p) == 1`
 *   0x609a0  49 B   `if (p) { delete(p->0); delete(p); }` -- deferred pops
 *   0x49d40  89 B   a do/while walk of the +0x1f590 list, then three clears
 *   0x660ec  85 B   a 4-byte-aligned malloc: pad = 4 - (p & 3), p[-1] = pad
 *   0x5d890  69 B   a destructor with a flags&1 free
 *   0x65084  83 B   a 0x24-stride array free, then the three header frees
 *   0x58ebc  83 B   four (ptr, 2) subobject destructors, then flags&1
 *
 * PARKED, measured this round: `OPEN(S41-Q1)` the 0x38b5c/0x3ad7c pair.  They ARE
 * one body (299 instructions each, every difference an intra-function branch with an
 * IDENTICAL relative displacement, all 7 calls to identical targets), but the
 * target's frame is 0x28 with nine values spilled and ours compiles to a 4-B frame
 * with the same values register-resident: -O1 969, -O2 994, -O3 994 differing bytes.
 * The draft and the sweep are in probes/s44_twins/.
 */
#define LI(s,o)  (*(int *)((char *)(s) + (o)))
#define LP(s,o)  (*(void **)((char *)(s) + (o)))

/* offset-0 anchor (coffsplit's offset-0 pool eats a new TU's first function) */
void g11_pad0(void)
{
}

extern int  g_165f0(void *s, int v);
extern void g_6679c(void *p);
extern void g_6649c(void *p);
extern int  g_16c60(void *s, int a, int b);
extern int  g_1d114(void *s);
extern void g_5d9b0(void *p);
extern void g_5de00(void *p);
extern void g_5d920(void *p);
extern void g_94f4(void *p, int n);
extern void g12_5d890(void *p, int flags);
extern void g_2f60(void *p, int n);
extern void g_4b70(void *p, int n);
extern int  g_6a4fc(int n);
extern int  g_67c3c(void *p, int n);
extern void g_6a640(void *p);

void g11_9e60(void *pp)
{
    if (LI(pp, 0xf0)) LI(pp, 0xa4) = LI(pp, 0xf4);
    if (LI(pp, 0xa4) == 4 && LI(pp, 0x64) != 4)
        g_165f0(pp, LI(LP(pp, 0x5c), 0x14));
    if (LI(pp, 0xa4) == 3 && LI(pp, 0x64) != 3)
        g_165f0(pp, LI(LP(pp, 0x5c), 0x10));
}

int g11_26858(void *pp)
{
    if (LI(pp, 0x2a8) == 1) {
        g_16c60(pp, 0, 0);
        LI(pp, 0x2a8) = 0;
    }
    if (g_1d114(pp) == 1) return 1;
    return 0;
}

void g11_609a0(void *p)
{
    if (p) {
        g_6649c(LI(p, 0));
        g_6649c(p);
    }
}

void g11_49d40(void *pp)
{
    void *t;

    LI(pp, 0x1f590) = LI(pp, 0x1f58c);
    if (LI(pp, 0x1f590) != 0) {
        do {
            t = LP(pp, 0x1f590);
            LI(pp, 0x1f590) = LI(t, 0x18);
            g_6679c(t);
        } while (LI(pp, 0x1f590) != 0);
    }
    LI(pp, 0x1f590) = 0;
    LI(pp, 0x1f594) = 0;
    LI(pp, 0x1f58c) = 0;
}

void *g11_660ec(int n)
{
    char *p;
    unsigned char pad;

    if (n <= 0) return 0;
    p = (char *)g_6a4fc(n + 4);
    if (!p) return 0;
    if (g_67c3c(p, n + 4)) {
        g_6a640(p);
        return 0;
    }
    pad = 4 - ((unsigned char)p & 3);
    p += pad;
    p[-1] = pad;
    return p;
}

void g11_65084(void *pp)
{
    int i;

    for (i = 0; i < LI(pp, 0xa4); i++)
        g_6649c(LI(LP(pp, 0x14) + i * 0x24, 0));
    g_6649c(LP(pp, 0x14));
    g_6649c(LP(pp, 0xa0));
    g_6649c(pp);
}

void g11_58ebc(void *pp, int flags)
{
    g12_5d890((char *)pp + 0x4e8c, 2);
    g_94f4((char *)pp + 0x4e6c, 2);
    g_2f60((char *)pp + 0x624, 2);
    g_4b70((char *)pp + 0x4, 2);
    if (flags & 1) g_6679c(pp);
}
