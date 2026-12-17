struct inner {
    char pad_0[0x20];
    int state;
    char pad_1[0xd4 - 0x24];
    int marker;
};

struct outer {
    char pad_0[0xac];
    struct inner *inner;
};

void t_2f258(struct outer *arg)
{
    struct inner *p = arg->inner;
    if (p->state == 2)
        p->marker = 0;
}

/* layout pad for the pinned toolchain's section alignment */
__asm__(".align 4");
