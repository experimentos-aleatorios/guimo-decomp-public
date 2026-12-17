/* EXTRA_FLAGS: -fno-omit-frame-pointer */

/* 0x37d0: two-argument setter; stores the second argument into slot 1
 * of the structure pointed to by the first argument. */
struct g_37d0_pair {
    int first;
    int second;
};

void t_37d0(struct g_37d0_pair *p, int value)
{
    p->second = value;
}
