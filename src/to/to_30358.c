/* EXTRA_FLAGS: -O3 -Wall -fomit-frame-pointer -malign-jumps=2 -malign-functions=0 */

struct g_state {
    char pad[0x1bc];
    int marker;
};

extern void g_1add0(void *state, void *arg);

void t_30358(struct g_state *state, void *arg)
{
    state->marker = 0x1aecc;
    g_1add0((void *)state, arg);
}
