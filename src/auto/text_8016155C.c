/* 0x8016155C-0x801616E4. File name unknown. */
#include "common.h"

extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
extern void fn_8016164C(void *, s32, void *);
extern void OSReport(const char *, ...);
extern void fn_801615F4(void *, int, void *);
void fn_801615F4(void *, int, void *);
extern void fn_8016164C(void *, s32, void *);
extern char lbl_801FF3A8;

#pragma push
#pragma dont_inline on
#pragma scheduling off
void fn_801615F4(void *a, int b, void *c) {
    extern void OSReport(const char *, ...);
    extern char lbl_801A7BE8[];
    OSReport(lbl_801A7BE8, c);
    fn_8016164C(a, b, &lbl_801FF3A8);
}
#pragma pop

#pragma push
#pragma dont_inline on
#pragma peephole off
void fn_8016164C(void *a, s32 b, void *c) {
    extern void OSReport(const char *, ...);
    extern void OSPanic(void *, s32, void *, ...);
    extern void fn_8016155C(void);
    extern char lbl_801A7C00[];
    extern char lbl_801FBE18[];
    extern void (*lbl_801FFFB8)(const char *, ...);
    if (lbl_801FFFB8 != NULL) {
        fn_8016155C();
        OSReport(lbl_801A7C00, c, a, b);
        lbl_801FFFB8(lbl_801FBE18);
    }
    OSPanic(a, b, c);
}
#pragma pop
