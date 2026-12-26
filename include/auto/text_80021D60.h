#ifndef AUTO_TEXT_80021D60_H
#define AUTO_TEXT_80021D60_H

#include "common.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8003B800.h"

/* what a character has been used for */
typedef struct CharRecord {
    /* 0x00 */ u16 uses;
    /* 0x02 */ u16 wins;
    /* 0x04 */ u16 comWins; /* against the computer */
    /* 0x06 */ u16 comFights;
    /* 0x08 */ u16 humanWins;
    /* 0x0A */ u16 humanFights;
    /* 0x0C */ u16 maxStreak;
    /* 0x0E */ u16 winsAgainst[18]; /* another player's character */
} CharRecord; /* size 0x32 */

/* one line of a ranking */
typedef struct RankEntry {
    /* 0x00 */ char name[4];
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8; /* Player.unk24 */
    /* 0x0C */ s32 time;
    /* 0x10 */ s32 winStreak;
    /* 0x14 */ s32 wins;
    /* 0x18 */ s16 chr;
    /* 0x1A */ s16 mode;
} RankEntry; /* size 0x1C */

/* What is saved on the memory card. */
typedef struct SaveData {
    /* 0x000 */ u8 key[0x20];
    /* 0x020 */ s32 dirty; /* not saved yet */
    /* 0x024 */ u8 dbgOptions[0x6C]; /* copy of dbgOptions but for its last word */
    /* 0x090 */ Options options; /* copy of optionData */
    /* 0x0EC */ RankEntry arcadeRanking[10];
    /* 0x204 */ RankEntry versusRanking[10];
    /* 0x31C */ RankEntry timeRanking[10];
    /* 0x434 */ RankEntry survivalRanking[10];
    /* 0x54C */ CharRecord entries[18];
    /* 0x8D0 */ u8 pad8D0[0x20];
    /* 0x8F0 */ s32 fights; /* recordAddTime counts it */
    /* 0x8F4 */ s32 unk8F4;
    /* 0x8F8 */ s32 oneCoinGames; /* by the texts of recordDebugPrint */
    /* 0x8FC */ s32 fewCoinGames; /* 2 to 5 */
    /* 0x900 */ s32 manyCoinGames; /* 6 and more */
    /* 0x904 */ s32 endings;
    /* 0x908 */ s32 endingTime; /* of all endings together */
    /* 0x90C */ s32 endingCoins;
    /* 0x910 */ s32 unk910;
    /* 0x914 */ u16 padMaps[4][8]; /* the button for each action, one row per player */
} SaveData; /* size 0x954 */
void saveDataClearDirty(s32 unused0);
void fn_80021D74(void *unused, s32 unused2);
void recordEndGame(struct Player *p, s32 result);
void recordAddWin(struct Player *player, s32 b);
void recordAddLoss(struct Player *player, s32 b);
void recordAddUse(struct Player *p, s32 b);
void recordAddTime(s32 phase);
void *saveDataCollect(void);
void saveDataApply(void *src);

extern SaveData saveData;

#endif
