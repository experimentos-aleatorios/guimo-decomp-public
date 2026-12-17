extern "C" {
extern int g_8512c;
extern int g_7512c[];
void g_16410(void *);
}

#define RAND_12C() ((g_8512c <= 0x3fff) ? g_7512c[g_8512c++] : (g_8512c = 0, g_7512c[0]))

struct Obj {
    char pad00[0x40];
    int f40;
    int f44;
    char pad48[0x1c];
    int f64;
    char pad68[0x34];
    int f9c;
    int fa0;
    int fa4;
    char pada8[0xc];
    int fb4;
    char padb8[0x108];
    int f1c0;
};

extern "C" int t_2c0c4(Obj *self)
{
    self->f64 = self->fa4;
    self->f44 += self->f1c0;
    if (self->f9c == 3)
        self->f40 -= RAND_12C() % 32;
    else
        self->f40 += RAND_12C() % 32;
    g_16410(self);
    if (self->fb4 == 3)
        return 0;
    return 1;
}

__asm__(".align 4");
