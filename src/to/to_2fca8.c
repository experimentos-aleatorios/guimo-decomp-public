/* Reconstruction of the 0x2fca8 row.
 *
 * The incoming pointer is a container with a child pointer at +0xac.
 * If the child's state word at +0x20 is 2, its counter at +0xd4 is reset.
 */
struct child {
    char before_state[0x20];
    int state;
    char between[0xd4 - 0x24];
    int counter;
};

struct owner {
    char before_child[0xac];
    struct child *child;
};

void t_2fca8(struct owner *p)
{
    struct child *c = p->child;

    if (c->state == 2)
        c->counter = 0;
}

__asm__(".align 4");
