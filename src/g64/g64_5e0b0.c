#include <pc.h>

extern unsigned short g_85290;

static __inline__ void dsp_write(int val)
{
    while (inportb(g_85290) & 0x80)
        ;
    outportb(g_85290, val);
}

void t_5e0b0(int count)
{
    dsp_write(0x48);
    dsp_write(count & 0xff);
    dsp_write(count >> 8);
    dsp_write(0x90);
}

__asm__(".align 4");
