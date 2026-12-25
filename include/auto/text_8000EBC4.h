#ifndef AUTO_TEXT_8000EBC4_H
#define AUTO_TEXT_8000EBC4_H

#include "common.h"
#include "sysdolphin/baselib/fog.h"
#include "sysdolphin/baselib/lobj.h"

typedef struct LightSetDesc {
    /* 0x00 */ HSD_LObjDesc *desc;
    /* 0x04 */ HSD_LightAnim **anims;
} LightSetDesc;

/* the scene_data symbol of a .dat file */
typedef struct SceneData {
    /* 0x00 */ void *models;
    /* 0x04 */ void **cameras;
    /* 0x08 */ LightSetDesc **lights;
    /* 0x0C */ HSD_FogDesc **fogs;
} SceneData;

/* A loaded file and the data found in it, by file type. */
typedef struct Asset {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 unk4;
    /* 0x08 */ void *unk8;
    /* 0x0C */ void *prev;
    /* 0x10 */ void *next;
    /* 0x14 */ char name[0x10];
    /* 0x24 */ u32 archive;
    /* 0x28 */ SceneData *sceneData;
    /* 0x2C */ u32 jcv;
    /* 0x30 */ u32 motion;
    /* 0x34 */ u32 particles;
    /* 0x38 */ u32 unk38;
    /* 0x3C */ u32 unk3C;
} Asset;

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
void *assetLoad(s32 arg0, s32 flags);
void *assetLoadArchive(s32 a, u32 flags);
void assetReport(s32 arg0);
void assetReportArchive(void *data);
void assetReportScene(SceneData *scene);
void assetReportMot(void *motion);
void assetReportPtl(void *particle);
void *assetAlloc(void *arg0, u32 arg1);
void *assetLoadFile(void *arg0, u32 arg1);
void assetFreeArchive(u8 *p);
void *assetParseArchive(s32 arg0, u32 arg1);

#endif
