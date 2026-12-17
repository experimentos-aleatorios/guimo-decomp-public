/* Reconstruction of 0x39f7c: store a constant into a state field, then
   forward the state pointer together with the second argument. */

struct g_39f7c_state {
    unsigned char reserved[0x1bc];
    unsigned int code;
};

extern void g_1add0(void *state, void *arg);

void t_39f7c(void *state, void *arg)
{
    ((struct g_39f7c_state *)state)->code = 0x1aecc;
    g_1add0(state, arg);
}
