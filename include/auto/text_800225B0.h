#ifndef AUTO_TEXT_800225B0_H
#define AUTO_TEXT_800225B0_H

#include "common.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003CC08.h"

void cmdClearStates(ComboState *p);
void cmdClear(Chr *base);
void cmdSetScript(Chr *arg0, s32 arg1);
void cmdUpdate(Chr *arg0, int arg1);
void cmdDebugPrint(Chr *arg0, s32 unused);

#endif
