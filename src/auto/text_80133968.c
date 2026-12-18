// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern void *lbl_801FFDD4;
extern void fn_80124308();
void fn_80133968(void *arg0) {
    void **temp_r4_2;
    void *temp_r4;

    temp_r4 = M2C_FIELD(arg0, void **, 0);
    if (temp_r4 != NULL) {
        M2C_FIELD(temp_r4, void ***, 4) = (void **) M2C_FIELD(arg0, void ***, 4);
    }
    temp_r4_2 = M2C_FIELD(arg0, void ***, 4);
    if (temp_r4_2 != NULL) {
        *temp_r4_2 = M2C_FIELD(arg0, void **, 0);
    } else {
        lbl_801FFDD4 = M2C_FIELD(arg0, void **, 0);
    }
    M2C_FIELD(arg0, u32 *, 0x10) = (u16) M2C_FIELD(arg0, u32 *, 0x10);
    if ((u32) (M2C_FIELD(arg0, u32 *, 0x3C) + 0x10000) != 0xFFFF) {
        fn_80124308();
    }
}
