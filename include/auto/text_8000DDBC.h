#ifndef AUTO_TEXT_8000DDBC_H
#define AUTO_TEXT_8000DDBC_H

#include "common.h"

extern s32 packMax;

void packInit(s32 n);
s32 packLoad(void *name, s32 flags);
s32 packOpen(void *arg0, s32 flags);
s32 packClose(s32 arg0);
void packReport(s32 arg0);
s32 packIsFile(const char *name);
u32 packGetLength(const char *name);
u32 packLoadFile(const char *name, void *dst);
u32 lzDecode(u8 *arg0, u8 *arg1, u32 arg2, u32 arg3);

#endif
