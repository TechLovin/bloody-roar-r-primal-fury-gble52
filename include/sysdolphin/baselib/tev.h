#ifndef SYSDOLPHIN_BASELIB_TEV_H
#define SYSDOLPHIN_BASELIB_TEV_H

#include "common.h"

void HSD_RenderInitAllocData(void);
void HSD_SetupChannel(void *arg);
void HSD_StateSetNumChans(s32 arg0);
void HSD_StateRegisterTexGen(s32 unused0);
void HSD_StateSetNumTexGens(void);
void HSD_StateInitTev(void);
s32 HSD_StateGetNumTevStages(void);
s32 HSD_StateAssignTev(void);
void HSD_StateSetNumTevStages(void);
s32 HSD_Channel2Num(s32 arg0);
s32 HSD_Index2TevStage(u32 arg0);
s32 HSD_TevStage2Num(u32 arg0);
void HSD_SetTevRegAll(void);
s32 HSD_TexCoordID2Num(s32 arg0);
void _HSD_StateInvalidateColorChannel(void);
void _HSD_StateInvalidateTevStage(void);
void _HSD_StateInvalidateTevRegister(void);
void _HSD_StateInvalidateTexCoordGen(void);

#endif
