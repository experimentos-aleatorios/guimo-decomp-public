/* EXTRA_FLAGS: -fno-omit-frame-pointer */
/* t_5f8c: release the object held at offset 0x624, then clear the field. */
struct owner {
    char before[0x624];
    void *held;
};

extern void g_6679c(void *);

void t_5f8c(struct owner *self)
{
    void *held = self->held;
    if (held != 0) {
        g_6679c(held);
        self->held = 0;
    }
}

__asm__(".align 4");
