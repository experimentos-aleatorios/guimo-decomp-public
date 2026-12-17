#include <pc.h>

extern "C" {

extern unsigned short g_8528c;
extern unsigned short g_8528e;
extern unsigned short g_85290;
extern unsigned short g_85292;
extern int g_8529c;

extern void g_65508(int);

int t_5de90(void)
{
    int i, status;

    outportb(g_8528c, 1);
    g_65508(1);
    outportb(g_8528c, 0);

    status = 0;
    for (i = 0; i < 1000; i++) {
        if (inportb(g_85292) & 0x80) {
            status = 1;
            break;
        }
    }

    if (status) {
        for (i = 0; i < 1000; i++) {
            if (inportb(g_8528e) == 0xaa) {
                status = 2;
                break;
            }
        }
    }

    if (status != 2)
        return 0;

    while (inportb(g_85290) & 0x80)
        ;
    outportb(g_85290, 0xe1);

    while (!(inportb(g_85292) & 0x80))
        ;
    g_8529c = inportb(g_8528e) << 8;

    while (!(inportb(g_85292) & 0x80))
        ;
    g_8529c |= inportb(g_8528e);

    return 1;
}

}

__asm__(".align 4");
