/* Reconstruction of row 0x2cf14: set a field on a state object, then
   forward both arguments to the handler at 0x1add0. */
extern void g_1add0(void *state, void *arg);

void t_2cf14(void *state, void *arg)
{
    unsigned int *words = (unsigned int *)state;
    words[0x1bc / 4] = 0x1aecc;
    g_1add0(state, arg);
}
