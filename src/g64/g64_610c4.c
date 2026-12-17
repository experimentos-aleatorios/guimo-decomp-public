/* Row 0x610c4 (1,024 B, carrier src/g64/g64.c):
 * ProTracker .MOD per-tick channel effect update (called from g_614c4 on
 * non-row ticks; companion to g_609d4 row/note update).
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
    char *data;                 /* 0x04 */
    unsigned int pos;           /* 0x08 */
    int pos_hi;                 /* 0x0c */
    unsigned int step;          /* 0x10 */
    unsigned int len;           /* 0x14 */
    int volume;                 /* 0x18 */
    int delay;                  /* 0x1c */
    int period;                 /* 0x20 */
    int note;                   /* 0x24 */
    int effect;                 /* 0x28 */
    int effect_cnt;             /* 0x2c */
    int effect_param;           /* 0x30 */
    int porta_speed;            /* 0x34 */
    int porta_target;           /* 0x38 */
    int glissando;              /* 0x3c */
    int vib_depth;              /* 0x40 */
    int vib_pos;                /* 0x44 */
    int vib_dir;                /* 0x48 */
    int vib_speed;              /* 0x4c */
    int vib_wave;               /* 0x50 */
    int trem_depth;             /* 0x54 */
    int trem_pos;               /* 0x58 */
    int trem_dir;               /* 0x5c */
    int trem_speed;             /* 0x60 */
    int trem_wave;              /* 0x64 */
};

extern struct song *g_86fb8;
extern struct channel g_86c54[];
extern unsigned int g_85468[];
extern unsigned int g_86f98;
extern int g_85908[];
extern int g_86fac;

void t_610c4(void)
{
    int i;
    int x, y;

    for (i = 0; i < g_86fb8->num_channels; i++) {
        if (g_86c54[i].delay > 0)
            g_86c54[i].delay--;

        x = g_86c54[i].effect_param >> 4;
        y = g_86c54[i].effect_param & 0xf;

        switch (g_86c54[i].effect) {
        case 0:
            if (g_86c54[i].effect_cnt == 1)
                g_86c54[i].period = g_85468[(g_86c54[i].note + (x << 3)) + g_86fb8->samples[g_86c54[i].inst].finetune];
            else if (g_86c54[i].effect_cnt == 2)
                g_86c54[i].period = g_85468[(g_86c54[i].note + (y << 3)) + g_86fb8->samples[g_86c54[i].inst].finetune];
            else
                g_86c54[i].period = g_85468[g_86fb8->samples[g_86c54[i].inst].finetune + g_86c54[i].note];
            if (g_86c54[i].period != 0)
                g_86c54[i].step = g_86f98 / g_86c54[i].period;
            g_86c54[i].effect_cnt += 1;
            if (g_86c54[i].effect_cnt > 2)
                g_86c54[i].effect_cnt = 0;
            break;

        case 2:
            g_86c54[i].period += g_86c54[i].effect_param;
            if (g_86c54[i].period > 1800)
                g_86c54[i].period = 1800;
            if (g_86c54[i].period != 0)
                g_86c54[i].step = g_86f98 / g_86c54[i].period;
            break;

        case 1:
            g_86c54[i].period -= g_86c54[i].effect_param;
            if (g_86c54[i].period < 54)
                g_86c54[i].period = 54;
            if (g_86c54[i].period != 0)
                g_86c54[i].step = g_86f98 / g_86c54[i].period;
            break;

        case 3:
        case 7:
            if (g_86c54[i].period < g_86c54[i].porta_target) {
                g_86c54[i].period += g_86c54[i].porta_speed;
                if (g_86c54[i].period > g_86c54[i].porta_target)
                    g_86c54[i].period = g_86c54[i].porta_target;
            } else if (g_86c54[i].period > g_86c54[i].porta_target) {
                g_86c54[i].period -= g_86c54[i].porta_speed;
                if (g_86c54[i].period < g_86c54[i].porta_target)
                    g_86c54[i].period = g_86c54[i].porta_target;
            }
            if (g_86c54[i].period != 0)
                g_86c54[i].step = g_86f98 / g_86c54[i].period;
            if (g_86c54[i].effect == 7)
                goto vol_slide;
            break;

        case 4:
            if (g_86c54[i].effect_cnt > 0)
                g_86c54[i].effect_cnt--;
            else
                g_86c54[i].volume = 0;
            break;

        case 5:
        vol_slide:
            if (x != 0 && y == 0) {
                g_86c54[i].volume += x;
                if (g_86c54[i].volume > 64)
                    g_86c54[i].volume = 64;
            } else if (y != 0 && x == 0) {
                g_86c54[i].volume -= y;
                if (g_86c54[i].volume < 0)
                    g_86c54[i].volume = 0;
            }
            break;

        case 6:
        case 8:
            y = (g_86c54[i].vib_depth * g_85908[g_86c54[i].vib_pos]) >> 7;
            if (g_86c54[i].vib_dir != 0)
                g_86c54[i].period += y;
            else
                g_86c54[i].period -= y;
            if (g_86c54[i].period != 0)
                g_86c54[i].step = g_86f98 / g_86c54[i].period;
            g_86c54[i].vib_pos += g_86c54[i].vib_speed;
            if (g_86c54[i].vib_pos > 31) {
                g_86c54[i].vib_pos -= 32;
                g_86c54[i].vib_dir ^= 1;
            }
            if (g_86c54[i].effect == 8)
                goto vol_slide;
            break;

        case 9:
            y = (g_86c54[i].trem_depth * g_85908[g_86c54[i].trem_pos]) >> 6;
            if (g_86c54[i].trem_dir != 0) {
                g_86c54[i].volume -= y;
                if (g_86c54[i].volume < 0)
                    g_86c54[i].volume = 0;
            } else {
                g_86c54[i].volume += y;
                if (g_86c54[i].volume > 64)
                    g_86c54[i].volume = 64;
            }
            g_86c54[i].trem_pos += g_86c54[i].trem_speed;
            if (g_86c54[i].trem_pos > 31) {
                g_86c54[i].trem_pos -= 32;
                g_86c54[i].trem_dir ^= 1;
            }
            break;

        case 10:
            if (g_86c54[i].effect_cnt != 0 && (g_86fac + 1) % g_86c54[i].effect_cnt == 0)
                g_86c54[i].pos = 0;
            break;
        }
    }
}
