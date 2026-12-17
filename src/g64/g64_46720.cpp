/* Readable C++ decompilation of row 0x46720 (592-B slice 0x46720..0x46970,
 * carrier src/g64/g64.c).
 *
 * Contains two World loader methods from the same TU as src/g30/g30_46b10.cpp:
 *   - t_46720 (0x46720..0x4685c): loads the 6 HUD .SPB sprite banks
 *     (jackfont, vitality, friends, mapoint, numbers, weapon) and computes
 *     each bank's max sprite width/height and frame count.
 *   - t_46890 (0x46890..0x4695d): loads the 5 common HUD/event .WAV sound
 *     effects (pause, congrat, kill, powerup, explode), preceded by its own
 *     in-.text string literals at 0x4685d..0x46888 + 7-B align pad.
 * Followed by the trailing 5-B string literal ".MOD\0" (0x4695e) belonging to
 * the next function 0x46970 (load_mod) and its 13-B `.align 4` pad.
 */

#include <string.h>

extern "C" {

extern const char g_4646d[];
extern const char g_46478[];
extern const char * const g_46704[6];

extern void g_6810c(char *, const char *);
extern int g_1ac0(void *, const char *, void *);
extern void g_67bfc(char *, const char *, ...);
extern int g_5db00(void *, int, const char *);

typedef struct {
    unsigned short w;
    unsigned short h;
} Sprite;

typedef struct {
    Sprite *spr[256];
    int count;
    unsigned char max_w;
    unsigned char max_h;
} SpriteBank;

typedef struct {
    int detail;
    int f04;
    int music;
    int sfx;
    int f10;
    int difficulty;
} Config;

typedef struct {
    char pad00[0x31c4];
    int f31c4;
    char pad31c8[0x1dd18 - 0x31c8];
    SpriteBank banks[6];
    int f1f548[5];
    char pad1f55c[0x1f5e8 - 0x1f55c];
    Config *f1f5e8;
    char pad1f5ec[0x1f630 - 0x1f5ec];
    int f1f630;
    char pad1f634[0x1f794 - 0x1f634];
    void *f1f794;
    void *f1f798;
    void *f1f79c;
} World;

int t_46720(World *w)
{
    const char *names[6];
    char buf[48];
    int i, j;
    unsigned char max_w, max_h, cw, ch;
    int count;

    memcpy(names, g_46704, sizeof(names));
    for (i = 0; i <= 5; i++) {
        memcpy(buf, g_4646d, 6);
        g_6810c(buf, names[i]);
        g_6810c(buf, g_46478);
        count = g_1ac0(w->f1f794, buf, w->banks[i].spr);
        if (count == 0)
            return 0;
        for (j = 0; j < count; j++) {
            cw = w->banks[i].spr[j]->w;
            ch = w->banks[i].spr[j]->h;
            if (j == 0 || max_w < cw)
                max_w = cw;
            if (j == 0 || max_h < ch)
                max_h = ch;
        }
        w->banks[i].max_w = max_w;
        w->banks[i].max_h = max_h;
        w->banks[i].count = count;
    }
    return 1;
}

int t_46890(World *w)
{
    const char *wavs[5];
    char tmp[48];
    int i;

    wavs[0] = "pause";
    wavs[1] = "congrat";
    wavs[2] = "kill";
    wavs[3] = "powerup";
    wavs[4] = "explode";
    if (w->f1f5e8->sfx == 0 && w->f1f630 != 0)
        return 1;
    for (i = 0; i <= 4; i++) {
        g_67bfc(tmp, "%s%s.WAV", g_4646d, wavs[i]);
        if (g_5db00(w->f1f79c, w->f31c4, tmp) != 1)
            return 0;
        w->f1f548[i] = w->f31c4;
        w->f31c4++;
    }
    return 1;
}

extern const char tail_4695e[] = ".MOD";
__asm__(".align 4");

}
