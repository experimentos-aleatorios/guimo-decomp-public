/* EXTRA_FLAGS: -ffast-math */
/* row 0x5d0e0 : reconstruction */

int g_6a1cc(void);
int g_68590(void);
int g_683ac(int);
int g_683d0(int);
int g_68bb0(const char *, ...);
int g_69ff4(int);
int g_6a210(int);
int g_6a284(int);
int g_687e4(void);
int g_68784(void);
int g_6a2ac(int);
int g_6a0c4(int);
int g_674ac(const char *, const char *);
int g_65bf0(int);
int g_6616c(int);
int g_65368(void);
void g_693c4(int) __attribute__((noreturn));
int g_667c0(int);
int g_5160c(int);
int g_53fcc(int);
int g_58ebc(int, int);
int g_6631c(void);
int g_3930(int);
int g_6a050(void);
int g_6a2e0(void);
int g_65208(void);

double sin(double);
double cos(double);
unsigned int strlen(const char *);

extern char **g_732a4;
extern int g_732a8;
extern int g_7329c;
extern short g_8b27a;
extern short g_732a0;
extern double g_732ac[];
extern double g_73dec[];
extern int g_8512c;
extern int g_85130;
extern int g_7512c[];
extern char g_74a2c[], g_74a30[], g_74a34[];
extern char g_74d2c[], g_74d30[], g_74d34[];
extern char g_74c2c[], g_74c30[], g_74c34[], g_74c38[];
extern char g_7492c[], g_74930[], g_74934[];
extern char g_7502c[], g_75030[], g_75034[], g_75038[];
extern char g_74b2c[], g_74b30[], g_74b34[];
extern char g_74e2c[], g_74e30[], g_74e34[], g_74e36[];
extern char g_74f2c[], g_74f30[], g_74f34[], g_74f36[];

extern const char g_5d041[];
extern const char g_5d0b4[];
extern const char g_5d0c0[];
extern const char g_5d0c9[];
extern const char g_5cf5c[];
extern const char g_5cf61[];
extern const char g_5cf68[];

extern const double g_5d0d4;
extern const char g_5d058[];

struct MsgTable {
    const char *s[2][11];
};
extern const struct MsgTable g_5cf04;

static inline void fatal_error(int err)
{
    struct MsgTable msg = g_5cf04;
    if (err == 0)
        err = 1;
    g_683ac(7);
    g_683d0(0);
    g_68590();
    g_683ac(0xe);
    g_68bb0(g_5cf5c, msg.s[g_7329c][0]);
    g_683ac(9);
    g_68bb0(g_5cf61, msg.s[g_7329c][err]);
    g_683ac(0xc);
    g_68bb0(g_5cf68, msg.s[g_7329c][8]);
    g_693c4(1);
}

int t_5d0e0(int argc, char **argv)
{
    int i;
    int haveA, haveB;
    int p, h;

    g_6a1cc();
    g_68590();
    g_683ac(0xe);
    g_683d0(0);
    g_68bb0(g_5d041);
    g_683ac(7);
    g_683d0(0);
    g_69ff4(0);
    g_6a210(1);
    g_6a284(0);

    while (g_687e4())
        g_68784();

    g_6a0c4(g_6a2ac(0));

    g_732a4 = argv;
    g_732a8 = argc;
    g_7329c = 1;
    g_732a0 = g_8b27a;

    {
        int j;
        for (j = 0; j <= 0x167; j++) {
            g_732ac[j] = sin((double)j * g_5d0d4);
            g_73dec[j] = cos((double)j * g_5d0d4);
        }
    }

    *(int *)g_74a2c = *(const int *)g_5d058;
    *(int *)g_74a30 = *(const int *)(g_5d058 + 4);
    *(int *)g_74a34 = *(const int *)(g_5d058 + 8);
    *(int *)g_74d2c = *(const int *)(g_5d058 + 0xc);
    *(int *)g_74d30 = *(const int *)(g_5d058 + 0x10);
    *(short *)g_74d34 = *(const short *)(g_5d058 + 0x14);
    *(int *)g_74c2c = *(const int *)(g_5d058 + 0x16);
    *(int *)g_74c30 = *(const int *)(g_5d058 + 0x1a);
    *(int *)g_74c34 = *(const int *)(g_5d058 + 0x1e);
    *(char *)g_74c38 = *(const char *)(g_5d058 + 0x22);
    *(int *)g_7492c = *(const int *)(g_5d058 + 0x23);
    *(int *)g_74930 = *(const int *)(g_5d058 + 0x27);
    *(short *)g_74934 = *(const short *)(g_5d058 + 0x2b);
    *(int *)g_7502c = *(const int *)(g_5d058 + 0x2d);
    *(int *)g_75030 = *(const int *)(g_5d058 + 0x31);
    *(int *)g_75034 = *(const int *)(g_5d058 + 0x35);
    *(char *)g_75038 = *(const char *)(g_5d058 + 0x39);
    *(int *)g_74b2c = *(const int *)(g_5d058 + 0x3a);
    *(int *)g_74b30 = *(const int *)(g_5d058 + 0x3e);
    *(int *)g_74b34 = *(const int *)(g_5d058 + 0x42);
    *(int *)g_74e2c = *(const int *)(g_5d058 + 0x46);
    *(int *)g_74e30 = *(const int *)(g_5d058 + 0x4a);
    *(short *)g_74e34 = *(const short *)(g_5d058 + 0x4e);
    *(char *)g_74e36 = *(const char *)(g_5d058 + 0x50);
    *(int *)g_74f2c = *(const int *)(g_5d058 + 0x51);
    *(int *)g_74f30 = *(const int *)(g_5d058 + 0x55);
    *(short *)g_74f34 = *(const short *)(g_5d058 + 0x59);
    *(char *)g_74f36 = *(const char *)(g_5d058 + 0x5b);

    for (i = 0; i < strlen(g_74a2c); i++)
        g_74a2c[i]++;
    for (i = 0; i < strlen(g_74f2c); i++)
        g_74f2c[i]++;
    for (i = 0; i < strlen(g_74b2c); i++)
        g_74b2c[i]--;
    for (i = 0; i < strlen(g_74c2c); i++)
        g_74c2c[i]++;
    for (i = 0; i < strlen(g_74d2c); i++)
        g_74d2c[i]--;
    for (i = 0; i < strlen(g_7492c); i++)
        g_7492c[i]++;
    for (i = 0; i < strlen(g_74e2c); i++)
        g_74e2c[i]++;
    for (i = 0; i < strlen(g_7502c); i++)
        g_7502c[i]++;

    for (i = 0; i <= 0x3fff; i++)
        g_7512c[i] = g_6a050() % 0xfffffff;
    g_8512c = 0;
    g_6a2e0();
    g_65208();
    g_85130 = 0;

    haveA = 1;
    haveB = 1;
    for (i = 1; i < g_732a8; i++) {
        if (!g_674ac(g_732a4[i], g_5d0b4))
            haveA = 0;
        if (!g_674ac(g_732a4[i], g_5d0c0))
            haveB = 0;
        if (!g_674ac(g_732a4[i], g_5d0c9))
            g_85130 = 1;
    }
    if (haveA == 1)
        g_65bf0(1);
    if (haveB == 1) {
        if (g_85130 == 0) {
            if (g_6616c(0x578) == 0) {
                g_65368();
                fatal_error(4);
            }
        } else {
            if (g_6616c(0x3e8) == 0) {
                g_65368();
                fatal_error(4);
            }
        }
    }

    p = g_5160c(g_667c0(0x7cbc));
    h = g_53fcc(p);
    if (h != 1) {
        if (p != 0)
            g_58ebc(p, 3);
        g_65368();
        if (haveB == 1)
            g_6631c();
        g_3930(p + 4);
        fatal_error(h);
    }
    if (p != 0)
        g_58ebc(p, 3);
    g_65368();
    if (haveB == 1)
        g_6631c();

    while (g_687e4())
        g_68784();

    g_683ac(7);
    g_683d0(0);
    g_693c4(0);
}
