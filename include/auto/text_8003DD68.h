#ifndef AUTO_TEXT_8003DD68_H
#define AUTO_TEXT_8003DD68_H

#include "common.h"
#include "auto/text_8003B800.h"

typedef struct PlEnt { u32 flags; s16 stage; s16 chr; s16 f8; s16 fA; } PlEnt;
typedef struct PlSt { u8 pad0[4]; s16 index; u8 pad6[4]; s16 chr; u8 padC[0x10]; u32 chrFlags; u8 pad20[0x8C]; PlEnt ent[16]; s32 f16C; } PlSt;

void rankingInitTable(void *arg0, s32 arg1);
void rankingInit(s32 arg0);
s32 rankingFind(); /* no parameter list: callers pass different arguments */
void rankingInsert(s32 idx, u8 *a, u8 *b, s32 kind);
s32 fn_8003E2E0(void *arg0);
void *rankingGetEntry(s32 arg0, s32 arg1);
void replayInit(s32 *arg0, s32 arg1);
void replayFree(s32 arg0);
s32 fn_8003E648(s32 arg0);
s32 replayTask(s32 *arg0, u32 arg1);
void replaySaveState(s32 idx, s32 a, s32 unused, s32 b);
s32 replayLoadState(s32 idx, s32 unused);
void replaySaveAll(s32 idx, s32 a, s32 unused, s32 b);
s32 replayLoadAll(s32 arg0, s32 arg1);
void replayUpdate(s32 arg0);
u16 replayInput(s32 a, u16 v, s32 unused2);
void replayPrepare(s32 arg0);
void replayRecord(s32 arg0);
void replayPause(s32 arg0);
void replayStop(s32 arg0);
void replayStart(s32 arg0, s32 arg1);
void replayRestart(s32 arg0, s32 arg1);
void fn_8003FF2C(s32 arg0);
void replayEnd(); /* no parameter list: callers pass different arguments */
s32 replayState(); /* no parameter list: callers pass different arguments */
s32 fn_8003FFA8(s32 arg0);
void *replayGetWork(void);
s32 fn_8003FFD4(); /* no parameter list: callers pass different arguments */
void opponentsForPlayer(PlSt *a, s32 arg1);
void opponentsInitArcade(void *arg);
void opponentsInitSurvival(void *arg, s32 unused1);
void opponentsInitTimeAttack(void *arg);
void opponentsInitOther(void *arg);
void randShuffle(); /* no parameter list: callers pass different arguments */
void opponentsInit(PlSt *arg0, s32 arg1);
void opponentsSetCurrent(s32 arg0);
int opponentsNext(s32 arg0);
void cpuInitLevel(s32 unused0);
void cpuUpdateLevel(s32 arg0, s32 arg1);
void cpuAddLevel(s32 arg0, s32 arg1);
void cmdResetStates(CmdState *p);
void chrClearSpAtk(Chr *a);
void chrClearThrow(Chr *arg0);
void chrClearJpAtk(Chr *arg0);
void cmdSetList(Chr *arg0, s32 arg1);

#endif
