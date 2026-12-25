#ifndef SYSDOLPHIN_BASELIB_MOBJ_H
#define SYSDOLPHIN_BASELIB_MOBJ_H

#include "common.h"
#include "dolphin/gx.h"
#include "sysdolphin/baselib/aobj.h"
#include "sysdolphin/baselib/class.h"
#include "sysdolphin/baselib/state.h"
#include "sysdolphin/baselib/texp.h"
#include "sysdolphin/baselib/tobj.h"

typedef struct HSD_Material {
    /* 0x00 */ GXColor ambient;
    /* 0x04 */ GXColor diffuse;
    /* 0x08 */ GXColor specular;
    /* 0x0C */ f32 alpha;
    /* 0x10 */ f32 shininess;
} HSD_Material;

/* A material. Its texture environment is an expression tree that is compiled into TEV stages. */
typedef struct HSD_MObj {
    /* 0x00 */ HSD_Class parent;
    /* 0x04 */ u32 rendermode;
    /* 0x08 */ HSD_TObj *tobj;
    /* 0x0C */ HSD_Material *mat;
    /* 0x10 */ HSD_PEDesc *pe;
    /* 0x14 */ HSD_AObj *aobj;
    /* 0x18 */ HSD_TExpTevDesc *tevdesc;
    /* 0x1C */ HSD_TExp *texp;
} HSD_MObj;

typedef struct HSD_MObjDesc {
    /* 0x00 */ char *class_name;
    /* 0x04 */ u32 rendermode;
    /* 0x08 */ HSD_TObjDesc *texdesc;
    /* 0x0C */ HSD_Material *mat;
    /* 0x10 */ void *renderdesc;
    /* 0x14 */ HSD_PEDesc *pedesc;
} HSD_MObjDesc;

typedef struct HSD_MatAnim {
    /* 0x00 */ struct HSD_MatAnim *next;
    /* 0x04 */ HSD_AObjDesc *aobjdesc;
    /* 0x08 */ HSD_TexAnim *texanim;
    /* 0x0C */ void *renderanim;
} HSD_MatAnim;

typedef struct HSD_MObjInfo {
    /* 0x00 */ HSD_ClassInfo parent;
    /* 0x3C */ void (*setup)(HSD_MObj *mobj, u32 rendermode);
    /* 0x40 */ s32 (*load)(HSD_MObj *mobj, HSD_MObjDesc *desc);
    /* 0x44 */ HSD_TExp *(*make_texp)(HSD_MObj *mobj, HSD_TObj *tobj, HSD_TExp **texp_list);
    /* 0x48 */ void (*setup_tev)(HSD_MObj *mobj, HSD_TObj *tobj, u32 rendermode);
    /* 0x4C */ HSD_ObjUpdateFunc update;
    /* 0x50 */ void (*unset)(HSD_MObj *mobj, u32 rendermode);
} HSD_MObjInfo;

#define HSD_MOBJ_METHOD(o) ((HSD_MObjInfo *) ((HSD_Class *) (o))->class_info)

void HSD_MObjSetCurrent(HSD_MObj *mobj);
void HSD_MObjAddAnim(HSD_MObj *mobj, HSD_MatAnim *matanim);
void HSD_MObjReqAnimByFlags(HSD_MObj *mobj, u32 flags, f32 frame);
void HSD_MObjAnim(HSD_MObj *mobj);
s32 MObjLoad(HSD_MObj *mobj, HSD_MObjDesc *desc);
HSD_MObj *HSD_MObjLoadDesc(HSD_MObjDesc *desc);
HSD_TExp *MObjMakeTExp(HSD_MObj *mobj, HSD_TObj *tobj_top, HSD_TExp **list);
void MObjSetupTev(HSD_MObj *mobj, HSD_TObj *tobj, u32 rendermode);
void HSD_MObjUnset(HSD_MObj *mobj, u32 rendermode);
void HSD_MObjRemove(HSD_MObj *mobj);
HSD_MObj *HSD_MObjAlloc(void);
HSD_Material *HSD_MaterialAlloc(void);
void HSD_MObjAddShadowTexture(HSD_TObj *tobj);
void HSD_MObjDeleteShadowTexture(HSD_TObj *tobj);
void MObjRelease(void *self);
void MObjAmnesia(HSD_ClassInfo *info);

#endif
