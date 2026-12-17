/* EXTRA_FLAGS: -malign-jumps=4 -malign-loops=2 -malign-functions=4 */
/* Row 0x6634c (336-B slice 0x6634c..0x6649c, object G64_38E1.O, carrier src/g64/g64.c).
 * Genuine readable C (cc1, --tu g64 + EXTRA_FLAGS: -malign-jumps=4 -malign-loops=2 -malign-functions=4).
 *
 * Custom heap malloc(size): finds a free allocation-table slot in g_85abc (capacity
 * g_85ad4, active count g_85ac0), rounds size up to a 4-byte multiple plus a 4-byte
 * header for the slot index, searches the free-block table g_85ac4 (active count
 * g_85ac8, initial bound g_85ad0 + 1) for the best-fit block, records the allocation,
 * writes the slot index into the 4-byte header, shrinks or retires the free block,
 * and returns (void *)(addr + 4).
 */

struct alloc_block {
    int addr;
    int size;
    int req_size;
};

struct free_block {
    int addr;
    int size;
};

extern struct alloc_block *g_85abc;
extern int g_85ac0;
extern struct free_block *g_85ac4;
extern int g_85ac8;
extern int g_85ad0;
extern int g_85ad4;

void *t_6634c(int size)
{
    int slot;
    int orig_size;
    int best;
    int best_size;
    int rem;
    int i;

    if (size < 0 || g_85ac0 >= g_85ad4)
        return 0;

    slot = -1;
    for (i = 0; i < g_85ad4; i++) {
        if (g_85abc[i].size <= 0) {
            slot = i;
            break;
        }
    }
    if (slot < 0)
        return 0;

    orig_size = size;
    if ((size & 3) == 0)
        size += 4;
    else
        size += 8 - (size & 3);

    best = -1;
    best_size = g_85ad0 + 1;
    rem = g_85ac8;
    for (i = 0; i < g_85ad4; i++) {
        if (rem <= 0)
            break;
        if (g_85ac4[i].size > 0) {
            rem--;
            if (g_85ac4[i].size >= size && g_85ac4[i].size < best_size) {
                best = i;
                best_size = g_85ac4[i].size;
            }
        }
    }
    if (best < 0)
        return 0;

    g_85abc[slot].req_size = orig_size;
    g_85abc[slot].size = size;
    g_85abc[slot].addr = g_85ac4[best].addr;
    g_85ac0++;
    *(int *)g_85abc[slot].addr = slot;

    g_85ac4[best].addr += size;
    g_85ac4[best].size -= size;
    if (g_85ac4[best].size <= 0)
        g_85ac8--;

    return (void *)(g_85abc[slot].addr + 4);
}

__asm__(".align 4");
