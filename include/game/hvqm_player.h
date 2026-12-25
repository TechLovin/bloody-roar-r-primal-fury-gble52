#ifndef GAME_HVQM_PLAYER_H
#define GAME_HVQM_PLAYER_H

#include "common.h"

extern u8 *hvqmWork;

void hvqmDecodeVideo(u8 *arg0, u16 arg1, s32 arg2);
void hvqmDecodeThread(void);
u8 *hvqmDecodeStart(u8 *p, u32 n);
void hvqmAudioCopyLeft(s16 *arg0, u32 arg1);
void hvqmAudioCopyRight(s16 *arg0, u32 arg1);
void hvqmAudioStartBlocks(void);
void hvqmAudioFreeBlock(void);
void hvqmRetrace(void);
s32 hvqmUpdate(s32 arg0);
s32 hvqmGetState(void);
void hvqmResume(void);
void hvqmPause(void);
void fn_800EAD6C(void);
s32 hvqmGetWidth(void);
s32 hvqmGetHeight(void);
void hvqmSetVolume(f32 farg0, f32 farg1);
s32 hvqmClose(void);
void *hvqmOpen(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void hvqmInit(void);

#endif
