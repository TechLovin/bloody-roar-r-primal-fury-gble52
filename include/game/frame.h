#ifndef GAME_FRAME_H
#define GAME_FRAME_H

#include "common.h"

void frameLoopBegin(void);
void frameLoopEnd(void);
s32 frameWait(void);
void frameRender(void);
void framePresent(void);
void frameDraw(void);
void frameInit(s32 unused0);
void frameExit(void);
void fn_80007624(s32 unused0);
void frameDrawScene(s32 hideFlags);
void frameDrawDebug(s32 hideFlags);

#endif
