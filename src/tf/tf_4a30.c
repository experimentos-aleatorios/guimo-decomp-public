/* EXTRA_FLAGS: -fno-omit-frame-pointer */
/* Reconstruction of the 0x4a30 row: release the object stored at
   offset 0x614 of the argument, then clear that slot. */
struct g_owner {
    char before[0x614];
    void *held;
};

extern void g_6679c(void *);

void t_4a30(struct g_owner *owner)
{
    void *held = owner->held;
    if (held != 0) {
        g_6679c(held);
        owner->held = 0;
    }
}

__asm__(".align 4");
