/* EXTRA_FLAGS: -malign-loops=3 -malign-functions=4 */
/* Sound Blaster DSP: start an 8-bit single-cycle DMA output (0x5e120..0x5e180).
 *
 * The word global g_85290 holds the DSP write/status port (base + 0x0c).
 * Each byte written to the DSP is preceded by polling bit 7 (write-busy)
 * until clear, then issuing command 0x14 (8-bit single-cycle DMA output),
 * followed by the low and high bytes of the transfer length v.
 */
#include <pc.h>

extern unsigned short g_85290;

static inline void dsp_write(int val)
{
    while ((signed char)inportb(g_85290) < 0)
        ;
    outportb(g_85290, val);
}

void t_5e120(int v)
{
    dsp_write(0x14);
    dsp_write(v & 0xff);
    dsp_write(v >> 8);
}

__asm__(".align 4\n");
