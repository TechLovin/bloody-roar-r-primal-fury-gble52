#ifndef SYSDOLPHIN_BASELIB_STATE_H
#define SYSDOLPHIN_BASELIB_STATE_H

#include "common.h"
#include "dolphin/gx.h"

/* Pixel engine settings of a material that does not use the standard ones. */
typedef struct HSD_PEDesc {
    /* 0x00 */ u8 flags;
    /* 0x01 */ u8 ref0;
    /* 0x02 */ u8 ref1;
    /* 0x03 */ u8 dst_alpha;
    /* 0x04 */ u8 type;
    /* 0x05 */ u8 src_factor;
    /* 0x06 */ u8 dst_factor;
    /* 0x07 */ u8 logic_op;
    /* 0x08 */ u8 z_comp;
    /* 0x09 */ u8 alpha_comp0;
    /* 0x0A */ u8 alpha_op;
    /* 0x0B */ u8 alpha_comp1;
} HSD_PEDesc;

void HSD_SetupChannelMode(u32 rendermode);
void HSD_SetupPEMode(u32 rendermode, HSD_PEDesc *pe);
void HSD_SetupRenderModeWithCustomPE(u32 rendermode, HSD_PEDesc *pe);
void HSD_SetupRenderMode(u32 rendermode);
void HSD_SetMaterialColor(GXColor ambient, GXColor diffuse, GXColor specular, f32 alpha);
void HSD_SetMaterialShininess(f32 shininess);
void HSD_StateSetLineWidth(u8 width, s32 texOffsets);
void HSD_StateSetCullMode(s32 mode);
void HSD_StateSetBlendMode(s32 type, s32 src_factor, s32 dst_factor, s32 op);
void HSD_StateSetZMode(s32 arg0, s32 func, s32 arg2);
void HSD_StateSetPointSize(u8 pointSize, s32 texOffsets);
void HSD_StateSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);
void HSD_StateSetColorUpdate(s32 arg0);
void HSD_StateSetAlphaUpdate(s32 arg0);
void HSD_StateSetDstAlpha(s32 arg0, u8 alpha);
void HSD_StateSetZCompLoc(s32 arg0);
void HSD_StateSetDither(s32 arg0);
void HSD_StateInvalidate(s32 arg0);

#endif
