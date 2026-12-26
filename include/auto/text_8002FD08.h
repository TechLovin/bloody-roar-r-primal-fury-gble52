#ifndef AUTO_TEXT_8002FD08_H
#define AUTO_TEXT_8002FD08_H

#include "common.h"

s32 fightCheckRound(struct FightWork *arg0, s32 unused1);
s32 fn_8002FD90(struct FightWork *arg0, struct Chr *arg1);
void fightKoReplay(struct FightWork *arg0, s32 unused1);
s32 fightCheckRoundEnd(struct FightWork *p, s32 arg1);
s32 fightJudge(struct FightWork *arg0, s32 unused1);
void cpuAdjustLevel(struct FightWork *arg0, s32 unused1);
s32 fightScoreRound(struct FightWork *arg0, s32 arg1);
s32 fightCancelTime(struct FightWork *arg0, s32 unused1);
s32 fightNextRound(struct FightWork *arg0, s32 unused1);
void fightRecordWin(struct FightWork *arg0, struct Player *arg1, struct Chr *arg2, struct Chr *arg3, s32 arg4);
void fightRecordLoss(struct FightWork *a, struct Player *arg1, struct Chr *b, s32 arg3);
s32 fightEnd(); /* no parameter list: callers pass different arguments */
s32 fightLoserLeaves(struct FightWork *arg0, s32 arg1);

#endif
