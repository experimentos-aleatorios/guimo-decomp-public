extern "C" {

void g_1add0(void *, void *);

void t_3f55c(void *p, void *a)
{
    *(unsigned int *)((char *)p + 0x1bc) = 0x1aecc;
    g_1add0(p, a);
}

}
