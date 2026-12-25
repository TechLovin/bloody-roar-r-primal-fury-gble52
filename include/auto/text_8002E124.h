#ifndef AUTO_TEXT_8002E124_H
#define AUTO_TEXT_8002E124_H

#include "common.h"

void *nameEntryCreate(void *arg0, s32 arg1);
s32 nameEntryInit(u8 *arg0, u8 *arg1);
s32 nameEntryInput(u8 *arg0, s32 arg1);
s32 nameEntryUpdate(u8 *arg0, s32 arg1);
s32 nameEntryDrawHelp(); /* no parameter list: callers pass different arguments */
s32 fn_8002EA94(s32 unused0, s32 unused1);
s32 nameEntryShowLetter(void *a0, s32 arg1);
s32 nameEntryFinish(u8 *o);
s32 nameEntryClose(u8 *arg0);
s32 roundInit(u8 *arg, s32 b);
void fightInit(u8 *arg0, s32 arg1);
void fightCreate(s32 unused0);
void fightSend(s32 arg0);
void fightPrint(s32 *arg0, s32 unused);

#endif
