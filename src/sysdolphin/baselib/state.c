/* 0x8013C7DC-0x8013D2A0. File name as in Melee's sysdolphin, whose compiled functions are identical (docs/library_functions.tsv). */
#include "common.h"

extern s32 lbl_801FFE6C;
extern s32 lbl_801FFE70;
extern s32 lbl_801FFE74;
extern s32 lbl_801FFE78;
extern u8 lbl_801FFE7C;
extern s32 lbl_801FFE80;
extern u8 lbl_801FFE84;
extern s32 lbl_801FFE88;
extern u8 lbl_801FFE8C;
extern s32 lbl_801FFE90;
extern s32 lbl_801FFE94;
extern u8 lbl_801FFE98;
extern u8 lbl_801FFE99;
extern u8 lbl_801FFE9A;
extern u8 lbl_801FFE9B;
extern u8 lbl_801FFE9C;
extern u8 lbl_801FFE9D;
extern u8 lbl_801FFE9E;
typedef struct {
    s32 pad0; u32 f4; s32 f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30;
    u8 f34; u8 pad35[3];
    s32 f38, f3C, f40, f44, f48, f4C, f50, f54;
    u8 f58; u8 pad59[3];
    s32 f5C, pad60, f64, f68, f6C, f70;
} S_8013D7D8;
typedef struct {
    u8 r, g, b, a;
} GXColor;
typedef struct _HSD_Chan {
    struct _HSD_Chan *next;
    s32 chan;
    u32 flags;
    GXColor amb_color;
    GXColor mat_color;
    u8 enable;
    s32 amb_src;
    s32 mat_src;
    s32 light_mask;
    s32 diff_fn;
    s32 attn_fn;
    void *aobj;
} HSD_Chan;
typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[6];
    GXColor color;
} HSD_LObj;
void HSD_StateSetNumTexGens(void);
s32 HSD_StateGetNumTevStages(void);
s32 HSD_StateAssignTev(void);
void HSD_StateSetNumTevStages(void);
void HSD_SetupTevStage(S_8013D7D8 *);
void HSD_SetTevRegAll(void);
void HSD_SetupPEMode(s32, s32);
void HSD_SetupChannelMode(s32);
extern void HSD_SetupChannel(void *);
void HSD_SetupChannelMode(s32 rendermode) {
    static HSD_Chan specular_chan = { NULL, 1, 1, { 0, 0, 0, 0 }, { 255, 255, 255, 255 }, 1, 0, 0, 0, 2, 0, NULL };
    static HSD_Chan diffuse_chan = { NULL, 0, 0, { 0, 0, 0, 0 }, { 255, 255, 255, 255 }, 1, 0, 0, 0, 2, 1, NULL };
    static HSD_Chan alpha_chan = { NULL, 2, 0, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 1, 0, 0, 0, 2, 1, NULL };
    static HSD_Chan alpha_vtx_chan = { NULL, 2, 0, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0, 0, 1, 0, 2, 1, NULL };
    static HSD_Chan color_const_chan = { NULL, 0, 0, { 0, 0, 0, 0 }, { 255, 255, 255, 255 }, 0, 0, 1, 0, 0, 2, NULL };
    static HSD_Chan alpha_const_chan = { NULL, 2, 0, { 0, 0, 0, 0 }, { 0, 0, 0, 255 }, 0, 0, 1, 0, 0, 2, NULL };
    extern struct { GXColor ambient; GXColor diffuse; GXColor specular; f32 alpha; f32 shininess; } lbl_801F9900;
    extern GXColor lbl_801FF080;
    extern void HSD_StateSetNumChans(s32);
    extern s32 HSD_LObjGetLightMaskDiffuse(void);
    extern s32 HSD_LObjGetLightMaskAlpha(void);
    extern s32 HSD_LObjGetLightMaskSpecular(void);
    extern s32 HSD_LObjGetNbActive(void);
    extern HSD_LObj *HSD_LObjGetActiveByIndex(s32);
    extern HSD_LObj *HSD_LObjGetActiveByID(s32);
    extern void HSD_LObjSetup(HSD_LObj *, GXColor, f32);
    extern void HSD_MulColor(GXColor *, GXColor *, GXColor *);
    HSD_LObj *lobj;
    u32 color;
    u32 alpha;
    u32 diffuse_bits;
    u32 alpha_bits;
    u32 specular;
    s32 i;
    s32 num;
    u8 a;

    diffuse_bits = rendermode & 3;
    color = diffuse_bits;
    if (diffuse_bits == 0) {
        color = 1;
    }
    alpha_bits = rendermode & 0x6000;
    alpha = alpha_bits;
    if (alpha_bits == 0) {
        alpha = color << 13;
    }
    specular = rendermode & 8;
    if (specular || ((rendermode & 4) && (alpha & 0x4000))) {
        HSD_StateSetNumChans(2);
    } else {
        HSD_StateSetNumChans(1);
    }
    if (specular) {
        specular_chan.light_mask = HSD_LObjGetLightMaskSpecular();
        HSD_SetupChannel(&specular_chan);
        num = HSD_LObjGetNbActive();
        for (i = 0; i < num; i++) {
            lobj = HSD_LObjGetActiveByIndex(i);
            if (lobj != NULL) {
                HSD_LObjSetup(lobj, lobj->color, lbl_801F9900.shininess);
            }
        }
    }
    if (rendermode & 4) {
        lobj = HSD_LObjGetActiveByID(0x100);
        if (lobj != NULL && (lobj->flags & 4)) {
            HSD_MulColor(&lbl_801F9900.ambient, &lobj->color, &diffuse_chan.amb_color);
        } else {
            diffuse_chan.amb_color = lbl_801FF080;
        }
        diffuse_chan.mat_src = (color & 2) ? 1 : 0;
        diffuse_chan.light_mask = HSD_LObjGetLightMaskDiffuse();
        HSD_SetupChannel(&diffuse_chan);
        if (alpha & 0x4000) {
            alpha_chan.chan = 3;
            HSD_SetupChannel(&alpha_vtx_chan);
        } else {
            alpha_chan.chan = 2;
        }
        alpha_chan.light_mask = HSD_LObjGetLightMaskAlpha();
        if (lobj != NULL && (lobj->flags & 0x10)) {
            a = lobj->color.a;
        } else {
            a = 0;
        }
        if (alpha_chan.light_mask != 0) {
            alpha_chan.enable = 1;
            alpha_chan.mat_color.a = 0xFF;
            alpha_chan.amb_color.a = a;
        } else {
            alpha_chan.enable = 0;
            alpha_chan.mat_color.a = a;
        }
        HSD_SetupChannel(&alpha_chan);
    } else {
        color_const_chan.mat_src = (color & 2) ? 1 : 0;
        HSD_SetupChannel(&color_const_chan);
        alpha_const_chan.mat_src = (alpha & 0x4000) ? 1 : 0;
        HSD_SetupChannel(&alpha_const_chan);
    }
}

void HSD_StateSetBlendMode(s32, s32, s32, s32);
u8 HSD_StateSetZMode(s32, s32, s32);
void HSD_StateSetAlphaCompare(s32, u8, s32, s32, u8);
u8 HSD_StateSetColorUpdate(s32);
u8 HSD_StateSetAlphaUpdate(s32);
u8 HSD_StateSetDstAlpha(s32, u8);
u8 HSD_StateSetZCompLoc(s32);
u8 HSD_StateSetDither(s32);
void HSD_SetupPEMode(s32 arg0, s32 arg1_) {
    u8 *arg1 = (u8 *)arg1_;
    s32 r3;
    u8 r3b;
    s32 r4;
    if (arg1 != NULL) {
        HSD_StateSetColorUpdate(arg1[0] & 1);
        HSD_StateSetAlphaUpdate(arg1[0] & 2);
        HSD_StateSetDstAlpha(arg1[0] & 4, arg1[3]);
        HSD_StateSetBlendMode(arg1[4], arg1[5], arg1[6], arg1[7]);
        HSD_StateSetZMode(arg1[0] & 0x10, arg1[8], arg1[0] & 0x20);
        HSD_StateSetZCompLoc(arg1[0] & 8);
        HSD_StateSetAlphaCompare(arg1[9], arg1[1], arg1[10], arg1[11], arg1[2]);
        HSD_StateSetDither(arg1[0] & 0x40);
        return;
    }
    HSD_StateSetColorUpdate(1);
    HSD_StateSetAlphaUpdate(0);
    HSD_StateSetDstAlpha(0, 0);
    if (arg0 & 0x40000000) {
        r3 = 1;
    } else {
        r3 = 0;
    }
    HSD_StateSetBlendMode(r3, 4, 5, 0xF);
    if (arg0 & 0x20000000) {
        r3b = 0;
    } else {
        r3b = 1;
    }
    if (arg0 & 0x08000000) {
        r4 = 7;
    } else {
        r4 = 3;
    }
    HSD_StateSetZMode(1, r4, r3b);
    if ((u32)(arg0 & 0x20000000) == 0 && (u32)(arg0 & 0x40000000) != 0) {
        HSD_StateSetZCompLoc(0);
        HSD_StateSetAlphaCompare(4, 0, 0, 4, 0);
    } else {
        HSD_StateSetZCompLoc(1);
        HSD_StateSetAlphaCompare(7, 0, 0, 7, 0);
    }
    HSD_StateSetDither(0);
}

void HSD_SetupRenderModeWithCustomPE(s32 arg0, s32 arg1) {
    S_8013D7D8 s;
    if (HSD_StateGetNumTevStages() == 0) {
        s.f4 = 0;
        s.f8 = HSD_StateAssignTev();
        s.fC = 0xFF;
        s.f10 = 0xFF;
        s.f14 = 4;
        s.f18 = 4;
        HSD_SetupTevStage(&s);
    }
    HSD_SetupPEMode(arg0, arg1);
    HSD_SetTevRegAll();
    HSD_StateSetNumTevStages();
    HSD_StateSetNumTexGens();
    HSD_SetupChannelMode(arg0);
}

void HSD_SetupRenderMode(s32 arg0) {
    S_8013D7D8 s;
    if (HSD_StateGetNumTevStages() == 0) {
        s.f4 = 0;
        s.f8 = HSD_StateAssignTev();
        s.fC = 0xFF;
        s.f10 = 0xFF;
        s.f14 = 4;
        s.f18 = 4;
        HSD_SetupTevStage(&s);
    }
    HSD_SetupPEMode(arg0, 0);
    HSD_SetTevRegAll();
    HSD_StateSetNumTevStages();
    HSD_StateSetNumTexGens();
    HSD_SetupChannelMode(arg0);
}

void HSD_SetMaterialColor(s32 *arg0, s32 *arg1, s32 *arg2, f32 farg0) {
    extern struct { s32 a; s32 b; s32 c; u8 d; } lbl_801F9900;
    lbl_801F9900.a = *arg0;
    lbl_801F9900.b = *arg1;
    lbl_801F9900.c = *arg2;
    lbl_801F9900.d = 255.0 * farg0;
}

void HSD_SetMaterialShininess(f32 farg0) {
    extern f32 lbl_801F9900[];
    lbl_801F9900[4] = farg0;
}

void HSD_StateSetLineWidth(u8 arg0, s32 arg1) {
    extern void GXSetLineWidth(u8, s32);
    extern u8 lbl_801FFE58;
    extern s32 lbl_801FFE5C;
    if (lbl_801FFE58 != arg0 || lbl_801FFE5C != arg1) {
        GXSetLineWidth(arg0, arg1);
        lbl_801FFE58 = arg0;
        lbl_801FFE5C = arg1;
    }
}

void HSD_StateSetCullMode(s32 arg0) {
    extern void GXSetCullMode(s32);
    extern s32 lbl_801FFE68;
    if (lbl_801FFE68 != arg0) {
        GXSetCullMode(arg0);
        lbl_801FFE68 = arg0;
    }
}

void HSD_StateSetBlendMode(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_UNK GXSetBlendMode(s32, s32, s32, s32);
    extern s32 lbl_801FFE6C;
    extern s32 lbl_801FFE70;
    extern s32 lbl_801FFE74;
    extern s32 lbl_801FFE78;
    if (((s32) lbl_801FFE6C != arg0) || ((s32) lbl_801FFE70 != arg1) || ((s32) lbl_801FFE74 != arg2) || ((s32) lbl_801FFE78 != arg3)) {
        GXSetBlendMode(arg0, arg1, arg2, arg3);
        lbl_801FFE6C = arg0;
        lbl_801FFE70 = arg1;
        lbl_801FFE74 = arg2;
        lbl_801FFE78 = arg3;
    }
}

u8 HSD_StateSetZMode(s32 arg0, s32 arg1, s32 arg2) {
    u8 GXSetZMode(u8, s32, u8);
    u8 var_r31;
    u8 var_r30;
    u8 var_r3;
    u8 var_r5;

    if (arg0 != 0) {
        var_r31 = 1;
    } else {
        var_r31 = 0;
    }
    var_r3 = var_r31;
    if (arg2 != 0) {
        var_r30 = 1;
    } else {
        var_r30 = 0;
    }
    var_r5 = var_r30;
    if (((u8) lbl_801FFE7C != var_r31) || ((s32) lbl_801FFE80 != arg1) || ((u8) lbl_801FFE84 != var_r30)) {
        var_r3 = GXSetZMode(var_r3, arg1, var_r5);
        lbl_801FFE7C = var_r31;
        lbl_801FFE80 = arg1;
        lbl_801FFE84 = var_r30;
    }
    return var_r3;
}

void HSD_StateSetPointSize(u8 arg0, s32 arg1) {
    extern void GXSetPointSize(u8, s32);
    extern u8 lbl_801FFE60;
    extern s32 lbl_801FFE64;
    if (lbl_801FFE60 != arg0 || lbl_801FFE64 != arg1) {
        GXSetPointSize(arg0, arg1);
        lbl_801FFE60 = arg0;
        lbl_801FFE64 = arg1;
    }
}

void HSD_StateSetAlphaCompare(s32 arg0, u8 arg1, s32 arg2, s32 arg3, u8 arg4) {
    M2C_UNK GXSetAlphaCompare(s32, u8, s32, s32, u8);
    extern s32 lbl_801FFE88;
    extern u8 lbl_801FFE8C;
    extern s32 lbl_801FFE90;
    extern s32 lbl_801FFE94;
    extern u8 lbl_801FFE98;
    if (((s32) lbl_801FFE88 != arg0) || ((u8) lbl_801FFE8C != arg1) || ((s32) lbl_801FFE90 != arg2) || ((s32) lbl_801FFE94 != arg3) || ((u8) lbl_801FFE98 != arg4)) {
        GXSetAlphaCompare(arg0, arg1, arg2, arg3, arg4);
        lbl_801FFE88 = arg0;
        lbl_801FFE8C = arg1;
        lbl_801FFE90 = arg2;
        lbl_801FFE94 = arg3;
        lbl_801FFE98 = arg4;
    }
}

u8 HSD_StateSetColorUpdate(s32 arg0) {
    u8 GXSetColorUpdate();
    extern u8 lbl_801FFE99;
    u8 var_r31;
    u8 var_r3;

    if (arg0 != 0) {
        var_r31 = 1;
    } else {
        var_r31 = 0;
    }
    var_r3 = var_r31;
    if ((u8) lbl_801FFE99 != var_r31) {
        var_r3 = GXSetColorUpdate();
        lbl_801FFE99 = var_r31;
    }
    return var_r3;
}

u8 HSD_StateSetAlphaUpdate(s32 arg0) {
    u8 GXSetAlphaUpdate();
    extern u8 lbl_801FFE9A;
    u8 var_r31;
    u8 var_r3;

    if (arg0 != 0) {
        var_r31 = 1;
    } else {
        var_r31 = 0;
    }
    var_r3 = var_r31;
    if ((u8) lbl_801FFE9A != var_r31) {
        var_r3 = GXSetAlphaUpdate();
        lbl_801FFE9A = var_r31;
    }
    return var_r3;
}

u8 HSD_StateSetDstAlpha(s32 arg0, u8 arg1) {
    u8 GXSetDstAlpha(u8, u8);
    u8 var_r31;
    u8 var_r3;

    if (arg0 != 0) {
        var_r31 = 1;
    } else {
        var_r31 = 0;
    }
    var_r3 = var_r31;
    if (((u8) lbl_801FFE9B != var_r31) || ((u8) lbl_801FFE9C != arg1)) {
        var_r3 = GXSetDstAlpha(var_r3, arg1);
        lbl_801FFE9B = var_r31;
        lbl_801FFE9C = arg1;
    }
    return var_r3;
}

u8 HSD_StateSetZCompLoc(s32 arg0) {
    u8 GXSetZCompLoc();
    extern u8 lbl_801FFE9D;
    u8 var_r31;
    u8 var_r3;

    if (arg0 != 0) {
        var_r31 = 1;
    } else {
        var_r31 = 0;
    }
    var_r3 = var_r31;
    if ((u8) lbl_801FFE9D != var_r31) {
        var_r3 = GXSetZCompLoc();
        lbl_801FFE9D = var_r31;
    }
    return var_r3;
}

u8 HSD_StateSetDither(s32 arg0) {
    u8 GXSetDither();
    extern u8 lbl_801FFE9E;
    u8 var_r31;
    u8 var_r3;

    if (arg0 != 0) {
        var_r31 = 1;
    } else {
        var_r31 = 0;
    }
    var_r3 = var_r31;
    if ((u8) lbl_801FFE9E != var_r31) {
        var_r3 = GXSetDither();
        lbl_801FFE9E = var_r31;
    }
    return var_r3;
}

void _HSD_StateInvalidatePrimitive(void) {
    extern s8 lbl_801FFE58;
    extern s8 lbl_801FFE60;
    extern s32 lbl_801FFE68;
    lbl_801FFE58 = 0;
    lbl_801FFE60 = 0;
    lbl_801FFE68 = -1;
}

void _HSD_StateInvalidateVtxAttr(void) {
    M2C_UNK HSD_ClearVtxDesc();
    HSD_ClearVtxDesc();
}

void _HSD_StateInvalidateRenderMode(void) {
    lbl_801FFE6C = -1;
    lbl_801FFE70 = -1;
    lbl_801FFE74 = -1;
    lbl_801FFE78 = -1;
    lbl_801FFE7C = 0xFF;
    lbl_801FFE80 = -1;
    lbl_801FFE84 = 0xFF;
    lbl_801FFE88 = -1;
    lbl_801FFE8C = 0;
    lbl_801FFE90 = -1;
    lbl_801FFE94 = -1;
    lbl_801FFE98 = 0;
    lbl_801FFE99 = 0xFF;
    lbl_801FFE9A = 0xFF;
    lbl_801FFE9B = 0xFF;
    lbl_801FFE9C = 0;
    lbl_801FFE9D = 0xFF;
    lbl_801FFE9E = 0xFF;
}

extern void _HSD_StateInvalidateColorChannel(void);
extern void _HSD_StateInvalidateTevStage(void);
extern void _HSD_StateInvalidateTevRegister(void);
extern void _HSD_StateInvalidateTexCoordGen(void);

struct { s32 mask; void (*fn)(void); } lbl_801A5AB0[] = {
    { 0x01, _HSD_StateInvalidatePrimitive },
    { 0x02, _HSD_StateInvalidateVtxAttr },
    { 0x04, _HSD_StateInvalidateColorChannel },
    { 0x08, _HSD_StateInvalidateTevStage },
    { 0x10, _HSD_StateInvalidateTevRegister },
    { 0x20, _HSD_StateInvalidateTexCoordGen },
    { 0x40, _HSD_StateInvalidateRenderMode },
    { 0, NULL },
};

void HSD_StateInvalidate(s32 arg0) {
    int i = 0;
    s32 m;
    while ((m = lbl_801A5AB0[i].mask) != 0) {
        if (arg0 & m) {
            lbl_801A5AB0[i].fn();
        }
        i++;
    }
}
