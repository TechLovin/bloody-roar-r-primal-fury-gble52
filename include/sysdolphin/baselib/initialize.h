#ifndef SYSDOLPHIN_BASELIB_INITIALIZE_H
#define SYSDOLPHIN_BASELIB_INITIALIZE_H

#include "common.h"
#include "dolphin/gx.h"

typedef struct HSD_MemReport {
    /* 0x00 */ u32 total;
    /* 0x04 */ u32 system;
    /* 0x08 */ u32 xfb;
    /* 0x0C */ u32 gxfifo;
    /* 0x10 */ u32 heap;
} HSD_MemReport;

void HSD_InitComponent(void);
void HSD_GXSetFifoObj(GXFifoObj *fifo);
void HSD_DVDInit(void);
u32 *HSD_AllocateXFB(s32 count, GXRenderModeObj *mode);
void *HSD_AllocateFifo(s32 size);
void HSD_GXInit(void);
void HSD_OSInit(void);
int HSD_GetHeap(void);
HSD_MemReport *hsdGetMemReport(void);
s32 HSD_GetCurrentRenderPass(void);
void HSD_StartRender(s32 pass);
void hsdEndRender(void);
void hsdInvalidateCache(s32 flags);
void HSD_ObjInit(void);
void HSD_ObjDumpStat(void);
s32 HSD_SetInitParameter(s32 kind, ...);

#endif
