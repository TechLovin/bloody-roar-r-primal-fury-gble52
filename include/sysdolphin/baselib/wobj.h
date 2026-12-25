#ifndef SYSDOLPHIN_BASELIB_WOBJ_H
#define SYSDOLPHIN_BASELIB_WOBJ_H

#include "common.h"
#include "sysdolphin/baselib/jobj.h"

typedef struct HdTgt { char pad[0x18]; struct Nd *node; } HdTgt;
typedef struct Hd { char pad0[8]; u32 flags; f32 val; char pad1[8]; HdTgt *tgt; } Hd;
typedef struct { char pad[4]; char a[0xC]; s32 robjdesc; } Src80156308;
typedef struct { char pad[0x1C]; u32 robj; } Dst80156308;
typedef struct V3_6480 { s32 a, b, c; } V3_6480;
typedef V3_6480 V3_6744;

void HSD_WObjReqAnim(void *arg0, f32 farg0);
void HSD_WObjAddAnim(u32 *arg0, s32 *arg1);
void HSD_WObjInterpretAnim(void *arg0);
void HSD_WObjInit(Dst80156308 *arg0, Src80156308 *arg1);
void **HSD_WObjLoadDesc(void **arg0);
void HSD_WObjSetPosition(void *arg0, s32 arg1_);
void HSD_WObjSetPositionX(Hd *h, f32 farg0);
void HSD_WObjSetPositionY(Hd *h, f32 farg0);
void HSD_WObjSetPositionZ(Hd *h, f32 farg0);
void HSD_WObjGetPosition(Hd *h, V3_6744 *out);
f32 HSD_WObjGetPositionX(Hd *h);
f32 HSD_WObjGetPositionY(Hd *h);
f32 HSD_WObjGetPositionZ(Hd *h);
void wobjAddPositionX(Hd *h, f32 farg0);
void wobjAddPositionY(Hd *h, f32 farg0);
void wobjAddPositionZ(Hd *h, f32 farg0);
s32 HSD_WObjAlloc(void);
void WObjRelease(void *self);
void WObjAmnesia(u32 self);

#endif
