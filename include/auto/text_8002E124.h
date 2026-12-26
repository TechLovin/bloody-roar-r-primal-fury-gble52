#ifndef AUTO_TEXT_8002E124_H
#define AUTO_TEXT_8002E124_H

#include "common.h"
#include "auto/text_80089318.h"
#include "auto/text_80022F58.h"

/* The screen where a name for the ranking is entered. Its script allocates it and loads the sprites. */
typedef struct NameEntry {
    /* 0x00 */ Obj2d *mode; /* these four are the first texts of the result */
    /* 0x04 */ Obj2d *rankText;
    /* 0x08 */ Obj2d *headline;
    /* 0x0C */ Obj2d *result;
    /* 0x10 */ Obj2d *wheel[0x17];
    /* 0x6C */ Obj2d *letters[3]; /* of the name */
    /* 0x78 */ Obj2d *cursors[3];
    /* 0x84 */ Obj2d *unk84;
    /* 0x88 */ Obj2d *frames[3][2]; /* left and right half, behind the texts (GUESS) */
    /* 0xA0 */ Obj2d *unkA0[9];
    /* 0xC4 */ Obj2d *arrows[2];
    /* 0xCC */ u32 flags; /* 1, 2: the wheel turns to END by itself, 4: it is there */
    /* 0xD0 */ s32 state;
    /* 0xD4 */ s32 unkD4;
    /* 0xD8 */ s32 start; /* letter in the wheel's first place */
    /* 0xDC */ s32 firstSlot; /* sprite of that place */
    /* 0xE0 */ s32 wait;
    /* 0xE4 */ s32 moveWait;
    /* 0xE8 */ s32 winStreak;
    /* 0xEC */ s32 wins;
    /* 0xF0 */ s32 totalTime;
    /* 0xF4 */ s32 rank;
    /* 0xF8 */ s32 position; /* of the letter that is entered next */
    /* 0xFC */ u8 name[4];
} NameEntry; /* size 0x100 */

void *nameEntryCreate(Player *player, s32 arg1);
s32 nameEntryInit(NameEntry *entry, s32 kind);
s32 nameEntryInput(NameEntry *entry, s32 arg1);
s32 nameEntryUpdate(NameEntry *entry, s32 arg1);
s32 nameEntryDrawHelp(); /* no parameter list: callers pass different arguments */
s32 fn_8002EA94(s32 unused0, s32 unused1);
s32 nameEntryShowLetter(NameEntry *entry, s32 arg1);
s32 nameEntryFinish(NameEntry *entry);
s32 nameEntryClose(NameEntry *entry);
s32 roundInit(struct FightWork *a, s32 b);
void fightInit(struct FightWork *arg0, s32 arg1);
void fightCreate(s32 unused0);
void fightSend(s32 arg0);
void fightPrint(struct FightWork *arg0, s32 unused);

#endif
