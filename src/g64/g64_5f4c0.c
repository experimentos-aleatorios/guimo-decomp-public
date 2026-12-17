typedef struct {
    char *data;
    int length;
    int f8;
    int fc;
    int left_vol;
    int right_vol;
    void (*callback)(void);
} sb_sample;

typedef struct {
    sb_sample *e;
    int pos;
    int len;
} sb_slot;

extern sb_slot g_853a0[];
extern int g_85460;

void t_5f4c0(sb_sample *s)
{
    int i;
    if (s) {
        if (g_85460 > 15) {
            g_85460--;
            for (i = 0; i < g_85460; i++) {
                g_853a0[i] = g_853a0[i + 1];
            }
        }
        g_853a0[g_85460].pos = 0;
        g_853a0[g_85460].len = s->length;
        g_853a0[g_85460].e = s;
        g_85460++;
    }
}

__asm__(".align 4");
