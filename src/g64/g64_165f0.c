/* MATCHED -- row 0x165f0 (g64_165f0, 400 B, carrier src/g64/g64.c).
 *
 * Positional stereo sound playback `t_165f0(p, snd)`:
 *   Computes pixel displacement (dx, dy) from actor (p->f40, p->f44) centered
 *   against half-screen offset (0x5000, 0x3000) relative to viewport camera
 *   (p->vp->f660, p->vp->f664), computes Euclidean distance via `g_68104`
 *   (sqrt), culls sounds beyond 450 px, derives distance-attenuated volume
 *   `100 - (dist * 100) / 450` and clamped horizontal pan `|dx * 100 / 160|`
 *   (0..100), applies stereo channel orientation from `p->world->cfg->stereo_mode`
 *   (0 = normal, 1 = reversed), and plays 0-based sound `snd - 1` via `g_5dc70`.
 *
 * Compiled with the pinned G64 C chain (plain C / cc1 2.7.2.1, default flags,
 * no EXTRA_FLAGS). Trailing `__asm__(".align 4")` reproduces the 15-byte
 * inter-function alignment pad (`0x16771..0x16780`).
 */

extern double g_68104(double);
extern void g_5dc70(void *, int, int, int);

struct VP {
    unsigned char pad0[0x660];
    unsigned int f660;
    unsigned int f664;
};

struct Cfg {
    unsigned char pad0[0x10];
    int stereo_mode;
};

struct World {
    unsigned char pad0[0x1f5e8];
    struct Cfg *cfg;
};

struct Actor {
    unsigned char pad0[0x8];
    struct VP *vp;
    unsigned char pad_c[0x4];
    void *snd_drv;
    struct World *world;
    unsigned char pad18[0x40 - 0x18];
    unsigned int f40;
    unsigned int f44;
};

void t_165f0(struct Actor *p, int snd)
{
    int dx, dy, dist, vol, pan;
    int x, y;

    if (snd - 1 < 0)
        return;

    x = p->f40 - 0x5000;
    dx = (int)(p->vp->f660 - x) >> 7;
    y = p->f44 - 0x3000;
    dy = (int)(p->vp->f664 - y) >> 7;

    dist = dx * dx + dy * dy;
    if (dist < 0)
        dist = 0;
    else
        dist = (int)g_68104((double)dist);

    if (dist > 450)
        return;

    vol = 100 - (dist * 100) / 450;
    pan = (dx * 100) / 160;
    if (pan < 0)
        pan = -pan;
    if (pan > 100)
        pan = 100;

    switch (p->world->cfg->stereo_mode) {
    case 0:
        if (p->f40 < p->vp->f660 + 0x5000)
            pan = -pan;
        break;
    case 1:
        if (p->f40 > p->vp->f660 + 0x5000)
            pan = -pan;
        break;
    }

    g_5dc70(p->snd_drv, snd - 1, pan, vol);
}

__asm__(".align 4");
