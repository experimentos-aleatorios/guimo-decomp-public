/* Reconstruction of row 0x3dcac (28 B): set a status field, then dispatch. */

extern void g_1add0(void *p, int code);

void t_3dcac(void *p, int code)
{
    *(int *)((char *)p + 0x1bc) = 0x1aecc;
    g_1add0(p, code);
}
