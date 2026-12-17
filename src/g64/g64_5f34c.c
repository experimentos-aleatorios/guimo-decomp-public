/* EXTRA_FLAGS: -malign-functions=2 */
#include <pc.h>
#include <dpmi.h>

extern unsigned char g_86c1c;
extern unsigned char g_86c20;
extern unsigned char g_86c24;
extern unsigned short g_86c28;
extern int g_86c2c;
extern __dpmi_paddr g_86c34;
extern _go32_dpmi_seginfo g_86c44;
extern unsigned short g_8528c;
extern int g_8529c;
extern void *g_85350;

extern void g_647a4(void);
extern void g_5de70(int);
extern void g_5de90(void);
extern int g_6a380(int, __dpmi_paddr *);
extern int g_680b0(_go32_dpmi_seginfo *);
extern int g_6a4d8(int);
extern void g_6a640(void *);

void t_5f34c(void)
{
    g_647a4();
    if (g_8529c <= 0x202) {
        if (g_8529c == 0x200)
            g_5de70(0xda);
        g_5de70(0xd0);
    }
    g_5de90();
    g_5de70(0xd3);
    g_6a380(g_86c2c, &g_86c34);
    outportb(0x21, g_86c20);
    outportb(0xa1, g_86c24);
    if (g_8529c >= 0x300 && g_8529c < 0x400) {
        outportb(g_8528c - 2, 0x0e);
        outportb(g_8528c - 1, g_86c1c);
    }
    g_680b0(&g_86c44);
    g_6a4d8(g_86c28);
    g_6a640(g_85350);
}

void t_5f41c(void)
{
}

__asm__(".align 4");

void t_5f42c(void)
{
}

void t_5f430(void)
{
    int x = inportb(0x61);
    x &= 0xfd;
    x |= 0x01;
    outportb(0x61, x);
}

void t_5f440(unsigned short ticks)
{
    unsigned short count;
    unsigned char hi;
    int timeout;

    outportb(0x43, 0xb0);
    outportb(0x42, 0xff);
    outportb(0x42, 0xff);
    timeout = ticks * 10000;
    do {
        outportb(0x43, 0x80);
        count = inportb(0x42);
        hi = inportb(0x42);
        count |= (unsigned short)hi << 8;
        count = ~count;
        if (count >= ticks)
            break;
    } while (--timeout != -1);
}
