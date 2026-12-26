/* dolphin/gx/GXStubs.c: 0x8011D704-0x8011D708. Dolphin SDK; file and function names from the SDK source in doldecomp/melee, whose compiled code matches (docs/library_functions.tsv). */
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
void __GXSetRange(f32 unused0, f32 unused1) {

}