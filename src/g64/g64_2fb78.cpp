extern "C" {
extern int g_9940(void *);
extern void g_2fca8(void *);
extern void g_169f0(void *, void (*)(void *));
extern int g_98c0(void *, int);
extern void g_165f0(void *, int);
extern void g_9e60(void *);
}

struct SoundCfg {
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
};

struct World {
    char pad0[0x1f5e8];
    SoundCfg *cfg;
};

struct T {
    char pad0[0x14];
    World *f14;
    char pad18[0x44];
    int *f5c;
    char pad60[0x44];
    int fa4;
    char pada8[0x118];
    int f1c0;
};

extern "C" int t_2fb78(T *self)
{
    if (!g_9940(self))
        return 0;

    g_169f0(self, g_2fca8);

    if (g_98c0(self, 0) == 1 ||
        g_98c0(self, 1) == 1 ||
        g_98c0(self, 2) == 1 ||
        g_98c0(self, 3) == 1) {
        switch (self->f14->cfg->f10) {
        case 0:
            self->f14->cfg->f10 = 1;
            break;
        case 1:
            self->f14->cfg->f10 = 0;
            break;
        }
    }

    if (self->f1c0 != self->f14->cfg->f10) {
        g_165f0(self, self->f5c[0]);
        self->f1c0 = self->f14->cfg->f10;
    }

    switch (self->f1c0) {
    case 0:
        self->fa4 = 1;
        break;
    case 1:
        self->fa4 = 2;
        break;
    }

    g_9e60(self);
    return 1;
}
