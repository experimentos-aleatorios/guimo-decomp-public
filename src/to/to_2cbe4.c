/* reconstruction of the 32-byte slice at 0x2cbe4 */

struct g_item {
    char before[0x1bc];
    int  state;
};

extern void g_1add0(void *item, void *arg);

void t_2cbe4(struct g_item *item, void *arg)
{
    item->state = 0x1aecc;
    g_1add0(item, arg);
}
