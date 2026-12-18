// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

void fn_80123B2C(void *arg0) {
    M2C_UNK fn_8011FAE0(s32);
    M2C_UNK fn_8011FC94(s32);
    M2C_UNK fn_801200DC(s32, M2C_UNK, M2C_UNK);
    u8 temp_r0;

    temp_r0 = M2C_FIELD(arg0, u8 *, 0x2C);
    switch ((s32) temp_r0) {                        /* irregular */
    case 1:
        fn_8011FC94(M2C_FIELD(arg0, s32 *, 0x28));
        return;
    case 2:
        fn_8011FAE0(M2C_FIELD(arg0, s32 *, 0x28));
        return;
    case 3:
        fn_801200DC(M2C_FIELD(arg0, s32 *, 0x28), 0, 0);
        return;
    }
}
