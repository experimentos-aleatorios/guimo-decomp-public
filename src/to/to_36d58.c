/* Reconstruction for row 0x36d58.
 * The row stores a fixed 32-bit configuration value into a state object
 * and then forwards (state, context) to a shared helper.
 */

struct g_36d58_state {
    char reserved[0x1bc];
    int mode;
};

extern void g_1add0(void *state, void *context);

void t_36d58(struct g_36d58_state *state, void *context)
{
    state->mode = 0x1aecc;
    g_1add0(state, context);
}

__asm__(".align 4");
