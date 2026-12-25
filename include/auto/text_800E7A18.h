#ifndef AUTO_TEXT_800E7A18_H
#define AUTO_TEXT_800E7A18_H

#include "common.h"

extern s32 movieVolume;

void movieAudioInit(void);
void movieAudioDMACallback(void);
void movieRetraceCallback(s32 arg0);
s32 moviePlay(s32 arg0, s32 arg1, s32 arg2);
void *movieGetFrame(void);
u16 movieGetWidth(void);
u16 movieGetHeight(void);
void *movieGetInfo(s32 arg0);
s32 movieDrawTask(s32 *arg0, u32 arg1);
s32 moviePlayTask(void *arg0, s32 arg1);
s32 movieGetState(void);
s32 movieGetFlags(void);
void movieCheckDiscError(void);
void *movieStart(s32 arg0, s32 arg1);
s32 movieMenuRun(void);
s32 movieMenuUpdate(u8 *arg0, u32 arg1);

#endif
