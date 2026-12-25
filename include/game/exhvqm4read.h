#ifndef GAME_EXHVQM4READ_H
#define GAME_EXHVQM4READ_H

#include "common.h"

extern u32 hvqmReadBlockCount;
extern s32 hvqmReadBlocks;

void hvqmReadDone(s32 arg0);
void hvqmReadThread(void);
s32 hvqmReadGetStatus(void);
s32 hvqmRead(); /* no parameter list: callers pass different arguments */
s32 hvqmReadStop(); /* no parameter list: callers pass different arguments */
void *hvqmReadStart(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void hvqmReadInit(void);
void hvqmDrawXFB(char *arg0, u8 *arg1, u8 *arg2);
void hvqmDrawTexture(char *arg0, u8 *arg1, u8 *arg2);

#endif
