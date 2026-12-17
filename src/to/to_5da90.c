extern int g_859cc;

void t_5da90(void)
{
    int v = g_859cc;
    int doubled = v + v;
    if (doubled > 14)
        doubled = 14;
    g_859cc = doubled;
}
__asm__(".align 4\n");
