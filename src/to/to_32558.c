/* Reconstruction of the 0x32558 row: a cdecl wrapper that stores a
   constant in a struct field and forwards both arguments to a callback. */

struct s_32558 {
    char pad[0x1bc];
    int code;
};

extern void g_1add0(void *p, int arg);

void t_32558(struct s_32558 *p, int arg)
{
    p->code = 0x1aecc;
    g_1add0(p, arg);
}
