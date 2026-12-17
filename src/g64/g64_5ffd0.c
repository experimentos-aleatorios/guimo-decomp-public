#include <string.h>

extern char *g_85350;
extern char *g_85354;
extern char *g_85358;
extern char g_85310[];
extern int g_8539c;
extern int g_85460;
extern int g_85464;
extern const char g_5fe1e[];
extern const char g_5fdfb[];

extern char *g_6a4fc(int size);
extern int g_67c3c(void *addr, int size);

int t_5ffd0(void)
{
    g_85350 = g_6a4fc(0x180);
    if (g_85350 == 0) {
        memcpy(g_85310, g_5fe1e, 15);
        return 1;
    }
    g_85354 = g_85350 + 0xc0;
    g_85358 = g_85350 + 0x120;
    if (g_67c3c(g_85350, 0x180) != 0) {
        memcpy(g_85310, g_5fdfb, 35);
        return 1;
    }
    g_8539c = 0;
    g_85460 = 0;
    g_85464 = 0;
    return 0;
}
