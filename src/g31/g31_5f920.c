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

extern int *g_85354;
extern int *g_85358;
extern sb_sample *g_8535c[];
extern int g_8539c;
extern sb_slot g_853a0[];
extern int g_85460;
extern int g_85464;
extern int g_852f4;

static __inline__ void mix_sample(sb_sample *s)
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

void t_5f920(void)
{
    int i, j;

    for (i = 0; ; i++) {
        int left, right;
        if (i >= g_85460)
            break;
        if (g_853a0[i].len > 24) {
            left = ((char)g_853a0[i].e->left_vol * (char)g_853a0[i].e->data[g_853a0[i].pos]) >> 5;
            right = ((char)g_853a0[i].e->right_vol * (char)g_853a0[i].e->data[g_853a0[i].pos]) >> 5;
            for (j = 0; j < 24; j++) {
                g_85354[j] += left;
                g_85358[j] += right;
                if (!(g_85464 & g_852f4)) {
                    g_853a0[i].pos++;
                    g_853a0[i].len--;
                    left = ((char)g_853a0[i].e->left_vol * (char)g_853a0[i].e->data[g_853a0[i].pos]) >> 5;
                    right = ((char)g_853a0[i].e->right_vol * (char)g_853a0[i].e->data[g_853a0[i].pos]) >> 5;
                }
                g_85464++;
            }
        } else {
            left = ((char)g_853a0[i].e->left_vol * (char)g_853a0[i].e->data[g_853a0[i].pos]) >> 5;
            right = ((char)g_853a0[i].e->right_vol * (char)g_853a0[i].e->data[g_853a0[i].pos]) >> 5;
            for (j = 0; j < g_853a0[i].len; j++) {
                g_85354[j] += left;
                g_85358[j] += right;
                if (!(g_85464 & g_852f4)) {
                    g_853a0[i].pos++;
                    left = ((char)g_853a0[i].e->left_vol * (char)g_853a0[i].e->data[g_853a0[i].pos]) >> 5;
                    right = ((char)g_853a0[i].e->right_vol * (char)g_853a0[i].e->data[g_853a0[i].pos]) >> 5;
                }
                g_85464++;
            }
            if (g_853a0[i].e->callback)
                g_853a0[i].e->callback();
            if (g_853a0[i].e == g_8535c[0]) {
                if (g_8539c > 1) {
                    mix_sample(g_8535c[1]);
                    g_8539c--;
                    for (j = 0; j < g_8539c; j++)
                        g_8535c[j] = g_8535c[j + 1];
                    left = ((char)g_853a0[g_85460 - 1].e->left_vol * (char)g_853a0[g_85460 - 1].e->data[g_853a0[g_85460 - 1].pos]) >> 5;
                    right = ((char)g_853a0[g_85460 - 1].e->right_vol * (char)g_853a0[g_85460 - 1].e->data[g_853a0[g_85460 - 1].pos]) >> 5;
                    for (j = g_853a0[i].len; j < 24; j++) {
                        g_85354[j] += left;
                        g_85358[j] += right;
                        if (!(g_85464 & g_852f4)) {
                            g_853a0[i].pos++;
                            left = ((char)g_853a0[g_85460 - 1].e->left_vol * (char)g_853a0[g_85460 - 1].e->data[g_853a0[g_85460 - 1].pos]) >> 5;
                            right = ((char)g_853a0[g_85460 - 1].e->right_vol * (char)g_853a0[g_85460 - 1].e->data[g_853a0[g_85460 - 1].pos]) >> 5;
                        }
                        g_85464++;
                    }
                    g_853a0[g_85460 - 1].len -= g_853a0[g_85460 - 1].pos;
                } else if (g_8539c > 0) {
                    g_8539c--;
                }
            }
            g_85460--;
            for (j = i; j < g_85460; j++) {
                g_853a0[j] = g_853a0[j + 1];
            }
            i--;
        }
    }
}
