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

void rankingInitTable(RankEntry *entry, s32 versus);
void rankingInit(s32 unused0);
s32 rankingFind(Player *player, s32 kind);
void rankingInsert(s32 idx, Player *player, u8 *name, s32 kind);
s32 fn_8003E2E0(void *unused0);
RankEntry *rankingGetEntry(s32 rank, s32 kind);
void replayInit(struct FightWork *fight, s32 unused1);
void replayFree(s32 unused0);
s32 fn_8003E648(s32 unused0);
s32 replayTask(s32 *task, u32 msg);
void replaySaveState(s32 idx, s32 a, s32 unused, s32 b);
s32 replayLoadState(s32 idx, s32 unused);
void replaySaveAll(s32 idx, s32 a, s32 unused, s32 b);
s32 replayLoadAll(s32 entryNo, s32 unused1);
void replayUpdate(s32 unused0);
u16 replayInput(s32 a, u16 v, s32 unused2);
void replayPrepare(s32 unused0);
void replayRecord(s32 unused0);
void replayPause(s32 unused0);
void replayStop(s32 unused0);
void replayStart(s32 entriesBack, s32 unused1);
void replayRestart(s32 entriesBack, s32 unused1);
void fn_8003FF2C(s32 unused0);
void replayEnd(s32 unused);
s32 replayState(s32 state);
s32 fn_8003FFA8(s32 koStep);
ReplayCtrl *replayGetWork(void);
s32 fn_8003FFD4(s32 unused);
void opponentsForPlayer(Player *a, s32 unused1);
void opponentsInitArcade(Player *a);
void opponentsInitSurvival(Player *a, s32 unused1);
void opponentsInitTimeAttack(Player *a, s32 unused1);
void opponentsInitOther(Player *a);
void randShuffle(s16 *list, s32 count, s32 unused2);
void opponentsInit(Player *player, s32 unused1);
void opponentsSetCurrent(s32 unused0);
int opponentsNext(s32 unused0);
void cpuInitLevel(s32 unused0);
void cpuUpdateLevel(s32 unused0, s32 round);
void cpuAddLevel(s32 delta, s32 keep);
void cmdResetStates(CmdState *p);
void chrClearSpAtk(Chr *a);
void chrClearThrow(Chr *chr);
void chrClearJpAtk(Chr *chr);
void cmdSetList(Chr *chr, s32 cmds);

#endif
