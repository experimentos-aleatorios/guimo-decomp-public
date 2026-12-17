/* EXTRA_FLAGS: -malign-functions=0 */
extern "C" {

struct S_2b474 {
    char pad[0x1bc];
    int field;
};

extern void g_1add0(void *p, int v);

void t_2b474(S_2b474 *p, int v)
{
    p->field = 0x1aecc;
    g_1add0(p, v);
}

}
