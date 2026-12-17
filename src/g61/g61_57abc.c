extern unsigned int strlen(const char *);
extern void g_42a0(void *, void *, int, int, int, int);

void t_57abc(char *ctx, char *s, int x, int y)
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

const char t_57bea[] = "letter.wav";
const char t_57bf5[] = "backspc.wav";
const char t_57c01[] = "%d";
const char t_57c04[] = "";
const char t_57c05[] = "Your Score:";
const char t_57c11[] = "Enter your name!";
const char t_57c22[] = "_";
const char t_57c24[] = "Anonymous";
const double t_57c30 = 10.0;
const float t_57c38 = 360.0f;
const float t_57c3c = 3.75f;

__asm__(".align 4");
