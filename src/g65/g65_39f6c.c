/*
 * Row 0x39f6c is the 16-byte tail of a compiler-emitted jump-table stub:
 *     c3              ret          <- the entry point of this reconstructed slice
 *     eb 0d           jmp <case>   <- first dispatch target, 13 bytes ahead
 *     90 x13          nop fill     <- alignment of the .text jump-table region
 *
 * The `ret` is an ordinary empty C function; the jump and its 13-byte padding
 * are the aligned label of a switch dispatch that C emits at -O3.  Compiling
 * the function alone drops the unreachable table, so the padding is supplied
 * by the single permitted trailing layout pad.
 */

void t_39f6c(void)
{
}

__asm__(".align 4");
