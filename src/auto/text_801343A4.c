/* Functions from 0x801343A4 to 0x8013452C, found by decomp-toolkit. */
#include "common.h"

void fn_80134504(u8 a, u8 b, u32 c) {
    extern u32 lbl_801F6F48[][16];
    lbl_801F6F48[b][a] |= c;
}
