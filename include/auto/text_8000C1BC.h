#ifndef AUTO_TEXT_8000C1BC_H
#define AUTO_TEXT_8000C1BC_H

#include "common.h"

void fcacheInit(s32 arg0, s32 arg1);
void fcacheClear(void);
s32 fcacheAdd(s32 arg0);
s32 fcacheGetCount(void);
s32 fcacheFind(s32 arg0);
u32 fcacheGetLength(s32 arg0);
void fileMode1Init(void);
s32 fileMode1Load(s32 unused0, s32 unused1);
s32 fileMode1IsFile(s32 unused0);
s32 fileMode1GetLength(s32 unused0);

#endif
