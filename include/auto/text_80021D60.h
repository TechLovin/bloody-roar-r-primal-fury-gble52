#ifndef AUTO_TEXT_80021D60_H
#define AUTO_TEXT_80021D60_H

#include "common.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8003B800.h"

typedef struct WinEntry {
    u16 count;
    u8 pad2[0x30];
} WinEntry;

typedef struct WinWork {
    u8 key[0x20];
    s32 dirty;
    u8 dbgOptions[0x6C];         /* copy of dbgOptions but for its last word */
    Options options;             /* copy of optionData */
    u8 padEC[0x54C - 0xEC];
    WinEntry entries[18];
    u8 pad8D0[0x20];
    s32 unk8F0;
    s32 unk8F4;
    u8 pad8F8[0x954 - 0x8F8];
} WinWork;
void saveDataClearDirty(s32 unused0);
void fn_80021D74(void *unused, s32 unused2);
void recordEndGame(struct Player *p, s32 arg1);
void recordAddWin(struct Player *p, s32 b);
void recordAddLoss(struct Player *p, s32 b);
void recordAddUse(struct Player *p, s32 b);
void recordAddTime(s32 arg0);
void *saveDataCollect(void);
void saveDataApply(void *arg0);

extern WinWork saveData;

#endif
