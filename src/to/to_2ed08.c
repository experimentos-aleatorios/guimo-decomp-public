/* Reconstruction of row 0x2ed08: set a field in the first argument,
 * then forward both arguments to the helper at 0x1add0.
 */
extern void g_1add0(void *first, void *second);

void t_2ed08(void *first, void *second)
{
    *(unsigned int *)((char *)first + 0x1bc) = 0x1aeccU;
    g_1add0(first, second);
}
