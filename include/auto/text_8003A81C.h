#ifndef AUTO_TEXT_8003A81C_H
#define AUTO_TEXT_8003A81C_H

#include "common.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003CC08.h"

void inputResetConfig(s32 unused0);
u16 inputMapButtons(u16 *padMap, s32 buttons);
void inputClear(Chr *chr);

void inputInit(Chr *chr, s32 unused);
s32 inputCheckGuard(Chr *arg0, s32 unused1);
void inputResetGuard(Chr *arg0);
void inputUpdateTimers(Chr *chr, s32 unused);
void inputUpdateHistory(Chr *obj, int unused);
void inputUpdate(Chr *chr, int buttons);
void inputPrint(Chr *arg0, s32 unused);
void inputPrintHistory(Chr *chr, s32 unused);
void playerInit(struct Player *p, s32 index, s32 unused2);
void playerInitSelection(struct Player *p, s32 unused);
void fn_8003B7E0(struct Player *player, s32 unused1);
void playerStartFight(struct Player *p, s32 unused1);

#endif
