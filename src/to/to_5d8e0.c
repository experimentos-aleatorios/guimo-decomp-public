/* reconstruction of 0x5d8e0 */
struct g_5d8e0_state {
    int a;
    int b;
    int c;
    void *d;
};

extern int g_5ecbc(void *);

int t_5d8e0(struct g_5d8e0_state *p)
{
    if (p->b == 0) {
        if (g_5ecbc(p->d)) {
            p->c = 0;
            return 0;
        }
        p->c = 1;
    }
    return 1;
}
