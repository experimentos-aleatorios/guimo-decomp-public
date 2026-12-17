/* Readable reconstruction of row 0x2f038.
 *
 * The carrier routine updates one field of a state object and then hands both
 * arguments on to a helper:
 *
 *   edx = arg1;  eax = arg2;
 *   *(int *)((char *)edx + 0x1bc) = 0x1aecc;
 *   g_1add0(arg1, arg2);
 */

struct state_at_1bc {
    char before[0x1bc];
    int  marker;
};

extern void g_1add0(void *first, void *second);

void t_2f038(void *first, void *second)
{
    ((struct state_at_1bc *)first)->marker = 0x1aecc;
    g_1add0(first, second);
}
