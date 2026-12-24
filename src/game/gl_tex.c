/* 0x8001A544-0x8001AD70. Original file name, from an assert; boundaries from constant pools. */
#include "common.h"

extern s32 fn_80008924(const char *, ...);
extern void PSMTXIdentity(void *);
extern void __assert(void *, int, void *);
s32 fn_80008924(const char *fmt, ...);
void fn_8001AD14(u8 *);
void PSMTXIdentity(void *);

typedef struct GlTexImage {
    u32 num;
    u32 fmt;
    u32 tlut_fmt;
    u32 width;
    u32 height;
    u16 palnum;
    u16 palflag;
    void *data[1];
} GlTexImage;

typedef struct GlTexTable {
    u32 num;
    GlTexImage *image[1];
} GlTexTable;

typedef struct GlTexColor {
    u8 r, g, b, a;
} GlTexColor;

static f32 tex_vtx[4][2] = { { -5.0f, 10.0f }, { 5.0f, 10.0f }, { 5.0f, 0.0f }, { -5.0f, 0.0f } };
static f32 tex_st[4][2] = { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f }, { 0.0f, 1.0f } };
static u8 tex_dlist[0x30] = { 0x80, 0x00, 0x04, 0x00, 0x00, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03 };
static GlTexColor tex_color = { 0xFF, 0xFF, 0xFF, 0xFF };

typedef struct GlTexData {
    f32 vtx[4][2];
    f32 tex[4][2];
    u8 dlist[0x290];
    char file[0xC];
} GlTexData;

s32 fn_8001A544(u32 fmt, s32 w, s32 h) {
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

void fn_8001A5DC(GlTexTable *table, s32 no, s32 img, s32 pal, s32 arg4) {
    u32 fmt = table->image[no]->fmt;
    s32 width = table->image[no]->width;
    s32 height = table->image[no]->height;
    s32 size = fn_8001A544(fmt, width, height);

    fn_80008924("tex %x numTexGroup %d\n", table, table->num);
    fn_80008924("GroupNo %3d %x\n", no, table->image[no]);
    fn_80008924("Size    %3dKB(%d)\n", (size * table->image[no]->num + 1) / 1024, size * table->image[no]->num);
    fn_80008924("num     %3d\n", table->image[no]->num);
    fn_80008924("fmt     ");
    switch (table->image[no]->fmt) {
    case 8:
        fn_80008924("GX_TF_C4    \n");
        break;
    case 9:
        fn_80008924("GX_TF_C8    \n");
        break;
    case 10:
        fn_80008924("GX_TF_C14X2 \n");
        break;
    case 0:
        fn_80008924("GX_TF_I4    \n");
        break;
    case 1:
        fn_80008924("GX_TF_I8    \n");
        break;
    case 2:
        fn_80008924("GX_TF_IA4   \n");
        break;
    case 3:
        fn_80008924("GX_TF_IA8   \n");
        break;
    case 4:
        fn_80008924("GX_TF_RGB565\n");
        break;
    case 5:
        fn_80008924("GX_TF_RGB5A3\n");
        break;
    case 6:
        fn_80008924("GX_TF_RGBA8 \n");
        break;
    case 14:
        fn_80008924("GX_TF_CMPR  \n");
        break;
    default:
        fn_80008924("%x\n", table->image[no]->fmt);
        break;
    }
    fn_80008924("tlutfmt ");
    switch (table->image[no]->tlut_fmt) {
    case 0:
        fn_80008924("GX_TL_IA8   \n");
        break;
    case 1:
        fn_80008924("GX_TL_RGB565\n");
        break;
    case 2:
        fn_80008924("GX_TL_RGB5A3\n");
        break;
    default:
        fn_80008924("%x\n", table->image[no]->tlut_fmt);
        break;
    }
    fn_80008924("width   %3d\nheight  %3d\npalnum  %3d\npalflag %08x\n", table->image[no]->width,
                table->image[no]->height, table->image[no]->palnum, table->image[no]->palflag);
    fn_80008924("TexNo   %3d %x\n", img, table->image[no]->data[img]);
    fn_80008924("TexSize %3dKB(%d)\n", (size + 1) / 1024, size);
    fn_80008924("TlutNo  %3d %x\n", pal, table->image[no]->data[table->image[no]->num + pal]);
}

void fn_8001A908(GlTexTable *table, s32 no, s32 img, s32 pal, s32 arg4) {
    extern void DCFlushRange();
    extern void GXSetVtxDesc();
    extern void GXClearVtxDesc();
    extern void GXSetVtxAttrFmt();
    extern void GXSetArray();
    extern void GXInvalidateVtxCache();
    extern void GXSetTexCoordGen2();
    extern void GXSetNumTexGens();
    extern void GXSetCullMode();
    extern void GXInitTexObj(void *, void *, u16, u16, u32, u32, u32, u8);
    extern void GXInitTexObjCI(void *, void *, u16, u16, u32, u32, u32, u8, u32);
    extern void GXLoadTexObj();
    extern void GXInitTlutObj(void *, void *, u32, u16);
    extern void GXLoadTlut();
    extern void GXSetTevColorIn();
    extern void GXSetTevAlphaIn();
    extern void GXSetTevColorOp();
    extern void GXSetTevAlphaOp();
    extern void GXSetTevColor(s32, GlTexColor);
    extern void GXSetTevOrder();
    extern void GXSetNumTevStages();
    extern void GXSetColorUpdate();
    extern void GXSetZMode();
    extern void GXSetZCompLoc();
    extern void GXCallDisplayList();
    extern void GXLoadPosMtxImm();
    extern void GXSetCurrentMtx();
    extern void GXLoadTexMtxImm();
    extern void HSD_StateInvalidate();
    extern void HSD_CObjGetViewingMtx();
    extern void *HSD_CObjGetCurrent();
    f32 vmtx[3][4];
    char tlut[12];
    char tex[0x20];
    f32 tmtx[3][4];
    GlTexImage *image = table->image[no];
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
    GXSetTevColor(1, tex_color);
    GXSetZMode(1, 7, 0);
    PSMTXIdentity(tmtx);
    GXLoadTexMtxImm(tmtx, 0x1E, 1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    switch (image->fmt) {
    case 8:
    case 9:
        palette = &image->data[image->num];
        GXInitTlutObj(tlut, palette[pal], image->tlut_fmt, image->fmt == 8 ? 0x10 : 0x100);
        GXLoadTlut(tlut, 0);
        GXInitTexObjCI(tex, image->data[img], image->width, image->height, image->fmt, 0, 0, 0, 0);
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 14:
        GXInitTexObj(tex, image->data[img], image->width, image->height, image->fmt, 0, 0, 0);
        break;
    default:
        __assert("gl_tex.c", 0x14A, "0");
        break;
    }
    GXLoadTexObj(tex, 0);
    GXCallDisplayList(tex_dlist, 0x20);
    HSD_StateInvalidate(-1);
}

void fn_8001AD14(u8 *arg0) {
    s32 i;
    if (arg0 != NULL) {
        for (i = 0; i < 2; i++) {
            if (*(u32 *)(arg0 + 0x110 + i * 4) != 0) {
                HSD_ShadowRemove(*(u32 *)(arg0 + 0x110 + i * 4));
            }
        }
    }
}
