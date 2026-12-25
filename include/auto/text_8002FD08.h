#ifndef AUTO_TEXT_8002FD08_H
#define AUTO_TEXT_8002FD08_H

#include "common.h"

s32 fightCheckRound(s32 *arg0, s32 unused1);
s32 fn_8002FD90(u32 *arg0, s32 arg1);
void fightKoReplay(s32 *arg0, s32 unused1);
s32 fightCheckRoundEnd(s32 *p, s32 arg1);
s32 fightJudge(s32 arg0, s32 unused1);
void cpuAdjustLevel(s32 *arg0, s32 unused1);
s32 fightScoreRound(u32 *arg0, s32 arg1);
s32 fightCancelTime(u32 *arg0, s32 unused1);
s32 fightNextRound(s32 *arg0, s32 unused1);
void fightRecordWin(s32 *arg0, struct Player *arg1, struct Chr *arg2, struct Chr *arg3, s32 arg4);
void fightRecordLoss(s32 a, struct Player *arg1, struct Chr *b, s32 arg3);
s32 fightEnd(); /* no parameter list: callers pass different arguments */
s32 fightLoserLeaves(s32 *arg0, s32 arg1);

#endif
