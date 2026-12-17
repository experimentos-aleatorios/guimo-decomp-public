/* Return the first zero at offset 7, or -1 if none in the first 512 slots. */
int t_5de50(int *p)
{
    int i = 0;
    for (; i <= 511; i++) {
        if (p[i + 7] == 0)
            return i;
    }
    return -1;
}
