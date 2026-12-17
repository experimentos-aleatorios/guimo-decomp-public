/* t_6614c -- Pascal-style string: shorten p by its leading length byte,
 * then hand the resulting pointer to g_6a640.  A null p is ignored.
 */
extern void g_6a640(void *);

void t_6614c(char *p)
{
    if (p != 0) {
        p -= (unsigned char)p[-1];
        g_6a640(p);
    }
}
