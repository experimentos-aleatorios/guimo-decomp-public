/* Reconstruction of the 0x3a4ec row:
 *   edx = first argument, eax = second argument
 *   *(unsigned int *)(edx + 0x1bc) = 0x1aecc
 *   g_1add0(first, second)
 */
extern void g_1add0(void *first, void *second);

void t_3a4ec(void *first, void *second)
{
    *(unsigned int *)((char *)first + 0x1bc) = 0x1aecc;
    g_1add0(first, second);
}
