#ifndef AUTO_TEXT_8000DDBC_H
#define AUTO_TEXT_8000DDBC_H

#include "common.h"

extern s32 packMax;

void packInit(s32 n);
s32 packLoad(char *name, s32 flags);
s32 packOpen(char *name, s32 flags);
s32 packClose(s32 handle);
void packReport(s32 verbose);
s32 packIsFile(const char *name);
u32 packGetLength(const char *name);
u32 packLoadFile(const char *name, void *dst);
u32 lzDecode(u8 *out, u8 *packed, u32 packedSize, u32 size);

#endif
