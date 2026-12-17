extern "C" {
    void g_1add0(void *, int);
}

void l_2b384(void *self, int a1)
{
    *(void **)((char *)self + 0x1bc) = (void *)0x1aecc;
    g_1add0(self, a1);
}
