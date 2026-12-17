/* EXTRA_FLAGS: -O3 -fomit-frame-pointer -malign-functions=0 -malign-jumps=2 */

extern int  g_9564(void *arg);
extern void g_95b4(void *arg);

struct node {
    int state;
};

void t_9534(struct node *p)
{
    int result = g_9564(p);
    p->state = result;
    if (result == 1)
        g_95b4(p);
}
