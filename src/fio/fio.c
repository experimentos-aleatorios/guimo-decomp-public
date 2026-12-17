/* fio.c - the game's file/index module, reconstructed from the target's own
 * bytes: game/guimo.exe .text 0x1550.. (round S3).
 *
 * The image is STRIPPED: every name below is OURS.  The evidence is the byte
 * compare against the target's .text and the addresses the gate DERIVES from
 * the target's own reloc dwords (tools/gd/gameobjgate.py), not the names.
 *
 * The object is a file/index manager: a 0x4800-byte block read from a file and
 * XOR-"decrypted" in place, holding up to 0x300 24-byte entries
 * { unsigned ofs; char name[16]; unsigned end; } -- which is the shape of the
 * game's .JBC/.DNA asset archive index (see docs/IMAGE_MAP.md 6).
 *
 * Field offsets are read off the disassembly (they ARE the struct):
 *   0x0000 buf[0x4800]   the index block (767 entries x 24 B + header)
 *   0x4800 fp            FILE *
 *   0x4804 open          "index loaded" flag
 *   0x4808 cur           current entry index (-1 = none)
 *   0x480c base          current entry's start offset
 *   0x4810 end           current entry's end offset
 *   0x4814 pos           current read position
 *   0x4818 name          the file name last opened
 */

#include <stdio.h>
#include <string.h>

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

typedef struct FIOENT {
    unsigned ofs;
    char name[16];
    unsigned end;
} FIOENT;

void fio_unset(FIO *f)
{
    f->open = 0;
}

void fio_nop(void)
{
}

void fio_nop2(void)
{
}

int fio_open(FIO *f, const char *name)
{
    unsigned i;

    f->fp = fopen(name, "rb");
    if (f->fp == NULL)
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
    strcpy(f->name, name);
    return 1;
}

void fio_close(FIO *f)
{
    fclose(f->fp);
    f->cur = -1;
    f->open = 0;
}

/* The target calls this with TWO arguments (`push &name; push f; call`) and its
 * body reads its pointer argument at [esp+8]: the first parameter is unused in
 * the body -- measured, not guessed.  Defined LAST, where the target has it. */
void fio_basename(FIO *f, const char **pp);

/* The comparison is CASE-INSENSITIVE, and the target's own bytes say so.  The
 * call at 0x16ad resolves to the 8-byte object at 0x674ac:
 *      e9 d3 50 00 00 90 90 90   = jmp 0x6c584 + three nops
 * 0x6c584 is the censused body of `___stricmp` (stricmp.o, 80 B).  Of the
 * members of the pinned libc.a that jump to___stricmp exactly TWO are 8 bytes
 * and they differ in their FILL: `strcasec.o` (defines _strcasecmp,
 * e9 ???????? 90 90 90) and `stub0037.o` (defines _stricmp, e9 ???????? 8d 76
 * 00).  The target has `90 90 90`, so the referenced symbol is _strcasecmp --
 * which also makes the file-index lookup case-insensitive, as a DOS game's
 * would be.  Evidence: round s3_fio4, probes/s3_fio4/stub_ident.txt. */
int fio_find(FIO *f, const char *name)
{
    int i, r;

    r = 0;
    if (!f->open)
        return 0;
    fio_basename(f, &name);
    for (i = 0; i <= 0x2ff; i++)
        if (strcasecmp(((FIOENT *)f->buf)[i].name, name) == 0) {
            r = 1;
            break;
        }
    if (!r)
        return 0;
    /* The entry address is built through a NAMED offset local, and that is
     * measured, not style: with `((FIOENT *)f->buf)[i].ofs` gcc emits
     * `mov edx,[edi+eax*1]` / `mov eax,[edi+eax*1+0x14]` (eax = i*24, edi = f)
     * where the target has the SIB roles swapped (`8b 14 38` / `8b 44 38 14`).
     * Writing the index term first (fa) or the constant first (fb) changes
     * NOTHING -- fold canonicalises that addition -- but binding the multiply to
     * a local (f3) reproduces the target's operand order exactly.  2 differing
     * bytes -> 0.  Evidence: round s3_fio4, probes/s3_fio4/report.txt. */
    {
        int o;

        o = i * 24;
        f->base = *(unsigned *)((char *)f->buf + o);
        f->end = *(unsigned *)((char *)f->buf + o + 20);
    }
    f->pos = f->base;
    fseek(f->fp, f->pos, 0);
    f->cur = i;
    return 1;
}

void fio_reset(FIO *f)
{
    f->base = -1;
    f->end = -1;
    f->pos = -1;
    f->cur = -1;
}

int fio_read(FIO *f, void *buf, int n)
{
    int i, k, p;

    if (!f->open)
        return 0;
    if (f->cur == -1)
        return 0;
    k = f->pos;
    if (f->end < k + n - 1 || n <= 0)
        return 0;
    /* `p = k` BEFORE the fread is the target's own shape: it loads f->pos into
     * EDX, uses it in the bounds test, then copies it into ESI (`mov esi,edx`)
     * before the call and runs the XOR loop on ESI (0x1779, 0x178f).  One
     * variable in ESI from the start -- the previous round's shape -- differs in
     * 44 bytes; this one is byte-identical (round s3_fio4, probes/s3_fio4). */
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

int fio_getc(FIO *f)
{
    unsigned char c;

    if (!f->open)
        return 0;
    if (f->cur == -1)
        return 0;
    fread(&c, 1, 1, f->fp);
    if (f->pos & 1)
        c ^= f->pos;
    else
        c ^= 0xff - (unsigned char)f->pos;
    f->pos++;
    if (f->pos > f->end) {
        f->pos = f->end;
        fseek(f->fp, f->pos, 0);
    }
    return c;
}

int fio_seek(FIO *f, int off, int whence)
{
    if (!f->open)
        return 0;
    if (f->cur == -1)
        return 0;
    switch (whence) {
    case 0:
        if (f->end < f->base + off)
            return 0;
        if (off < 0)
            return 0;
        fseek(f->fp, f->base + off, 0);
        f->pos = f->base + off;
        break;
    case 1:
        if (f->end < f->pos + off)
            return 0;
        if (f->pos + off < f->base)
            return 0;
        fseek(f->fp, f->pos + off, 0);
        f->pos += off;
        break;
    case 2:
        if (f->end - off > f->end)
            return 0;
        if (f->base > f->end - off)
            return 0;
        fseek(f->fp, f->end - off, 0);
        f->pos = f->end - off;
        break;
    }
    return 1;
}

int fio_rewind(FIO *f)
{
    if (!f->open)
        return 0;
    if (f->cur == -1)
        return 0;
    fseek(f->fp, f->base, 0);
    f->pos = f->base;
    return 1;
}

int fio_tell(FIO *f)
{
    if (!f->open)
        return -1;
    if (f->cur == -1)
        return -1;
    return f->pos - f->base;
}

void fio_basename(FIO *f, const char **pp)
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

/* ---- the module's LAST function: the index ENTRY LOADER -------------------
 * MEASURED at 0x1ac0 (1,180 B; disassembly probes/s3_fio7/disasm_1ac0.txt):
 * three arguments, an INLINED fio_basename at the head AND a CALLED one after
 * the f->open test (both shapes are in the target's own bytes -- the compiler
 * integrated one call site and not the other), the same case-insensitive
 * 0x300-entry scan as fio_find (strcasecmp @0x674ac, walking entry pointer),
 * the same `o = i * 24` entry build, and then an endless loop that
 *   reads a 2-byte pair  (an INLINED fio_read, n = 2),
 *   allocates one block per entry into arr[n],
 *   seeks over the payload and back (two fio_seek calls),
 *   reads the whole block (an INLINED fio_read, n = size) and
 *   bumps the first two words of the block,
 * stopping when the data runs out (fio_reset + return n) or when a read in the
 * MIDDLE of an entry fails (dispose of every block so far, reset, return 0).
 *
 * The alloc/dispose calls at 0x667b0 and 0x6679c are the C++ allocation
 * operators' library bodies -- MEASURED against the pinned archives
 * (evidence: probes/s3_fio7/libgcc_ops.txt):
 *   _op_vnew.o  .text 55 89 e5 ff 75 08 e8 .. c9 c3 90 90 90  (16 B)
 *               defines ___builtin_vec_new, calls ___builtin_new @0x667c0;
 *   _op_dele.o  .text 55 89 e5 8b 45 08 85 c0 74 06 50 e8 .. c9 c3 90 90 (20 B)
 *               defines ___builtin_delete, calls _free @0x6a640.
 * The target's own dwords at the two sites derive exactly those two addresses,
 * so the operators are called through their C-level names -- which is what the
 * object's relocation records name.
 */
extern void *__builtin_vec_new(unsigned);
extern void __builtin_delete(void *);

int fio_load(FIO *f, const char *name, void **arr)
{
    int n = 0;
    int k, j;
    unsigned short w1, w2;

    fio_basename(f, &name);
    if (!fio_find(f, name))
        return 0;
    for (;;) {
        k = fio_tell(f);
        if (fio_read(f, &w1, 2) != 1) {
            fio_reset(f);
            return n;
        }
        if (fio_read(f, &w2, 2) != 1) {
            for (j = 0; j < n; j++)
                __builtin_delete(arr[n]);
            fio_reset(f);
            return 0;
        }
        arr[n] = __builtin_vec_new((w2 + 1) * (w1 + 1) + 4);
        if (!arr[n]) {
            for (j = 0; j < n; j++)
                __builtin_delete(arr[n]);
            fio_reset(f);
            return 0;
        }
        fio_seek(f, (w2 + 1) * (w1 + 1) + 2 + k, 0);
        fio_seek(f, k, 0);
        if (fio_read(f, arr[n], (w1 + 1) * (w2 + 1) + 4) != 1) {
            for (j = 0; j <= n; j++)
                __builtin_delete(arr[n]);
            fio_reset(f);
            return 0;
        }
        {
            unsigned short *t = (unsigned short *)arr[n];

            t[0]++;
            t[1]++;
        }
        n++;
    }
}

int fio_entry(FIO *f, const char *name, void *buf, int off, int size)
{
    fio_basename(f, &name);
    if (!fio_find(f, name))
        return 0;
    if (size == -1) {
        fio_seek(f, 0, 2);
        size = fio_tell(f) + 1;
    }
    if (!fio_seek(f, off, 0)) {
        fio_reset(f);
        return 0;
    }
    if (fio_read(f, buf, size) != 1) {
        fio_reset(f);
        return 0;
    }
    fio_reset(f);
    return 1;
}

/* TU end pad: 16-byte alignment at 0x21d2..0x21e0 (14 B). */
__asm__(".balign 16\n");

