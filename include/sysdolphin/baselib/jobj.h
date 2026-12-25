#ifndef SYSDOLPHIN_BASELIB_JOBJ_H
#define SYSDOLPHIN_BASELIB_JOBJ_H

#include "common.h"

typedef struct Obj8014BCDC Obj8014BCDC;
struct Obj8014BCDC {
    void (**vt)(Obj8014BCDC *);
    u16 rc;
    u16 rc2;
    Obj8014BCDC *next;
    Obj8014BCDC *parent;
};
typedef struct N14C1B8 { u8 pad0[8]; struct N14C1B8 *next; u32 padC; struct N14C1B8 *child; u32 flags; } N14C1B8;
typedef struct V80149F90 { f32 x, y, z; } V80149F90;
typedef struct B80149F90 { u8 pad0[0x14]; u32 flags; u8 pad18[0x2C]; u8 m44[0x30]; V80149F90 *m74; } B80149F90;
typedef struct O80149F90 { u8 pad0[0xC]; B80149F90 *parent; u8 pad10[4]; u32 flags; u8 pad18[4]; u8 m1C[0x10]; V80149F90 m2C; u8 m38[0xC]; u8 m44[0x30]; V80149F90 *m74; u8 pad78[4]; struct { u8 pad[0x18]; B80149F90 *f18; } *m7C; } O80149F90;
typedef struct LNode4D4 { struct LNode4D4 *next; u8 pad4[0xF]; u8 f13; } LNode4D4;
typedef struct Hd4D4 { u8 pad0[0x14]; LNode4D4 *fobj; } Hd4D4;
typedef struct Obj4D4 { u8 pad0[8]; struct Obj4D4 *next; struct Obj4D4 *parent; struct Obj4D4 *child; u32 flags; s32 dobj; u8 pad1c[0x7C - 0x1C]; Hd4D4 *aobj; s32 robj; } Obj4D4;
typedef struct Src4D4 { struct Src4D4 *child; struct Src4D4 *next; s32 aobjdesc; s32 robj_anim; u32 flags; } Src4D4;
typedef struct Arg4D4 { struct Arg4D4 *child; struct Arg4D4 *next; s32 matanim; } Arg4D4;
typedef struct Obj8014A404 {
    s32 unk0[1];
    s32 unk4;
    struct Obj8014A404 *next;
    s32 unkC;
    struct Obj8014A404 *child;
    u32 flags;
} Obj8014A404;
typedef struct Nd { u8 pad0[8]; struct Nd *next; struct Nd *parent; struct Nd *child; u32 flags; s32 val; } Nd;

void HSD_JObjCheckDepend(void *arg0);
void jobjCheckDependAll(char *arg0);
void HSD_JObjWalkTree(Nd *o, void (*cb)(Nd *, s32, s32), s32 arg);
void HSD_JObjMakeMatrix(O80149F90 *self);
void HSD_JObjReqAnimAll(Obj8014A404 *p, f32 farg0);
void HSD_JObjAddAnimAll(Obj4D4 *jobj, Src4D4 *an_joint, Arg4D4 *mat_joint, Arg4D4 *sh_joint);
void HSD_JObjAnimAll(void *arg0);
void HSD_JObjDispAll(N14C1B8 *arg0, void *arg1, s32 arg2, s32 arg3);
void **HSD_JObjLoadJoint(); /* no parameter list: callers pass different arguments */
void HSD_JObjUnref(void *arg0);
void HSD_JObjUnrefThis(void *arg0);
void HSD_JObjRemoveAll(Obj8014BCDC *p);
s32 HSD_JObjGetDObj(); /* no parameter list: callers pass different arguments */
s32 HSD_JObjGetFlags(void *arg0);
void HSD_JObjSetFlags(Nd *o, u32 bits);
void HSD_JObjSetFlagsAll(N14C1B8 *arg0, u32 arg1);
void HSD_JObjClearFlags(Nd *o, u32 bits);
void HSD_JObjClearFlagsAll(N14C1B8 *arg0, u32 arg1);
s32 HSD_JObjAlloc(void);
void HSD_JObjSetCurrent(void *arg0);
s32 HSD_JObjGetCurrent(void);
void resolveIKJoint2(void *arg0);
void HSD_JObjSetupMatrixSub(void *arg0);
void HSD_JObjSetMtxDirtySub(void *arg0);
void HSD_JObjSetDPtclCallback(s32 arg0);
void jobjSetSoundCallback(s32 arg0);
void jobjSetPtclTargetCallback(s32 arg0);
s32 JObjInit(void *arg0);
void JObjReleaseChild(void *arg0);
void JObjRelease(void *self);
void JObjAmnesia(void *self);

#endif
