#ifndef GAME_GAME_H
#define GAME_GAME_H

#include "common.h"
#include "dolphin/mtx.h"
#include "game/dbg_menu.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/lobj.h"

typedef struct EditWork {
    /* 0x000 */ s32 unk0;
    /* 0x004 */ s32 unk4;
    /* 0x008 */ s32 chrIndex;
    /* 0x00C */ s32 flags;
    /* 0x010 */ s32 attack;
    /* 0x014 */ s32 action;
    /* 0x018 */ s32 keyCount;
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ s32 keys[256]; /* addresses of the edited commands, sorted */
    /* 0x420 */ u8 edited[256]; /* 1: the command has a changed value */
    /* 0x520 */ s32 wait;
    /* 0x524 */ u8 *text;
} EditWork;

/* A light of the fight that changes its colour. */
typedef struct LightSlot {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s16 x4;
    /* 0x06 */ s16 x6;
    /* 0x08 */ f32 blend;
    /* 0x0C */ f32 speed;
    /* 0x10 */ Vec pos;
    /* 0x1C */ f32 to[3];
    /* 0x28 */ Vec from;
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
    /* 0x3C */ s32 msgArg2;
    /* 0x40 */ s32 msgArg3;
    /* 0x44 */ s32 msgFlags;
    /* 0x48 */ f32 msgValues[4];
    /* 0x58 */ LightSlot lights[4];
} FightWork;

/* One fight of a player's list of opponents. */
typedef struct Opponent {
    /* 0x0 */ u32 flags; /* 1 first, 2 last but one, 4 last, 0x40 special */
    /* 0x4 */ s16 stage;
    /* 0x6 */ s16 chr;
    /* 0x8 */ s16 level;
    /* 0xA */ s16 unkA;
} Opponent;

typedef struct Player {
    /* 0x000 */ u16 flags;
    /* 0x002 */ u8 pad2[2];
    /* 0x004 */ s16 index;
    /* 0x006 */ s16 state;
    /* 0x008 */ s16 mode;
    /* 0x00A */ s16 chr;
    /* 0x00C */ s16 color;
    /* 0x00E */ s16 control;
    /* 0x010 */ s16 creditCount;
    /* 0x012 */ u8 pad12[2];
    /* 0x014 */ s32 playTime;
    /* 0x018 */ s32 stateTime;
    /* 0x01C */ s32 chrFlags;
    /* 0x020 */ s32 unk20;
    /* 0x024 */ s32 unk24;
    /* 0x028 */ struct Chr *fighter;
    /* 0x02C */ s16 life;
    /* 0x02E */ s16 keptDamage;
    /* 0x030 */ s16 keptForm;
    /* 0x032 */ s16 keptBeast;
    /* 0x034 */ s16 opponentIndex;
    /* 0x036 */ u8 pad36[2];
    /* 0x038 */ s32 bestStreak; /* fights won in a row against another player */
    /* 0x03C */ s32 winStreak;
    /* 0x040 */ s32 unk40;
    /* 0x044 */ s32 cpuWins;
    /* 0x048 */ s32 wins;
    /* 0x04C */ s32 fightCount;
    /* 0x050 */ s32 straightWins; /* against the computer, without losing a round */
    /* 0x054 */ s32 continueCount;
    /* 0x058 */ s32 totalTime;
    /* 0x05C */ s32 fightTime;
    /* 0x060 */ s32 loseCount;
    /* 0x064 */ s32 members[9];
    /* 0x088 */ s32 memberColors[9];
    /* 0x0AC */ Opponent opponents[16];
    /* 0x16C */ s32 spareChr; /* takes the place of an opponent with the player's own character */
} Player; /* 0x170 */

/* State of the game: mode, players, rounds. */
typedef struct GSt {
    /* 0x000 */ s32 flags;
    /* 0x004 */ s32 msg; /* of gameSend */
    /* 0x008 */ s32 f8;
    /* 0x00C */ s32 phase;
    /* 0x010 */ s32 mode;
    /* 0x014 */ s32 screen; /* 2 title, 3 demo, 4 game, 5 in fn_800240BC, 7 movie */
    /* 0x018 */ s32 playerCount;
    /* 0x01C */ s32 time; /* frames, in all phases */
    /* 0x020 */ s32 phaseTime; /* frames since the phase began */
    /* 0x024 */ s32 f24;
    /* 0x028 */ s32 f28;
    /* 0x02C */ s32 cpuControl;
    /* 0x030 */ s32 cpuChr;
    /* 0x034 */ s32 cpuColor;
    /* 0x038 */ s32 cpuChrFlags;
    /* 0x03C */ s32 cpuLife;
    /* 0x040 */ s32 opponentCount;
    /* 0x044 */ s32 stage;
    /* 0x048 */ s32 fightNo;
    /* 0x04C */ s32 f4C;
    /* 0x050 */ s32 cpuLevel;
    /* 0x054 */ s32 playerMax;
    /* 0x058 */ s32 winsNeeded;
    /* 0x05C */ s32 teamSize;
    /* 0x060 */ s32 roundTime;
    /* 0x064 */ s32 sound;
    /* 0x068 */ s32 walls;
    /* 0x06C */ s32 blood;
    /* 0x070 */ s32 round;
    /* 0x074 */ s32 cpuMembers[9];
    /* 0x098 */ s32 startStage;
    /* 0x09C */ s32 opponentFlags; /* 4: the last one is beaten */
    /* 0x0A0 */ Opponent *opponent;
    /* 0x0A4 */ Player players[4];
    /* 0x664 */ FightWork *fight;
    /* 0x668 */ struct Chr *chrs[4];
    /* 0x678 */ s32 f678;
    /* 0x67C */ s32 f67C;
    /* 0x680 */ s32 f680;
    /* 0x684 */ s32 movieState; /* 0 none, 1 opening, 2 ending, 3 after it, fn_800240BC */
    /* 0x688 */ u32 unlockFlags;
    /* 0x68C */ s32 cheatsOn;
    /* 0x690 */ s32 f690;
    /* 0x694 */ s32 loadedStage;
    /* 0x698 */ s32 loadedChrs[4];
    /* 0x6A8 */ s32 loadedColors[4];
} GSt; /* 0x6B8 */

extern GSt gameWork;
extern EditWork editWork;

void gameInit(s32 op);
void gameApplyOptions(struct Options *options);
void gameApplyDebugMenu(DbgOptions *options);
void gameClear(s32 unused0);
void gameStart(s32 unused0);
void gamePreload(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
void gameFixOpponent(s32 unused0);
void gamePreloadFight(s32 unused0);
void gameCreateFighters(s32 unused0);
struct Chr *gameGetChr(s32 index);
s32 gameStartNameEntry(s32 kind);
s32 gameSaveRanking(Player *player, u8 *name);
s32 fn_800240B4(s32 unused0);
s32 fn_800240BC(s32 unused);
s32 gameStartEndingMovie(s32 unused0);
s32 gameSetMoviePhase(void);
void gameGotoSelect(s32 a, s32 b);
void gameStartSelect(s32 a, s32 b);
void gameGotoGameOver(s32 flags);
void gameEnd(s32 unused);
void gameRemovePlayers(s32 result);
s32 opponentIsFinal(void);
s32 opponentIsSpecial(void);
s32 opponentsAreFinished(void);
s32 fn_80024928(void);
s32 gameCountPlayers(s32 withContinue);
s32 gameCountActive(s32 unused);
s32 gameCountContinue(s32 unused);
s32 gameGetContinueCount(s32 unused0);
void gameCheckContinue(s32 unused0);
s32 gameCountJoined(s32 unused0);
void gameSetWinner(Player *player, s32 force);
s32 gameSkipPressed(s32 allowA);
void gameSend(s32 msg);
s32 gameTask(s32 *state, u32 msg);
void fn_80025060(s32 unused0, s32 unused1);
s32 fn_80025064(void);
void gameUpdatePlayers(s32 unused0);
void gameUpdatePause(s32 unused0);
void gameNextState(s32 unused);
void gameUpdate(s32 unused0);
void editClear(void);
void editOpen(u8 *text, s32 chrIndex);
void editSelect(s32 attack);
void editClearFlags(s32 mask);
void editToggleFlags(s32 mask);

#endif
