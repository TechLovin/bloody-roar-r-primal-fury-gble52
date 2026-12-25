#ifndef SYSDOLPHIN_BASELIB_GOBJUSERDATA_H
#define SYSDOLPHIN_BASELIB_GOBJUSERDATA_H

#include "common.h"
#include "sysdolphin/baselib/gobj.h"

void GObj_InitUserData(HSD_GObj *gobj, u8 kind, void (*remove_func)(void *data), void *user_data);
void GObj_RemoveUserData(HSD_GObj *gobj);

#endif
