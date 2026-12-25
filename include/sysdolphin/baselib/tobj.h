#ifndef SYSDOLPHIN_BASELIB_TOBJ_H
#define SYSDOLPHIN_BASELIB_TOBJ_H

#include "common.h"
#include "dolphin/gx.h"

typedef struct TexInfo { u32 lut; u32 fmt; s32 tlut_name; u16 n_entries; } TexInfo;
typedef struct DrawInfo { u32 img_ptr; u16 width; u16 height; GXTexFmt format; u32 mipmap; f32 minLOD; f32 maxLOD; } DrawInfo;
typedef struct MatInfo { s32 minFilt; f32 LODBias; u8 bias_clamp; u8 edgeLODEnable; s32 max_anisotropy; } MatInfo;
typedef struct DrawNode { u8 pad0[8]; struct DrawNode *next; s32 id; u8 pad10[0x30]; s32 wrap_s; s32 wrap_t; u8 pad48[0xC]; s32 magFilt; DrawInfo *imagedesc; TexInfo *tlut; MatInfo *lod; u8 pad64[8]; TexInfo **tluttbl; u8 tlut_no; } DrawNode;
typedef struct N8013A6DC { u8 pad0[8]; struct N8013A6DC *next; s32 id; s32 src; s32 mtxid; u8 pad18[0x4C - 0x18]; u32 flags; u8 pad50[0xA4 - 0x50]; s32 coord; } N8013A6DC;
typedef struct N8013B9C0 {
    char pad0[8];
    struct N8013B9C0 *next;
    s32 id;
    u32 src;
    u32 mtxid;
    char pad18[0x34];
    u32 flags;
    char pad50[0x54];
    s32 coord;
} N8013B9C0;
typedef struct Node8013A978 {
    char pad0[8];
    struct Node8013A978 *next;
    s32 id;
    char pad10[0x3C];
    u32 flags;
    char pad50[0x54];
    s32 coord;
} Node8013A978;

void HSD_TObjAddAnimAll(s32 arg0, s32 arg1);
void HSD_TObjReqAnimAllByFlags(s32 a, s32 b, f32 farg0);
void HSD_TObjAnimAll(void *arg0);
void **HSD_TObjLoadDesc(void **arg0);
s32 HSD_TlutLoadDesc(void *arg0);
s32 HSD_TObjTevLoadDesc(void *arg0);
u32 *_HSD_TObjGetCurrentByType(u32 *arg0, u32 arg1);
void HSD_TObjSetupTextureCoordGen(N8013A6DC *tobj);
void HSD_TObjSetupVolatileTev(Node8013A978 *node);
void MakeColorGenTExp(int a1, char *obj, int *out1, int *out2, int a5, int flag);
void TObjMakeTExp(char *obj, int a1, int mask, int *out1, int *out2, int a5);
s32 HSD_TObjAssignResources(N8013B9C0 *head);
void HSD_TObjSetup(DrawNode *node);
s32 HSD_TexCoordID2TexGenSrc(u32 arg0);
s32 HSD_Index2TexCoord(u32 arg0);
s32 HSD_Index2TexMtx(u32 arg0);
s32 HSD_Index2TexMap(u32 arg0);
void HSD_TObjRemoveAll(void *arg0);
void *HSD_TObjAlloc(void);
void HSD_TObjFree(void **arg0);
s32 HSD_TlutAlloc(void);
void HSD_TlutRemove(u32 arg0);
s32 HSD_TObjTevAlloc(void);
s32 HSD_ImageDescAlloc(void);
void HSD_ImageDescFree(void *a);
void TObjRelease(void *self);
void TObjAmnesia(void *self);
void TObjInfoInit(void);

#endif
