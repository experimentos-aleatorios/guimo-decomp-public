/* Readable C++ reconstruction of row 0x4b600 (176-B slice 0x4b600..0x4b6b0,
 * carrier src/g64/g64.c): scan the 160-entry pool for the minimum score; if
 * the candidate's score (`d->score`) exceeds that minimum, replace that entry's
 * score, 10-byte info, and 900-byte data from `d` and increment `p->count`.
 *
 * Compiled with pinned GCC 2.7.2.1 cc1plus (`extern "C"`) and default `--tu g64`
 * flags (`src/g25/gcc.opt` + B1, no EXTRA_FLAGS).  Zero volatile, zero inline
 * asm barriers, zero register pins, zero `_g_0`.  Trailing `__asm__(".align 4");`
 * reproduces the 2-B `.align 4` tail pad (`lea (%esi),%esi` at 0x4b6ae..0x4b6af)
 * that originally aligned the following function in the carrier TU.
 */

#include <string.h>

struct Entry {
    int score;          /* 0x000 */
    char data[900];     /* 0x004..0x388 (0x384 bytes = 225 dwords) */
    char info[10];      /* 0x388..0x392 (padded to 0x394 = 916 bytes) */
};

struct Pool {
    int f00;
    Entry *entries;     /* 0x04 */
    int count;          /* 0x08 */
};

struct Dest {
    char pad0[0x58];
    int score;          /* 0x058 */
    char pad1[0x310 - 0x5c];
    char a[900];        /* 0x310..0x694 */
    char b[900];        /* 0x694..0xa18 */
    char info[10];      /* 0xa18..0xa22 */
};

extern "C" void t_4b600(Pool *p, Dest *d)
{
    int min_val = 99999999;
    int min_idx = 0;
    int i;

    for (i = 0; i < 160; i++) {
        if (p->entries[i].score < min_val) {
            min_val = p->entries[i].score;
            min_idx = i;
        }
    }

    if (d->score > min_val) {
        p->entries[min_idx].score = d->score;
        memcpy(p->entries[min_idx].info, d->info, 10);
        memcpy(p->entries[min_idx].data, d->a, 900);
        p->count++;
    }
}

__asm__(".align 4");
