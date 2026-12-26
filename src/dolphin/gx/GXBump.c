/* dolphin/gx/GXBump.c: 0x8011BCEC-0x8011C3BC. Imported from Gauntlet Dark Legacy, source by sabishii-bit's decomp (dolphin/gx/GXBump.c), names as in this project. */
#include <types.h>
#include <dolphin/gx.h>

#include <__gx.h>

#define GX_WRITE_SOME_REG5(a, b)                                              \
    do {                                                                      \
        GX_WRITE_U8(a);                                                       \
        GX_WRITE_U32(b);                                                      \
    } while (0)

void GXSetTevIndirect(GXTevStageID tev_stage, GXIndTexStageID ind_stage,
                      GXIndTexFormat format, GXIndTexBiasSel bias_sel,
                      GXIndTexMtxID matrix_sel, GXIndTexWrap wrap_s,
                      GXIndTexWrap wrap_t, GXBool add_prev, GXBool utc_lod,
                      GXIndTexAlphaSel alpha_sel)
{
    u32 reg;

    ((void) 0); /* an ASSERT of the debug version (GUESS): with the empty statement MWCC does not expand the function */
    reg = 0;
    SET_REG_FIELD(0x81, reg, 2, 0, ind_stage);
    SET_REG_FIELD(0x82, reg, 2, 2, format);
    SET_REG_FIELD(0x83, reg, 3, 4, bias_sel);
    SET_REG_FIELD(0x84, reg, 2, 7, alpha_sel);
    SET_REG_FIELD(0x85, reg, 4, 9, matrix_sel);
    SET_REG_FIELD(0x86, reg, 3, 13, wrap_s);
    SET_REG_FIELD(0x87, reg, 3, 16, wrap_t);
    SET_REG_FIELD(0x88, reg, 1, 19, utc_lod);
    SET_REG_FIELD(0x89, reg, 1, 20, add_prev);
    SET_REG_FIELD(0x8A, reg, 8, 24, tev_stage + 16);
    GX_WRITE_SOME_REG5(0x61, reg);
    gx->bpSent = 0;
}

void GXSetIndTexMtx(GXIndTexMtxID mtx_id, f32 offset[2][3], s8 scale_exp)
{
    s32 mtx[6];
    u32 reg;
    u32 id;

    switch (mtx_id) {
    case GX_ITM_0:
    case GX_ITM_1:
    case GX_ITM_2:
        id = mtx_id - 1;
        break;
    case GX_ITM_S0:
    case GX_ITM_S1:
    case GX_ITM_S2:
        id = mtx_id - 5;
        break;
    case GX_ITM_T0:
    case GX_ITM_T1:
    case GX_ITM_T2:
        id = mtx_id - 9;
        break;
    default:
        id = 0;
        break;
    }

    scale_exp += 17;

    mtx[0] = (int)(1024.0f * offset[0][0]) & 0x7FF;
    mtx[1] = (int)(1024.0f * offset[1][0]) & 0x7FF;
    reg = 0;
    SET_REG_FIELD(0, reg, 11, 0, mtx[0]);
    SET_REG_FIELD(0, reg, 11, 11, mtx[1]);
    SET_REG_FIELD(0, reg, 2, 22, scale_exp & 3);
    SET_REG_FIELD(0, reg, 8, 24, id * 3 + 6);
    GX_WRITE_SOME_REG5(0x61, reg);

    mtx[2] = (int)(1024.0f * offset[0][1]) & 0x7FF;
    mtx[3] = (int)(1024.0f * offset[1][1]) & 0x7FF;
    reg = 0;
    SET_REG_FIELD(0, reg, 11, 0, mtx[2]);
    SET_REG_FIELD(0, reg, 11, 11, mtx[3]);
    SET_REG_FIELD(0, reg, 2, 22, (scale_exp >> 2) & 3);
    SET_REG_FIELD(0, reg, 8, 24, id * 3 + 7);
    GX_WRITE_SOME_REG5(0x61, reg);

    mtx[4] = (int)(1024.0f * offset[0][2]) & 0x7FF;
    mtx[5] = (int)(1024.0f * offset[1][2]) & 0x7FF;
    reg = 0;
    SET_REG_FIELD(0, reg, 11, 0, mtx[4]);
    SET_REG_FIELD(0, reg, 11, 11, mtx[5]);
    SET_REG_FIELD(0, reg, 2, 22, (scale_exp >> 4) & 3);
    SET_REG_FIELD(0, reg, 8, 24, id * 3 + 8);
    GX_WRITE_SOME_REG5(0x61, reg);

    gx->bpSent = 0;
}

void GXSetIndTexCoordScale(GXIndTexStageID ind_state, GXIndTexScale scale_s, GXIndTexScale scale_t)
{
    switch (ind_state) {
    case GX_INDTEXSTAGE0:
        SET_REG_FIELD(0xEA, gx->IndTexScale0, 4, 0, scale_s);
        SET_REG_FIELD(0xEB, gx->IndTexScale0, 4, 4, scale_t);
        SET_REG_FIELD(0xEC, gx->IndTexScale0, 8, 24, 0x25);
        GX_WRITE_SOME_REG5(0x61, gx->IndTexScale0);
        break;
    case GX_INDTEXSTAGE1:
        SET_REG_FIELD(0xF0, gx->IndTexScale0, 4, 8, scale_s);
        SET_REG_FIELD(0xF1, gx->IndTexScale0, 4, 12, scale_t);
        SET_REG_FIELD(0xF2, gx->IndTexScale0, 8, 24, 0x25);
        GX_WRITE_SOME_REG5(0x61, gx->IndTexScale0);
        break;
    case GX_INDTEXSTAGE2:
        SET_REG_FIELD(0xF6, gx->IndTexScale1, 4, 0, scale_s);
        SET_REG_FIELD(0xF7, gx->IndTexScale1, 4, 4, scale_t);
        SET_REG_FIELD(0xF8, gx->IndTexScale1, 8, 24, 0x26);
        GX_WRITE_SOME_REG5(0x61, gx->IndTexScale1);
        break;
    case GX_INDTEXSTAGE3:
        SET_REG_FIELD(0xFC, gx->IndTexScale1, 4, 8, scale_s);
        SET_REG_FIELD(0xFD, gx->IndTexScale1, 4, 12, scale_t);
        SET_REG_FIELD(0xFE, gx->IndTexScale1, 8, 24, 0x26);
        GX_WRITE_SOME_REG5(0x61, gx->IndTexScale1);
        break;
    default:
        break;
    }
    gx->bpSent = 0;
}

void GXSetIndTexOrder(GXIndTexStageID ind_stage, GXTexCoordID tex_coord, GXTexMapID tex_map)
{
    switch (ind_stage) {
    case GX_INDTEXSTAGE0:
        SET_REG_FIELD(0, gx->iref, 3, 0, tex_map);
        SET_REG_FIELD(0, gx->iref, 3, 3, tex_coord);
        break;
    case GX_INDTEXSTAGE1:
        SET_REG_FIELD(0, gx->iref, 3, 6, tex_map);
        SET_REG_FIELD(0, gx->iref, 3, 9, tex_coord);
        break;
    case GX_INDTEXSTAGE2:
        SET_REG_FIELD(0, gx->iref, 3, 12, tex_map);
        SET_REG_FIELD(0, gx->iref, 3, 15, tex_coord);
        break;
    case GX_INDTEXSTAGE3:
        SET_REG_FIELD(0, gx->iref, 3, 18, tex_map);
        SET_REG_FIELD(0, gx->iref, 3, 21, tex_coord);
        break;
    }
    GX_WRITE_SOME_REG5(0x61, gx->iref);
    gx->dirtyState |= 3;
    gx->bpSent = 0;
}

void GXSetNumIndStages(u8 nIndStages)
{
    SET_REG_FIELD(0x147, gx->genMode, 3, 16, nIndStages);
    gx->dirtyState |= 6;
}

void GXSetTevDirect(GXTevStageID tev_stage)
{
    GXSetTevIndirect(tev_stage, GX_INDTEXSTAGE0, GX_ITF_8, GX_ITB_NONE,
                     GX_ITM_OFF, GX_ITW_OFF, GX_ITW_OFF, 0U, 0, 0);
}
void GXSetTevIndWarp(GXTevStageID tev_stage, GXIndTexStageID ind_stage, GXBool signed_offset, GXBool replace_mode, GXIndTexMtxID matrix_sel)
{
    GXIndTexWrap wrap = replace_mode ? GX_ITW_0 : GX_ITW_OFF;

    GXSetTevIndirect(tev_stage, ind_stage, GX_ITF_8, signed_offset ? GX_ITB_STU : GX_ITB_NONE,
                     matrix_sel, wrap, wrap, 0U, 0, 0);
}


void __GXUpdateBPMask(void)
{
    u32 nIndStages;
    u32 i;
    u32 tmap;
    u32 new_imask;
    u32 nStages;
    u32 new_dmask;

    new_imask = 0;
    new_dmask = 0;
    nIndStages = GET_REG_FIELD(gx->genMode, 3, 16);
    for (i = 0; i < nIndStages; i++) {
        switch (i) {
        case 0:
            tmap = GET_REG_FIELD(gx->iref, 3, 0);
            break;
        case 1:
            tmap = GET_REG_FIELD(gx->iref, 3, 6);
            break;
        case 2:
            tmap = GET_REG_FIELD(gx->iref, 3, 12);
            break;
        case 3:
            tmap = GET_REG_FIELD(gx->iref, 3, 18);
            break;
        }
        new_imask |= 1 << tmap;
    }

    if ((u8)gx->bpMask != new_imask) {
        SET_REG_FIELD(0x26E, gx->bpMask, 8, 0, new_imask);
        GX_WRITE_SOME_REG5(0x61, gx->bpMask);
        gx->bpSent = 0;
    }
}

void __GXFlushTextureState(void)
{
    GX_WRITE_SOME_REG5(0x61, gx->bpMask);
    gx->bpSent = 0;
}
