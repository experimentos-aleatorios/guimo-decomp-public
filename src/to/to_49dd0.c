/* Reconstruction of row 0x49dd0: copy one field of a large struct.
   The trailing .align pad reproduces the measured 16-byte tail. */
struct g_state {
    char pad[0x1f58c];
    int from;
    int to;
};

void t_49dd0(struct g_state *s)
{
    s->to = s->from;
}

__asm__(".align 4");
