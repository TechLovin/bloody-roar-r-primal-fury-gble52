#ifndef GAME_MODEL_ANIM_H
#define GAME_MODEL_ANIM_H

#include "common.h"
#include "game/model.h"
#include "sysdolphin/baselib/aobj.h"

s32 modelAddAnim(Model *model, s32 index, s32 unused2);
void modelReqAnim(Model *model, f32 frame);
void aobjFindLongest(HSD_AObj *aobj, f32 *longest);
s32 modelGetAnimFrame(Model *model, f32 *frame, f32 *end);
s32 modelReqAnimAt(Model *model, f32 frame);

#endif
