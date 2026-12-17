/* Reconstruction of the 0x5dbc0 setter: store the second argument into
   the 0x10-offset field of the object pointed to by the first argument. */

struct g_5dbc0_box {
    char before[16];
    int value;
};

void t_5dbc0(struct g_5dbc0_box *box, int value)
{
    box->value = value;
}
