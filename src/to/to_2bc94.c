/* EXTRA_FLAGS: -O3 -Wall -fomit-frame-pointer -malign-jumps=2 */
extern void g_1add0(void *p, void *q);

void t_2bc94(void *p, void *q)
{
    *(unsigned int *)((char *)p + 0x1bc) = 0x1aeccU;
    g_1add0(p, q);
}
