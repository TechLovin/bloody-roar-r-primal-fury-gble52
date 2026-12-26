/* 0x8001A544-0x8001AD70. Original file name, from an assert; boundaries from constant pools. */
#include "common.h"
#include "auto/text_800086DC.h"
#include "game/gl_tex.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/shadow.h"
#include "sysdolphin/baselib/state.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"
#include "dolphin/os.h"

typedef struct GlTexColor {
    u8 r, g, b, a;
} GlTexColor;

static f32 tex_vtx[4][2] = { { -5.0f, 10.0f }, { 5.0f, 10.0f }, { 5.0f, 0.0f }, { -5.0f, 0.0f } };
static f32 tex_st[4][2] = { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f }, { 0.0f, 1.0f } };
static u8 tex_dlist[0x30] = { 0x80, 0x00, 0x04, 0x00, 0x00, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03 };
static GlTexColor tex_color = { 0xFF, 0xFF, 0xFF, 0xFF };

s32 texGetSize(u32 fmt, s32 w, s32 h) {
    s32 size;

    switch (fmt) {
    case 0:
    case 8:
    case 14:
        size = (((w + 7) & ~7) / 2) * ((h + 7) & ~7);
        break;
    case 1:
    case 2:
    case 9:
        size = ((w + 7) & ~7) * ((h + 3) & ~3);
        break;
    case 3:
    case 4:
    case 5:
    case 10:
        size = (((w + 3) & ~3) * ((h + 3) & ~3)) * 2;
        break;
    case 6:
        size = (((w + 3) & ~3) * ((h + 3) & ~3)) * 4;
        break;
    default:
        size = 0;
        break;
    }
    return size;
}

void texPrintInfo(Txg *table, s32 no, s32 img, s32 pal, s32 arg4) {
    s32 size = texGetSize(table->entries[no]->type, table->entries[no]->width, table->entries[no]->height);

    dbgPrintf("tex %x numTexGroup %d\n", table, table->count);
    dbgPrintf("GroupNo %3d %x\n", no, table->entries[no]);
    dbgPrintf("Size    %3dKB(%d)\n", (size * table->entries[no]->count + 1) / 1024, size * table->entries[no]->count);
    dbgPrintf("num     %3d\n", table->entries[no]->count);
    dbgPrintf("fmt     ");
    switch (table->entries[no]->type) {
    case 8:
        dbgPrintf("GX_TF_C4    \n");
        break;
    case 9:
        dbgPrintf("GX_TF_C8    \n");
        break;
    case 10:
        dbgPrintf("GX_TF_C14X2 \n");
        break;
    case 0:
        dbgPrintf("GX_TF_I4    \n");
        break;
    case 1:
        dbgPrintf("GX_TF_I8    \n");
        break;
    case 2:
        dbgPrintf("GX_TF_IA4   \n");
        break;
    case 3:
        dbgPrintf("GX_TF_IA8   \n");
        break;
    case 4:
        dbgPrintf("GX_TF_RGB565\n");
        break;
    case 5:
        dbgPrintf("GX_TF_RGB5A3\n");
        break;
    case 6:
        dbgPrintf("GX_TF_RGBA8 \n");
        break;
    case 14:
        dbgPrintf("GX_TF_CMPR  \n");
        break;
    default:
        dbgPrintf("%x\n", table->entries[no]->type);
        break;
    }
    dbgPrintf("tlutfmt ");
    switch (table->entries[no]->tlutFormat) {
    case 0:
        dbgPrintf("GX_TL_IA8   \n");
        break;
    case 1:
        dbgPrintf("GX_TL_RGB565\n");
        break;
    case 2:
        dbgPrintf("GX_TL_RGB5A3\n");
        break;
    default:
        dbgPrintf("%x\n", table->entries[no]->tlutFormat);
        break;
    }
    dbgPrintf("width   %3d\nheight  %3d\npalnum  %3d\npalflag %08x\n", table->entries[no]->width,
                table->entries[no]->height, table->entries[no]->paletteCount, table->entries[no]->flags);
    dbgPrintf("TexNo   %3d %x\n", img, table->entries[no]->data[img]);
    dbgPrintf("TexSize %3dKB(%d)\n", (size + 1) / 1024, size);
    dbgPrintf("TlutNo  %3d %x\n", pal, table->entries[no]->data[table->entries[no]->count + pal]);
}

void texDrawPreview(Txg *table, s32 no, s32 img, s32 pal, s32 arg4) {
    f32 vmtx[3][4];
    char tlut[12];
    char tex[0x20];
    f32 tmtx[3][4];
    TxgEntry *image = table->entries[no];
    void **palette;

    tex_vtx[1][0] = 0.1 * (f32)image->width / 4.0;
    tex_vtx[0][1] = 0.1 * (f32)image->height / 2.0;
    tex_vtx[0][0] = -(0.1 * (f32)image->width) / 4.0;
    tex_vtx[1][1] = 0.1 * (f32)image->height / 2.0;
    tex_vtx[3][0] = -(0.1 * (f32)image->width) / 4.0;
    tex_vtx[2][1] = 0.0f;
    tex_vtx[2][0] = 0.1 * (f32)image->width / 4.0;
    tex_vtx[3][1] = 0.0f;
    DCFlushRange(tex_vtx, 0x20);
    GXInvalidateVtxCache();
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), vmtx);
    GXLoadPosMtxImm(vmtx, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetArray(9, tex_vtx, 8);
    GXSetArray(0xD, tex_st, 8);
    GXSetVtxDesc(9, 2);
    GXSetVtxDesc(0xD, 2);
    GXSetVtxAttrFmt(0, 9, 0, 4, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    GXSetZCompLoc(0);
    GXSetColorUpdate(1);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTevOrder(0, 0, 0, 0xFF);
    GXSetTevColorOp(0, 0, 0, 0, 0, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 0, 0);
    GXSetTevColorIn(0, 0xF, 2, 8, 0xF);
    GXSetTevAlphaIn(0, 7, 6, 4, 7);
    GXSetTevColor(1, *(GXColor *) &tex_color);
    GXSetZMode(1, 7, 0);
    PSMTXIdentity(tmtx);
    GXLoadTexMtxImm(tmtx, 0x1E, 1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    switch (image->type) {
    case 8:
    case 9:
        palette = (void **) &image->data[image->count];
        GXInitTlutObj((GXTlutObj *) tlut, palette[pal], image->tlutFormat, image->type == 8 ? 0x10 : 0x100);
        GXLoadTlut((GXTlutObj *) tlut, 0);
        GXInitTexObjCI((GXTexObj *) tex, (void *) image->data[img], image->width, image->height, image->type, 0, 0, 0, 0);
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 14:
        GXInitTexObj((GXTexObj *) tex, (void *) image->data[img], image->width, image->height, image->type, 0, 0, 0);
        break;
    default:
        __assert("gl_tex.c", 0x14A, "0");
        break;
    }
    GXLoadTexObj((GXTexObj *) tex, 0);
    GXCallDisplayList(tex_dlist, 0x20);
    HSD_StateInvalidate(-1);
}

void modelRemoveShadows(Model *model) {
    s32 i;
    if (model != NULL) {
        for (i = 0; i < 2; i++) {
            if (model->shadows[i] != NULL) {
                HSD_ShadowRemove(model->shadows[i]);
            }
        }
    }
}
