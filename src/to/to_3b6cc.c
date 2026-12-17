/* Reconstruction of row 0x3b6cc.
 *
 * void t_3b6cc(void *p, void *q):
 *   p->field_at_0x1bc = 0x1aecc
 *   callee(p, q)
 */
extern void g_1add0(void *p, void *q);

void t_3b6cc(void *p, void *q)
{
    *(unsigned int *)((char *)p + 0x1bc) = 0x1aeccU;
    g_1add0(p, q);
}
