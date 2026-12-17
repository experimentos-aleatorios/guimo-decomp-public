/* Readable reconstruction of the 0x5224c row: context setup and callback sequence. */

struct g_ctx {
    char reserved[4];
    char first[0x5c4c];
    void *field_5c50;
    char gap[0x370];
    char field_5fc4;
};

extern void g_3a10(void *, void *);
extern void g_4770(void *);
extern void g_37f0(void *, void *, int);
extern void g_41d0(void *);
extern void g_4630(void *, int);
extern void *g_51fcc(void *, int, int);
extern void g_4550(void *, int);
extern void g_3890(void *, int);

void *t_5224c(struct g_ctx *p)
{
    void *handle;

    g_3a10(&p->first[0], &p->field_5fc4);
    g_4770(&p->first[0]);
    g_37f0(&p->first[0], p->field_5c50, 0);
    g_41d0(&p->first[0]);
    g_4630(&p->first[0], 1);

    handle = g_51fcc(p, 5, 1);
    g_4550(&p->first[0], 1);
    g_3890(&p->first[0], 0);
    g_41d0(&p->first[0]);
    return handle;
}

/* One trailing layout pad for the 112-B slice. */
__asm__(".align 4,0x90\n");
