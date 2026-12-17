/* Reconstruction of 0x40a2c: set a large constant in a client state
   structure, then forward the two incoming arguments to a helper. */

struct g_state {
    char reserved[0x1bc];
    unsigned int setting;
};

extern void g_1add0(struct g_state *state, void *value);

void t_40a2c(struct g_state *state, void *value)
{
    state->setting = 0x1aeccU;
    g_1add0(state, value);
}
