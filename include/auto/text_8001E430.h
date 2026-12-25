#ifndef AUTO_TEXT_8001E430_H
#define AUTO_TEXT_8001E430_H

#include "common.h"
#include "auto/text_8000984C.h"
#include "auto/text_8003B800.h"

typedef struct WinEntry {
    u16 count;
    u8 pad2[0x30];
} WinEntry;

typedef struct WinWork {
    u8 key[0x20];
    s32 dirty;
    s16 option[0x36];
    Options options;             /* copy of optionData */
    u8 padEC[0x54C - 0xEC];
    WinEntry entries[18];
    u8 pad8D0[0x20];
    s32 unk8F0;
    s32 unk8F4;
    u8 pad8F8[0x954 - 0x8F8];
} WinWork;

extern WinWork saveData;

typedef struct LcgObj { s32 pad0[4]; s32 seed; } LcgObj;

void chrSetForm(Chr *arg0, s32 arg1);
void chrEndBeast(Chr *p, s32 a, s32 b);
s32 chrCanAutoGuard(Chr *arg0);
void chrUpdateGuardFlags(Chr *arg0);
s32 chrChooseAction(Chr *arg0, s32 arg1);
void saveDataClearDirty(void);
void fn_80021D74(void *unused, s32 unused2);
void recordEndGame(struct Player *p, s32 arg1);
void recordAddWin(struct Player *p, s32 b);
void recordAddLoss(struct Player *p, s32 b);
void recordAddUse(struct Player *p, s32 b);
void recordAddTime(s32 arg0);
void *saveDataCollect(void);
void saveDataApply(void *arg0);
void cmdClearStates(ComboState *p);
void cmdClear(Chr *base);
void cmdSetScript(Chr *arg0, s32 arg1);
void cmdUpdate(Chr *arg0, int arg1);
void cmdDebugPrint(Chr *arg0, s32 unused);
void *cpuCreate(Chr *arg0, s32 unused1);
s32 chrGetPadHeld(Chr *arg0, s32 arg1);
void fn_80022EEC(Chr *arg0, s32 unused);
s32 lcgNext(LcgObj *arg0);
s32 cpuRandRange(LcgObj *arg0, s32 arg1, s32 arg2);

#endif
