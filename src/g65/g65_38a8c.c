/* EXTRA_FLAGS: -malign-functions=0 */
/* Row 0x38a8c: an empty function (a single `ret`) followed by the 15-byte
 * alignment pad this 16-B layout slice occupies in the carrier TU. */
void t_38a8c(void)
{
}

__asm__(".align 4");
