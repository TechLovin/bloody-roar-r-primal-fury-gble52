#ifndef AUTO_TEXT_8003A81C_H
#define AUTO_TEXT_8003A81C_H

#include "common.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003CC08.h"

void inputResetConfig(s32 arg0);
u16 inputMapButtons(u16 *map, s32 arg1);
void inputClear(Chr *arg0);

void inputInit(Chr *arg0, s32 unused);
s32 inputCheckGuard(Chr *arg0, s32 arg1);
void inputResetGuard(Chr *arg0);
void inputUpdateTimers(Chr *arg0, s32 unused);
void inputUpdateHistory(Chr *p, int unused);
void inputUpdate(Chr *arg0, int arg1);
void inputPrint(Chr *arg0, s32 unused);
void inputPrintHistory(Chr *arg0, s32 unused);
void playerInit(struct Player *p, s32 index, s32 arg2);
void playerInitSelection(struct Player *p, s32 unused);
void fn_8003B7E0(struct Player *arg0, s32 arg1);
void playerStartFight(struct Player *p, s32 unused1);

#endif
