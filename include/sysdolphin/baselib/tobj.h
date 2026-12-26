#ifndef SYSDOLPHIN_BASELIB_TOBJ_H
#define SYSDOLPHIN_BASELIB_TOBJ_H

#include "common.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"
#include "sysdolphin/baselib/aobj.h"
#include "sysdolphin/baselib/object.h"
#include "sysdolphin/baselib/texp.h"

typedef struct HSD_ImageDesc {
    /* 0x00 */ void *img_ptr;
    /* 0x04 */ u16 width;
    /* 0x06 */ u16 height;
    /* 0x08 */ GXTexFmt format;
    /* 0x0C */ u32 mipmap;
    /* 0x10 */ f32 minLOD;
    /* 0x14 */ f32 maxLOD;
} HSD_ImageDesc;

/* The palette of a texture. */
typedef struct HSD_Tlut {
    /* 0x00 */ void *lut;
    /* 0x04 */ GXTlutFmt fmt;
    /* 0x08 */ u32 tlut_name;
    /* 0x0C */ u16 n_entries;
} HSD_Tlut;

typedef struct HSD_TlutDesc {
    /* 0x00 */ void *lut;
    /* 0x04 */ GXTlutFmt fmt;
    /* 0x08 */ u32 tlut_name;
    /* 0x0C */ u16 n_entries;
} HSD_TlutDesc;

typedef struct HSD_TexLODDesc {
    /* 0x00 */ GXTexFilter minFilt;
    /* 0x04 */ f32 LODBias;
    /* 0x08 */ u8 bias_clamp;
    /* 0x09 */ u8 edgeLODEnable;
    /* 0x0C */ GXAnisotropy max_anisotropy;
} HSD_TexLODDesc;

/* How the texture's color is combined with the constant colors before it is applied. */
typedef struct HSD_TObjTev {
    /* 0x00 */ u8 color_op;
    /* 0x01 */ u8 alpha_op;
    /* 0x02 */ u8 color_bias;
    /* 0x03 */ u8 alpha_bias;
    /* 0x04 */ u8 color_scale;
    /* 0x05 */ u8 alpha_scale;
    /* 0x06 */ u8 color_clamp;
    /* 0x07 */ u8 alpha_clamp;
    /* 0x08 */ u8 color_in[4];
    /* 0x0C */ u8 alpha_in[4];
    /* 0x10 */ GXColor konst;
    /* 0x14 */ GXColor tev0;
    /* 0x18 */ GXColor tev1;
    /* 0x1C */ u32 active;
} HSD_TObjTev;

/* A texture of a material. */
typedef struct HSD_TObj {
    /* 0x00 */ HSD_Obj parent;
    /* 0x08 */ struct HSD_TObj *next;
    /* 0x0C */ GXTexMapID id;
    /* 0x10 */ GXTexGenSrc src;
    /* 0x14 */ u32 mtxid;
    /* 0x18 */ Quaternion rotate;
    /* 0x28 */ Vec scale;
    /* 0x34 */ Vec translate;
    /* 0x40 */ GXTexWrapMode wrap_s;
    /* 0x44 */ GXTexWrapMode wrap_t;
    /* 0x48 */ u8 repeat_s;
    /* 0x49 */ u8 repeat_t;
    /* 0x4C */ u32 flags;
    /* 0x50 */ f32 blending;
    /* 0x54 */ GXTexFilter magFilt;
    /* 0x58 */ HSD_ImageDesc *imagedesc;
    /* 0x5C */ HSD_Tlut *tlut;
    /* 0x60 */ HSD_TexLODDesc *lod;
    /* 0x64 */ HSD_AObj *aobj;
    /* 0x68 */ HSD_ImageDesc **imagetbl;
    /* 0x6C */ HSD_Tlut **tluttbl;
    /* 0x70 */ u8 tlut_no;
    /* 0x74 */ Mtx mtx;
    /* 0xA4 */ GXTexCoordID coord;
    /* 0xA8 */ HSD_TObjTev *tev;
} HSD_TObj;

typedef struct HSD_TObjDesc {
    /* 0x00 */ char *class_name;
    /* 0x04 */ struct HSD_TObjDesc *next;
    /* 0x08 */ GXTexMapID id;
    /* 0x0C */ GXTexGenSrc src;
    /* 0x10 */ Vec rotate;
    /* 0x1C */ Vec scale;
    /* 0x28 */ Vec translate;
    /* 0x34 */ GXTexWrapMode wrap_s;
    /* 0x38 */ GXTexWrapMode wrap_t;
    /* 0x3C */ u8 repeat_s;
    /* 0x3D */ u8 repeat_t;
    /* 0x40 */ u32 flags;
    /* 0x44 */ f32 blending;
    /* 0x48 */ GXTexFilter magFilt;
    /* 0x4C */ HSD_ImageDesc *imagedesc;
    /* 0x50 */ HSD_TlutDesc *tlutdesc;
    /* 0x54 */ HSD_TexLODDesc *lod;
    /* 0x58 */ HSD_TObjTev *tevdesc;
} HSD_TObjDesc;

typedef struct HSD_TexAnim {
    /* 0x00 */ struct HSD_TexAnim *next;
    /* 0x04 */ GXTexMapID id;
    /* 0x08 */ HSD_AObjDesc *aobjdesc;
    /* 0x0C */ HSD_ImageDesc **imagetbl;
    /* 0x10 */ HSD_TlutDesc **tluttbl;
    /* 0x14 */ u16 n_imagetbl;
    /* 0x16 */ u16 n_tluttbl;
} HSD_TexAnim;

typedef struct HSD_TObjInfo {
    /* 0x00 */ HSD_ObjInfo parent;
    /* 0x3C */ void (*make_mtx)(HSD_TObj *tobj);
    /* 0x40 */ s32 (*load)(HSD_TObj *tobj, HSD_TObjDesc *desc);
    /* 0x44 */ void (*make_texp)(HSD_TObj *tobj, u32 lightmap, u32 lightmap_done, HSD_TExp **c, HSD_TExp **a, HSD_TExp **list);
    /* 0x48 */ HSD_ObjUpdateFunc update;
} HSD_TObjInfo;

extern HSD_TObjInfo hsdTObj;

#define HSD_TOBJ_METHOD(o) ((HSD_TObjInfo *) ((HSD_Class *) (o))->class_info)

void HSD_TObjAddAnimAll(HSD_TObj *tobj, HSD_TexAnim *texanim);
void HSD_TObjReqAnimAllByFlags(HSD_TObj *tobj, u32 flags, f32 frame);
void HSD_TObjAnimAll(HSD_TObj *tobj);
HSD_TObj *HSD_TObjLoadDesc(HSD_TObjDesc *desc);
HSD_Tlut *HSD_TlutLoadDesc(HSD_TlutDesc *desc);
HSD_TObjTev *HSD_TObjTevLoadDesc(HSD_TObjTev *desc);
HSD_TObj *_HSD_TObjGetCurrentByType(HSD_TObj *from, u32 mapping);
void HSD_TObjSetupTextureCoordGen(HSD_TObj *tobj);
void HSD_TObjSetupVolatileTev(HSD_TObj *tobj, u32 unusedRendermode);
void MakeColorGenTExp(u32 unusedLightmap, HSD_TObj *tobj, HSD_TExp **c, HSD_TExp **a, HSD_TExp **list, int unusedRepeat);
void TObjMakeTExp(HSD_TObj *tobj, u32 lightmap, u32 lightmap_done, HSD_TExp **c, HSD_TExp **a, HSD_TExp **list);
s32 HSD_TObjAssignResources(HSD_TObj *tobj_top);
void HSD_TObjSetup(HSD_TObj *tobj);
s32 HSD_TexCoordID2TexGenSrc(u32 coord);
s32 HSD_Index2TexCoord(u32 index);
s32 HSD_Index2TexMtx(u32 index);
s32 HSD_Index2TexMap(u32 index);
void HSD_TObjRemoveAll(HSD_TObj *tobj);
HSD_TObj *HSD_TObjAlloc(void);
void HSD_TObjFree(HSD_TObj *tobj);
HSD_Tlut *HSD_TlutAlloc(void);
void HSD_TlutRemove(HSD_Tlut *tlut);
HSD_TObjTev *HSD_TObjTevAlloc(void);
HSD_ImageDesc *HSD_ImageDescAlloc(void);
void HSD_ImageDescFree(HSD_ImageDesc *desc);
void TObjRelease(void *self);
void TObjAmnesia(HSD_ClassInfo *info);
void TObjInfoInit(void);

#endif
