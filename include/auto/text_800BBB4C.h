#ifndef AUTO_TEXT_800BBB4C_H
#define AUTO_TEXT_800BBB4C_H

#include "common.h"

BOOL hostEnumCallback(s32 device);
void hostPushEvent(s32 event);
void hostInit(void);
void hostCheck(s32 unused0);
s32 hostOpen(s32 channel);
void hostExit(void);
s32 hostUpdate(void);
s32 hostLoadFile(char *path, void **out, u32 *outSize);
s32 hostSaveFile(u8 *name, void *buf, u32 size, s32 step);
s32 hostSelectFile(char *dst, char *ext, s32 flags);
void hostForgetDir(void);
s32 dvdSelectFile(char *out, char *unused1, u32 flags);
void dvdForgetDir(void);
void fileSelectFree(void);

#endif
