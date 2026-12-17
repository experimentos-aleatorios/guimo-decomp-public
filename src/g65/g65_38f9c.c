/* EXTRA_FLAGS: -malign-functions=0 */
/* Row 0x38f9c: a frameless empty function whose single `ret` is followed by
 * the compiler's inter-function alignment filler (`jmp` over 13 `nop`s to the
 * next 16-byte boundary).  Suppressing the default 16-byte function alignment
 * lets the single trailing `.align 4` layout pad reproduce the 16-B slice.
 */
void t_38f9c(void)
{
}

__asm__(".align 4");
