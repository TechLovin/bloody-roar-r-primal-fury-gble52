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
    u32 unk_0x14;
    void *data[1];
} GlTexImage;

typedef struct GlTexTable {
    u32 num;
    GlTexImage *image[1];
} GlTexTable;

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

void fn_8001A908(u32 **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern void DCFlushRange();
    extern void PSMTXIdentity();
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
    extern void GXInitTlutObj();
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
    extern void __assert();
    extern f32 lbl_8017C480[];
    extern s32 lbl_801FD9E0;
    extern char lbl_801FD9E8[];
    extern f64 lbl_80200308, lbl_80200310, lbl_80200318;
    extern f32 lbl_80200320;
    char sp84[0x30];
    char sp78[12];
    char sp58[0x20];
    char sp28[0x30];
    s32 sp24;
    f32 *t = lbl_8017C480;
    u32 *o = arg0[arg1 + 1];
    t[2] = lbl_80200308 * (f32)o[3] * lbl_80200310;
    t[1] = lbl_80200308 * (f32)o[4] * lbl_80200318;
    t[0] = -(lbl_80200308 * (f32)o[3]) * lbl_80200310;
    t[3] = lbl_80200308 * (f32)o[4] * lbl_80200318;
    t[6] = -(lbl_80200308 * (f32)o[3]) * lbl_80200310;
    t[5] = lbl_80200320;
    t[4] = lbl_80200308 * (f32)o[3] * lbl_80200310;
    t[7] = lbl_80200320;
    DCFlushRange(t, 0x20);
    GXInvalidateVtxCache();
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), sp84);
    GXLoadPosMtxImm(sp84, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetArray(9, t, 8);
    GXSetArray(0xD, t + 8, 8);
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
    sp24 = lbl_801FD9E0;
    GXSetTevColor(1, &sp24);
    GXSetZMode(1, 7, 0);
    PSMTXIdentity(sp28);
    GXLoadTexMtxImm(sp28, 0x1E, 1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    if (o[1] < 10) {
        if (o[1] == 7) goto bad;
        if (o[1] < 7) {
            if ((s32)o[1] < 0) goto bad;
            goto small;
        }
        GXInitTlutObj(sp78, o[6 + o[0] + arg3], o[2], o[1] == 8 ? 0x10 : 0x100);
        GXLoadTlut(sp78, 0);
        GXInitTexObjCI(sp58, o[6 + arg2], (u16)o[3], (u16)o[4], o[1], 0, 0, 0, 0);
    } else if (o[1] != 14) {
bad:
        __assert((char *)t + 0x2D0, 0x14A, lbl_801FD9E8);
    } else {
small:
        GXInitTexObj(sp58, o[6 + arg2], (u16)o[3], (u16)o[4], 0, 0, 0);
    }
    GXLoadTexObj(sp58, 0);
    GXCallDisplayList((char *)t + 0x40, 0x20);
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
