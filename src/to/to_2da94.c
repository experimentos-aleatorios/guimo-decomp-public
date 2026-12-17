/* Reconstruction of the tiny helper at 0x2da94. */

extern void g_1add0(void *owner, void *arg);

struct owner_state {
    char before[0x1bc];
    int marker;
};

void t_2da94(void *owner, void *arg)
{
    struct owner_state *state = (struct owner_state *)owner;
    state->marker = 0x1aecc;
    g_1add0(owner, arg);
}
