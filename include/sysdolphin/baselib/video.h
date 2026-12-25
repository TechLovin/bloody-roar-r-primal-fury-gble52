#ifndef SYSDOLPHIN_BASELIB_VIDEO_H
#define SYSDOLPHIN_BASELIB_VIDEO_H

#include "common.h"

s32 HSD_VISetUserPreRetraceCallback(s32 arg0);
s32 HSD_VISetUserPostRetraceCallback(s32 arg0);
void HSD_VIPreRetraceCB(void *arg0);
void HSD_VIPostRetraceCB(s32 arg0);
void HSD_VIGXDrawDoneCB(void);
s32 HSD_VIGetDrawDoneWaitingFlag(void);
s32 HSD_VIGetXFBDrawEnable(void);
void HSD_VICopyEFB2XFBPtr(void *arg, s32 b, s32 mode);
void viCopyEFB(s32 arg0);
void viWaitDrawDone(void);
s32 fn_80150484(void);
void viDrawDoneSingle(void);
void HSD_VISetConfigure(void *arg0);
void HSD_VISetBlack(s32 arg0);

#endif
