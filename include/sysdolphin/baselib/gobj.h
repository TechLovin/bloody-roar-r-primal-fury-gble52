#ifndef SYSDOLPHIN_BASELIB_GOBJ_H
#define SYSDOLPHIN_BASELIB_GOBJ_H

#include "common.h"

void HSD_GObj_RunProcs(void);
void gobjRunGXLinks(char *arg0, u32 arg1);
void gobjRunCameras(void);
void HSD_GObj_LObjCallback(void *arg0);
void HSD_GObj_JObjCallback(void *arg0, s32 arg1);
void gobjGetInitDefaults(void *arg0);

#endif
