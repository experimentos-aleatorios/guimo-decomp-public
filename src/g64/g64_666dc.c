/* EXTRA_FLAGS: -malign-jumps=4 -malign-loops=2 -malign-functions=4 */
/* Row 0x666dc (128-B slice 0x666dc..0x6675c, object G64_152D.O, carrier src/g64/g64.c).
 * Genuine readable C (cc1, --tu g64 + EXTRA_FLAGS: -malign-jumps=4 -malign-loops=2 -malign-functions=4).
 *
 * Custom heap largest-free-block query: if the allocation table is full
 * (g_85ac0 >= g_85ad4) returns 0; otherwise scans the free-block table g_85ac4
 * (capacity g_85ad4, active count g_85ac8) for the largest positive block size
 * and returns best_size - 4 (subtracting the 4-byte allocation header), or 0 if
 * no free block was found.
 */

struct free_block {
    int addr;
    int size;
};

extern int g_85ac0;
extern struct free_block *g_85ac4;
extern int g_85ac8;
extern int g_85ad4;

int t_666dc(void)
{
    int rem;
    int best;
    int best_size;
    int i;

    if (g_85ac0 >= g_85ad4)
        return 0;

    rem = g_85ac8;
    best = -1;
    best_size = 0;
    for (i = 0; i < g_85ad4; i++) {
        if (rem <= 0)
            break;
        if (g_85ac4[i].size > 0) {
            rem--;
            if (g_85ac4[i].size > best_size) {
                best = i;
                best_size = g_85ac4[i].size;
            }
        }
    }
    if (best < 0)
        return 0;

    return best_size - 4;
}

__asm__(".align 4");
