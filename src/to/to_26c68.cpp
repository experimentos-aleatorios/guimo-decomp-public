/* EXTRA_FLAGS: -malign-jumps=4 */
extern "C" int g_1d114(void *);

extern "C" int t_26c68(void *p)
{
    if (g_1d114(p) == 1)
        return 1;
    return 0;
}

__asm__(".align 4");
