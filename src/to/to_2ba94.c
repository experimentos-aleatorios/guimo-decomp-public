/* Row 0x2ba94: set a field in the first argument, then forward both
   arguments to the helper at 0x1add0. */
struct g_2ba94_obj {
    char before[0x1bc];
    int  mark;
};

extern void g_1add0(void *, void *);

void t_2ba94(struct g_2ba94_obj *p, void *arg)
{
    p->mark = 0x1aecc;
    g_1add0(p, arg);
}
