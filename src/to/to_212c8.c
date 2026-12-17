/* EXTRA_FLAGS: -O3 -fomit-frame-pointer -malign-jumps=2 -malign-functions=0 */

extern void g_1d5c4(void *, void *);

void t_212c8(void *p, void *q)
{
    *(unsigned int *)((char *)p + 0x1bc) = 0x29090;
    g_1d5c4(p, q);
}
