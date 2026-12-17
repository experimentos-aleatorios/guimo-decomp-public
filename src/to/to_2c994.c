/* EXTRA_FLAGS: -malign-functions=0 */
/* row 0x2c994: copy slot 0xa4 to 0x64, call the updater, then test mode 3. */
extern void g_16410(void *);

struct g_state {
    char pad0[0x64];
    int out_a4;
    char pad1[0xa4 - 0x68];
    int in_a4;
    char pad2[0xb4 - 0xa8];
    int mode;
};

int t_2c994(struct g_state *p)
{
    p->out_a4 = p->in_a4;
    g_16410(p);
    if (p->mode == 3)
        return 0;
    return 1;
}

__asm__(".align 4");
