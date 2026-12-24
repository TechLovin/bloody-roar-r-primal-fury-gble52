/* dolphin/gx/GXDisplayList.c: 0x8011D708-0x8011D914. Dolphin SDK; file and function names from the SDK source in doldecomp/melee, whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"
extern void *__piReg;
typedef struct GXFifoObjTmp {
    u8 *base;
    u8 *end;
    u32 size;
    u32 unk_0xC[4];
    s32 dist;
} GXFifoObjTmp;
void GXSetCPUFifo(GXFifoObjTmp *fifo);
s32 OSDisableInterrupts(void);
void OSRestoreInterrupts(s32);
typedef struct Fifo8011 {
    u32 base;
    u32 end;
    u32 size;
    u32 pad0c[2];
    u32 rdPtr;
    u32 wrPtr;
    u32 cnt;
    u32 pad20;
    u8 saved[0x4F8];
} Fifo8011;
extern void *gx;
void __GXSetDirtyState(void);
extern s32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(s32);
s32 OSDisableInterrupts(void);
void OSRestoreInterrupts(s32);
s32 OSDisableInterrupts(void);
void OSRestoreInterrupts(s32);
void GXSetCPUFifo(GXFifoObjTmp *fifo);
void GXSaveCPUFifo();
void __GXSaveCPUFifoAux(s32 *a);
s32 GXGetCPUFifo();
void __GXSetDirtyState(void);
void __GXSendFlushPrim(void);
void __GXSendFlushPrim(void);
void GXBeginDisplayList(u32 arg0, u32 arg1) {
    extern void *gx;
    extern Fifo8011 lbl_801D38B8;
    extern s32 lbl_801FFC98;
    extern void __GXSetDirtyState();
    extern void GXSetCPUFifo();
    extern void *memcpy(void *, const void *, u32);
    Fifo8011 *f = &lbl_801D38B8;
    s32 r = GXGetCPUFifo();
    if (*(u32 *)((u8 *)gx + 0x4F4) != 0) {
        __GXSetDirtyState();
    }
    if (*(u8 *)((u8 *)gx + 0x4F1) != 0) {
        memcpy(f->saved, gx, 0x4F8);
    }
    f->base = arg0;
    f->end = arg1 - 4 + arg0;
    f->size = arg1;
    f->cnt = 0;
    f->rdPtr = arg0;
    f->wrPtr = arg0;
    *(u8 *)((u8 *)gx + 0x4F0) = 1;
    GXSaveCPUFifo(r);
    lbl_801FFC98 = r;
    GXSetCPUFifo(f);
}
s32 GXEndDisplayList(void) {
    extern void *gx;
    extern void *__piReg;
    extern Fifo8011 lbl_801D38B8;
    extern s32 lbl_801FFC98;
    extern void __GXSetDirtyState();
    extern void __GXSaveCPUFifoAux();
    extern void GXSetCPUFifo();
    extern s32 OSDisableInterrupts();
    extern void *memcpy(void *, const void *, u32);
    Fifo8011 *f = &lbl_801D38B8;
    u32 pi;
    s32 en;
    s32 save;
    s32 pad[2];
    if (*(u32 *)((u8 *)gx + 0x4F4) != 0) {
        __GXSetDirtyState();
    }
    pi = (*(u32 *)((u8 *)__piReg + 0x14) >> 26) & 1;
    __GXSaveCPUFifoAux(f);
    GXSetCPUFifo(lbl_801FFC98);
    if (*(u8 *)((u8 *)gx + 0x4F1) != 0) {
        en = OSDisableInterrupts();
        save = *(s32 *)((u8 *)gx + 8);
        memcpy(gx, f->saved, 0x4F8);
        *(s32 *)((u8 *)gx + 8) = save;
        OSRestoreInterrupts(en);
    }
    *(u8 *)((u8 *)gx + 0x4F0) = 0;
    if (pi == 0) {
        return f->cnt;
    }
    return 0;
}
void GXCallDisplayList(u32 arg0, u32 arg1) {
    extern void *gx;
    extern void __GXSetDirtyState();
    extern void __GXSendFlushPrim();
    if (*(u32 *)((u8 *)gx + 0x4F4) != 0) {
        __GXSetDirtyState();
    }
    if (*(u32 *)gx == 0) {
        __GXSendFlushPrim();
    }
    *(u8 *)0xCC008000 = 0x40;
    *(u32 *)0xCC008000 = arg0;
    *(u32 *)0xCC008000 = arg1;
}