/* Reconstruction of the 0x2b0f0 row: initializer thunk. */
struct row_state {
    char before_field[0x1bc];
    const void *hook_table;
};

extern const char g_2b248[];
extern void g_1d5c4(struct row_state *state, void *arg);

void t_2b0f0(struct row_state *state, void *arg)
{
    state->hook_table = g_2b248;
    g_1d5c4(state, arg);
}
