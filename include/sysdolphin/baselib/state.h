#ifndef SYSDOLPHIN_BASELIB_STATE_H
#define SYSDOLPHIN_BASELIB_STATE_H

#include "common.h"

void HSD_SetupChannelMode(s32 rendermode);
void HSD_SetupPEMode(s32 arg0, s32 arg1_);
void HSD_SetupRenderModeWithCustomPE(s32 arg0, s32 arg1);
void HSD_SetupRenderMode(s32 arg0);
void HSD_SetMaterialColor(s32 *arg0, s32 *arg1, s32 *arg2, f32 farg0);
void HSD_SetMaterialShininess(f32 farg0);
void HSD_StateSetLineWidth(u8 arg0, s32 arg1);
void HSD_StateSetCullMode(s32 arg0);
void HSD_StateSetBlendMode(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void HSD_StateSetZMode(s32 arg0, s32 arg1, s32 arg2);
void HSD_StateSetPointSize(u8 arg0, s32 arg1);
void HSD_StateSetAlphaCompare(s32 arg0, u8 arg1, s32 arg2, s32 arg3, u8 arg4);
void HSD_StateSetColorUpdate(s32 arg0);
void HSD_StateSetAlphaUpdate(s32 arg0);
void HSD_StateSetDstAlpha(s32 arg0, u8 arg1);
void HSD_StateSetZCompLoc(s32 arg0);
void HSD_StateSetDither(s32 arg0);
void HSD_StateInvalidate(s32 arg0);

#endif
