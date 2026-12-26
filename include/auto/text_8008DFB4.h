#ifndef AUTO_TEXT_8008DFB4_H
#define AUTO_TEXT_8008DFB4_H

#include "common.h"

s32 sndLoadGroup(s32 arg0, u16 arg1);
void seSetModelSounds(s32 arg0);
s32 sndSystemInit(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 sndLoadCommonBanks(s32 unused0, s32 unused1);
void sndReverbInit(void);
void sndReverbOff(void);
void sndReverbSetMode(); /* no parameter list: callers pass different arguments */
int bgmSetVolume(int v);
int seSetVolume(int v);
void sndSetStereo(s32 arg0);
s32 sndBankReset(void);
s32 sndBankLoad(s32 arg0, s32 arg1, s32 arg2);
s32 sndBankUnload(void);
s32 bgmPlay(u32 arg0);
int bgmStop(void);
s32 bgmPause(void);
s32 bgmResume(void);
s32 bgmFadeOut(void);
s32 sePlay(s32 arg0, s32 arg1);
s32 bgmRequestStage(u32 arg0);
s32 sndFlagsSet(s32 arg0);
s32 sndFlagsOr(s32 arg0);
s32 sndFlagsClear(s32 arg0);
s32 sndRequest(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void sndRequestClear(void);
void sndRequestRun(void);

#endif
