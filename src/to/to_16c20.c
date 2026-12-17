/* Reconstruction of the 0x16c20 row: clear a per-object flag on every
 * entry of a registry list whose owner is the supplied object. */

typedef struct Inner {
    char before[0xd4];
    int flag;
    char between[0xe8 - 0xd8];
    void *owner;
} Inner;

typedef struct Node {
    char before[0x14];
    Inner *inner;
    struct Node *next;
} Node;

typedef struct Root {
    char before[0x14];
    Node **registry;
} Root;

void t_16c20(void *arg)
{
    Root *root = (Root *)arg;
    Node *node = root->registry[0x1f57c / sizeof(Node *)];

    while (node != 0) {
        Inner *inner = node->inner;
        if (inner->owner == root)
            inner->flag = 0;
        node = node->next;
    }
}

/* one trailing layout pad */
__asm__(".align 4");
