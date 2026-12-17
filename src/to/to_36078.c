/* Candidate reconstruction for row 0x36078. */
struct g_state {
    char before[0x1bc];
    int code;
};

extern void g_1add0(void *state, void *arg);

void t_36078(struct g_state *state, void *arg)
{
    state->code = 0x1aecc;
    g_1add0(state, arg);
}
