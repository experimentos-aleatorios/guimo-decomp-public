/* Reconstruction of the 0x36ac8 row:
 *   edx = first argument, eax = second argument
 *   *(int *)(edx + 0x1bc) = 0x1aecc;
 *   tail call-free invocation of the helper at 0x1add0 with (edx, eax)
 */
struct g_state {
    char pad[0x1bc];
    int mode;
};

extern void g_1add0(void *state, void *value);

void t_36ac8(void *state, void *value)
{
    ((struct g_state *)state)->mode = 0x1aecc;
    g_1add0(state, value);
}
