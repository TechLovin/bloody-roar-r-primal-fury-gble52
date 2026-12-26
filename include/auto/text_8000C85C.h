#ifndef AUTO_TEXT_8000C85C_H
#define AUTO_TEXT_8000C85C_H

#include "common.h"
#include "auto/text_80007778.h"

/* A file kept in the ARAM. */
typedef struct AramFile {
    /* 0x00 */ u32 flags;
    /* 0x04 */ ListNode node;
    /* 0x10 */ u32 offset; /* in the ARAM file area */
    /* 0x14 */ s32 size;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ char name[0x10]; /* the last 15 characters of the path */
} AramFile;

void aramFileSetArea(s32 base, s32 size);
void aramFileInit(s32 max);
s32 aramFileFreeByFlags(u32 flags, u32 keepFlags);
s32 aramFileFree(AramFile *file);
AramFile *aramFileLoad(char *name, s32 flags);
s32 aramFileSetCacheFlags(s32 flags);
AramFile *aramFileCache(char *name, void *buf, s32 size);
AramFile *aramFileAdd(const char *name, void *buf, s32 size, s32 flags);
AramFile *aramFileNew(s32 offset, const char *name);
AramFile *aramFileFind(char *name);
s32 aramFileIsFile(char *name);
u32 aramFileGetLength(char *name);
u32 aramFileRead(char *name, void *dst);
s32 aramFileReadSize(char *name, void *dst, s32 offset, s32 size);
void aramFileCompact(s32 unused0);
void aramFileReport(s32 listFiles);

#endif
