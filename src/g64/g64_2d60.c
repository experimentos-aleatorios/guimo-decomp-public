struct g64_img {
    unsigned short w;
    unsigned short h;
    unsigned char data[1];
};

extern void *g_67134(const char *path, const char *mode);
extern int g_67604(const void *ptr, int size, int nmemb, void *fp);
extern int g_673d8(void *fp);

int t_2d60(void *unused, const char *path, struct g64_img *img)
{
    unsigned short w;
    unsigned short h;
    void *fp;

    w = img->w - 1;
    h = img->h - 1;
    fp = g_67134(path, "wb");
    if (!fp)
        return 0;
    if (g_67604(&w, 2, 1, fp) != 1) {
        g_673d8(fp);
        return 0;
    }
    if (g_67604(&h, 2, 1, fp) != 1) {
        g_673d8(fp);
        return 0;
    }
    if (g_67604(img->data, (w + 1) * (h + 1), 1, fp) != 1) {
        g_673d8(fp);
        return 0;
    }
    g_673d8(fp);
    return 1;
}
