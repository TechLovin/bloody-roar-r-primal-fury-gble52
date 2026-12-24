/* dolphin/gx/GXLight.c: 0x8011A428-0x8011AD30. Dolphin SDK; file and function names from the SDK source in doldecomp/melee, whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"
#include <types.h>
#include <dolphin/gx.h>
#include <__gx.h>

f32 cos(f32);
void GXInitLightAttn(GXLightObj *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    M2C_FIELD(arg0, f32 *, 0x10) = farg0;
    M2C_FIELD(arg0, f32 *, 0x14) = farg1;
    M2C_FIELD(arg0, f32 *, 0x18) = farg2;
    M2C_FIELD(arg0, f32 *, 0x1C) = farg3;
    M2C_FIELD(arg0, f32 *, 0x20) = farg4;
    M2C_FIELD(arg0, f32 *, 0x24) = farg5;
}

void GXInitLightSpot(GXLightObj *lt_obj, f32 t, GXSpotFn spot_func) {
    f32 a, b, c, d;
    if (t <= 0.0f || t > 90.0f) {
        spot_func = 0;
    }
    t = cos(3.14159274f * t / 180.0f);
    switch (spot_func) {
    case 1:
        a = -1000.0f * t; b = 1000.0f; c = 0.0f;
        break;
    case 2:
        a = -t / (1.0f - t); b = 1.0f / (1.0f - t); c = 0.0f;
        break;
    case 3:
        a = 0.0f; b = -t / (1.0f - t); c = 1.0f / (1.0f - t);
        break;
    case 4:
        d = (1.0f - t) * (1.0f - t);
        b = 2.0f / d; a = (t * (t - 2.0f)) / d; c = -1.0f / d;
        break;
    case 5:
        d = (1.0f - t) * (1.0f - t);
        a = (-4.0f * t) / d; b = (4.0f * (1.0f + t)) / d; c = -4.0f / d;
        break;
    case 6:
        d = (1.0f - t) * (1.0f - t);
        a = 1.0f - (2.0f * t * t) / d; b = (4.0f * t) / d; c = -2.0f / d;
        break;
    case 0:
    default:
        b = 0.0f; a = 1.0f; c = b;
        break;
    }
    ((f32 *)lt_obj)[4] = a;
    ((f32 *)lt_obj)[5] = b;
    ((f32 *)lt_obj)[6] = c;
}

void GXInitLightDistAttn(GXLightObj *lt_obj, f32 farg0, f32 farg1, GXDistAttnFn arg1) {
    f32 var_f3;
    f32 var_f4;
    f32 one;
    f32 temp;

    if (farg0 < 0.0f) {
        arg1 = 0;
    }
    if (farg1 <= 0.0f || farg1 >= 1.0f) {
        arg1 = 0;
    }
    switch (arg1) {
    case 1:
        one = 1.0f;
        var_f4 = 0.0f;
        var_f3 = (one - farg1) / (farg1 * farg0);
        break;
    case 2:
        one = 1.0f;
        temp = farg1 * farg0;
        var_f3 = (0.5f * (one - farg1)) / temp;
        var_f4 = (0.5f * (one - farg1)) / (farg0 * temp);
        break;
    case 3:
        one = 1.0f;
        var_f3 = 0.0f;
        var_f4 = (one - farg1) / (farg0 * (farg1 * farg0));
        break;
    case 0:
    default:
        one = 1.0f;
        var_f3 = 0.0f;
        var_f4 = var_f3;
        break;
    }
    ((f32 *)lt_obj)[7] = one;
    ((f32 *)lt_obj)[8] = var_f3;
    ((f32 *)lt_obj)[9] = var_f4;
}

void GXInitLightPos(GXLightObj *arg0, f32 farg0, f32 farg1, f32 farg2) {
    M2C_FIELD(arg0, f32 *, 0x28) = farg0;
    M2C_FIELD(arg0, f32 *, 0x2C) = farg1;
    M2C_FIELD(arg0, f32 *, 0x30) = farg2;
}

void GXInitLightDir(GXLightObj *arg0, f32 farg0, f32 farg1, f32 farg2) {
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) -farg0;
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) -farg1;
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) -farg2;
}

void GXInitLightColor(GXLightObj *lt_obj, GXColor color) {
    lt_obj->dummy[3] = (color.r << 24) | (color.g << 16) | (color.b << 8) | color.a;
}

void GXLoadLightObjImm(GXLightObj *lt_obj, GXLightID arg1) {
    s32 r;
    switch (arg1) {
    case 0x1: r = 0; break;
    case 0x2: r = 1; break;
    case 0x4: r = 2; break;
    case 0x8: r = 3; break;
    case 0x10: r = 4; break;
    case 0x20: r = 5; break;
    case 0x40: r = 6; break;
    case 0x80: r = 7; break;
    default: r = 0; break;
    }
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = ((r << 4) + 0x600) | 0xF0000;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = ((u32 *)lt_obj)[3];
    GXWGFifo.f32 = ((f32 *)lt_obj)[4];
    GXWGFifo.f32 = ((f32 *)lt_obj)[5];
    GXWGFifo.f32 = ((f32 *)lt_obj)[6];
    GXWGFifo.f32 = ((f32 *)lt_obj)[7];
    GXWGFifo.f32 = ((f32 *)lt_obj)[8];
    GXWGFifo.f32 = ((f32 *)lt_obj)[9];
    GXWGFifo.f32 = ((f32 *)lt_obj)[10];
    GXWGFifo.f32 = ((f32 *)lt_obj)[11];
    GXWGFifo.f32 = ((f32 *)lt_obj)[12];
    GXWGFifo.f32 = ((f32 *)lt_obj)[13];
    GXWGFifo.f32 = ((f32 *)lt_obj)[14];
    GXWGFifo.f32 = ((f32 *)lt_obj)[15];
    gx->bpSent = 1;
}

/* dolphin/gx/GXLighting.c: 0x8011A830-0x8011AD30. Imported from Gauntlet Dark Legacy, source by sabishii-bit's decomp (dolphin/gx/GXLighting.c), names as in this project. */
void GXSetChanAmbColor(GXChannelID chan, GXColor amb_color)
{
    u32 reg = 0;
    u32 colIdx;
    u32 alpha;

    switch (chan) {
    case GX_COLOR0:
        alpha = gx->ambColor[0] & 0xFF;
        SET_REG_FIELD(0x23E, reg, 8, 0, alpha);
        SET_REG_FIELD(0x23F, reg, 8, 8, amb_color.b);
        SET_REG_FIELD(0x240, reg, 8, 16, amb_color.g);
        SET_REG_FIELD(0x241, reg, 8, 24, amb_color.r);
        colIdx = 0;
        break;
    case GX_COLOR1:
        alpha = gx->ambColor[1] & 0xFF;
        SET_REG_FIELD(0x247, reg, 8, 0, alpha);
        SET_REG_FIELD(0x248, reg, 8, 8, amb_color.b);
        SET_REG_FIELD(0x249, reg, 8, 16, amb_color.g);
        SET_REG_FIELD(0x24A, reg, 8, 24, amb_color.r);
        colIdx = 1;
        break;
    case GX_ALPHA0:
        reg = gx->ambColor[0];
        SET_REG_FIELD(0x250, reg, 8, 0, amb_color.a);
        colIdx = 0;
        break;
    case GX_ALPHA1:
        reg = gx->ambColor[1];
        SET_REG_FIELD(0x256, reg, 8, 0, amb_color.a);
        colIdx = 1;
        break;
    case GX_COLOR0A0:
        SET_REG_FIELD(0x25B, reg, 8, 0, amb_color.a);
        SET_REG_FIELD(0x25C, reg, 8, 8, amb_color.b);
        SET_REG_FIELD(0x25D, reg, 8, 16, amb_color.g);
        SET_REG_FIELD(0x25E, reg, 8, 24, amb_color.r);
        colIdx = 0;
        break;
    case GX_COLOR1A1:
        SET_REG_FIELD(0x263, reg, 8, 0, amb_color.a);
        SET_REG_FIELD(0x264, reg, 8, 8, amb_color.b);
        SET_REG_FIELD(0x265, reg, 8, 16, amb_color.g);
        SET_REG_FIELD(0x266, reg, 8, 24, amb_color.r);
        colIdx = 1;
        break;
    default:
        return;
    }

    GX_WRITE_XF_REG(colIdx + 10, reg);
    gx->bpSent = 1;
    gx->ambColor[colIdx] = reg;
}

void GXSetChanMatColor(GXChannelID chan, GXColor mat_color)
{
    u32 reg = 0;
    u32 alpha;
    u32 colIdx;

    switch (chan) {
    case GX_COLOR0:
        alpha = gx->matColor[0] & 0xFF;
        SET_REG_FIELD(0x28F, reg, 8, 0, alpha);
        SET_REG_FIELD(0x290, reg, 8, 8, mat_color.b);
        SET_REG_FIELD(0x291, reg, 8, 16, mat_color.g);
        SET_REG_FIELD(0x292, reg, 8, 24, mat_color.r);
        colIdx = 0;
        break;
    case GX_COLOR1:
        alpha = gx->matColor[1] & 0xFF;
        SET_REG_FIELD(0x298, reg, 8, 0, alpha);
        SET_REG_FIELD(0x299, reg, 8, 8, mat_color.b);
        SET_REG_FIELD(0x29A, reg, 8, 16, mat_color.g);
        SET_REG_FIELD(0x29B, reg, 8, 24, mat_color.r);
        colIdx = 1;
        break;
    case GX_ALPHA0:
        reg = gx->matColor[0];
        SET_REG_FIELD(0x2A1, reg, 8, 0, mat_color.a);
        colIdx = 0;
        break;
    case GX_ALPHA1:
        reg = gx->matColor[1];
        SET_REG_FIELD(0x2A7, reg, 8, 0, mat_color.a);
        colIdx = 1;
        break;
    case GX_COLOR0A0:
        SET_REG_FIELD(0x2AC, reg, 8, 0, mat_color.a);
        SET_REG_FIELD(0x2AD, reg, 8, 8, mat_color.b);
        SET_REG_FIELD(0x2AE, reg, 8, 16, mat_color.g);
        SET_REG_FIELD(0x2AF, reg, 8, 24, mat_color.r);
        colIdx = 0;
        break;
    case GX_COLOR1A1:
        SET_REG_FIELD(0x2B4, reg, 8, 0, mat_color.a);
        SET_REG_FIELD(0x2B5, reg, 8, 8, mat_color.b);
        SET_REG_FIELD(0x2B6, reg, 8, 16, mat_color.g);
        SET_REG_FIELD(0x2B7, reg, 8, 24, mat_color.r);
        colIdx = 1;
        break;
    default:
        return;
    }

    GX_WRITE_XF_REG(colIdx + 12, reg);
    gx->bpSent = 1;
    gx->matColor[colIdx] = reg;
}

void GXSetNumChans(u8 nChans)
{
    SET_REG_FIELD(0x2D8, gx->genMode, 3, 4, nChans);
    GX_WRITE_XF_REG(9, nChans);
    gx->dirtyState |= 4;
}

void GXSetChanCtrl(GXChannelID chan, GXBool enable, GXColorSrc amb_src,
                   GXColorSrc mat_src, u32 light_mask, GXDiffuseFn diff_fn,
                   GXAttnFn attn_fn)
{
    u32 reg;
    u32 idx;

    if (chan == 4) {
        idx = 0;
    } else if (chan == 5) {
        idx = 1;
    } else {
        idx = chan;
    }

    reg = 0;
    SET_REG_FIELD(0x302, reg, 1, 1, enable);
    SET_REG_FIELD(0x303, reg, 1, 0, mat_src);
    SET_REG_FIELD(0x304, reg, 1, 6, amb_src);
    SET_REG_FIELD(0x305, reg, 1, 2, (light_mask & GX_LIGHT0) != 0);
    SET_REG_FIELD(0x306, reg, 1, 3, (light_mask & GX_LIGHT1) != 0);
    SET_REG_FIELD(0x307, reg, 1, 4, (light_mask & GX_LIGHT2) != 0);
    SET_REG_FIELD(0x308, reg, 1, 5, (light_mask & GX_LIGHT3) != 0);
    SET_REG_FIELD(0x309, reg, 1, 11, (light_mask & GX_LIGHT4) != 0);
    SET_REG_FIELD(0x30A, reg, 1, 12, (light_mask & GX_LIGHT5) != 0);
    SET_REG_FIELD(0x30B, reg, 1, 13, (light_mask & GX_LIGHT6) != 0);
    SET_REG_FIELD(0x30C, reg, 1, 14, (light_mask & GX_LIGHT7) != 0);
    SET_REG_FIELD(0x30E, reg, 2, 7, (attn_fn == 0) ? 0 : diff_fn);
    SET_REG_FIELD(0x30F, reg, 1, 9, (attn_fn != 2));
    SET_REG_FIELD(0x310, reg, 1, 10, (attn_fn != 0));

    GX_WRITE_XF_REG(idx + 14, reg);
    gx->bpSent = 1;
    if (chan == GX_COLOR0A0) {
        GX_WRITE_XF_REG(16, reg);
    } else if (chan == GX_COLOR1A1) {
        GX_WRITE_XF_REG(17, reg);
    }
}
