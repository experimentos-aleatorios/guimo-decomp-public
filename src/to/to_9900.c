/* Reconstruct t_9900: set one element of a table embedded in a host record. */

struct row_9900 {
    unsigned char head[0x11c];
    int cells[1];
};

void t_9900(int reserved, int index, struct row_9900 *row)
{
    (void)reserved;
    row->cells[index] = 1;
}

__asm__(".align 4");
