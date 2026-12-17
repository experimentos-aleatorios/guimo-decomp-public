/* Readable C++ reconstruction of row 0x4b4d0 (304-B slice 0x4b4d0..0x4b600,
 * carrier src/g64/g64.c): pick an unused random pool entry (0..159), copy its
 * 10-byte header and 900-byte data twice into destination, mark it used, and
 * decrement the pool count; if the pool is empty, call g_23ca8(d).
 *
 * Compiled with pinned GCC 2.7.2.1 cc1plus (`extern "C"`) and default `--tu g64`
 * flags (`src/g25/gcc.opt` + B1, no EXTRA_FLAGS).  Zero volatile, zero inline
 * asm barriers, zero register pins, zero `_g_0`.  Trailing `__asm__(".align 4");`
 * reproduces the 13-B `.align 4` multi-byte `lea` tail pad (0x4b5f3..0x4b5ff)
 * that originally aligned the following function in the carrier TU.
 */

#include <string.h>

extern "C" {
extern void g_23ca8(void *);
extern int g_7512c[16384];
extern int g_8512c;
}

struct Entry {
    int used;           /* 0x000: -1 when consumed */
    char data[900];     /* 0x004..0x388 (0x384 bytes = 225 dwords) */
    char info[10];      /* 0x388..0x392 (padded to 0x394 = 916 bytes) */
};

struct Pool {
    int f00;
    Entry *entries;     /* 0x04 */
    int count;          /* 0x08 */
};

struct Dest {
    char pad0[0x310];
    char a[900];        /* 0x310..0x694 */
    char b[900];        /* 0x694..0xa18 */
    char info[10];      /* 0xa18..0xa22 */
};

extern "C" void t_4b4d0(Pool *p, Dest *d)
{
    int idx;

    if (p->count != 0) {
        do {
            if (g_8512c <= 0x3fff) {
                idx = g_7512c[g_8512c++] % 160;
            } else {
                g_8512c = 0;
                idx = g_7512c[0] % 160;
            }
        } while (p->entries[idx].used == -1);
    } else {
        g_23ca8(d);
        return;
    }

    memcpy(d->info, p->entries[idx].info, 10);
    memcpy(d->a, p->entries[idx].data, 900);
    memcpy(d->b, p->entries[idx].data, 900);
    p->entries[idx].used = -1;
    p->count--;
}

__asm__(".align 4");
