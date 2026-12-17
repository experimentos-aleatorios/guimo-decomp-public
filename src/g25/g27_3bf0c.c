/* MATCHED 756/756 B (t_3bf0c + t_3c05c), lawcheck CLEAN */

typedef struct {
    int words[0xc0];         /* 768-byte (256 x RGB) palette block */
} palette_t;

typedef struct {
    char pad_00[0x0c];
    palette_t cur_pal;       /* 0x0c */
} video_t;

typedef struct {
    char pad_00[0x1f634];
    int score;               /* 0x1f634 */
} hud_t;

typedef struct {
    void *snd0;              /* 0x00 */
} sfx_table_t;

typedef struct {
    char pad_00[0x20];
    int kind;                /* 0x20 */
    char pad_24[0x40 - 0x24];
    int x;                   /* 0x40 */
    int y;                   /* 0x44 */
    char pad_48[0x310 - 0x48];
    int dizzy;               /* 0x310 */
} target_t;

typedef struct {
    char pad_00[0x04];
    void *res;               /* 0x04 */
    video_t *video;          /* 0x08 */
    char pad_0c[0x14 - 0x0c];
    hud_t *hud;              /* 0x14 */
    char pad_18[0x20 - 0x18];
    int active;              /* 0x20 */
    int kind_id;             /* 0x24 */
    char pad_28[0x30 - 0x28];
    int f30;                 /* 0x30 */
    char pad_34[0x36 - 0x34];
    short f36;               /* 0x36 */
    short f38;               /* 0x38 */
    short f3a;               /* 0x3a */
    short f3c;               /* 0x3c */
    char f3e;                /* 0x3e */
    char pad_3f[0x40 - 0x3f];
    int x;                   /* 0x40 */
    int y;                   /* 0x44 */
    char pad_48[0x5c - 0x48];
    sfx_table_t *sfx;        /* 0x5c */
    char pad_60[0x64 - 0x60];
    int prev_state;          /* 0x64 */
    char pad_68[0xa0 - 0x68];
    int fa0;                 /* 0xa0 */
    int state;               /* 0xa4 */
    char pad_a8[0xac - 0xa8];
    target_t *target;        /* 0xac */
    char pad_b0[0xec - 0xb0];
    int fec;                 /* 0xec */
    int paused;              /* 0xf0 */
    char pad_f4[0x168 - 0xf4];
    int f168;                /* 0x168 */
    char pad_16c[0x1c0 - 0x16c];
    palette_t voyage_pal;    /* 0x1c0..0x4bf (0x300 B) */
    palette_t saved_pal;     /* 0x4c0..0x7bf (0x300 B) */
    int fade_phase;          /* 0x7c0 */
    int hold_timer;          /* 0x7c4 */
} voyage_obj_t;

/* Fixed .text string-literal addresses in guimo.exe (0x3bec9..0x3bf0a) */
enum {
    STR_DATA_DIR   = 0x3bec9, /* "DATA\\" */
    STR_VOYAGE_FMT = 0x3becf, /* "%sVOYAGE.RGB" */
    STR_MSG_PINGA  = 0x3bedc, /* "Pinga ni mim!" */
    STR_MSG_DIZZY  = 0x3beea, /* "Dizzy world!" */
    STR_MSG_TWIST  = 0x3bef7, /* "Twisting..." */
    STR_MSG_OH_BOY = 0x3bf03  /* "Oh boy!" */
};

enum {
    FADE_IDLE    = 0,
    FADE_START   = 1,
    FADE_CAPTURE = 0xa,
    FADE_IN      = 0xb,
    FADE_HOLD    = 0xc,
    FADE_OUT     = 0xd
};

extern void g_67bfc(char *dst, const char *fmt, const char *arg);
extern int g_1f60(void *res, const char *path, palette_t *dst, int start, int count);
extern void g_4be20(hud_t *hud, const char *msg);
extern void g_165f0(voyage_obj_t *obj, void *sfx_id);
extern int g_47b0(video_t *video, palette_t *pal);
extern int g_8512c;
extern int g_7512c[];

static inline const char *ro_str(unsigned int addr)
{
    return (const char *)addr;
}

static int pick4(void)
{
    int v;

    if (g_8512c <= 0x3fff) {
        v = g_7512c[g_8512c++] % 4;
    } else {
        g_8512c = 0;
        v = g_7512c[0] % 4;
    }
    return v;
}

void t_3bf0c(voyage_obj_t *obj)
{
    char path[48];

    obj->kind_id = 0x34;
    obj->active = 1;
    obj->f30 = -1;
    obj->f36 = 0x3200;
    obj->f38 = 1;
    obj->f3a = 0x200;
    obj->f3c = 0x100;
    obj->f3e = 0;
    obj->fec = 0;
    obj->fa0 = 1;
    obj->state = 1;
    obj->f168 = 1;

    g_67bfc(path, ro_str(STR_VOYAGE_FMT), ro_str(STR_DATA_DIR));
    obj->fade_phase = g_1f60(obj->res, path, &obj->voyage_pal, 0, 0x300);

    switch (pick4()) {
    case 0: g_4be20(obj->hud, ro_str(STR_MSG_PINGA)); break;
    case 1: g_4be20(obj->hud, ro_str(STR_MSG_DIZZY)); break;
    case 2: g_4be20(obj->hud, ro_str(STR_MSG_TWIST)); break;
    case 3: g_4be20(obj->hud, ro_str(STR_MSG_OH_BOY)); break;
    }
}

int t_3c05c(voyage_obj_t *obj)
{
    obj->prev_state = obj->state;
    if (obj->paused != 0)
        return 1;
    if (obj->fade_phase == FADE_IDLE)
        return 0;
    if (obj->fade_phase == FADE_START)
        obj->fade_phase = FADE_CAPTURE;

    obj->x = obj->target->x;
    obj->y = obj->target->y;

    switch (obj->fade_phase) {
    case FADE_CAPTURE:
        obj->saved_pal = obj->video->cur_pal;
        obj->fade_phase++;
        obj->hold_timer = 0x258;
        g_165f0(obj, obj->sfx->snd0);
        if (obj->target->kind == 0)
            obj->target->dizzy = 1;
        obj->hud->score += 0x28;
        break;
    case FADE_IN:
        if (g_47b0(obj->video, &obj->voyage_pal) == 0)
            obj->fade_phase++;
        break;
    case FADE_HOLD:
        if (obj->hold_timer == 0) {
            obj->fade_phase = FADE_OUT;
            g_165f0(obj, obj->sfx->snd0);
            if (obj->target->kind == 0)
                obj->target->dizzy = 0;
        } else {
            obj->hold_timer--;
        }
        break;
    case FADE_OUT:
        if (g_47b0(obj->video, &obj->saved_pal) == 0)
            return 0;
        break;
    }
    return 1;
}
