/* EXTRA_FLAGS: -fno-omit-frame-pointer */
extern void g_6679c(void *);

void t_4b40(void *arg)
{
    char *base = (char *)arg;
    void *pending = *(void **)(base + 0x610);

    if (pending != 0) {
        g_6679c(pending);
        *(void **)(base + 0x610) = 0;
    }
}

__asm__(".align 4");
