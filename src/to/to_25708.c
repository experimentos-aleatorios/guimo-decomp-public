/* Reconstruction of the 0x25708 row: a two-argument setter that writes a
   constant into a struct field and forwards both arguments to a callback. */

extern void g_1d5c4(void *owner, void *value);

void t_25708(void *owner, void *value)
{
    ((unsigned int *)owner)[0x1bc / sizeof(unsigned int)] = 0x29090u;
    g_1d5c4(owner, value);
}
