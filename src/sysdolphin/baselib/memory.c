/* 0x80157B9C-0x80157C30. File name from an assert. */
#include "common.h"

extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
extern s32 fn_80157BD0(s32);
void fn_801615F4(void *, int, void *);
void fn_80157B9C(void *);
void fn_80157B9C(void *);
s32 fn_8014F5EC(void);
void fn_80157B9C(void *arg0) {
    OSFreeToHeap(fn_8014F5EC(), arg0);
}

s32 fn_80157BD0(s32 arg0) {
    extern char lbl_801A7208[];
    extern char lbl_801FF310;
    s32 temp_r3;

    if (arg0 <= 0) {
        return 0;
    }
    temp_r3 = OSAllocFromHeap(fn_8014F5EC(), arg0);
    if (temp_r3 == 0) {
        fn_801615F4(lbl_801A7208, 0x34, &lbl_801FF310);
    }
    return temp_r3;
}
