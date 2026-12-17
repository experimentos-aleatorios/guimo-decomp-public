/* Reconstruction of row 0x22c98.
 *
 * The routine writes a fixed status word into a field of its first argument
 * and then forwards both arguments to the shared lock/unlock helper.
 */
extern void g_1d5c4(void *owner, void *node);

void t_22c98(void *owner, void *node)
{
    *(unsigned int *)((char *)owner + 0x1bc) = 0x29090u;
    g_1d5c4(owner, node);
}

__asm__(".align 4");
