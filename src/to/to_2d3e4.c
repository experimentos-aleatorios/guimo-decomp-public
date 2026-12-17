/* Reconstruction of row 0x2d3e4: copy field +0xa4 to +0x64, then
 * return 0 when field +0x70 equals 1, otherwise return 1. */
typedef struct {
    char pad_before[0x64];
    int copied;
    char pad_mid[0x8];
    int condition;
    char pad_after[0x30];
    int source;
} RowState;

int t_2d3e4(RowState *s)
{
    s->copied = s->source;
    if (s->condition == 1)
        return 0;
    return 1;
}

/* One trailing layout pad: the function's alignment tail in this COFF TU. */
__asm__(".align 4");
