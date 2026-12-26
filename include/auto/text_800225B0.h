#ifndef AUTO_TEXT_800225B0_H
#define AUTO_TEXT_800225B0_H

#include "common.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003CC08.h"

void cmdClearStates(ComboState *p);
void cmdClear(Chr *base);
void cmdSetScript(Chr *chr, s32 script);
void cmdUpdate(Chr *chr, int unused1);
void cmdDebugPrint(Chr *chr, s32 unused);

#endif
