extern "C" {
extern int g_9940(void *);
extern void g_2f538(void *);
extern void g_169f0(void *, void (*)(void *));
extern int g_98c0(void *, int);
extern void g_5dab0(void *);
extern void g_5d920(void *);
extern void g_5d940(void *, int);
extern void g_5d8e0(void *);
extern void g_46970(void *);
extern void g_5dad0(void *);
extern void g_5d9e0(void *, int);
extern void g_165f0(void *, int);
extern void g_9e60(void *);
}

struct SoundCfg {
    int f0;
    int rate;
    int f8;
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

extern "C" int t_2f348(T *self)
{
    if (!g_9940(self))
        return 0;

    g_169f0(self, g_2f538);

    if (g_98c0(self, 0) == 1 ||
        g_98c0(self, 1) == 1 ||
        g_98c0(self, 2) == 1 ||
        g_98c0(self, 3) == 1) {
        switch (self->f14->cfg->rate) {
        case 44100:
            self->f14->cfg->rate = 22050;
            break;
        case 22050:
            self->f14->cfg->rate = 11025;
            break;
        case 11025:
            self->f14->cfg->rate = 44100;
            break;
        }
    }

    if (self->f1c0 != self->f14->cfg->rate) {
        self->f1c0 = self->f14->cfg->rate;
        if (self->f14->cfg->f8 != 0)
            g_5dab0(self->f10);
        g_5d920(self->f10);
        g_5d940(self->f10, self->f1c0);
        g_5d8e0(self->f10);
        if (self->f10->f18 == 0)
            g_46970(self->f14);
        if (self->f14->cfg->f8 != 0)
            g_5dad0(self->f10);
        g_5d9e0(self->f10, self->f14->cfg->f8);
        g_165f0(self, self->f5c[0]);
    }

    switch (self->f1c0) {
    case 44100:
        self->fa4 = 1;
        break;
    case 22050:
        self->fa4 = 2;
        break;
    case 11025:
        self->fa4 = 3;
        break;
    }

    g_9e60(self);
    return 1;
}
