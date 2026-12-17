/* Row 0x5dc70..0x5ddd0 (352 B = 0x160, carrier src/g64/g64.c) --
 * Sound mixer stereo channel volume/panning update + playback dispatch:
 *   0x5dc70  t_5dc70  -- update stereo L/R volume and dispatch via g_5f4c0 (162 B + 2 B pad)
 *   0x5dd14  LC0      -- float constant 0.01f (4 B + 8 B pad)
 *   0x5dd20  l_5dd20  -- update stereo L/R volume and dispatch via g_5fd30 (162 B + 14 B .align 4 pad)
 *
 * Compiled as C++ (`extern "C"`) under default g64 flags (`src/g25/gcc.opt` + B1).
 * Zero EXTRA_FLAGS, zero volatile, zero register pins, zero asm barriers, zero _g_0.
 */
extern "C" {

extern void g_5f4c0(void *);
extern void g_5fd30(void *);

struct Channel {
    int pad0[4];
    int vol_left;
    int vol_right;
};

struct Mixer {
    int pad0[2];
    int active;
    int pad1;
    int master_vol;
    int pad2[2];
    struct Channel *ch[1];
};

void t_5dc70(struct Mixer *m, int idx, int pan, int vol)
{
    if (m->active == 1) {
        int b = (pan * 16) / 100;
        float k = *(const float *)0x5dc64;
        float scale = ((vol * k) * m->master_vol) * k;
        m->ch[idx]->vol_left = (int)(scale * (16 - b));
        m->ch[idx]->vol_right = (int)(scale * (16 + b));
        g_5f4c0(m->ch[idx]);
    }
}

void l_5dd20(struct Mixer *m, int idx, int pan, int vol)
{
    if (m->active == 1) {
        int b = (pan * 16) / 100;
        float scale = ((vol * 0.01f) * m->master_vol) * 0.01f;
        m->ch[idx]->vol_left = (int)(scale * (16 - b));
        m->ch[idx]->vol_right = (int)(scale * (16 + b));
        g_5fd30(m->ch[idx]);
    }
}

}

__asm__(".align 4");
