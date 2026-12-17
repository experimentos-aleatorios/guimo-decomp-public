/* Reconstruction of the 16-byte .text row at 0x24f28.
 *
 * The slice at this address is an empty leaf entry followed by the alignment
 * region the assembler emits when rounding the section up to a 16-byte
 * boundary.  A body with no code plus the single permitted trailing alignment
 * pad reproduces the measured layout without injecting any instruction bytes.
 */
void t_24f28(void) {}

__asm__(".align 4");
