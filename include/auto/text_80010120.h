#ifndef AUTO_TEXT_80010120_H
#define AUTO_TEXT_80010120_H

#include "common.h"

void modelListInit(void);
s32 modelGetCount(void);
u32 modelGetNth(s32 arg0);
void modelReport(s32 arg0);
s32 ptrListCount(u32 **arg0);
void *modelCreate(void *arg0, s32 arg1, s32 arg2);
void modelFreeTree(u32 arg0);
void modelFreeAll(void);
s32 modelAddChildren(); /* no parameter list: callers pass different arguments */
s32 *modelGetChild(s32 *arg0, s32 arg1);
void jointMakeMtx(void *a0, void *a1, void *a2);
void modelInitJoints(void *a0, s32 unused);
void modelUpdateRootMtx(void *a0, s32 arg1);
void modelSetAngle(char *o, int angle);
void modelRotate(char *o, int angle);
void modelSetPos(u8 *o, f32 *arg1);
void modelMove(u8 *arg0, f32 *arg1);
s32 modelGetAngle(void *arg0);
void modelGetPos(void *arg0, f32 *arg1);
void modelCopyPose(u8 *dst, u8 *src, s32 count);
void jobjShiftPos(f32 *o);
void modelShiftJoints(char *arg0);
void modelGXProc(void *arg0, u32 arg1);
void modelFreeUserData(void);
void modelSetGObjData(void *arg0, void *arg1);
void modelShowDObj(void *arg0, s32 idx, s32 mode);
void jobjShowOtherDObjs(void);
void modelShowOtherDObjs(void *arg0, s32 idx, s32 mode);
s32 camCreate(s32 arg0, s32 unused1);
s32 camLoad(s32 arg0, s32 arg1);
s32 fn_80013258(u32 unused0);
s32 camFreeAll(); /* no parameter list: callers pass different arguments */
void camGXProc(u8 *arg0);

#endif
