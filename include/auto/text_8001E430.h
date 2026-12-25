#ifndef AUTO_TEXT_8001E430_H
#define AUTO_TEXT_8001E430_H

#include "common.h"

typedef struct WinEntry {
    u16 count;
    u8 pad2[0x30];
} WinEntry;

typedef struct WinWork {
    u8 key[0x20];
    s32 dirty;
    s16 option[0x36];
    s16 rule[0x2E];
    u8 padEC[0x54C - 0xEC];
    WinEntry entries[18];
    u8 pad8D0[0x20];
    s32 unk8F0;
    s32 unk8F4;
    u8 pad8F8[0x954 - 0x8F8];
} WinWork;

extern WinWork saveData;

typedef struct LcgObj { s32 pad0[4]; s32 seed; } LcgObj;

void chrSetForm(void *arg0, s32 arg1);
void chrEndBeast(u8 *p, s32 a, s32 b);
s32 chrCanAutoGuard(u8 *arg0);
void chrUpdateGuardFlags(u8 *arg0);
s32 chrChooseAction(void *arg0, s32 arg1);
void saveDataClearDirty(void);
void fn_80021D74(void *unused, s32 unused2);
void recordEndGame(void *arg0, s32 arg1);
void recordAddWin(s32 *a, s32 b);
void recordAddLoss(s32 *a, s32 b);
void recordAddUse(void *arg, s32 b);
void recordAddTime(s32 arg0);
void *saveDataCollect(void);
void saveDataApply(void *arg0);
void cmdClearStates(s16 *p);
void cmdClear(s16 *base);
void cmdSetScript(void *arg0, s32 arg1);
void cmdUpdate(void *arg0, int arg1);
void cmdDebugPrint(u8 *arg0, s32 unused);
void *cpuCreate(s32 *arg0, s32 unused1);
s32 chrGetPadHeld(void *arg0, s32 arg1);
void fn_80022EEC(void *arg0, s32 unused);
s32 lcgNext(LcgObj *arg0);
s32 cpuRandRange(LcgObj *arg0, s32 arg1, s32 arg2);

#endif
