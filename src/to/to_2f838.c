/* Reconstruction of row 0x2f838: set a state field, then hand the state
 * and the caller's second argument to the shared handler. */
extern void g_1add0(void *state, void *arg);

void t_2f838(void *state, void *arg)
{
    *(unsigned int *)((char *)state + 0x1bc) = 0x1aecc;
    g_1add0(state, arg);
}
