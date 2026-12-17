/* Reconstruction of row 0x49df0: compute the centre of a rectangular box. */

struct box_49df0 {
    unsigned int first;
    unsigned int x0;
    unsigned int y0;
    unsigned int x1;
    unsigned int y1;
};

struct scene_49df0 {
    char pad[0x1f590];
    struct box_49df0 *box;
};

void t_49df0(struct scene_49df0 *scene, unsigned int *cx, unsigned int *cy)
{
    *cx = (scene->box->x0 + scene->box->x1) >> 1;
    *cy = (scene->box->y0 + scene->box->y1) >> 1;
}

/* One trailing layout pad (the fill bytes following this function in the
   original object, which the row slice includes). */
__asm__(".align 4");
