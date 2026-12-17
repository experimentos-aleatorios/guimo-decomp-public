/* Readable C++ decompilation of row 0x534ac (832-B slice 0x534ac..0x537ec,
 * carrier src/g64/g64.c).
 *
 * Loads menu/intro sprites, fonts, palettes, water palettes, menu SFX WAVs,
 * and intro music MOD into the game context.
 */

extern "C" {

extern const char g_53437[];

extern int g_2490(void *, const char *, void *);
extern int g_1ac0(void *, const char *, void *);
extern int g_1f60(void *, const char *, void *, int, int);
extern int g_4ad0(void *, const char *);
extern int g_67bfc(char *, const char *, ...);
extern void g_5de40(void *);
extern char *g_6810c(char *, const char *);
extern int g_5db00(void *, int, const char *);
extern int g_5d950(void *, const char *);
extern void g_5d020(const char *);

typedef struct {
    char s[6];
} str6_t;

typedef struct {
    char pad0[0x4];
    char gfx[0x620];            /* 0x0004 */
    char dat[0x4868];           /* 0x0624 */
    char snd[0x97c];            /* 0x4e8c */
    int font_jack[256];         /* 0x5808 */
    int spr_disk;               /* 0x5c08 */
    int spr_mainmenu;           /* 0x5c0c */
    int spr_menuopt[4];         /* 0x5c10 */
    int spr_spin[11];           /* 0x5c20 */
    int spr_guimotit;           /* 0x5c4c */
    int spr_jacklogo;           /* 0x5c50 */
    int spr_watplasm[11];       /* 0x5c54 */
    int spr_intro00;            /* 0x5c80 */
    int spr_intro01[16];        /* 0x5c84 */
    char pal_intro00[0x300];    /* 0x5cc4 */
    char pal_jacklogo[0x300];   /* 0x5fc4 */
    char pal_guimotit[0x300];   /* 0x62c4 */
    char pal_guimo[0x300];      /* 0x65c4 */
    char pal_mainmenu[0x300];   /* 0x68c4 */
    char pal_disk[0x300];       /* 0x6bc4 */
    char pal_wat[4][0x300];     /* 0x6ec4 */
} game_ctx_t;

int t_534ac(game_ctx_t *ctx)
{
    char buf[48];
    const char *names[4];
    int i;

    names[0] = (const char *)0x532f5;
    names[1] = (const char *)0x532fa;
    names[2] = (const char *)0x53300;
    names[3] = (const char *)0x53306;

    if (g_2490(ctx->dat, (const char *)0x5330b, &ctx->spr_mainmenu) != 1)
        return 3;
    if (g_1ac0(ctx->dat, (const char *)0x5331d, ctx->spr_menuopt) != 4)
        return 3;
    if (g_1f60(ctx->dat, (const char *)0x5332e, ctx->pal_mainmenu, 0, -1) != 1)
        return 3;
    if (g_1ac0(ctx->dat, (const char *)0x53340, ctx->font_jack) != 256)
        return 3;
    if (g_2490(ctx->dat, (const char *)0x53352, &ctx->spr_disk) != 1)
        return 3;
    if (g_2490(ctx->dat, (const char *)0x53360, &ctx->spr_guimotit) != 1)
        return 3;
    if (g_1ac0(ctx->dat, (const char *)0x53372, ctx->spr_spin) != 11)
        return 3;
    if (g_2490(ctx->dat, (const char *)0x53380, &ctx->spr_jacklogo) != 1)
        return 3;
    if (g_1ac0(ctx->dat, (const char *)0x53392, ctx->spr_watplasm) != 11)
        return 3;
    if (g_2490(ctx->dat, (const char *)0x533a4, &ctx->spr_intro00) != 1)
        return 3;
    if (g_1ac0(ctx->dat, (const char *)0x533b5, ctx->spr_intro01) != 16)
        return 3;
    if (g_4ad0(ctx->gfx, (const char *)0x533c6) != 1)
        return 3;
    if (g_1f60(ctx->dat, (const char *)0x533d3, ctx->pal_intro00, 0, -1) != 1)
        return 3;
    if (g_1f60(ctx->dat, (const char *)0x533e4, ctx->pal_guimo, 0, -1) != 1)
        return 3;
    if (g_1f60(ctx->dat, (const char *)0x533f3, ctx->pal_jacklogo, 0, -1) != 1)
        return 3;
    if (g_1f60(ctx->dat, (const char *)0x53405, ctx->pal_guimotit, 0, -1) != 1)
        return 3;
    if (g_1f60(ctx->dat, (const char *)0x53417, ctx->pal_disk, 0, -1) != 1)
        return 3;

    for (i = 0; i <= 3; i++) {
        g_67bfc(buf, (const char *)0x53425, i);
        if (g_1f60(ctx->dat, buf, ctx->pal_wat[i], 0, -1) != 1)
            return 3;
    }

    g_5de40(ctx->snd);
    for (i = 0; i <= 3; i++) {
        *(str6_t *)buf = *(const str6_t *)g_53437;
        g_6810c(buf, names[i]);
        g_6810c(buf, (const char *)0x5343d);
        if (g_5db00(ctx->snd, i, buf) != 1) {
            g_5d020((const char *)0x53442);
            return 3;
        }
    }

    if (g_5d950(ctx->snd, (const char *)0x5346e) != 1) {
        g_5d020((const char *)0x5347d);
        return 3;
    }

    return 1;
}

__asm__(".align 4");

}
