/* Functions from 0x801368A4 to 0x801368B8, found by decomp-toolkit. */
#include "common.h"

extern u8 *lbl_801FFDC4;
void fn_801368A4(s32 arg0, s8 arg1) {
    (lbl_801FFDC4 + arg0 * 0xF0)[0xA0] = arg1;
}
