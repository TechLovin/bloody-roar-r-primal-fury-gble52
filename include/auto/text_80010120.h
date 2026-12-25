#ifndef AUTO_TEXT_80010120_H
#define AUTO_TEXT_80010120_H

#include "common.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/jobj.h"

typedef struct ColList {
    u8 pad0[0x18];
} ColList;

extern ColList btlHitWork[8];

typedef struct ESlot { u32 flags; u8 pad4[0xA4]; HSD_JObj *obj; void *link; u8 padB0[4]; } ESlot;
typedef struct EOwner { u32 flags; u8 pad4[0x2C]; HSD_JObj *jobj; s32 count; ESlot *slots; } EOwner;
struct EOwner;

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
void modelHookJoints(EOwner *p, s32 mode);
void modelUpdate(EOwner *p);
void modelUpdateAll(EOwner *p);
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
void modelGXProc(HSD_GObj *gobj, u32 pass);
void modelFreeUserData(void *unused0);
void modelSetGObjData(HSD_GObj *arg0, void *arg1);
void modelShowDObj(void *arg0, s32 idx, s32 mode);
void jobjShowOtherDObjs(HSD_JObj *jobj);
void modelShowOtherDObjs(void *arg0, s32 idx, s32 mode);
s32 camCreate(s32 arg0, s32 unused1);
s32 camLoad(s32 arg0, s32 arg1);
s32 fn_80013258(u32 unused0);
s32 camFreeAll(); /* no parameter list: callers pass different arguments */
void camGXProc(HSD_GObj *gobj, u32 unused1);

#endif
