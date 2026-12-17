/* Reconstruction of the 32-byte row at 0x268a8.
 *
 * The object carries a pointer field at offset 0x1bc.  This routine stores
 * the constant handle 0x29090 into that field and forwards the object and
 * its auxiliary value to the helper at 0x1d5c4.
 */
typedef struct {
    unsigned char pad[0x1bc];
    void *field;
} ST1bc;

extern void g_1d5c4(ST1bc *state, int value);

void t_268a8(ST1bc *state, int value)
{
    state->field = (void *)0x29090;
    g_1d5c4(state, value);
}

__asm__(".align 4");
