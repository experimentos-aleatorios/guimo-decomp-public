/* Row 0x3d49c is the tail of a frameless function: the prologue and body
   belong to the preceding slice, and this 16-B unit starts at its final ret.
   The remaining bytes are a jump to the next function followed by alignment
   nops.  An empty C function supplies that ret; the single permitted trailing
   layout pad asks the assembler to align the next function to 16 B. */
void t_3d49c(void)
{
}

__asm__(".align 4");
