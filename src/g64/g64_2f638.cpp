extern "C" {
extern int g_9940(void *);
extern void g_2f818(void *);
extern void g_169f0(void *, void (*)(void *));
extern int g_98c0(void *, int);
extern void g_5dad0(void *);
extern void g_5d9e0(void *, int);
extern void g_5dab0(void *);
extern void g_165f0(void *, int);
extern void g_9e60(void *);
}

struct SoundCfg {
    int f0;
    int rate;
    int vol;
};

struct SoundDev {
    char pad0[0x18];
    int f18;
};

struct World {
    char pad0[0x1f5e8];
    SoundCfg *cfg;
};

struct T {
    char pad0[0x10];
    SoundDev *f10;
    World *f14;
    char pad18[0x44];
    int *f5c;
    char pad60[0x44];
    int fa4;
    char pada8[0x118];
    int f1c0;
};

extern "C" int t_2f638(T *self)
{
    if (!g_9940(self))
        return 0;

    g_169f0(self, g_2f818);

    if (g_98c0(self, 0) == 1 ||
        g_98c0(self, 1) == 1 ||
        g_98c0(self, 2) == 1 ||
        g_98c0(self, 3) == 1) {
        switch (self->f14->cfg->vol) {
        case 100:
            self->f14->cfg->vol = 40;
            break;
        case 40:
            self->f14->cfg->vol = 15;
            break;
        case 15:
            self->f14->cfg->vol = 0;
            break;
        case 0:
            self->f14->cfg->vol = 100;
            break;
        }
    }

    if (self->f14->cfg->vol != self->f1c0) {
        if (self->f1c0 == 0)
            g_5dad0(self->f10);
        g_5d9e0(self->f10, self->f14->cfg->vol);
        if (self->f14->cfg->vol == 0)
            g_5dab0(self->f10);
        self->f1c0 = self->f14->cfg->vol;
        g_165f0(self, self->f5c[0]);
    }

    switch (self->f1c0) {
    case 100:
        self->fa4 = 1;
        break;
    case 40:
        self->fa4 = 2;
        break;
    case 15:
        self->fa4 = 3;
        break;
    case 0:
        self->fa4 = 5;
        break;
    }

    g_9e60(self);
    return 1;
}
