/* EXTRA_FLAGS: */
extern void g_1add0(void *p, void *q);

void t_323e8(void *p, void *q)
{
    *(unsigned int *)((char *)p + 0x1bc) = 0x1aecc;
    g_1add0(p, q);
}
