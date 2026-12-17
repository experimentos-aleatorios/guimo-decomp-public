/* Reconstruction of the 0x650e4 row.
 *
 * The routine reads two bytes via the callback at 0x1810 (both e8 call
 * windows are masked by the verifier) and combines them into a 16-bit
 * little-endian value, shifted left by one:
 *     result = ((byte0 << 8) | byte1) * 2   (truncated to 16 bits)
 *
 * In %ebx we keep the argument `p` (used for both calls); %esi holds the
 * first byte shifted left by 8, and %eax holds the second byte.
 */
extern unsigned char g_1810(void *p);

unsigned short t_650e4(void *p)
{
    unsigned int hi = g_1810(p);
    unsigned int lo = g_1810(p);
    return (unsigned short)(((hi << 8) | lo) * 2);
}

__asm__(".align 4");
