/* Reconstruction of row 0x24988.
 * first -> %edx (store base, pushed last), second -> %eax (pushed first).
 */
extern void g_1d5c4(void *first, void *second);

void t_24988(void *first, void *second)
{
    *(unsigned int *)((char *)first + 0x1bc) = 0x28e18u;
    g_1d5c4(first, second);
}
