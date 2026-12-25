#ifndef AUTO_TEXT_80013C70_H
#define AUTO_TEXT_80013C70_H

#include "common.h"

s32 modelAddAnim(); /* no parameter list: callers pass different arguments */
void modelReqAnim(void *arg0, f32 unused1);
void aobjFindLongest(f32 *arg0, f32 *arg1);
s32 modelGetAnimFrame(void *arg0, f32 *arg1, f32 *arg2);
s32 modelReqAnimAt(void *arg0, f32 arg1);

#endif
