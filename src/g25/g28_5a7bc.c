/* row 0x5a7bc -- 2175 B slice, src/g25/g28.c (G28_63C6.O) */
#include <string.h>

typedef struct FIOENT {
    unsigned int ofs;
    char name[16];
    unsigned int end;
} FIOENT;

extern void *g_667c0(int);
extern void *g_1550(void *);
extern void g_3890(void *, int);
extern void g_41d0(void *);
extern void g_42a0(void *, void *, int, int, int, int);
extern void g_3a10(void *, void *);
extern void g_4770(void *);
extern int g_6810c(char *, const char *);
extern int g_67bfc(char *, const char *, ...);
extern int g_674ac(const char *, const char *);
extern int g_2870(void *, const char *);
extern void *g_667b0(int);
extern void g_1640(void *);
extern void g_2f60(void *, int);
extern int g_1f60(void *, const char *, void *, int, int);
extern int g_2fc0(void *, const char *, const char *, void *, int);
extern void g_6679c(void *);
extern int g_2e30(void *, const char *, void *, int, int, int);
extern int g_1580(void *, const char *);
extern void g_4630(void *, int);
extern void g_4550(void *, int);
extern void g_6a0dc(const char *);

extern const char g_5a79c[];
extern const char g_5a7a7[];
extern const char g_5a7ae[];
extern const char g_4c2bc[];
extern const char g_57c04[];
extern const char g_74a2c[];
extern const char g_74d2c[];
extern const char g_74e2c[];

#define I(o)   (*(int *)(p + (o)))
#define A(o)   ((char *)(p + (o)))

static inline void draw_text(char *ctx, const char *s, int x, int y)
{
    unsigned int i;
    int w = 0;

    if (x < 0) {
        for (i = 0; i < strlen(s); i++)
            w += **(unsigned short **)(ctx + 0x5808 + s[i] * 4);
        x = (320 - w) >> 1;
    }
    for (i = 0; i < strlen(s); i++) {
        g_42a0(ctx + 4, *(void **)(ctx + 0x5808 + s[i] * 4), x, y, 0, 0);
        x += **(unsigned short **)(ctx + 0x5808 + s[i] * 4) + 1;
    }
}

int t_5a7bc(char *p)
{
    char line[0x100];
    char sbuf[0x100];
    FIOENT *f;
    int i;
    int cnt;
    int pct;
    int done;

    f = (FIOENT *)g_1550(g_667c0(0x4848));
    pct = 0;
    cnt = 0;

    g_3890(A(4), 0);
    g_41d0(A(4));
    g_3a10(A(4), A(0x6ec4));
    g_4770(A(4));

    memcpy(sbuf, g_5a79c, 11);
    for (i = 0; i < strlen(sbuf); i++)
        sbuf[i]++;
    g_6810c(sbuf, g_4c2bc);

    g_3890(A(4), 0);
    g_67bfc(line, g_5a7a7, sbuf, pct);
    draw_text(p, line, -1, 0x55);
    g_41d0(A(4));
    g_4630(A(4), 1);

    if (g_1580(f, g_74a2c) != 1) {
        if (f)
            g_2f60(f, 3);
        return 10;
    }

    for (i = 0; i <= 0x2ff; i++) {
        char ok = 0;
        if (g_674ac(f[i].name, g_57c04) != 0 &&
            g_674ac(f[i].name, g_5a7ae) != 0)
            ok = 1;
        if (ok)
            cnt++;
    }

    i = 0;
    done = 0;
    for (;;) {
        char ok;
        if (i > 0x2ff)
            break;

        pct = (done * 100) / cnt;
        g_3890(A(4), 0);
        g_67bfc(line, g_5a7a7, sbuf, pct);
        draw_text(p, line, -1, 0x55);
        g_41d0(A(4));

        ok = 0;
        if (g_674ac(f[i].name, g_57c04) != 0 &&
            g_674ac(f[i].name, g_5a7ae) != 0)
            ok = 1;
        if (ok) {
            int sz;
            void *buf;

            done++;
            sz = g_2870(f, f[i].name);
            buf = g_667b0(sz);
            if (buf == 0) {
                g_1640(f);
                if (f)
                    g_2f60(f, 3);
                return 4;
            }
            if (g_1f60(f, f[i].name, buf, 0, sz) != 1) {
                g_1640(f);
                if (f)
                    g_2f60(f, 3);
                return 10;
            }
            if (g_2fc0(A(0x624), g_74d2c, f[i].name, buf, sz) != 1) {
                g_1640(f);
                if (f)
                    g_2f60(f, 3);
                return 10;
            }
            g_6679c(buf);
        }
        i++;
    }

    g_3890(A(4), 0);
    g_67bfc(line, g_5a7a7, sbuf, 100);
    draw_text(p, line, -1, 0x55);
    g_41d0(A(4));

    {
        int sz;
        void *buf;

        sz = g_2870(f, g_74e2c);
        if (sz <= 0) {
            g_1640(f);
            if (f)
                g_2f60(f, 3);
            return 10;
        }
        buf = g_667b0(sz);
        if (buf == 0) {
            g_1640(f);
            if (f)
                g_2f60(f, 3);
            return 10;
        }
        if (g_1f60(f, g_74e2c, buf, 0, sz) != 1) {
            g_6679c(buf);
            g_1640(f);
            if (f)
                g_2f60(f, 3);
            return 10;
        }
        if (g_2e30(f, g_74e2c, buf, 0, 0, sz) != 1) {
            g_6679c(buf);
            g_1640(f);
            if (f)
                g_2f60(f, 3);
            return 10;
        }
        g_6679c(buf);
    }

    g_1640(f);
    if (f)
        g_2f60(f, 3);

    I(0x7cb8) = 1;
    for (i = 5; i >= 0; i--)
        I(0x7ca0 + i * 4) = 1;
    g_4550(A(4), 1);
    g_6a0dc(g_74a2c);
    return 1;
}
