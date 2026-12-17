/* Reconstruction of the 0x27c18 row: store a field in the first argument,
   then forward both arguments to the common helper. */
extern void g_1d5c4(void *first, void *second);

void t_27c18(void *first, void *second)
{
    *(unsigned int *)((char *)first + 0x1bc) = 0x29090u;
    g_1d5c4(first, second);
}
