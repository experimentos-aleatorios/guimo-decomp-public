/* EXTRA_FLAGS: -fomit-frame-pointer -m486 -malign-functions=4 -malign-loops=2 -malign-jumps=4 */
/* fio2 0x2490 -- single-archive-record loader (992 B, 0x2490..0x2870, G68.O).
 *
 * Reconstructed C semantics (cc1, GCC 2.7.2.1): in the original translation
 * unit, the FIO helpers (fio_basename, fio_find, fio_reset, fio_read,
 * fio_rewind) were defined in the same TU and inlined at -O3, except the call
 * inside fio_find to fio_basename (0x1a90), which was defined after fio_find.
 * Trailing `.align 4` reproduces GAS 2.7's 15-byte 16-byte function alignment
 * pad (`eb 0d` + 13x `0x90`) at 0x2861..0x2870.
 */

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

typedef struct FIOENT {
    unsigned ofs;
    char name[16];
    unsigned end;
} FIOENT;

extern void g_1a90(FIO *, const char **);
extern int g_674ac(const char *, const char *);
extern void g_674b4(void *, int, int);
extern int g_672ac(void *buf, int size, int count, void *fp);
extern int g_675a4(void *);
extern void *g_667b0(unsigned);
extern void g_6679c(void *);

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

static int fio_rewind(FIO *f)
{
    if (!f->open)
        return 0;
    if (f->cur == -1)
        return 0;
    g_674b4(f->fp, f->base, 0);
    f->pos = f->base;
    return 1;
}

int t_2490(FIO *f, const char *name, short **rec)
{
    unsigned short w1, w2;
    short *p;

    base_name(&name);
    if (!fio_find(f, name))
        return 0;
    if (fio_read(f, &w1, 2) != 1) {
        fio_reset(f);
        return 0;
    }
    if (fio_read(f, &w2, 2) != 1) {
        fio_reset(f);
        return 0;
    }
    *rec = (short *)g_667b0(4 + (w2 + 1) * (w1 + 1));
    if (!*rec) {
        fio_reset(f);
        return 0;
    }
    fio_rewind(f);
    if (fio_read(f, *rec, 4 + (w1 + 1) * (w2 + 1)) != 1) {
        g_6679c(*rec);
        fio_reset(f);
        return 0;
    }
    p = *rec;
    p[0]++;
    p[1]++;
    fio_reset(f);
    return 1;
}

__asm__(".align 4\n");
