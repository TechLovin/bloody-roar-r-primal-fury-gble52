#ifndef AUTO_TEXT_8003AA6C_H
#define AUTO_TEXT_8003AA6C_H

#include "common.h"
#include "auto/text_8003B800.h"

void inputInit(Chr *arg0, s32 unused);
s32 inputCheckGuard(Chr *arg0, s32 arg1);
void inputResetGuard(Chr *arg0);
void inputUpdateTimers(Chr *arg0, s32 unused);
void inputUpdateHistory(Chr *p, int unused);
void inputUpdate(Chr *arg0, int arg1);
void inputPrint(Chr *arg0, s32 unused);
void inputPrintHistory(Chr *arg0, s32 unused);
void playerInit(void *arg0, s32 arg1, s32 arg2);
void playerInitSelection(void *p, s32 unused);
void fn_8003B7E0(u8 *arg0, s32 arg1);
void playerStartFight(void *arg0, s32 unused1);

#endif
