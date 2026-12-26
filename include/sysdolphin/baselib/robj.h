#ifndef SYSDOLPHIN_BASELIB_ROBJ_H
#define SYSDOLPHIN_BASELIB_ROBJ_H

#include "common.h"
#include "sysdolphin/baselib/objalloc.h"
#include "sysdolphin/baselib/aobj.h"
#include "sysdolphin/baselib/jobj.h"
#include "dolphin/mtx.h"

typedef struct HSD_Rvalue {
    /* 0x00 */ struct HSD_Rvalue *next;
    /* 0x04 */ u32 flags;
    /* 0x08 */ HSD_JObj *jobj;
} HSD_Rvalue;

typedef struct HSD_RvalueObjDesc {
    /* 0x00 */ u32 flags;
    /* 0x04 */ void *jobj_id;
} HSD_RvalueObjDesc;

typedef struct HSD_Exp {
    /* 0x00 */ f32 (*func)(f32 *args);
    /* 0x04 */ HSD_Rvalue *rvalue;
    /* 0x08 */ u32 nb_args;
    /* 0x0C */ u8 is_bytecode;
} HSD_Exp;

typedef struct HSD_ExpDesc {
    /* 0x00 */ f32 (*func)(f32 *args);
    /* 0x04 */ HSD_RvalueObjDesc *rvalue;
} HSD_ExpDesc;

typedef struct HSD_IKHint {
    /* 0x00 */ f32 bone_length;
    /* 0x04 */ f32 rotate_x;
} HSD_IKHint;

/* A constraint on a joint: a reference to another joint, a limit, an expression or a hint for two-bone IK.
 * The type is in the upper bits of the flags. */
typedef struct HSD_RObj {
    /* 0x00 */ struct HSD_RObj *next;
    /* 0x04 */ u32 flags;
    /* 0x08 */ union {
        HSD_JObj *jobj;
        f32 limit;
        HSD_Exp exp;
        HSD_IKHint ik_hint;
    } u;
    /* 0x18 */ HSD_AObj *aobj;
} HSD_RObj;

typedef struct HSD_RObjDesc {
    /* 0x00 */ struct HSD_RObjDesc *next;
    /* 0x04 */ u32 flags;
    /* 0x08 */ union {
        void *jobj_id;
        f32 limit;
        HSD_ExpDesc *exp;
        HSD_ExpDesc *bcexp; /* func points at the bytecode */
        f32 *ik_hint;
    } u;
} HSD_RObjDesc;

typedef struct HSD_RObjAnimJoint {
    /* 0x00 */ struct HSD_RObjAnimJoint *next;
    /* 0x04 */ HSD_AObjDesc *aobjdesc;
} HSD_RObjAnimJoint;

void HSD_RObjInitAllocData(void);
HSD_ObjAllocData *HSD_RObjGetAllocData(void);
HSD_ObjAllocData *HSD_RvalueObjGetAllocData(void);
s32 fn_801544DC(HSD_RObj *robj);
void HSD_RObjSetFlags(HSD_RObj *robj, u32 flags);
void fn_8015450C(HSD_RObj *robj, u32 flags);
HSD_RObj *HSD_RObjGetByType(HSD_RObj *robj, u32 type, u32 subtype);
void RObjUpdateFunc(void *obj, s32 type, HSD_ObjData *val);
void HSD_RObjAnimAll(HSD_RObj *robj);
void HSD_RObjReqAnimAllByFlags(HSD_RObj *robj, u32 flags, f32 frame);
void HSD_RObjReqAnimAll(HSD_RObj *robj, f32 frame);
void HSD_RObjAddAnimAll(HSD_RObj *robj, HSD_RObjAnimJoint *anim);
s32 HSD_RObjGetGlobalPosition(HSD_RObj *robj, s32 id, Vec *pos);
void HSD_RObjUpdateAll(HSD_RObj *robj, void *obj, HSD_ObjUpdateFunc update_func);
void HSD_RObjResolveRefsAll(HSD_RObj *robj, HSD_RObjDesc *desc);
HSD_RObj *HSD_RObjLoadDesc(HSD_RObjDesc *desc);
void HSD_RObjRemoveAll(HSD_RObj *robj);
HSD_RObj *HSD_RObjAlloc(void);
void HSD_RObjFree(HSD_RObj *robj);
void HSD_RvalueRemoveAll(HSD_Rvalue *rvalue);
void expLoadDesc(HSD_Exp *exp, HSD_ExpDesc *desc);
void bcexpLoadDesc(HSD_Exp *exp, HSD_ExpDesc *desc);

#endif
