/* EXTRA_FLAGS: -O3 -Wall -fomit-frame-pointer -malign-functions=0 */
/* The callback is an external guest routine with link address 0x1add0. */
extern "C" {

extern void g_1add0(void *p, void *arg);

struct g_state {
    char before[0x1bc];
    int  mark;
};

void t_2c1b4(void *p, void *arg)
{
    ((struct g_state *)p)->mark = 0x1aecc;
    g_1add0(p, arg);
}

}
