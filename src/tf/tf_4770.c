/* Row 0x4770: reset the 256-colour VGA DAC palette to black.
   The write-index port is programmed first, then three zero bytes are sent
   to the data port for each entry. */
#include <dos.h>

/* EXTRA_FLAGS: -fno-omit-frame-pointer -malign-functions=4 */

extern void t_4770(void);

void t_4770(void)
{
    int i;

    outportb(0x3c8, 0);   /* start at palette entry zero */
    i = 0;
    while (1) {
        if (i > 0xff)
            goto done;
        outportb(0x3c9, 0);
        outportb(0x3c9, 0);
        outportb(0x3c9, 0);
        ++i;
    }
done:
    return;
}

__asm__(".align 4,0x90");
__asm__(".align 4,0x90");
