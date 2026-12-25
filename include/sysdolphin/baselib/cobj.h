#ifndef SYSDOLPHIN_BASELIB_COBJ_H
#define SYSDOLPHIN_BASELIB_COBJ_H

#include "common.h"

typedef struct { s32 w[4]; } Q4_80144F78;
typedef struct { s32 w[2]; } Q2_80144F40;

void CObjUpdateFunc(void *obj, u32 cmd, f32 *val);
s32 setupNormalCamera(char *p);
s32 setupTopHalfCamera(char *p);
s32 setupBottomHalfCamera(char *p);
void HSD_CObjSetupViewingMtx(void *arg0);
s32 HSD_CObjSetCurrent(char *p);
s32 HSD_CObjEndCurrent(void);
s32 HSD_CObjGetInterestWObj(); /* no parameter list: callers pass different arguments */
void HSD_CObjGetInterest(void *arg0, s32 arg1);
void HSD_CObjSetInterest(void *arg0, s32 arg1);
void HSD_CObjGetEyePosition(void *arg0, s32 arg1);
void HSD_CObjSetEyePosition(void *arg0, s32 arg1);
void HSD_CObjGetEyeVector(u32 *arg0, void *arg1);
f32 HSD_CObjGetEyeDistance(u32 *arg0);
void roll2upvec(void *self, void *outp, f32 ang);
void HSD_CObjGetUpVector(void *self, void *outp);
void HSD_CObjSetUpVector(u32 *arg0, void *arg1_);
void HSD_CObjSetMtxDirty(void *arg0);
s32 HSD_CObjMtxIsDirty(void *arg0);
void HSD_CObjGetViewingMtx(); /* no parameter list: callers pass different arguments */
void *HSD_CObjGetInvViewingMtxPtrDirect(void *arg0);
void *HSD_CObjGetViewingMtxPtr(); /* no parameter list: callers pass different arguments */
void *HSD_CObjGetInvViewingMtxPtr(void *arg0);
f32 HSD_CObjGetRoll(u32 *arg0);
void HSD_CObjSetRoll(void *self, f32 roll);
f32 HSD_CObjGetFov(void *arg0);
void HSD_CObjSetFov(void *arg0, f32 farg0);
void HSD_CObjSetAspect(void *arg0, f32 farg0);
f32 HSD_CObjGetTop(void *arg0);
f32 HSD_CObjGetBottom(void *arg0);
f32 HSD_CObjGetLeft(void *arg0);
f32 HSD_CObjGetRight(void *arg0);
f32 HSD_CObjGetNear(void *arg0);
void HSD_CObjSetNear(void *arg0, f32 farg0);
f32 HSD_CObjGetFar(void *arg0);
void HSD_CObjSetFar(void *arg0, f32 farg0);
void HSD_CObjGetScissor(void *arg0, Q2_80144F40 *arg1);
void HSD_CObjSetScissor(void *arg0, Q2_80144F40 *arg1);
void HSD_CObjSetScissorx4(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
void HSD_CObjGetViewportf(void *arg0, Q4_80144F78 *arg1);
void HSD_CObjSetViewport(void *arg0, void *arg1);
void HSD_CObjSetViewportfx4(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3);
s32 HSD_CObjGetProjectionType(void *arg0);
void HSD_CObjSetProjectionType(void *arg0, s8 arg1);
void HSD_CObjSetPerspective(void *arg0, f32 farg0, f32 farg1);
void HSD_CObjSetFrustum(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3);
void HSD_CObjSetOrtho(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3);
void HSD_CObjSetFlags(void *arg0, s32 arg1);
void HSD_CObjClearFlags(void *arg0, s32 arg1);
s32 HSD_CObjGetCurrent(void);
void *HSD_CObjAlloc(void);
void **HSD_CObjLoadDesc(void **arg0);
s32 CObjInit(void *arg0);
void CObjRelease(void *arg0);
void CObjAmnesia(void *self);

#endif
