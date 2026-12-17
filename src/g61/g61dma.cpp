/* extern "C" */
/* t_5e254 -- 8-bit DMA channel programming (the 0x48-mode twin of 0x5e1c4),
 * followed by its validation routine (0x5e2e4) and two tail stubs.
 *
 * t_5e254 programs the 8237 for an 8-bit transfer: mask the channel
 * (port 0x0a, channel bits | 4), clear the flip-flop (port 0x0c), write the
 * mode byte (port 0x0b, channel bits | 0x48 = single mode, address increment,
 * write), then the address (port = base*2, low/high byte), the transfer count
 * (port+1, low/high byte), the page register read out of the table at
 * 0x85258 (4-byte stride) and finally unmasks the channel.
 */
#include <pc.h>

extern "C" {

extern unsigned char g_86c10;    /* 0x86c10  last DMA mode byte written   */
extern int g_85298;              /* 0x85298  the DMA base                 */
extern unsigned char g_85258[];  /* 0x85258  page table, 4-byte stride    */

extern int g_67c3c(void *p, unsigned int n);
extern int g_67c94(void *p, unsigned int n);

void t_5e254(unsigned v, unsigned len)
{
	unsigned addr;
	unsigned vlow;
	unsigned vhigh;
	unsigned base;

	g_86c10 = 0x48;
	vhigh = v >> 16;
	vlow = v & 0xffff;
	base = g_85298;
	outportb(0x0a, (base & 0xff) | 4);
	outportb(0x0c, 0);
	outportb(0x0b, (base & 0xff) | 0x48);
	addr = base << 1;                 /* 8237 address port = base << 1 */
	outportb(addr, vlow);
	outportb(addr, vlow >> 8);
	outportb(addr + 1, len);
	outportb(addr + 1, len >> 8);
	outportb(*(unsigned short *)(g_85258 + base * 4), vhigh);
	outportb(0x0a, base & 0xff);
}

/* 0x5e2e4 -- register/verify the tables used above.
 * Calls g_67c94(&stub_5e364, stub_5e354 - stub_5e364) then clears (size 0x20)
 * and re-clears (size 0x04) the page table at 0x85258, and clears the mode
 * byte at 0x86c10 (size 0x01).  Returns 1 when all clears succeeded.
 */
void stub_5e354(void);
void stub_5e364(void);

int t_5e2e4(void)
{
	if (g_67c94((void *)stub_5e364,
	            (unsigned int)((char *)stub_5e354 - (char *)stub_5e364)))
		goto zero;
	if (g_67c3c(g_85258, 0x20))
		goto zero;
	if (g_67c3c(g_85258, 0x04))
		goto zero;
	return g_67c3c(&g_86c10, 0x01) == 0;
zero:
	return 0;
}

void stub_5e354(void)
{
}

void stub_5e364(void)
{
}
}
