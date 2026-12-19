// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

s32 fn_80136394(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 fn_8012F1E4(u8, u8, s32);
    u32 fn_80137A84(void *, s32, s32);
    void fn_80137B50(void);
    u32 fn_80137B9C(s32);
    void fn_80137D1C(void);
    void fn_80137D48(void);
    extern char fn_80136234[];
    extern s32 lbl_801FFDC8;
    extern s8 lbl_801FFDFE;
    extern s8 lbl_801FFDFF;
    fn_80137D1C();
    lbl_801FFDFF = 0;
    lbl_801FFDFE = 0;
    lbl_801FFDC8 = 0;
    if ((fn_80137A84(fn_80136234, arg3, arg0) != 0U) && (fn_8012F1E4(arg1, arg2, (arg3 & 1) != 0) != 0U) && (fn_80137B9C(arg3) != 0U)) {
        fn_80137D48();
        fn_80137B50();
        return 0;
    }
    return -1;
}
