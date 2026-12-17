/* 0x5df90 -- Sound Blaster DSP time constant (8-bit single-cycle rate setup).
 * Programs DSP command 0x40 ("Set Time Constant") followed by the time
 * constant byte `256 - (1000000 / rate)` via the DSP write port g_85290.
 *
 * EXTRA_FLAGS: -O3 -Wall -fomit-frame-pointer -malign-jumps=2
 */
#include <pc.h>

extern unsigned short g_85290;

static __inline__ void dsp_write(int val)
{
    while (inportb(g_85290) & 0x80)
        ;
    outportb(g_85290, val);
}

void t_5df90(int rate)
{
    unsigned char tc;

    dsp_write(0x40);
    tc = 256 - (1000000 / rate);
    dsp_write(tc);
}

__asm__(".align 4");
