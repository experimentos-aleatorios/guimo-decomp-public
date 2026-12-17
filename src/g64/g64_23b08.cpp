extern "C" {
extern int g_14aa0(void *);
extern int g_23c78(void *, int);
}

struct Frame {
    char pad[0x3fc];
    unsigned char f3fc;
    unsigned char f3fd;
};

struct T {
    char pad0[0x20];
    int f20;
    char pad24[0x40 - 0x24];
    unsigned int f40;
    unsigned int f44;
    char pad48[0x60 - 0x48];
    Frame *f60;
    char pad64[0xa4 - 0x64];
    int fa4;
    char pada8[0xac - 0xa8];
    T *fac;
    T *fb0;
    char padb4[0x1ec - 0xb4];
    T *f1ec;
    char pad1f0[0x1fc - 0x1f0];
    T *f1fc;
    char pad200[0x21c - 0x200];
    int f21c;
    int f220;
    char pad224[0x2c0 - 0x224];
    int f2c0;
};

extern "C" void t_23b08(T *self)
{
    int r = g_14aa0(self);
    if (r == 0x45)
        return;

    if (r == 1 || r == 4 || r == 5) {
        self->f1ec = self->fac;
        if (g_23c78(self, self->f1ec->f20)) {
            self->f2c0 = self->f1ec->fa4;
            unsigned int x1 = self->f40 + ((unsigned int)self->f60->f3fc << 6);
            unsigned int x2 = self->f1ec->f40;
            unsigned int d = (x1 > x2) ? (x1 - x2) : (x2 - x1);
            if (d > ((unsigned int)self->f60->f3fc * 3) << 7)
                self->f220 = 1;
            else
                self->f220 = 0;
        }
    } else {
        self->f220 = 2;
    }

    if (r == 2 || r == 5) {
        self->f1fc = self->fb0;
        unsigned int x1 = self->f40 + ((unsigned int)self->f60->f3fc << 6);
        unsigned int x2 = self->f1fc->f40;
        unsigned int d = (x1 > x2) ? (x1 - x2) : (x2 - x1);
        d -= (((unsigned int)self->f60->f3fd << 7) - (self->f1fc->f44 - self->f44)) * 2;
        if (d > ((unsigned int)self->f60->f3fc << 7))
            self->f21c = 1;
        else
            self->f21c = 0;
    } else {
        self->f21c = 2;
    }
}

__asm__(".align 4");
