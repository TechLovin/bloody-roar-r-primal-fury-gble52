// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Obj80138C9C {
    u8 pad0[0x1A8];
    f32 unk1A8;
} Obj80138C9C;

extern f32 lbl_80201A58;
extern f32 lbl_80201A5C;
extern f32 lbl_80201A98;
void fn_80138600(void *, void *, f32, f32);
void fn_80138790(void *, Obj80138C9C *, s32);

#pragma optimization_level 1
void fn_80138C9C(void *arg0, void *arg1, void *arg2, Obj80138C9C *arg3) {
    u8 i;
    f32 k5C = lbl_80201A5C;
    f32 k98 = lbl_80201A98;
    f32 k58 = lbl_80201A58;
    for (i = 0; i < 3; i++) {
        switch (i) {
        case 0:
            if (k58 != arg3->unk1A8) {
                f32 t = k98 * arg3->unk1A8;
                fn_80138600(arg0, arg1, t, k5C - t);
            }
            fn_80138790(arg0, arg3, 0);
            break;
        case 1:
            fn_80138790(arg1, arg3, 1);
            break;
        case 2:
            fn_80138790(arg2, arg3, 2);
            break;
        }
    }
}
#pragma optimization_level reset
