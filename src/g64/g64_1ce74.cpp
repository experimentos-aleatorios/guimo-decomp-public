extern "C" {
extern int g_14aa0(void *);
}

struct Sprite {
    char pad0[0x3fc];
    unsigned char w;
    unsigned char h;
};

struct Actor {
    char pad0[0x40];
    unsigned int x;
    unsigned int y;
    char pad48[0x18];
    Sprite *spr;
    char pad64[0x40];
    int fa4;
    char pada8[0x4];
    Actor *fac;
    Actor *fb0;
    char padb4[0x10c];
    int f1c0;
    char pad1c4[0x28];
    Actor *f1ec;
    char pad1f0[0xc];
    Actor *f1fc;
    int f200;
    int f204;
    char pad208[0x14];
    int f21c;
    int f220;
    char pad224[0x30];
    int f254;
};

extern "C" void t_1ce74(Actor *self)
{
    int r = g_14aa0(self);

    if (r == 0x45) {
        self->f254 = 1;
        self->f1c0 = 1;
    } else {
        self->f254 = 0;
    }

    if ((r == 1 || r == 4 || r == 5) && self->fa4 != 6) {
        self->f1ec = self->fac;
        self->f200 = 1;

        unsigned int cx = self->x + ((unsigned int)self->spr->w << 6);
        unsigned int tx = self->f1ec->x;
        unsigned int dx = (cx > tx) ? (cx - tx) : (tx - cx);

        if (dx > ((unsigned int)self->spr->w * 3) << 7)
            self->f220 = 1;
        else
            self->f220 = 0;
    } else if (r != 0x45) {
        self->f200 = 0;
    }

    if (r == 2 || r == 5) {
        self->f1fc = self->fb0;
        self->f204 = 1;

        unsigned int cx = self->x + ((unsigned int)self->spr->w << 6);
        unsigned int tx = self->f1fc->x;
        unsigned int dx = (cx > tx) ? (cx - tx) : (tx - cx);

        unsigned int dy = ((unsigned int)self->spr->h << 7) - (self->f1fc->y - self->y);
        dx -= dy * 2;
        if (dx > ((unsigned int)self->spr->w << 7))
            self->f21c = 1;
        else
            self->f21c = 0;
    } else if (r != 0x45) {
        self->f204 = 0;
    }
}

__asm__(".align 4");
