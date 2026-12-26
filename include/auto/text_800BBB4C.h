#ifndef AUTO_TEXT_800BBB4C_H
#define AUTO_TEXT_800BBB4C_H

#include "common.h"

BOOL hostEnumCallback(s32 arg0);
void hostPushEvent(s32 arg0);
void hostInit(void);
void hostCheck(s32 unused0);
s32 hostOpen(s32 arg0);
void hostExit(void);
s32 hostUpdate(void);
s32 hostLoadFile(char *path, void **arg1, u32 *arg2);
s32 hostSaveFile(u8 *name, void *arg1, u32 size, s32 arg3);
s32 hostSelectFile(char *dst, s32 arg1, s32 arg2);
void hostForgetDir(void);
s32 dvdSelectFile(char *out, s32 unused, u32 flags);
void dvdForgetDir(void);
void fileSelectFree(void);

#endif
