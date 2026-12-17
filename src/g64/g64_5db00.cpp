#include <string.h>

extern "C" {

extern void *g_60200(const char *, int, int);

struct Mixer {
    int field0;
    int pad0;
    int active;
    int pad1;
    int master_vol;
    int pad2[2];
    void *ch[1];
};

int t_5db00(struct Mixer *m, int idx, const char *filename)
{
    if (m->active != 1)
        return 1;
    if (m->ch[idx] != 0)
        return 0;

    bool is_raw = (filename[strlen(filename) - 1] == 'w' || filename[strlen(filename) - 1] == 'W');

    if (is_raw)
        m->ch[idx] = g_60200(filename, 0, m->field0);
    else
        m->ch[idx] = g_60200(filename, 1, m->field0);

    if (m->ch[idx] == 0)
        return 0;
    return 1;
}

}

__asm__(".align 4");
