/* cand_neon.c -- 0x491d0 (1645 B, src/g25/g27.c) per-frame HUD/number renderer.
 *
 * Genuine readable C++ recovery (extern "C", pinned GCC 2.7.2.1 cc1plus +
 * standard G27 flags, no EXTRA_FLAGS).  Zero volatile, zero asm, zero register
 * pins, zero _g_0, zero byte blobs.
 *
 * Draws the HUD elements onto p->surface (p + 0x1f7a0) via g_652c:
 *   1. When p->flag == 0, copies HP/max-HP/score*10 from the player actor.
 *   2. Computes life-bar frame index and blits the life bar icon, advancing
 *      p->y_life up to 0x20.
 *   3. When p->flag == 0, switches on the equipped weapon id (actor->f15c) to
 *      blit one of 9 weapon icons, renders a 3-digit ammo counter (indices
 *      2..0, x step 6), and advances p->y_weap up to 4.
 *   4. When score != 0, applies the difficulty/scale multiplier (2 -> *2,
 *      3 -> *4) and renders an 8-digit score counter (indices 7..0, x step 21)
 *      with leading-zero suppression, advancing p->y_score up to 0x20.
 */
extern "C" {
extern void g_652c(void *surface, int img, int x, int y, int flip, int zero);

typedef struct {
    char pad0[0x30];
    int max_hp;          /* 0x30 */
    char pad1[0x48 - 0x34];
    int cur_hp;          /* 0x48 */
    char pad2[0x58 - 0x4c];
    int score_base;      /* 0x58 */
    char pad3[0x15c - 0x5c];
    int weapon_id;       /* 0x15c */
    char pad4[0x200 - 0x160];
    int ammo[0x40];      /* 0x200 */
    char pad5[0x304 - 0x300];
    int ammo_slot;       /* 0x304 */
} Actor;

typedef struct {
    char pad0[0x14];
    Actor *d;            /* 0x14 */
} Node;

typedef struct {
    char pad0[0x14];
    int mode;            /* 0x14 */
} ScaleObj;

typedef struct {
    char pad0[0x1ddd8];
    int spr_score[10];   /* 0x1ddd8 */
    char pad1[0x1e120 - 0x1de00];
    int spr_life[256];   /* 0x1e120 */
    int life_cnt;        /* 0x1e520 */
    char pad2[0x1ed38 - 0x1e524];
    int spr_ammo[10];    /* 0x1ed38 */
    char pad3[0x1f140 - 0x1ed60];
    int spr_weap[9];     /* 0x1f140..0x1f160 */
    char pad4[0x1f55c - 0x1f164];
    int pow10[10];       /* 0x1f55c */
    char pad5[0x1f58c - 0x1f584];
    Node *player;        /* 0x1f58c */
    char pad6[0x1f5c8 - 0x1f590];
    int flag;            /* 0x1f5c8 */
    char pad7[0x1f5e8 - 0x1f5cc];
    ScaleObj *scale;     /* 0x1f5e8 */
    char pad8[0x1f644 - 0x1f5ec];
    int cur_hp;          /* 0x1f644 */
    int max_hp;          /* 0x1f648 */
    int f64c;            /* 0x1f64c */
    int score;           /* 0x1f650 */
    char pad9[0x1f660 - 0x1f654];
    int y_life;          /* 0x1f660 */
    int y_score;         /* 0x1f664 */
    int y_weap;          /* 0x1f668 */
    char pad10[0x1f7a0 - 0x1f66c];
    char surface[0x1fe08 - 0x1f7a0]; /* 0x1f7a0 */
    short ox;            /* 0x1fe08 */
    short oy;            /* 0x1fe0a */
} Game;

static inline short get_ox(Game *p) { return p->ox; }
static inline short get_oy(Game *p) { return p->oy; }

void t_491d0(Game *p)
{
    int cx, i0, i1, i2, w, d;

    if (p->flag == 0) {
        p->cur_hp = p->player->d->cur_hp;
        p->max_hp = p->player->d->max_hp;
        p->score = p->player->d->score_base * 10;
    }

    cx = p->life_cnt;
    i0 = cx - 1;
    if (p->flag == 0) {
        int hp = p->cur_hp;
        if (hp != -1) {
            i0 = (p->max_hp - hp) * (cx - 2) / p->max_hp;
            if (i0 > cx - 2)
                i0 = cx - 2;
        }
    } else {
        i0 = cx - 2;
    }

    g_652c(p->surface, p->spr_life[i0], p->ox + 0x10, p->oy + 200 - p->y_life, 0, 0);
    if (p->y_life <= 0x1f)
        p->y_life++;

    if (p->flag == 0) {
        switch (p->player->d->weapon_id) {
        case 0x13: g_652c(p->surface, p->spr_weap[0], p->ox + 0x10, p->oy + p->y_weap, 0, 0); break;
        case 0x26: g_652c(p->surface, p->spr_weap[1], p->ox + 0x10, p->oy + p->y_weap, 0, 0); break;
        case 0x3b: g_652c(p->surface, p->spr_weap[2], p->ox + 0x10, p->oy + p->y_weap, 0, 0); break;
        case 0x45: g_652c(p->surface, p->spr_weap[3], p->ox + 0x10, p->oy + p->y_weap, 0, 0); break;
        case 0x11: g_652c(p->surface, p->spr_weap[4], p->ox + 0x10, p->oy + p->y_weap, 0, 0); break;
        case 0x4d: g_652c(p->surface, p->spr_weap[5], p->ox + 0x10, p->oy + p->y_weap, 0, 0); break;
        case 0x53: g_652c(p->surface, p->spr_weap[6], p->ox + 0x10, p->oy + p->y_weap, 0, 0); break;
        case 0x56: g_652c(p->surface, p->spr_weap[7], p->ox + 0x10, p->oy + p->y_weap, 0, 0); break;
        case 0x58: g_652c(p->surface, p->spr_weap[8], p->ox + 0x10, p->oy + p->y_weap, 0, 0); break;
        }

        i1 = p->player->d->ammo[p->player->d->ammo_slot];
        if (i1 != -1) {
            w = 2;
            do {
                if (i1 < p->pow10[w]) {
                    g_652c(p->surface, p->spr_ammo[0],
                           get_ox(p) + 0x16 + (2 - w) * 6,
                           p->oy + 0x19 + p->y_weap, 0, 0);
                } else {
                    d = i1 / p->pow10[w];
                    g_652c(p->surface, p->spr_ammo[d],
                           get_ox(p) + 0x16 + (2 - w) * 6,
                           get_oy(p) + 0x19 + p->y_weap, 0, 0);
                    i1 -= d * p->pow10[w];
                }
                w--;
            } while (w >= 0);
        }
        if (p->y_weap <= 3)
            p->y_weap++;
    }

    i2 = p->score;
    if (i2 != 0) {
        switch (p->scale->mode) {
        case 2: i2 *= 2; break;
        case 3: i2 *= 4; break;
        }
        d = 0;
        w = 7;
        do {
            if (i2 < p->pow10[w]) {
                if (d == 1) {
                    g_652c(p->surface, p->spr_score[0],
                           get_ox(p) + 0x83 + (7 - w) * 0x15,
                           p->oy + 200 - p->y_score, 0, 0);
                }
            } else {
                d = i2 / p->pow10[w];
                g_652c(p->surface, p->spr_score[d],
                       get_ox(p) + 0x83 + (7 - w) * 0x15,
                       get_oy(p) + 200 - p->y_score, 0, 0);
                i2 -= d * p->pow10[w];
                d = 1;
            }
            w--;
        } while (w >= 0);
        if (d == 1 && p->y_score <= 0x1f)
            p->y_score++;
    }
}
}
