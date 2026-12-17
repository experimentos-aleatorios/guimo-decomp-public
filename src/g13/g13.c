/* g13.c -- round s45_twinwrap: three rows of the unplaced pool, chosen by
 * MEASUREMENT (probes/s45_scan/scan.py ranks the pool into prefix families and a
 * masked-byte duplicate census found the twin):
 *
 *   0x2be84  214 B   a +0x44 scroll/step update that ends on the pseudo-random
 *                    table lookup at 0x7512c and a signed `% 128`
 *   0x2cb04  214 B   the SAME body, byte-identical to 0x2be84 with every `call`
 *                    rel32 masked (probes/s45_scan/scan.py reads the pair as one
 *                    214-B masked duplicate) -- so the source is one body
 *                    emitted twice, and a MACRO is the faithful device (the s41
 *                    law: a shared `static` body would emit one body + two calls,
 *                    which the target does not have)
 *   0x30288  171 B   the guard-wrapper family's SHORTEST member: the 20-byte
 *                    `if (!g_9940(s)) return 0;` prologue with a 4-byte frame
 *                    (one `char` local), four `g_98c0(s, mode) == 1` probes ORed
 *                    into it, then `g_165f0` + a +0x1f5ec store and `g_9e60(s)`
 *
 * Every callee is an ABSOLUTE symbol in src/link/djgpp.djl (the s35/s37/s38
 * device): the callee bodies are still unwritten, so a source-level reference
 * would drag an unplaced slice into the link.  The literal 0x30338 that 0x30288
 * pushes is the row's own tail literal (row ends 0x30333; gcc emits literals
 * after the preceding function), passed as a cast address like s42's 0x34898.
 *
 * FIELD ACCESS.  SW/LUW/LB exist because 0x2be84 mixes WIDTHS the +0x3a/+0x3e
 * fields need: the target zero-extends BOTH (`movzx`), subtracts them as ints and
 * tests the SIGN of that difference (`js`), then does the store in 16 bits
 * (`movzx ax`/`sub si,ax`) -- i.e. `(int)(unsigned short) - (int)(unsigned char)`
 * followed by a 16-bit `-=`, not a `cmp`/`jb` pair.
 */
#define LI(s,o)    (*(int *)((char *)(s) + (o)))
#define LP(s,o)    (*(void **)((char *)(s) + (o)))
#define SI(s,o,v)  (*(int *)((char *)(s) + (o)) = (v))
#define SW(s,o,v)  (*(unsigned short *)((char *)(s) + (o)) = (v))
#define LUW(s,o)   (*(unsigned short *)((char *)(s) + (o)))
#define LB(s,o)    (*(unsigned char *)((char *)(s) + (o)))

extern int g_9940(void *s);
extern int g_98c0(void *s, int mode);
extern int g_169f0(void *s, void *fn);
extern int g_165f0(void *s, int v);
extern int g_9e60(void *s);

extern int g_8512c;             /* the table index (int; 0x8512c) */
extern int g_7512c[];           /* 16384 x int pseudo-random table (0x7512c) */
/* the s39 spelling, verbatim: it is the ONLY form that reproduces the target's
 * inline shape (value homed in %eax/%edx, `incl mem` AFTER the load). */
#define G13_RND ((g_8512c <= 0x3fff) ? g_7512c[g_8512c++] : (g_8512c = 0, g_7512c[0]))

/* offset-0 anchor: coffsplit's offset-0 pool eats a new TU's first function */
void g13_pad0(void)
{
}

/* rows 0x2be84 + 0x2cb04, 214 B each.  ONE body: the pair is byte-identical
 * modulo rel32 (measured), so the twin is a macro expansion, not a second
 * hand-written function. */
#define G13_SCROLL(fn)                                                     \
int fn(void *s)                                                            \
{                                                                          \
    int v;                                                                 \
    LI(s, 0x64) = LI(s, 0xa4);                                             \
    v = LI(s, 0x44) - LUW(s, 0x3a);                                        \
    if (v > 0) {                                                           \
        LI(s, 0x44) = v;                                                   \
        if ((int)LUW(s, 0x3a) - (int)LB(s, 0x3e) >= 0)                     \
            SW(s, 0x3a, LUW(s, 0x3a) - LB(s, 0x3e));                       \
    }                                                                      \
    if (LI(s, 0x9c) == 3) LI(s, 0x40) += LI(s, 0x1c0);                     \
    if (LI(s, 0x9c) == 0) LI(s, 0x40) -= LI(s, 0x1c0);                     \
    LI(s, 0x1c0) -= (G13_RND) % 128;                                       \
    if (LI(s, 0x70) == 1) return 0;                                        \
    return 1;                                                              \
}
G13_SCROLL(g13_2be84)
G13_SCROLL(g13_2cb04)

/* row 0x30288, 171 B */
int g13_30288(void *s)
{
    char found;
    if (!g_9940(s)) return 0;
    g_169f0(s, (void *)0x30338);
    found = 0;
    if (g_98c0(s, 0) == 1 || g_98c0(s, 1) == 1 ||
        g_98c0(s, 2) == 1 || g_98c0(s, 3) == 1)
        found = 1;
    if (found) {
        g_165f0(s, LI(LP(s, 0x5c), 0));
        SI(LP(s, 0x14), 0x1f5ec, 1);
    }
    g_9e60(s);
    return 1;
}
