/* Functions from 0x801247A4 to 0x80124820, found by decomp-toolkit. */
#include "common.h"

typedef struct Obj801247F8 {
    char pad0[0x2D];
    s8 unk2D;
    char pad2E[2];
} Obj801247F8;
extern Obj801247F8 lbl_801E1BEC_arr[];
extern u8 lbl_801FFCC0;
extern s32 lbl_801FFCE0;
extern char lbl_801E1BEC[];
extern char lbl_801E1618[];
s32 fn_801247A4(u8 arg0) {
    char *p = lbl_801E1618 + arg0 * 0x30;
    if (*(u8 *) (p + 0x601) != 4 && (lbl_801FFCE0 & (1 << arg0)) && *(f32 *) (p + 0x5DC) > *(f32 *) (p + 0x5D8)) {
        return 1;
    }
    return 0;
}

void fn_801247F8(u8 arg0, s8 arg1) {
    if (lbl_801FFCC0 != 0) {
        *(s8 *) (arg0 * 0x30 + lbl_801E1BEC + 0x2D) = arg1;
    }
}
