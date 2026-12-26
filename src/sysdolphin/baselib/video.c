/* 0x8014F9A8-0x801507F8. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/state.h"
#include "sysdolphin/baselib/video.h"
#include "dolphin/gx.h"
#include "dolphin/os.h"
#include "dolphin/vi.h"

static u8 garbage[0x1400] ATTRIBUTE_ALIGN(32); /* the lines of the antialiased bottom half that are drawn twice */
HSD_VIInfo HSD_VIData;

static s32 viPerfCount;
static s32 viPerfRenew;

static inline s32 HSD_VISearchXFBByStatus(HSD_VIInfo *info, s32 status) {
    s32 i;
    for (i = 0; i < 3; i++) {
        if (info->xfb[i].status == status) return i;
    }
    return -1;
}

static inline s32 HSD_VIGetXFBIndex(HSD_VIInfo *info, s32 status) {
    return HSD_VISearchXFBByStatus(info, status);
}

static inline void HSD_VISetXFBConfigure(s32 idx) {
    HSD_VIInfo *info = (HSD_VIInfo *)((u8 *)&HSD_VIData + idx * sizeof(HSD_VIData.xfb[0]));
    VISetNextFrameBuffer(info->xfb[0].buffer);
    if (HSD_VIData.xfb[idx].vi_all.chg_flag) {
        VIConfigure(&info->xfb[0].vi_all.vi.rmode);
        VISetBlack(info->xfb[0].vi_all.vi.black);
    }
}

HSD_VIRetraceCallback HSD_VISetUserPreRetraceCallback(HSD_VIRetraceCallback cb) {
    HSD_VIRetraceCallback old = HSD_VIData.pre_cb;
    BOOL intr = OSDisableInterrupts();

    HSD_VIData.pre_cb = cb;
    OSRestoreInterrupts(intr);
    return old;
}

HSD_VIRetraceCallback HSD_VISetUserPostRetraceCallback(HSD_VIRetraceCallback cb) {
    HSD_VIRetraceCallback old = HSD_VIData.post_cb;
    BOOL intr = OSDisableInterrupts();

    HSD_VIData.post_cb = cb;
    OSRestoreInterrupts(intr);
    return old;
}

void HSD_VIPreRetraceCB(u32 retrace_count) {
    s32 idx;
    s32 flush = 0;
    s32 renew = 0;

    idx = HSD_VISearchXFBByStatus(&HSD_VIData, HSD_VI_XFB_NEXT);
    if (idx != -1) {
        HSD_VISetXFBConfigure(idx);
        flush = 1;
        renew = 1;
    } else if (HSD_VIData.nb_xfb == 1 && HSD_VIData.efb.status == HSD_VI_EFB_DRAWDONE) {
        idx = HSD_VISearchXFBByStatus(&HSD_VIData, HSD_VI_XFB_DISPLAY);
        if (idx == -1) {
            idx = HSD_VISearchXFBByStatus(&HSD_VIData, HSD_VI_XFB_FREE);
            if (idx == -1) {
                __assert("video.c", 0xFC, "idx != -1");
            }
            VISetNextFrameBuffer(HSD_VIData.xfb[idx].buffer);
            flush = 1;
        }
        HSD_VIData.xfb[idx].status = HSD_VI_XFB_COPYEFB;
        if (HSD_VIData.efb.vi_all.chg_flag) {
            VIConfigure(&HSD_VIData.efb.vi_all.vi.rmode);
            VISetBlack(HSD_VIData.efb.vi_all.vi.black);
            flush = 1;
        }
        renew = 1;
    }
    if (flush) {
        VIFlush();
    }
    if (renew) {
        viPerfRenew++;
    }
    if (++viPerfCount >= HSD_VIData.perf.frame_period) {
        HSD_VIData.perf.frame_renew = viPerfRenew;
        viPerfRenew = 0;
        viPerfCount = 0;
    }
    if (HSD_VIData.pre_cb != NULL) {
        HSD_VIData.pre_cb(retrace_count);
    }
}

void HSD_VIPostRetraceCB(u32 retrace_count) {
    s32 next;
    s32 display;
    s32 done;
    s32 copy;

    next = HSD_VISearchXFBByStatus(&HSD_VIData, HSD_VI_XFB_NEXT);
    if (next != -1) {
        display = HSD_VISearchXFBByStatus(&HSD_VIData, HSD_VI_XFB_DISPLAY);
        if (display != -1) {
            HSD_VIData.xfb[display].status = HSD_VI_XFB_FREE;
        }
        HSD_VIData.xfb[next].status = HSD_VI_XFB_DISPLAY;
        done = HSD_VISearchXFBByStatus(&HSD_VIData, HSD_VI_XFB_DRAWDONE);
        if (done != -1) {
            s32 *status = &HSD_VIData.xfb[done].status;
            *status = HSD_VI_XFB_NEXT;
        }
    } else {
        copy = HSD_VISearchXFBByStatus(&HSD_VIData, HSD_VI_XFB_COPYEFB);
        if (copy != -1) {
            HSD_VICopyEFB2XFBPtr(&HSD_VIData.efb.vi_all.vi, HSD_VIData.xfb[copy].buffer, 0);
            HSD_VIData.xfb[copy].status = HSD_VI_XFB_DISPLAY;
            HSD_VIData.efb.status = HSD_VI_EFB_FREE;
        }
    }
    if (HSD_VIData.post_cb != NULL) {
        HSD_VIData.post_cb(retrace_count);
    }
}

void HSD_VIGXDrawDoneCB(void) {
    HSD_VIData.drawdone.waiting = 0;
    if (HSD_VIData.drawdone.cb != NULL) {
        HSD_VIData.drawdone.cb(HSD_VIData.drawdone.arg);
    }
}

s32 HSD_VIGetDrawDoneWaitingFlag(void) {
    return HSD_VIData.drawdone.waiting;
}

s32 HSD_VIGetXFBDrawEnable(void) {
    s32 idx = -1;
    BOOL intr;

    if (HSD_VIData.nb_xfb >= 2) {
        intr = OSDisableInterrupts();
        idx = HSD_VIGetXFBIndex(&HSD_VIData, HSD_VI_XFB_DRAWING);
        if (idx == -1) {
            idx = HSD_VIGetXFBIndex(&HSD_VIData, HSD_VI_XFB_FREE);
            if (idx != -1) {
                HSD_VIData.xfb[idx].status = HSD_VI_XFB_DRAWING;
            }
        }
        OSRestoreInterrupts(intr);
    }
    return idx;
}

void HSD_VICopyEFB2XFBPtr(HSD_VIStatus *vi, void *buffer, s32 rpass) {
    GXRenderModeObj *rmode = &vi->rmode;
    u32 n_xfb_lines;
    u16 lines;

    GXSetCopyFilter(rmode->aa, rmode->sample_pattern, vi->vf, rmode->vfilter);
    GXSetDispCopyGamma(vi->gamma);
    HSD_StateSetColorUpdate(vi->update_clr);
    HSD_StateSetAlphaUpdate(vi->update_alpha);
    HSD_StateSetZMode(vi->update_z, 3, 1);
    GXSetCopyClear(vi->clear_clr, vi->clear_z);
    switch (rpass) {
    case 0:
        GXSetCopyClamp(3);
        GXSetDispCopySrc(0, 0, rmode->fbWidth, rmode->efbHeight);
        n_xfb_lines = GXSetDispCopyYScale((f32) rmode->xfbHeight / (f32) rmode->efbHeight);
        GXSetDispCopyDst(rmode->fbWidth, n_xfb_lines);
        GXCopyDisp(buffer, 1);
        break;
    case 1:
        GXSetDispCopySrc(0, 0, rmode->fbWidth, rmode->efbHeight - 4);
        n_xfb_lines = GXSetDispCopyYScale(1.0f);
        GXSetDispCopyDst(rmode->fbWidth, n_xfb_lines);
        GXSetCopyClamp(1);
        GXSetDispCopySrc(0, 0, rmode->fbWidth, rmode->efbHeight - 4);
        GXCopyDisp(buffer, 1);
        GXPixModeSync();
        return;
    case 2:
        GXSetDispCopySrc(0, 0, rmode->fbWidth, rmode->efbHeight - 4);
        n_xfb_lines = GXSetDispCopyYScale(1.0f);
        GXSetDispCopyDst(rmode->fbWidth, n_xfb_lines);
        GXSetCopyClamp(2);
        lines = rmode->efbHeight - 4;
        GXSetDispCopySrc(0, 4, rmode->fbWidth, lines);
        GXCopyDisp((u8 *) buffer + VIPadFrameBufferWidth(rmode->fbWidth) * lines * 2, 1);
        GXSetDispCopySrc(0, 0, rmode->fbWidth, 4);
        GXSetCopyClamp(3);
        GXCopyDisp(garbage, 1);
        break;
    default:
        HSD_Panic("video.c", 0x209, "unexpected type of render pass.\n");
        break;
    }
    GXPixModeSync();
}

/* GUESS: this getter, HSD_VIGetXFBPtr, HSD_VIDrawDone and HSD_VIWaitXFBDrawEnable. The last two are blocks that
 * stand twice or have their own nb_xfb test; written out, or without the getters, the frames of viCopyEFB and
 * viDrawDoneSingle are 8 to 16 bytes smaller. viWaitDrawDone reads nb_xfb directly: with the getter its frame is larger */
static inline s32 HSD_VIGetNbXFB(void) {
    return HSD_VIData.nb_xfb;
}

static inline void *HSD_VIGetXFBPtr(s32 idx) {
    return HSD_VIData.xfb[idx].buffer;
}

static inline void HSD_VIDrawDone(s32 arg) {
    while (HSD_VIGetDrawDoneWaitingFlag() != 0) {
        GXWaitDrawDone();
    }
    HSD_VIData.drawdone.waiting = 1;
    HSD_VIData.drawdone.arg = arg;
    GXDrawDone();
}

static inline s32 HSD_VIWaitXFBDrawEnable(void) {
    s32 idx = -1;

    if (HSD_VIGetNbXFB() >= 2) {
        while ((idx = HSD_VIGetXFBDrawEnable()) == -1) {
            VIWaitForRetrace();
        }
    }
    return idx;
}

void viCopyEFB(s32 rpass) {
    s32 idx;

    if (HSD_VIGetNbXFB() >= 2) {
        idx = HSD_VIWaitXFBDrawEnable();
        HSD_VICopyEFB2XFBPtr(&HSD_VIData.current.vi, HSD_VIGetXFBPtr(idx), rpass);
        HSD_VIDrawDone(idx);
    }
}

static inline void HSD_VIDrawDoneXFB(s32 idx) {
    s32 intr = OSDisableInterrupts();
    HSD_VIInfo *info = (HSD_VIInfo *)((u8 *)&HSD_VIData + idx * sizeof(HSD_VIData.xfb[0]));
    s32 *status = &info->xfb[0].status;
    if (*status != HSD_VI_XFB_DRAWING) {
        __assert("video.c", 0x250, "_p->xfb[idx].status == HSD_VI_XFB_DRAWING");
    }
    *status = HSD_VI_XFB_WAITDONE;
    info->xfb[0].vi_all = HSD_VIData.current;
    HSD_VIData.current.chg_flag = 0;
    OSRestoreInterrupts(intr);
}

static inline void HSD_VIWaitDoneXFB(s32 idx) {
    s32 intr = OSDisableInterrupts();
    HSD_VIInfo *info = (HSD_VIInfo *)((u8 *)&HSD_VIData + idx * sizeof(HSD_VIData.xfb[0]));
    s32 *status = &info->xfb[0].status;
    if (*status != HSD_VI_XFB_WAITDONE) {
        __assert("video.c", 0x2D4, "_p->xfb[idx].status == HSD_VI_XFB_WAITDONE");
    }
    *status = (HSD_VISearchXFBByStatus(&HSD_VIData, HSD_VI_XFB_NEXT) != -1) ? HSD_VI_XFB_DRAWDONE : HSD_VI_XFB_NEXT;
    OSRestoreInterrupts(intr);
}

void viWaitDrawDone(void) {
    s32 idx;
    s32 intr;

    if (HSD_VIData.nb_xfb >= 2) {
        intr = OSDisableInterrupts();
        idx = HSD_VISearchXFBByStatus(&HSD_VIData, HSD_VI_XFB_DRAWING);
        if (idx == -1) {
            __assert("video.c", 0x2FD, "idx != -1");
        }
        HSD_VIDrawDoneXFB(idx);
        HSD_VIWaitDoneXFB(idx);
        OSRestoreInterrupts(intr);
    }
}

s32 fn_80150484(void) {
    HSD_VIInfo *vi = &HSD_VIData;
    s32 r;
    BOOL intr;

    intr = OSDisableInterrupts();
    if (vi->efb.status == HSD_VI_EFB_FREE) {
        r = 1;
    } else {
        r = 0;
    }
    OSRestoreInterrupts(intr);
    return r;
}

void viDrawDoneSingle(void) {
    BOOL intr;

    if (HSD_VIGetNbXFB() > 1) {
        return;
    }
    HSD_VIDrawDone(-1);
    intr = OSDisableInterrupts();
    HSD_VIData.efb.vi_all = HSD_VIData.current;
    HSD_VIData.current.chg_flag = 0;
    HSD_VIData.efb.status = HSD_VI_EFB_DRAWDONE;
    OSRestoreInterrupts(intr);
}

void HSD_VISetConfigure(GXRenderModeObj *rmode) {
    HSD_VIData.current.vi.rmode = *rmode;
    HSD_VIData.current.chg_flag = 1;
}

void HSD_VISetBlack(s32 black) {
    HSD_VIData.current.vi.black = black;
    HSD_VIData.current.chg_flag = 1;
}

void HSD_VIInit(HSD_VIStatus *vi, void *xfb0, void *xfb1, void *xfb2) {
    s32 idx;
    s32 i;
    s32 nb_xfb;

    VIInit();
    HSD_VIData.current.vi = *vi;
    HSD_VIData.current.chg_flag = 0;
    HSD_VIData.xfb[0].buffer = xfb0;
    HSD_VIData.xfb[1].buffer = xfb1;
    HSD_VIData.xfb[2].buffer = xfb2;
    for (i = 0, nb_xfb = 0; i < 3; i++) {
        HSD_VIData.xfb[i].vi_all = HSD_VIData.current;
        if (HSD_VIData.xfb[i].buffer != NULL) {
            HSD_VIData.xfb[i].status = HSD_VI_XFB_FREE;
            nb_xfb++;
        } else {
            HSD_VIData.xfb[i].status = HSD_VI_XFB_NONE;
        }
    }
    HSD_VIData.nb_xfb = nb_xfb;
    HSD_VIData.efb.status = HSD_VI_EFB_FREE;
    HSD_VIData.efb.vi_all = HSD_VIData.current;
    VISetPreRetraceCallback(HSD_VIPreRetraceCB);
    VISetPostRetraceCallback(HSD_VIPostRetraceCB);
    HSD_VIData.pre_cb = NULL;
    HSD_VIData.post_cb = NULL;
    HSD_VIData.drawdone.waiting = 0;
    HSD_VIData.drawdone.arg = 0;
    GXSetDrawDoneCallback(HSD_VIGXDrawDoneCB);
    HSD_VIData.drawdone.cb = NULL;
    HSD_VIData.perf.frame_period = (VIGetTvFormat() == 0) ? 60 : 50;
    HSD_VIData.perf.frame_renew = 0;
    VIConfigure(&HSD_VIData.current.vi.rmode);
    VISetBlack(HSD_VIData.current.vi.black);
    VIFlush();
    idx = HSD_VIGetXFBIndex(&HSD_VIData, HSD_VI_XFB_FREE);
    HSD_VICopyEFB2XFBPtr(&HSD_VIData.current.vi, HSD_VIData.xfb[idx].buffer, 0);
}
