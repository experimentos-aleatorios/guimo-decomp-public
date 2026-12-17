struct title_ctx {
    unsigned char pad_0000[0x0004];
    unsigned char screen[0x4e68];
    int joy_enabled;
    unsigned char pad_4e70[0x0db0];
    int anim_sprites[11];
    int logo_sprite;
    unsigned char pad_5c50[0x0674];
    unsigned char palette[1];
};

extern void *g_3a10(void *, void *);
extern void *g_9734(void *);
extern void *g_3890(void *, int);
extern void *g_42a0(void *, int, int, int, int, int);
extern void *g_41d0(void *);
extern void *g_4550(void *, int);
extern void *g_65e80(int, ...);

extern unsigned char g_8516d;
extern unsigned char g_85150;
extern unsigned char g_85135;

#define POLL_CONFIRM(ctx) \
    ((ctx)->joy_enabled == 1 \
        ? (g_65e80(1, &joy0, &joy1, &joy2, &joy3, &joy_btn, &joy5), \
           (joy_btn == 1 ? 1 : (int)g_8516d)) \
        : (int)g_8516d)

#define POLL_KEY(ctx, key) \
    (((ctx)->joy_enabled == 1 \
        ? (void)g_65e80(1, &joy0, &joy1, &joy2, &joy3, &joy_btn, &joy5) \
        : (void)0), \
     (key))

int t_522bc(struct title_ctx *ctx, char *unused)
{
    int anim_tick;
    int done;
    int frame_count;
    int cancelled;
    unsigned char skip_pressed;
    unsigned char key_held;
    int joy0, joy1, joy2, joy3, joy_btn, joy5;
    int logo_y = 0xf0;
    int anim_frame = 0;
    int confirm_key;

    anim_tick = 0;
    done = 0;
    frame_count = 0;
    cancelled = 0;

    g_3a10(ctx->screen, ctx->palette);
    g_9734(&ctx->joy_enabled);

    for (;;) {
        g_3890(ctx->screen, 0);
        g_42a0(ctx->screen, ctx->logo_sprite, 0xc, logo_y, 0, 0);
        g_42a0(ctx->screen, ctx->anim_sprites[anim_frame], 0x7d, logo_y - 0x24,
               0, 0);
        g_41d0(ctx->screen);

        if (logo_y > 0x32) {
            int step = (logo_y - 0x32) / 0x1c;
            if (step > 0)
                logo_y -= step;
            else
                logo_y--;
        }

        if (anim_tick == 4) {
            anim_tick = 0;
            anim_frame++;
            if (anim_frame > 0xa)
                anim_frame = 0;
        } else {
            anim_tick++;
        }

        skip_pressed = 0;
        confirm_key = POLL_CONFIRM(ctx);
        if (confirm_key == 1 || POLL_KEY(ctx, g_85150) == 1)
            skip_pressed = 1;
        if (skip_pressed)
            done = 1;
        if (POLL_KEY(ctx, g_85135) == 1) {
            done = 1;
            cancelled = 1;
        }
        if (frame_count > 0x3e8)
            break;
        frame_count++;
        if (done == 0)
            continue;
        break;
    }

    do {
        key_held = 0;
        confirm_key = POLL_CONFIRM(ctx);
        if (confirm_key == 1 ||
            POLL_KEY(ctx, g_85150) == 1 ||
            POLL_KEY(ctx, g_85135) == 1)
            key_held = 1;
    } while (key_held);

    g_4550(ctx->screen, 1);
    g_3890(ctx->screen, 0);
    g_41d0(ctx->screen);
    g_9734(&ctx->joy_enabled);
    return cancelled;
}
