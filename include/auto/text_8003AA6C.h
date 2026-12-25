#ifndef AUTO_TEXT_8003AA6C_H
#define AUTO_TEXT_8003AA6C_H

#include "common.h"

void inputInit(u8 *arg0, s32 unused);
s32 inputCheckGuard(void *arg0, s32 arg1);
void inputResetGuard(void *arg0);
void inputUpdateTimers(u8 *arg0, s32 unused);
void inputUpdateHistory(void *p, int unused);
void inputUpdate(void *arg0, int arg1);
void inputPrint(void *arg0, s32 unused);
void inputPrintHistory(u8 *arg0, s32 unused);
void playerInit(void *arg0, s32 arg1, s32 arg2);
void playerInitSelection(void *p, s32 unused);
void fn_8003B7E0(u8 *arg0, s32 arg1);
void playerStartFight(void *arg0, s32 unused1);

#endif
