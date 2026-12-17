/* Row 0x30838: set a status field in the passed record, then hand off
   to the shared helper with the original arguments in cdecl order. */
struct g_record {
    char reserved[444];       /* 0x000 .. 0x1bb */
    int  status;              /* 0x1bc */
};

extern void g_1add0(void *record, int value);

void t_30838(struct g_record *record, int value)
{
    record->status = 0x1aecc;
    g_1add0(record, value);
}
