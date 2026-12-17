/* Reconstruction of row 0x23048.
 * The incoming first argument is a structure pointer whose 0x1bc field is
 * assigned a fixed tag; both arguments are then forwarded to a helper.
 */
struct g_item {
    char before[0x1bc];
    int tag;
};

extern void g_1d5c4(void *item, void *value);

void t_23048(struct g_item *item, void *value)
{
    item->tag = 0x29090;
    g_1d5c4(item, value);
}

__asm__(".align 4");
