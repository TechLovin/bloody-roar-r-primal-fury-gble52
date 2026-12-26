#ifndef GAME_MC_MAIN_H
#define GAME_MC_MAIN_H

#include "common.h"

/* What a file on the memory card shows in the console's menu. */
typedef struct CardHeader {
    char title[0x20];
    char subtitle[0x20];
    char comment[0x100];
    s32 iconCount;
    s32 banner;
    s32 bannerTlut;
    s32 icons[8];
    s32 iconTlut;
} CardHeader;

void mcInit(s32 arg0);
s32 mcCheckRemoved(s32 arg0);
s32 mcIsUnmounted(s32 arg0);
s32 mcGetError(s32 arg0);
u16 mcGetMemSize(s32 arg0);
u32 mcGetSectorSize(s32 arg0);
u32 mcGetEncoding(s32 arg0);
void *mcGetStat(s32 arg0);
s32 mcMount(s32 arg0);
s32 mcQuerySize(s32 arg0, s32 arg1);
u16 mcQueryEncoding(s32 arg0);
s32 mcUnmount(s32 arg0);
s32 mcFormat(s32 arg0);
s32 mcClose(s32 arg0);
void mcDelete(s32 arg0, char *name);
s32 mcRead(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 mcWrite(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 mcReadStat(s32 arg0);
void mcWriteStat(s32 arg0);
void mcFillHeader(u8 *p, u8 *b, u32 flags, u8 *dst);
s32 mcBuildHeader(s32 arg0, void *arg1, u32 arg2, void *arg3, s32 arg4);
s32 mcGetFree(s32 arg0, s32 arg1, s32 arg2);
s32 mcFlagsAnd(s32 arg0);
s32 mcFlagsTest(s32 arg0);
u32 mcGetHeaderBlocks(s32 arg0);
s32 mcLoadIconsType(u8 *arg0, s32 arg1);
void mcLoadTexture(s32 arg0, s32 arg1);
void mcFreeTextures(void);
s32 mcLoadTask(s32 *arg0, u32 arg1);
void mcStartLoad(s32 arg0);
s32 mcRunSave(s32 arg0);
s32 mcSaveTask(void *p, u32 arg1);
void mcStartSave(s32 arg0);
s32 mcChecksum(u8 *arg0, u32 arg1);
s32 mcProbeFailed(s32 unused0);
s32 mcProbeUpdateFailed(s32 unused0);
s32 mcMountMsg(s32 arg0);
s32 mcFormatMsg(s32 arg0);
s32 mcCheckMsg(s32 arg0);
s32 mcOpenMsg(); /* no parameter list: callers pass different arguments */
s32 mcCreateMsg(); /* no parameter list: callers pass different arguments */
s32 mcReadStart(s32 a, s32 b, s32 c, s32 d);
s32 mcReadPoll(s32 a, s32 b, s32 c, s32 d);
s32 mcWriteStart(s32 a, s32 b, s32 c, s32 d);
s32 mcWritePoll(s32 a, s32 b, s32 c, s32 d);
void mcDrawMessage(s32 slot, s32 msg, s32 arg2);
void TEXGetPalette(s32 *arg0, s32 arg1);
s32 TEXGet(void *arg0, s32 arg1);
void TEXReleasePalette(s32 *arg0, s32 arg1);
void vecFromLatLong(f32 *out, s32 x, s32 y);

#endif
