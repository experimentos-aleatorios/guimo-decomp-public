/* Reconstruction of row 0x34748: set a status field, then report it. */
struct g_row_status {
    char reserved[0x1bc];
    int status;
};

extern void g_1add0(void *owner, void *value);

void t_34748(struct g_row_status *owner, void *value)
{
    owner->status = 0x1aecc;
    g_1add0(owner, value);
}
