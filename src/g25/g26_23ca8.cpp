#define RAND_12C() ((g_8512c <= 0x3fff) ? g_7512c[g_8512c++] : (g_8512c = 0, g_7512c[0]))

extern "C" {
extern int g_8512c;
extern int g_7512c[];
}

struct Arr {
    signed char v[50][18];
};

struct S {
    char pad0[0x2c4];
    int f2c4[11];
    int f2f0[7];
    char pad1[0x310 - 0x30c];
    Arr b310;
    Arr b694;
};

extern "C" void t_23ca8(S *p)
{
    int i, j;

    for (i = 0; i <= 0x31; i++) {
        for (j = 0; j <= 0xa; j++) {
            signed char r = RAND_12C() % (p->f2c4[j] + p->f2c4[j]);
            if (p->f2c4[j] <= r)
                ((signed char *)p + i * 0x12)[0x310 + j] = -1;
            else
                ((signed char *)p + i * 0x12)[0x310 + j] = r;
        }
        for (j = 0; j <= 6; j++) {
            signed char r = RAND_12C() % (p->f2f0[j] + 1);
            if (p->f2f0[j] <= r)
                ((signed char *)p + i * 0x12)[0x31b + j] = -1;
            else
                ((signed char *)p + i * 0x12)[0x31b + j] = r;
        }
    }
    p->b694 = p->b310;
}
