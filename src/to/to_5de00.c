/* Reconstruction of 0x5de00: release every non-null entry of a 512-slot table. */

typedef struct g_table {
    int reserved[7];              /* 0x00 .. 0x18 */
    void *entry[512];             /* starts at 0x1c */
} g_table;

extern void g_609a0(void *);      /* release callback at 0x609a0 */

void t_5de00(g_table *table)
{
    int i = 0;

    for (;;) {
        void *item;
        if (i > 0x1ff)
            break;
        item = table->entry[i];
        if (item != 0) {
            g_609a0(item);
            table->entry[i] = 0;
        }
        ++i;
    }
}

__asm__(".align 5");
