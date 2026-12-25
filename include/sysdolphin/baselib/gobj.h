#ifndef SYSDOLPHIN_BASELIB_GOBJ_H
#define SYSDOLPHIN_BASELIB_GOBJ_H

#include "common.h"

typedef struct L163Node { struct L163Node *next; u8 cnt; u8 pad[3]; u32 *vals; } L163Node;
typedef struct L163Cfg { u8 a; u8 b; u8 c; u8 d; L163Node *list; } L163Cfg;

extern u8 gobjProcAllocData[44];
extern u8 *gobjGXLinkHeads;
extern s32 *gobjPLinkTails;
extern s32 gobjProcPriority;
extern s32 gobjProcStamp;
extern s32 *gobjProcHeads;
extern u8 gobjKindFog;
extern u8 gobjKindJObj;
extern u8 gobjKindLObj;
extern u8 gobjKindCObj;

void HSD_GObj_RunProcs(void);
void gobjRunGXLinks(char *arg0, u32 arg1);
void gobjRunCameras(void);
void HSD_GObj_LObjCallback(void *arg0);
void HSD_GObj_JObjCallback(void *arg0, s32 arg1);
void gobjGetInitDefaults(void *arg0);
void HSD_GObjInit(L163Cfg *cfg);

#endif
