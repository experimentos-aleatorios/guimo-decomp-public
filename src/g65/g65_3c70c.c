/*
 * Row 0x3c70c is a one-byte lock-end marker followed by GAS 2.7's
 * 15-byte .align 4 jump-over-fill pad: `c3`, then `eb 0d` and 13 nops.
 * The ret is an ordinary empty C function; the jump and its nop fill are
 * the alignment the pinned assembler emits for the next 16-aligned item.
 */

void t_3c70c(void)
{
}

__asm__(".align 4");
