/* Reconstruction of the 0x2c2c4 row.
 *
 * The record pointer arrives in the first stack argument; the routine clears
 * a status word in the record and then reports the record and the second
 * argument to the shared helper.
 */
extern void g_1add0(void *record, void *value);

void t_2c2c4(void *record, void *value)
{
    *(unsigned int *)((char *)record + 0x1bc) = 0x1aeccU;
    g_1add0(record, value);
}

__asm__(".align 4");
