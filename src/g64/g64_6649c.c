/* EXTRA_FLAGS: -malign-jumps=4 -malign-loops=2 -malign-functions=4 */
/* Row 0x6649c (464-B slice 0x6649c..0x6666c, object G64_5B85.O, carrier src/g64/g64.c).
 * Genuine readable C (cc1, --tu g64 + EXTRA_FLAGS: -malign-jumps=4 -malign-loops=2 -malign-functions=4).
 *
 * Custom heap free(ptr): reads the allocation table index stored at ((int *)ptr)[-1],
 * scans the free-block table g_85ac4 (capacity g_85ad4, active count g_85ac8) for
 * immediately preceding (prev_free) and succeeding (next_free) free blocks, coalesces
 * or inserts a new free-block entry, and clears g_85abc[idx].size and decrements g_85ac0.
 */

struct alloc_block {
    int addr;
    int size;
    int flags;
};

struct free_block {
    int addr;
    int size;
};

extern struct alloc_block *g_85abc;
extern int g_85ac0;
extern struct free_block *g_85ac4;
extern int g_85ac8;
extern int g_85ad4;

void t_6649c(void *ptr)
{
    int idx;
    int rem;
    int prev_free;
    int next_free;
    int i;

    if (ptr == 0)
        return;

    idx = ((int *)ptr)[-1];
    rem = g_85ac8;
    prev_free = -1;
    next_free = -1;

    for (i = 0; i < g_85ad4; i++) {
        if (rem <= 0)
            break;
        if (g_85ac4[i].size > 0) {
            rem--;
            if (g_85abc[idx].addr == g_85ac4[i].addr + g_85ac4[i].size)
                prev_free = i;
            if (g_85abc[idx].addr + g_85abc[idx].size == g_85ac4[i].addr)
                next_free = i;
            if (prev_free > 0 && next_free > 0)
                break;
        }
    }

    if (prev_free >= 0 && next_free >= 0) {
        g_85ac4[prev_free].size += g_85abc[idx].size + g_85ac4[next_free].size;
        g_85ac4[next_free].size = 0;
        g_85ac8--;
    }
    if (prev_free >= 0 && next_free < 0) {
        g_85ac4[prev_free].size += g_85abc[idx].size;
    }
    if (prev_free < 0 && next_free >= 0) {
        g_85ac4[next_free].size += g_85abc[idx].size;
        g_85ac4[next_free].addr = g_85abc[idx].addr;
    }
    if (prev_free < 0 && next_free < 0) {
        if (g_85ac8 < g_85ad4) {
            for (i = 0; i < g_85ad4; i++) {
                if (g_85ac4[i].size <= 0) {
                    g_85ac4[i].addr = g_85abc[idx].addr;
                    g_85ac4[i].size = g_85abc[idx].size;
                    g_85ac8++;
                    break;
                }
            }
        }
    }

    g_85abc[idx].size = 0;
    g_85ac0--;
}

__asm__(".align 4");
