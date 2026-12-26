#ifndef SYSDOLPHIN_BASELIB_INITIALIZE_H
#define SYSDOLPHIN_BASELIB_INITIALIZE_H

#include "common.h"
#include "dolphin/gx.h"

void HSD_InitComponent(void);
void HSD_GXSetFifoObj(); /* no parameter list: callers pass different arguments */
void HSD_DVDInit(void);
u32 *HSD_AllocateXFB(s32 arg0, GXRenderModeObj *mode);
u32 HSD_AllocateFifo(s32 arg0);
void HSD_GXInit(void);
void HSD_OSInit(void);
int HSD_GetHeap(void);
void *hsdGetMemReport(void);
s32 HSD_GetCurrentRenderPass(void);
void HSD_StartRender(s32 arg0);
void hsdEndRender(void);
void hsdInvalidateCache(s32 arg0);
void HSD_ObjInit(void);
void HSD_ObjDumpStat(void);
s32 HSD_SetInitParameter(s32 kind, ...);

#endif
