#ifndef AUTO_TEXT_80013C70_H
#define AUTO_TEXT_80013C70_H

#include "common.h"
#include "auto/text_80010120.h"
#include "sysdolphin/baselib/aobj.h"

s32 modelAddAnim(); /* no parameter list: callers pass different arguments */
void modelReqAnim(Model *model, f32 frame);
void aobjFindLongest(HSD_AObj *aobj, f32 *longest);
s32 modelGetAnimFrame(Model *model, f32 *frame, f32 *end);
s32 modelReqAnimAt(Model *model, f32 frame);

#endif
