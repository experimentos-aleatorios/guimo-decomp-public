/* Reconstruction of 0x2f818: check a mode field, clear a flag if it is 2. */

struct inner_state {
    char before_mode[0x20];
    int mode;
    char between[0xb0];
    int flag;
};

struct outer_state {
    char before_link[0xac];
    struct inner_state *link;
};

void t_2f818(struct outer_state *outer)
{
    struct inner_state *inner = outer->link;

    if (inner->mode == 2) {
        inner->flag = 0;
    }
}

/* Section-alignment layout: the pinned GAS fills to 4-byte alignment. */
__asm__(".align 4");
