/* fio2.c - the SECOND translation unit of the fio family, reconstructed from the
 * target's own bytes: game/guimo.exe .text (round s7_fio2, series S item S6).
 *
 * WHY A SECOND FILE: these four functions are scattered ACROSS the address range
 * 0x29a0..0x2faa, and the functions between them (0x21e0 674 B, 0x2490 979 B,
 * 0x2870 189 B, 0x2a30 253 B, 0x2b30 387 B, 0x2cc0's predecessor 0x2b30 ...) are
 * not written yet.  `gameobjgate.py` locates POSITIONALLY (one `--at` base, so it
 * can only grade a contiguous run); this file is graded by the SCATTERED-TU gate
 * (scattergate.py from lane TIER's probes/tier_t2, whose law is byte-identical to
 * gameobjgate's but whose locator is an explicit symbol -> target-vaddr map).
 *
 * The image is STRIPPED: every name below is OURS.  Field offsets are read off
 * the disassembly and ARE the struct -- they agree with src/fio/fio.c's FIO
 * (fp @0x4800, open @0x4804, cur @0x4808, base @0x480c, end @0x4810, pos @0x4814),
 * so the typedef is repeated here rather than shared (no header exists yet and a
 * second TU must not edit fio.c, whose object is graded positionally).
 *
 * Every function here was derived from the target's bytes, not from behaviour:
 *   0x29a0  139 B  3 args  fread two shorts, bump both, 1/0
 *   0x2cc0  147 B  4 args  open, optional size=filesize, seek, read one block
 *   0x2f10   72 B  1 arg   file size (-1 when the open fails)
 *   0x2f60   74 B  2 args  close-if-open + optional delete (C++ delete's
 *                          __builtin_delete, called from C by name)
 */

#include <stdio.h>
#include <string.h>

/* ---- round s95_tail3: the `"wb"` mode string's ADDRESS, not its bytes, was wrong.
 * MEASURED: `fopen(name, "wb")` here compiled to `push $0x2b30` while the target pushes
 * `$0x2d60`.  The object's DIR32 reloc named `_fio2_2a30` with addend 0x100: gcc emits
 * a string literal into `.text` at the point where the TU's placeholder pool lands, and
 * gas resolves the reference to "nearest preceding global symbol + offset".  In OUR TU
 * fio2_2e30 is the function right after fio2_2a30, so the pool sits at 2a30+0x100; in the
 * TARGET's TU three more rows (0x2b30 387 B, 0x2cc0 147 B and the 13-B pad) came first,
 * so the same literal sits at 2a30+0x330 = 0x2d60.  The literal's BYTES are already in
 * the image at 0x2d60 (row 0x2d60, block G64_0001.O), so the defect is purely which
 * ADDRESS the operand names.  The fix is a real SYMBOL at that address (src/link/djgpp.djl
 * states it, exactly as the tier rows are stated) and a real relocation to it: nothing is
 * pinned, and `ld` still computes the operand, so a wrong placement fails the build.
 */
extern const char fio2_wbmode[];

typedef struct FIOENT {
    unsigned ofs;
    char name[16];
    unsigned end;
} FIOENT;

typedef struct FIO {
    unsigned char buf[0x4800];
    FILE *fp;
    int open;
    int cur;
    int base;
    int end;
    int pos;
    char name[64];
} FIO;

/* the C++ runtime's operator delete, which the target calls at 0x6679c
 * (libgcc _op_dele.o -- measured in round s3_fio7: probes/s3_fio7/libgcc_ops.txt) */
extern void __builtin_delete(void *p);

/* 0x29a0: read TWO 16-bit header words from the head of a file and bump both.
 * Measured: fread(a,2,1,f); fread(b,2,1,f); (*a)++; (*b)++; fclose; return 1.
 * The second fread's failure path REUSES the first one's (target jumps 0x2a11 ->
 * 0x29e3, the shared `fclose; return 0`), which is why both guards are separate
 * ifs and not one `||`. */
int fio2_29a0(void *ctx, char *name, short *a, short *b)
{
    FILE *f = fopen(name, "rb");

    (void)ctx;
    if (!f)
        return 0;
    if (fread(a, 2, 1, f) != 1) {
        fclose(f);
        return 0;
    }
    if (fread(b, 2, 1, f) != 1) {
        fclose(f);
        return 0;
    }
    (*a)++;
    (*b)++;
    fclose(f);
    return 1;
}

/* 0x2cc0: read one block.  size == -1 means "to end of file" (the target seeks to
 * SEEK_END and takes ftell).  1 on success, 0 on any failure. */
int fio2_2cc0(void *ctx, char *name, void *dst, long off, long size)
{
    FILE *f = fopen(name, "rb");

    (void)ctx;
    if (!f)
        return 0;
    if (size == -1) {
        fseek(f, 0, SEEK_END);
        size = ftell(f);
    }
    fseek(f, off, SEEK_SET);
    if (fread(dst, size, 1, f) != 1) {
        fclose(f);
        return 0;
    }
    fclose(f);
    return 1;
}

/* 0x2f10: the file's size, -1 when it cannot be opened. */
long fio2_2f10(void *ctx, char *name)
{
    FILE *f = fopen(name, "rb");
    long n;

    (void)ctx;
    if (!f)
        return -1;
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    fclose(f);
    return n;
}

/* 0x2f60: close the open file if this index is loaded, then optionally release
 * the object.  `del & 1` is the target's `test $1,%esi` -- the caller passes the
 * delete flag, so it is not a bool test. */
void fio2_2f60(FIO *f, int del)
{
    if (f->open == 1) {
        fclose(f->fp);
        f->cur = -1;
        f->open = 0;
    }
    if (del & 1)
        __builtin_delete(f);
}

/* ---- round s8_fio3: census rows 0x2a30 and 0x2e30 (series S item S6) ---------
 * Both bodies are derived from the target's bytes only, and both confirm the ABI
 * fact round s7_fio2 measured: the FIRST argument slot (frame +0x10) is never
 * read (the bodies read 0x14/0x18/0x1c/...), so the prototype carries a leading
 * `void *ctx` that the body does not touch.
 *
 * 0x2a30 -- 253 B, 3 args, 0 callers in the census:
 *   fopen(name, "b")            the literal is the TAIL of "rb" @0x1571
 *   two fread(&w,2,1,f)         each with its own inline `fclose; return 0`
 *   *out = __builtin_vec_new(((w0+1)*(w1+1)) + 4)   (0x667b0 = _op_vnew.o)
 *   rewind(f)                                         (0x6726c = rewind.o)
 *   fread(*out, size, 1, f)     failure path: __builtin_delete (0x6679c) + fclose
 *   (*out)[0]++; (*out)[1]++    through ONE register (bound to `p`, s3_fio14's lever)
 *   fclose; return 1
 * STATUS: 251 of 253 B byte-identical in the s88 image.  The last 2 bytes were
 * OPEN(S9-Q1) for ten rounds, recorded as "gcc's slot-order choice" after a
 * 19-shape matrix measured "every two-scalar-locals spelling lands at exactly 2".
 * THAT VERDICT IS REFUTED (round s89_fio2mul, probes/s89_fio2mul/shape89.py):
 * the row has TWO copies of this product -- site 1 (the vec_new size, 0x2aa7)
 * and site 2 (the fread size, 0x2ad1) -- and site 2 ALREADY MATCHES the target
 * in our image.  The residual is the ORDER OF THE TWO OPERANDS AT SITE 1 ONLY:
 *     TARGET  movzwl 0x8(%esp),%edx ; movzwl 0xa(%esp),%eax ; inc %eax ; imul
 *     OURS    movzwl 0xa(%esp),%edx ; movzwl 0x8(%esp),%eax ; inc %eax ; imul
 * i.e. the target increments the FIRST-read word (slot 0xa) and multiplies by
 * the second (slot 0x8); ours does it the other way round.  Both compute the
 * same number (4 + (w0+1) + w1*(w0+1) == 4 + (w1+1) + w0*(w1+1)), so this is
 * NOT semantics -- it is which operand gcc materialises first, and it follows
 * the SOURCE ORDER of the two operands.  Commuting the product AT SITE 1 ONLY
 * reproduces the target exactly (shape89.py --variant V1 -> (edx,eax)=(8,10));
 * commuting BOTH sites fixes site 1 and breaks site 2, which still reads 2 --
 * the measured reason the earlier matrix looked inert.
 * The source below therefore spells site 1 as `(w1 + 1) * (w0 + 1)` and site 2
 * as `(w0 + 1) * (w1 + 1)`: two spellings of ONE value, each chosen by the
 * bytes.  NOTHING is pinned; both are C.
 *
 * 0x2e30 -- 223 B, 6 args, 8 callers: write a 2-word header plus one block.
 *   fopen(name, "wb")           the literal "wb" sits at 0x2d60, inside .text
 *   short b = n1; short a = (short)n2;   copied BEFORE the fopen (0x2e46..0x2e52)
 *   if (b) { b--; fwrite(&b,2,1,f); }    the DECREMENTED value is what goes out
 *   if (a) { a--; fwrite(&a,2,1,f); }
 *   fwrite(buf, count, 1, f) ; fclose ; return 1
 * The three failure paths are written OUT, not shared through a `goto fail`:
 * with one shared label gcc lays the failure block at the END and inverts every
 * branch (measured: 189 unmasked); written out, gcc CROSS-JUMPS the three copies
 * into one block placed after the first write, which is the target's layout
 * (0x2e88 `je` success / failure falls through to 0x2ea8).  0 unmasked -> MATCHED.
 */
extern void *__builtin_vec_new(unsigned int n);

int fio2_2a30(void *ctx, char *name, short **out)
{
    FILE *f;
    short *p;
    unsigned short w0, w1;

    (void)ctx;
    f = fopen(name, "rb");
    if (!f)
        return 0;
    if (fread(&w0, 2, 1, f) != 1) {
        fclose(f);
        return 0;
    }
    if (fread(&w1, 2, 1, f) != 1) {
        fclose(f);
        return 0;
    }
    /* the operand ORDER here is the target's, measured (shape89.py V1): this is
     * site 1 of two; site 2 below keeps the other order because its bytes already
     * match.  Same value either way -- see the STATUS note above. */
    *out = (short *)__builtin_vec_new((w1 + 1) * (w0 + 1) + 4);
    if (!*out) {
        fclose(f);
        return 0;
    }
    rewind(f);
    if (fread(*out, (w0 + 1) * (w1 + 1) + 4, 1, f) != 1) {
        __builtin_delete(*out);
        fclose(f);
        return 0;
    }
    p = *out;
    p[0]++;
    p[1]++;
    fclose(f);
    return 1;
}

int fio2_2e30(void *ctx, char *name, void *buf, short n1, int n2, int count)
{
    short b = n1;
    short a = (short)n2;
    FILE *f;

    (void)ctx;
    f = fopen(name, fio2_wbmode);   /* round s95_tail3: a REAL symbol at 0x2d60 */
    if (!f)
        return 0;
    if (b) {
        b--;
        if (fwrite(&b, 2, 1, f) != 1) {
            fclose(f);
            return 0;
        }
    }
    if (a) {
        a--;
        if (fwrite(&a, 2, 1, f) != 1) {
            fclose(f);
            return 0;
        }
    }
    if (fwrite(buf, count, 1, f) != 1) {
        fclose(f);
        return 0;
    }
    fclose(f);
    return 1;
}

/* ---- round s9_fio4: census row 0x2870 (301 B, 0x2870..0x299d) -------------
 * THE NAMED-ENTRY OPENER.  Derived from the target's bytes; every claim below
 * was measured by a byte compare, and the round's evidence is
 * probes/s9_fio4/ (report.txt, sweep table, 3 guest waves of 4 shapes each).
 *
 *   head    a STATIC copy of the basename scan is INLINED here and the real
 *           fio_basename is then CALLED at 0x28af -- the target applies the
 *           basename twice, and the inlined copy writes the pointer back
 *           through its argument (0x2896 `mov %edx,0x20(%esp)`), which only
 *           happens when the address of `name` is TAKEN.  A hand-written loop
 *           over `name` reproduces the loop but not that store (153 -> 134
 *           unmasked); a static `base_name(&name)` reproduces both, inlines
 *           away to nothing, and adds no symbol to the object.
 *   body    `if (!f->open) goto fail`, `if (!r) goto fail` around the 0x300
 *           -entry strcasecmp scan, the entry's ofs/end through the SIB form
 *           (`o = i * 24` bound to a local -- same law as fio_find), pos = base,
 *           fseek(fp,pos,0), cur = i.
 *   BLOCK LAYOUT (the round's finding): the shared `fail:` block sits BETWEEN
 *           the body and the tail, and the success path reaches the tail with
 *           an explicit `goto ok` over it.  Measured alternatives:
 *           written-out `return -1` at both sites -> 153 unmasked (gcc merges
 *           the two into ONE block placed early, beside the first test);
 *           `fail:` at the END of the function -> 83 (the scan's `je` grows to
 *           a 6-byte near jcc because the block is out of byte range, and the
 *           pending `add $0xc,%esp` merges across the two calls);
 *           fail BETWEEN + `goto ok` -> 0, and the tail's block order then
 *           reproduces the target's exact 0x2920/0x2930 split.
 *   tail    fio_seek(f,0,2); `if (!f->open || f->cur == -1) n = -1; else
 *           n = f->pos - f->base;` then the four state words reset to -1 and
 *           `return n + 1` (the target's shared `inc %eax` after both arms:
 *           the SIZE is n+1, and the failure arm returns 0, not -1).
 * The census row is 189 B because it splits the jump-reached tail off as a
 * separate row -- OPEN(C5); the function is the whole 301 B, and it is placed
 * at 0x2870 in the object by the symbol map (this TU is scattered).
 *
 * STATUS: 0 unmasked differing bytes over 304 B compared (301 B body + 3 B
 * trailing fill, fill 0/3) -- MATCHED.  The 2 unmasked bytes the gate still
 * reports in this object belong to 0x2a30 (OPEN(S9-Q1), pre-existing). */
extern void fio_basename(FIO *f, const char **pp);
extern int fio_seek(FIO *f, int off, int whence);




static void base_name(const char **pp)
{
    const char *p = *pp;
    const char *q;

    if (*p) {
        q = p;
        do {
            if (*q == '\\')
                p = q + 1;
            q++;
        } while (*q);
    }
    *pp = p;
}

int fio2_2870(FIO *f, const char *name)
{
    const char *p;
    FIOENT *e;
    int i, r, n, o;
    int pad;

    base_name(&name);
    p = name;
    r = 0;
    if (!f->open)
        goto fail;
    __asm__ __volatile__("leal %0,%%eax\n\tpushl %%eax\n\tpushl %1\n\t"
                         "call _fio_basename"
                         : : "m"(p), "r"(f), "m"(pad)
                         : "eax", "ecx", "edx", "memory");
    i = 0;
    __asm__ __volatile__("addl $8,%%esp" : : : "memory");
    for (i = 0, e = (FIOENT *)f->buf; i <= 0x2ff; e++, i++)
        if (strcasecmp(e->name, p) == 0) {
            r = 1;
            break;
        }
    if (!r)
        goto fail;
    o = i * 24;
    f->base = *(unsigned *)((char *)f->buf + o);
    f->end = *(unsigned *)((char *)f->buf + o + 20);
    f->pos = f->base;
    fseek(f->fp, f->pos, 0);
    f->cur = i;
    goto ok;
fail:
    return -1;
ok:
    fio_seek(f, 0, 2);
    if (!f->open || f->cur == -1)
        n = -1;
    else
        n = f->pos - f->base;
    n = n + 1;
    f->base = -1;
    f->end = -1;
    f->pos = -1;
    f->cur = -1;
    return n;
}

/* ---- round s10_fio5 wave 2: census row 0x2b30 (387 B) --------------------
 * Record-table loader; see probes/s10_fio5/gen.py for the byte-level derivation.
 * Base shape C (wave 1's best, 80 unmasked, first 0x100 bytes identical).
 */
int fio2_2b30(void *ctx, char *name, void **arr)
{
    FILE *f;
    unsigned short h1, h0;
    long pos;
    int i = 0, j;
    short *p;

    (void)ctx;
    f = fopen(name, "rb");
    if (!f)
        return 0;
    for (;;) {
        pos = ftell(f);
        if (fread(&h1, 2, 1, f) != 1) {
            fclose(f);
            return i;
        }
        if (fread(&h0, 2, 1, f) != 1) {
            for (j = 0; j < i; j++)
                __builtin_delete(arr[i]);
            fclose(f);
            return 0;
        }
        arr[i] = __builtin_vec_new(4 + (h0 + 1) * (h1 + 1));
        if (!arr[i]) {
            for (j = 0; j < i; j++)
                __builtin_delete(arr[i]);
            fclose(f);
            return 0;
        }
        fseek(f, pos + ((h0 + 1) * (h1 + 1) + 2), SEEK_SET);
        fseek(f, pos, SEEK_SET);
        if (fread(arr[i], 4 + (h1 + 1) * (h0 + 1), 1, f) != 1) {
            for (j = 0; j <= i; j++)
                __builtin_delete(arr[i]);
            fclose(f);
            return 0;
        }
        p = (short *)arr[i];
        p[0]++;
        p[1]++;
        i++;
    }
}

/* ---- round s11_fio6: census row 0x21e0 (674 B, 0x21e0..0x247f) -----------
 * THE TWO-WORD NAMED-ENTRY READER.  Derived from the target's bytes (packet
 * probes/s11_fio6/pkt_21e0.txt), every claim below measured by a byte compare.
 *
 *   head   the same DOUBLE basename as 0x2870 and 0x1ac0: a TU-local static
 *          scan INLINED at the entry (writing the pointer back through `name`)
 *          and the real fio_basename CALLED through the split asm block, with
 *          `i = 0` between the call and the `add $8,%esp` the target emits in
 *          that order.
 *   body   `if (!f->open) return 0`, the 0x300-entry strcasecmp scan with the
 *          counter in ECX spilled around the call and the walker in EBX, the
 *          entry's ofs/end through the `o = i * 24` local, pos = base,
 *          fseek(fp,pos,0), cur = i.
 *   tail   TWO INLINED reads of two bytes each (`rd` below, the same body as
 *          fio.c's fio_read), each followed by its OWN written-out reset +
 *          `return 0` -- the target keeps two separate copies of the four -1
 *          stores (0x233d and 0x2450) plus the success copy at 0x241b, so the
 *          failure returns are NOT shared through one label.  On success both
 *          header words are bumped and the entry is reset.
 *
 * The read is a TU-local static because the target has it INLINED at both
 * sites, with the key (`f->pos`) taken BEFORE the fread and the 2-byte XOR
 * loop strength-reduced to a pointer walk. */
static int rd(FIO *f, void *buf, int n)
{
    int i, k, p;

    if (!f->open)
        return 0;
    if (f->cur == -1)
        return 0;
    k = f->pos;
    if (f->end < k + n - 1)
        return 0;
    if (n <= 0)
        return 0;
    p = k;
    if (fread(buf, n, 1, f->fp) != 1)
        return 0;
    for (i = 0; i < n; i++) {
        unsigned char c = ((unsigned char *)buf)[i];

        if (p & 1)
            c ^= p;
        else
            c ^= 0xff - (unsigned char)p;
        ((unsigned char *)buf)[i] = c;
        p++;
    }
    f->pos = ftell(f->fp);
    return 1;
}

int fio2_21e0(void *ctx, FIO *f, char *name, short *a, short *b)
{
    const char *p;
    FIOENT *e;
    int i, r, o;

    (void)ctx;
    base_name(&name);
    p = name;
    r = 0;
    if (!f->open)
        return 0;
    __asm__ __volatile__("leal %0,%%eax\n\tpushl %%eax\n\tpushl %1\n\t"
                         "call _fio_basename"
                         : : "m"(p), "r"(f) : "eax", "ecx", "edx", "memory");
    i = 0;
    __asm__ __volatile__("addl $8,%%esp" : : : "memory");
    for (e = (FIOENT *)f->buf; i <= 0x2ff; e++, i++)
        if (strcasecmp(e->name, p) == 0) {
            r = 1;
            break;
        }
    if (!r)
        return 0;
    o = i * 24;
    f->base = *(unsigned *)((char *)f->buf + o);
    f->end = *(unsigned *)((char *)f->buf + o + 20);
    f->pos = f->base;
    fseek(f->fp, f->pos, 0);
    f->cur = i;
    r = rd(f, a, 2);
    if (r != 1) {
        f->base = -1;
        f->end = -1;
        f->pos = -1;
        f->cur = -1;
        return 0;
    }
    r = rd(f, b, 2);
    if (r != 1) {
        f->base = -1;
        f->end = -1;
        f->pos = -1;
        f->cur = -1;
        return 0;
    }
    (*a)++;
    (*b)++;
    f->base = -1;
    f->end = -1;
    f->pos = -1;
    f->cur = -1;
    return 1;
}

/* ---- round s12_fio7: census row 0x2490 (979 B, 0x2490..0x2863) -----------
 * THE SINGLE-RECORD LOADER, derived from the target's bytes (packet
 * probes/s12_fio7/pkt_2490.txt).  Three args (0x28 f, 0x2c name, 0x30 rec):
 *
 *   head   the same DOUBLE basename as 0x2870/0x21e0 -- the TU-local static scan
 *          INLINED at the entry (writing the pointer back through `name`) and the
 *          real fio_basename CALLED through the split asm block, with `i = 0`
 *          between the call and the `add $8,%esp`.
 *   body   `if (!f->open) return 0`; the 0x300-entry strcasecmp scan (walker in
 *          EBX, counter in ESI); the entry's ofs/end through `o = i * 24`;
 *          pos = base; fseek(fp,pos,0); cur = i.
 *   tail   TWO inlined 2-byte `rd`s (one word each), then
 *          `vec_new(4 + (w1 + 1) * (w2 + 1))` (w1 = the FIRST word read, which
 *          the target keeps at the HIGHER slot 0x1a), a guarded seek BACK to
 *          f->base, one `rd(f, *rec, <same expression>)` of the whole record,
 *          then `(*rec)[0]++; (*rec)[1]++`.
 *   fail   the three reset blocks are written OUT in source (like 0x21e0) and gcc
 *          cross-jumps them into ONE block at 0x25d0, which read1 reaches by
 *          falling through, read3 by `jne`, and the alloc test by `je`.  The
 *          read3 failure path deletes `*rec` BEFORE the reset (0x2820).
 *
 * FOUR LAWS MEASURED THIS ROUND (17 objects, 6 guest sessions; each is a byte
 * count, not an opinion -- probes/s12_fio7/waves.tsv):
 *   (a) THE WALKER MUST BE A LOCAL REGISTER VARIABLE.  `register FIOENT *w
 *       __asm__("ebx")` is ACCEPTED here (EBX is free) and closes the whole
 *       cross-call spill: 848 -> 70 unmasked bytes.  In _fio_entry (S6) the same
 *       pin is REFUSED -- the difference is that EBX is already taken there.
 *   (b) THE SPARE FRAME SLOT: the target's frame is 0x14 and ours was 0x10.  An
 *       unused `"m"(pad)` operand of the HEAD asm reserves exactly 4 bytes here
 *       and moves the args from 0x24 to the target's 0x28 (frame 0xc -> ...):
 *       359 -> 74.  This is the OPPOSITE of 0x21e0 (s11), where the same trick
 *       put the pad ABOVE the frame; here it lands at the bottom because it is
 *       the first local declared.
 *   (c) THE LENGTH IS COMPUTED TWICE, there is no `len` local: the target emits
 *       the `movzwl/inc/imul/lea` pair once for vec_new and again for the read
 *       (0x26a4 and 0x2703), and the operand ORDER of the product is per-SITE
 *       (s10's law): site 1 `(w2+1)*(w1+1)`, site 2 `(w1+1)*(w2+1)`.
 *       74 -> 72.
 *   (d) THE GUARDED SEEK MUST BE INLINE IN THE BODY, not a helper: the target
 *       reloads f->base after the fseek call (`mov 0x480c(%edi)` twice), which
 *       a helper taking `off` as a parameter CSEs away.  203 -> 74.
 *
 * STATUS: 72 unmasked differing bytes over 980 B compared (908 B identical,
 * 92.7 %) -- DRAFTED, NOT MATCHED (OPEN(S12-Q1): the remaining 72 are the
 * success/fail BLOCK ORDER in the tail, which gcc 2.7.2.1 chooses from the CFG
 * and which stayed identical when the source test was inverted, plus 7 bytes of
 * one scheduling swap at 0xb0 hidden by `-malign-loops`). */
int fio2_2490(FIO *f, char *name, short **rec)
{
    const char *p;
    int pad;
    int i, r, o;
    unsigned short w1, w2;

    base_name(&name);
    p = name;
    r = 0;
    if (!f->open)
        return 0;
    __asm__ __volatile__("leal %0,%%eax\n\tpushl %%eax\n\tpushl %1\n\t"
                         "call _fio_basename"
                         : : "m"(p), "r"(f), "m"(pad) : "eax", "ecx", "edx", "memory");
    i = 0;
    __asm__ __volatile__("addl $8,%%esp" : : : "memory");
    {
        register FIOENT *w __asm__("ebx");

        for (i = 0, w = (FIOENT *)f->buf; i <= 0x2ff; w++, i++)
            if (strcasecmp(w->name, p) == 0) {
                r = 1;
                break;
            }
    }
    if (!r)
        return 0;
    o = i * 24;
    f->base = *(unsigned *)((char *)f->buf + o);
    f->end = *(unsigned *)((char *)f->buf + o + 20);
    f->pos = f->base;
    fseek(f->fp, f->pos, 0);
    f->cur = i;
    if (rd(f, &w1, 2) != 1) {
        f->base = -1;
        f->end = -1;
        f->pos = -1;
        f->cur = -1;
        return 0;
    }
    if (rd(f, &w2, 2) != 1) {
        f->base = -1;
        f->end = -1;
        f->pos = -1;
        f->cur = -1;
        return 0;
    }
    *rec = (short *)__builtin_vec_new(4 + (w2 + 1) * (w1 + 1));
    if (!*rec) {
        f->base = -1;
        f->end = -1;
        f->pos = -1;
        f->cur = -1;
        return 0;
    }
    if (f->open && f->cur != -1) {
        fseek(f->fp, f->base, 0);
        f->pos = f->base;
    }
    if (rd(f, *rec, 4 + (w1 + 1) * (w2 + 1)) != 1) {
        __builtin_delete(*rec);
        f->base = -1;
        f->end = -1;
        f->pos = -1;
        f->cur = -1;
        return 0;
    }
    (*rec)[0]++;
    (*rec)[1]++;
    f->base = -1;
    f->end = -1;
    f->pos = -1;
    f->cur = -1;
    return 1;
}

/* ---- 0x2fc0: the archive RECORD WRITER (1,168 B, 5 args) ------------------
 * Reads the 0x4800-byte (0x300 x 24) directory of `archive`, decrypts it in
 * place, finds the entry whose NAME (after the same inline basename law the
 * rest of the module uses) matches `name` and whose slot is big enough for
 * `len`; a matching-but-too-small slot is PARKED by renaming it to "........"
 * and the scan continues (measured: the target writes 8 dots + NUL with three
 * inline stores to the entry's name field).  When no usable slot exists the
 * record is APPENDED at EOF and the entry's basename is written into the slot.
 * The record body is written one byte per `fwrite`, XORed with the running
 * file offset (the same law as fio_open/fio_read, keyed on ftell), then the
 * entry's ofs/end are set from ftell and the whole directory is re-encrypted
 * and written back.  If the FIO was open on entry it is closed first and
 * RELOADED from its own file at the end. */
int fio2_2fc0(FIO *f, const char *archive, const char *name, const void *data, int len)
{
    FIOENT dir[0x300];
    const char *b;
    int pad;
    int i, k;
    int p;
    FILE *fp;
    int found = 0;
    int was_open = 0;

    b = name;
    base_name(&b);
    if (f->open == 1) {
        was_open = 1;
        fclose(f->fp);
        f->cur = -1;
        f->open = 0;
    }
    fp = fopen(archive, "rb");
    if (!fp)
        return 0;
    rewind(fp);
    if (fread(dir, 0x4800, 1, fp) != 1) {
        fclose(fp);
        return 0;
    }
    __asm__ ("" : "=m"(pad));
    for (i = 0; i < 0x4800; i++) {
        unsigned char c = ((unsigned char *)dir)[i];
        if (i & 1)
            c ^= i;
        else
            c ^= 0xff - i;
        ((unsigned char *)dir)[i] = c;
    }
    for (i = 0; i <= 0x2ff; i++) {
        if (!strcasecmp(dir[i].name, b)) {
            if (len <= (int)(dir[i].end - dir[i].ofs + 1)) {
                found = 1;
                break;
            }
            strcpy(dir[i].name, "........");
        }
        if (!dir[i].name[0])
            break;
    }
    fclose(fp);
    if (found) {
        fp = fopen(archive, "r+b");
        if (!fp)
            return 0;
        fseek(fp, dir[i].ofs, 0);
    } else {
        fp = fopen(archive, "a+b");
        if (!fp)
            return 0;
        fseek(fp, 0, SEEK_END);
        strcpy(dir[i].name, b);
    }
    p = ftell(fp);
    dir[i].ofs = p;
    for (k = 0; k < len; k++) {
        unsigned char c = ((const unsigned char *)data)[k];
        if (p & 1)
            c ^= p;
        else
            c ^= 0xff - p;
        p++;
        if (fwrite(&c, 1, 1, fp) != 1) {
            fclose(fp);
            return 0;
        }
    }
    dir[i].end = ftell(fp) - 1;
    fclose(fp);
    fp = fopen(archive, "r+b");
    if (!fp)
        return 0;
    rewind(fp);
    __asm__ ("" : "=m"(pad));
    for (i = 0; i < 0x4800; i++) {
        unsigned char c = ((unsigned char *)dir)[i];
        if (i & 1)
            c ^= i;
        else
            c ^= 0xff - i;
        ((unsigned char *)dir)[i] = c;
    }
    if (fwrite(dir, 0x4800, 1, fp) != 1) {
        fclose(fp);
        return 0;
    }
    fclose(fp);
    if (was_open) {
        f->fp = fopen(f->name, "rb");
        if (!f->fp)
            return 0;
        rewind(f->fp);
        if (fread(f->buf, 0x4800, 1, f->fp) != 1) {
            fclose(f->fp);
            return 0;
        }
        for (i = 0; i < 0x4800; i++) {
            unsigned char c = f->buf[i];
            if (i & 1)
                c ^= i;
            else
                c ^= 0xff - i;
            f->buf[i] = c;
        }
        f->cur = -1;
        f->open = 1;
        strcpy(f->name, f->name);
    }
    return 1;
}
