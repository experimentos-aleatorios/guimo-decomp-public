/* Reconstruction of 0x365a8: store 0x1aecc into a struct field, then
   forward both arguments to the helper at 0x1add0. */

struct g_365a8_state {
    char before[0x1bc];
    int  mode;
};

extern void g_1add0(void *state, void *arg);

void t_365a8(struct g_365a8_state *state, void *arg)
{
    state->mode = 0x1aecc;
    g_1add0(state, arg);
}
