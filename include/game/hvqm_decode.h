#ifndef GAME_HVQM_DECODE_H
#define GAME_HVQM_DECODE_H

#include "common.h"
#include "dolphin/os.h"
#include "game/hvqm_player.h"

s32 hvqmGetFreeFrame(MoviePlayer *movie, MovieFrame **list, u32 frameNo);
void hvqmDecodeVideo(MoviePlayer *movie, u16 format, s32 size);
void hvqmDecodeAudio(MoviePlayer *movie, u16 first, s32 size);
void hvqmDecodeThread(void);
void hvqmDecodeWake(void);
s32 hvqmDecodeStop(OSThread *thread);
OSThread *hvqmDecodeStart(MoviePlayer *p, u32 frameMax);
void hvqmDecodeInit(void);

#endif
