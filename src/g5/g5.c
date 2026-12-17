/* src/g5/g5.c -- SIX game rows of the 0x3xxx/0x4xxx/0x5xxx bands (round s36_g5).
 *
 * The rows, all in the GAME region (0x1550..0x6679c) and all UNPLACED in the
 * s35 image (the A1 gate's uncovered runs inside the 0x4xxx and 0x5xxx bands):
 *
 *   0x3450 109 B   clears two 256-entry 3-byte arrays, returns the struct
 *   0x4a60  94 B   192-line clipped blit (0x140 B per line, source pitch)
 *   0x4ad0 110 B   "%s.TCT" load: operator new + load helper + operator delete
 *   0x4b70  57 B   frees the buffer, then the object itself when bit 0 is set
 *   0x529c  76 B   free + reallocate the 0x11b80-B buffer
 *   0x5eac  78 B   "%s.RGB" load into the struct's own +0x7d7c area
 *
 * FLAG FAMILY.  Every row here is compiled WITH a frame pointer
 * (`push %ebp; mov %ebp,%esp` then ebp-relative locals), unlike the proven
 * 0x2fxxx/0x3xxxx preset TUs which are `-fomit-frame-pointer`.  The build's
 * B1.OPT carries -fomit-frame-pointer, so this TU passes its own FLG file
 * (src/g5/flags.opt, the 4th EXTRA_TUS field) with the override; the command
 * line order is `@G5.OPT @B1.OPT @G5.FLG`, so the last word wins.
 *
 * EXTERNAL REFERENCES.  Three callees are not written as source yet:
 *   0x6679c  libgcc C++ `operator delete(void *)`  (_op_dele.o)
 *   0x667b0  libgcc C++ `operator new(size_t)`     (_op_vnew.o)
 *   0x1f60   a 626-B game function (census row 0x1f60, sub-esp-imm8)
 * They are called through the ABSOLUTE symbols _g_6679c / _g_667b0 / _g_1f60
 * declared in src/link/djgpp.djl, exactly as round s35 did for 0x4be20: no
 * storage is allocated, the call displacement carries the target's own value,
 * and no byte of those functions is claimed here.
 *
 * `sprintf` (0x67bfc = libc.a's sprintf.o) is called by its real name: our link
 * already provides that member (CENSUS_library.tsv: sprintf.o matched).
 *
 * FIELD LAW from the target's own operands (every displacement below is read
 * out of the target's bytes, none is inherited):
 *   +0x000  void *   file handle / owner passed to the load helper
 *   +0x008  void *   pixel buffer pointer (the blit's source screen)
 *   +0x30c  u8[0x300] 3-byte cell array (256 cells)
 *   +0x00c  u8[0x300] 3-byte cell array (256 cells)
 *   +0x60c  int      line width constant (0x140)
 *   +0x610  void *   loaded block pointer
 *   +0x614  int      source x offset
 *   +0x618  int      source stride (pitch)
 *   +0x7d7c char[]   an .RGB image area carried inside the struct
 */
#include <stdio.h>
#include <string.h>

typedef struct G5 G5;
struct G5 {
    void        *f000;                  /* +0x000 */
    char         p004[4];
    void        *f008;                  /* +0x008 pixel buffer pointer */
    unsigned char cellA[0x300];         /* +0x00c 3-byte cells */
    unsigned char cellB[0x300];         /* +0x30c 3-byte cells */
    int          f60c;                  /* +0x60c */
    void        *f610;                  /* +0x610 */
    int          f614;                  /* +0x614 */
    int          f618;                  /* +0x618 */
    char         p61c[0x7d7c - 0x61c];
    char         f7d7c[0x3000];         /* +0x7d7c */
};

/* the three not-yet-written callees (absolute, see src/link/djgpp.djl) */
extern void *g_667b0(unsigned size);     /* operator new(size_t)    */
extern void  g_6679c(void *p);           /* operator delete(void *) */
extern int   g_1f60(void *handle, char *name, void *dst, int off, int len);

/* The two format strings are TARGET DATA the link does not own yet.  MEASURED
 * DEFECT that forced these: gcc emits a function's literals immediately after
 * the PRECEDING function's code, so "%s.TCT" (target 0x4abe) landed inside the
 * g5_4a60 slice's extent and the 0x4ad0 slice referenced `g5_4a60` -- and the
 * step-3 link died with `undefined reference to 'g5_4a60'` because that row is
 * NOT placed (its source is parked, see this round's LOG).  Naming both
 * literals by their target addresses makes the `push $imm` carry the target's
 * own value and emits no literal into .text at all, exactly as s35 did for
 * 0x3f579 ("Eat this!").  The four bytes of each string stay unmade until the
 * TU that owns them is written. */
extern char g_4abe[];                    /* "%s.TCT" at target 0x4abe */
extern char g_5ea4[];                    /* "%s.RGB" at target 0x5ea4 */

/* 0x3450 -- 109 B.  Three dword stores, then 256 iterations over two 3-byte
 * cell arrays; the target's store order inside one iteration is DESCENDING
 * (+2, +1, +0) for both arrays, and the loop test is `eax <= p+0x2fd`, i.e. the
 * last index is 0x2fd (255 cells of 3 bytes = 0x2fd + 3).  Returns p. */
G5 *g5_3450(G5 *p)
{
    int i;

    p->f60c = 0x140;
    p->f008 = 0;
    p->f614 = 0;
    p->f610 = 0;
    for (i = 0; i < 0x100; i++) {
        p->cellB[i * 3 + 2] = 0;
        p->cellB[i * 3 + 1] = 0;
        p->cellB[i * 3 + 0] = 0;
        p->cellA[i * 3 + 2] = 0;
        p->cellA[i * 3 + 1] = 0;
        p->cellA[i * 3 + 0] = 0;
    }
    return p;
}

/* 0x4a60 -- 94 B.  The destination is fixed at the buffer plus 0x500 and the
 * SOURCE advances by the struct's own stride per line, so 192 lines of 0x140 B
 * are copied out of a wider source (`memcpy` -> the target's `rep movsl` with
 * ecx = 0x50 dwords, and the trailing `add %esi,pitch-0x140`). */
void g5_4a60(G5 *p, int off, int row)
{
    unsigned char *d = (unsigned char *)p->f008 + 0x500;
    unsigned char *s = (unsigned char *)p->f614 + off + p->f618 * row;
    int i;

    for (i = 0; i < 0xc0; i++) {
        memcpy(d, s, 0x140);
        d += 0x140;
        s += p->f618 - 0x140;
    }
}

/* 0x4ad0 -- 110 B.  "%s.TCT": name -> a 0x10000-byte block, then the load
 * helper is asked for (handle, name, block, 0, 0x10000) and must return 1; on
 * anything else the block is released and 0 is returned.  The target pops all
 * NINE argument dwords with one `add $0x24,%esp` (deferred argument pop). */
int g5_4ad0(G5 *p, char *name)
{
    char buf[0x30];

    sprintf(buf, g_4abe, name);
    p->f610 = g_667b0(0x10000);
    if (g_1f60(p->f000, buf, p->f610, 0, 0x10000) != 1) {
        g_6679c(p->f610);
        return 0;
    }
    return 1;
}

/* 0x4b70 -- 57 B.  Release the buffer and clear the pointer, then release the
 * object itself when bit 0 of the flag argument is set. */
void g5_4b70(G5 *p, int flags)
{
    if (p->f008) {
        g_6679c(p->f008);
        p->f008 = 0;
    }
    if (flags & 1)
        g_6679c(p);
}

/* 0x529c -- 76 B.  Release + reallocate the 0x11b80-byte buffer; 1 when the
 * allocation succeeded, -1 when it did not. */
int g5_529c(G5 *p)
{
    if (p->f008) {
        g_6679c(p->f008);
        p->f008 = 0;
    }
    p->f008 = g_667b0(0x11b80);
    if (!p->f008)
        return -1;
    return 1;
}

/* 0x5eac -- 78 B.  "%s.RGB" is loaded into the struct's OWN +0x7d7c area
 * (length -1: the whole file); 1 on success, 3 otherwise. */
int g5_5eac(G5 *p, char *name)
{
    char buf[0x30];

    sprintf(buf, g_5ea4, name);
    if (g_1f60(p->f000, buf, p->f7d7c, 0, -1) != 1)
        return 3;
    return 1;
}
