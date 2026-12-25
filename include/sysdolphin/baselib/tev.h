#ifndef SYSDOLPHIN_BASELIB_TEV_H
#define SYSDOLPHIN_BASELIB_TEV_H

#include "common.h"

typedef struct {
    s32 pad0; u32 flags; s32 stage, coord, map, color, clr_op, clr_a, clr_b, clr_c, clr_d, clr_scale, clr_bias;
    u8 clr_clamp; u8 pad35[3];
    s32 clr_out_reg, alpha_op, alpha_a, alpha_b, alpha_c, alpha_d, alpha_scale, alpha_bias;
    u8 alpha_clamp; u8 pad59[3];
    s32 alpha_out_reg, pad60, ras_swap, tex_swap, kcsel, kasel;
} S_8013D7D8;
typedef struct Node8013 {
    struct Node8013 *next;
    s32 chan;
    s32 unk8;
} Node8013;

void HSD_RenderInitAllocData(void);
void HSD_SetupChannel(void *arg);
void HSD_StateSetNumChans(s32 arg0);
void HSD_SetupChannelAll(Node8013 *arg0);
void HSD_StateRegisterTexGen(s32 unused0);
void HSD_StateSetNumTexGens(void);
void HSD_StateInitTev(void);
s32 HSD_StateGetNumTevStages(void);
s32 HSD_StateAssignTev(void);
void HSD_StateSetNumTevStages(void);
void HSD_SetupTevStage(S_8013D7D8 *a);
void HSD_SetupTevStageAll(Node8013 *arg0);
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
