#ifndef AUTO_TEXT_800E7A18_H
#define AUTO_TEXT_800E7A18_H

#include "common.h"

extern s32 movieVolume;

void movieAudioInit(void);
void movieAudioDMACallback(void);
void movieRetraceCallback(s32 retraceCount);
s32 moviePlay(s32 id, s32 control, s32 flags);
void *movieGetFrame(void);
u16 movieGetWidth(void);
u16 movieGetHeight(void);
void *movieGetInfo(s32 id);
struct MovieTask;
s32 movieDrawTask(struct MovieTask *task, u32 msg);
s32 moviePlayTask(void *task, s32 msg);
s32 movieGetState(void);
s32 movieGetFlags(void);
void movieCheckDiscError(void);
void *movieStart(s32 id, s32 flags);

#endif
