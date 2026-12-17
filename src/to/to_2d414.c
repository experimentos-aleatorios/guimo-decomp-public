/* Reconstruction for row 0x2d414. */
struct g_2d414_obj {
    char before[0x1bc];
    int  mode;
};

extern void g_1add0(void *obj, void *arg);

void t_2d414(void *obj, void *arg)
{
    struct g_2d414_obj *o = (struct g_2d414_obj *)obj;
    o->mode = 0x1aecc;
    g_1add0(obj, arg);
}
