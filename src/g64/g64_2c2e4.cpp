/* Row 0x2c2e4..0x2c3e4 (256 B, carrier TU src/g64/g64.c). */
extern "C" {
extern int g_8512c;
extern int g_7512c[];
}

#define RAND_12C() ((g_8512c <= 0x3fff) ? g_7512c[g_8512c++] : (g_8512c = 0, g_7512c[0]))

struct Obj {
    char pad00[0x20];
    int f20;
    int f24;
    char pad28[0x8];
    int f30;
    char pad34[0x2];
    unsigned short f36;
    unsigned short f38;
    unsigned short f3a;
    unsigned short f3c;
    unsigned char f3e;
    char pad3f[0x61];
    int fa0;
    int fa4;
    char pada8[0x44];
    int fec;
    char padf0[0x78];
    int f168;
    char pad16c[0x54];
    int f1c0;
};

extern "C" void t_2c2e4(Obj *self)
{
    self->f24 = 0x43;
    self->f20 = 9;
    self->f30 = -1;
    self->f36 = 0x3200;
    self->f38 = 1;
    self->f3a = (RAND_12C() % 128) + 64;
    self->f3c = (RAND_12C() % 128) + 128;
    self->f3e = 16;
    self->fec = 0;
    self->fa0 = 1;
    self->fa4 = 6;
    self->f168 = 1;
    self->f1c0 = -1;
}

__asm__(".align 4");
