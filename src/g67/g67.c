/* EXTRA_FLAGS:  */
/* MATCHED -- row 0x21e0 (688 B: 674 B function + 14 B align pad, G67.O,
 * retired src/g67/g67.c carrier asm).
 *
 * Archive two-word header reader `t_21e0(f, name, a, b)` (fio2 family):
 *   1. Strips any directory prefix up to the last '\\' via inlined
 *      `fio_basename(f, &name)` (writing the updated pointer back to `name`).
 *   2. Looks up `name` in the open 0x300-entry archive directory via inlined
 *      `fio_find(f, name)` — which itself calls the out-of-line `g_1a90`
 *      (`fio_basename`) on its by-value parameter copy, scans `f->buf` with
 *      `g_674ac` (`strcasecmp`), loads `base`/`end`/`pos`, seeks `f->fp` via
 *      `g_674b4` (`fseek`), and records `f->cur`.
 *   3. Reads two XOR-encrypted 16-bit header words into `*a` and `*b` via two
 *      inlined `fio_read(f, dst, 2)` calls (`g_672ac` = `fread`, `g_675a4` =
 *      `ftell`), resetting `base/end/pos/cur = -1` (`fio_reset`) and returning
 *      0 on failure.
 *   4. Increments `*a` and `*b`, resets the archive cursor (`fio_reset`), and
 *      returns 1.
 *
 * Compiled as plain C (cc1 2.7.2.1) with the standard B1/G67 flag chain
 * (`-O3 -Wall -fomit-frame-pointer -m486 -malign-functions=4 -malign-loops=2
 * -malign-jumps=4`); no EXTRA_FLAGS required.  Trailing `__asm__(".align 4");`
 * reproduces the 14-B inter-function 16-B alignment pad at 0x2482..0x2490.
 */

typedef struct FIOENT {
    unsigned ofs;
    char name[16];
    unsigned end;
} FIOENT;

typedef struct FIO {
    unsigned char buf[0x4800];
    void *fp;
    int open;
    int cur;
    int base;
    int end;
    int pos;
    char name[64];
} FIO;

extern void g_1a90(FIO *f, const char **pp);
extern int g_674ac(const char *a, const char *b);
extern int g_674b4(void *fp, long off, int whence);
extern unsigned g_672ac(void *buf, unsigned sz, unsigned cnt, void *fp);
extern long g_675a4(void *fp);

static void fio_basename(FIO *f, const char **pp)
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

static int fio_find(FIO *f, const char *name)
{
    int i, r;

    r = 0;
    if (!f->open)
        return 0;
    g_1a90(f, &name);
    for (i = 0; i <= 0x2ff; i++)
        if (g_674ac(((FIOENT *)f->buf)[i].name, name) == 0) {
            r = 1;
            break;
        }
    if (!r)
        return 0;
    {
        int o;

        o = i * 24;
        f->base = *(unsigned *)((char *)f->buf + o);
        f->end = *(unsigned *)((char *)f->buf + o + 20);
    }
    f->pos = f->base;
    g_674b4(f->fp, f->pos, 0);
    f->cur = i;
    return 1;
}

static void fio_reset(FIO *f)
{
    f->base = -1;
    f->end = -1;
    f->pos = -1;
    f->cur = -1;
}

static int fio_read(FIO *f, void *buf, int n)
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
    if (g_672ac(buf, n, 1, f->fp) != 1)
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
    f->pos = g_675a4(f->fp);
    return 1;
}

int t_21e0(FIO *f, const char *name, unsigned short *a, unsigned short *b)
{
    fio_basename(f, &name);
    if (!fio_find(f, name))
        return 0;
    if (fio_read(f, a, 2) != 1) {
        fio_reset(f);
        return 0;
    }
    if (fio_read(f, b, 2) != 1) {
        fio_reset(f);
        return 0;
    }
    (*a)++;
    (*b)++;
    fio_reset(f);
    return 1;
}

__asm__(".align 4");
