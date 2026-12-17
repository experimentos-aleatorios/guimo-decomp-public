/* Readable reconstruction of row 0x31ff8.
 *
 * The slot at offset 0x1bc of the first argument is set to a fixed tag,
 * then both arguments are forwarded to the shared helper.
 */
extern void g_1add0(void *first, void *second);

void t_31ff8(void *first, void *second)
{
    *(unsigned int *)((char *)first + 0x1bc) = 0x1aecc;
    g_1add0(first, second);
}
