#ifndef SYSDOLPHIN_BASELIB_MTX_H
#define SYSDOLPHIN_BASELIB_MTX_H

#include "common.h"
#include "sysdolphin/baselib/objalloc.h"
#include "dolphin/mtx.h"

extern Mtx hsdIdentityMtx;

void HSD_MtxInverseConcat(Mtx m, Mtx b, Mtx o);
void HSD_MtxInverseTranspose(Mtx m, Mtx o);
void HSD_MtxGetRotation(Mtx m, Vec *out);
void HSD_MtxGetTranslate(Mtx m, Vec *out);
void HSD_MtxGetScale(Mtx m, Vec *out);
void HSD_MkRotationMtx(Mtx dst, Vec *ang);
void HSD_MtxSRT(Mtx m, Vec *s, Vec *rot, Vec *t, Vec *k);
void HSD_MtxSRTQuat(Mtx dst, Vec *scale, Quaternion *quat, Vec *trans, Vec *div);
void HSD_MtxScaledAdd(Mtx a, Mtx b, Mtx c, f32 t);
Vec *HSD_VecAlloc(void);
void HSD_VecFree(Vec *vec);
MtxPtr HSD_MtxAlloc(void);
void HSD_MtxFree(MtxPtr mtx);
HSD_ObjAllocData *HSD_VecGetAllocData(void);
void HSD_VecInitAllocData(void);
HSD_ObjAllocData *HSD_MtxGetAllocData(void);
void HSD_MtxInitAllocData(void);

#endif
