/* EXTRA_FLAGS: -O3 -fstrength-reduce */
/* Row 0x614c4 (10,527 B, kept 10,524 B, carrier src/g29/g29.c):
 * ProTracker .MOD stereo audio mixer and tick/row sequencer.
 * Mixes 24 (0x18) stereo frames into g_85354 (left) and g_85358 (right)
 * using Amiga LRRL (4-channel) or LRRLLRRL (8-channel) panning, stepping
 * g_609d4 (row/note update) and g_610c4 (per-tick effect update) at tick
 * boundaries.
 */

struct sample {
    char *data;                 /* 0x00 */
    char name[22];              /* 0x04..0x19 */
    unsigned short len;         /* 0x1a */
    signed char finetune;       /* 0x1c */
    unsigned char volume;       /* 0x1d */
    unsigned short loop_start;  /* 0x1e */
    unsigned short loop_len;    /* 0x20 */
};

struct song {
    char title[20];             /* 0x00..0x13 */
    struct sample *samples;     /* 0x14 */
    unsigned char song_len;     /* 0x18 */
    unsigned char restart;      /* 0x19 */
    unsigned char order[128];   /* 0x1a..0x99 */
    char magic[4];              /* 0x9a..0x9d */
    unsigned char *patterns;    /* 0xa0 */
    int num_samples;            /* 0xa4 */
    int num_channels;           /* 0xa8 */
};

struct channel {
    int inst;                   /* 0x00 */
    signed char *data;          /* 0x04 */
    unsigned int pos;           /* 0x08 */
    unsigned short *pos_hi;     /* 0x0c */
    unsigned int step;          /* 0x10 */
    int len;                    /* 0x14 */
    int volume;                 /* 0x18 */
    int delay;                  /* 0x1c */
    int pad[18];                /* 0x20..0x67 */
};

extern struct channel g_86c54[8];
extern struct song *g_86fb8;
extern int g_86f9c;
extern int g_86fa0;
extern int g_86fa4;
extern int g_86fa8;
extern int g_86fac;
extern int g_86fb0;
extern unsigned char *g_86fb4;
extern int g_86fbc;
extern int g_86fc0;
extern int g_86fd4;
extern int g_852f0;
extern int *g_85354;
extern int *g_85358;
extern int g_859c8;
extern int g_859cc;

extern void g_609d4(void);
extern void g_610c4(void);

static inline void mix_channel(int ch, int *buf, int count)
{
    signed char vol = g_86c54[ch].volume;
    int i = 0;

    if (vol == 0)
        return;
    if (g_86c54[ch].len < *g_86c54[ch].pos_hi)
        return;
    if (g_86c54[ch].delay != 0)
        return;

retry:
    while (g_86c54[ch].len > *g_86c54[ch].pos_hi) {
        if (i >= count)
            break;
        buf[i] += (g_86c54[ch].data[*g_86c54[ch].pos_hi] * vol) >> g_859cc;
        g_86c54[ch].pos += g_86c54[ch].step;
        i++;
    }
    if (g_86c54[ch].len > *g_86c54[ch].pos_hi)
        return;
    if (i >= count)
        return;
    if (g_86fb8->samples[g_86c54[ch].inst].loop_len <= 1)
        return;
    g_86c54[ch].pos = g_86fb8->samples[g_86c54[ch].inst].loop_start << 16;
    g_86c54[ch].len = g_86fb8->samples[g_86c54[ch].inst].loop_start +
                      g_86fb8->samples[g_86c54[ch].inst].loop_len;
    goto retry;
}

void t_614c4(void)
{
    int saved;

    if (g_86fbc > 0x18) {
        if (g_86fb8->num_channels == 4) {
            mix_channel(0, g_85354, 0x18);
            mix_channel(1, g_85358, 0x18);
            mix_channel(2, g_85358, 0x18);
            mix_channel(3, g_85354, 0x18);
        } else {
            mix_channel(0, g_85354, 0x18);
            mix_channel(1, g_85358, 0x18);
            mix_channel(2, g_85358, 0x18);
            mix_channel(3, g_85354, 0x18);
            mix_channel(4, g_85354, 0x18);
            mix_channel(5, g_85358, 0x18);
            mix_channel(6, g_85358, 0x18);
            mix_channel(7, g_85354, 0x18);
        }
        g_86fbc -= 0x18;
        return;
    }

    if (g_86fb8->num_channels == 4) {
        mix_channel(0, g_85354, g_86fbc);
        mix_channel(1, g_85358, g_86fbc);
        mix_channel(2, g_85358, g_86fbc);
        mix_channel(3, g_85354, g_86fbc);
    } else {
        mix_channel(0, g_85354, g_86fbc);
        mix_channel(1, g_85358, g_86fbc);
        mix_channel(2, g_85358, g_86fbc);
        mix_channel(3, g_85354, g_86fbc);
        mix_channel(4, g_85354, g_86fbc);
        mix_channel(5, g_85358, g_86fbc);
        mix_channel(6, g_85358, g_86fbc);
        mix_channel(7, g_85354, g_86fbc);
    }

    saved = g_86fbc;
    if (g_86fac >= g_86fa8) {
        if (g_86fd4 == 0) {
            g_609d4();
            if (g_86fa0 == 0x40) {
                g_86fb0++;
                if (g_86fb0 >= g_86fb8->song_len && g_86fc0 == 0) {
                    g_859c8 = 0;
                } else {
                    g_86f9c = g_86fb8->order[g_86fb0];
                    g_86fb4 = g_86fb8->patterns + ((g_86f9c * g_86fb8->num_channels) << 8);
                    g_86fa0 = 0;
                }
            }
        } else {
            g_86fd4--;
        }
        g_86fac = 0;
    } else {
        g_610c4();
    }
    g_86fbc = g_852f0 / g_86fa4;
    g_86fac++;

    if (g_86fb8->num_channels == 4) {
        mix_channel(0, g_85354 + saved, 0x18 - saved);
        mix_channel(1, g_85358 + saved, 0x18 - saved);
        mix_channel(2, g_85358 + saved, 0x18 - saved);
        mix_channel(3, g_85354 + saved, 0x18 - saved);
    } else {
        mix_channel(0, g_85354 + saved, 0x18 - saved);
        mix_channel(1, g_85358 + saved, 0x18 - saved);
        mix_channel(2, g_85358 + saved, 0x18 - saved);
        mix_channel(3, g_85354 + saved, 0x18 - saved);
        mix_channel(4, g_85354 + saved, 0x18 - saved);
        mix_channel(5, g_85358 + saved, 0x18 - saved);
        mix_channel(6, g_85358 + saved, 0x18 - saved);
        mix_channel(7, g_85354 + saved, 0x18 - saved);
    }

    g_86fbc -= 0x18 - saved;
}
