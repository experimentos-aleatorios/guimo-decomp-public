/* Reconstruction of row 0x24f38: set a field at offset 0x1bc, then dispatch. */

struct s_24f38 {
    char before[0x1bc];
    int  marker;
};

extern void g_1d5c4(void *ctx, void *value);

void t_24f38(void *ctx, void *value)
{
    ((struct s_24f38 *)ctx)->marker = 0x29090;
    g_1d5c4(ctx, value);
}

__asm__(".align 4");
