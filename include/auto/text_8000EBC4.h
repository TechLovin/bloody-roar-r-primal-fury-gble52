#ifndef AUTO_TEXT_8000EBC4_H
#define AUTO_TEXT_8000EBC4_H

#include "common.h"

void assetInit(s32 arg0);
s32 assetFreeByData(u32 arg0, u32 arg1);
s32 assetFreeByName(s32 arg0, u32 arg1, u32 arg2);
s32 assetFreeByFlags(u32 arg0, u32 arg1);
u32 assetFree(u32 *arg0);
s32 assetSetDefaultFlags(s32 arg0);
u32 *assetGetNth(u32 arg0, u32 arg1, s32 arg2);
s32 assetGetCount(u32 arg0, u32 arg1);
void assetCopyName(void *dst, const char *s);
s32 assetCompareName(const char *entryName, const char *name);
u8 *assetLoad(s32 arg0, s32 flags);
void *assetLoadArchive(s32 a, u32 flags);
void assetReport(s32 arg0);
void assetReportArchive(void *data);
void assetReportScene(u32 **a);
void assetReportMot(void *motion);
void assetReportPtl(void *particle);
void *assetAlloc(void *arg0, u32 arg1);
void *assetLoadFile(void *arg0, u32 arg1);
void assetFreeArchive(u8 *p);
void *assetParseArchive(s32 arg0, u32 arg1);

#endif
