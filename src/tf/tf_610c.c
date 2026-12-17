/* EXTRA_FLAGS: -fno-omit-frame-pointer */
struct g_state;

extern void g_6679c(void *arg);

struct g_state {
    char pad[0x7d74];
    int mode;
    void *pending;
};

void t_610c(struct g_state *p)
{
    if (p->mode == 1 && p->pending != 0) {
        g_6679c(p->pending);
        p->pending = 0;
    }
}

/* The carrier object ends with the toolchain's inter-function alignment
 * fill: after the ret at +0x3c gas 2.7 emits `eb 0d` + 11 NOPs. */
__asm__(".align 4");
