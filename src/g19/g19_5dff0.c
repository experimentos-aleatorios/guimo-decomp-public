/* EXTRA_FLAGS: -O3 -Wall -fomit-frame-pointer -malign-jumps=2 */
/* t_5dff0 -- program the Sound Blaster DSP time constant (high-byte form).
 *
 * Row 0x5dff0..0x5e040 (80 B, G19_0061.O, carrier src/g19/g19.c).
 * Polls the DSP write-status port (g_85290) until bit 7 clears, issues
 * command 0x40 ("set time constant"), computes the high byte of
 * (0x10000 - 256000000 / rate), polls again, and writes that byte.
 */
#include <pc.h>

extern unsigned short g_85290;

void t_5dff0(int rate)
{
    unsigned tc;

    while (inportb(g_85290) & 0x80)
        ;
    outportb(g_85290, 0x40);

    tc = 0x10000 - 256000000 / rate;
    tc >>= 8;

    while (inportb(g_85290) & 0x80)
        ;
    outportb(g_85290, (unsigned char)tc);
}
