/* Reconstruction of row 0x9920: clear a 16-int array at offset 0x11c. */
void t_9920(int *p)
{
    int i;
    for (i = 15; i >= 0; --i) {
        p[71 + i] = 0;
    }
}

/* Section-alignment padding after the entry (target tail: 90 8d 74 26 00). */
__asm__(".align 4");
