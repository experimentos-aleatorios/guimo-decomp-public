extern unsigned char g_85143;

struct Surface {
    unsigned char pad_000[0x008];
    unsigned char *pixels;
    unsigned char pad_00c[0x600];
    int stride;
    unsigned char pad_610[0x018];
    unsigned short minimap_w;
    unsigned short minimap_h;
    unsigned char pad_62c[0x03c];
    short clip_x0;
    short clip_y0;
    short clip_x1;
    short clip_y1;
};

struct EntityType {
    unsigned char pad_00[0x20];
    int kind;
};

struct MapEntity {
    MapEntity *next;
    unsigned int min_x;
    unsigned int min_y;
    unsigned int max_x;
    unsigned int max_y;
    EntityType *type;
};

struct GameContext {
    unsigned char pad_00000[0x1e930];
    int player_icon_sprites[6];
    unsigned char pad_1e948[0x00c44];
    MapEntity *player_entity;
    MapEntity *cur_entity;
    MapEntity *entity_list_head;
    unsigned char pad_1f598[0x000bc];
    int minimap_slide_y;
    int blink_tick;
    int icon_frame;
    unsigned char pad_1f660[0x00138];
    int *status_flag;
    unsigned char pad_1f79c[0x00004];
    Surface screen;
    unsigned char pad_1fe10[0x07704];
    int minimap_enabled;
    int minimap_bg_sprite;
};

extern "C" int g_652c(Surface *, int, int, int, int, int);
extern "C" void g_65e80(int, int *, int *, int *, int *, int *, int *);

static inline void put_px(Surface *surface, int px, int py, unsigned char color)
{
    if (px >= surface->clip_x0 && px <= surface->clip_x1 &&
        py >= surface->clip_y0 && py <= surface->clip_y1) {
        int rx = (surface->clip_x0 & 0xf) + px - surface->clip_x0;
        int ry = ((surface->clip_y0 & 0xf) + py - surface->clip_y0) * surface->stride;
        *(surface->pixels + rx + ry) = color;
    }
}

extern "C" void t_4a9f0(GameContext *ctx, int should_draw)
{
    int query_a, query_b, query_c, query_d, query_e, query_f;
    int map_x, map_y;
    int ent_x0, ent_y0, ent_x1, ent_y1;
    int x, y, color;

    if (ctx->minimap_enabled == 0)
        return;

    if (*ctx->status_flag == 1)
        g_65e80(1, &query_a, &query_b, &query_c, &query_d, &query_e, &query_f);

    if (g_85143 == 1) {
        if (ctx->minimap_slide_y + 8 < (int)ctx->screen.minimap_h)
            ctx->minimap_slide_y += 8;
        else
            ctx->minimap_slide_y = ctx->screen.minimap_h;
    } else {
        if (ctx->minimap_slide_y - 8 > 0) {
            ctx->minimap_slide_y -= 8;
        } else {
            ctx->minimap_slide_y = 0;
            ctx->blink_tick = 0;
            return;
        }
    }

    if (!should_draw)
        return;

    map_x = ctx->screen.clip_x0 + ((0x140 - ctx->screen.minimap_w) >> 1);
    {
        int top_y = ctx->screen.clip_y0;
        int offset_y = ctx->minimap_slide_y - 0xc0;
        map_y = top_y - offset_y;
    }

    g_652c(&ctx->screen, ctx->minimap_bg_sprite, map_x, map_y, 0, 0);

    if (ctx->blink_tick++ == 2) {
        ctx->blink_tick = 0;
        if (ctx->icon_frame++ == 5)
            ctx->icon_frame = 0;
    }

    ctx->cur_entity = ctx->entity_list_head;

    while (ctx->cur_entity != 0) {
        MapEntity *ent = ctx->cur_entity;

        ent_x0 = ent->min_x >> 11;
        ent_y0 = ent->min_y >> 11;
        ent_x1 = ent->max_x >> 11;
        ent_y1 = ent->max_y >> 11;
        color = -1;

        switch (ent->type->kind) {
        case 0:
            color = 0;
            if ((ctx->blink_tick & 1) == 0)
                color = 0xe;
            break;
        case 5:
            color = 0xb;
            break;
        case 6:
        case 7:
        case 8:
            color = 7;
            if ((ctx->blink_tick & 1) == 0)
                color = 0xf;
            break;
        case 1:
            color = 9;
            break;
        case 9:
            color = 8;
            break;
        case 2:
            color = 7;
            break;
        case 3:
            color = 0xc;
            break;
        }

        if (color != -1) {
            for (x = ent_x0; x <= ent_x1; x++) {
                for (y = ent_y0; y <= ent_y1; y++) {
                    put_px(&ctx->screen, map_x + x, map_y + y, color);
                }
            }
        }

        if (ctx->cur_entity == ctx->player_entity) {
            g_652c(&ctx->screen, ctx->player_icon_sprites[ctx->icon_frame],
                   map_x + ent_x0 - 2, map_y + ent_y0 - 1, 0, 0);

            ent_x0 -= 0x32;
            ent_y0 -= 0x25;
            ent_x1 += 0x32;
            ent_y1 += 0x25;
            if (ent_x0 < 0) {
                ent_x1 -= ent_x0;
                ent_x0 = 0;
            }
            if (ent_x1 >= (int)ctx->screen.minimap_w) {
                ent_x0 -= ent_x1 - ctx->screen.minimap_w;
                ent_x1 = ctx->screen.minimap_w - 1;
            }
            if (ent_y0 < 0) {
                ent_y1 -= ent_y0;
                ent_y0 = 0;
            }
            if (ent_y1 >= (int)ctx->screen.minimap_h) {
                ent_y0 -= ent_y1 - ctx->screen.minimap_h;
                ent_y1 = ctx->screen.minimap_h - 1;
            }
            ent_x0 += map_x;
            ent_y0 += map_y;
            ent_x1 += map_x;
            ent_y1 += map_y;

            for (x = ent_x0; x <= ent_x1; x += 2) {
                put_px(&ctx->screen, x, ent_y0, 8);
                put_px(&ctx->screen, x, ent_y1, 8);
            }

            for (y = ent_y0; y <= ent_y1; y += 2) {
                put_px(&ctx->screen, ent_x0, y, 8);
                put_px(&ctx->screen, ent_x1, y, 8);
            }
        }

        ctx->cur_entity = ctx->cur_entity->next;
    }
}
