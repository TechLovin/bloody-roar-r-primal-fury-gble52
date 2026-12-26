#ifndef GAME_MC_MAIN_H
#define GAME_MC_MAIN_H

#include "common.h"
#include "dolphin/card.h"

/* A texture file (.tpl), with the names of the SDK's texPalette.h. */
typedef struct TEXHeader {
    /* 0x00 */ u16 height;
    /* 0x02 */ u16 width;
    /* 0x04 */ u32 format;
    /* 0x08 */ void *data;
    /* 0x0C */ u32 wrapS;
    /* 0x10 */ u32 wrapT;
    /* 0x14 */ u32 minFilter;
    /* 0x18 */ u32 magFilter;
    /* 0x1C */ f32 LODBias;
    /* 0x20 */ u8 edgeLODEnable;
    /* 0x21 */ u8 minLOD;
    /* 0x22 */ u8 maxLOD;
    /* 0x23 */ u8 unpacked;
} TEXHeader; /* size 0x24 */

typedef struct CLUTHeader {
    /* 0x00 */ u16 numEntries;
    /* 0x02 */ u8 unpacked;
    /* 0x03 */ u8 pad3;
    /* 0x04 */ u32 format;
    /* 0x08 */ void *data;
} CLUTHeader; /* size 0xC */

typedef struct TEXDescriptor {
    /* 0x00 */ TEXHeader *textureHeader;
    /* 0x04 */ CLUTHeader *CLUTHeader;
} TEXDescriptor; /* size 0x8 */

typedef struct TEXPalette {
    /* 0x00 */ u32 versionNumber;
    /* 0x04 */ u32 numDescriptors;
    /* 0x08 */ TEXDescriptor *descriptorArray;
} TEXPalette; /* size 0xC */

/* What a file on the memory card shows in the console's menu. */
typedef struct CardHeader {
    /* 0x000 */ char title[0x20];
    /* 0x020 */ char subtitle[0x20];
    /* 0x040 */ char comment[0x100];
    /* 0x140 */ s32 iconCount;
    /* 0x144 */ void *banner;
    /* 0x148 */ void *bannerTlut; /* NULL: the banner has direct colors */
    /* 0x14C */ void *icons[8];
    /* 0x16C */ void *iconTlut;
} CardHeader; /* size 0x170 */

struct McTask;

void mcInit(s32 initCard);
s32 mcCheckRemoved(s32 chan);
s32 mcIsUnmounted(s32 chan);
s32 mcGetError(s32 chan);
u16 mcGetMemSize(s32 chan);
u32 mcGetSectorSize(s32 chan);
u32 mcGetEncoding(s32 chan);
CARDStat *mcGetStat(s32 chan);
s32 mcMount(s32 chan);
s32 mcQuerySize(s32 chan, s32 memSize);
u16 mcQueryEncoding(s32 chan);
s32 mcUnmount(s32 chan);
s32 mcFormat(s32 chan);
s32 mcClose(s32 chan);
s32 mcDelete(s32 chan, char *name);
s32 mcRead(s32 chan, void *buf, s32 blocks, s32 block, s32 mode);
s32 mcWrite(s32 chan, void *buf, s32 blocks, s32 block, s32 mode);
s32 mcReadStat(s32 chan);
s32 mcWriteStat(s32 chan);
void mcFillHeader(CARDStat *p, CardHeader *b, u32 flags, u8 *dst);
s32 mcBuildHeader(s32 chan, CardHeader *header, u32 flags, void *dst, s32 size);
s32 mcGetFree(s32 chan, s32 *byteNotUsed, s32 *filesNotUsed);
s32 mcFlagsAnd(s32 mask);
s32 mcFlagsTest(s32 mask);
u32 mcGetHeaderBlocks(s32 format);
s32 mcLoadIconsType(CardHeader *header, s32 format);
void mcLoadTexture(char *name, s32 slot);
void mcFreeTextures(void);
s32 mcLoadTask(struct McTask *mc, u32 msg);
void mcStartLoad(s32 autoSave);
s32 mcRunSave(s32 autoSave);
s32 mcSaveTask(void *p, u32 msg);
void mcStartSave(s32 autoSave);
s32 mcChecksum(u8 *data, u32 size);
s32 mcProbeFailed(s32 chan);
s32 mcProbeUpdateFailed(s32 chan);
s32 mcMountMsg(s32 chan);
s32 mcFormatMsg(s32 chan);
s32 mcCheckMsg(s32 chan);
s32 mcOpenMsg(s32 chan, char *fileName, s32 unused2);
s32 mcCreateMsg(s32 chan, char *fileName, s32 blocks);
s32 mcReadStart(s32 chan, void *buf, s32 blocks, s32 block);
s32 mcReadPoll(s32 chan, void *buf, s32 blocks, s32 block);
s32 mcWriteStart(s32 chan, void *buf, s32 blocks, s32 block);
s32 mcWritePoll(s32 chan, void *buf, s32 blocks, s32 block);
void mcDrawMessage(s32 slot, s32 msg, s32 textFlags);
void TEXGetPalette(TEXPalette **palette, char *name);
TEXDescriptor *TEXGet(TEXPalette *palette, u32 id);
void TEXReleasePalette(TEXPalette **palette, s32 unused1);
void vecFromLatLong(f32 *out, s32 x, s32 y);

#endif
