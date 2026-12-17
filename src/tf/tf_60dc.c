/* EXTRA_FLAGS: -fno-omit-frame-pointer */
/* Reconstruction of row 0x60dc: destroy the pending object held in slot 0x3eb4. */

typedef struct {
    char before[0x3eb4];
    void *pending;
} g_60dc_state;

extern void g_6679c(void *arg);

void t_60dc(g_60dc_state *self)
{
    void *pending = self->pending;
    if (pending != 0) {
        g_6679c(pending);
        self->pending = 0;
    }
}

__asm__(".align 4");
