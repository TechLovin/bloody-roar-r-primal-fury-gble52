/* 0x8014F9A8-0x801507F8. File name from an assert. */
#include "common.h"

extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern u8 lbl_801FF228;
extern u8 lbl_801A6BE0[];
extern void VIConfigure(void *);
extern void VISetBlack(s32);
extern void VIFlush(void);
extern void VISetNextFrameBuffer(s32);
extern s32 lbl_801FFF80;
extern s32 lbl_801FFF84;

static inline s32 fa58_find(u8 *e, s32 v) {
    s32 i;
    for (i = 0; i < 3; i++) {
        if (*(s32 *)(e + 0x5C) == v) return i;
        e += 0x60;
    }
    return -1;
}

extern void HSD_Panic(void *, s32, void *);
extern void __assert(void *, int, void *);
typedef struct { u8 pad[0x5C]; s32 state; } Ent5C;
void __assert(void *, int, void *);
extern void HSD_Panic(void *, s32, void *);
u8 HSD_StateSetZMode(s32, s32, s32);
u8 HSD_StateSetColorUpdate(s32);
u8 HSD_StateSetAlphaUpdate(s32);
u8 HSD_StateSetZMode(s32 arg0, s32 arg1, s32 arg2);
u8 HSD_StateSetColorUpdate(s32 arg0);
u8 HSD_StateSetAlphaUpdate(s32 arg0);
extern u8 lbl_801FAEA0[];
extern u8 lbl_801FAEA0[];
extern u8 lbl_801F9AA0[];
extern void HSD_VICopyEFB2XFBPtr(void *, s32, s32);
typedef struct { u8 pad[0x1400]; Ent5C ent[3]; u8 pad2[0x1578 - 0x1400 - 3 * 0x60]; s32 f1578; u8 f157C[0x60]; } G5C;

#include "dolphin/gx/GXStruct.h"

typedef struct _HSD_VIStatus {
    GXRenderModeObj rmode;
    s32 black;
    u8 vf;
    s32 gamma;
    GXColor clear_clr;
    s32 clear_z;
    u8 update_clr;
    u8 update_alpha;
    u8 update_z;
} HSD_VIStatus;

typedef struct _HSD_VIStatusAll {
    HSD_VIStatus vi;
    u8 chg_flag;
} HSD_VIStatusAll;

typedef struct _HSD_VIInfo {
    HSD_VIStatusAll current;
    struct {
        void *buffer;
        s32 status;
        HSD_VIStatusAll vi_all;
    } xfb[3];
    struct {
        s32 status;
        HSD_VIStatusAll vi_all;
    } efb;
    s32 nb_xfb;
    void (*pre_cb)(s32);
    void (*post_cb)(s32);
    struct {
        s32 waiting;
        s32 arg;
        void (*cb)(s32);
    } drawdone;
    struct {
        s32 frame_period;
        s32 frame_renew;
    } perf;
} HSD_VIInfo;

static u8 garbage[0x1400];    /* lbl_801F9AA0 */
static HSD_VIInfo HSD_VIData; /* lbl_801FAEA0 */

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
    VISetNextFrameBuffer((s32)info->xfb[0].buffer);
    if (HSD_VIData.xfb[idx].vi_all.chg_flag) {
        VIConfigure(&info->xfb[0].vi_all.vi.rmode);
        VISetBlack(info->xfb[0].vi_all.vi.black);
    }
}

static inline s32 find5CE(Ent5C *e, s32 st) {
    s32 i;
    for (i = 0; i < 3; i++) {
        if (e[i].state == st) return i;
    }
    return -1;
}

s32 HSD_VISetUserPreRetraceCallback(s32 arg0) {
    s32 old;
    s32 en;
    old = *(s32 *)(lbl_801FAEA0 + 0x1D8);
    en = OSDisableInterrupts();
    *(s32 *)(lbl_801FAEA0 + 0x1D8) = arg0;
    OSRestoreInterrupts(en);
    return old;
}

s32 HSD_VISetUserPostRetraceCallback(s32 arg0) {
    extern u8 lbl_801FAEA0[];
    s32 old;
    s32 en;
    old = *(s32 *)(lbl_801FAEA0 + 0x1DC);
    en = OSDisableInterrupts();
    *(s32 *)(lbl_801FAEA0 + 0x1DC) = arg0;
    OSRestoreInterrupts(en);
    return old;
}

void HSD_VIPreRetraceCB(void *arg0) {
    s32 idx;
    s32 flush = 0;
    s32 renew = 0;

    idx = HSD_VISearchXFBByStatus(&HSD_VIData, 6);
    if (idx != -1) {
        HSD_VISetXFBConfigure(idx);
        flush = 1;
        renew = 1;
    } else if (HSD_VIData.nb_xfb == 1 && HSD_VIData.efb.status == 1) {
        idx = HSD_VISearchXFBByStatus(&HSD_VIData, 7);
        if (idx == -1) {
            idx = HSD_VISearchXFBByStatus(&HSD_VIData, 2);
            if (idx == -1) {
                __assert("video.c", 0xFC, "idx != -1");
            }
            VISetNextFrameBuffer((s32)HSD_VIData.xfb[idx].buffer);
            flush = 1;
        }
        HSD_VIData.xfb[idx].status = 8;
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
        lbl_801FFF84++;
    }
    if (++lbl_801FFF80 >= HSD_VIData.perf.frame_period) {
        HSD_VIData.perf.frame_renew = lbl_801FFF84;
        lbl_801FFF84 = 0;
        lbl_801FFF80 = 0;
    }
    if (HSD_VIData.pre_cb != NULL) {
        HSD_VIData.pre_cb((s32)arg0);
    }
}

void HSD_VIPostRetraceCB(s32 arg0) {
    u8 *p = lbl_801F9AA0;
    G5C *g = (G5C *)p;
    Ent5C *e = g->ent;
    s32 a, b;
    s32 r;
    u8 *q;
    s32 arg = arg0;
    r = find5CE(e, 6);
    if (r != -1) {
        a = find5CE(e, 7);
        if (a != -1) {
            g->ent[a].state = 2;
        }
        g->ent[r].state = 7;
        b = find5CE(e, 5);
        if (b != -1) {
            g->ent[b].state = 6;
        }
    } else {
        a = find5CE(e, 8);
        if (a != -1) {
            q = p + a * 0x60;
            HSD_VICopyEFB2XFBPtr(p + 0x157C, *(s32 *)(q + 0x1458), 0);
            *(s32 *)(q + 0x145C) = 7;
            g->f1578 = 0;
        }
    }
    if (*(void (**)(s32))(p + 0x15DC) != NULL) {
        (*(void (**)(s32))(p + 0x15DC))(arg);
    }
}

void HSD_VIGXDrawDoneCB(void) {
    extern u8 lbl_801F9AA0[];
    *(s32 *)(lbl_801F9AA0 + 0x15E0) = 0;
    if (*(void (**)(s32))(lbl_801F9AA0 + 0x15E8) != NULL) {
        (*(void (**)(s32))(lbl_801F9AA0 + 0x15E8))(*(s32 *)(lbl_801F9AA0 + 0x15E4));
    }
}

extern u8 lbl_801F9AA0[];
extern void VIWaitForRetrace(void);
extern s32 HSD_VIGetXFBDrawEnable(void);
extern void HSD_VICopyEFB2XFBPtr(void *, s32, s32);
extern void GXWaitDrawDone(void);
extern void GXDrawDone(void);
extern s32 HSD_VIGetDrawDoneWaitingFlag(void);

#pragma push
#pragma dont_inline on
s32 HSD_VIGetDrawDoneWaitingFlag(void) {
    return *(s32 *)(lbl_801FAEA0 + 0x1E0);
}
#pragma pop

static inline s32 searchXFBByStatus(Ent5C *xfb, s32 status) {
    return find5CE(xfb, status);
}

s32 HSD_VIGetXFBDrawEnable(void) {
    G5C *g = (G5C *)lbl_801F9AA0;
    Ent5C *e;
    s32 idx = -1;
    s32 en;
    if (*(s32 *)(lbl_801F9AA0 + 0x15D4) >= 2) {
        en = OSDisableInterrupts();
        e = g->ent;
        idx = searchXFBByStatus(e, 3);
        if (idx == -1) {
            idx = searchXFBByStatus(e, 2);
            if (idx != -1) {
                g->ent[idx].state = 3;
            }
        }
        OSRestoreInterrupts(en);
    }
    return idx;
}

extern void GXSetDispCopySrc(s32, s32, u16, u16);
extern void GXSetDispCopyDst(u16, u16);
extern void GXSetCopyClamp(s32);
extern s32 GXSetDispCopyYScale(f32);
extern void GXSetCopyClear(s32 *, s32);
extern void GXSetCopyFilter(u8, void *, u8, void *);
extern void GXSetDispCopyGamma(s32);
extern void GXCopyDisp(s32, s32);
extern char lbl_801A6BEC[];
extern f32 lbl_80201C48;

#pragma push
#pragma dont_inline on
void HSD_VICopyEFB2XFBPtr(void *arg, s32 b, s32 mode) {
    u8 *a = arg;
    s32 sp14;
    u16 t;
    u32 v;
    GXSetCopyFilter(a[0x19], a + 0x1A, a[0x40], a + 0x32);
    GXSetDispCopyGamma(*(s32 *)(a + 0x44));
    HSD_StateSetColorUpdate(a[0x50]);
    HSD_StateSetAlphaUpdate(a[0x51]);
    HSD_StateSetZMode(a[0x52], 3, 1);
    sp14 = *(s32 *)(a + 0x48);
    GXSetCopyClear(&sp14, *(s32 *)(a + 0x4C));
    switch (mode) {
    case 0:
        GXSetCopyClamp(3);
        GXSetDispCopySrc(0, 0, *(u16 *)(a + 4), *(u16 *)(a + 6));
        v = GXSetDispCopyYScale((f32)*(u16 *)(a + 8) / (f32)*(u16 *)(a + 6));
        GXSetDispCopyDst(*(u16 *)(a + 4), v);
        GXCopyDisp(b, 1);
        break;
    case 1:
        GXSetDispCopySrc(0, 0, *(u16 *)(a + 4), *(u16 *)(a + 6) - 4);
        v = GXSetDispCopyYScale(lbl_80201C48);
        GXSetDispCopyDst(*(u16 *)(a + 4), v);
        GXSetCopyClamp(1);
        GXSetDispCopySrc(0, 0, *(u16 *)(a + 4), *(u16 *)(a + 6) - 4);
        GXCopyDisp(b, 1);
        GXPixModeSync();
        return;
    case 2:
        GXSetDispCopySrc(0, 0, *(u16 *)(a + 4), *(u16 *)(a + 6) - 4);
        v = GXSetDispCopyYScale(lbl_80201C48);
        GXSetDispCopyDst(*(u16 *)(a + 4), v);
        GXSetCopyClamp(2);
        t = *(u16 *)(a + 6) - 4;
        GXSetDispCopySrc(0, 4, *(u16 *)(a + 4), t);
        GXCopyDisp(b + (((*(u16 *)(a + 4) + 0xF) & 0xFFF0) * t * 2), 1);
        GXSetDispCopySrc(0, 0, *(u16 *)(a + 4), 4);
        GXSetCopyClamp(3);
        GXCopyDisp((s32)lbl_801F9AA0, 1);
        break;
    default:
        HSD_Panic("video.c", 0x209, "unexpected type of render pass.\n");
        break;
    }
    GXPixModeSync();
}
#pragma pop

#pragma push
#pragma dont_inline on
void fn_80150234(s32 arg0) {
    u8 *p = lbl_801F9AA0;
    s32 id;
    s32 sp[4];
    s32 n = *(s32 *)(p + 0x15D4);
    if (n >= 2) {
        u8 *e;
        id = -1;
        if (n >= 2) {
            goto mid;
            do {
                VIWaitForRetrace();
mid:
                id = HSD_VIGetXFBDrawEnable();
            } while (id == -1);
        }
        e = p + id * 0x60;
        HSD_VICopyEFB2XFBPtr(p + 0x1400, *(s32 *)(e + 0x1458), arg0);
        while (HSD_VIGetDrawDoneWaitingFlag() != 0) {
            GXWaitDrawDone();
        }
        *(s32 *)(p + 0x15E0) = 1;
        *(s32 *)(p + 0x15E4) = id;
        GXDrawDone();
    }
}
#pragma pop

static inline void HSD_VIDrawDoneXFB(s32 idx) {
    s32 intr = OSDisableInterrupts();
    if (HSD_VIData.xfb[idx].status != 3) {
        __assert("video.c", 0x250, "_p->xfb[idx].status == HSD_VI_XFB_DRAWING");
    }
    HSD_VIData.xfb[idx].status = 4;
    HSD_VIData.xfb[idx].vi_all = HSD_VIData.current;
    HSD_VIData.current.chg_flag = 0;
    OSRestoreInterrupts(intr);
}

static inline void HSD_VIWaitDoneXFB(s32 idx) {
    s32 intr = OSDisableInterrupts();
    if (HSD_VIData.xfb[idx].status != 4) {
        __assert("video.c", 0x2D4, "_p->xfb[idx].status == HSD_VI_XFB_WAITDONE");
    }
    HSD_VIData.xfb[idx].status = (HSD_VISearchXFBByStatus(&HSD_VIData, 6) != -1) ? 5 : 6;
    OSRestoreInterrupts(intr);
}

void fn_801502DC(void) {
    typedef struct { s32 w[22]; } S58;
    u8 *p = lbl_801F9AA0;
    u8 *s = lbl_801A6BE0;
    s32 *st;
    Ent5C *x;
    s32 en2;
    s32 r;
    Ent5C *e;
    s32 en;
    s32 pad[2];
    if (*(s32 *)(p + 0x15D4) >= 2) {
        en = OSDisableInterrupts();
        e = (Ent5C *)(p + 0x1400);
        r = find5CE(e, 3);
        if (r == -1) {
            __assert(&lbl_801FF228, 0x2FD, s);
        }
        en2 = OSDisableInterrupts();
        x = (Ent5C *)(p + r * 0x60);
        st = (s32 *)((u8 *)x + 0x145C);
        x = (Ent5C *)((u8 *)x + 0x1400);
        if (*st != 3) {
            __assert(&lbl_801FF228, 0x250, s + 0x30);
        }
        *st = 4;
        *(S58 *)((u8 *)x + 0x60) = *(S58 *)(p + 0x1400);
        p[0x1454] = 0;
        OSRestoreInterrupts(en2);
        en2 = OSDisableInterrupts();
        if (*st != 4) {
            __assert(&lbl_801FF228, 0x2D4, s + 0x5C);
        }
        *st = (find5CE(e, 6) != -1) ? 5 : 6;
        OSRestoreInterrupts(en2);
        OSRestoreInterrupts(en);
    }
}

s32 fn_80150484(void) {
    s32 r;
    s32 en;
    s32 pad[2];
    en = OSDisableInterrupts();
    if (*(s32 *)(lbl_801FAEA0 + 0x178) == 0) {
        r = 1;
    } else {
        r = 0;
    }
    OSRestoreInterrupts(en);
    return r;
}

#pragma push
#pragma dont_inline off
void fn_801504D4(void) {
    typedef struct { s32 w[22]; } S58;
    u8 *p = lbl_801F9AA0;
    s32 en;
    s32 pad[2];
    if (*(s32 *)(p + 0x15D4) > 1) {
        return;
    }
    while (HSD_VIGetDrawDoneWaitingFlag() != 0) {
        GXWaitDrawDone();
    }
    *(s32 *)(p + 0x15E0) = 1;
    *(s32 *)(p + 0x15E4) = -1;
    GXDrawDone();
    en = OSDisableInterrupts();
    *(S58 *)(p + 0x157C) = *(S58 *)(p + 0x1400);
    p[0x1454] = 0;
    *(s32 *)(p + 0x1578) = 1;
    OSRestoreInterrupts(en);
}
#pragma pop

void HSD_VISetConfigure(void *arg0) {
    typedef struct { s32 w[15]; } S3C;
    *(S3C *)lbl_801FAEA0 = *(S3C *)arg0;
    lbl_801FAEA0[0x54] = 1;
}

void HSD_VISetBlack(s32 arg0) {
    *(s32 *)(lbl_801FAEA0 + 0x3C) = arg0;
    lbl_801FAEA0[0x54] = 1;
}

extern void VIInit(void *);
extern void VISetPreRetraceCallback(void *);
extern void VISetPostRetraceCallback(void *);
extern void GXSetDrawDoneCallback(void *);
extern void VIConfigure(void *);
extern void VISetBlack(s32);
extern void VIFlush(void);
extern u32 VIGetTvFormat(void);
extern void HSD_VIPreRetraceCB(void *);
extern void HSD_VIPostRetraceCB(s32);
extern void HSD_VIGXDrawDoneCB(void);
extern void VIInit();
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
            HSD_VIData.xfb[i].status = 2;
            nb_xfb++;
        } else {
            HSD_VIData.xfb[i].status = 0;
        }
    }
    HSD_VIData.nb_xfb = nb_xfb;
    HSD_VIData.efb.status = 0;
    HSD_VIData.efb.vi_all = HSD_VIData.current;
    VISetPreRetraceCallback((void *)HSD_VIPreRetraceCB);
    VISetPostRetraceCallback((void *)HSD_VIPostRetraceCB);
    HSD_VIData.pre_cb = NULL;
    HSD_VIData.post_cb = NULL;
    HSD_VIData.drawdone.waiting = 0;
    HSD_VIData.drawdone.arg = 0;
    GXSetDrawDoneCallback((void *)HSD_VIGXDrawDoneCB);
    HSD_VIData.drawdone.cb = NULL;
    HSD_VIData.perf.frame_period = (VIGetTvFormat() == 0) ? 60 : 50;
    HSD_VIData.perf.frame_renew = 0;
    VIConfigure(&HSD_VIData.current.vi.rmode);
    VISetBlack(HSD_VIData.current.vi.black);
    VIFlush();
    idx = HSD_VIGetXFBIndex(&HSD_VIData, 2);
    HSD_VICopyEFB2XFBPtr(&HSD_VIData.current.vi, (s32)HSD_VIData.xfb[idx].buffer, 0);
}
