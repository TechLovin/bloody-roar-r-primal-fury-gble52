/* 0x801631CC-0x80163294. File name from an assert. */
#include "common.h"

extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
void fn_801615F4(void *, int, void *);
void fn_801615F4(void *a, int b, void *c);
extern char lbl_801A7D08[];
extern char lbl_801A7D18[];
void fn_801631CC(u8 *arg0, u8 arg1, s32 arg2) {
    extern int fn_801615F4();
    extern char lbl_801A7D08[];
    extern char lbl_801A7D18[];
    if (arg0[6] != 0xFF) {
        fn_801615F4(lbl_801A7D08, 0x2A, lbl_801A7D18);
    }
    arg0[6] = arg1;
    *(s32 *)(arg0 + 0x28) = arg2;
}

void fn_80163238(u8 *arg0) {
    extern void **lbl_801FFFD0;
    u8 idx = arg0[6];
    if (idx != 0xFF) {
        ((void (*)(void *))lbl_801FFFD0[idx])(*(void **)(arg0 + 0x28));
        arg0[6] = 0xFF;
        *(void **)(arg0 + 0x28) = NULL;
    }
}
