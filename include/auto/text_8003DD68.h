#ifndef AUTO_TEXT_8003DD68_H
#define AUTO_TEXT_8003DD68_H

#include "common.h"
#include "auto/text_80021D60.h"
#include "auto/text_80022F58.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003CC08.h"

/* The state of the replay. */
typedef struct ReplayCtrl {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 entry;
    /* 0x08 */ s32 end;
    /* 0x0C */ s32 pos;
    /* 0x10 */ s32 saveTime;
    /* 0x14 */ s32 koStep; /* of fightKoReplay in the low byte, how it fades above, 0 when it does not run */
    /* 0x18 */ s32 koTime;
    /* 0x1C */ s32 koPos; /* pos at the K.O. */
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 round;
    /* 0x2C */ s32 difficulty;
    /* 0x30 */ struct FightWork *fight;
} ReplayCtrl;

void rankingInitTable(RankEntry *entry, s32 arg1);
void rankingInit(s32 arg0);
s32 rankingFind(Player *player, s32 kind);
void rankingInsert(s32 idx, Player *player, u8 *name, s32 kind);
s32 fn_8003E2E0(void *arg0);
RankEntry *rankingGetEntry(s32 arg0, s32 arg1);
void replayInit(struct FightWork *arg0, s32 arg1);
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
ReplayCtrl *replayGetWork(void);
s32 fn_8003FFD4(); /* no parameter list: callers pass different arguments */
void opponentsForPlayer(Player *a, s32 arg1);
void opponentsInitArcade(Player *a);
void opponentsInitSurvival(Player *a, s32 unused1);
void opponentsInitTimeAttack(Player *a, s32 unused1);
void opponentsInitOther(Player *a);
void randShuffle(); /* no parameter list: callers pass different arguments */
void opponentsInit(Player *arg0, s32 arg1);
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
