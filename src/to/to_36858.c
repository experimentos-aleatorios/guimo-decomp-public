/* EXTRA_FLAGS: -O3 -Wall -fomit-frame-pointer */
extern void g_1add0(void *, void *);

void t_36858(void *p, void *a)
{
    *(unsigned int *)((char *)p + 0x1bc) = 0x1aecc;
    g_1add0(p, a);
}
