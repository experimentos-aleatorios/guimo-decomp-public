/* EXTRA_FLAGS: -fno-omit-frame-pointer -malign-functions=0 -malign-jumps=2 */
/* CALLRELS: 0xb:0x6679c */
struct g_5f1c_obj {
    void *first;
    void *second;
    void *held;
};

extern void g_6679c(void *);

void t_5f1c(struct g_5f1c_obj *obj)
{
    void *held = obj->held;
    if (held != 0) {
        g_6679c(held);
        obj->held = 0;
    }
}

__asm__(".align 4");
