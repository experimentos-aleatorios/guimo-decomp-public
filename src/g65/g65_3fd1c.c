/* Reconstruction of the 16-byte .text slice at 0x3fd1c.
 *
 * The entry itself is an empty leaf: the compiled body is just `ret`.
 * Everything that follows it in the row is the alignment region that the
 * assembler fills with a forward `jmp` over NOPs when it rounds the section
 * up to the 16-byte boundary (measured: c3 eb 0d 90 ... 90).  Expressing that
 * layout with the single permitted trailing alignment pad reproduces the
 * whole row exactly; no instruction bytes are injected.
 */
void t_3fd1c(void) {}

__asm__(".align 4");
