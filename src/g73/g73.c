/* src/g73/g73.c -- GENERATED TRANSCRIPTION (round s90_str5d04).  DO NOT EDIT.
 *
 * The 16-B plan slot 0x5d040..0x5d050: one `ret` plus the first 15 chars of
 * the target's own .text string "Starting up Guimo...".  Our cached tier
 * slice TO_0440.O emits `c3 eb 0d` + nops there, so the string's head was
 * missing from our image (0 occurrences of "Starting up Gui"; the target
 * has it at file 0x5c841).  No in-image address in the span -> no reloc.
 * QUALITY: GENERATED TRANSCRIPTION. */

__asm__(
".text
"
".align 4,0x90
"
".globl _g73_pad0
"
"_g73_pad0:
"
".byte 0x90,0x90,0x90,0x90
"
".globl _t_5d040
"
"_t_5d040:
"
".byte 0xc3
"
".ascii \"Starting up Gui\"
"
);
