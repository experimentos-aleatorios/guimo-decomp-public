/* EXTRA_FLAGS: -fno-omit-frame-pointer */
/* Reconstruction of the 0x5f4c row: clear ten pointer slots of an object,
   disposing of each non-null slot through the game's release callback. */

extern void g_6679c(void *item);

struct g_holder {
    char before[0x634];
    void *item[10];
};

void t_5f4c(struct g_holder *holder)
{
    struct g_holder *self = holder;
    int i;

    for (i = 0; i <= 9; i++) {
        void *item = self->item[i];
        if (item != 0) {
            g_6679c(item);
            self->item[i] = 0;
        }
    }
}

/* Emit the target's 4-byte multi-byte nop tail pad after the function. */
__asm__(".align 4");
