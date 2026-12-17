/* Reconstruction of row 0x34068: store a status word into a game object,
 * then hand the object and a second argument to a shared helper. */
struct g26_object {
    char before_status[0x1bc];
    int status;
};

void g_1add0(void *object, void *arg);

void t_34068(struct g26_object *object, void *arg)
{
    object->status = 0x1aecc;
    g_1add0(object, arg);
}
