/* 0x80163294-0x80163388. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/gobjuserdata.h"

void GObj_InitUserData(u8 *arg0, u8 arg1, void *arg2, void *arg3) {
    extern char lbl_801A7D40[];
    extern char lbl_801A7D50[];
    if (arg0[7] != 0xFF) {
        __assert(lbl_801A7D40, 0x28, lbl_801A7D50);
    }
    arg0[7] = arg1;
    *(s32 *)(arg0 + 0x2C) = (s32) arg3;
    *(s32 *)(arg0 + 0x30) = (s32) arg2;
}

void GObj_RemoveUserData(u8 *arg0) {
    extern char lbl_801A7D40[];
    extern char lbl_801A7D80[];
    if (arg0[7] != 0xFF) {
        if (*(void (**)(void *))(arg0 + 0x30) == NULL) {
            __assert(lbl_801A7D40, 0x63, lbl_801A7D80);
        }
        (*(void (**)(void *))(arg0 + 0x30))(*(void **)(arg0 + 0x2C));
        arg0[7] = 0xFF;
        *(void **)(arg0 + 0x2C) = NULL;
    }
}
