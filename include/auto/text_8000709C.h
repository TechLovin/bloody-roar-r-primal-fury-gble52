#ifndef AUTO_TEXT_8000709C_H
#define AUTO_TEXT_8000709C_H

#include "common.h"

void frameLoopBegin(void);
void frameLoopEnd(void);
s32 frameWait(void);
void frameRender(void);
void framePresent(void);
void frameDraw(void);
void frameInit(); /* no parameter list: callers pass different arguments */
void frameExit(void);
void fn_80007624(s32 unused0);
void frameDrawScene(s32 hideFlags);
void frameDrawDebug(s32 hideFlags);

#endif
