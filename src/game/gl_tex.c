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
    switch (fmt) {
    case 0:
    case 8:
    case 14:
        return (((w + 7) & ~7) / 2) * ((h + 7) & ~7);
    case 1:
    case 2:
    case 9:
        return ((w + 7) & ~7) * ((h + 3) & ~3);
    case 3:
    case 4:
    case 5:
    case 10:
        return (((w + 3) & ~3) * ((h + 3) & ~3)) << 1;
    case 6:
        return (((w + 3) & ~3) * ((h + 3) & ~3)) << 2;
    default:
        return 0;
    }
}

void fn_8001A5DC(s32 *a, s16 b, s16 c, s16 d, s32 e) {
    fn_80008924((char *)0, a, *a);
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
    extern void GXInitTexObj();
    extern void GXInitTexObjCI();
    extern void GXLoadTexObj();
    extern void GXInitTlutObj(void *, void *, u32, u16);
    extern void GXLoadTlut();
    extern void GXSetTevColorIn();
    extern void GXSetTevAlphaIn();
    extern void GXSetTevColorOp();
    extern void GXSetTevAlphaOp();
    extern void GXSetTevColor();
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
    extern GlTexData lbl_8017C480;
    extern s32 lbl_801FD9E0;
    extern char lbl_801FD9E8[];
    f32 vmtx[3][4];
    char tlut[12];
    char tex[0x20];
    f32 tmtx[3][4];
    s32 color;
    GlTexData *data = &lbl_8017C480;
    GlTexImage *image = table->image[no];

    data->vtx[1][0] = 0.1 * (f32)image->width / 4.0;
    data->vtx[0][1] = 0.1 * (f32)image->height / 2.0;
    data->vtx[0][0] = -(0.1 * (f32)image->width) / 4.0;
    data->vtx[1][1] = 0.1 * (f32)image->height / 2.0;
    data->vtx[3][0] = -(0.1 * (f32)image->width) / 4.0;
    data->vtx[2][1] = 0.0f;
    data->vtx[2][0] = 0.1 * (f32)image->width / 4.0;
    data->vtx[3][1] = 0.0f;
    DCFlushRange(data->vtx, 0x20);
    GXInvalidateVtxCache();
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), vmtx);
    GXLoadPosMtxImm(vmtx, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetArray(9, data->vtx, 8);
    GXSetArray(0xD, data->tex, 8);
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
    color = lbl_801FD9E0;
    GXSetTevColor(1, &color);
    GXSetZMode(1, 7, 0);
    PSMTXIdentity(tmtx);
    GXLoadTexMtxImm(tmtx, 0x1E, 1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    switch (image->fmt) {
    case 8:
    case 9:
        GXInitTlutObj(tlut, (&image->data[image->num])[pal], image->tlut_fmt, image->fmt == 8 ? 0x10 : 0x100);
        GXLoadTlut(tlut, 0);
        GXInitTexObjCI(tex, image->data[img], (u16)image->width, (u16)image->height, image->fmt, 0, 0, 0, 0);
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 14:
        GXInitTexObj(tex, image->data[img], (u16)image->width, (u16)image->height, image->fmt, 0, 0, 0);
        break;
    default:
        __assert(data->file, 0x14A, lbl_801FD9E8);
        break;
    }
    GXLoadTexObj(tex, 0);
    GXCallDisplayList(data->dlist, 0x20);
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
