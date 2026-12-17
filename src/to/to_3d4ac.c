/* Reconstructed leaf call: store a constant into a late struct field,
   then forward both arguments to the shared helper. */
struct g_target {
    char padding[0x1bc];
    int code;
};

extern void g_1add0(void *first, void *second);

void t_3d4ac(struct g_target *target, void *context)
{
    target->code = 0x1aecc;
    g_1add0(target, context);
}

__asm__(".align 4");
