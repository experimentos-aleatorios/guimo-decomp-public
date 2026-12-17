extern int g_67c94(void *, long);

extern char g_5e1b0;
extern char g_5e1c0;

int t_5e180(void)
{
    char *hi = &g_5e1b0;
    char *lo = &g_5e1c0;
    long span = hi - lo;
    return g_67c94(lo, span) == 0;
}

void t_5e1b0(void)
{
}

__asm__(".align 4");

void t_5e1c0(void)
{
}
