#ifndef AUTO_TEXT_8000EBC4_H
#define AUTO_TEXT_8000EBC4_H

#include "common.h"
#include "sysdolphin/baselib/particle.h"
#include "auto/text_80007778.h"
#include "sysdolphin/baselib/archive.h"
#include "sysdolphin/baselib/fog.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/lobj.h"

typedef struct LightSetDesc {
    /* 0x00 */ HSD_LObjDesc *desc;
    /* 0x04 */ HSD_LightAnim **anims;
} LightSetDesc;

/* one model of a .dat file; the lists of animations end with NULL and may be missing */
typedef struct ModelDesc {
    /* 0x00 */ HSD_Joint *joint;
    /* 0x04 */ HSD_AnimJoint **anims;
    /* 0x08 */ HSD_MatAnimJoint **matAnims;
    /* 0x0C */ HSD_ShapeAnimJoint **shapeAnims;
} ModelDesc;

/* the scene_data symbol of a .dat file */
typedef struct SceneData {
    /* 0x00 */ ModelDesc **models;
    /* 0x04 */ void **cameras;
    /* 0x08 */ LightSetDesc **lights;
    /* 0x0C */ HSD_FogDesc **fogs;
} SceneData;

/* The files of a particle bank, by their extensions. */
typedef struct ParticleFiles {
    /* 0x0 */ PsCmdFile *ptl;
    /* 0x4 */ s32 *txg;
    /* 0x8 */ s32 *ref;
    /* 0xC */ void *txf; /* may be missing */
} ParticleFiles;

/* What a .jcv file says about a model of the .dat file: a count, then the numbers of the JObjs or DObjs. */
typedef struct ModelTables {
    /* 0x0 */ s16 *joints;
    /* 0x4 */ s16 *dobjs;
} ModelTables;

/* A loaded file and the data found in it, by file type. */
typedef struct Asset {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 unk4;
    /* 0x08 */ ListNode node;
    /* 0x14 */ char name[0x10];
    /* 0x24 */ HSD_Archive *archive;
    /* 0x28 */ SceneData *sceneData;
    /* 0x2C */ struct ModelTables **jcv;
    /* 0x30 */ struct MotBank *motion;
    /* 0x34 */ ParticleFiles *particles;
    /* 0x38 */ struct Txg *textures;
    /* 0x3C */ char *sequence;
} Asset; /* size 0x40 */

void assetInit(s32 maxAssets);
s32 assetFreeByData(void *data, u32 types);
s32 assetFreeByName(char *name, u32 include, u32 exclude);
s32 assetFreeByFlags(u32 include, u32 exclude);
u32 assetFree(Asset *asset);
s32 assetSetDefaultFlags(s32 flags);
Asset *assetGetNth(u32 include, u32 exclude, s32 index);
s32 assetGetCount(u32 include, u32 exclude);
void assetCopyName(void *dst, const char *s);
s32 assetCompareName(const char *entryName, const char *name);
Asset *assetLoad(char *name, s32 flags);
HSD_Archive *assetLoadArchive(char *path, u32 flags);
void assetReport(s32 detailed);
void assetReportArchive(void *data);
void assetReportScene(SceneData *scene);
void assetReportMot(void *motion);
void assetReportPtl(void *particle);
void *assetAlloc(s32 size, u32 atEnd);
void *assetLoadFile(void *path, u32 atEnd);
void assetFreeArchive(HSD_Archive *archive);
HSD_Archive *assetParseArchive(char *path, u32 arg1);

#endif
