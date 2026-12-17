/* Reconstruction of row 0x163e0: advance a clamped position field. */

struct g_state {
    char reserved0[0x30];
    int limit;          /* offset 0x30 */
    char reserved1[0x14];
    int pos;            /* offset 0x48 */
};

int t_163e0(struct g_state *p, int delta)
{
    int pos = p->pos;

    if (pos < 0)
        return 0;
    if (p->limit == pos)
        return 0;

    pos += delta;
    p->pos = pos;
    if (pos > p->limit)
        p->pos = p->limit;
    return 1;
}

__asm__(".align 4");
