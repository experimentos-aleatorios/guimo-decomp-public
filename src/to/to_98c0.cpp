/* Reconstruction of the 64-byte row at 0x98c0: a predicate that tests and
 * clears a per-index status word held in a fixed-offset field of a block. */
struct status_block {
    char reserved[0x11c];
    int flags[1];
};

extern "C" int t_98c0(struct status_block *block, int index)
{
    if (block->flags[index] == 1) {
        block->flags[index] = 0;
        return 1;
    }
    return 0;
}

__asm__(".align 4");
