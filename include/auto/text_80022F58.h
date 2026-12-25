#ifndef AUTO_TEXT_80022F58_H
#define AUTO_TEXT_80022F58_H

#include "common.h"

typedef struct St80026 { s32 f0; s32 f4; s32 chrIndex; s32 flags; s32 attack; s32 action; s32 keyCount; s32 f1C; s32 w[16][16]; u8 b[16][16]; s32 wait; u8 *f524; } St80026;

/* The stage data of a fight, as far as the collision code reads it. */
typedef struct GStStage {
    u8 pad0[0x48];
    struct F7Set *sets[2];
} GStStage;

/* Work of the running fight or select screen. */
typedef struct FightWork {
    u32 flags;
    u8 pad4[0x18];
    s32 difficulty;
    u8 pad20[0xC];
    GStStage *stage;
    u8 pad30[4];
    s32 msg;
    s32 msgArg;
    s32 unk3C;
    u8 pad40[4];
    s32 unk44;
    f32 unk48[4];
    u8 pad58[0xF0];
} FightWork;

typedef struct GStPlayer {
    u16 flags;
    u8 pad2[4];
    s16 state;
    u8 pad8[2];
    s16 chr;
    s16 color;
    u8 padE[0xE];
    s32 chrFlags;
    u8 pad20[0xE];
    s16 keptDamage;
    s16 keptForm;
    s16 keptBeast;
    u8 pad34[0x30];
    s32 members[9];
    s32 memberColors[9];
    u8 padAC[0xC4];
} GStPlayer;

/* The parts of a character that are read through gameWork. */
typedef struct GStChar {
    u8 pad0[0x10];
    s32 control;
    u8 pad14[0x114];
    u32 moveSetFlags;
} GStChar;

/* State of the game: mode, players, rounds. */
typedef struct GSt {
    s32 flags;
    s32 f4;
    s32 f8;
    s32 phase;
    s32 mode;
    s32 f14;
    s32 playerCount;
    s32 f1C;
    s32 f20;
    u8 pad24[0xC];
    s32 cpuChr;
    s32 cpuColor;
    u8 pad38[8];
    s32 opponentCount;
    s32 stage;
    s32 rematchCount;
    u8 pad4C[8];
    s32 playerMax;
    s32 winsNeeded;
    u8 pad5C[0x3C];
    s32 startStage;
    s32 f9C;
    u8 padA0[4];
    GStPlayer players[4];
    FightWork *fight;
    GStChar *chrs[4];
    u8 pad678[0xC];
    s32 f684;
    u8 pad688[4];
    s32 debugOn;
    u8 pad690[0x28];
} GSt;

extern GSt gameWork;
extern St80026 editWork;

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
