/* EXTRA_FLAGS: -O3 -fomit-frame-pointer -malign-loops=2 -malign-jumps=2 */
/* 0x5e040 (104 B, G17_0001.O, src/g17/g17.c):
 * Sound Blaster DSP block-length + auto-init DMA command writer.
 * Sends 0x48 (Set DMA Block Size), low byte of len, high byte of len,
 * and 0x1c (Start Auto-Init 8-bit DMA) via the DSP write/status port
 * global g_85290 (0x85290), polling status bit 7 before each byte.
 */
#include <pc.h>

extern unsigned short g_85290;

static __inline__ void write_dsp(int byte)
{
    while (inportb(g_85290) & 0x80)
        ;
    outportb(g_85290, byte);
}

void t_5e040(int len)
{
    write_dsp(0x48);
    write_dsp(len & 0xff);
    write_dsp(len >> 8);
    write_dsp(0x1c);
}
