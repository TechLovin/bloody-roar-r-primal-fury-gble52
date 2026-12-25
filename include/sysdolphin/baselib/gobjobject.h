#ifndef SYSDOLPHIN_BASELIB_GOBJOBJECT_H
#define SYSDOLPHIN_BASELIB_GOBJOBJECT_H

#include "common.h"
#include "sysdolphin/baselib/gobj.h"

HSD_GObj *gobjFindInLink(u16 classifier, u8 p_link);
HSD_GObj *gobjFind(u16 classifier);
void gobjSetObj(HSD_GObj *gobj, u8 kind, void *obj);
void gobjFreeObj(HSD_GObj *gobj);

#endif
