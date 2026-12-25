/* 0x80090D44-0x80096184. Original file name, from an assert; boundaries from constant pools. */
#include "common.h"

extern u8 lbl_80200009;
extern f32 PSVECMag(void *);
typedef struct { f32 x, y, z; } V3_92294;

static inline void vecScale_80092294(f32 *v, f32 s) {
    v[0] *= s;
    v[1] *= s;
    v[2] *= s;
}

extern f32 PSVECMag(void *);
extern char HSD_GObj_JObjCallback[];
extern void PSMTXConcat(void *, void *, void *);
extern f32 PSVECMag(void *);
typedef struct F915A { s32 f0; u16 f4; u16 f6; s32 f8; } F915A;
typedef struct F915B { s32 f0; s32 f4; s32 f8; u16 fC; } F915B;
typedef struct F915Obj { char pad[0x58]; F915A *a; F915B *b; } F915Obj;
typedef struct TevColor915 { u8 r, g, b, a; } TevColor915;
static f32 put_vtx[4][2] = { { -5.0f, 10.0f }, { 5.0f, 10.0f }, { 5.0f, 0.0f }, { -5.0f, 0.0f } };
static f32 put_tex[4][2] = { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f }, { 0.0f, 1.0f } };
static u8 put_dlist[0x30] = { 0x80, 0x00, 0x04, 0x00, 0x00, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03 };
extern char lbl_80188DE0[];
extern TevColor915 lbl_801FEAF0;
extern char lbl_801FEAF4;
typedef struct Fn14010Elem {
    s32 unk0; void *unk4; s32 unk8; f32 unkC; f32 unk10; char pad14[8];
    s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C;
    void *unk30; s32 *unk34; s32 unk38; void *unk3C;
} Fn14010Elem;
typedef struct Fn14010Src { char pad0[0x24]; s16 *unk24; char pad28[0xC]; s32 unk34; s32 unk38; } Fn14010Src;
extern void PSMTXConcat(void *, void *, void *);
typedef struct Obj94B6C {
    u8 pad0[5];
    u8 f5;
    u8 pad6[0x10 - 6];
    void *f10;
    u8 pad14[0x21 - 0x14];
    u8 f21;
    u8 pad22[0x2C - 0x22];
    void *f2C;
    u8 pad30[0x3D - 0x30];
    u8 f3D;
    u8 pad3E[0x48 - 0x3E];
    void *f48;
    u8 pad4C[0x59 - 0x4C];
    u8 f59;
    u8 pad5A[0x64 - 0x5A];
    void *f64;
    u8 pad68[0xA8 - 0x68];
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    s32 fB8;
    s16 fBC;
    s16 fBE;
    s16 fC0;
    s16 fC2;
    s16 fC4;
    s16 fC6;
    s16 fC8;
    s16 fCA;
    s16 fCC;
    s16 fCE;
    s16 fD0;
    s16 fD2;
    u8 padD4[0xEA - 0xD4];
    s16 fEA;
    s16 fEC;
    s16 fEE;
    s16 fF0;
} Obj94B6C;
extern f32 PSVECMag(void *);
typedef union { u8 u8; u16 u16; u32 u32; f32 f32; } GXWGPipeF;
extern volatile GXWGPipeF GXWGFifoF : 0xCC008000;

#define PV_80091CEC(x, y, z, r, g, b, a) \
    GXWGFifoF.f32 = x; GXWGFifoF.f32 = y; GXWGFifoF.f32 = z; \
    GXWGFifoF.u8 = r; GXWGFifoF.u8 = g; GXWGFifoF.u8 = b; GXWGFifoF.u8 = a;
void GXBegin(u32, u32, u16);

static inline void GXPosition3f32_(f32 x, f32 y, f32 z) {
    GXWGFifoF.f32 = x;
    GXWGFifoF.f32 = y;
    GXWGFifoF.f32 = z;
}

static inline void GXColor4u8_(u8 r, u8 g, u8 b, u8 a) {
    GXWGFifoF.u8 = r;
    GXWGFifoF.u8 = g;
    GXWGFifoF.u8 = b;
    GXWGFifoF.u8 = a;
}

typedef struct Unk90D60 { char pad[0xC]; u32 flags; void (*cb)(void); } Unk90D60;
typedef struct Unk90E5C { char pad0[4]; struct Unk90E5C *next; char pad8[4]; u32 flags; void (*cb)(void); char data[4]; } Unk90E5C;
typedef struct Unk911F8 { struct Unk911F8 *prev; struct Unk911F8 *next; s32 a; u32 flags; s32 (*cb)(void); } Unk911F8;
s32 taskSendAll(s32 n);
s32 fn_80095BF8(s32 arg0);
s32 fn_80095E40(u32 arg0);
int OSDisableInterrupts();
int OSRestoreInterrupts();
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
extern u8 lbl_8020000A;
extern void fn_800135B4(void *, u32);
extern s32 fn_8001345C(void *, s32, s32);
extern s32 HSD_LObjLoadDesc(void *);
extern s32 GObj_Create(s32, s32, s32);
extern void fn_801631CC(s32, s32, s32);
extern void GObj_SetupGXLink(s32, void *, s32, s32);
extern s32 txgLoad(s32, s32);
extern u32 lbl_801A8C34[];
extern void *assetLoad(s32, s32);
extern void strcpy(void *, u32 *);
extern void HSD_JObjWalkTree(void *, void *, int);
extern char lbl_801A8760[];
extern int heapAlloc();
typedef struct ObjA3 {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    u8 f4;
    u8 pad5;
    u8 f6;
    u8 f7;
    void (*f8)(void *, s32);
    u8 padC[4];
    void *f10;
} ObjA3;
extern s32 dbgPrintf(const char *, ...);
typedef struct SysWork {
    u8 pad0[0x3C];
    u32 padCount;
    u8 pad40[0xC];
    s32 result;
    s32 unk50;
    s32 unk54;
} SysWork;
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA1F8[];
extern void PSMTXIdentity(void *);
extern void __assert(void *, int, void *);
extern void HSD_JObjSetupMatrixSub(void *);
extern void HSD_JObjSetMtxDirtySub(void *);
typedef struct EVt { u8 pad[0x40]; void *f40; } EVt;
typedef struct Quat_93714 { f32 x, y, z, w; } Quat_93714;
typedef struct EObj { EVt *vt; u8 pad4[0x10]; u32 f14; void *f18; Quat_93714 rotate; V3_92294 scale; V3_92294 translate; f32 mtx[3][4]; u8 pad74[0xC]; void *robj; void *f84; } EObj;
typedef struct ESlot { u32 flags; u8 pad4[0xA4]; EObj *obj; void *link; } ESlot;
typedef struct EOwner { u32 flags; u8 pad4[0x2C]; void *f30; s32 count; ESlot *slots; } EOwner;
extern char lbl_801FEAF8, lbl_801FEB00;

static inline s32 eobj_check4(EObj *o) {
    s32 r;
    if (o == NULL) {
        __assert(&lbl_801FEAF8, 0x232, &lbl_801FEB00);
    }
    r = 0;
    if (!(o->f14 & 0x800000) && (o->f14 & 0x40)) {
        r = 1;
    }
    return r;
}

static inline void eobj_setTranslate(EObj *o, V3_92294 *translate) {
    if (o == NULL) {
        __assert(&lbl_801FEAF8, 0x392, &lbl_801FEB00);
    }
    o->translate = *translate;
    if (!(o->f14 & 0x2000000)) {
        if (o != NULL) {
            if (!eobj_check4(o)) {
                HSD_JObjSetMtxDirtySub(o);
            }
        }
    }
}

typedef struct F92E04Sub { u32 flags; u8 pad4[0x3C]; } F92E04Sub;
typedef struct F92E04B { u8 pad0[0x1C]; f32 f1C; u8 pad20[8]; f32 f28; u8 pad2C[4]; void *f30; F92E04Sub *f34; } F92E04B;
typedef struct F92E04A { u8 pad0[0x14]; u32 f14; u8 pad18[8]; f32 f20; u8 pad24[0x18]; f32 f3C; } F92E04A;
typedef struct F92E04 { u8 pad0[0x28]; F92E04A *a; F92E04B *b; } F92E04;
typedef struct Obj14 {
    u32 flags;
    u8 pad4[8];
    f32 unkC;
    u8 pad10[8];
    f32 unk18;
    u8 pad1C[0x18];
    s32 *unk34;
    s32 unk38;
    u8 pad3C[4];
} Obj14;
s32 fn_80006854(f32 x, f32 y);
extern s16 lbl_801AA188[];
void frameLoopBegin(void);
void frameLoopEnd(void);
u8 frameWait(void);
void frameRender(void);
void framePresent(void);
void frameDraw(void);
void frameInit(void);
void frameExit(void);
void heapFree();
int heapAlloc();
void taskRunAll(void);
void taskRunLists(s32 a, s32 b);
s32 taskSendAll(s32 arg0);
s32 dbgPrintf(const char *fmt, ...);
void padUpdate(void);
void fn_8000A300(void *arg0, s32 arg1, s8 arg2);
void fn_8000A33C(ObjA3 *o);
s32 menuAdjustValue(s16 *arg0, s16 arg1, s16 arg2, s32 arg3);
void fn_8000AC94(s32 arg0);
void fn_8000AD30(void);
s32 fn_8000AD80(void *arg);
extern void DVDClose(void *, s32);
extern void heapFree(void *, s32);
s32 fileUpdate(void);
s32 assetFreeByFlags(u32 arg0, u32 arg1);
u32 *assetGetNth(u32 arg0, u32 arg1, s32 arg2);
s32 assetGetCount(u32 arg0, u32 arg1);
void *assetLoad(s32 arg0, s32 flags);
void assetReport(s32 arg0);
s32 fn_80010144(void);
u32 fn_80010160(s32 arg0);

struct EOwner;
void fn_800114F0(struct EOwner *, s32);
void *fn_80010210(void *arg0, s32 arg1, s32 arg2);
void fn_800114F0(EOwner *, s32);
void fn_800105A8(void);
void *fn_80010210(void *, s32, s32);
void fn_800114F0(EOwner *p, s32 mode);
void fn_80011750(EOwner *p);
void fn_80011F5C(s32 arg0, s32 arg1);
extern void fn_80012874(void *, f32 *);
void fn_800125D4(u8 *arg0, f32 *arg1);
s32 fn_800127A4(void *arg0);
void fn_80012874(void *arg0, f32 *arg1);
extern M2C_UNK GObj_InitUserData(void *, s32, void *, void *);
void fn_800132CC(u8 *arg0);
s32 fn_8001345C(void *arg0, s32 arg1, s32 arg2);
s32 fn_8001356C(void);
void fn_800135B4(void *arg0, u32 arg1);
s32 fn_80013C70(void *a0, s32 arg1);
void PSMTXIdentity(void *);

Fn14010Elem *fn_80014010(Fn14010Src *arg0, s32 arg1, s32 arg2);
void fn_80014324(Obj14 *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 fn_80014478(Obj14 *arg0, s32 arg1, f32 farg0);
s32 fn_80014F68(void *arg);
s32 fn_80015AD8(u8 *o);
void fn_8001695C(void *arg0);
s32 txgLoad(s32 arg0, s32 arg1);
s32 fn_8001A544(u32 fmt, s32 w, s32 h);
void fn_8001A5DC(s32 *a, s16 b, s16 c, s16 d, s32 e);
void fn_8001A908(u32 **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA188[];
void fn_8002306C(u8 *arg0);
void fn_80023140(u8 *arg0);
void fn_8002354C(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void fn_8002FBC8(void);
extern void *fn_8003CE54(s32, s32, s32, s32, s32, s32, s32);
extern void fn_8002FBC8();
extern u8 lbl_801A8C74[];
extern s32 taskSendAll(s32);
void fn_8002FBC8(void);
extern void fn_800B1A68(s16, u16);
extern void fn_800B1B6C(u32, f32, f32, f32);
void assetMakePath(char *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, char *arg5);
extern f32 PSVECMag(void *);
void *fn_8003CE54(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void PSVECSubtract(s32, void *, void *);
void PSVECNormalize(void *, void *);
f32 PSVECMag(void *);
void PSVECScale(void *, void *, f32);
extern f32 HSD_CObjGetFov();
extern void *HSD_CObjGetInvViewingMtxPtr();
s32 HSD_CObjAlloc();
void HSD_CObjSetFlags(s32, s32);
void HSD_CObjSetProjectionType(s32, s32);
void HSD_CObjGetViewportf(s32, void *);
void HSD_CObjGetScissor(s32, void *);
void HSD_CObjSetViewportfx4(s32, f32, f32, f32, f32);
void HSD_CObjSetScissorx4(s32, s32, s32, s32, s32);
void HSD_CObjSetEyePosition(s32, f32 *);
void HSD_CObjSetInterest(s32, f32 *);
void HSD_CObjSetRoll(s32, f32);
void HSD_CObjSetNear(s32, f32);
void HSD_CObjSetFar(s32, f32);
void HSD_CObjSetOrtho(s32, f32, f32, f32, f32);
void HSD_CObjSetPerspective(s32, f32, f32);
extern void *HSD_CObjGetInvViewingMtxPtr(s32);
extern s32 menuAdjustValue(s16 *, s16, s16, s32);
extern void *assetLoad(s32, s32);
extern u8 lbl_80200009;
extern u8 lbl_8020000A;
extern u8 lbl_8020000B;
void fn_800132CC(u8 *);
extern void fn_800135B4(void *, u32);
extern void strcpy(void *, u32 *);
extern s32 txgLoad(s32, s32);
void HSD_CObjGetEyePosition(s32, f32 *);
void HSD_CObjGetInterest(s32, f32 *);
f32 fn_801446C4(s32);
f32 HSD_CObjGetFov(s32);
void HSD_CObjSetFov(s32, f32);
extern void DTKSetVolume(u8, u8);
extern void DTKSetVolume(u8, u8);
extern void DTKFlushTracks(s32);
extern void DTKSetRepeatMode(s32);
extern s32 DTKSetState(s32);
extern s32 DTKGetState(void);
extern s32 DTKQueueTrack(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
extern void DTKFlushTracks(s32);
extern s32 DTKSetState(s32);
extern s32 DTKGetState(void);
extern s32 DTKGetCurrentTrack(void);
extern void DVDStopStreamAtEndAsync(void *, int);
extern void DVDGetStreamPlayAddrAsync(void *, void *);
extern void AIResetStreamSampleCount(void);
extern void AISetStreamTrigger(s32);
extern void AISetStreamPlayState(int);
extern void AISetStreamVolLeft(u8);
extern void AISetStreamVolRight(u8);
extern void __DTKCallbackForPlaylist(s32);

#pragma push
#pragma scheduling off
void __DTKCallbackForStreamStatus(u8 arg0) {
    extern s32 lbl_801FF664;
    extern s32 lbl_801FF674;
    if (arg0 == 0) {
        lbl_801FF674 = 1;
        lbl_801FF664 = 0;
    }
}
#pragma pop

s32 __DTKCallbackForRun(void) {
    extern char lbl_801AD2F0[];
    extern s32 lbl_801FF650;
    extern s32 lbl_801FF65C;
    extern u8 lbl_801FF66C;
    extern u8 lbl_801FF66D;
    extern s32 lbl_801FF668;
    Unk90D60 *p;
    s32 r;
    AISetStreamVolLeft(lbl_801FF66C);
    AISetStreamVolRight(lbl_801FF66D);
    AIResetStreamSampleCount();
    AISetStreamTrigger(lbl_801FF668);
    AISetStreamPlayState(1);
    DVDStopStreamAtEndAsync(lbl_801AD2F0, 0);
    p = (Unk90D60 *)lbl_801FF650;
    lbl_801FF65C = 1;
    r = (s32)p;
    if (p != 0 && p->cb != 0) {
        r = p->flags & 1;
        if (r != 0) {
            r = ((s32 (*)(void))p->cb)();
        }
    }
    return r;
}

s32 __DTKCallbackForPreparePaused(void) {
    extern char lbl_801AD320[];
    extern s32 lbl_801FF650;
    extern s32 lbl_801FF65C;
    Unk90D60 *p;
    s32 r;
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    AISetStreamPlayState(0);
    DVDStopStreamAtEndAsync(lbl_801AD320, 0);
    p = (Unk90D60 *)lbl_801FF650;
    lbl_801FF65C = 2;
    r = (s32)p;
    if (p != 0 && p->cb != 0) {
        r = p->flags & 0x20;
        if (r != 0) {
            r = ((s32 (*)(void))p->cb)();
        }
    }
    return r;
}

void __DTKCallbackForPlaylist(s32 arg0) {
    extern Unk90E5C *lbl_801FF650;
    extern Unk90E5C *lbl_801FF654;
    extern volatile s32 lbl_801FF65C;
    extern volatile s32 lbl_801FF660;
    extern volatile s32 lbl_801FF664;
    extern volatile u32 lbl_801FF674;
    extern char lbl_801AD350[];
    extern s32 __DTKCallbackForRun(void);
    extern void DVDPrepareStreamAsync(void *, s32, s32, void *);
    extern s32 DVDGetStreamErrorStatusAsync(void *, void *);
    Unk90E5C *p;
    lbl_801FF664 = arg0;
    if (lbl_801FF674 != 0) {
        p = lbl_801FF650;
        lbl_801FF674 = 0;
        if (p != 0 && p->cb != 0 && (p->flags & 0x10)) {
            /* the callback is told which event it was registered for */
            ((void (*)(u32))p->cb)(p->flags & 0x10);
        }
        lbl_801FF65C = 3;
        switch (lbl_801FF660) {
        case 0:
            p = lbl_801FF650;
            if (p != 0) {
                if (p->next != 0) {
                    lbl_801FF650 = p->next;
                    AISetStreamVolLeft(0);
                    AISetStreamVolRight(0);
                    AISetStreamPlayState(0);
                    DVDPrepareStreamAsync((u8 *)lbl_801FF650 + 0x14, 0, 0, __DTKCallbackForRun);
                } else {
                    lbl_801FF650 = lbl_801FF654;
                    AISetStreamVolLeft(0);
                    AISetStreamVolRight(0);
                    AISetStreamPlayState(0);
                    lbl_801FF65C = 0;
                }
            }
            break;
        case 1:
            p = lbl_801FF650;
            if (p != 0) {
                if (p->next != 0) {
                    lbl_801FF650 = p->next;
                    AISetStreamVolLeft(0);
                    AISetStreamVolRight(0);
                    AISetStreamPlayState(0);
                    DVDPrepareStreamAsync((u8 *)lbl_801FF650 + 0x14, 0, 0, __DTKCallbackForRun);
                } else {
                    lbl_801FF650 = lbl_801FF654;
                    AISetStreamVolLeft(0);
                    AISetStreamVolRight(0);
                    AISetStreamPlayState(0);
                    DVDPrepareStreamAsync((u8 *)lbl_801FF650 + 0x14, 0, 0, __DTKCallbackForRun);
                }
            }
            break;
        case 2:
            if (lbl_801FF650 != 0) {
                AISetStreamVolLeft(0);
                AISetStreamVolRight(0);
                AISetStreamPlayState(0);
                DVDPrepareStreamAsync((u8 *)lbl_801FF650 + 0x14, 0, 0, __DTKCallbackForRun);
            }
            break;
        }
    } else {
        DVDGetStreamErrorStatusAsync(lbl_801AD350, __DTKCallbackForStreamStatus);
    }
}

void __DTKCallbackForAIInterrupt(s32 arg0) {
    extern char lbl_801AD380[];
    extern u32 lbl_801FF650;
    extern s32 lbl_801FF668;
    AISetStreamTrigger(arg0 + lbl_801FF668);
    if (lbl_801FF650 != 0) {
        DVDGetStreamPlayAddrAsync(lbl_801AD380, __DTKCallbackForPlaylist);
    }
}

void __DTKCallbackForFlush(int a, int b) {
    extern void DVDClose(void *);
    extern void AISetStreamPlayState(int);
    extern s32 lbl_801FF650;
    extern u8 *lbl_801FF654;
    extern s32 lbl_801FF658;
    extern u32 lbl_801FF65C;
    extern s32 lbl_801FF670;
    extern void (*lbl_801FF678)(void);
    u8 *p;

    AISetStreamPlayState(0);
    p = lbl_801FF654;
    while (p != NULL) {
        DVDClose(p + 0x14);
        p = *(u8 **)(p + 4);
    }
    lbl_801FF654 = NULL;
    lbl_801FF658 = 0;
    lbl_801FF650 = 0;
    lbl_801FF65C = 0;
    if (lbl_801FF678 != NULL) {
        lbl_801FF678();
        lbl_801FF678 = NULL;
    }
    lbl_801FF65C = 0;
    lbl_801FF670 = 0;
}

extern void OSReport(const char *, ...);
s32 __DTKCallbackForStop(void) {
    extern char lbl_80188DC8[];
    extern Unk90D60 *lbl_801FF650;
    extern s32 lbl_801FF65C;
    Unk90D60 *p;
    s32 r;
    OSReport(lbl_80188DC8);
    p = lbl_801FF650;
    r = (s32)p;
    if (p != 0 && p->cb != 0) {
        r = p->flags & 2;
        if (r != 0) {
            r = ((s32 (*)(void))p->cb)();
        }
    }
    lbl_801FF65C = 0;
    return r;
}

void DTKInit(void) {
    extern s32 lbl_801FF650, lbl_801FF654, lbl_801FF658, lbl_801FF65C, lbl_801FF660, lbl_801FF664, lbl_801FF668;
    extern u8 lbl_801FF66C, lbl_801FF66D;
    lbl_801FF65C = 0;
    lbl_801FF660 = 0;
    lbl_801FF664 = 0;
    lbl_801FF668 = 0xBB80;
    lbl_801FF66C = 0xFF;
    lbl_801FF650 = 0;
    lbl_801FF654 = 0;
    lbl_801FF658 = 0;
    lbl_801FF66D = 0xFF;
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    AIRegisterStreamCallback(__DTKCallbackForAIInterrupt);
    AIResetStreamSampleCount();
    AISetStreamPlayState(0);
}

s32 DTKQueueTrack(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void)) {
    extern s32 DVDOpen(s32, void *);
    extern s32 __DTKCallbackForRun(void);
    extern void DVDPrepareStreamAsync(void *, s32, s32, void *);
    extern s32 OSDisableInterrupts(void);
    extern void OSRestoreInterrupts(s32);
    extern Unk911F8 *lbl_801FF650;
    extern Unk911F8 *lbl_801FF654;
    extern Unk911F8 *lbl_801FF658;
    extern u32 lbl_801FF65C;
    u32 start = 0;
    s32 level;
    if (DVDOpen(arg0, (u8 *)arg1 + 0x14) == 0) {
        return 1;
    }
    level = OSDisableInterrupts();
    arg1->a = arg0;
    arg1->flags = arg2;
    arg1->cb = arg3;
    if (lbl_801FF654 == NULL) {
        lbl_801FF654 = arg1;
        lbl_801FF658 = arg1;
        arg1->prev = NULL;
        arg1->next = NULL;
        if (lbl_801FF65C == 1) {
            start = 1;
        }
    } else {
        lbl_801FF658->next = arg1;
        arg1->prev = lbl_801FF658;
        lbl_801FF658 = arg1;
        arg1->next = NULL;
    }
    if (lbl_801FF650 == NULL) {
        lbl_801FF650 = arg1;
    }
    OSRestoreInterrupts(level);
    if (arg1 != NULL && arg1->cb != NULL && (arg1->flags & 8)) {
        /* the callback is told which event it was registered for */
        ((s32 (*)(u32))arg1->cb)(arg1->flags & 8);
    }
    if (start != 0) {
        lbl_801FF65C = 3;
        DVDPrepareStreamAsync((u8 *)lbl_801FF650 + 0x14, 0, 0, __DTKCallbackForRun);
    }
    return 0;
}

extern void __DTKCallbackForFlush(int, int);
extern void DVDCancelStreamAsync(void *, void (*)(int, int));
void DTKFlushTracks(s32 arg0) {
    extern char lbl_801AD3B0[];
    extern u32 lbl_801FF65C;
    extern s32 lbl_801FF678;
    if (lbl_801FF65C != 3) {
        u32 prev = *(volatile u32 *)&lbl_801FF65C;
        lbl_801FF678 = arg0;
        lbl_801FF65C = 3;
        if (prev == 1) {
            DVDCancelStreamAsync(lbl_801AD3B0, __DTKCallbackForFlush);
        } else {
            __DTKCallbackForFlush(0, 0);
        }
    }
}

void DTKSetRepeatMode(s32 arg0) {
    extern s32 lbl_801FF660;
    lbl_801FF660 = arg0;
}

s32 DTKSetState(s32 arg0) {
    extern char lbl_801AD3E0[];
    extern Unk90D60 *lbl_801FF650;
    extern volatile u32 lbl_801FF65C;
    extern s32 lbl_801FF668;
    extern u8 lbl_801FF66C;
    extern u8 lbl_801FF66D;
    extern s32 lbl_801FF674;
    extern s32 __DTKCallbackForRun(void);
    extern s32 __DTKCallbackForPreparePaused(void);
    extern s32 __DTKCallbackForStop(void);
    extern s32 DVDPrepareStreamAsync(void *, s32, s32, void *);
    extern s32 DVDCancelStreamAsync(void *, void *);
    Unk90D60 *p;
    s32 r = arg0;
    if (lbl_801FF65C != arg0) {
        if (lbl_801FF65C == 3) {
            return r;
        }
        switch (arg0) {
        case 0:
            if (lbl_801FF650 != 0) {
                lbl_801FF65C = 3;
                AISetStreamVolLeft(0);
                AISetStreamVolRight(0);
                AISetStreamPlayState(0);
                return DVDCancelStreamAsync(lbl_801AD3E0, __DTKCallbackForStop);
            }
            break;
        case 1:
            if (lbl_801FF65C == 2) {
                AISetStreamVolLeft(lbl_801FF66C);
                AISetStreamVolRight(lbl_801FF66D);
                AIResetStreamSampleCount();
                AISetStreamTrigger(lbl_801FF668);
                AISetStreamPlayState(1);
                p = lbl_801FF650;
                lbl_801FF65C = 1;
                r = (s32)p;
                if (p != 0 && p != 0 && p->cb != 0) {
                    r = p->flags & 1;
                    if (r != 0) {
                        r = ((s32 (*)(void))p->cb)();
                    }
                }
            } else if (lbl_801FF650 != 0) {
                lbl_801FF65C = 3;
                r = DVDPrepareStreamAsync((u8 *)lbl_801FF650 + 0x14, 0, 0, __DTKCallbackForRun);
            } else {
                lbl_801FF65C = 1;
            }
            lbl_801FF674 = 0;
            break;
        case 4:
            if (lbl_801FF65C == 0) {
                p = lbl_801FF650;
                if (p != 0) {
                    lbl_801FF65C = 3;
                    r = DVDPrepareStreamAsync((u8 *)p + 0x14, 0, 0, __DTKCallbackForPreparePaused);
                }
                lbl_801FF674 = 0;
            }
            break;
        case 2:
            AISetStreamPlayState(0);
            if (lbl_801FF65C == 1) {
                lbl_801FF65C = 2;
            }
            p = lbl_801FF650;
            r = (s32)p;
            if (p != 0 && p->cb != 0) {
                r = p->flags & 4;
                if (r != 0) {
                    r = ((s32 (*)(void))p->cb)();
                }
            }
            break;
        }
    }
    return r;
}

s32 DTKGetState(void) {
    extern s32 lbl_801FF65C;
    return lbl_801FF65C;
}

s32 DTKGetCurrentTrack(void) {
    extern s32 lbl_801FF650;
    return lbl_801FF650;
}

#pragma push
#pragma scheduling off
void DTKSetVolume(u8 arg0, u8 arg1) {
    extern void AISetStreamVolLeft(void);
    extern void AISetStreamVolRight(u8);
    extern u32 lbl_801FF65C;
    extern u8 lbl_801FF66C;
    extern u8 lbl_801FF66D;
    lbl_801FF66C = arg0;
    lbl_801FF66D = arg1;
    if (lbl_801FF65C == 1) {
        AISetStreamVolLeft();
        AISetStreamVolRight(arg1);
    }
}
#pragma pop

void fn_800915B8(F915Obj *obj) {
    extern void PSMTXIdentity();
    extern void GXSetVtxDesc();
    extern void GXClearVtxDesc();
    extern void GXSetVtxAttrFmt();
    extern void GXSetArray();
    extern void GXSetTexCoordGen2();
    extern void GXSetNumTexGens();
    extern void GXSetCullMode();
    extern void GXInitTexObj();
    extern void GXInitTexObjCI();
    extern void GXLoadTexObj();
    extern void GXInitTlutObj();
    extern void GXLoadTlut();
    extern void GXSetTevColorIn();
    extern void GXSetTevAlphaIn();
    extern void GXSetTevColorOp();
    extern void GXSetTevAlphaOp();
    extern void GXSetTevColor();
    extern void GXSetTevOrder();
    extern void GXSetNumTevStages();
    extern void GXSetColorUpdate();
    extern void GXSetZCompLoc();
    extern void GXCallDisplayList();
    extern void GXLoadPosMtxImm();
    extern void GXSetCurrentMtx();
    extern void GXLoadTexMtxImm();
    extern void __assert();
    extern void GXSetZMode();
    extern void HSD_StateInvalidate();
    extern void *HSD_CObjGetCurrent();
    extern void HSD_CObjGetViewingMtx();
    f32 vmtx[3][4];
    char tlut[12];
    char tex[0x20];
    f32 tmtx[3][4];

    put_vtx[0][0] = (f32)obj->a->f4 / 20.0f;
    put_vtx[0][1] = (f32)obj->a->f6 / 10.0f;
    put_vtx[1][0] = -((f32)obj->a->f4 / 20.0f);
    put_vtx[1][1] = (f32)obj->a->f6 / 10.0f;
    put_vtx[2][0] = -((f32)obj->a->f4 / 20.0f);
    put_vtx[2][1] = 0.0f;
    put_vtx[3][0] = (f32)obj->a->f4 / 20.0f;
    put_vtx[3][1] = 0.0f;
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), vmtx);
    GXLoadPosMtxImm(vmtx, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetArray(9, put_vtx, 8);
    GXSetArray(0xD, put_tex, 8);
    GXSetVtxDesc(9, 2);
    GXSetVtxDesc(0xD, 2);
    GXSetVtxAttrFmt(0, 9, 0, 4, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    GXSetZCompLoc(0);
    GXSetColorUpdate(1);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTevOrder(0, 0, 0, 0xFF);
    GXSetTevColorOp(0, 0, 0, 0, 0, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 0, 0);
    GXSetTevColorIn(0, 0xF, 2, 8, 0xF);
    GXSetTevAlphaIn(0, 7, 6, 4, 7);
    GXSetTevColor(1, lbl_801FEAF0);
    GXSetZMode(1, 7, 0);
    PSMTXIdentity(tmtx);
    GXLoadTexMtxImm(tmtx, 0x1E, 1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    switch (obj->a->f8) {
    case 8: case 9:
        GXInitTlutObj(tlut, obj->b->f0, obj->b->f4, obj->b->fC);
        GXLoadTlut(tlut, obj->b->f8);
        GXInitTexObjCI(tex, obj->a->f0, obj->a->f4, obj->a->f6, obj->a->f8, 0, 0, 0, 0);
        break;
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 14:
        GXInitTexObj(tex, obj->a->f0, obj->a->f4, obj->a->f6, *(u32 *)&obj->a->f8, 0, 0, 0);
        break;
    default:
        __assert("ochi_put.c", 0x77, &lbl_801FEAF4);
        break;
    }
    GXLoadTexObj(tex, 0);
    GXCallDisplayList(put_dlist, 0x20);
    HSD_StateInvalidate(-1);
}

void fn_80091948(void *arg0) {
    extern void PSMTXConcat(void *, void *, void *);
    extern void GXLoadPosMtxImm(void *, s32);
    extern void HSD_JObjSetupMatrixSub(void *);
    u8 sp14[0x30];
    s32 sp8[1];
    EObj *p = arg0;
    f32 x, y, z;

    sp8[0] = 0;
    HSD_StateInitDirect(0, 2);
    HSD_StateSetLineWidth(6, 5);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (void *)sp14);
    GXLoadPosMtxImm(sp14, 0);
    GXBegin(0xA8, 0, 2);
    z = *(f32 *)((char *)p + 0x70);
    y = *(f32 *)((char *)p + 0x60);
    x = *(f32 *)((char *)p + 0x50);
    PV_80091CEC(x, y, z, 0x40, 0x40, 0x40, 0xFF)
    PV_80091CEC(x, 0.0f, z, 0x40, 0x40, 0x40, 0xFF)
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (void *)sp14);
    if (p != NULL) {
        if (eobj_check4(p)) {
            HSD_JObjSetupMatrixSub(p);
        }
    }
    PSMTXConcat(sp14, (char *)p + 0x44, sp14);
    GXLoadPosMtxImm(sp14, 0);
    GXBegin(0xA8, 0, 6);
    PV_80091CEC(0.0f, 0.0f, 0.0f, 0xFF, 0, 0, 0xFF)
    PV_80091CEC(5.0f, 0.0f, 0.0f, 0xFF, 0, 0, 0xFF)
    PV_80091CEC(0.0f, 0.0f, 0.0f, 0, 0xFF, 0, 0xFF)
    PV_80091CEC(0.0f, 5.0f, 0.0f, 0, 0xFF, 0, 0xFF)
    PV_80091CEC(0.0f, 0.0f, 0.0f, 0, 0, 0xFF, 0xFF)
    PV_80091CEC(0.0f, 0.0f, 5.0f, 0, 0, 0xFF, 0xFF)
}

void fn_80091B40(f32 *p, u8 r, u8 g, u8 b, u8 a) {
    f32 d = 1.0f;
    u8 sp30[0x30];
    HSD_StateInitDirect(0, 2);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (void *)sp30);
    GXLoadPosMtxImm(sp30, 0);
    HSD_StateSetLineWidth(6, 5);
    GXBegin(0xA8, 0, 6);
    GXPosition3f32_(p[0] + d, p[1], p[2]);
    GXColor4u8_(r, g, b, a);
    GXPosition3f32_(p[0] - d, p[1], p[2]);
    GXColor4u8_(r, g, b, a);
    GXPosition3f32_(p[0], p[1] + d, p[2]);
    GXColor4u8_(r, g, b, a);
    GXPosition3f32_(p[0], p[1] - d, p[2]);
    GXColor4u8_(r, g, b, a);
    GXPosition3f32_(p[0], p[1], p[2] + d);
    GXColor4u8_(r, g, b, a);
    GXPosition3f32_(p[0], p[1], p[2] - d);
    GXColor4u8_(r, g, b, a);
    GXBegin(0xA8, 0, 2);
    GXPosition3f32_(p[0], p[1], p[2]);
    GXColor4u8_(0x40, 0x40, 0x40, 0xFF);
    GXPosition3f32_(p[0], 0.0f, p[2]);
    GXColor4u8_(0x40, 0x40, 0x40, 0xFF);
}

void fn_80091CEC(void) {
    u8 sp8[0x30];
    HSD_StateInitDirect(0, 2);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (void *)sp8);
    GXLoadPosMtxImm(sp8, 0);
    HSD_StateSetLineWidth(6, 5);
    GXBegin(0xA8, 0, 6);
    PV_80091CEC(0.0f, 0.0f, 0.0f, 0xFF, 0, 0, 0xFF)
    PV_80091CEC(5.0f, 0.0f, 0.0f, 0xFF, 0, 0, 0xFF)
    PV_80091CEC(0.0f, 0.0f, 0.0f, 0, 0xFF, 0, 0xFF)
    PV_80091CEC(0.0f, 5.0f, 0.0f, 0, 0xFF, 0, 0xFF)
    PV_80091CEC(0.0f, 0.0f, 0.0f, 0, 0, 0xFF, 0xFF)
    PV_80091CEC(0.0f, 0.0f, 5.0f, 0, 0, 0xFF, 0xFF)
}

void HSD_StateSetZMode(s32, s32, s32);
void fn_80091E04(void) {
    f32 lim = 200.0f;
    u8 sp8[0x30];
    s32 i;
    HSD_StateInitDirect(0, 2);
    HSD_StateSetZMode(1, 3, 1);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (void *)sp8);
    GXLoadPosMtxImm(sp8, 0);
    HSD_StateSetLineWidth(6, 5);
    GXBegin(0xA8, 0, 0xA4);
    for (i = -20; i < 21; i++) {
        f32 x = 10.0 * i;
        GXPosition3f32_(x, 0.0f, -lim);
        GXColor4u8_(0x40, 0x40, 0x40, 0x40);
        GXPosition3f32_(x, 0.0f, lim);
        GXColor4u8_(0x40, 0x40, 0x40, 0x40);
        GXPosition3f32_(-lim, 0.0f, x);
        GXColor4u8_(0x40, 0x40, 0x40, 0x40);
        GXPosition3f32_(lim, 0.0f, x);
        GXColor4u8_(0x40, 0x40, 0x40, 0x40);
    }
}

extern f32 __fabsf(f32);

static inline f32 fabsf_80091F30(f32 x) {
    return __fabsf(x);
}

static inline f32 sqrt_80091F30(f32 d) {
    volatile f32 y;
    if (d > 0.0f) {
        f64 r = __frsqrte(d);
        r = 0.5 * r * (3.0 - ((f64) d * (r * r)));
        r = 0.5 * r * (3.0 - ((f64) d * (r * r)));
        r = 0.5 * r * (3.0 - ((f64) d * (r * r)));
        y = (f32) ((f64) d * r);
        return y;
    }
    return d;
}

void fn_80091F30(s32 arg0, void *arg1) {
    void PSVECSubtract(s32, s32, void *);
    void PSMTXRotAxisRad(void *, void *, f32);
    void PSMTXMultVecSR(void *, void *, void *);
    void PSVECNormalize(void *, void *);
    f32 a[3];
    f32 b[3];
    f32 q[3];
    f32 m[12];

    PSVECSubtract(arg0 + 0x14, arg0 + 8, a);
    PSVECNormalize(a, a);
    if (1.0 - fabsf_80091F30(a[1]) < 0.0001) {
        b[0] = sqrt_80091F30(a[1] * a[1] + a[2] * a[2]);
        b[1] = a[1] * (-a[0] / b[0]);
        b[2] = a[2] * (-a[0] / b[0]);
    } else {
        b[1] = sqrt_80091F30(a[0] * a[0] + a[2] * a[2]);
        b[0] = a[0] * (-a[1] / b[1]);
        b[2] = a[2] * (-a[1] / b[1]);
    }
    PSMTXRotAxisRad(m, a, -*(f32 *)(arg0 + 0x28));
    PSMTXMultVecSR(m, b, q);
    PSVECNormalize(q, arg1);
}

void fn_8009210C(s32 arg0, f32 farg0, f32 farg1) {
    typedef struct { f32 x, y, z; } V3f;
    extern V3f lbl_80179D70;
    f32 acosf(f32);
    void PSMTXRotAxisRad(void *, void *, f32);
    void PSMTXMultVec(void *, void *, void *);
    void PSVECSubtract(s32, void *, void *);
    void PSVECScale(void *, void *, f32);
    void PSVECNormalize(void *, void *);
    f32 PSVECMag(void *);
    f32 PSVECDotProduct(void *, void *);
    void PSVECCrossProduct(void *, void *, void *);
    f32 mtx[3][4];
    V3f dir;
    V3f axis;
    V3f up = lbl_80179D70;
    V3f diff;
    f32 sp14[1];
    f32 angle;
    f32 delta;
    f32 dist;

    if (0.0f != farg0 || 0.0f != farg1) {
        PSVECSubtract(arg0 + 0x14, (void *)(arg0 + 8), &dir);
        PSVECNormalize(&dir, &dir);
        angle = 57.29578f * acosf(PSVECDotProduct(&dir, &up));
        delta = 4.0f * farg1;
        if (angle + delta > 179.0f) {
            delta = 179.0f - angle;
        }
        if (angle + delta < 1.0f) {
            delta = 1.0f - angle;
        }
        PSVECCrossProduct(&up, &dir, &axis);
        PSVECNormalize(&axis, &axis);
        PSMTXRotAxisRad(mtx, &axis, 0.01745329238474369f * delta);
        PSMTXMultVec(mtx, &dir, &dir);
        PSVECSubtract(arg0 + 0x14, (void *)(arg0 + 8), &diff);
        dist = PSVECMag(&diff);
        delta = dist;
        PSMTXRotAxisRad(mtx, &up, 0.01745329238474369f * (4.0f * farg0));
        PSMTXMultVec(mtx, &dir, &dir);
        PSVECScale(&dir, &dir, delta);
        PSVECSubtract(arg0 + 0x14, &dir, (void *)(arg0 + 8));
    }
}

void fn_80092294(s32 arg0, f32 *arg1) {
    f32 t;
    f32 *dp;
    f32 b[3];
    f32 a[3];
    f32 d[3];

    dp = d;
    HSD_CObjGetEyePosition(arg0, a);
    dp[0] = arg1[2] - a[0];
    dp[1] = arg1[3] - a[1];
    dp[2] = arg1[4] - a[2];
    vecScale_80092294(dp, arg1[8]);
    a[0] += dp[0];
    a[1] += dp[1];
    a[2] += dp[2];
    HSD_CObjSetEyePosition(arg0, a);
    HSD_CObjGetInterest(arg0, b);
    dp[0] = arg1[5] - b[0];
    dp[1] = arg1[6] - b[1];
    dp[2] = arg1[7] - b[2];
    vecScale_80092294(dp, arg1[8]);
    b[0] += dp[0];
    b[1] += dp[1];
    b[2] += dp[2];
    HSD_CObjSetInterest(arg0, b);
    t = fn_801446C4(arg0);
    HSD_CObjSetRoll(arg0, arg1[8] * (arg1[10] - t) + t);
    t = HSD_CObjGetFov(arg0);
    HSD_CObjSetFov(arg0, arg1[8] * (arg1[9] - t) + t);
}

typedef struct DebugCam {
    s32 unk0;
    s16 mode;
    V3_92294 eye;
    V3_92294 interest;
    f32 speed;
    f32 fov;
    f32 roll;
} DebugCam;

static inline f32 debugCam_getDistance(DebugCam *cam) {
    void PSVECSubtract(void *, void *, void *);
    V3_92294 d;
    PSVECSubtract(&cam->interest, &cam->eye, &d);
    return PSVECMag(&d);
}

static inline void debugCam_getDir(DebugCam *cam, V3_92294 *dir) {
    void PSVECSubtract(void *, void *, void *);
    PSVECSubtract(&cam->interest, &cam->eye, dir);
    PSVECNormalize(dir, dir);
}

static inline void debugCam_getRight(DebugCam *cam, V3_92294 *right) {
    void PSVECCrossProduct(void *, void *, void *);
    V3_92294 up;
    V3_92294 dir;
    debugCam_getDir(cam, &dir);
    fn_80091F30((s32)cam, &up);
    PSVECCrossProduct(&up, &dir, right);
    PSVECNormalize(right, right);
}

/* Move the eye towards or away from the interest. */
static void debugCam_dolly(DebugCam *cam, f32 amount) {
    void PSVECSubtract(void *, void *, void *);
    V3_92294 dir;
    f32 dist;
    if (0.0f != amount) {
        debugCam_getDir(cam, &dir);
        dist = debugCam_getDistance(cam);
        PSVECScale(&dir, &dir, dist * (1.0f - 0.1f * amount));
        PSVECSubtract(&cam->interest, &dir, &cam->eye);
    }
}

/* Widen the field of view by deg degrees, within limits. */
static inline void debugCam_addFov(DebugCam *cam, f32 deg) {
    cam->fov += deg;
    if (cam->fov < 3.0f) cam->fov = 3.0f;
    if (cam->fov > 160.0f) cam->fov = 160.0f;
}

static void debugCam_zoom(DebugCam *cam, f32 amount) {
    if (0.0f != amount) {
        debugCam_addFov(cam, 0.5f * -amount);
    }
}

/* Field of view in radians. */
static inline f32 debugCam_getFovRad(DebugCam *cam) {
    return 0.01745329238474369f * cam->fov;
}

/* Move the eye and the interest parallel to the screen. */
static inline void debugCam_track(DebugCam *cam, f32 dx, f32 dy) {
    void PSVECAdd(void *, void *, void *);
    f32 tanf(f32);
    V3_92294 right;
    V3_92294 up;
    f32 dist;
    f32 scale;
    if (0.0f != dx || 0.0f != dy) {
        debugCam_getRight(cam, &right);
        fn_80091F30((s32)cam, &up);
        dist = debugCam_getDistance(cam);
        scale = 0.03f * (2.0f * (dist * tanf(debugCam_getFovRad(cam) / 2.0f)));
        PSVECScale(&right, &right, scale * -dx);
        PSVECScale(&up, &up, scale * dy);
        PSVECAdd(&cam->interest, &right, &cam->interest);
        PSVECAdd(&cam->interest, &up, &cam->interest);
        PSVECAdd(&cam->eye, &right, &cam->eye);
        PSVECAdd(&cam->eye, &up, &cam->eye);
    }
}

static inline void debugCam_roll(DebugCam *cam, f32 amount) {
    if (0.0f != amount) {
        cam->roll += 0.02617993950843811f * -amount;
    }
}

/* Heading as a binary angle (0x10000 = full turn). */
static inline s32 debugCam_getHeading(s32 cobj) {
    f32 *mtx = HSD_CObjGetInvViewingMtxPtr(cobj);
    return -fn_80006854(mtx[8], mtx[10]);
}

void fn_80092444(s32 arg0) {
    extern s32 lbl_801FF680;
    f32 acosf(f32);
    f32 PSVECDotProduct(void *, void *);
    void PSVECCrossProduct(void *, void *, void *);
    void HSD_CObjGetEyeVector(s32, void *);
    DebugCam *cam;
    s32 cobj;
#define STICK_X (*(f32 *)(lbl_801A8C74 + 0xC))
#define STICK_Y (*(f32 *)(lbl_801A8C74 + 0x10))
    cam = *(DebugCam **)(arg0 + 0x2C);
    cobj = *(s32 *)(arg0 + 0x28);
    if (lbl_801FF680 != -1 && lbl_801FF680 >= -1 && lbl_801FF680 < 4) {
        if (*(u32 *)(lbl_801A8C74 + 0x28) & 1) cam->mode--;
        if (*(u32 *)(lbl_801A8C74 + 0x28) & 2) cam->mode++;
        if (cam->mode < 0) cam->mode = 6;
        if (cam->mode > 6) cam->mode = 0;
    }
    switch (cam->mode) {
    case 0:
        break;
    case 1:
        fn_8009210C((s32)cam, STICK_X, STICK_Y);
        debugCam_dolly(cam, *(f32 *)(lbl_801A8C74 + 0x18) - *(f32 *)(lbl_801A8C74 + 0x14));
        break;
    case 2:
        debugCam_track(cam, STICK_X, STICK_Y);
        break;
    case 3:
        debugCam_dolly(cam, STICK_Y);
        break;
    case 4:
        debugCam_zoom(cam, STICK_Y);
        break;
    case 5:
        debugCam_roll(cam, STICK_X);
        break;
    case 6:
        if (0.0f != STICK_X || 0.0f != STICK_Y) {
            cam->eye.x = 0.0f;
            cam->eye.y = 10.0f;
            cam->eye.z = 40.0f;
            cam->interest.x = 0.0f;
            cam->interest.y = 10.0f;
            cam->interest.z = 0.0f;
            cam->fov = 40.0f;
            cam->roll = 0.0f;
        }
        break;
    }
    fn_80092294(cobj, (f32 *)cam);
    switch (cam->mode) {
    case 0: break;
    case 1: dbgPrintf("<CAMERA> Orbit\n"); break;
    case 2: dbgPrintf("<CAMERA> Tracking\n"); break;
    case 3: dbgPrintf("<CAMERA> Dolly\n"); break;
    case 4: dbgPrintf("<CAMERA> Zoom\n"); break;
    case 5: dbgPrintf("<CAMERA> Roll\n"); break;
    case 6: dbgPrintf("<CAMERA> Reset\n"); break;
    }
    if (cam->mode != 0) {
        V3_92294 eyeVec;
        V3_92294 axisY = { 0.0f, 1.0f, 0.0f };
        V3_92294 v;
        V3_92294 axisX = { -1.0f, 0.0f, 0.0f };
        f32 fov;
        f32 roll;
        f32 angY;
        f32 angX;
        f32 heading;
        HSD_CObjGetEyeVector(cobj, &eyeVec);
        angY = 57.295780181884766f * acosf(PSVECDotProduct(&eyeVec, &axisY)) - 90.0f;
        PSVECCrossProduct(&axisY, &eyeVec, &v);
        PSVECNormalize(&v, &v);
        angX = acosf(PSVECDotProduct(&v, &axisX));
        HSD_CObjGetEyePosition(cobj, &v.x);
        dbgPrintf("Eye");
        dbgPrintf("(%4.2f,%4.2f,%4.2f)\n", v.x, v.y, v.z);
        HSD_CObjGetInterest(cobj, &v.x);
        dbgPrintf("Int");
        dbgPrintf("(%4.2f,%4.2f,%4.2f)\n", v.x, v.y, v.z);
        fov = HSD_CObjGetFov(cobj);
        roll = fn_801446C4(cobj);
        dbgPrintf("fov%4.2f roll%4.2f\n", fov, 57.295780181884766f * roll);
        heading = 0.0054931640625f * debugCam_getHeading(cobj);
        dbgPrintf("Ang(Y%4.2f,X%4.2f)\n", angY, heading);
    }
}

void fn_80092A5C(s32 arg0) {
    extern char lbl_801A8760[];
    void heapFree(void *, s32);
    heapFree(lbl_801A8760, arg0);
}

static inline void setupCameraGObj(s32 obj, u8 kind, s32 cobj) {
    extern void fn_801631CC(s32, u8, s32);
    void GObj_SetupGXLinkMax(s32, void *, s32);
    fn_801631CC(obj, kind, cobj);
    GObj_SetupGXLinkMax(obj, fn_800132CC, 0xA);
    *(u32 *)(obj + 0x24) = 0x40100401;
    *(s32 *)(obj + 0x20) = 0;
}

static inline s32 createDebugCObj(void) {
    u8 scissor[8];
    u8 viewport[16];
    f32 v[3];
    f32 *p;
    s32 cobj;

    cobj = HSD_CObjAlloc();
    HSD_CObjSetFlags(cobj, 0);
    HSD_CObjSetProjectionType(cobj, 1);
    HSD_CObjGetViewportf(cobj, viewport);
    HSD_CObjGetScissor(cobj, scissor);
    HSD_CObjSetViewportfx4(cobj, 0.0f, 640.0f, 0.0f, 480.0f);
    HSD_CObjSetScissorx4(cobj, 0, 0x280, 0, 0x1E0);
    p = v;
    p[0] = 0.0f;
    p[1] = 10.0f;
    p[2] = 40.0f;
    HSD_CObjSetEyePosition(cobj, p);
    p[0] = 0.0f;
    p[1] = 10.0f;
    p[2] = 0.0f;
    HSD_CObjSetInterest(cobj, p);
    HSD_CObjSetRoll(cobj, 0.0f);
    HSD_CObjSetNear(cobj, 0.1f);
    HSD_CObjSetFar(cobj, 32768.0f);
    HSD_CObjSetOrtho(cobj, 0.0f, 480.0f, 0.0f, 640.0f);
    HSD_CObjSetPerspective(cobj, 25.0f, 1.27f);
    return cobj;
}

void fn_80092A88(void) {
    void HSD_GObj_SetupProc(s32, void *, s32);
    void GObj_InitUserData(s32, s32, void *, void *);
    f32 HSD_CObjGetFov(s32);
    extern void *heapAlloc(void *, s32);
    extern void fn_80092444(void);
    s32 cobj;
    DebugCam *cam;
    s32 obj;

    obj = GObj_Create(0, 0, 0x80);
    cobj = createDebugCObj();
    setupCameraGObj(obj, lbl_8020000B, cobj);
    HSD_GObj_SetupProc(obj, fn_80092444, 0);
    cam = heapAlloc(lbl_801A8760, sizeof(DebugCam));
    GObj_InitUserData(obj, 0, fn_80092A5C, cam);
    cam->unk0 = 0;
    cam->mode = 0;
    HSD_CObjGetEyePosition(cobj, &cam->eye.x);
    HSD_CObjGetInterest(cobj, &cam->interest.x);
    cam->fov = HSD_CObjGetFov(cobj);
    cam->roll = fn_801446C4(cobj);
    cam->speed = 0.1f;
}

void fn_80092C8C(void) {
    if (fn_8016317C(0) != 0U) {
        HSD_GObjFree();
    }
}

typedef struct HSD_WObjDesc {
    char *class_name;
    f32 pos[3];
    void *robjdesc;
} HSD_WObjDesc;

typedef struct HSD_LObjDesc {
    char *class_name;
    struct HSD_LObjDesc *next;
    u16 flags;
    u16 attnflags;
    u8 color[4];
    HSD_WObjDesc *position;
    HSD_WObjDesc *interest;
    f32 *u;
} HSD_LObjDesc;

extern f32 lbl_801FEB10;
HSD_WObjDesc lbl_80188F38 = { NULL, { 0.57f, 0.57f, 0.57f }, NULL };
HSD_LObjDesc lbl_80188F4C = { NULL, NULL, 0xD, 0, { 255, 255, 255, 255 }, &lbl_80188F38, NULL, &lbl_801FEB10 };
HSD_LObjDesc lbl_80188F68 = { NULL, &lbl_80188F4C, 0, 0, { 255, 0, 0, 255 }, NULL, NULL, NULL };

void fn_80092CBC(void *arg0) {
    s32 pad[2];
    s32 h2;
    s32 h;
    s32 i;
    s32 r;
    s32 s;
    if (arg0 != 0) {
        for (i = 0;; i++) {
            r = fn_8001345C(arg0, i, 0);
            if (r == 0) break;
            h = GObj_Create(0x6000, 10, 0x80);
            fn_801631CC(h, lbl_8020000A, r);
            GObj_SetupGXLink(h, (void *)fn_800135B4, 0, 0x80);
        }
    } else {
        h2 = GObj_Create(0x6000, 10, 0x80);
        s = HSD_LObjLoadDesc(&lbl_80188F68);
        fn_801631CC(h2, lbl_8020000A, s);
        GObj_SetupGXLink(h2, (void *)fn_800135B4, 0, 0x80);
    }
}

void fn_80092D94(void) {
    M2C_UNK fn_8001356C();
    fn_8001356C();
}

void fn_80092DB4(u8 *arg0) {
    if (*(u32 *)(arg0 + 0x34) != 0) {
        heapFree(lbl_801A8760, *(u32 *)(arg0 + 0x34));
    }
    heapFree(lbl_801A8760, (s32)arg0);
}

extern void fn_8001695C(void *);
void fn_80092E04(F92E04 *self) {
    F92E04A *a = self->a;
    F92E04B *b = self->b;
    f32 f, x;
    s32 k[2];
    if (lbl_801AA1F8[0] == 0) {
        f = b->f28;
        if (a == NULL) {
            __assert(&lbl_801FEAF8, 0x40F, &lbl_801FEB00);
        }
        a->f20 = a->f20 + f;
        if (!(a->f14 & 0x2000000)) {
            if (a != NULL) {
                if (!eobj_check4((EObj *)a)) {
                    HSD_JObjSetMtxDirtySub(a);
                }
            }
        }
        b->f1C += -0.025;
        if (a == NULL) {
            __assert(&lbl_801FEAF8, 0x3EC, &lbl_801FEB00);
        }
        x = b->f1C + a->f3C;
        f = x;
        if (x < 0.0f) {
            f = f - b->f1C;
            b->f1C *= -1.0f;
        }
        if (a == NULL) {
            __assert(&lbl_801FEAF8, 0x3B1, &lbl_801FEB00);
        }
        a->f3C = f;
        if (!(a->f14 & 0x2000000)) {
            if (a != NULL) {
                if (!eobj_check4((EObj *)a)) {
                    HSD_JObjSetMtxDirtySub(a);
                }
            }
        }
        if (b->f34 != NULL) {
            fn_80015AD8((u8 *)&b->f34[0]);
            fn_80015AD8((u8 *)&b->f34[1]);
            fn_80015AD8((u8 *)&b->f34[2]);
            fn_80015AD8((u8 *)&b->f34[3]);
        }
        fn_80011750((EOwner *)b->f30);
    }
    if (b->f34 != NULL) {
        if (((u32 *)b->f34)[0] & 0x10) fn_8001695C(&b->f34[0]);
        if (((u32 *)b->f34)[0x10] & 0x10) fn_8001695C(&b->f34[1]);
        if (((u32 *)b->f34)[0x20] & 0x10) fn_8001695C(&b->f34[2]);
        if (((u32 *)b->f34)[0x30] & 0x10) fn_8001695C(&b->f34[3]);
    }
}

void fn_80093034(void *arg0, s32 arg1, s32 arg2) {
    extern char lbl_801FEB14, lbl_801FEB18, lbl_801FEB1C, lbl_80188F84[];
    extern s32 lbl_801AD410[3];
    extern s32 fn_80013C70(void *, s32, s32);
    extern f32 HSD_Randf(void);
    char *strchr(const char *, int);
    V3_92294 pos;
    char name[0x100];
    s32 i, end;
    s32 *grid = lbl_801AD410;
    if (arg1 < 0) {
        i = 0;
        end = 1000;
    } else {
        i = arg1;
        end = arg1 + 1;
    }
    for (; i < end; i++) {
        u32 *obj = fn_80010210(arg0, i, 0x800);
        EObj *p;
        s32 r;
        F92E04B *w;
        u32 *q;
        s32 *gy;
        s32 *gz;
        s32 x;
        if (obj == NULL) break;
        p = *(EObj **)((char *)obj + 0x30);
        obj[0] |= 0x20;
        *(s32 *)((char *)obj + 0x2C) = GObj_Create(0x8000, 0x1E, 0x80);
        r = *(s32 *)((char *)obj + 0x2C);
        fn_801631CC(r, lbl_80200009, (s32)p);
        GObj_SetupGXLink(r, (void *)HSD_GObj_JObjCallback, 0x14, 0x80);
        HSD_GObj_SetupProc(r, (void *)fn_80092E04, 0);
        switch (arg2) {
        case 1:
            break;
        case 0:
            if (fn_80013C70((void *)obj, 0, 0) != 0) {
                obj[0] |= 0x40;
                fn_800114F0((void *)obj, 2);
            }
            break;
        }
        w = (F92E04B *)heapAlloc(lbl_801A8760, 0x38);
        GObj_InitUserData((void *)r, 1, (void *)fn_80092DB4, w);
        w->f30 = obj;
        w->f34 = NULL;
        w->f34 = (F92E04Sub *)fn_80014010((void *)obj, 4, 4);
        gy = &grid[1];
        gz = &grid[2];
        switch (arg2) {
        case 0: {
            char *c;
            strcpy(name, arg0);
            c = strchr(name, '.');
            if (*c == '.') *c = 0;
            strcat(name, &lbl_801FEB14);
            strcat(name, &lbl_801FEB18);
            q = (u32 *)assetLoad((s32)name, 0x800);
            if (q != NULL) fn_80014324((Obj14 *)w->f34, 4, 0, q[0x30 / 4]);
            break;
        }
        case 1:
            assetMakePath(name, 3, lbl_801AA188[0x2F], 0, 0, &lbl_801FEB1C);
            q = (u32 *)assetLoad((s32)name, 0x800);
            if (q != NULL) fn_80014324((Obj14 *)w->f34, 4, 0, q[0x30 / 4]);
            q = (u32 *)assetLoad((s32)"chr/cmn/0000.mot", 0x800);
            if (q != NULL) fn_80014324((Obj14 *)w->f34, 4, 1, q[0x30 / 4]);
            break;
        }
        x = grid[0];
        pos.x = 2.0f * (20.0f * x) / 4.0f;
        pos.y = 4.0f * *gy;
        pos.z = 2.0f * (20.0f * *gz) / 4.0f;
        grid[0] = x >= 4 ? 0 : x + 1;
        if (grid[0] == 0) {
            *gz = *gz >= 4 ? 0 : *gz + 1;
        }
        if (grid[0] == 0 && *gz == 0) (*gy)++;
        eobj_setTranslate(p, &pos);
        w->f1C = 0.0f;
        w->f28 = 0.010181088f * HSD_Randf() + 0.002908882f;
        w->f28 = 0.0f;
    }
}

void fn_80093494(void) {
    extern void assetMakePath(void *, s32, s32, s32, s32, void *);
    extern void fn_80093034(void *, s32, s32);
    extern void fn_80092CBC(void *, s32, s32);
    extern s16 lbl_801AA188[];
    extern s32 lbl_801AD410[];
    extern u8 lbl_801FEB24;
    extern s32 lbl_801FF680;
    u8 sp8[0x100];

    lbl_801AD410[0] = 0;
    lbl_801AD410[1] = 0;
    lbl_801AD410[2] = 0;
    switch (lbl_801FF680) {
    case 0:
        assetMakePath(sp8, lbl_801AA188[0x56 / 2], lbl_801AA188[0x58 / 2], lbl_801AA188[0x5C / 2], lbl_801AA188[0x5A / 2], &lbl_801FEB24);
        fn_80093034(sp8, -1, 0);
        fn_80092CBC(sp8, -1, 0);
        break;
    case 1:
        assetMakePath(sp8, lbl_801AA188[0x56 / 2], lbl_801AA188[0x58 / 2], lbl_801AA188[0x5C / 2], lbl_801AA188[0x5A / 2], &lbl_801FEB24);
        fn_80093034(sp8, -1, 1);
        fn_80092CBC(sp8, -1, 0);
        break;
    case 2:
        assetMakePath(sp8, 1, lbl_801AA188[0x36 / 2], lbl_801AA188[0x3E / 2], 0, &lbl_801FEB24);
        fn_80093034(sp8, -1, 0);
        fn_80092CBC(sp8, -1, 0);
        assetMakePath(sp8, 1, lbl_801AA188[0x38 / 2], lbl_801AA188[0x40 / 2], 0, &lbl_801FEB24);
        fn_80093034(sp8, -1, 0);
        assetMakePath(sp8, 1, lbl_801AA188[0x3A / 2], lbl_801AA188[0x42 / 2], 0, &lbl_801FEB24);
        fn_80093034(sp8, -1, 0);
        assetMakePath(sp8, 1, lbl_801AA188[0x3C / 2], lbl_801AA188[0x44 / 2], 0, &lbl_801FEB24);
        fn_80093034(sp8, -1, 0);
        break;
    case -1:
        break;
    }
}

void fn_80093650(f32 *arg0, s32 arg1, f32 *arg2) {
    if ((arg0 != NULL) && (*(u32 *)((u8 *)arg0 + 0xA8) != 0U)) {
        switch (arg1) {
        case 0:
            arg0[1] = arg2[0];
            arg0[2] = arg2[1];
            arg0[3] = arg2[2];
            arg0[4] = arg2[3];
            break;
        case 1:
            arg0[5] = arg2[0];
            arg0[6] = arg2[1];
            arg0[7] = arg2[2];
            arg0[8] = arg2[3];
            break;
        case 2: {
            f32 s = 0.01745329238474369f;
            arg0[13] = s * arg2[0];
            arg0[14] = s * arg2[1];
            arg0[15] = s * arg2[2];
            break;
        }
        }
        *(u32 *)arg0 |= 0x1C0;
        *(u32 *)arg0 |= 5;
    }
}

typedef struct ModelSlot {
    u32 flags;
    f32 translate[4];
    f32 scale[4];
    f32 quat[4];
    f32 rotate[4];
    u8 pad44[0x30];
    f32 mtx[3][4];
    u8 padA4[4];
    EObj *obj;
    u8 *joint;
    u32 *dobj;
} ModelSlot;

typedef struct Model {
    u8 pad0[0x34];
    s32 count;
    ModelSlot *slots;
} Model;

void fn_80094694(EObj *o);

static inline void *eobj_getRObj(EObj *o) {
    if (o == NULL) {
        __assert(&lbl_801FEAF8, 0x193, &lbl_801FEB00);
    }
    return o->robj;
}

static inline void eobj_getRotation(EObj *o, Quat_93714 *rotate) {
    if (o == NULL) {
        __assert(&lbl_801FEAF8, 0x2B9, &lbl_801FEB00);
    }
    *rotate = o->rotate;
}

static inline void eobj_getScale(EObj *o, V3_92294 *scale) {
    if (o == NULL) {
        __assert(&lbl_801FEAF8, 0x335, &lbl_801FEB00);
    }
    *scale = o->scale;
}

static inline void eobj_getTranslate(EObj *o, V3_92294 *translate) {
    if (o == NULL) {
        __assert(&lbl_801FEAF8, 0x3D1, &lbl_801FEB00);
    }
    *translate = o->translate;
}

static inline f32 (*eobj_getMtx(EObj *o))[4] {
    if (o == NULL) {
        __assert(&lbl_801FEAF8, 0x476, &lbl_801FEB00);
    }
    fn_80094694(o);
    return o->mtx;
}

/* Object attached to a GObj */
static inline void *getGObjObject(void *gobj) {
    return *(void **)((u8 *)gobj + 0x2C);
}

static inline void setCameraTargetJObj(EObj *o) {
    u8 *cam = getGObjObject((void *)fn_8016317C(0));
    f32 (*mtx)[4] = eobj_getMtx(o);
    *(f32 *)(cam + 0x14) = mtx[0][3];
    *(f32 *)(cam + 0x18) = mtx[1][3];
    *(f32 *)(cam + 0x1C) = mtx[2][3];
}

static inline void setCameraTarget(u8 *cam, f32 (*mtx)[4]) {
    *(f32 *)(cam + 0x14) = mtx[0][3];
    *(f32 *)(cam + 0x18) = mtx[1][3];
    *(f32 *)(cam + 0x1C) = mtx[2][3];
}

static inline void printVec(f32 *v) {
    dbgPrintf("(%4.2f,%4.2f,%4.2f)\n", v[0], v[1], v[2]);
}

static inline void printQuat(f32 *q) {
    dbgPrintf("(%4.2f,%4.2f,%4.2f,%4.2f)\n", q[0], q[1], q[2], q[3]);
}

static inline void printMtx(f32 (*mtx)[4]) {
    dbgPrintf("(%4.2f,%4.2f,%4.2f,%4.2f)\n", mtx[0][0], mtx[0][1], mtx[0][2], mtx[0][3]);
    dbgPrintf("(%4.2f,%4.2f,%4.2f,%4.2f)\n", mtx[1][0], mtx[1][1], mtx[1][2], mtx[1][3]);
    dbgPrintf("(%4.2f,%4.2f,%4.2f,%4.2f)\n", mtx[2][0], mtx[2][1], mtx[2][2], mtx[2][3]);
}

/* Prints an angle vector in degrees */
static inline void printRotation(f32 *v) {
    dbgPrintf("(%4.2f,%4.2f,%4.2f)\n", 57.295776f * v[0], 57.295776f * v[1], 57.295776f * v[2]);
}

/* Reads the translation, scale or rotation (in degrees) of a slot; fn_80093650 writes it back */
static inline void getSlotValue(ModelSlot *slot, s32 mode, f32 *value) {
    if (slot != NULL && slot->obj != NULL) {
        switch (mode) {
        case 0:
            value[0] = slot->translate[0];
            value[1] = slot->translate[1];
            value[2] = slot->translate[2];
            value[3] = slot->translate[3];
            break;
        case 1:
            value[0] = slot->scale[0];
            value[1] = slot->scale[1];
            value[2] = slot->scale[2];
            value[3] = slot->scale[3];
            break;
        case 2:
            value[0] = 57.295776f * slot->rotate[0];
            value[1] = 57.295776f * slot->rotate[1];
            value[2] = 57.295776f * slot->rotate[2];
            break;
        }
    }
}

static inline void adjustModelSlot(Obj94B6C *menu, Model *model, f32 *value, f32 *step, s32 axis) {
    if (menu->fC0 >= 0) {
        if (lbl_801A8C34[10] & 0x100) {
            model->slots[menu->fC0].flags ^= 5;
        }
        if (lbl_801A8C34[10] & 0x200) {
            model->slots[menu->fC0].flags ^= 2;
        }
        if (lbl_801A8C34[8] & 0x80000) {
            value[axis] += step[menu->fC2];
            fn_80093650((f32 *)&model->slots[menu->fC0], menu->fC2, value);
        }
        if (lbl_801A8C34[8] & 0x40000) {
            value[axis] -= step[menu->fC2];
            fn_80093650((f32 *)&model->slots[menu->fC0], menu->fC2, value);
        }
    }
}

s32 fn_80093714(void *arg0, u16 arg1) {
    extern s16 lbl_801AA188[];
    extern s32 lbl_801FF680;
    extern char lbl_801FEB24, lbl_801FEB2C, lbl_801FEB34, lbl_801FEB3C, lbl_801FEB44, lbl_801FEB4C, lbl_801FEB54;
    extern char lbl_801FEB58, lbl_801FEB5C, lbl_801FEB60, lbl_801FEB64, lbl_801FEB6C, lbl_801FEB70, lbl_801FEB78;
    extern void *HSD_JObjGetDObj(EObj *);
    extern u32 HSD_JObjGetFlags(EObj *);
    extern void HSD_JObjClearFlagsAll(EObj *, u32);
    extern void HSD_JObjSetFlagsAll(EObj *, u32);
    extern void fn_80010494(u32);
    Obj94B6C *menu = arg0;
    Model *model;
    EObj *jobj;
    f32 value[4];
    f32 step[4] = { 0.1f, 0.05f, 1.0f, 0.01f };
    ModelSlot *slot;
    u8 *cam;
    s32 item;

    if (fn_80010144() == 0) {
        menu->fBE = 0;
        menu->fC0 = -1;
        return 0;
    }
    if (menu->fBE >= fn_80010144()) {
        menu->fBE = 0;
    }
    model = (Model *)fn_80010160(menu->fBE);
    if (model->count <= 0) {
        menu->fC0 = -1;
    } else if (menu->fC0 < 0) {
        menu->fC0 = 0;
    }
    if (menu->fC0 >= 0) {
        jobj = model->slots[menu->fC0].obj;
    }
    if (menu->fC0 >= 0) {
        getSlotValue(&model->slots[menu->fC0], menu->fC2, value);
    }
    item = arg1;
    switch (item) {
    case 0x100:
        dbgPrintf("<MODEL MENU>\n");
        break;
    case 1:
        if (!(lbl_801A8C34[9] & 0xF)) {
            if (menuAdjustValue(&menu->fBE, 0, fn_80010144() - 1, 1) != 0) {
                Model *next = (Model *)fn_80010160(menu->fBE);
                if (next->count <= 0) {
                    menu->fC0 = -1;
                } else if (menu->fC0 >= next->count) {
                    menu->fC0 = 0;
                }
                if (menu->fC0 >= 0) {
                    jobj = next->slots[menu->fC0].obj;
                } else {
                    jobj = NULL;
                }
                if (jobj != NULL) {
                    cam = getGObjObject((void *)fn_8016317C(0));
                    setCameraTarget(cam, eobj_getMtx(jobj));
                }
            }
            switch (lbl_801FF680) {
            case -1:
                break;
            case 0:
            case 1:
            case 2:
            case 3:
                if (lbl_801A8C34[8] & 0x800) {
                    char name[0x100];
                    assetMakePath(name, 1, lbl_801AA188[0x1D], lbl_801AA188[0x21], 0, &lbl_801FEB24);
                    fn_80093034(name, -1, 0);
                }
                if (lbl_801A8C34[8] & 0x400) {
                    char name[0x100];
                    assetMakePath(name, 1, lbl_801AA188[0x1E], lbl_801AA188[0x22], 0, &lbl_801FEB24);
                    fn_80093034(name, -1, 0);
                }
                if (lbl_801A8C34[8] & 0x200) {
                    fn_80010494(fn_80010160(0));
                }
                break;
            }
        }
        break;
    case 0x101:
        dbgPrintf("MODEL    %d/%d\n", menu->fBE, fn_80010144());
        break;
    case 2:
        if (!(lbl_801A8C34[9] & 0xF)) {
            if (menu->fC0 >= 0 && menuAdjustValue(&menu->fC0, 0, (s32)(s16)(model->count - 1), 1) != 0) {
                if (menu->fC0 >= 0) {
                    jobj = model->slots[menu->fC0].obj;
                }
                if (jobj != NULL) {
                    setCameraTargetJObj(jobj);
                }
            }
            if (lbl_801A8C34[10] & 0x100) {
                menu->fC4 ^= 1;
            }
            if (lbl_801A8C34[10] & 0x800) {
                if (jobj != NULL) {
                    if (jobj->f14 & 0x10) {
                        HSD_JObjClearFlagsAll(jobj, 0x10);
                    } else {
                        HSD_JObjSetFlagsAll(jobj, 0x10);
                    }
                }
            }
            if (lbl_801A8C34[10] & 0x400) {
                if (jobj != NULL) {
                    slot = &model->slots[menu->fC0];
                    if (slot->dobj != NULL) {
                        slot->dobj[5] ^= 1;
                    }
                }
            }
        }
        break;
    case 0x102: {
        s16 bone = menu->fC0;
        if (bone >= 0) {
            dbgPrintf("BONE     %d/%d(%x) ", bone, model->count, jobj);
        } else {
            dbgPrintf("BONE     %d ", bone);
        }
        if (menu->fC4 != 0) {
            dbgPrintf(&lbl_801FEB2C);
        }
        dbgPrintf("A:LOCK Y:JOBJ X:DOBJ\n");
        break;
    }
    case 3:
        if (!(lbl_801A8C34[9] & 0xF)) {
            menuAdjustValue(&menu->fC2, 0, 2, 1);
            if (lbl_801A8C34[10] & 0x100) {
                model->slots[menu->fC0].flags ^= 5;
            }
        }
        break;
    case 0x103:
        dbgPrintf("TSR        ");
        switch (menu->fC2) {
        case 0: dbgPrintf(&lbl_801FEB34); break;
        case 1: dbgPrintf(&lbl_801FEB3C); break;
        case 2: dbgPrintf(&lbl_801FEB44); break;
        case 3: dbgPrintf(&lbl_801FEB4C); break;
        }
        break;
    case 4:
        adjustModelSlot(menu, model, value, step, 0);
        break;
    case 0x104:
        dbgPrintf("X %4.2f\n", value[0]);
        break;
    case 5:
        adjustModelSlot(menu, model, value, step, 1);
        break;
    case 0x105:
        dbgPrintf("Y %4.2f\n", value[1]);
        break;
    case 6:
        adjustModelSlot(menu, model, value, step, 2);
        break;
    case 0x106:
        dbgPrintf("Z %4.2f\n", value[2]);
        break;
    case 7:
        adjustModelSlot(menu, model, value, step, 3);
        break;
    case 0x107:
        dbgPrintf("W %4.2f\n", value[3]);
        break;
    case 0x1FF:
        menu->fAC = 0;
        if ((EObj *)menu->fB0 != NULL) {
            menu->fB0 = 0;
        }
        dbgPrintf(&lbl_801FEB54);
        if (menu->fC0 >= 0) {
            EObj *obj;
            slot = &model->slots[menu->fC0];
            obj = slot->obj;
            if (slot->obj != NULL) {
                V3_92294 rot;
                Quat_93714 quat;
                V3_92294 v;
                f32 pos[3];
                s32 angle;
                u8 *joint = slot->joint;
                dbgPrintf("JOBJ%x DOBJ%x ROBJ%x\n", obj, HSD_JObjGetDObj(obj), eobj_getRObj(obj));
                dbgPrintf("ID%x FLAG%x\n", obj->f84, HSD_JObjGetFlags(obj));
                eobj_getTranslate(obj, &v);
                dbgPrintf(&lbl_801FEB58);
                printVec(&v.x);
                eobj_getScale(obj, &v);
                dbgPrintf(&lbl_801FEB5C);
                printVec(&v.x);
                eobj_getRotation(obj, &quat);
                dbgPrintf(&lbl_801FEB60);
                rot.x = 57.295776f * quat.x;
                rot.y = 57.295776f * quat.y;
                rot.z = 57.295776f * quat.z;
                dbgPrintf("(%4.2f,%4.2f,%4.2f)\n", rot.x, rot.y, rot.z);
                dbgPrintf(&lbl_801FEB64);
                printMtx(eobj_getMtx(obj));
                dbgPrintf("JOINT%x\n", joint);
                dbgPrintf(&lbl_801FEB58);
                printVec((f32 *)(joint + 0x2C));
                dbgPrintf(&lbl_801FEB5C);
                printVec((f32 *)(joint + 0x20));
                dbgPrintf(&lbl_801FEB60);
                printRotation((f32 *)(joint + 0x14));
                dbgPrintf("TSR%x FLAG%x DOBJ%x\n", &model->slots[menu->fC0], model->slots[menu->fC0].flags, model->slots[menu->fC0].dobj);
                dbgPrintf(&lbl_801FEB58);
                printVec(model->slots[menu->fC0].translate);
                dbgPrintf(&lbl_801FEB5C);
                printVec(model->slots[menu->fC0].scale);
                dbgPrintf(&lbl_801FEB60);
                printRotation(model->slots[menu->fC0].rotate);
                dbgPrintf(&lbl_801FEB6C);
                printQuat(model->slots[menu->fC0].quat);
                dbgPrintf(&lbl_801FEB70);
                printMtx(model->slots[menu->fC0].mtx);
                fn_80012874(model, pos);
                angle = fn_800127A4(model);
                dbgPrintf(&lbl_801FEB78);
                printVec(pos);
                dbgPrintf("ROLL(%4.2f)\n", 0.0054931640625f * (f32)angle);
                menu->fB0 = (s32)obj;
                menu->fAC = (s32)obj;
            } else {
                u32 *dobj = slot->dobj;
                dbgPrintf("TSR%x FLAG%x DOBJ%x\n", slot, slot->flags, dobj);
            }
        }
        break;
    default:
        return 1;
    }
    return 0;
}

void fn_80094694(EObj *o) {
    if (o == NULL || !eobj_check4(o)) {
        return;
    }
    HSD_JObjSetupMatrixSub(o);
}

#define DO (*(char **)(arg0 + 0xB4))

#define DQ (*(char **)(DO + 0x58))

#define DR (*(char **)(DO + 0x5C))

void fn_80094704(EObj *o) {
    extern s32 lbl_801FF684;
    typedef struct N3 { void *a; struct N3 *next; void *c; } N3;
    s32 ok;
    N3 *n;
    if (o->f14 & 0x4020) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (ok != 0) {
        if (o->f18 != NULL) {
            for (n = o->f18; n != NULL; n = n->next) {
                void **c = *(void ***)((u8 *)n + 8);
                if (c != NULL && c[2] != NULL) {
                    u8 *q = c[2];
                    while (q != NULL) {
                        lbl_801FF684++;
                        q = *(u8 **)(q + 8);
                    }
                }
            }
        }
    }
}

void fn_80094780(EObj *o) {
    extern s32 lbl_801FF684;
    extern s32 lbl_801FF688;
    extern void *lbl_801FF68C;
    typedef struct N3 { void *a; struct N3 *next; void *c; } N3;
    s32 ok;
    N3 *n;
    if (o->f14 & 0x4020) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (ok != 0) {
        if (o->f18 != NULL) {
            for (n = o->f18; n != NULL; n = n->next) {
                void **c = *(void ***)((u8 *)n + 8);
                if (c != NULL && c[2] != NULL) {
                    u8 *q = c[2];
                    while (q != NULL) {
                        if (lbl_801FF684 == lbl_801FF688) {
                            lbl_801FF68C = q;
                        }
                        lbl_801FF684++;
                        q = *(u8 **)(q + 8);
                    }
                }
            }
        }
    }
}

void fn_80094810(s32 arg0) {
    extern char lbl_801A8760[];
    void heapFree(void *, s32);
    heapFree(lbl_801A8760, arg0);
}

#pragma push
#pragma dont_inline on
#pragma opt_propagation off
void fn_8009483C(u8 *arg0) {
    extern s16 lbl_801AA188[];
    extern s32 lbl_801FF680;
    extern u8 lbl_801A8C74[];
    extern u32 lbl_801A8C34[];
    extern char lbl_801FEB78;
    f32 sp24[3];
    f32 sp18[3];
    f32 sp0c[3];
    u8 *obj;
    u8 *p;
    s32 n;
    u32 *in;

    obj = *(u8 **)(arg0 + 0x2C);
    if (lbl_801AA188[0] != 0) {
        switch (lbl_801FF680) {
        case 0:
        case 1:
        case 2:
            if (*(u32 *)(lbl_801A8C74 + 0x28) & 8) {
                *(s16 *)(obj + 0xBC) = *(s16 *)(obj + 0xBC) - 1;
            }
            if (*(u32 *)(lbl_801A8C74 + 0x28) & 4) {
                *(s16 *)(obj + 0xBC) = *(s16 *)(obj + 0xBC) + 1;
            }
            if (*(s16 *)(obj + 0xBC) < 0) {
                *(s16 *)(obj + 0xBC) = 5;
            }
            if (*(s16 *)(obj + 0xBC) > 5) {
                *(s16 *)(obj + 0xBC) = 0;
            }
            break;
        case -1:
        case 3:
            break;
        }
    }
    switch (*(s16 *)(obj + 0xBC)) {
    case 1:
        fn_8000A33C((ObjA3 *)obj);
        break;
    case 2:
        fn_8000A33C((ObjA3 *)(obj + 0x1C));
        break;
    case 3:
        fn_8000A33C((ObjA3 *)(obj + 0x38));
        break;
    case 4:
        fn_8000A33C((ObjA3 *)(obj + 0x54));
        break;
    case 5:
        if (fn_80010144() == 0) {
            *(s16 *)(obj + 0xBE) = 0;
            *(s16 *)(obj + 0xC0) = -1;
        } else {
            if (*(s16 *)(obj + 0xBE) >= fn_80010144()) {
                *(s16 *)(obj + 0xBE) = 0;
            }
            p = (u8 *)fn_80010160(*(s16 *)(obj + 0xBE));
            if (*(s32 *)(p + 0x34) != 0) {
                sp24[2] = 0.0f;
                sp24[1] = 0.0f;
                sp24[0] = 0.0f;
                in = lbl_801A8C34 + 9;
                if (*in & 0x10000) {
                    sp24[2] = -0.5f;
                    fn_800125D4(p, sp24);
                }
                if (*in & 0x20000) {
                    sp24[2] = 0.5f;
                    fn_800125D4(p, sp24);
                }
                if (*in & 0x40000) {
                    sp24[0] = -0.5f;
                    fn_800125D4(p, sp24);
                }
                if (*in & 0x80000) {
                    sp24[0] = 0.5f;
                    fn_800125D4(p, sp24);
                }
                if (*in & 0x40) {
                    fn_80011F5C((s32)p, 0x38E);
                }
                if (*in & 0x20) {
                    fn_80011F5C((s32)p, -0x38E);
                }
                fn_80012874(p, sp18);
                n = fn_800127A4(p);
                dbgPrintf("<FREE MOVE>\n");
                dbgPrintf(&lbl_801FEB78);
                dbgPrintf("(%4.2f,%4.2f,%4.2f)\n", sp18[0], sp18[1], sp18[2]);
                dbgPrintf("ROLL(%4.2f)\n", 0.0054931640625f * (f32)n);
            }
        }
        break;
    }
    if (*(u32 *)(obj + 0xAC) != 0 && *(s16 *)(obj + 0xC4) != 0) {
        u8 *t = (u8 *)fn_8016317C(0);
        struct EObj *q = *(struct EObj **)(obj + 0xAC);
        u8 *r = *(u8 **)(t + 0x2C);
        if (!q) {
            __assert(&lbl_801FEAF8, 0x476, &lbl_801FEB00);
        }
        fn_80094694(q);
        *(f32 *)(r + 0x14) = *(f32 *)((u8 *)q + 0x50);
        *(f32 *)(r + 0x18) = *(f32 *)((u8 *)q + 0x60);
        *(f32 *)(r + 0x1C) = *(f32 *)((u8 *)q + 0x70);
    }
}
#pragma pop

void fn_80094B6C(void) {
    extern void *GObj_Create(s32, s32, s32);
    extern void HSD_GObj_SetupProc(void *, void *, s32);
    extern void GObj_SetupGXLink(void *, void *, s32, s32);
    extern void *heapAlloc(void *, s32);
    extern void GObj_InitUserData(void *, s32, void *, void *);
    extern void fn_8000A300(void *, void *, s32);
    extern void fn_8009483C(void);
    extern void fn_80094D00(void);
    extern void fn_80094810(void);
    extern void fn_80093714(void);
    extern void fn_80094DF4(void);
    extern void fn_800953E4(void);
    extern void fn_80095954(void);
    extern s32 lbl_801FF680;
    void *h = GObj_Create(0x9000, 0x14, 0x80);
    Obj94B6C *p;

    HSD_GObj_SetupProc(h, fn_8009483C, 0);
    GObj_SetupGXLink(h, fn_80094D00, 0x1E, 0x80);
    p = heapAlloc(lbl_801A8760, 0xFC);
    GObj_InitUserData(h, 0, fn_80094810, p);
    p->fA8 = 0;
    p->fBC = 0;
    switch (lbl_801FF680) {
    case 3:
        p->fBC = 4;
        break;
    case 2:
    case 1:
    case 0:
        break;
    }
    p->fAC = 0;
    p->fB0 = 0;
    fn_8000A300(p, fn_80093714, 6);
    p->f5 = 1;
    p->f10 = p;
    fn_8000A300((u8 *)p + 0x1C, fn_80094DF4, 6);
    p->f21 = 1;
    p->f2C = p;
    fn_8000A300((u8 *)p + 0x38, fn_800953E4, 1);
    p->f3D = 1;
    p->f48 = p;
    fn_8000A300((u8 *)p + 0x54, fn_80095954, 4);
    p->f59 = 1;
    p->f64 = p;
    p->fBE = 0;
    p->fC0 = -1;
    p->fC2 = 0;
    p->fC4 = 0;
    p->fC6 = 0;
    p->fC8 = 1;
    p->fCA = 0;
    p->fCC = 0;
    p->fCE = 1;
    p->fD0 = 0x64;
    p->fB4 = 0;
    p->fD2 = 0;
    p->fB8 = 0;
    p->fEA = 0;
    p->fEC = 0;
    p->fEE = 0;
    p->fF0 = 0;
}

void fn_80094D00(u8 *arg0, u32 arg1) {
    extern s32 lbl_801FF680;
        void fn_80091948(void *);
    void fn_80091E04(void);
    void fn_80091CEC(void);
    void fn_800915B8(void *);
    void fn_8001A908(void *, s32, s32, s32, s32);
    void HSD_CObjGetInterest(s32, f32 *);
    void *fn_8016317C(s32);
    u8 *p;
    f32 sp[3];
    s32 pad;
    if (arg1 == 0) {
        p = *(u8 **)(arg0 + 0x2C);
        if (lbl_801FF680 != -1 && lbl_801FF680 >= -1 && lbl_801FF680 < 4) {
            HSD_CObjGetInterest(*(s32 *)((u8 *)fn_8016317C(0) + 0x28), sp);
            fn_80091B40(sp, 0x80, 0x80, 0x80, 0x80);
            if (*(void **)(p + 0xAC) != NULL) {
                fn_80091948(*(void **)(p + 0xAC));
            }
            if (lbl_801AA188[0x17] & 2) {
                fn_80091E04();
                fn_80091CEC();
            }
            if (*(s16 *)(p + 0xBC) == 3 && *(void **)(p + 0xAC) != NULL && *(void **)(p + 0xB4) != NULL) {
                fn_800915B8(*(void **)(p + 0xB4));
            }
            if (*(s16 *)(p + 0xBC) == 4 && *(void **)(p + 0xB8) != NULL) {
                fn_8001A908(*(void **)(p + 0xB8), *(s16 *)(p + 0xEC), *(s16 *)(p + 0xEE), *(s16 *)(p + 0xF0), 0);
            }
        }
    }
}

s32 fn_80094DF4(u8 *arg0, u16 arg1) {
    s32 pad[20];
    u8 *o;
    u32 *f;
    u8 *q;
    u32 fl;
    u32 *in;
    s32 key;
    if (fn_80010144() == 0) {
        *(s16 *)(arg0 + 0xbe) = 0;
        *(s16 *)(arg0 + 0xc0) = -1;
        return 0;
    }
    if (*(s16 *)(arg0 + 0xbe) >= fn_80010144()) {
        return 0;
    }
    o = (u8 *)fn_80010160(*(s16 *)(arg0 + 0xbe));
    if (*(s32 *)(o + 0x34) < 0) {
        *(s16 *)(arg0 + 0xc0) = -1;
    } else if (*(s16 *)(arg0 + 0xc0) < 0) {
        *(s16 *)(arg0 + 0xc0) = 0;
    }
    key = arg1;
    if (!(arg1 & 0x100)) {
        in = lbl_801A8C34 + 10;
        if (in[0] & 0x100) {
            q = *(u8 **)(*(u8 **)(o + 0x2c) + 0x2c);
            f = *(u32 **)(q + 0x34);
            if (f != 0) {
                fl = 0;
                if (*(s16 *)(arg0 + 0xc8) != 0) fl |= 8;
                if (*(s16 *)(arg0 + 0xca) != 0) fl |= 4;
                if (*(s16 *)(arg0 + 0xcc) != 0) fl |= 0x20;
                if (*(s16 *)(arg0 + 0xce) != 0) fl |= 0x10;
                *f &= ~0x3D;
                **(u32 **)(q + 0x34) |= fl;
                **(u32 **)(q + 0x34) |= 0x40;
                fn_80014478(*(Obj14 **)(q + 0x34), *(s16 *)(arg0 + 0xc6), 0.0f);
            }
        }
        if (in[0] & 0x200) {
            **(u32 **)(*(u8 **)(*(u8 **)(o + 0x2c) + 0x2c) + 0x34) ^= 1;
        }
    }
    switch (key) {
    case 0x100:
        dbgPrintf("<MOTION MENU> (model%d)\n", *(s16 *)(arg0 + 0xbe));
        break;
    case 1:
        if (!(lbl_801A8C34[9] & 0xF)) {
            menuAdjustValue((s16 *)(arg0 + 0xc6), 0, 0x999, 1);
        }
        break;
    case 0x101:
        dbgPrintf("MOT NO    %03x\n", *(s16 *)(arg0 + 0xc6));
        break;
    case 2:
        if (!(lbl_801A8C34[9] & 0xF) && menuAdjustValue((s16 *)(arg0 + 0xc8), 0, 1, 1) != 0) {
            u8 *q2 = *(u8 **)(*(u8 **)(o + 0x2c) + 0x2c);
            if (*(u32 **)(q2 + 0x34) != 0) {
                u32 *f2 = *(u32 **)(q2 + 0x34);
                fl = 0;
                if (*(s16 *)(arg0 + 0xc8) != 0) fl |= 8;
                if (*(s16 *)(arg0 + 0xca) != 0) fl |= 4;
                if (*(s16 *)(arg0 + 0xcc) != 0) fl |= 0x20;
                if (*(s16 *)(arg0 + 0xce) != 0) fl |= 0x10;
                *f2 &= ~0x3C;
                **(u32 **)(q2 + 0x34) |= fl;
            }
        }
        break;
    case 0x102:
        dbgPrintf("MOT LOOP  %3d\n", *(s16 *)(arg0 + 0xc8));
        break;
    case 3:
        if (!(lbl_801A8C34[9] & 0xF) && menuAdjustValue((s16 *)(arg0 + 0xca), 0, 1, 1) != 0) {
            q = *(u8 **)(*(u8 **)(o + 0x2c) + 0x2c);
            f = *(u32 **)(q + 0x34);
            if (f != 0) {
                fl = 0;
                if (*(s16 *)(arg0 + 0xc8) != 0) fl |= 8;
                if (*(s16 *)(arg0 + 0xca) != 0) fl |= 4;
                if (*(s16 *)(arg0 + 0xcc) != 0) fl |= 0x20;
                if (*(s16 *)(arg0 + 0xce) != 0) fl |= 0x10;
                *f &= ~0x3C;
                **(u32 **)(q + 0x34) |= fl;
                fn_80014F68(*(void **)(q + 0x34));
            }
        }
        break;
    case 0x103:
        dbgPrintf("MOT REV   %3d\n", *(s16 *)(arg0 + 0xca));
        break;
    case 4:
        if (!(lbl_801A8C34[9] & 0xF) && menuAdjustValue((s16 *)(arg0 + 0xcc), 0, 1, 1) != 0) {
            q = *(u8 **)(*(u8 **)(o + 0x2c) + 0x2c);
            f = *(u32 **)(q + 0x34);
            if (f != 0) {
                fl = 0;
                if (*(s16 *)(arg0 + 0xc8) != 0) fl |= 8;
                if (*(s16 *)(arg0 + 0xca) != 0) fl |= 4;
                if (*(s16 *)(arg0 + 0xcc) != 0) fl |= 0x20;
                if (*(s16 *)(arg0 + 0xce) != 0) fl |= 0x10;
                *f &= ~0x3C;
                **(u32 **)(q + 0x34) |= fl;
                fn_80014F68(*(void **)(q + 0x34));
            }
        }
        break;
    case 0x104:
        dbgPrintf("MOT MOVE  %3d\n", *(s16 *)(arg0 + 0xcc));
        break;
    case 5:
        if (!(lbl_801A8C34[9] & 0xF) && menuAdjustValue((s16 *)(arg0 + 0xce), 0, 1, 1) != 0) {
            u8 *q2 = *(u8 **)(*(u8 **)(o + 0x2c) + 0x2c);
            if (*(u32 **)(q2 + 0x34) != 0) {
                u32 *f2 = *(u32 **)(q2 + 0x34);
                fl = 0;
                if (*(s16 *)(arg0 + 0xc8) != 0) fl |= 8;
                if (*(s16 *)(arg0 + 0xca) != 0) fl |= 4;
                if (*(s16 *)(arg0 + 0xcc) != 0) fl |= 0x20;
                if (*(s16 *)(arg0 + 0xce) != 0) fl |= 0x10;
                *f2 &= ~0x3C;
                **(u32 **)(q2 + 0x34) |= fl;
            }
        }
        break;
    case 0x105:
        dbgPrintf("MOT DEBUG %3d\n", *(s16 *)(arg0 + 0xce));
        break;
    case 6:
        if (!(lbl_801A8C34[9] & 0xF) && menuAdjustValue((s16 *)(arg0 + 0xd0), -0x3e7, 0x3e7, 1) != 0) {
            q = *(u8 **)(*(u8 **)(o + 0x2c) + 0x2c);
            if (*(u8 **)(q + 0x34) != 0) {
                *(f32 *)(*(u8 **)(q + 0x34) + 0x10) = ((1.0f / 60.0f) * (f32)*(s16 *)(arg0 + 0xd0)) / 100.0f;
            }
        }
        break;
    case 0x106:
        dbgPrintf("MOT SPEED %3d\n", *(s16 *)(arg0 + 0xd0));
        break;
    case 0x1ff:
        break;
    default:
        return 1;
    }
    return 0;
}

static inline s32 countJObj_800953E4(char *obj) {
    extern s32 lbl_801FF684;
    void *jobj = *(void **)(obj + 0x30);
    if (jobj == 0) {
        return 0;
    }
    lbl_801FF684 = 0;
    HSD_JObjWalkTree(jobj, fn_80094704, 0);
    return lbl_801FF684;
}

static inline s32 findJObj_800953E4(char *obj, s32 index) {
    extern s32 lbl_801FF684;
    extern s32 lbl_801FF688;
    extern s32 lbl_801FF68C;
    void *jobj = *(void **)(obj + 0x30);
    if (jobj == 0) {
        return 0;
    }
    lbl_801FF688 = index;
    lbl_801FF684 = 0;
    lbl_801FF68C = 0;
    HSD_JObjWalkTree(jobj, fn_80094780, 0);
    return lbl_801FF68C;
}

s32 fn_800953E4(char *arg0, u16 arg1) {
    extern u32 lbl_801A8C34[];
    extern char lbl_801FEB54[8];
    extern char lbl_801FEB7C[8];
    typedef struct {
        void *class_info;
        u32 ref_count;
    } Object;
    char *p;
    s32 n;
    s32 sz;
    if (fn_80010144() == 0) {
        *(s16 *)(arg0 + 0xBE) = 0;
        *(s16 *)(arg0 + 0xC0) = -1;
        return 0;
    }
    if (*(s16 *)(arg0 + 0xBE) >= fn_80010144()) {
        return 0;
    }
    p = (char *)fn_80010160(*(s16 *)(arg0 + 0xBE));
    if (*(s32 *)(p + 0x34) < 0) {
        *(s16 *)(arg0 + 0xC0) = -1;
    } else if (*(s16 *)(arg0 + 0xC0) < 0) {
        *(s16 *)(arg0 + 0xC0) = 0;
    }
    n = countJObj_800953E4(p);
    switch (arg1) {
    case 0x100:
        dbgPrintf("<TEXTURE MENU> (model%d)\n", *(s16 *)(arg0 + 0xBE));
        break;
    case 1:
        if (!(lbl_801A8C34[9] & 0xF)) {
            menuAdjustValue((s16 *)(arg0 + 0xD2), 0, n - 1, 1);
            *(s32 *)(arg0 + 0xB4) = findJObj_800953E4(p, *(s16 *)(arg0 + 0xD2));
        }
        break;
    case 0x101:
        dbgPrintf("TEXTURE NO    %d/%d\n", *(s16 *)(arg0 + 0xD2), n);
        break;
    case 0x1FF:
        if (DO == 0) {
            break;
        }
        sz = fn_8001A544(*(u32 *)(DQ + 8), *(u16 *)(DQ + 4), *(u16 *)(DQ + 6));
        dbgPrintf(lbl_801FEB54);
        dbgPrintf("TOBJ%x object%x next%x id%x\n", DO, *(Object *)DO, *(s32 *)(DO + 8), *(s32 *)(DO + 0xC));
        dbgPrintf("R(%4.2f,%4.2f,%4.2f)\n", 57.295776f * *(f32 *)(DO + 0x18), 57.295776f * *(f32 *)(DO + 0x1C), 57.295776f * *(f32 *)(DO + 0x20));
        dbgPrintf("S(%4.2f,%4.2f,%4.2f)\n", *(f32 *)(DO + 0x28), *(f32 *)(DO + 0x2C), *(f32 *)(DO + 0x30));
        dbgPrintf("T(%4.2f,%4.2f,%4.2f)\n", *(f32 *)(DO + 0x34), *(f32 *)(DO + 0x38), *(f32 *)(DO + 0x3C));
        dbgPrintf("wrqp%x,%x\n", *(s32 *)(DO + 0x40), *(s32 *)(DO + 0x44));
        dbgPrintf("repeat%x,%x\n", *(u8 *)(DO + 0x48), *(u8 *)(DO + 0x49));
        dbgPrintf("flag%x blending%4.2f\n", *(s32 *)(DO + 0x4C), *(f32 *)(DO + 0x50));
        dbgPrintf("imagedesc %x\n", DQ);
        if (DQ != 0) {
            dbgPrintf("  image_ptr %x\n", *(s32 *)DQ);
            dbgPrintf("  size      %3dKB(%d)\n", (sz + 1) / 1024, sz);
            dbgPrintf("  width     %d\n", *(u16 *)(DQ + 4));
            dbgPrintf("  height    %d\n", *(u16 *)(DQ + 6));
            dbgPrintf("  format    ");
            switch (*(u32 *)(DQ + 8)) {
            case 8: dbgPrintf("GX_TF_C4    \n"); break;
            case 9: dbgPrintf("GX_TF_C8    \n"); break;
            case 10: dbgPrintf("GX_TF_C14X2 \n"); break;
            case 0: dbgPrintf("GX_TF_I4    \n"); break;
            case 1: dbgPrintf("GX_TF_I8    \n"); break;
            case 2: dbgPrintf("GX_TF_IA4   \n"); break;
            case 3: dbgPrintf("GX_TF_IA8   \n"); break;
            case 4: dbgPrintf("GX_TF_RGB565\n"); break;
            case 5: dbgPrintf("GX_TF_RGB5A3\n"); break;
            case 6: dbgPrintf("GX_TF_RGBA8 \n"); break;
            case 14: dbgPrintf("GX_TF_CMPR  \n"); break;
            default: dbgPrintf(lbl_801FEB7C, *(u32 *)(DQ + 8)); break;
            }
            dbgPrintf("  mipmap    %x\n", *(s32 *)(DQ + 0xC));
            dbgPrintf("  minLOD    %x\n", *(f32 *)(DQ + 0x10));
            dbgPrintf("  maxLOD    %x\n", *(f32 *)(DQ + 0x14));
        }
        dbgPrintf("tlut %x\n", DR);
        if (DR != 0) {
            dbgPrintf("  lut       %x\n", *(s32 *)DR);
            dbgPrintf("  fmt       ");
            switch (*(s32 *)(DR + 4)) {
            case 0: dbgPrintf("GX_TL_IA8   \n"); break;
            case 1: dbgPrintf("GX_TL_RGB565\n"); break;
            case 2: dbgPrintf("GX_TL_RGB5A3\n"); break;
            default: dbgPrintf(lbl_801FEB7C, *(s32 *)(DR + 4)); break;
            }
            dbgPrintf("  tlut_name %x\n", *(s32 *)(DR + 8));
            dbgPrintf("  n_entries %x\n", *(u16 *)(DR + 0xC));
        }
        break;
    default:
        return 1;
    }
    return 0;
}
extern void fn_8001A5DC(s32 *, s16, s16, s16, s32);
u32 *assetGetNth(u32 arg0, u32 arg1, s32 arg2);
s32 assetGetCount(u32 arg0, u32 arg1);
s32 fn_80095954(u8 *p, u16 cmd) {
    s32 n;
    *(s32 *)(p + 0xB8) = 0;
    n = assetGetCount(8, 0);
    if (n == 0) {
        return 0;
    }
    if (*(s16 *)(p + 0xEA) >= n) {
        *(s16 *)(p + 0xEA) = 0;
        *(s16 *)(p + 0xEC) = 0;
        *(s16 *)(p + 0xEE) = 0;
        *(s16 *)(p + 0xF0) = 0;
    }
    *(s32 *)(p + 0xB8) = assetGetNth(8, 0, *(s16 *)(p + 0xEA))[0xE];
    switch (cmd) {
    case 0x100:
        dbgPrintf("<TXG MENU>\n");
        break;
    case 1:
        if (!(lbl_801A8C34[9] & 0xF)) {
            menuAdjustValue((s16 *)(p + 0xEA), 0, n - 1, 1);
            *(s32 *)(p + 0xB8) = assetGetNth(8, 0, *(s16 *)(p + 0xEA))[0xE];
            *(s16 *)(p + 0xEC) = 0;
            *(s16 *)(p + 0xEE) = 0;
            *(s16 *)(p + 0xF0) = 0;
        }
        break;
    case 0x101:
        dbgPrintf("TXG   NO    %d/%d\n", *(s16 *)(p + 0xEA), n);
        break;
    case 2:
        if (!(lbl_801A8C34[9] & 0xF)) {
            if (menuAdjustValue((s16 *)(p + 0xEC), 0, **(s32 **)(p + 0xB8) - 1, 1) != 0) {
                *(s16 *)(p + 0xEE) = 0;
            }
        }
        break;
    case 0x102:
        dbgPrintf("GROUP NO    %d/%d\n", *(s16 *)(p + 0xEC), **(s32 **)(p + 0xB8));
        break;
    case 3:
        if (!(lbl_801A8C34[9] & 0xF)) {
            menuAdjustValue((s16 *)(p + 0xEE), 0, *(*(s32 ***)(p + 0xB8))[*(s16 *)(p + 0xEC) + 1] - 1, 1);
        }
        break;
    case 0x103:
        dbgPrintf("TEX   NO    %d/%d\n", *(s16 *)(p + 0xEE), *(*(s32 ***)(p + 0xB8))[*(s16 *)(p + 0xEC) + 1]);
        break;
    case 4:
        if (!(lbl_801A8C34[9] & 0xF)) {
            menuAdjustValue((s16 *)(p + 0xF0), 0, 0x3E7, 1);
        }
        break;
    case 0x104:
        dbgPrintf("TLUT  NO    %d\n", *(s16 *)(p + 0xF0));
        break;
    case 0x1FF:
        fn_8001A5DC(*(s32 **)(p + 0xB8), *(s16 *)(p + 0xEC), *(s16 *)(p + 0xEE), *(s16 *)(p + 0xF0), 0);
        break;
    default:
        return 1;
    }
    return 0;
}

s32 fn_80095BF8(s32 arg0) {
    extern s32 lbl_801FF680;
    extern SysWork lbl_801A8D78;
    extern void fn_80096314(s32);
    extern void fn_80092A88(void);
    extern void HSD_GObjFree(void *);
    extern void *fn_8016317C(s32);
    extern void frameInit(s32);
    extern void fn_800A3C58(s32, s32);
    extern u8 HSD_PadGetRawQueueCount(void);
    extern void fileUpdate(s32);
    extern void fn_800C9A68(void);
    extern void HSD_GObj_RunProcs(void);
    extern void drawExit(void);
    extern void fn_800C9A6C(void);
    char path[0x100];
    void *gobj;

    lbl_801FF680 = arg0;
    fn_80096314(0);
    switch (lbl_801FF680) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        assetMakePath(path, lbl_801AA188[0x2B], lbl_801AA188[0x2C], lbl_801AA188[0x2E], lbl_801AA188[0x2D], ".txg");
        txgLoad((s32)path, 0x800);
        break;
    }
    fn_80092A88();
    fn_80094B6C();
    fn_80093494();
    assetReport(0);
    fn_800C9A68();
    fn_800A3C58(0x100, 0);
    fn_8000AC94(1);
    frameInit(0);
    frameLoopBegin();
    fn_800B1B6C(0, 255.0f, 0.0f, 30.0f);
    fn_800B1B6C(1, 0.0f, 0.0f, 0.0f);
    fn_800B1A68(0, 4);
    lbl_801A8D78.result = 0;
    lbl_801A8D78.unk50 = 0;
    while (lbl_801A8D78.result >= 0) {
        lbl_801A8D78.padCount = HSD_PadGetRawQueueCount();
        while (lbl_801A8D78.padCount != 0) {
            padUpdate();
            if (fn_8000AD80(lbl_801A8C34) < 0) {
                taskSendAll(1);
                lbl_801A8D78.result = -1;
            }
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            lbl_801A8D78.padCount--;
        }
        frameWait();
        fileUpdate(0);
        lbl_801A8D78.padCount = 0;
        padUpdate();
        if (fn_8000AD80(lbl_801A8C34) < 0) {
            taskSendAll(1);
            lbl_801A8D78.result = -1;
        }
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        frameDraw();
    }
    taskRunAll();
    frameLoopEnd();
    frameExit();
    fn_8000AD30();
    drawExit();
    fn_800C9A6C();
    fn_800105A8();
    gobj = fn_8016317C(0x9000);
    if (gobj != NULL) {
        HSD_GObjFree(gobj);
    }
    fn_8001356C();
    gobj = fn_8016317C(0);
    if (gobj != NULL) {
        HSD_GObjFree(gobj);
    }
    assetFreeByFlags(0xFF, 0x10000);
    return lbl_801A8D78.result;
}

s32 fn_80095E40(u32 arg0) {
    extern s32 lbl_801FF680;
    extern SysWork lbl_801A8D78;
    extern void frameInit(s32);
    extern void fn_800A3C58(s32, s32);
    extern void fn_8002FBC8(s32);
    extern u8 HSD_PadGetRawQueueCount(void);
    extern void fileUpdate(s32);
    extern void fn_800C9A68(void);
    extern void HSD_GObj_RunProcs(void);
    extern void drawExit(void);
    extern void fn_800C9A6C(void);

    lbl_801FF680 = -1;
    fn_800C9A68();
    fn_800A3C58(0x100, 0);
    if (!(arg0 & 1)) {
        fn_8000AC94(1);
    } else {
        fn_8000AC94(2);
    }
    frameInit(0);
    frameLoopBegin();
    fn_8002354C(lbl_801AA188[0x19], lbl_801AA188[0x1B], lbl_801AA188[0x1F], lbl_801AA188[0x1C], lbl_801AA188[0x20], 2);
    *(s32 *)((u8 *)&lbl_801AAFF8 + 0x44) = lbl_801AA188[0x19];
    fn_8002FBC8(0);
    fn_8003CE54(0, lbl_801AA188[0x27], lbl_801AA188[0x1B], lbl_801AA188[0x1F], lbl_801AA188[6], lbl_801AA188[0x23], 0);
    fn_8003CE54(1, lbl_801AA188[0x28], lbl_801AA188[0x1C], lbl_801AA188[0x20], lbl_801AA188[7], lbl_801AA188[0x24], 0);
    fn_8002306C((u8 *)lbl_801AA12C);
    fn_80023140((u8 *)lbl_801AA188);
    if (!(arg0 & 0x10)) {
        lbl_801A8D78.result = 0;
        lbl_801A8D78.unk50 = 0;
        while (lbl_801A8D78.result >= 0) {
            lbl_801A8D78.padCount = HSD_PadGetRawQueueCount();
            while (lbl_801A8D78.padCount != 0) {
                padUpdate();
                if (fn_8000AD80(lbl_801A8C34) < 0) {
                    taskSendAll(1);
                    lbl_801A8D78.result = -1;
                }
                taskRunLists(0, 5);
                HSD_GObj_RunProcs();
                taskRunLists(5, 0x19);
                lbl_801A8D78.padCount--;
            }
            frameWait();
            fileUpdate(0);
            frameRender();
            lbl_801A8D78.padCount = 0;
            padUpdate();
            if (fn_8000AD80(lbl_801A8C34) < 0) {
                taskSendAll(1);
                lbl_801A8D78.result = -1;
            }
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            framePresent();
            taskSendAll(8);
        }
    } else {
        lbl_801A8D78.result = 0;
        lbl_801A8D78.unk50 = 0;
        while (lbl_801A8D78.result >= 0) {
            lbl_801A8D78.padCount = HSD_PadGetRawQueueCount();
            while (lbl_801A8D78.padCount != 0) {
                padUpdate();
                if (fn_8000AD80(lbl_801A8C34) < 0) {
                    taskSendAll(1);
                    lbl_801A8D78.result = -1;
                }
                taskRunLists(0, 5);
                HSD_GObj_RunProcs();
                taskRunLists(5, 0x19);
                lbl_801A8D78.padCount--;
            }
            frameWait();
            fileUpdate(0);
            lbl_801A8D78.padCount = 0;
            padUpdate();
            if (fn_8000AD80(lbl_801A8C34) < 0) {
                taskSendAll(1);
                lbl_801A8D78.result = -1;
            }
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            taskSendAll(8);
            frameDraw();
        }
    }
    taskRunAll();
    frameLoopEnd();
    frameExit();
    fn_8000AD30();
    drawExit();
    fn_800C9A6C();
    assetFreeByFlags(0xFF, 0x10000);
    return lbl_801A8D78.result;
}
