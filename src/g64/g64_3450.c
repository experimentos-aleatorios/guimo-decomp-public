/* EXTRA_FLAGS: -fno-omit-frame-pointer -fno-strength-reduce -m486 */
int t_3450(void *arg)
{
    unsigned char *p;
    unsigned char *q;
    unsigned char *end;
    unsigned int k;

    p = (unsigned char *)arg;
    *(int *)(p + 0x60c) = 0x140;
    *(int *)(p + 0x8) = 0;
    *(int *)(p + 0x614) = 0;
    *(int *)(p + 0x610) = 0;

    q = p;
    k = 0;
    end = p + 0x2fd;
    do {
        *(q + 0x30e) = 0;
        *(q + 0x30d) = 0;
        *(q + 0x30c) = 0;
        *(q + 0xe) = 0;
        *(q + 0xd) = 0;
        *(p + k + 0xc) = 0;
        q += 3;
        k += 3;
    } while ((int)q <= (int)end);

    if (k != 0) { return (int)p; } else { return (int)p; }
}
