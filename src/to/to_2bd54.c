/* Reconstruction of 0x2bd54: store 0x1aecc at +0x1bc of arg1,
   then call g_1add0(arg1, arg2). */
struct g26_obj {
    char pad[0x1bc];
    int status;
};

extern void g_1add0(void *a, void *b);

void t_2bd54(struct g26_obj *p, void *arg)
{
    p->status = 0x1aecc;
    g_1add0(p, arg);
}
