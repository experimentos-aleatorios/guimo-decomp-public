/* Reconstruction of 0x34c48: store a constant into a client struct field,
 * then forward (client, argument) to a callback. */
extern void g_1add0(void *client, void *arg);

void t_34c48(void *client, void *arg)
{
    *(unsigned int *)((char *)client + 0x1bc) = 0x1aeccU;
    g_1add0(client, arg);
}
