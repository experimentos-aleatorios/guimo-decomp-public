/* EXTRA_FLAGS: -O3 -Wall -fomit-frame-pointer -malign-functions=0 */

struct g_state;

extern void g_1d5c4(void *, void *);

void t_20148(struct g_state *self, void *arg)
{
    *(unsigned int *)((char *)self + 0x1bc) = 0x29090u;
    g_1d5c4(self, arg);
}
