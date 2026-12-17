/* Reconstruction of row 0x9474.
 *
 * Builds a 72-byte stack record, fills two 16-bit values (zero-extended into
 * 32-bit fields) plus a count, and passes the record and its embedded buffer
 * to the g_67858 helper.  The leading slot parameter is part of the calling
 * convention and is not used by this body.
 */

extern void g_67858(int selector, void *inner, void *record);

struct rec {
    unsigned char head[0x24];   /* +0x00 .. +0x23 */
    unsigned char inner[0x10];  /* +0x24 .. +0x33 */
    unsigned char gap[4];       /* +0x34 .. +0x37 */
    unsigned int second;        /* +0x38 */
    unsigned int first;         /* +0x3c */
    unsigned int count;         /* +0x40 */
    unsigned int reserved;      /* +0x44 */
};

void t_9474(int slot, unsigned short first, unsigned short second)
{
    struct rec r;

    r.count = 4;
    r.first = first;
    r.second = second;

    g_67858(0x33, (void *)r.inner, (void *)&r);
}
