/* g9.c -- round s41_monst: the MONSTER-BAND guard-call wrapper family.
 *
 * MEASURED LAW (this round, from the target's own bytes): 16 unplaced census
 * rows share ONE prologue shape, byte for byte:
 *
 *     53                 push   %ebx
 *     8b 5c 24 08        mov    0x8(%esp),%ebx      ; s = arg1
 *     53                 push   %ebx
 *     e8 rr rr rr rr     call   0x9940              ; the SAME guard in 16/16
 *     83 c4 04           add    $0x4,%esp
 *     85 c0              test   %eax,%eax
 *     75 rr              jne    <body>
 *     31 c0 5b c3        xor %eax,%eax; pop %ebx; ret    ; return 0
 *
 * so the source is `if (!g_9940(s)) return 0;` in every member, then a
 * state-dispatch body on the int at +0xa4 ending in `return 1`.  The family is
 * found by that 20-byte signature, not by eye (see probes/s41_monst/famscan.py).
 *
 * Every callee and every callback literal is an ABSOLUTE symbol in
 * src/link/djgpp.djl (the s35/s37/s38 device): the callee bodies are still
 * unwritten, so a source-level reference would pull an archive member or drag
 * an unplaced slice into the link.
 *
 * Field access goes through SI/SW/SB (the s40 device) because the band writes
 * offsets the LV4 layout in src/g4/g4.c does not name.
 */
#define SI(s,o,v) (*(int *)((char *)(s) + (o)) = (v))
#define SW(s,o,v) (*(unsigned short *)((char *)(s) + (o)) = (v))
#define SB(s,o,v) (*(unsigned char *)((char *)(s) + (o)) = (v))
#define LI(s,o)   (*(int *)((char *)(s) + (o)))
#define LP(s,o)   (*(void **)((char *)(s) + (o)))
/* one entry of the 8-entry callback table at +0x1bc: a (short) delta at +0,
 * a function pointer at +4 (8-byte stride, measured off the target's own
 * `movsx`/`call` pairs).  The FUNCTION-POINTER MEMBER is what makes gcc defer
 * the argument pops across the eight calls (the target cleans 0x20 after the
 * fifth and 0x8 at the end, not 4 after each); a `void*` cast to a function
 * pointer makes it flush 4 bytes after every call -- 134 differing bytes. */
typedef struct { short d; void (*fn)(void *); } G9_HOOK;
/* NOTE: a `do{...}while(0)` wrapper is NOT neutral -- gcc flushes the pending
 * argument pops at a loop back-edge, so the pop-free deferral the target shows
 * collapses into `add esp,0x4` after every call (134 differing bytes).  These
 * are plain expression statements instead (probe: probes/s41_monst/pv.c). */
#define G9_TBL ((G9_HOOK *)((char *)LP(s, 0x1bc) + 0x10))
#define CB(i) (G9_TBL[i].fn((char *)s + G9_TBL[i].d))

extern int g_9940(void *s);
extern int g_9e60(void *s);
extern int g_a790(void *s);
extern int g_11b60(void *s);
extern int g_fb10(void *s);
extern int g_12a70(void *s);
extern int g_150c0(void *s);
extern int g_165f0(void *s, int v);
extern int g_169f0(void *s, void *fn);
extern int g_16c20(void *s);
extern int g_1cd34(void *s);
extern int g_1cd74(void *s);
extern int g_1ce24(void *s);
extern int g_30478(void *s);

/* ANCHOR, not a placed row: coffsplit's pool slice eats object offset 0
 * (the s33/s38/s40 device).  Claims no target byte. */
void g9_pad0(void)
{
}

/* row 0x2da34, 84 B */
int g9_2da34(void *s)
{
    if (!g_9940(s)) return 0;
    SI(s, 0x40, LI(LP(s, 0x1c), 0x40));
    SI(s, 0x44, LI(LP(s, 0x1c), 0x44));
    if (LI(LP(s, 0x1c), 0xa4) == 6) return 0;
    return 1;
}

/* row 0x332b8, 84 B */
int g9_332b8(void *s)
{
    if (!g_9940(s)) return 0;
    if (LI(s, 0xa4) == 6) return 0;
    g_169f0(s, (void *)0x33318);
    g_9e60(s);
    return 1;
}

/* row 0x2b414, 91 B */
int g9_2b414(void *s)
{
    if (!g_9940(s)) return 0;
    if (LI(s, 0xa4) != 6) g_a790(s);
    if (LI(s, 0xa4) == 4 || LI(s, 0xa4) == 6) g_11b60(s);
    g_9e60(s);
    return 1;
}

/* row 0x2b504, 94 B */
int g9_2b504(void *s)
{
    int st;
    if (!g_9940(s)) return 0;
    st = LI(s, 0xa4);
    if (st == 4) g_11b60(s);
    else if (st != 6) g_fb10(s);
    g_9e60(s);
    return 1;
}

/* row 0x2e938, 95 B */
int g9_2e938(void *s)
{
    if (!g_9940(s)) return 0;
    if (LI(s, 0xa4) == 4) g_11b60(s);
    if (LI(s, 0xa4) == 3) g_12a70(s);
    g_169f0(s, (void *)0x2e998);
    g_9e60(s);
    return 1;
}

/* row 0x308b8, 102 B */
int g9_308b8(void *s)
{
    int st;
    if (!g_9940(s)) return 0;
    st = LI(s, 0xa4);
    if (st == 6) return 0;
    if (st == 4) g_11b60(s);
    if (LI(s, 0xa4) == 3) g_12a70(s);
    g_169f0(s, (void *)0x30948);
    g_9e60(s);
    return 1;
}

/* row 0x303d8, 143 B */
int g9_303d8(void *s)
{
    int st;
    if (!g_9940(s)) return 0;
    st = LI(s, 0xa4);
    if (st == 6) return 0;
    if (st == 4) {
        if (g_11b60(s) == 0) g_165f0(s, LI(LP(s, 0x5c), 0x4));
    }
    if (LI(s, 0xa4) == 3) g_12a70(s);
    if (LI(s, 0xa4) == 2) {
        if (g_150c0(s) == 1) g_30478(s);
    }
    g_9e60(s);
    return 1;
}

/* row 0x31eb8, 174 B */
int g9_31eb8(void *s)
{
    int st;
    if (!g_9940(s)) return 0;
    st = LI(s, 0xa4);
    if (st == 6) {
        if (LI(s, 0x1c4) == 0) {
            SI(s, 0x1c4, 1);
            g_16c20(s);
        }
        return 1;
    }
    if (st == 4) g_11b60(s);
    if (LI(s, 0xc4) == 1 && LI(s, 0x48) != 0) {
        SW(s, 0x3c, 0x80);
        SB(s, 0x3e, 4);
        if (LI(s, 0x1c0) == 0) {
            SI(s, 0x1c0, 1);
            SW(s, 0xa8, 0);
        }
    }
    g_169f0(s, (void *)0x31f78);
    g_9e60(s);
    return 1;
}

/* row 0x31088, 203 B -- switch bodies in the target's own block order (7, 2, 3) */
int g9_31088(void *s)
{
    int st, n;
    if (!g_9940(s)) return 0;
    st = LI(s, 0xa4);
    switch (st) {
    case 7:
        if (LI(s, 0x70) == 1) {
            SI(s, 0xa4, 2);
            SI(s, 0x1c0, 0x32);
        }
        break;
    case 2:
        n = LI(s, 0x1c0);
        SI(s, 0x1c0, n - 1);
        if (n == 1) {
            SI(s, 0xa4, 3);
            g_165f0(s, LI(LP(s, 0x5c), 0));
        }
        break;
    case 3:
        if (LI(s, 0x70) == 1) SI(s, 0xa4, 1);
        break;
    }
    g_169f0(s, (void *)0x31168);
    g_9e60(s);
    return 1;
}

/* row 0x2ed88, 213 B */
int g9_2ed88(void *s)
{
    int st, n;
    if (!g_9940(s)) return 0;
    st = LI(s, 0xa4);
    switch (st) {
    case 7:
        if (LI(s, 0x70) == 1) {
            SI(s, 0xa4, 2);
            SI(s, 0x1c0, 0x32);
            SI(s, 0x168, 1);
        }
        break;
    case 2:
        n = LI(s, 0x1c0);
        SI(s, 0x1c0, n - 1);
        if (n == 1) {
            SI(s, 0xa4, 3);
            g_165f0(s, LI(LP(s, 0x5c), 0));
        }
        break;
    case 3:
        if (LI(s, 0x70) == 1) {
            SI(s, 0xa4, 1);
            SI(s, 0x168, 0);
        }
        break;
    }
    g_169f0(s, (void *)0x2ee68);
    g_9e60(s);
    return 1;
}

/* row 0x368d8, 213 B -- the same body as 0x2ed88 with a different callback
 * literal (measured: 3 unexplained differing bytes = the `push imm32`). */
int g9_368d8(void *s)
{
    int st, n;
    if (!g_9940(s)) return 0;
    st = LI(s, 0xa4);
    switch (st) {
    case 7:
        if (LI(s, 0x70) == 1) {
            SI(s, 0xa4, 2);
            SI(s, 0x1c0, 0x32);
            SI(s, 0x168, 1);
        }
        break;
    case 2:
        n = LI(s, 0x1c0);
        SI(s, 0x1c0, n - 1);
        if (n == 1) {
            SI(s, 0xa4, 3);
            g_165f0(s, LI(LP(s, 0x5c), 0));
        }
        break;
    case 3:
        if (LI(s, 0x70) == 1) {
            SI(s, 0xa4, 1);
            SI(s, 0x168, 0);
        }
        break;
    }
    g_169f0(s, (void *)0x369c8);
    g_9e60(s);
    return 1;
}

/* rows 0x214f8 and 0x21868, 269 B each -- measured TWINS: 0 unexplained
 * differing bytes, i.e. one source body duplicated in the target.  The macro is
 * the faithful device: each function emits its OWN copy of the code (a shared
 * `static` body would emit one body plus two calls, which the target does not
 * have). */
#define BODY_269(s) do { \
    if (!g_9940(s)) return 0; \
    if (LI(s, 0xa4) == 6) return 1; \
    if (LI(s, 0xa4) == 4) g_11b60(s); \
    if (LI(s, 0xa4) == 1) g_fb10(s); \
    if (LI(s, 0xa4) == 3) g_12a70(s); \
    g_1cd34(s); \
    g_1cd74(s); \
    g_1ce24(s); \
    CB(0); \
    CB(1); \
    CB(2); \
    CB(3); \
    CB(4); \
    SI(s, 0x1c0, 0); \
    CB(5); \
    g_9e60(s); \
    return 1; \
} while (0)

int g9_214f8(void *s)
{
    BODY_269(s);
}

int g9_21868(void *s)
{
    BODY_269(s);
}

/* ---- round s42_monst3: the family's LAST THREE wrappers ------------------
 * All three carry the family's 20-byte guard prologue and the same band
 * conventions (SI/LI/LP through the argument pointer).  Their callees and the
 * `push imm32` callback literals are absolute symbols in src/link/djgpp.djl.
 */
extern int g_14aa0(void *s);
extern int g_9900(void *s, int a, void *d);
extern int g_a650(void *s, int v);
extern int g_31b18(void *s);
extern int g_31808(void *s);
extern int g_32f28(void *s);
extern int g_32c18(void *s);

/* row 0x31458, 351 B.  Two switches: the first on the int at +0x1c0 (case
 * bodies in the target's block order 0 then 3), the second on g_14aa0's return
 * where cases 1, 4 and 5 share ONE body -- the target's own lowering is
 * `cmp $1 / je`, then `add $-4 / cmp $1 / ja`, i.e. a case RANGE, not three
 * compares. */
int g9_31458(void *s)
{
    void *d;
    int n, r;
    if (!g_9940(s)) return 0;
    if (LI(s, 0xa4) == 6) return 0;
    switch (LI(s, 0x1c0)) {
    case 0:
        SI(s, 0x9c, 0);
        SI(s, 0x1c0, 3);
        break;
    case 3:
        SI(s, 0x9c, 3);
        SI(s, 0x1c0, 0);
        break;
    }
    r = g_14aa0(s);
    if (r == 1 || (unsigned)(r - 4) <= 1) {
        d = LP(s, 0xac);
        if (LI(d, 0xa4) == 1) {
            if (LI(s, 0x9c) != LI(d, 0x9c)) {
                if (!(LI(d, 0xd4) == 1 && LP(d, 0xe8) != s)) g_9900(s, 8, d);
            } else {
                if (!(LI(d, 0xd4) == 1 && LP(d, 0xe8) != s)) {
                    g_9900(s, 9, d);
                    g_9900(s, 8, (void *)LI(s, 0xac));
                }
            }
        }
    }
    SI(s, 0x9c, 3);
    n = LI(s, 0x1c4);
    if (n != 0) {
        SI(s, 0x1c4, n - 1);
    } else {
        if (LI(s, 0xa4) == 4) g_31b18(s);
        if (LI(s, 0xa4) == 3) g_31808(s);
    }
    g_169f0(s, (void *)0x315b8);
    g_9e60(s);
    return 1;
}

/* row 0x327e8, 351 B -- the same body with three different operands (the
 * measured near-twin: two `call` targets and one `push imm32`). */
int g9_327e8(void *s)
{
    void *d;
    int n, r;
    if (!g_9940(s)) return 0;
    if (LI(s, 0xa4) == 6) return 0;
    switch (LI(s, 0x1c0)) {
    case 0:
        SI(s, 0x9c, 0);
        SI(s, 0x1c0, 3);
        break;
    case 3:
        SI(s, 0x9c, 3);
        SI(s, 0x1c0, 0);
        break;
    }
    r = g_14aa0(s);
    if (r == 1 || (unsigned)(r - 4) <= 1) {
        d = LP(s, 0xac);
        if (LI(d, 0xa4) == 1) {
            if (LI(s, 0x9c) != LI(d, 0x9c)) {
                if (!(LI(d, 0xd4) == 1 && LP(d, 0xe8) != s)) g_9900(s, 8, d);
            } else {
                if (!(LI(d, 0xd4) == 1 && LP(d, 0xe8) != s)) {
                    g_9900(s, 9, d);
                    g_9900(s, 8, (void *)LI(s, 0xac));
                }
            }
        }
    }
    SI(s, 0x9c, 3);
    n = LI(s, 0x1c4);
    if (n != 0) {
        SI(s, 0x1c4, n - 1);
    } else {
        if (LI(s, 0xa4) == 4) g_32f28(s);
        if (LI(s, 0xa4) == 3) g_32c18(s);
    }
    g_169f0(s, (void *)0x32958);
    g_9e60(s);
    return 1;
}

/* row 0x347d8, 192 B.  The CENSUS row is OVER-MERGED (659 B): the function
 * closes with its own `ret` at 0x34897 and 0x34898 -- the address it pushes as
 * a callback -- is the NEXT function (its own `sub $0x38,%esp` prologue).  The
 * size placed is addr(ret)+1 - vaddr, the s40 law. */
int g9_347d8(void *s)
{
    int st, n;
    if (!g_9940(s)) return 0;
    st = LI(s, 0xa4);
    if (st == 6) return 0;
    if (st == 4) g_11b60(s);
    if (LI(s, 0xa4) == 3) g_12a70(s);
    if (LI(s, 0x1c4) == 1) {
        if (LI(s, 0x1c0) == 0x1e) {
            g_a650(s, 7);
            g_165f0(s, LI(LP(s, 0x5c), 0));
        }
        n = LI(s, 0x1c0);
        if (n > 0) SI(s, 0x1c0, n - 1);
    }
    g_169f0(s, (void *)0x34898);
    if (LI(s, 0x1c0) == 0) {
        SI(s, 0x1c4, 0);
        SI(s, 0x1c0, 0x1e);
    }
    g_9e60(s);
    return 1;
}
