/* Reconstruction of the 32-B row at 0x34ef8.
 * Frameless, -O3 cdecl: args arrive in 4(%esp), 8(%esp), and the
 * callee cleans up the two pushed arguments itself.
 */
extern void g_1add0(void *row, void *ctx);

void t_34ef8(void *row, void *ctx)
{
    *(unsigned long *)((char *)row + 0x1bc) = 0x1aeccUL;
    g_1add0(row, ctx);
}
