#include <string.h>

extern void g_1740(void *, void *, int);
extern void *g_6634c(int);
extern int g_8530c;
extern char g_85310[];
extern const char g_60694[];
extern const char g_60699[];
extern const char g_5fe1e[];

int t_606b0(void *a0, void *b)
{
    char buf[0x100];
    char s1[5];
    char s2[5];
    char s3[5];
    char s4[5];
    unsigned int sz1;
    unsigned int sz2;
    short w1, w2, w3, w4;
    int *ip = (int *)a0;

    g_1740(b, s1, 4);
    s1[4] = 0;
    g_1740(b, &sz1, 4);
    g_1740(b, s2, 4);
    s2[4] = 0;
    if (memcmp(s2, g_60694, 5) != 0) {
        memcpy(g_85310, g_60699, 23);
        return 0;
    }
    g_1740(b, s3, 4);
    s3[4] = 0;
    g_1740(b, &sz2, 4);
    if (sz2 > 0xf0)
        sz2 = 0xf0;
    g_1740(b, &w1, 2);
    g_1740(b, &w2, 2);
    g_1740(b, &w3, 2);
    g_1740(b, &w4, 2);
    g_1740(b, buf, sz2 - 8);
    g_1740(b, s4, 4);
    s4[4] = 0;
    g_1740(b, ip + 1, 4);
    g_8530c += ip[1] + 1;
    ip[0] = (int)g_6634c(ip[1] + 1);
    if (ip[0]) {
        g_1740(b, (void *)ip[0], ip[1]);
        return 1;
    }
    memcpy(g_85310, g_5fe1e, 15);
    return 0;
}

const char t_60852[] = "Error reading file!\0Seek error!\0Tell error!";
