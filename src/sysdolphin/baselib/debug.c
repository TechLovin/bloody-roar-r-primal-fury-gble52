/* sysdolphin/baselib/debug.c: 0x8016155C-0x801616E4. HAL sysdolphin. File name as in Melee, where these three functions are in this order. */
#include "common.h"

extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern void HSD_Panic(void *, s32, void *);
extern void OSReport(const char *, ...);
extern void __assert(void *, int, void *);
void __assert(void *, int, void *);
extern void HSD_Panic(void *, s32, void *);
extern char lbl_801FF3A8;

#pragma push
#pragma dont_inline on
#pragma peephole off
void __assert(void *a, int b, void *c) {
    extern void OSReport(const char *, ...);
    extern char lbl_801A7BE8[];
    OSReport(lbl_801A7BE8, c);
    HSD_Panic(a, b, &lbl_801FF3A8);
}
#pragma pop

#pragma push
#pragma dont_inline on
#pragma peephole off
void HSD_Panic(void *a, s32 b, void *c) {
    extern void OSReport(const char *, ...);
    extern void OSPanic(void *, s32, void *, ...);
    extern void dbgSaveContext(void);
    extern char lbl_801A7C00[];
    extern char dbgContext[];
    extern void (*dbgPanicCallback)(const char *, ...);
    if (dbgPanicCallback != NULL) {
        dbgSaveContext();
        OSReport(lbl_801A7C00, c, a, b);
        dbgPanicCallback(dbgContext);
    }
    OSPanic(a, b, c);
}
#pragma pop
