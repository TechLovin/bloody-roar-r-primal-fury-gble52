#ifndef GAME_EFT_MAIN_H
#define GAME_EFT_MAIN_H

#include "common.h"
#include "sysdolphin/baselib/gobj.h"
#include "dolphin/mtx.h"
#include "sysdolphin/baselib/cobj.h"

typedef struct S9E4C {
    s32 count;
    s32 type;
    s32 tlutFormat;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 items[1];
} S9E4C;
typedef struct S9E4C *A9E4C;

extern s32 parFollowPool;
extern s32 fxOpModelPool;
extern s32 fxBoltPool;
extern s32 fxBoltEntryPool;
extern s32 fxBoltTaskPool;
extern s32 fxSparkTaskPool;
extern s32 fxTrailBoltTaskPool;
extern s32 fxTrailGlowTaskPool;
extern s32 fxTrailClawTaskPool;
extern s32 fxTrailMultiTaskPool;
extern s32 fxTrailTaskPool;
extern s32 fxTaskPool;
extern s32 **fxModelPool;
extern s32 **fxScriptPool;
extern s32 **fxHitPool;
extern s32 **fxAnimPool;
extern s32 **fxSparkPool;

void fxInit(void);
void fxExit(void);
void fxCamCreate(void);
void fxCamGXProc(HSD_GObj *gobj, u32 unused1);
void fxCamFree(void *data);
void fxPoolInit(void);
void fxPoolFree(void);
void fn_800C9E48(void *unused0);
void fxTexInitObj(void *arg0, S9E4C *arg1, s32 arg2, s32 arg3);
void fxTexLoad(S9E4C *arg0, s32 arg1, s32 arg2, s32 arg3);
void fxProject(char *a, HSD_CObj *cobj, f32 *c);
s32 fxMakeProjection(HSD_CObj *cobj, Mtx44Ptr mtx);
void fxPackProjection(f32 *d, f32 *s, s32 n);
void fxPackViewport(f32 *vp, HSD_CObj *cobj);
s32 fxTestDepth(HSD_CObj *cobj, f32 *c, u32 arg2);

#endif
