/* EXTRA_FLAGS: -malign-functions=0 -malign-jumps=2 */
struct g26_entry {
    int unused;
    int count;
    int value;
};

extern int g_85ac0;
extern int g_85ad4;
extern struct g26_entry *g_85abc;

int t_6675c(void)
{
    int budget = g_85ac0;
    int total = 0;
    int i = 0;
    int limit = g_85ad4;

    if (total < limit) {
        struct g26_entry *entries = g_85abc;
        int bound = limit;

        for (; i < bound && budget > 0; i++) {
            if (entries[i].count > 0) {
                budget--;
                total += entries[i].value;
            }
        }
    }
    return total;
}
