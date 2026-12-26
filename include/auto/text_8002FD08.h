#ifndef AUTO_TEXT_8002FD08_H
#define AUTO_TEXT_8002FD08_H

#include "common.h"

s32 fightCheckRound(struct FightWork *fight, s32 unused1);
s32 fn_8002FD90(struct FightWork *fight, struct Chr *chr);
void fightKoReplay(struct FightWork *fight, s32 unused1);
s32 fightCheckRoundEnd(struct FightWork *p, s32 roundOver);
s32 fightJudge(struct FightWork *fight, s32 unused1);
void cpuAdjustLevel(struct FightWork *fight, s32 unused1);
s32 fightScoreRound(struct FightWork *fight, s32 unused1);
s32 fightCancelTime(struct FightWork *fight, s32 unused1);
s32 fightNextRound(struct FightWork *fight, s32 unused1);
void fightRecordWin(struct FightWork *fight, struct Player *player, struct Chr *chr, struct Chr *loser, s32 vsCpu);
void fightRecordLoss(struct FightWork *a, struct Player *player, struct Chr *b, s32 vsCpu);
s32 fightEnd(); /* no parameter list: callers pass different arguments */
s32 fightLoserLeaves(struct FightWork *fight, s32 winner);

#endif
