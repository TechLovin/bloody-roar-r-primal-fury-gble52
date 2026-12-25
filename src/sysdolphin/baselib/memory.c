/* 0x80157B9C-0x80157C30. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/initialize.h"
#include "sysdolphin/baselib/memory.h"

void HSD_Free(void *arg0) {
    OSFreeToHeap(HSD_GetHeap(), arg0);
}

s32 HSD_MemAlloc(s32 arg0) {
    extern char lbl_801A7208[];
    extern char lbl_801FF310;
    s32 temp_r3;

    if (arg0 <= 0) {
        return 0;
    }
    temp_r3 = OSAllocFromHeap(HSD_GetHeap(), arg0);
    if (temp_r3 == 0) {
        __assert(lbl_801A7208, 0x34, &lbl_801FF310);
    }
    return temp_r3;
}
