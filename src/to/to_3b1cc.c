/* Reconstruction of row 0x3b1cc:
 *   edx = arg0, eax = arg1
 *   *(uint32_t *)(edx + 0x1bc) = 0x1aecc;
 *   g_1add0(edx, eax);   (arguments pushed right-to-left: eax, then edx)
 */
extern void g_1add0(void *p, void *v);

struct g_3b1cc_state {
    char before[0x1bc];
    unsigned int mode;
};

void t_3b1cc(void *p, void *v)
{
    struct g_3b1cc_state *state = (struct g_3b1cc_state *)p;
    state->mode = 0x1aecc;
    g_1add0(p, v);
}
