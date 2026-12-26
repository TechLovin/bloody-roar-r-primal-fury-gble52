#ifndef AUTO_TEXT_8000C1BC_H
#define AUTO_TEXT_8000C1BC_H

#include "common.h"

void fcacheInit(s32 maxFiles, s32 nameBufSize);
void fcacheClear(void);
s32 fcacheAdd(s32 name);
s32 fcacheGetCount(void);
s32 fcacheFind(s32 name);
u32 fcacheGetLength(s32 index);
void fileMode1Init(void);
s32 fileMode1Load(s32 unused0, s32 unused1);
s32 fileMode1IsFile(s32 unused0);
s32 fileMode1GetLength(s32 unused0);

#endif
