/* READABLE.c -- 0x1b700 (4592 B, src/g25/g25_1b700.c) -- Neon cleanup.
 *
 * Clean C refactor of row 0x1b700..0x1c8f0:
 *   - Replaces all P8/P16/P32/PU32/PTR pointer-offset macros with named C
 *     structs (`g25_player`, `g25_anim`, `g25_sfx_table`, `g25_hud`).
 *   - Replaces `g25_1b700_pad[2] = { 0x8d, 0x36 }` with a clean `.balign 4`
 *     alignment directive between the string literals and `t_1b79e`.
 */

struct g25_hud_state {
    unsigned char pad_00[0x14];
    int locked;                 /* 0x14 */
};

struct g25_hud {
    unsigned char pad_00[0x1f5e8];
    struct g25_hud_state *state; /* 0x1f5e8 */
};

struct g25_sfx_table {
    unsigned char pad_00[0x24];
    int sfx_action4;            /* 0x24 */
    int sfx_action5;            /* 0x28 */
    int sfx_action7;            /* 0x2c */
    int sfx_action6;            /* 0x30 */
    unsigned char pad_34[0x08];
    int sfx_select;             /* 0x3c */
};

struct g25_anim {
    unsigned char pad_00[0x190];
    unsigned char frame_data[0x1f4]; /* 0x190..0x383 */
    int crouch_start;           /* 0x384 */
    int crouch_end;             /* 0x388 */
    int crouch_speed;           /* 0x38c */
    int cur_start;              /* 0x390 */
    int cur_end;                /* 0x394 */
    int cur_speed;              /* 0x398 */
    unsigned char pad_39c[0x24];
    int idle_start;             /* 0x3c0 */
    int idle_end;               /* 0x3c4 */
    int idle_speed;             /* 0x3c8 */
};

struct g25_player {
    unsigned char pad_00[0x0c];
    int *input_enabled;         /* 0x0c */
    unsigned char pad_10[0x04];
    struct g25_hud *hud;        /* 0x14 */
    unsigned char pad_18[0x1c];
    unsigned short active_icon; /* 0x34 */
    unsigned char pad_36[0x16];
    unsigned short display_icon;/* 0x4c */
    unsigned char pad_4e[0x0e];
    struct g25_sfx_table *sfx;  /* 0x5c */
    struct g25_anim *anim;      /* 0x60 */
    unsigned char pad_64[0x08];
    int anim_frame;             /* 0x6c */
    unsigned char pad_70[0x04];
    unsigned char anim_delay;   /* 0x74 */
    unsigned char pad_75[0x03];
    int anim_active;            /* 0x78 */
    unsigned char pad_7c[0x20];
    int facing;                 /* 0x9c */
    unsigned char pad_a0[0x04];
    int state;                  /* 0xa4 */
    unsigned char pad_a8[0x48];
    int dead_state;             /* 0xf0 */
    unsigned char pad_f4[0x68];
    int weapon_id;              /* 0x15c */
    unsigned char pad_160[0x0c];
    int weapon_param2;          /* 0x16c */
    int weapon_param1;          /* 0x170 */
    unsigned char pad_174[0x38];
    int crouch_offset;          /* 0x1ac */
    unsigned char pad_1b0[0x10];
    int slot_weapon[16];        /* 0x1c0 */
    int slot_ammo[16];          /* 0x200 */
    int slot_icon[16];          /* 0x240 */
    int slot_param1[16];        /* 0x280 */
    int slot_param2[16];        /* 0x2c0 */
    int slot_count;             /* 0x300 */
    int cur_slot;               /* 0x304 */
    int action_cooldown;        /* 0x308 */
    int reset_pending;          /* 0x30c */
    int invert_facing;          /* 0x310 */
    unsigned char pad_314[0x04];
    int is_crouching;           /* 0x318 */
    unsigned char pad_31c[0x04];
    int aim_dir;                /* 0x320 */
    int aim_timer;              /* 0x324 */
    int kid_dir;                /* 0x328 */
    unsigned char pad_32c[0x04];
    int kid_timer;              /* 0x330 */
    int kid_mode;               /* 0x334 */
    unsigned char pad_338[0x04];
    int kid_toggle_armed;       /* 0x33c */
    int key_up;                 /* 0x340 */
    int key_down;               /* 0x344 */
    int key_left;               /* 0x348 */
    int key_right;              /* 0x34c */
    int key_fire;               /* 0x350 */
    int key_alt;                /* 0x354 */
    int key_kid;                /* 0x358 */
    int any_dir;                /* 0x35c */
    int cycle_weapon;           /* 0x360 */
    int alt_up;                 /* 0x364 */
    int alt_down;               /* 0x368 */
    int alt_left;               /* 0x36c */
    int alt_right;              /* 0x370 */
    int prev_key_alt;           /* 0x374 */
    int alt_aim_ready;          /* 0x378 */
};

extern int g_9940(struct g25_player *);
extern void g_16c60(struct g25_player *, int, int);
extern int g_65e80(int, int *, int *, int *, int *, int *, int *);
extern int g_98c0(struct g25_player *, int);
extern void g_165f0(struct g25_player *, int);
extern int g_15240(struct g25_player *);
extern int g_a790(struct g25_player *);
extern void g_12a70(struct g25_player *);
extern void g_4be20(void *, const char *);
extern void g_11b60(struct g25_player *);
extern void g_fb10(struct g25_player *);
extern void g_9e60(struct g25_player *);
extern void g_1b430(struct g25_player *);

extern unsigned char g_851fc, g_8517c, g_851ec, g_8516c, g_85204, g_85180;
extern unsigned char g_85184, g_851ff, g_8517f, g_85201, g_85181, g_8516d;
extern unsigned char g_8516a, g_8515e, g_851d1, g_85151, g_85150;
extern unsigned char g_85136, g_85137, g_85138, g_85139, g_8513a;
extern unsigned char g_8513b, g_8513c, g_8513d, g_8513e, g_85153, g_85146;

/* 0x1b700: if p->kid_dir != 4 forward to the 0x1b430 menu dispatcher;
 * otherwise derive p->kid_dir (0..3) from the four direction flags. */
void t_1b700(struct g25_player *p)
{
    if (p->kid_dir == 4) {
        if (p->key_up == 1 && p->key_down == 0)
            p->kid_dir = 0;
        if (p->key_down == 1 && p->key_up == 0)
            p->kid_dir = 1;
        if (p->key_left == 1 && p->key_right == 0)
            p->kid_dir = 2;
        if (p->key_right == 1 && p->key_left == 0)
            p->kid_dir = 3;
        return;
    }
    g_1b430(p);
}

static const char g25_1b700_msg1[] = "KID MODE ON!";
static const char g25_1b700_msg2[] = "Empty!";
__asm__(".balign 4\n");

/* One input poll: guards a 7-argument g_65e80 call with *p->input_enabled == 1
 * and fills the six stack ints. */
#define POLL() do { \
    if (*p->input_enabled == 1) \
        g_65e80(1, &kb[5], &kb[4], &kb[3], &kb[2], &kb[1], &kb[0]); \
} while (0)

/* 0x1b7a0: per-tick input + state update.  Returns 1, or 0 when g_9940(p)
 * reports the player inactive. */
int t_1b79e(struct g25_player *p)
{
    int kb[6];
    int i, k, found;

    if (!g_9940(p)) {
        p->anim->cur_start = p->anim->idle_start;
        p->anim->cur_end = p->anim->idle_end;
        p->anim->cur_speed = p->anim->idle_speed;
        return 0;
    }
    if (p->reset_pending == 1) {
        g_16c60(p, 0, 0);
        p->reset_pending = 0;
    }
    if (p->dead_state == 3)
        return 1;
    if (p->state == 6)
        return 1;

    /* ---- 6 configured buttons, each OR of a polled override and defaults */
    {
        int a1, b1, c1, d1;
        if (*p->input_enabled == 1) {
            g_65e80(1, &kb[5], &kb[4], &kb[3], &kb[2], &kb[1], &kb[0]);
            if (kb[5] == 1) {
                a1 = 1;
                goto a1_default_done;
            }
        }
        a1 = g_851fc;
a1_default_done:
        POLL(); b1 = g_8517c;
        POLL(); c1 = g_851ec;
        POLL(); d1 = g_8516c;
        p->key_up = a1 | b1 | c1 | d1;
    }
    {
        int a2, b2, c2;
        if (*p->input_enabled == 1) {
            g_65e80(1, &kb[5], &kb[4], &kb[3], &kb[2], &kb[1], &kb[0]);
            if (kb[4] == 1) {
                a2 = 1;
                goto a2_default_done;
            }
        }
        a2 = g_85204;
a2_default_done:
        POLL(); b2 = g_85180;
        POLL(); c2 = g_85184;
        p->key_down = a2 | b2 | c2;
    }
    {
        int a3, b3;
        if (*p->input_enabled == 1) {
            g_65e80(1, &kb[5], &kb[4], &kb[3], &kb[2], &kb[1], &kb[0]);
            a3 = (kb[3] == 1) ? 1 : g_851ff;
        } else
            a3 = g_851ff;
        POLL(); b3 = g_8517f;
        p->key_left = a3 | b3;
    }
    {
        int a4, b4;
        if (*p->input_enabled == 1) {
            g_65e80(1, &kb[5], &kb[4], &kb[3], &kb[2], &kb[1], &kb[0]);
            a4 = (kb[2] == 1) ? 1 : g_85201;
        } else
            a4 = g_85201;
        POLL(); b4 = g_85181;
        p->key_right = a4 | b4;
    }
    {
        int a5, b5, c5;
        if (*p->input_enabled == 1) {
            g_65e80(1, &kb[5], &kb[4], &kb[3], &kb[2], &kb[1], &kb[0]);
            if (kb[1] == 1) {
                a5 = 1;
                goto a5_default_done;
            }
        }
        a5 = g_8516d;
a5_default_done:
        POLL(); b5 = g_8516a;
        POLL(); c5 = g_8515e;
        p->key_fire = a5 | b5 | c5;
    }
    {
        int a6, b6;
        if (*p->input_enabled == 1) {
            g_65e80(1, &kb[5], &kb[4], &kb[3], &kb[2], &kb[1], &kb[0]);
            a6 = (kb[0] == 1) ? 1 : g_851d1;
        } else
            a6 = g_851d1;
        if (*p->input_enabled == 1) {
            g_65e80(1, &kb[5], &kb[4], &kb[3], &kb[2], &kb[1], &kb[0]);
            b6 = (kb[0] == 1) ? 1 : g_85151;
        } else
            b6 = g_85151;
        p->key_alt = a6 | b6;
    }

    POLL(); p->key_kid = g_85150;
    p->any_dir = p->key_right | p->key_left | p->key_up | p->key_down;

    /* ---- pressed-edge bookkeeping for the four directions */
    if (p->key_alt == 1) {
        if (p->prev_key_alt == 0) {
            if (p->state == 1)
                p->alt_aim_ready = 1;
            else
                p->alt_aim_ready = 0;
        }
    }
    if (p->key_alt == 1 && p->prev_key_alt == 1 && p->alt_aim_ready == 1) {
        if (p->key_up == 1) {
            p->alt_up = 1;
            p->aim_dir = 0;
            p->aim_timer = 0;
            p->key_up = 0;
        }
        if (p->key_down == 1) {
            p->alt_down = 1;
            p->aim_dir = 1;
            p->aim_timer = 0;
            p->key_down = 0;
        }
        if (p->key_left == 1) {
            p->alt_left = 1;
            p->aim_dir = 2;
            p->aim_timer = 0;
            p->key_left = 0;
        }
        if (p->key_right == 1) {
            p->alt_right = 1;
            p->aim_dir = 3;
            p->aim_timer = 0;
            p->key_right = 0;
        }
    }
    if (p->key_alt == 0 && p->prev_key_alt == 1) {
        if (p->alt_aim_ready == 1 &&
            (p->alt_up == 1 || p->alt_down == 1 ||
             p->alt_left == 1 || p->alt_right == 1)) {
            p->cycle_weapon = 0;
            p->alt_right = 0;
            p->alt_left = 0;
            p->alt_down = 0;
            p->alt_up = 0;
        } else {
            p->cycle_weapon = 1;
        }
    }

    p->prev_key_alt = p->key_alt;
    if (p->aim_timer > 0x78)
        p->aim_dir = 4;
    else
        p->aim_timer = p->aim_timer + 1;

    /* ---- kid-mode callback arming on the key_kid flag */
    if (p->hud->state->locked == 0 &&
        p->key_kid == 1 && p->kid_mode == 0 && p->kid_toggle_armed == 0) {
        p->kid_timer = 0;
        p->kid_mode = 1;
        g_4be20(p->hud, g25_1b700_msg1);
        p->kid_toggle_armed = 0;
    }
    if (p->key_kid == 0 && p->kid_mode == 1)
        p->kid_toggle_armed = 1;
    if (p->key_kid == 0 && p->kid_mode == 0)
        p->kid_toggle_armed = 0;

    /* ---- four toggle handlers, each gated on the zero action_cooldown delay */
    if (g_98c0(p, 4) == 1 && p->action_cooldown == 0) {
        g_165f0(p, p->sfx->sfx_action4);
        p->action_cooldown = 0x96;
    }
    if (g_98c0(p, 5) == 1 && p->action_cooldown == 0) {
        g_165f0(p, p->sfx->sfx_action5);
        p->action_cooldown = 0x96;
    }
    if (g_98c0(p, 7) == 1 && p->action_cooldown == 0) {
        g_165f0(p, p->sfx->sfx_action7);
        p->action_cooldown = 0x96;
    }
    if (g_98c0(p, 6) == 1 && p->action_cooldown == 0) {
        g_165f0(p, p->sfx->sfx_action6);
        p->action_cooldown = 0x96;
    }
    if (p->action_cooldown > 0)
        p->action_cooldown = p->action_cooldown - 1;

    /* ---- kid_mode vs normal direction dispatch */
    if (p->kid_mode == 1) {
        if (p->kid_timer > 0x12b ||
            (p->kid_toggle_armed == 1 && p->key_kid == 1)) {
            if ((unsigned int)p->state - 1 <= 1) {
                p->kid_mode = 0;
                p->kid_dir = 4;
                g_4be20(p->hud, (const char *)0x1b420);
                goto L096;
            }
        }
        p->kid_timer = p->kid_timer + 1;
L096:
        if (p->kid_dir == 4) {
            if (p->key_up == 1 && p->key_down == 0)
                p->kid_dir = 0;
            if (p->key_down == 1 && p->key_up == 0)
                p->kid_dir = 1;
            if (p->key_left == 1 && p->key_right == 0)
                p->kid_dir = 2;
            if (p->key_right == 1 && p->key_left == 0)
                p->kid_dir = 3;
        } else {
            g_1b430(p);
        }
    } else {
        /* ---- crouch start/stop: key_down opens, otherwise is_crouching closes */
        if (p->key_down == 1 && (unsigned int)p->state - 1 <= 1) {
            p->anim->cur_start = p->anim->crouch_start;
            p->anim->cur_end = p->anim->crouch_end;
            p->anim->cur_speed = p->anim->crouch_speed;
            p->anim_frame = 0;
            p->anim_active = 1;
            p->anim_delay = p->anim->frame_data[p->anim->cur_start];
            p->state = 1;
            p->is_crouching = 1;
            p->crouch_offset = 8;
        } else if (p->is_crouching == 1) {
            p->is_crouching = 0;
            p->crouch_offset = 0;
            p->anim->cur_start = p->anim->idle_start;
            p->anim->cur_end = p->anim->idle_end;
            p->anim->cur_speed = p->anim->idle_speed;
            p->anim_frame = 0;
            p->anim_active = 1;
            p->anim_delay = p->anim->frame_data[p->anim->cur_start];
        }

        if (p->key_up == 1 && p->key_down == 0)
            g_12a70(p);
        else if (p->state == 3)
            p->state = 4;

        if (p->key_left == 1 && p->key_right == 0 && p->key_down == 0) {
            if (p->invert_facing == 0)
                p->facing = 0;
            else
                p->facing = 3;
            g_a790(p);
        }
        if (p->key_right == 1 && p->key_left == 0 && p->key_down == 0) {
            if (p->invert_facing == 0)
                p->facing = 3;
            else
                p->facing = 0;
            g_a790(p);
        }
    }

    /* ---- weapon slot cursor and fire selection */
    if (p->slot_ammo[p->cur_slot] == 0)
        p->cur_slot = 0;
    if (p->key_fire == 1) {
        p->weapon_id = p->slot_weapon[p->cur_slot];
        p->weapon_param1 = p->slot_param1[p->cur_slot];
        p->weapon_param2 = p->slot_param2[p->cur_slot];
        p->active_icon = (unsigned short)p->slot_icon[p->cur_slot];
        if (g_15240(p) == 1) {
            if (p->slot_ammo[p->cur_slot] != -1)
                p->slot_ammo[p->cur_slot] = p->slot_ammo[p->cur_slot] - 1;
        }
    }
    if (p->cycle_weapon == 1) {
        p->cycle_weapon = 0;
        g_165f0(p, p->sfx->sfx_select);
        if (++p->cur_slot >= p->slot_count)
            p->cur_slot = 0;
        while (p->slot_ammo[p->cur_slot] == 0) {
            if (++p->cur_slot >= p->slot_count)
                p->cur_slot = 0;
        }
        p->active_icon = (unsigned short)p->slot_icon[p->cur_slot];
        p->display_icon = p->active_icon;
        p->weapon_id = p->slot_weapon[p->cur_slot];
    }

    /* ---- hotkey jump: the first matching weapon slot wins the cursor, but
     * every matching slot still fires the 0x165f0 handler */
    k = 0x6a;
    POLL(); if (g_85136 == 1) k = 0x13;
    POLL(); if (g_85137 == 1) k = 0x45;
    POLL(); if (g_85138 == 1) k = 0x3b;
    POLL(); if (g_85139 == 1) k = 0x56;
    POLL(); if (g_8513a == 1) k = 0x26;
    POLL(); if (g_8513b == 1) k = 0x58;
    POLL(); if (g_8513c == 1) k = 0x53;
    POLL(); if (g_8513d == 1) k = 0x4d;
    POLL(); if (g_8513e == 1) k = 0x11;
    if (k != 0x6a && p->weapon_id != k) {
        found = 0;
        for (i = 0; i < p->slot_count; i++) {
            if (p->slot_weapon[i] == k && p->slot_ammo[i] != 0) {
                g_165f0(p, p->sfx->sfx_select);
                found = 1;
                p->cur_slot = i;
                p->active_icon = (unsigned short)p->slot_icon[i];
                p->display_icon = p->active_icon;
                p->weapon_id = p->slot_weapon[p->cur_slot];
            }
        }
        if (!found)
            g_4be20(p->hud, g25_1b700_msg2);
    }

    k = 0x6a;
    POLL(); if (g_85153 == 1) k = 0x4d;
    POLL(); if (g_85146 == 1) k = 0x11;
    if (k != 0x6a) {
        found = 0;
        for (i = 0; i < p->slot_count; i++) {
            if (p->slot_weapon[i] == k && p->slot_ammo[i] != 0) {
                found = 1;
                p->weapon_id = p->slot_weapon[i];
                p->weapon_param1 = p->slot_param1[i];
                p->weapon_param2 = p->slot_param2[i];
                p->active_icon = (unsigned short)p->slot_icon[i];
                if (g_15240(p) == 1) {
                    if (p->slot_ammo[i] != -1)
                        p->slot_ammo[i] = p->slot_ammo[i] - 1;
                }
                p->weapon_id = p->slot_weapon[p->cur_slot];
                p->weapon_param1 = p->slot_param1[p->cur_slot];
                p->weapon_param2 = p->slot_param2[p->cur_slot];
            }
        }
        if (!found)
            g_4be20(p->hud, g25_1b700_msg2);
    }

    /* ---- final state clamp + per-mode tail calls */
    if ((p->kid_mode == 0 || (p->kid_mode == 1 && p->kid_dir == 4)) &&
        p->state == 2 &&
        (p->any_dir == 0 ||
         (p->key_right == 1 && p->key_left == 1)))
        p->state = 1;

    if (p->state == 4)
        g_11b60(p);
    if (p->state == 1)
        g_fb10(p);
    g_9e60(p);
    return 1;
}
