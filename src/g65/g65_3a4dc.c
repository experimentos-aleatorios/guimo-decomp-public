/* EXTRA_FLAGS: -malign-functions=0 */
/* Row 0x3a4dc: an empty function (ret) followed by the 15-byte
   alignment pad that the linker leaves in this layout slice. */
void t_3a4dc(void)
{
}

__asm__(".align 4");
