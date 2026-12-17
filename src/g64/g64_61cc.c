/* EXTRA_FLAGS: -fno-omit-frame-pointer */
typedef struct {
    char pad0000[0x0628];
    unsigned short map_w;
    unsigned short map_h;
    char pad062c[0x0660 - 0x062c];
    int cam_x_fp;
    int cam_y_fp;
    short cam_x;
    short cam_y;
    short cam_x2;
    short cam_y2;
} S61cc;

void t_61cc(S61cc *p, int x, int y)
{
    if (x > ((int)p->map_w << 11) - 40960)
        x = ((int)p->map_w << 11) - 40960;
    if (y > ((int)p->map_h << 11) - 24576)
        y = ((int)p->map_h << 11) - 24576;
    if (x < 0)
        x = 0;
    if (y < 0)
        y = 0;
    p->cam_x_fp = x;
    p->cam_y_fp = y;
    p->cam_x = p->cam_x_fp >> 7;
    p->cam_y = p->cam_y_fp >> 7;
    p->cam_x2 = p->cam_x + 319;
    p->cam_y2 = p->cam_y + 191;
}

__asm__(".align 2");
