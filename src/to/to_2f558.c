/* Reconstruction of the 32-byte row at 0x2f558.
 * The body writes a status/error code into the state object at offset 0x1bc,
 * then forwards both incoming arguments to the shared reporting routine.
 */

extern void g_1add0(void *state, void *context);

void t_2f558(void *state, void *context)
{
    *(unsigned int *)((char *)state + 0x1bc) = 0x1aeccU;
    g_1add0(state, context);
}
