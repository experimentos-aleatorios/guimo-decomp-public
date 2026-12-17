/* Row 0x5dbd0..0x5dc70 (160 B = 0xa0, carrier src/g64/g64.c) --
 * Sound mixer stereo channel volume/panning update:
 *   0x5dbd0  t_5dbd0   -- update stereo L/R volume for active mixer channel (145 B + 3 B pad)
 *   0x5dc64  lc_5dc64  -- float constant 0.01f for following t_5dc70 (4 B + 8 B .align 4 pad)
 *
 * Compiled as C++ (`extern "C"`) under default g64 flags (`src/g25/gcc.opt` + B1).
 * Zero EXTRA_FLAGS, zero volatile, zero register pins, zero asm barriers, zero _g_0.
 */
extern "C" {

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

void t_5dbd0(struct Mixer *m, int idx, int pan, int vol)
{
    if (m->active == 1) {
        int b = (pan * 16) / 100;
        float k = *(const float *)0x5dbcc;
        float scale = ((vol * k) * m->master_vol) * k;
        m->ch[idx]->vol_left = (int)(scale * (16 - b));
        m->ch[idx]->vol_right = (int)(scale * (16 + b));
    }
}

extern const float lc_5dc64 = 0.01f;

}

__asm__(".align 4");
