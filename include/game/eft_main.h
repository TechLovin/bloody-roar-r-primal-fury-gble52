#ifndef GAME_EFT_MAIN_H
#define GAME_EFT_MAIN_H

#include "common.h"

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

void fxPoolInit(void);
void fxPoolFree(void);
void fn_800C9E48(void *unused0);
void fxProject(char *a, char *b, f32 *c);
s32 fxMakeProjection(char *p, s32 arg1);
void fxPackProjection(f32 *d, f32 *s, s32 n);
void fxPackViewport(void *arg0, void *arg1);
s32 fxTestDepth(char *p, f32 *c, u32 arg2);

#endif
