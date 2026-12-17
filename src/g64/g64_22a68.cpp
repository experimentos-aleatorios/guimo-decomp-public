/* Row 0x22a68..0x22b08 (160 B, carrier TU src/g64/g64.c). */

struct Obj {
    char pad00[0x20];
    int f20;
    int f24;
    char pad28[0x30 - 0x28];
    int f30;
    unsigned short f34;
    unsigned short f36;
    unsigned short f38;
    unsigned short f3a;
    unsigned short f3c;
    unsigned char f3e;
    char pad3f[0x48 - 0x3f];
    int f48;
    char pad4c[0x6c - 0x4c];
    int f6c;
    char pad70[0x78 - 0x70];
    int f78;
    char pad7c[0x9c - 0x7c];
    int f9c;
    int fa0;
    int fa4;
    char pada8[0x15c - 0xa8];
    int f15c;
    char pad160[0x1b8 - 0x160];
    int f1b8;
    char pad1bc[0x1c4 - 0x1bc];
    int f1c4;
    int f1c8;
    char pad1cc[0x2a8 - 0x1cc];
    int f2a8;
};

extern "C" void t_22a68(Obj *self)
{
    self->f24 = 0x20;
    self->f20 = 3;
    self->f15c = 0x12;
    self->f1c4 = 5;
    self->f1c8 = 3;
    self->f30 = 0x32;
    self->f34 = 0xc8;
    self->f36 = 0x6400;
    self->f38 = 3;
    self->f3a = 0xc0;
    self->f3c = 0x280;
    self->f3e = 0x10;
    self->f6c = 0;
    self->f78 = 1;
    self->f9c = 3;
    self->fa0 = 1;
    self->fa4 = 1;
    self->f2a8 = self->f48;
    self->f1b8 = 0;
}

__asm__(".align 4");
