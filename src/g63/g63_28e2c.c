/* Reconstruction of the 0x28e2c layout slice (src/g63/g63.c).
 *
 * The row is a vtable-like table of 32-bit little-endian slot descriptors:
 * a marker word followed by its terminator word.  The repeated 0x01xxxxxx
 * words are inline group identifiers; the low marker byte selects which group
 * a slot belongs to.  The table has no .text relocations.
 */
typedef unsigned int u32;

/* marker byte | (group id << 8) */
#define SLOT(marker, group) ((u32)(marker) | ((u32)(group) << 8))
#define NIL                 0u

const u32 t_28e2c[69] = {
    SLOT(0x08, 0x023b), NIL,
    SLOT(0xf4, 0x01cc), NIL,
    SLOT(0x04, 0x01cd), NIL,
    SLOT(0x14, 0x01cd), NIL,
    SLOT(0x24, 0x01cd), NIL,
    NIL, NIL,
    SLOT(0xb8, 0x023a), NIL,
    SLOT(0x74, 0x01ce), NIL,
    SLOT(0x68, 0x01d6), NIL,
    SLOT(0x28, 0x01d8), NIL,
    SLOT(0xf8, 0x0230), NIL,
    SLOT(0xe8, 0x01ed), NIL,
    NIL, NIL,
    SLOT(0x48, 0x022f), NIL,
    SLOT(0x74, 0x01ce), NIL,
    SLOT(0x68, 0x01d6), NIL,
    SLOT(0x28, 0x01d8), NIL,
    SLOT(0x88, 0x01de), NIL,
    SLOT(0xe8, 0x01ed), NIL,
    NIL, NIL,
    SLOT(0x48, 0x022d), NIL,
    SLOT(0x74, 0x01ce), NIL,
    SLOT(0x68, 0x01d6), NIL,
    SLOT(0x28, 0x01d8), NIL,
    SLOT(0x88, 0x01de), NIL,
    SLOT(0xe8, 0x01ed), NIL,
    NIL, NIL,
    SLOT(0x08, 0x022b), NIL,
    SLOT(0x74, 0x01ce), NIL,
    SLOT(0x68, 0x01d6), NIL,
    SLOT(0x28, 0x01d8), NIL,
    SLOT(0x88, 0x01de), NIL,
    SLOT(0xe8, 0x01ed), NIL,
    NIL, NIL,
    SLOT(0x18, 0x022a), NIL,
};
