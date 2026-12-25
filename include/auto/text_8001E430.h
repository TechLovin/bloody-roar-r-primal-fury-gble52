#ifndef AUTO_TEXT_8001E430_H
#define AUTO_TEXT_8001E430_H

#include "common.h"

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
