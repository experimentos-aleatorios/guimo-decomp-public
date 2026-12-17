/* t_313b8: set a field on the first argument, then forward both arguments. */

struct item {
    char before[0x1bc];
    int status;
};

extern void g_1add0(void *first, void *second);

void t_313b8(struct item *p, void *value)
{
    p->status = 0x1aecc;
    g_1add0(p, value);
}

__asm__(".align 4");
