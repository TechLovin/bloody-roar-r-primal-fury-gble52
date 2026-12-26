#ifndef AUTO_TEXT_8000C1BC_H
#define AUTO_TEXT_8000C1BC_H

#include "common.h"

void fcacheInit(s32 maxFiles, s32 nameBufSize);
void fcacheClear(void);
s32 fcacheAdd(char *name);
s32 fcacheGetCount(void);
s32 fcacheFind(char *name);
u32 fcacheGetLength(s32 index);
void fileMode1Init(void);
s32 fileMode1Load(char *unused0, void *unused1);
s32 fileMode1IsFile(char *unused0);
s32 fileMode1GetLength(char *unused0);

#endif
