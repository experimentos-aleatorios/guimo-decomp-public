/* Release the owned slot in a managed table, freeing its resource. */
extern void g_609a0(void *resource);

void t_5ddd0(void *table, int slot)
{
    void *resource = ((void **)table)[slot + 7];

    if (resource != 0) {
        g_609a0(resource);
        ((void **)table)[slot + 7] = 0;
    }
}

__asm__(".align 4");
