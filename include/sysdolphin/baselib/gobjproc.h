#ifndef SYSDOLPHIN_BASELIB_GOBJPROC_H
#define SYSDOLPHIN_BASELIB_GOBJPROC_H

#include "common.h"
#include "sysdolphin/baselib/gobj.h"

void HSD_GObjProc_QueueProc(HSD_GObjProc *proc);
void HSD_GObjProc_UnqueueProc(HSD_GObjProc *proc);
HSD_GObjProc *HSD_GObj_SetupProc(HSD_GObj *gobj, void (*on_invoke)(HSD_GObj *gobj), u8 pri);
void HSD_GObjProc_RemoveProc(HSD_GObjProc *proc);
void HSD_GObjProc_RemoveAllProcs(HSD_GObj *gobj);

#endif
