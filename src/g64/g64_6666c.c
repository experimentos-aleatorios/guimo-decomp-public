/* Window at 0x6666c: clear two parallel arrays up to a global count,
 * then seed the head record from globals and reset two state flags.
 */

struct pair { int first, second; };
struct triple { int a, b, c; };

extern int g_85ad4;
extern struct triple *g_85abc;
extern struct pair *g_85ac4;
extern int g_85acc, g_85ad0, g_85ac8, g_85ac0;

void t_6666c(void)
{
    int i = 0, j;
    int n = g_85ad4;
    struct triple *b;
    struct pair *a;

    if (i < n) {
        b = g_85abc;
        a = g_85ac4;
        j = 0;
    }
    for (; i < n; i++) {
        a->second = 0;
        *(int *)&((char *)b)[j + 4] = 0;
        a = (struct pair *)((char *)a + 8);
        j += 12;
    }

    g_85ac4->first = g_85acc;
    g_85ac4->second = g_85ad0;
    g_85ac8 = 1;
    g_85ac0 = 0;
}

__asm__(".align 4");
