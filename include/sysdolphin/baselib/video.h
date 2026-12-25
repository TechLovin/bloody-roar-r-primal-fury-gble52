#ifndef SYSDOLPHIN_BASELIB_VIDEO_H
#define SYSDOLPHIN_BASELIB_VIDEO_H

#include "common.h"
#include "dolphin/gx.h"

/* How a frame is copied out and shown. */
typedef struct HSD_VIStatus {
    /* 0x00 */ GXRenderModeObj rmode;
    /* 0x3C */ BOOL black;
    /* 0x40 */ GXBool vf;
    /* 0x44 */ GXGamma gamma;
    /* 0x48 */ GXColor clear_clr;
    /* 0x4C */ u32 clear_z;
    /* 0x50 */ GXBool update_clr;
    /* 0x51 */ GXBool update_alpha;
    /* 0x52 */ GXBool update_z;
} HSD_VIStatus;

typedef struct HSD_VIStatusAll {
    /* 0x00 */ HSD_VIStatus vi;
    /* 0x54 */ GXBool chg_flag; /* vi has changed: configure the hardware again */
} HSD_VIStatusAll;

typedef void (*HSD_VIRetraceCallback)(u32 retrace_count);
typedef void (*HSD_VIDrawDoneCallback)(s32 arg);

/* The state of a frame buffer. HSD_VI_XFB_DRAWING and HSD_VI_XFB_WAITDONE are
   original names, from assert strings. */
#define HSD_VI_XFB_NONE 0
#define HSD_VI_XFB_FREE 2
#define HSD_VI_XFB_DRAWING 3
#define HSD_VI_XFB_WAITDONE 4
#define HSD_VI_XFB_DRAWDONE 5
#define HSD_VI_XFB_NEXT 6
#define HSD_VI_XFB_DISPLAY 7
#define HSD_VI_XFB_COPYEFB 8

#define HSD_VI_EFB_FREE 0
#define HSD_VI_EFB_DRAWDONE 1

typedef struct HSD_VIInfo {
    /* 0x000 */ HSD_VIStatusAll current;
    /* 0x058 */ struct {
        void *buffer;
        s32 status;
        HSD_VIStatusAll vi_all;
    } xfb[3];
    /* 0x178 */ struct {
        s32 status;
        HSD_VIStatusAll vi_all;
    } efb;
    /* 0x1D4 */ s32 nb_xfb;
    /* 0x1D8 */ HSD_VIRetraceCallback pre_cb;
    /* 0x1DC */ HSD_VIRetraceCallback post_cb;
    /* 0x1E0 */ struct {
        s32 waiting;
        s32 arg;
        HSD_VIDrawDoneCallback cb;
    } drawdone;
    /* 0x1EC */ struct {
        s32 frame_period;
        s32 frame_renew;
    } perf;
} HSD_VIInfo;

extern HSD_VIInfo HSD_VIData;

HSD_VIRetraceCallback HSD_VISetUserPreRetraceCallback(HSD_VIRetraceCallback cb);
HSD_VIRetraceCallback HSD_VISetUserPostRetraceCallback(HSD_VIRetraceCallback cb);
void HSD_VIPreRetraceCB(u32 retrace_count);
void HSD_VIPostRetraceCB(u32 retrace_count);
void HSD_VIGXDrawDoneCB(void);
s32 HSD_VIGetDrawDoneWaitingFlag(void);
s32 HSD_VIGetXFBDrawEnable(void);
void HSD_VICopyEFB2XFBPtr(HSD_VIStatus *vi, void *buffer, s32 rpass);
void viCopyEFB(s32 rpass);
void viWaitDrawDone(void);
s32 fn_80150484(void);
void viDrawDoneSingle(void);
void HSD_VISetConfigure(GXRenderModeObj *rmode);
void HSD_VISetBlack(s32 black);
void HSD_VIInit(HSD_VIStatus *vi, void *xfb0, void *xfb1, void *xfb2);

#endif
