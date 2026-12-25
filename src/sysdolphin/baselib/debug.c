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
extern char dbgContext[];
extern void OSFillFPUContext(void *);

/* clang-format off */
/* Saves the registers into dbgContext, an OSContext. Reads the special registers, so it is assembly. */
asm void dbgSaveContext(void) {
#ifdef __MWERKS__
    nofralloc
    mtsprg 0, r3
    lis r3, dbgContext@ha
    addi r3, r3, dbgContext@l
    stmw r0, 0(r3)
    mfsprg r4, 0
    stw r4, 0xC(r3)
    mfspr r4, GQR0
    stw r4, 0x1a4(r3)
    mfspr r4, GQR1
    stw r4, 0x1a8(r3)
    mfspr r4, GQR2
    stw r4, 0x1ac(r3)
    mfspr r4, GQR3
    stw r4, 0x1b0(r3)
    mfspr r4, GQR4
    stw r4, 0x1b4(r3)
    mfspr r4, GQR5
    stw r4, 0x1b8(r3)
    mfspr r4, GQR6
    stw r4, 0x1bc(r3)
    mfspr r4, GQR7
    stw r4, 0x1c0(r3)
    mfcr r4
    stw r4, 0x80(r3)
    mflr r4
    stw r4, 0x84(r3)
    mfctr r4
    stw r4, 0x88(r3)
    mfxer r4
    stw r4, 0x8C(r3)
    mfsrr0 r4
    stw r4, 0x198(r3)
    mfsrr1 r4
    stw r4, 0x19C(r3)
    lhz r4, 0x1A2(r3)
    ori r4, r4, 1
    sth r4, 0x1A2(r3)
    b OSFillFPUContext
#endif
}
/* clang-format on */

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
