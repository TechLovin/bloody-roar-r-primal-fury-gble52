#ifndef AUTO_TEXT_80022F58_H
#define AUTO_TEXT_80022F58_H

#include "common.h"

void gameInit(s32 arg0);
void gameApplyOptions(u8 *arg0);
void gameApplyDebugMenu(u8 *arg0);
void gameClear(s32 arg0);
void gameStart(s32 arg0);
void gamePreload(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
void gameFixOpponent(void);
void gamePreloadFight(s32 arg0);
void gameCreateFighters(s32 arg0);
s32 gameGetChr(s32 arg0);
s32 gameStartNameEntry(s32 arg0);
s32 gameSaveRanking(s32 arg0, u8 *arg1);
s32 fn_800240B4(s32 unused0);
s32 fn_800240BC(s32 unused);
s32 gameStartEndingMovie(s32 arg0);
s32 gameSetMoviePhase(void);
void gameGotoSelect(s32 a, s32 b);
void gameStartSelect(s32 a, s32 b);
void gameGotoGameOver(s32 arg0);
void gameEnd(s32 unused);
void gameRemovePlayers(s32 arg0);
s32 opponentIsFinal(void);
s32 opponentIsSpecial(void);
s32 opponentsAreFinished(void);
s32 fn_80024928(void);
s32 gameCountPlayers(s32 arg0);
s32 gameCountActive(s32 unused);
s32 gameCountContinue(s32 unused);
s32 gameGetContinueCount(s32 unused0);
void gameCheckContinue(); /* no parameter list: callers pass different arguments */
s32 gameCountJoined(s32 arg0);
void gameSetWinner(u16 *arg0, s32 arg1);
s32 gameSkipPressed(s32 arg0);
void gameSend(s32 arg0);
s32 gameTask(s32 *arg0, u32 arg1);
void fn_80025060(s32 unused0, s32 unused1);
s32 fn_80025064(void);
void gameUpdatePlayers(s32 unused0);
void gameUpdatePause(s32 unused0);
void gameNextState(s32 unused);
void gameUpdate(s32 unused0);
void editClear(void *unused0);
void editOpen(u8 *arg0, s32 arg1);
void editSelect(s32 arg0);
void editClearFlags(s32 arg0);
void editToggleFlags(s32 arg0);

#endif
