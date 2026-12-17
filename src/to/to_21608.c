/* EXTRA_FLAGS: -fomit-frame-pointer */
extern int g_1d5c4(void *a, void *b);

void t_21608(void *a, void *b)
{
    *(int *)((char *)a + 0x1bc) = 0x29090;
    g_1d5c4(a, b);
}
