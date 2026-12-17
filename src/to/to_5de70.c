/* 0x5de70 -- poll the status port until the ready bit clears, then write
 * one byte to the same port.  g_85290 is the 16-bit port number; inportb
 * and outportb are the DJGPP inline hardware helpers. */
#include <pc.h>

extern unsigned short g_85290;

void t_5de70(int v)
{
    while (inportb(g_85290) & 0x80)
        ;
    outportb(g_85290, v);
}

__asm__(".align 4");
