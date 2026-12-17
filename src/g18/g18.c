/* Program the 8237 DMA controller for a single transfer.
 * g_85298 holds the channel mask; g_85258 holds the controller port
 * for each channel. */
#include <pc.h>

extern unsigned char g_86c10;
extern unsigned int g_85298;
extern unsigned short g_85258[];

static __inline__ void wrport(unsigned short port, unsigned char value)
{
    outportb(port, value);
}

void t_5e1c4(unsigned int address, unsigned int count)
{
    unsigned int port;
    unsigned int low;
    unsigned int high;
    unsigned int mask;

    g_86c10 = 0x58;
    high = address >> 16;
    low = (unsigned short)address;
    mask = g_85298;

    wrport(0x0a, (unsigned char)(mask | 0x04));
    wrport(0x0c, 0);
    wrport(0x0b, (unsigned char)(mask | 0x58));

    port = mask << 1;
    wrport((unsigned short)port, (unsigned char)low);
    wrport((unsigned short)port, (unsigned char)(low >> 8));
    wrport((unsigned short)(port + 1), (unsigned char)count);
    wrport((unsigned short)(port + 1), (unsigned char)(count >> 8));
    wrport(*(unsigned short *)((unsigned char *)g_85258 + 4u * mask), (unsigned char)high);
    wrport(0x0a, (unsigned char)mask);
}
__asm__(".align 4");
