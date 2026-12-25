#ifndef GAME_EXHVQM4READ_H
#define GAME_EXHVQM4READ_H

#include "common.h"
#include "game/hvqm_player.h"

/* A buffer of the read thread. */
typedef struct MovieReadBlock {
    /* 0x00 */ u8 *buf;
    /* 0x04 */ s32 size;
    /* 0x08 */ s32 start; /* position in the file */
    /* 0x0C */ s32 end;
    /* 0x10 */ u16 state; /* 0 free, 1 being read, 2 filled */
    /* 0x12 */ u16 loopNo;
} MovieReadBlock;

extern u32 hvqmReadBlockCount;
extern MovieReadBlock *hvqmReadBlocks;

void hvqmReadDone(s32 arg0);
void hvqmReadThread(void);
s32 hvqmReadGetStatus(void);
s32 hvqmRead(); /* no parameter list: callers pass different arguments */
s32 hvqmReadStop(OSThread *thread);
OSThread *hvqmReadStart(MoviePlayer *player, char *name, s32 blockSize, s32 blockCount);
void hvqmReadInit(void);
void hvqmDrawXFB(MoviePlayer *player, u8 *src, u8 *dst);
void hvqmDrawTexture(MoviePlayer *player, u8 *src, u8 *dst);

#endif
