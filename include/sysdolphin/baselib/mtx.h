#ifndef SYSDOLPHIN_BASELIB_MTX_H
#define SYSDOLPHIN_BASELIB_MTX_H

#include "common.h"

void HSD_MtxInverseConcat(f32 *m, f32 *b, f32 *o);
void HSD_MtxInverseTranspose(s32 arg0, void *arg1);
void HSD_MtxGetRotation(f32 *m, f32 *out);
void HSD_MtxGetTranslate(void *arg0, void *arg1);
void HSD_MtxGetScale(); /* no parameter list: callers pass different arguments */
void HSD_MkRotationMtx(f32 *dst, f32 *ang);
void HSD_MtxSRT(f32 *m, f32 *s, f32 *rot, f32 *t, f32 *k);
void HSD_MtxSRTQuat(f32 *dst, f32 *scale, void *quat, f32 *trans, f32 *div);
void HSD_MtxScaledAdd(f32 a[3][4], f32 b[3][4], f32 c[3][4], f32 t);
void *HSD_VecAlloc(void);
void HSD_VecFree(s32 arg0);
void *HSD_MtxAlloc(void);
void HSD_MtxFree(s32 arg0);
void *HSD_VecGetAllocData(void);
void HSD_VecInitAllocData(void);
void *HSD_MtxGetAllocData(void);
void HSD_MtxInitAllocData(void);

#endif
