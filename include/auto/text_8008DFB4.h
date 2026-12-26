#ifndef AUTO_TEXT_8008DFB4_H
#define AUTO_TEXT_8008DFB4_H

#include "common.h"

s32 sndLoadGroup(s32 path, u16 gid);
void seSetModelSounds(s32 on);
s32 sndSystemInit(s32 unused0, s32 bgmVolume, s32 seVolume, s32 skipAram);
s32 sndLoadCommonBanks(s32 unused0, s32 unused1);
void sndReverbInit(void);
void sndReverbOff(void);
void sndReverbSetMode(); /* no parameter list: callers pass different arguments */
int bgmSetVolume(int v);
int seSetVolume(int v);
void sndSetStereo(s32 stereo);
s32 sndBankReset(void);
s32 sndBankLoad(s32 bankNo, s32 kind, s32 unused2);
s32 sndBankUnload(void);
s32 bgmPlay(u32 track);
int bgmStop(void);
s32 bgmPause(void);
s32 bgmResume(void);
s32 bgmFadeOut(void);
s32 sePlay(s32 se, s32 effect);
s32 bgmRequestStage(u32 stage);
s32 sndFlagsSet(s32 flags);
s32 sndFlagsOr(s32 flags);
s32 sndFlagsClear(s32 mask);
s32 sndRequest(s32 op, s32 arg, s32 arg2, s32 delay);
void sndRequestClear(void);
void sndRequestRun(void);

#endif
