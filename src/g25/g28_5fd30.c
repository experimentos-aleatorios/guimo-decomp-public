/* row 0x5fd30 -- Sound Blaster sample queue enqueue + frequency conversion (0x5fd30..0x5ffc8) */

struct sample {
    char *data;
    int len;
    int f8;
    int f12;
    int f16;
    int f20;
    int f24;
};

extern int g_8539c;
extern int g_85460;
extern int g_8530c;
extern struct sample *g_8535c[];
extern int g_853a0[];
extern char g_85310[];

extern void *g_6634c(int);
extern void g_6649c(void *);

int t_5fd30(struct sample *p)
{
    int rc = 0;

    if (p != 0) {
        if (g_8539c > 15)
            return 7;

        if (g_8539c == 0) {
            int i;
            if (g_85460 > 15) {
                g_85460--;
                for (i = 0; i < g_85460; i++) {
                    g_853a0[i * 3 + 0] = g_853a0[(i + 1) * 3 + 0];
                    g_853a0[i * 3 + 1] = g_853a0[(i + 1) * 3 + 1];
                    g_853a0[i * 3 + 2] = g_853a0[(i + 1) * 3 + 2];
                }
            }
            g_853a0[g_85460 * 3 + 1] = 0;
            g_853a0[g_85460 * 3 + 2] = p->len;
            g_853a0[g_85460 * 3 + 0] = (int)p;
            g_85460++;
        }

        g_8535c[g_8539c] = p;
        g_8539c++;
    } else {
        rc = 8;
    }

    return rc;
}

struct sample *t_5fe40(struct sample *s, int f1, int f2)
{
    struct sample *b;
    double ratio;
    long long end;
    long long pos;
    long long step;
    int *p;
    int i;

    g_8530c += sizeof(struct sample);
    b = (struct sample *)g_6634c(sizeof(struct sample));
    if (b == 0) {
        __builtin_memcpy(g_85310, "Could not lock appropriate memory.", 35);
        return 0;
    }

    ratio = (double)f1 / (double)f2;
    b->len = (int)(s->len / ratio);
    end = ((long long)s->len) << 32;
    step = (int)(ratio * 4294967296.0);
    p = (int *)&pos + 1;

    g_8530c += b->len;
    b->data = (char *)g_6634c(b->len);
    if (b->data == 0) {
        __builtin_memcpy(g_85310, "Out of memory!", 15);
        g_6649c(b);
        return 0;
    }

    pos = 0;
    i = 0;
    while (pos < end) {
        b->data[i] = s->data[*p];
        pos += step;
        i++;
    }

    b->f8 = s->f8;
    b->f12 = s->f12;
    b->f16 = s->f16;
    b->f20 = s->f20;
    b->f24 = s->f24;
    return b;
}
