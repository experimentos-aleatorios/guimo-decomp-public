/* EXTRA_FLAGS: -fno-omit-frame-pointer */
/* Reconstruction of the 0x3a70 row: a block move of 192 dwords. */
#include <string.h>

void t_3a70(void *arg)
{
    char *base = (char *)arg;
    memcpy(base + 0x30c, base + 0xc, 0x300);
}

__asm__(".align 4");
