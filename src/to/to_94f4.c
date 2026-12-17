/* Reconstruction for row 0x94f4. */
extern void g_680f0(int, int);
extern void g_680b0(int);
extern void g_6679c(void *);

void t_94f4(void *p, int flag)
{
    g_680f0(9, 0x85238);
    g_680b0(0x85248);
    if (flag & 1)
        g_6679c(p);
}

/* Layout pad: target has two 6-byte multi-byte nops after the function. */
__asm__(".align 4");
