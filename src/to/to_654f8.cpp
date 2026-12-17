/* EXTRA_FLAGS: */
/* Getter for a global scalar; trailing NOPs are compiler alignment padding. */
extern int g_859e4;

extern "C" int t_654f8(void)
{
    return g_859e4;
}

__asm__(".align 4");
