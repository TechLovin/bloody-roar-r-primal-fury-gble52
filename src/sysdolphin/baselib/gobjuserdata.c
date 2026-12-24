/* 0x80163294-0x80163388. File name from an assert. */
#include "common.h"

extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
void fn_801615F4(void *, int, void *);
void fn_801615F4(void *a, int b, void *c);
void fn_80163294(u8 *arg0, u8 arg1, s32 arg2, s32 arg3) {
    extern void fn_801615F4(void *, int, void *);
    extern char lbl_801A7D40[];
    extern char lbl_801A7D50[];
    if (arg0[7] != 0xFF) {
        fn_801615F4(lbl_801A7D40, 0x28, lbl_801A7D50);
    }
    arg0[7] = arg1;
    *(s32 *)(arg0 + 0x2C) = arg3;
    *(s32 *)(arg0 + 0x30) = arg2;
}

void fn_80163310(u8 *arg0) {
    extern void fn_801615F4(void *, int, void *);
    extern char lbl_801A7D40[];
    extern char lbl_801A7D80[];
    if (arg0[7] != 0xFF) {
        if (*(void (**)(void *))(arg0 + 0x30) == NULL) {
            fn_801615F4(lbl_801A7D40, 0x63, lbl_801A7D80);
        }
        (*(void (**)(void *))(arg0 + 0x30))(*(void **)(arg0 + 0x2C));
        arg0[7] = 0xFF;
        *(void **)(arg0 + 0x2C) = NULL;
    }
}
