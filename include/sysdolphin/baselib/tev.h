#ifndef SYSDOLPHIN_BASELIB_TEV_H
#define SYSDOLPHIN_BASELIB_TEV_H

#include "common.h"
#include "dolphin/gx.h"
#include "sysdolphin/baselib/aobj.h"

/* A TEV stage. When flags is 0, clr_op is a GXTevMode and the other settings are not used. */
typedef struct HSD_TevDesc {
    /* 0x00 */ struct HSD_TevDesc *next;
    /* 0x04 */ u32 flags;
    /* 0x08 */ s32 stage;
    /* 0x0C */ s32 coord;
    /* 0x10 */ s32 map;
    /* 0x14 */ s32 color;
    /* 0x18 */ s32 clr_op;
    /* 0x1C */ s32 clr_a;
    /* 0x20 */ s32 clr_b;
    /* 0x24 */ s32 clr_c;
    /* 0x28 */ s32 clr_d;
    /* 0x2C */ s32 clr_scale;
    /* 0x30 */ s32 clr_bias;
    /* 0x34 */ u8 clr_clamp;
    /* 0x38 */ s32 clr_out_reg;
    /* 0x3C */ s32 alpha_op;
    /* 0x40 */ s32 alpha_a;
    /* 0x44 */ s32 alpha_b;
    /* 0x48 */ s32 alpha_c;
    /* 0x4C */ s32 alpha_d;
    /* 0x50 */ s32 alpha_scale;
    /* 0x54 */ s32 alpha_bias;
    /* 0x58 */ u8 alpha_clamp;
    /* 0x5C */ s32 alpha_out_reg;
    /* 0x60 */ s32 mode;
    /* 0x64 */ s32 ras_swap;
    /* 0x68 */ s32 tex_swap;
    /* 0x6C */ s32 kcsel;
    /* 0x70 */ s32 kasel;
} HSD_TevDesc;

/* A color channel. */
typedef struct HSD_Chan {
    /* 0x00 */ struct HSD_Chan *next;
    /* 0x04 */ s32 chan;
    /* 0x08 */ u32 flags;
    /* 0x0C */ GXColor amb_color;
    /* 0x10 */ GXColor mat_color;
    /* 0x14 */ u8 enable;
    /* 0x18 */ s32 amb_src;
    /* 0x1C */ s32 mat_src;
    /* 0x20 */ s32 light_mask;
    /* 0x24 */ s32 diff_fn;
    /* 0x28 */ s32 attn_fn;
    /* 0x2C */ HSD_AObj *aobj;
} HSD_Chan;

HSD_ObjAllocData *HSD_RenderGetAllocData(void);
HSD_ObjAllocData *HSD_TevRegGetAllocData(void);
HSD_ObjAllocData *HSD_ChanGetAllocData(void);
void HSD_RenderInitAllocData(void);
void HSD_SetupChannel(HSD_Chan *ch);
void HSD_StateSetNumChans(s32 nChans);
void HSD_SetupChannelAll(HSD_Chan *ch);
void HSD_StateRegisterTexGen(s32 unused0);
void HSD_StateSetNumTexGens(void);
void HSD_StateInitTev(void);
s32 HSD_StateGetNumTevStages(void);
s32 HSD_StateAssignTev(void);
void HSD_StateSetNumTevStages(void);
void HSD_SetupTevStage(HSD_TevDesc *desc);
void HSD_SetupTevStageAll(HSD_TevDesc *desc);
s32 HSD_Channel2Num(s32 chan);
s32 HSD_Index2TevStage(u32 idx);
s32 HSD_TevStage2Num(u32 stage);
void HSD_SetTevRegAll(void);
s32 HSD_TexCoordID2Num(s32 coord);
void _HSD_StateInvalidateColorChannel(void);
void _HSD_StateInvalidateTevStage(void);
void _HSD_StateInvalidateTevRegister(void);
void _HSD_StateInvalidateTexCoordGen(void);

#endif
