#ifndef AUTO_TEXT_8001E430_H
#define AUTO_TEXT_8001E430_H

#include "common.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003CC08.h"

extern s32 chrAutoGuardCount;

void chrSetForm(Chr *self, s32 formId);
void chrEndBeast(Chr *p, s32 a, s32 b);
s32 chrCanAutoGuard(Chr *chr);

#endif
