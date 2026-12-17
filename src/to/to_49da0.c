/* EXTRA_FLAGS: -malign-jumps=0 */
/* Linked-list walk rooted at p->head (offset 0x1f57c). */
struct g_49da0_node {
    char before[0x14];
    void *value;
    struct g_49da0_node *next;
};

struct g_49da0_root {
    char before[0x1f57c];
    struct g_49da0_node *head;
};

extern void g_49ac0(void *root, void *value);

void t_49da0(struct g_49da0_root *p)
{
    struct g_49da0_node *n = p->head;
    while (n != 0) {
        g_49ac0(p, n->value);
        n = n->next;
    }
}

__asm__(".align 4");
