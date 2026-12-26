#ifndef AUTO_TEXT_800C8E70_H
#define AUTO_TEXT_800C8E70_H

#include "common.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/jobj.h"
#include "auto/text_80010120.h"
#include "auto/text_80016DE4.h"

void fxViewControlUpdate(HSD_GObj *gobj);
void fxViewControlInit(void);
void fxViewControlFree(void *data);
s32 fxViewAddControl(s32 arg0, void *arg1, void *arg2, void *arg3, void *arg4);
void fxViewRemoveControl(char *arg0);

#endif
