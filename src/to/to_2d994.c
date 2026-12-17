/* Row 0x2d994: set a state field, then hand the state and argument to
 * the shared helper at 0x1add0.  The pinned i386 cdecl chain loads the
 * two incoming arguments into edx/eax and lets the caller pop them. */
struct g_2d994_state {
    char reserved[0x1bc];
    int field;
};

extern void g_1add0(void *state, int value);

void t_2d994(struct g_2d994_state *state, int value)
{
    state->field = 0x1aecc;
    g_1add0(state, value);
}
