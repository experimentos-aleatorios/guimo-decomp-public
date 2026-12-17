/* Readable C++ decompilation of row 0x5310c (928-B slice 0x5310c..0x534ac,
 * carrier src/g64/g64.c).
 *
 * Initializes default game settings / high-score table, loads (or creates)
 * GUIMO.SET, initializes the sound and graphics subsystems (`t_5310c`),
 * followed by the 428-B .text string pool (`tail_532f5`) belonging to the
 * next function `0x534ac` and its 11-B `.align 4` alignment pad.
 */

extern "C" {

extern int g_7329c;
extern const char g_530f5[];

extern int g_2cc0(void *, const char *, void *, int, int);
extern int g_2e30(void *, const char *, void *, int, int, int);
extern void g_5d880(void *, void *);
extern void g_5d940(void *, int);
extern void g_5d8e0(void *);
extern int g_34c0(void *, void *);
extern void g_37b0(void *);
extern void g_4220(void *);

#define STR_GUIMO_SET ((const char *)0x530fb)

typedef struct {
    char name[12];
    int score;
} highscore_t;

typedef struct {
    char pad0[0x4];
    char gfx[0x620];
    char dat[0x4868];
    char snd[0x2c38];
    int f7ac4;
    int f7ac8;
    int sample_rate;
    int sfx_vol;
    int mus_vol;
    int f7ad8;
    int f7adc;
    int f7ae0;
    highscore_t scores[6];
    int f7b44;
    int slots[5];
    int f7b5c;
} game_ctx_t;

typedef struct {
    char s[6];
} name6_t;

int t_5310c(game_ctx_t *ctx)
{
    int i;

    g_7329c = 1;
    ctx->f7ac4 = 0;
    ctx->f7ac8 = 2;
    ctx->sample_rate = 22050;
    ctx->sfx_vol = 100;
    ctx->mus_vol = 100;
    ctx->f7ad8 = 0;
    ctx->f7adc = 2;

    ctx->scores[0].score = 500000;
    *(name6_t *)ctx->scores[0].name = *(const name6_t *)g_530f5;
    ctx->scores[1].score = 300000;
    *(name6_t *)ctx->scores[1].name = *(const name6_t *)g_530f5;
    ctx->scores[2].score = 200000;
    *(name6_t *)ctx->scores[2].name = *(const name6_t *)g_530f5;
    ctx->scores[3].score = 100000;
    *(name6_t *)ctx->scores[3].name = *(const name6_t *)g_530f5;
    ctx->scores[4].score = 50000;
    *(name6_t *)ctx->scores[4].name = *(const name6_t *)g_530f5;
    ctx->scores[5].score = 10000;
    *(name6_t *)ctx->scores[5].name = *(const name6_t *)g_530f5;

    for (i = 4; i >= 0; i--)
        ctx->slots[i] = 0;

    ctx->f7b5c = 1;
    ctx->f7b44 = 0;

    if (!g_2cc0(ctx->dat, STR_GUIMO_SET, &ctx->f7ac8, 0, 0x98))
        g_2e30(ctx->dat, STR_GUIMO_SET, &ctx->f7ac8, 0, 0, 0x98);

    g_5d880(ctx->snd, ctx->dat);
    g_5d940(ctx->snd, ctx->sample_rate);
    g_5d8e0(ctx->snd);

    if (g_34c0(ctx->gfx, ctx->dat) != 1)
        return 4;

    g_37b0(ctx->gfx);
    g_4220(ctx->gfx);
    return 1;
}

extern const char tail_532f5[] =
    "play\0"
    "setup\0"
    "order\0"
    "exit\0"
    "DATA\\MAINMENU.SPR\0"
    "DATA\\MENUOPT.SPB\0"
    "DATA\\MAINMENU.RGB\0"
    "DATA\\JACKFONT.SPB\0"
    "DATA\\DISK.SPR\0"
    "DATA\\GUIMOTIT.SPR\0"
    "DATA\\SPIN.SPB\0"
    "DATA\\JACKLOGO.SPR\0"
    "DATA\\WATPLASM.SPB\0"
    "DATA\\INTRO00.SPR\0"
    "DATA\\INTRO01.SPB\0"
    "DATA\\INTRO00\0"
    "DATA\\INTRO00.RGB\0"
    "DATA\\GUIMO.RGB\0"
    "DATA\\JACKLOGO.RGB\0"
    "DATA\\GUIMOTIT.RGB\0"
    "DATA\\DISK.RGB\0"
    "DATA\\WATPAL%d.RGB\0"
    "DATA\\\0"
    ".WAV\0"
    "Error loading sound effects from control!\r\n\0"
    "DATA\\INTRO.MOD\0"
    "Error loading music from control!\r\n";
__asm__(".align 4");

}
