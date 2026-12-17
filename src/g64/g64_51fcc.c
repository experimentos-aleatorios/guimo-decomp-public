/* Row 0x51fcc (640-B slice 0x51fcc..0x5224c, object G64_71BD.O, carrier src/g64/g64.c).
 * Genuine readable C (cc1, default --tu g64 flags, no EXTRA_FLAGS).
 *
 * Waits up to `secs * 1000` timer ticks (`g_65438` resets the timer, `g_65448`
 * reads elapsed ticks).  When `allow_skip == 1`, polls joystick (`g_65e80`
 * when `*(int *)(ctx + 0x4e6c) == 1`) and keyboard flags each iteration:
 *   - button/fire (`m4` / `g_8516d` / `g_85150`) -> return 0
 *   - right (`m3` / `g_85201` / `g_85181`)       -> return 2
 *   - left  (`m2` / `g_851ff` / `g_8517f`)       -> return 3
 *   - Esc   (`g_85135`)                          -> return 1
 * Returns 0 on timeout.
 */

extern void g_9734(void *);
extern void g_65438(void);
extern unsigned int g_65448(void);
extern void g_65e80(int, int *, int *, int *, int *, int *, int *);

extern unsigned char g_8516d;
extern unsigned char g_85150;
extern unsigned char g_85201;
extern unsigned char g_85181;
extern unsigned char g_851ff;
extern unsigned char g_8517f;
extern unsigned char g_85135;

int t_51fcc(char *ctx, int secs, int allow_skip)
{
    int m0, m1, m2, m3, m4, m5;
    unsigned int limit;
    int v;

    limit = (unsigned int)(secs * 1000);
    g_9734(ctx + 0x4e6c);
    g_65438();

    do {
        if (allow_skip == 1) {
            {
                unsigned char bl1 = 0;
                if (*(int *)(ctx + 0x4e6c) == 1 &&
                    (g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5), m4 == 1))
                    v = 1;
                else
                    v = g_8516d;
                if (v == 1 ||
                    ((*(int *)(ctx + 0x4e6c) == 1 &&
                      (g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5), 0)) ||
                     g_85150 == 1))
                    bl1 = 1;
                if (bl1)
                    return 0;
            }
            {
                unsigned char bl2 = 0;
                if (*(int *)(ctx + 0x4e6c) == 1 &&
                    (g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5), m3 == 1))
                    v = 1;
                else
                    v = g_85201;
                if (v == 1 ||
                    ((*(int *)(ctx + 0x4e6c) == 1 &&
                      (g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5), 0)) ||
                     g_85181 == 1))
                    bl2 = 1;
                if (bl2)
                    return 2;
            }
            {
                unsigned char bl3 = 0;
                if (*(int *)(ctx + 0x4e6c) == 1 &&
                    (g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5), m2 == 1))
                    v = 1;
                else
                    v = g_851ff;
                if (v == 1 ||
                    ((*(int *)(ctx + 0x4e6c) == 1 &&
                      (g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5), 0)) ||
                     g_8517f == 1))
                    bl3 = 1;
                if (bl3)
                    return 3;
            }

            if (*(int *)(ctx + 0x4e6c) == 1)
                g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
            if (g_85135 == 1)
                return 1;
        }
    } while (g_65448() <= limit);

    return 0;
}

__asm__(".align 4");
