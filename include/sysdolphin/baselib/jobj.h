#ifndef SYSDOLPHIN_BASELIB_JOBJ_H
#define SYSDOLPHIN_BASELIB_JOBJ_H

#include "common.h"

void HSD_JObjCheckDepend(void *arg0);
void jobjCheckDependAll(char *arg0);
void HSD_JObjAnimAll(void *arg0);
void **HSD_JObjLoadJoint(); /* no parameter list: callers pass different arguments */
void HSD_JObjUnref(void *arg0);
void HSD_JObjUnrefThis(void *arg0);
s32 HSD_JObjGetDObj(); /* no parameter list: callers pass different arguments */
s32 HSD_JObjGetFlags(void *arg0);
s32 HSD_JObjAlloc(void);
void HSD_JObjSetCurrent(void *arg0);
s32 HSD_JObjGetCurrent(void);
void resolveIKJoint2(void *arg0);
void HSD_JObjSetupMatrixSub(void *arg0);
void HSD_JObjSetMtxDirtySub(void *arg0);
void HSD_JObjSetDPtclCallback(s32 arg0);
void jobjSetSoundCallback(s32 arg0);
void jobjSetPtclTargetCallback(s32 arg0);
s32 JObjInit(void *arg0);
void JObjReleaseChild(void *arg0);
void JObjRelease(void *self);
void JObjAmnesia(void *self);

#endif
