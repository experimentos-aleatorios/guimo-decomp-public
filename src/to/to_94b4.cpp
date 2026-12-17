extern "C" void g_67858(int mode, void *buffer, void *record);

struct record {
    char data[36];        /* +0x00 .. +0x23 */
    char buffer[20];      /* +0x24 .. +0x37 */
    unsigned int b;       /* +0x38 .. +0x3b */
    unsigned int a;       /* +0x3c .. +0x3f */
    unsigned int flags;   /* +0x40 .. +0x43 */
    char tail[4];         /* +0x44 .. +0x47 */
};

extern "C" void t_94b4(int unused, unsigned short a, unsigned short b)
{
    struct record r;

    r.flags = 15;
    r.a = a & 0xffffu;
    r.b = b & 0xffffu;
    g_67858(0x33, r.buffer, &r);
}
