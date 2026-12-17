/* Reconstruction of the tiny frameless function at 0x36308. */

struct g_state {
    char reserved[0x1bc];
    int code;
};

extern void g_1add0(void *state, void *arg);

void t_36308(struct g_state *state, void *arg)
{
    state->code = 0x1aecc;
    g_1add0(state, arg);
}
