/* 0x603b0 -- Creative Voice File (.VOC) sample loader (740 B, src/g25/g28.c). */
#include <string.h>

struct sound_sample {
    char *pcm_data;
    int length;
    int loop_start;
    int loop_end;
    int freq_div;
    int volume;
    int flags;
};

extern void g_1740(void *st, void *buf, int n);
extern int g_1810(void *st);
extern void g_18b0(void *st, int a, int b);
extern void *g_6634c(int n);
extern void g_6649c(void *p);

extern int g_8530c;
extern char g_85310[];

extern const char g_60347[];
extern const char g_6035b[];
extern const char g_60372[];
extern const char g_60391[];
extern const char g_5fe1e[];

int t_603b0(struct sound_sample *s, void *st)
{
    char hdr[20];
    unsigned short offset;
    unsigned short version;
    unsigned short check;
    int block_len = 0;
    unsigned char block_type;
    char bad;

    g_1740(st, hdr, 0x13);
    hdr[0x13] = 0;
    bad = memcmp(hdr, g_60347, 20) || (char)g_1810(st) != 0x1a;
    if (bad) {
        memcpy(g_85310, g_6035b, 23);
        return 0;
    }

    g_1740(st, &offset, 2);
    g_1740(st, &version, 2);
    if (version > 0x010a) {
        memcpy(g_85310, g_60372, 31);
        return 0;
    }

    g_1740(st, &check, 2);
    if (check != ~version + 0x1234) {
        memcpy(g_85310, g_6035b, 23);
        return 0;
    }

    g_18b0(st, offset, 0);
    do {
        block_type = g_1810(st);
        if (block_type != 0) {
            g_1740(st, &block_len, 3);
            switch (block_type) {
            case 1:
                g_1810(st);
                if ((char)g_1810(st) != 0) {
                    memcpy(g_85310, g_60391, 27);
                    return 0;
                }
                s->length = block_len - 2;
                g_8530c += s->length;
                s->pcm_data = (char *)g_6634c(s->length);
                if (!s->pcm_data) {
                    memcpy(g_85310, g_5fe1e, 15);
                    return 0;
                }
                g_1740(st, s->pcm_data, s->length);
                break;
            case 2: {
                char *new_data;
                g_8530c += s->length + block_len;
                new_data = (char *)g_6634c(s->length + block_len);
                if (!new_data) {
                    memcpy(g_85310, g_5fe1e, 15);
                    g_6649c(s->pcm_data);
                    return 0;
                }
                memcpy(new_data, s->pcm_data, s->length);
                g_1740(st, new_data + s->length, block_len);
                s->length += block_len;
                g_6649c(s->pcm_data);
                s->pcm_data = new_data;
                break;
            }
            default:
                while (block_len--)
                    g_1810(st);
                break;
            }
        }
    } while (block_type != 0);

    return 1;
}
