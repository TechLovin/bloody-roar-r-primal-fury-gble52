#ifndef GAME_EFT_MAIN_H
#define GAME_EFT_MAIN_H

#include "common.h"
#include "auto/text_80017E34.h"
#include "sysdolphin/baselib/gobj.h"
#include "dolphin/mtx.h"
#include "sysdolphin/baselib/cobj.h"

extern void **parFollowPool;
extern void **fxOpModelPool;
extern void **fxBoltPool;
extern void **fxBoltEntryPool;
extern void **fxBoltTaskPool;
extern void **fxSparkTaskPool;
extern void **fxTrailBoltTaskPool;
extern void **fxTrailGlowTaskPool;
extern void **fxTrailClawTaskPool;
extern void **fxTrailMultiTaskPool;
extern void **fxTrailTaskPool;
extern void **fxTaskPool;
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
void fxTexInitObj(void *obj, TxgEntry *entry, s32 image, s32 palette);
void fxTexLoad(TxgEntry *entry, s32 image, s32 palette, s32 id);
void fxProject(Vec *out, HSD_CObj *cobj, Vec *pos);
s32 fxMakeProjection(HSD_CObj *cobj, Mtx44Ptr mtx);
void fxPackProjection(f32 *d, f32 *s, s32 n);
void fxPackViewport(f32 *vp, HSD_CObj *cobj);
s32 fxTestDepth(HSD_CObj *cobj, Vec *c, u32 tolerance);

#endif
