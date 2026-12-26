#ifndef AUTO_TEXT_80022F58_H
#define AUTO_TEXT_80022F58_H

#include "common.h"
#include "auto/text_8000A300.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/lobj.h"

typedef struct St80026 { s32 f0; s32 f4; s32 chrIndex; s32 flags; s32 attack; s32 action; s32 keyCount; s32 f1C; s32 w[16][16]; u8 b[16][16]; s32 wait; u8 *f524; } St80026;

/* A light of the fight that changes its colour. */
typedef struct LightSlot {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s16 x4;
    /* 0x06 */ s16 x6;
    /* 0x08 */ f32 blend;
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 pos[3];
    /* 0x1C */ f32 to[3];
    /* 0x28 */ f32 from[3];
    /* 0x34 */ HSD_GObj *gobj;
    /* 0x38 */ HSD_LObj *lobj;
} LightSlot;

/* Work of the running fight or select screen. fightPrint prints it with these names. */
typedef struct FightWork {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 mode;
    /* 0x08 */ s32 step;
    /* 0x0C */ s32 result;
    /* 0x10 */ s32 timeLeft; /* -1: no limit */
    /* 0x14 */ s32 stageNo;
    /* 0x18 */ s32 round;
    /* 0x1C */ s32 difficulty;
    /* 0x20 */ s32 walls;
    /* 0x24 */ s32 setup;
    /* 0x28 */ s32 blood;
    /* 0x2C */ struct Stage *stage;
    /* 0x30 */ struct FightCam *camera;
    /* 0x34 */ s32 msg;
    /* 0x38 */ s32 msgArg;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ f32 unk48[4];
    /* 0x58 */ LightSlot lights[4];
} FightWork;

/* One fight of a player's list of opponents. */
typedef struct Opponent {
    u32 flags; /* 1 first, 2 last but one, 4 last, 0x40 special */
    s16 stage;
    s16 chr;
    s16 level;
    s16 unkA;
} Opponent;

typedef struct Player {
    u16 flags;
    u8 pad2[2];
    s16 index;
    s16 state;
    s16 mode;
    s16 chr;
    s16 color;
    s16 control;
    s16 creditCount;
    u8 pad12[2];
    s32 playTime;
    s32 stateTime;
    s32 chrFlags;
    s32 unk20;
    s32 unk24;
    struct Chr *fighter;
    s16 life;
    s16 keptDamage;
    s16 keptForm;
    s16 keptBeast;
    s16 opponentIndex;
    u8 pad36[2];
    s32 bestStreak; /* fights won in a row against another player */
    s32 winStreak;
    s32 unk40;
    s32 cpuWins;
    s32 wins;
    s32 fightCount;
    s32 straightWins; /* against the computer, without losing a round */
    s32 continueCount;
    s32 totalTime;
    s32 fightTime;
    s32 loseCount;
    s32 members[9];
    s32 memberColors[9];
    Opponent opponents[16];
    s32 spareChr; /* takes the place of an opponent with the player's own character */
} Player; /* 0x170 */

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
    s32 f24;
    s32 f28;
    s32 cpuControl;
    s32 cpuChr;
    s32 cpuColor;
    s32 cpuChrFlags;
    s32 cpuLife;
    s32 opponentCount;
    s32 stage;
    s32 fightNo;
    s32 f4C;
    s32 cpuLevel;
    s32 playerMax;
    s32 winsNeeded;
    s32 teamSize;
    s32 roundTime;
    s32 sound;
    s32 walls;
    s32 blood;
    s32 round;
    s32 cpuMembers[9];
    s32 startStage;
    s32 f9C;
    Opponent *opponent;
    Player players[4];
    FightWork *fight;
    struct Chr *chrs[4];
    s32 f678;
    s32 f67C;
    s32 f680;
    s32 f684;
    u32 f688;
    s32 cheatsOn;
    s32 f690;
    s32 loadedStage;
    s32 loadedChrs[4];
    s32 loadedColors[4];
} GSt; /* 0x6B8 */

extern GSt gameWork;
extern St80026 editWork;

void gameInit(s32 arg0);
void gameApplyOptions(struct Options *options);
void gameApplyDebugMenu(DbgOptions *options);
void gameClear(s32 arg0);
void gameStart(s32 arg0);
void gamePreload(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
void gameFixOpponent(s32 unused0);
void gamePreloadFight(s32 arg0);
void gameCreateFighters(s32 arg0);
struct Chr *gameGetChr(s32 arg0);
s32 gameStartNameEntry(s32 arg0);
s32 gameSaveRanking(Player *player, u8 *name);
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
void gameSetWinner(Player *player, s32 arg1);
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
