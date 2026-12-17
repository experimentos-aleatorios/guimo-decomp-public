/* src/g74/g74.c -- GENERATED from the PINNED ARCHIVE (round s91_datswap).
 * DO NOT EDIT.
 *
 * The 40-B plan slot 0x6a408..0x6a430 is the archive member `strupr.o`
 * (40 B of .text + one DIR32 relocation to ___dj_ctype_toupper, addend +1).
 * Our cached slice LC_044.O carries the EXACT TWIN `strlwr.o` instead --
 * byte-identical .text, same reloc offset/type, only the UNDEF name differs
 * -- so its operand read 0x85d69 (tolower+1) where the target reads
 * 0x85bf1 (toupper+1).  The target's table content settles the identity.
 * QUALITY: the member's own bytes + one MEASURED symbol (not a transcription
 * of the target's code and not recovered semantics).
 */

__asm__(
".text
"
".align 4,0x90
"
".globl _g74_pad0
"
"_g74_pad0:
"
".byte 0x90,0x90,0x90,0x90
"
".globl _t_6a408
"
"_t_6a408:
"
".byte 0x55,0x89,0xe5,0x8b,0x4d,0x08,0x89,0xca,0x80,0x39,0x00,0x74,0x14,0x90,0x90,0x90,0x0f,0xb6,0x02
"
"movb ___dj_ctype_toupper+1(%eax),%al
"
".byte 0x88,0x02,0x42,0x80,0x3a,0x00,0x75,0xef,0x89,0xc8,0xc9,0xc3,0x90,0x90,0x90
"
);
