#ifndef SYSDOLPHIN_BASELIB_GOBJPLINK_H
#define SYSDOLPHIN_BASELIB_GOBJPLINK_H

#include "common.h"
#include "sysdolphin/baselib/objalloc.h"
#include "sysdolphin/baselib/gobj.h"

extern HSD_ObjAllocData gobjAllocData;

HSD_GObj *GObj_Create(u16 classifier, u8 p_link, u8 priority);
HSD_GObj *gobjCreateFirst(u16 classifier, u8 p_link, u8 priority);
HSD_GObj *gobjCreateAfter(u16 classifier, HSD_GObj *ref);
HSD_GObj *gobjCreateBefore(u16 classifier, HSD_GObj *ref);
void HSD_GObjFree(HSD_GObj *gobj);
void gobjMovePLink(s32 where, HSD_GObj *gobj, u8 p_link, u8 priority, HSD_GObj *ref);

#endif
