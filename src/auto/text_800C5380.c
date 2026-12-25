/* 0x800C5380-0x800C9390. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "dolphin/dvd.h"

extern u8 lbl_80200009;

static inline void fl_push(s32 **head, s32 *n) {
    *--n = (s32)*head;
    *head = n;
}

static inline void unlink_node_85D0(void **p)
{
    void **next = (void **)p[0];
    void **prev = (void **)p[1];
    prev[0] = next;
    next[1] = prev;
}

extern f32 PSVECMag(void *);
extern f32 PSVECMag(void *);
extern f32 PSVECMag(void *);
extern f32 cos(f32);
extern f32 sin(f32);
typedef struct C91Item { u32 flags; u8 pad4[0x34]; void *unk38; void (*unk3C)(void *); } C91Item;
typedef struct C91Node { C91Item *item; void *unk4; struct C91Node *next; } C91Node;
typedef struct C91List { u8 pad0[0xC]; C91Node *head; s32 count; s32 cur; } C91List;
typedef struct C91Arg { u8 pad0[0x2C]; C91List *list; } C91Arg;
typedef struct C91Glob { u8 pad[0x20]; u32 unk20; u32 unk24; } C91Glob;
extern char lbl_8019A830[];
typedef struct V3C5500 { f32 x, y, z; } V3C5500;

static inline void cross_C5500(V3C5500 *a, V3C5500 *b, V3C5500 *o) {
    f32 x = a->y * b->z - a->z * b->y;
    f32 y = a->z * b->x - a->x * b->z;
    f32 z = a->x * b->y - a->y * b->x;
    o->x = x; o->y = y; o->z = z;
}

extern f32 PSVECMag(void *);

static inline f32 fabs_bits(f32 v) {
    *(u32 *)&v &= 0x7FFFFFFF;
    return v;
}

/* one controller's state (lbl_801A8C74) */
typedef struct PadState {
    s32 unk0;
    f32 stickX, stickY;
    f32 subX, subY;
    f32 trigL, trigR;
    s32 unk1C;
    u32 unk20;
    u32 held;
    u32 unk28;
    u8 pad2C[0x14];
} PadState;

/* free camera: angles in degrees, distance, eye and interest */
typedef struct DebugCam {
    u8 pad0[8];
    f32 pitch;
    f32 yaw;
    f32 dist;
    f32 eye[3];
    f32 interest[3];
} DebugCam;

#define PAD0 (((PadState *)lbl_801A8C74)[0])

static inline void *gobj_get_user_data(u8 *gobj) {
    return *(void **)(gobj + 0x2C);
}

typedef union { u8 u8; u16 u16; u32 u32; s8 s8; f32 f32; } GXWGPipeF;
extern volatile GXWGPipeF GXWGFifoF : 0xCC008000;

static inline void GXPosition3s8(s8 x, s8 y, s8 z) {
    GXWGFifoF.s8 = x;
    GXWGFifoF.s8 = y;
    GXWGFifoF.s8 = z;
}

static inline void GXColor3u8(u8 r, u8 g, u8 b) {
    GXWGFifoF.u8 = r;
    GXWGFifoF.u8 = g;
    GXWGFifoF.u8 = b;
}


static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    GXWGFifoF.f32 = x;
    GXWGFifoF.f32 = y;
    GXWGFifoF.f32 = z;
}

static inline void GXColor4u8(u8 r, u8 g, u8 b, u8 a) {
    GXWGFifoF.u8 = r;
    GXWGFifoF.u8 = g;
    GXWGFifoF.u8 = b;
    GXWGFifoF.u8 = a;
}

#define PV_80091CEC(x, y, z, r, g, b, a) \
    GXWGFifoF.f32 = x; GXWGFifoF.f32 = y; GXWGFifoF.f32 = z; \
    GXWGFifoF.u8 = r; GXWGFifoF.u8 = g; GXWGFifoF.u8 = b; GXWGFifoF.u8 = a;
void GXBegin(u32, u32, u16);
void GXSetLineWidth(u32, u32);
typedef struct F7Rec { char pad[0xA8]; char *p; char pad2[0xB4 - 0xAC]; } F7Rec;
typedef struct F7Src { char pad[0x38]; F7Rec *recs; } F7Src;
s32 taskSendAll(s32 n);
s32 fxViewRun();
typedef struct { u8 pad0[0x98]; f32 f98; f32 f9C; f32 fA0; f32 fA4; f32 fA8; f32 fAC; } S7358B;
extern u8 lbl_8020000A;
extern s32 HSD_LObjLoadDesc(void *);
extern s32 GObj_Create(s32, s32, s32);
extern void gobjSetObj(s32, s32, s32);
extern void GObj_SetupGXLink(s32, void *, s32, s32);
extern s32 txgLoad(s32, s32);
extern u32 lbl_801A8C34[];
extern f32 *lbl_801FF46C;
extern void *assetLoad(s32, s32);
extern void strcpy(void *, u32 *);
extern s32 strlen(const char *);
extern void HSD_JObjWalkTree(void *, void *, int);
extern char lbl_801A8760[];
extern int heapAlloc();
extern s32 dbgPrintf(const char *, ...);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA1F8[];
extern void __assert(void *, int, void *);
extern char lbl_801FD918, lbl_801FD920;
extern void HSD_JObjSetupMatrixSub(void *);
extern void HSD_JObjSetMtxDirtySub(void *);
extern void HSD_JObjAnimAll(void *);
extern void jobjCheckDependAll(void *);
extern void PSMTXCopy(void *, void *);
typedef struct EVt { u8 pad[0x40]; void *f40; } EVt;
typedef struct EObj { EVt *vt; u8 pad4[0x10]; u32 f14; void *f18; u8 pad1C[0x68]; void *f84; } EObj;
typedef struct ESlot { u32 flags; u8 pad4[0xA4]; EObj *obj; void *link; } ESlot;
typedef struct EOwner { u32 flags; u8 pad4[0x2C]; void *f30; s32 count; ESlot *slots; } EOwner;

static inline s32 eobj_check(EObj *o) {
    s32 r;
    if (o == NULL) {
        __assert(&lbl_801FD918, 0x232, &lbl_801FD920);
    }
    r = 0;
    if (!(o->f14 & 0x800000) && (o->f14 & 0x40)) {
        r = 1;
    }
    return r;
}

extern char lbl_801FEE00, lbl_801FEE08;

static inline s32 eobj_check3(EObj *o) {
    s32 r;
    if (o == NULL) {
        __assert(&lbl_801FEE00, 0x232, &lbl_801FEE08);
    }
    r = 0;
    if (!(o->f14 & 0x800000) && (o->f14 & 0x40)) {
        r = 1;
    }
    return r;
}

extern f32 *lbl_801FF46C;
extern f32 *lbl_801FF46C;
void frameLoopBegin(void);
void frameLoopEnd(void);
u8 frameWait(void);
void frameDraw(void);
void frameInit(void);
void frameExit(void);
void *memset(void *, int, unsigned long);
void heapFree();
int heapAlloc();
s32 poolCreate(s32 arg0, s32 arg1);
void taskRunAll(void);
void taskRunLists(s32 a, s32 b);
s32 taskSendAll(s32 arg0);
void dbgMoveTo(s32 arg0, s32 arg1);
s32 dbgPrintf(const char *fmt, ...);
s32 dbgPrintfColor(s32 arg0, const char *fmt, ...);
void padUpdate(void);
void pauseInit(s32 arg0);
void pauseExit(void);
s32 pauseUpdate(void *arg);
extern void heapFree(void *, s32);
s32 assetFreeByFlags(u32 arg0, u32 arg1);
void *assetLoad(s32 arg0, s32 flags);

struct EOwner;
void *modelCreate(void *arg0, s32 arg1, s32 arg2);
void modelFreeTree(u32 arg0);
typedef struct Sub75D4 {
    u32 flags;
    u8 pad[0x70];
    f32 v[12];
} Sub75D4;
typedef struct Obj75D4 {
    u32 flags;
    u8 pad0[0x28];
    s32 unk2C;
    s32 unk30;
    s32 count;
    Sub75D4 *arr;
} Obj75D4;
void *modelCreate(void *, s32, s32);
extern void modelFreeTree(u32);
extern s32 fxViewAddControl(s32, void *, void *, void *, void *);
s32 modelAddChildren(s32 *arg0, s32 arg1);
s32 *modelGetChild(s32 *arg0, s32 arg1);
void modelUpdate(EOwner *p);
extern void PSMTXCopy(void *dst, void *src);
extern s32 gobjGetRenderPass(s32);
extern M2C_UNK GObj_InitUserData(void *, s32, void *, void *);
s32 modelAddAnim(void *a0, s32 arg1);
void modelReqAnim(void *arg0);
s32 txgLoad(s32 arg0, s32 arg1);
extern u8 lbl_801A8C74[];
extern s32 taskSendAll(s32);
extern void *memset(void *, int, u32);
s32 sprintf(char *s, const char *fmt, ...);
extern f32 PSVECMag(void *);
f32 PSVECMag(void *);
void PSVECScale(void *, void *, f32);
void HSD_CObjSetEyePosition(s32, f32 *);
void HSD_CObjSetInterest(s32, f32 *);
extern void *assetLoad(s32, s32);
extern u8 lbl_80200009;
extern u8 lbl_8020000A;
extern u8 lbl_8020000B;
extern void strcpy(void *, u32 *);
extern s32 txgLoad(s32, s32);
extern void mtxFromYDir(f32 *, f32 *);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(s32, s32);
extern void GXSetVtxAttrFmt(s32, s32, s32, s32, u8);
extern void GXSetNumTexGens(s32);
extern void GXSetTevOrder(s32, s32, s32, s32);
extern void GXSetNumTevStages(s32);
extern s32 *lbl_801FFFEC;
extern f32 lbl_80201300;
typedef struct PadEntry {
    u8 pad0[0x14];
    f32 unk14;
    f32 unk18;
    u8 pad1C[4];
    u32 unk20;
    u8 pad24[0x1C];
} PadEntry;

typedef struct FileMenu {
    char names[24][24];
    s32 depth;
    s32 cursor;
    f32 y;
    s32 count;
    s32 selected;
    s32 mode;
    char path[0x78];
} FileMenu;

static inline void str_join(char *dst, char *a, char *b) {
    extern void strcpy(void *, void *);
    extern void strcat(void *, void *);
    strcpy(dst, a);
    strcat(dst, b);
}

/* one joint of the model shown by the joint viewer */
typedef struct JointSlot {
    u32 flags;
    f32 rot[4];
    f32 trans[4];
    f32 axis[4];
    f32 quat[4];
    u8 pad44[0x60];
    s32 unkA4;
    u32 *obj;
    s32 unkAC;
    u32 *link;
} JointSlot;

typedef struct JointModel {
    u32 flags;
    u8 pad4[0x30];
    s32 count;
    JointSlot *slots;
} JointModel;

typedef struct JointViewer {
    JointModel *model;
    s32 unk4;
    s32 cursor;
    s32 joint;
    s32 kind;
    s32 y;
    f32 rot[4];
    f32 axis[4];
} JointViewer;

typedef struct JointViewerText {
    char pad0[0xA5C];
    char kinds[4][12];
} JointViewerText;

void vecFromPolarDeg(f32 *out, f32 x, f32 y) {
    s32 xi = (s32)(lbl_80201300 * x);
    s32 yi = (s32)(lbl_80201300 * y);
    s32 a = (xi + 2) >> 2;
    s32 b = (yi + 2) >> 2;
    f32 s = lbl_801FF46C[a & 0x3FFF];
    out[0] = -s * lbl_801FF46C[(b + 0x1000) & 0x3FFF];
    out[1] = lbl_801FF46C[(a + 0x1000) & 0x3FFF];
    out[2] = s * lbl_801FF46C[b & 0x3FFF];
}

void vecFromPolar(f32 *out, s32 x, s32 y) {
    s32 a = (x + 2) >> 2;
    s32 b = (y + 2) >> 2;
    f32 s = lbl_801FF46C[a & 0x3FFF];
    out[0] = -s * lbl_801FF46C[(b + 0x1000) & 0x3FFF];
    out[1] = lbl_801FF46C[(a + 0x1000) & 0x3FFF];
    out[2] = s * lbl_801FF46C[b & 0x3FFF];
}

void vecFromPolarX(f32 *out, s32 x, s32 y) {
    s32 a = (x + 2) >> 2;
    f32 s = lbl_801FF46C[a & 0x3FFF];
    s32 b;
    out[0] = lbl_801FF46C[(a + 0x1000) & 0x3FFF];
    b = (y + 2) >> 2;
    out[1] = s * lbl_801FF46C[b & 0x3FFF];
    out[2] = -s * lbl_801FF46C[(b + 0x1000) & 0x3FFF];
}

void vec2Lerp(void *arg0, void *arg1, void *arg2, f32 farg0) {
    extern f32 lbl_80201318;
    f32 temp_f3;

    temp_f3 = lbl_80201318 - farg0;
    M2C_FIELD(arg0, f32 *, 0) = (f32) ((farg0 * M2C_FIELD(arg1, f32 *, 0)) + (temp_f3 * M2C_FIELD(arg2, f32 *, 0)));
    M2C_FIELD(arg0, f32 *, 4) = (f32) ((farg0 * M2C_FIELD(arg1, f32 *, 4)) + (temp_f3 * M2C_FIELD(arg2, f32 *, 4)));
}

void mtxFromYAxis(f32 *out, f32 *in) {
    f32 y[3], x[3], z[3];
    f32 len;

    y[0] = in[0];
    y[1] = in[1];
    y[2] = in[2];
    if (fabs_bits(y[1]) > 0.9f) {
        x[0] = 1.0f;
        x[2] = x[1] = 0.0f;
    } else {
        x[0] = 0.0f;
        x[1] = 1.0f;
        x[2] = 0.0f;
    }
    cross_C5500((V3C5500 *)x, (V3C5500 *)y, (V3C5500 *)x);
    len = PSVECMag(x);
    if (0.0f != len) {
        len = 1.0f / len;
        x[0] *= len;
        x[1] *= len;
        x[2] *= len;
    }
    cross_C5500((V3C5500 *)x, (V3C5500 *)y, (V3C5500 *)z);
    len = PSVECMag(z);
    if (0.0f != len) {
        len = 1.0f / len;
        z[0] *= len;
        z[1] *= len;
        z[2] *= len;
    }
    out[0] = x[0];
    out[4] = x[1];
    out[8] = x[2];
    out[1] = y[0];
    out[5] = y[1];
    out[9] = y[2];
    out[2] = z[0];
    out[6] = z[1];
    out[10] = z[2];
}

void mtxFromYDir(f32 *arg0, f32 *arg1) {
    extern f32 PSVECMag(void *);
    extern f32 lbl_80201304;
    extern f32 lbl_80201318;
    extern f32 lbl_8020131C;
    V3C5500 c, a, b;
    V3C5500 *pc = &c;
    f32 len;

    len = PSVECMag(arg1);
    if (lbl_80201304 != len) {
        len = lbl_80201318 / len;
        pc->x = arg1[0] * len;
        pc->y = arg1[1] * len;
        pc->z = arg1[2] * len;
    }
    if (fabs_bits(pc->y) > lbl_8020131C) {
        a.x = lbl_80201318;
        a.z = a.y = lbl_80201304;
    } else {
        a.x = lbl_80201304;
        a.y = lbl_80201318;
        a.z = lbl_80201304;
    }
    cross_C5500(&a, pc, &a);
    len = PSVECMag(&a);
    if (lbl_80201304 != len) {
        len = lbl_80201318 / len;
        a.x *= len;
        a.y *= len;
        a.z *= len;
    }
    cross_C5500(&a, pc, &b);
    len = PSVECMag(&b);
    if (lbl_80201304 != len) {
        len = lbl_80201318 / len;
        b.x *= len;
        b.y *= len;
        b.z *= len;
    }
    arg0[0] = a.x;
    arg0[4] = a.y;
    arg0[8] = a.z;
    arg0[1] = pc->x;
    arg0[5] = pc->y;
    arg0[9] = pc->z;
    arg0[2] = b.x;
    arg0[6] = b.y;
    arg0[10] = b.z;
}

void mtxFromAxisDir(f32 *arg0, s32 arg1, f32 *arg2) {
    extern f32 PSVECMag(void *);
    V3C5500 a, b, c;
    f32 *pa = (f32 *)&a;
    V3C5500 *pb = &b;
    f32 len;
    pa[0] = arg2[0];
    pa[1] = arg2[1];
    pa[2] = arg2[2];
    if (fabs_bits(a.y) > 0.9f) {
        b.x = 1.0f;
        b.z = b.y = 0.0f;
    } else {
        b.x = 0.0f;
        b.y = 1.0f;
        b.z = 0.0f;
    }
    cross_C5500(pb, &a, pb);
    len = PSVECMag(&b);
    if (0.0f != len) {
        len = 1.0f / len;
        b.x *= len;
        b.y *= len;
        b.z *= len;
    }
    cross_C5500(pb, &a, &c);
    len = PSVECMag(&c);
    if (0.0f != len) {
        len = 1.0f / len;
        c.x *= len;
        c.y *= len;
        c.z *= len;
    }
    if (arg1 == 0) {
        c.x = -c.x;
        c.y = -c.y;
        c.z = -c.z;
        arg0[0] = a.x;
        arg0[4] = a.y;
        arg0[8] = a.z;
        arg0[1] = b.x;
        arg0[5] = b.y;
        arg0[9] = b.z;
        arg0[2] = c.x;
        arg0[6] = c.y;
        arg0[10] = c.z;
    } else if (arg1 == 1) {
        arg0[0] = b.x;
        arg0[4] = b.y;
        arg0[8] = b.z;
        arg0[1] = a.x;
        arg0[5] = a.y;
        arg0[9] = a.z;
        arg0[2] = c.x;
        arg0[6] = c.y;
        arg0[10] = c.z;
    } else {
        arg0[0] = c.x;
        arg0[4] = c.y;
        arg0[8] = c.z;
        arg0[1] = b.x;
        arg0[5] = b.y;
        arg0[9] = b.z;
        arg0[2] = a.x;
        arg0[6] = a.y;
        arg0[10] = a.z;
    }
}

s32 modelGetMappedJointMtx(void *arg0, F7Src *arg1, s32 arg2) {
    s16 *p;
    if (*(u32 *)arg0 & 4) {
        p = *(s16 **)((char *)arg0 + 0x28);
    } else {
        p = *(s16 **)((char *)arg0 + 0x24);
    }
    if (arg2 < p[0]) {
        arg2 = p[arg2 + 1];
    }
    return (s32)arg1->recs[arg2].p + 0x44;
}

s32 modelGetMappedPart(void *arg0, F7Src *arg1, s32 arg2) {
    s16 *p;
    if (*(u32 *)arg0 & 4) {
        p = *(s16 **)((char *)arg0 + 0x28);
    } else {
        p = *(s16 **)((char *)arg0 + 0x24);
    }
    if (arg2 < p[0]) {
        arg2 = p[arg2 + 1];
    }
    return (s32)arg1->recs[arg2].p;
}

void jobjSetupDirtyMtxWalk(EObj *o) {
    s32 pad[2];
    if (o != NULL) {
        if (eobj_check3(o)) {
            HSD_JObjSetupMatrixSub(o);
        }
    }
}

void modelAnimJoints(EOwner *, s32);
void modelSetupMtx(EOwner *p) {
    s32 off, i;
    EObj *o;
    ESlot *s;
    modelAnimJoints(p, 0);
    if (lbl_801AA1F8[0] == 0 || !(p->flags & 0x08000000)) {
        if (p->flags & 0x20) {
            HSD_JObjWalkTree(p->f30, jobjSetupDirtyMtxWalk, 0);
        } else if (p->flags & 0x10) {
            i = 0;
            off = 0;
            for (; i < p->count; i++) {
                o = *(EObj **)((char *)p->slots + off + 0xA8);
                if (o != NULL) {
                    if (o != NULL) {
                        if (eobj_check3(o)) {
                            HSD_JObjSetupMatrixSub(o);
                        }
                    }
                }
                off += 0xB4;
            }
        }
    }
    if (p->slots != NULL) {
        s = p->slots;
        if (*(void **)((char *)s + 0xA8) != NULL) {
            PSMTXCopy(*(char **)((char *)s + 0xA8) + 0x44, (char *)p + 0x6C);
        }
    }
}

void modelAnimJoints(EOwner *p, s32 arg1) {
    s32 off, i;
    ESlot *s;
    EObj *o;
    if (lbl_801AA1F8[0] == 0 || !(p->flags & 0x08000000)) {
        i = 0;
        off = 0;
        for (; i < p->count; i++) {
            s = (ESlot *)((char *)p->slots + off);
            o = s->obj;
            if (o != NULL) {
                if (!(s->flags & 2) && (s->flags & 0x1C0)) {
                    s->flags &= ~0x1C0;
                    if (o != NULL) {
                        if (!eobj_check3(o)) {
                            HSD_JObjSetMtxDirtySub(o);
                        }
                    }
                }
            }
            off += 0xB4;
        }
    }
    if (lbl_801AA1F8[0] == 0 || !(p->flags & 0x10000000)) {
        if (p->flags & 0x40) {
            HSD_JObjAnimAll(p->f30);
        } else {
            jobjCheckDependAll(p->f30);
        }
    }
}

s32 fxViewRun() {
    extern void frameLoopBegin(void);
    extern void frameLoopEnd(void);
    extern void frameWait(void);
    extern void frameDraw(void);
    extern void frameInit(s32);
    extern void frameExit(void);
    extern void taskRunAll(void);
    extern void taskRunLists(s32, s32);
    extern void taskSendAll(s32);
    extern void padUpdate(void);
    extern void pauseInit(s32);
    extern void pauseExit(void);
    extern s32 pauseUpdate(void *);
    extern void assetFreeByFlags(s32, s32);
    extern void fxViewInit(void);
    extern void fxViewFree(void);
    extern void fxInit(void);
    extern void fxExit(void);
    extern u8 HSD_PadGetRawQueueCount(void);
    extern void HSD_GObj_RunProcs(void);
    u8 *g;
    s32 *cnt;
    s32 *res;
    s32 neg;

    fxInit();
    pauseInit(0);
    frameInit(0);
    frameLoopBegin();
    fxViewInit();
    g = lbl_801A8D78;
    res = (s32 *)(g + 0x4C);
    *res = 0;
    *(s32 *)(g + 0x50) = 0;
    cnt = (s32 *)(g + 0x3C);
    while (*res >= 0) {
        *cnt = HSD_PadGetRawQueueCount();
        neg = -1;
        while ((u32)*cnt != 0) {
            padUpdate();
            if (pauseUpdate(lbl_801A8C34) < 0) {
                taskSendAll(1);
                *res = neg;
            }
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            *cnt = *cnt - 1;
        }
        frameWait();
        *cnt = 0;
        padUpdate();
        if (pauseUpdate(lbl_801A8C34) < 0) {
            taskSendAll(1);
            *res = -1;
        }
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        frameDraw();
    }
    fxViewFree();
    taskRunAll();
    frameLoopEnd();
    frameExit();
    pauseExit();
    fxExit();
    assetFreeByFlags(0xFF, 0x10000);
    return *res;
}

extern void fxViewControlInit(void);
extern void fxViewCamCreate(void);
extern void fxViewLightCreate(void);
extern void fxViewStageCreate(void);
extern void fxViewToolsCreate(void);
extern void psSetCamera(int);
void fxViewInit(void) {
    fxViewControlInit();
    fxViewCamCreate();
    fxViewLightCreate();
    fxViewStageCreate();
    fxViewToolsCreate();
}

void fxViewFree(void) {
    u8 *p;
    void *q;
    s32 pad[6];
    while ((q = (void *)lbl_801FFFEC[0x28 / 4]) != 0) {
        HSD_GObjFree(q);
    }
    while ((p = (u8 *)lbl_801FFFEC[0x2C / 4]) != 0) {
        psSetCamera(0);
        p[6] = 0xFF;
        HSD_GObjFree(p);
    }
    while ((q = (void *)lbl_801FFFEC[0x30 / 4]) != 0) {
        HSD_GObjFree(q);
    }
    while ((q = (void *)lbl_801FFFEC[0x34 / 4]) != 0) {
        HSD_GObjFree(q);
    }
    while ((q = (void *)lbl_801FFFEC[0x38 / 4]) != 0) {
        HSD_GObjFree(q);
    }
    while ((q = (void *)lbl_801FFFEC[0x40 / 4]) != 0) {
        HSD_GObjFree(q);
    }
}

/* sysdolphin scene descriptors, as the exporter writes them */
typedef struct HSD_VtxDescList {
    s32 attr;
    s32 attr_type;
    s32 comp_cnt;
    s32 comp_type;
    u8 frac;
    u16 stride;
    void *vertex;
} HSD_VtxDescList;

typedef struct HSD_Material {
    u8 ambient[4];
    u8 diffuse[4];
    u8 specular[4];
    f32 alpha;
    f32 shininess;
} HSD_Material;

typedef struct HSD_MObjDesc {
    char *class_name;
    u32 rendermode;
    void *texdesc;
    HSD_Material *mat;
    void *renderdesc;
    void *pedesc;
} HSD_MObjDesc;

typedef struct HSD_PObjDesc {
    char *class_name;
    struct HSD_PObjDesc *next;
    HSD_VtxDescList *verts;
    u16 flags;
    u16 n_display;
    u8 *display;
    void *u;
} HSD_PObjDesc;

typedef struct HSD_DObjDesc {
    char *class_name;
    struct HSD_DObjDesc *next;
    HSD_MObjDesc *mobjdesc;
    HSD_PObjDesc *pobjdesc;
} HSD_DObjDesc;

typedef struct HSD_JObjDesc {
    char *class_name;
    u32 flags;
    struct HSD_JObjDesc *child;
    struct HSD_JObjDesc *next;
    HSD_DObjDesc *dobjdesc;
    f32 rotation[3];
    f32 scale[3];
    f32 position[3];
    void *mtx;
    void *robjdesc;
} HSD_JObjDesc;

typedef struct HSD_WObjDesc {
    char *class_name;
    f32 pos[3];
    void *robjdesc;
} HSD_WObjDesc;

typedef struct HSD_CObjDesc {
    char *class_name;
    u16 flags;
    u16 projection_type;
    u16 viewport[4];
    u16 scissor[4];
    HSD_WObjDesc *eye;
    HSD_WObjDesc *interest;
    f32 roll;
    f32 *up;
    f32 near;
    f32 far;
    f32 fov;
    f32 aspect;
} HSD_CObjDesc;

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

extern HSD_JObjDesc lbl_80199228, lbl_80199268, lbl_801992A8, lbl_801992E8, lbl_80199328;
extern HSD_JObjDesc lbl_801996C8, lbl_80199708, lbl_80199748;

/* model 1: six triangles on six joints */
s16 lbl_80198EC0_pos[11][3] ATTRIBUTE_ALIGN(32) = {
    {-40, 20, 0}, {40, 20, 0}, {0, -80, 0}, {-40, 80, 0}, {40, 80, 0}, {0, -40, 0},
    {-20, 40, 0}, {20, 40, 0}, {0, -20, 0}, {-20, 20, 0}, {20, 20, 0},
};
u8 lbl_80198F20[4][4] ATTRIBUTE_ALIGN(32) = {
    {255, 0, 0, 255}, {0, 255, 0, 255}, {0, 0, 255, 255}, {255, 0, 255, 255},
};
HSD_Material lbl_80198F30 = {{128, 128, 128, 255}, {179, 179, 179, 255}, {255, 255, 255, 255}, 1.0f, 50.0f};
HSD_MObjDesc lbl_80198F44 = {NULL, 2, NULL, &lbl_80198F30, NULL, NULL};
HSD_VtxDescList lbl_80198F5C[3] = {
    {9, 2, 1, 3, 4, 6, lbl_80198EC0_pos},
    {11, 2, 1, 5, 0, 4, lbl_80198F20},
    {255, 2, 0, 4, 0, 0, NULL},
};
u8 lbl_80198FC0[32] ATTRIBUTE_ALIGN(32) = {0x90, 0, 3, 8, 0, 0, 0, 1, 0};
HSD_PObjDesc lbl_80198FE0 = {NULL, NULL, lbl_80198F5C, 0x8000, 1, lbl_80198FC0, NULL};
HSD_DObjDesc lbl_80198FF8 = {NULL, NULL, &lbl_80198F44, &lbl_80198FE0};
u8 lbl_80199020[32] ATTRIBUTE_ALIGN(32) = {0x90, 0, 3, 2, 1, 3, 1, 4, 1};
HSD_PObjDesc lbl_80199040 = {NULL, NULL, lbl_80198F5C, 0x8000, 1, lbl_80199020, NULL};
HSD_DObjDesc lbl_80199058 = {NULL, NULL, &lbl_80198F44, &lbl_80199040};
u8 lbl_80199080[32] ATTRIBUTE_ALIGN(32) = {0x90, 0, 3, 5, 2, 6, 2, 7, 2};
HSD_PObjDesc lbl_801990A0 = {NULL, NULL, lbl_80198F5C, 0x8000, 1, lbl_80199080, NULL};
HSD_DObjDesc lbl_801990B8 = {NULL, NULL, &lbl_80198F44, &lbl_801990A0};
u8 lbl_801990E0[32] ATTRIBUTE_ALIGN(32) = {0x90, 0, 3, 8, 3, 9, 3, 10, 3};
HSD_PObjDesc lbl_80199100 = {NULL, NULL, lbl_80198F5C, 0x8000, 1, lbl_801990E0, NULL};
HSD_DObjDesc lbl_80199118 = {NULL, NULL, &lbl_80198F44, &lbl_80199100};
u8 lbl_80199140[32] ATTRIBUTE_ALIGN(32) = {0x90, 0, 3, 5, 2, 6, 2, 7, 2};
HSD_PObjDesc lbl_80199160 = {NULL, NULL, lbl_80198F5C, 0x8000, 1, lbl_80199140, NULL};
HSD_DObjDesc lbl_80199178 = {NULL, NULL, &lbl_80198F44, &lbl_80199160};
u8 lbl_801991A0[32] ATTRIBUTE_ALIGN(32) = {0x90, 0, 3, 8, 3, 9, 3, 10, 3};
HSD_PObjDesc lbl_801991C0 = {NULL, NULL, lbl_80198F5C, 0x8000, 1, lbl_801991A0, NULL};
HSD_DObjDesc lbl_801991D8 = {NULL, NULL, &lbl_80198F44, &lbl_801991C0};
HSD_JObjDesc lbl_801991E8 = {
    NULL, 0x10040000, &lbl_80199228, NULL, &lbl_80198FF8, {0, 0, 0}, {1, 1, 1}, {0, 6, 0}, NULL, NULL,
};
HSD_JObjDesc lbl_80199228 = {
    NULL, 0x10040000, &lbl_80199268, NULL, &lbl_80199058, {0, 0, 0}, {1, 1, 1}, {0, -6.25f, 0}, NULL, NULL,
};
HSD_JObjDesc lbl_80199268 = {
    NULL, 0x10040000, &lbl_801992A8, &lbl_801992E8, &lbl_801990B8, {0, 0, 0}, {1, 1, 1}, {4, 2.5f, 0}, NULL, NULL,
};
HSD_JObjDesc lbl_801992A8 = {
    NULL, 0x40000, NULL, NULL, &lbl_80199118, {0, 0, 0}, {1, 1, 1}, {0, -3.5f, 0}, NULL, NULL,
};
HSD_JObjDesc lbl_801992E8 = {
    NULL, 0x10040000, &lbl_80199328, NULL, &lbl_80199178, {0, 0, 0}, {1, 1, 1}, {-4, 2.5f, 0}, NULL, NULL,
};
HSD_JObjDesc lbl_80199328 = {
    NULL, 0x40000, NULL, NULL, &lbl_801991D8, {0, 0, 0}, {1, 1, 1}, {0, -3.5f, 0}, NULL, NULL,
};

/* model 2: four triangles on four joints */
f32 lbl_80199380[9][3] ATTRIBUTE_ALIGN(32) = {
    {0, -2, 0}, {-3, 2, 0}, {3, 2, 0}, {0, -7, 0}, {-3, 8, 0}, {3, 8, 0}, {-0.25f, -7.5f, 0}, {-1, 0, 0}, {1, 0, 0},
};
u8 lbl_80199400[3][4] ATTRIBUTE_ALIGN(32) = {{0, 0, 255, 255}, {255, 0, 0, 255}, {0, 255, 0, 255}};
HSD_Material lbl_8019940C = {{128, 128, 128, 255}, {179, 179, 179, 255}, {255, 255, 255, 255}, 1.0f, 50.0f};
HSD_MObjDesc lbl_80199420 = {NULL, 2, NULL, &lbl_8019940C, NULL, NULL};
HSD_Material lbl_80199438 = {{128, 128, 128, 255}, {179, 179, 179, 255}, {255, 255, 255, 255}, 1.0f, 50.0f};
HSD_MObjDesc lbl_8019944C = {NULL, 2, NULL, &lbl_80199438, NULL, NULL};
HSD_Material lbl_80199464 = {{128, 128, 128, 255}, {179, 179, 179, 255}, {255, 255, 255, 255}, 1.0f, 50.0f};
HSD_MObjDesc lbl_80199478 = {NULL, 2, NULL, &lbl_80199464, NULL, NULL};
HSD_Material lbl_80199490 = {{128, 128, 128, 255}, {179, 179, 179, 255}, {255, 255, 255, 255}, 1.0f, 50.0f};
HSD_MObjDesc lbl_801994A4 = {NULL, 2, NULL, &lbl_80199490, NULL, NULL};
HSD_VtxDescList lbl_801994BC[3] = {
    {9, 3, 1, 4, 0, 12, lbl_80199380},
    {11, 3, 1, 5, 0, 4, lbl_80199400},
    {255, 2, 0, 4, 0, 0, NULL},
};
u8 lbl_80199520[32] ATTRIBUTE_ALIGN(32) = {0x90, 0, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0};
HSD_PObjDesc lbl_80199540 = {NULL, NULL, lbl_801994BC, 0x8000, 1, lbl_80199520, NULL};
HSD_DObjDesc lbl_80199558 = {NULL, NULL, &lbl_80199420, &lbl_80199540};
u8 lbl_80199580[32] ATTRIBUTE_ALIGN(32) = {0x90, 0, 3, 0, 3, 0, 1, 0, 4, 0, 1, 0, 5, 0, 1};
HSD_PObjDesc lbl_801995A0 = {NULL, NULL, lbl_801994BC, 0x8000, 1, lbl_80199580, NULL};
HSD_DObjDesc lbl_801995B8 = {NULL, NULL, &lbl_8019944C, &lbl_801995A0};
u8 lbl_801995E0[32] ATTRIBUTE_ALIGN(32) = {0x90, 0, 3, 0, 6, 0, 2, 0, 7, 0, 2, 0, 8, 0, 2};
HSD_PObjDesc lbl_80199600 = {NULL, NULL, lbl_801994BC, 0x8000, 1, lbl_801995E0, NULL};
HSD_DObjDesc lbl_80199618 = {NULL, NULL, &lbl_80199478, &lbl_80199600};
u8 lbl_80199640[32] ATTRIBUTE_ALIGN(32) = {0x90, 0, 3, 0, 6, 0, 2, 0, 7, 0, 2, 0, 8, 0, 2};
HSD_PObjDesc lbl_80199660 = {NULL, NULL, lbl_801994BC, 0x8000, 1, lbl_80199640, NULL};
HSD_DObjDesc lbl_80199678 = {NULL, NULL, &lbl_801994A4, &lbl_80199660};
HSD_JObjDesc lbl_80199688 = {
    NULL, 0x10040000, &lbl_801996C8, NULL, &lbl_80199558, {0, 0, 0}, {1, 1, 1}, {0, 0, 0}, NULL, NULL,
};
HSD_JObjDesc lbl_801996C8 = {
    NULL, 0x10040000, &lbl_80199708, NULL, &lbl_801995B8, {0, 0, 0}, {1, 1, 1}, {0, -10, 0}, NULL, NULL,
};
HSD_JObjDesc lbl_80199708 = {
    NULL, 0x40000, NULL, &lbl_80199748, &lbl_80199618, {0, -0.0f, -0.523599f}, {1, 1, 1}, {-3.75f, 7.5f, 0}, NULL, NULL,
};
HSD_JObjDesc lbl_80199748 = {
    NULL, 0x40000, NULL, NULL, &lbl_80199678, {-0.0f, -0.0f, 0.523599f}, {1, 1, 1}, {3.75f, 7.5f, 0}, NULL, NULL,
};

HSD_WObjDesc lbl_80199788 = {NULL, {0, 0, 0}, NULL};
HSD_WObjDesc lbl_8019979C = {NULL, {0, 0, 0}, NULL};
HSD_CObjDesc lbl_801997B0 = {
    NULL, 0, 1, {0, 640, 0, 480}, {0, 640, 0, 480}, &lbl_80199788, &lbl_8019979C, 0, NULL,
    0.1f, 32768.0f, 30.0f, 1.33f,
};

extern char lbl_801FEE10;
extern f32 cos(f32);
extern f32 sin(f32);
extern f32 lbl_80201304, lbl_80201308, lbl_80201320, lbl_80201324;
extern void fxViewCamUpdate(u8 *), fxViewDrawTarget(void);
extern void fxViewCamGXProc(void *);
extern void fxViewCamFree(s32);
void fxViewCamCreate(void) {
    f32 v[3];
    char *o;
    char *p;
    int r;
    o = (char *)GObj_Create(0xC, 0xB, 0);
    r = HSD_CObjLoadDesc((s32)&lbl_801997B0);
    gobjSetObj((s32)o, lbl_8020000B, r);
    GObj_SetupGXLinkMax(o, fxViewCamGXProc, 0);
    p = (char *)heapAlloc(lbl_801A8760, 0x2C);
    memset(p, 0, 0x2C);
    GObj_InitUserData(o, 4, fxViewCamFree, p);
    fxViewAddControl(1, &lbl_801FEE10, o, fxViewCamUpdate, 0);
    *(int *)(o + 0x24) = 0x40107C00;
    *(int *)(o + 0x20) = 0;
    *(f32 *)(p + 8) = lbl_80201304;
    *(f32 *)(p + 0xC) = lbl_80201320;
    *(f32 *)(p + 0x10) = lbl_80201324;
    v[0] = cos(lbl_80201308 * *(f32 *)(p + 8)) * cos(lbl_80201308 * *(f32 *)(p + 0xC));
    v[1] = sin(lbl_80201308 * *(f32 *)(p + 8));
    v[2] = cos(lbl_80201308 * *(f32 *)(p + 8)) * sin(lbl_80201308 * *(f32 *)(p + 0xC));
    PSVECScale(v, v, *(f32 *)(p + 0x10));
    PSVECAdd(p + 0x20, v, p + 0x14);
    HSD_CObjSetEyePosition(r, (f32 *)(p + 0x14));
    HSD_CObjSetInterest(r, (f32 *)(p + 0x20));
    GObj_SetupGXLink(GObj_Create(0xC, 0xB, 0), fxViewDrawTarget, 0xC, 0);
    psSetCamera(r);
}

void fxViewCamUpdate(u8 *arg0) {
    extern s32 lbl_801FEE18, lbl_801FEE1C, lbl_801FEE20, lbl_801FEE24, lbl_801FEE28, lbl_801FEE2C;
    extern f32 lbl_80201304, lbl_80201308, lbl_80201318, lbl_80201328, lbl_8020132C, lbl_80201330;
    extern f64 lbl_80201338;
    extern f32 lbl_80201340;
    extern f64 lbl_80201348;
    extern f32 lbl_80201350, lbl_80201354;
    extern f64 lbl_80201358;
    extern f32 lbl_80201360, lbl_80201364, lbl_80201368, lbl_8020136C;
    extern f64 pow(f32, f64);
    extern f32 cos(f32);
    extern f32 sin(f32);
    extern void PSVECScale(void *, void *, f32);
    extern void PSVECAdd(void *, void *, void *);
    extern void HSD_CObjSetEyePosition(s32, void *);
    extern void HSD_CObjSetInterest(s32, void *);
    extern void dbgMoveTo(s32, s32);
    f32 v[3];
    f32 pad[5];
    f32 speed;
    s32 cobj = *(s32 *)(arg0 + 0x28);
    DebugCam *cam = gobj_get_user_data(arg0);
    speed = lbl_80201318;
    if (PAD0.held & 0x100) {
        speed = lbl_80201328;
    }
    if (PAD0.held & 0x200) {
        speed *= lbl_8020132C;
    }
    if (PAD0.trigL > lbl_80201304) {
        cam->dist += lbl_80201330 * speed * pow(PAD0.trigL, (f64)lbl_801FEE18);
    }
    if (PAD0.trigR > lbl_80201304) {
        cam->dist -= lbl_80201330 * speed * pow(PAD0.trigR, (f64)lbl_801FEE1C);
    }
    if (cam->dist > lbl_80201338) {
        cam->dist = lbl_80201340;
    }
    if (cam->dist < lbl_80201348) {
        cam->dist = lbl_80201350;
    }
    if (PAD0.stickX > lbl_80201354) {
        cam->yaw -= speed * __fabsf((f32)(lbl_80201358 * pow(PAD0.stickX, (f64)lbl_801FEE20)));
    }
    if (PAD0.stickX < lbl_80201360) {
        cam->yaw += speed * __fabsf((f32)(lbl_80201358 * pow(PAD0.stickX, (f64)lbl_801FEE24)));
    }
    if (PAD0.stickY > lbl_80201354) {
        cam->pitch += speed * __fabsf((f32)(lbl_80201358 * pow(PAD0.stickY, (f64)lbl_801FEE28)));
    }
    if (PAD0.stickY < lbl_80201360) {
        cam->pitch -= speed * __fabsf((f32)(lbl_80201358 * pow(PAD0.stickY, (f64)lbl_801FEE2C)));
    }
    if (cam->pitch < lbl_80201364) {
        cam->pitch += lbl_80201368;
    }
    if (cam->pitch > lbl_8020136C) {
        cam->pitch -= lbl_80201368;
    }
    if (cam->yaw < lbl_80201364) {
        cam->yaw += lbl_80201368;
    }
    if (cam->yaw > lbl_8020136C) {
        cam->yaw -= lbl_80201368;
    }
    if (PAD0.held & 0x100) {
        v[0] = cos(lbl_80201308 * cam->pitch) * cos(lbl_80201308 * (lbl_8020136C + cam->yaw));
        v[1] = sin(lbl_80201308 * (lbl_8020136C + cam->pitch));
        v[2] = cos(lbl_80201308 * cam->pitch) * sin(lbl_80201308 * (lbl_8020136C + cam->yaw));
        PSVECScale(v, v, cam->dist);
        PSVECAdd(cam->eye, v, cam->interest);
    } else {
        v[0] = cos(lbl_80201308 * cam->pitch) * cos(lbl_80201308 * cam->yaw);
        v[1] = sin(lbl_80201308 * cam->pitch);
        v[2] = cos(lbl_80201308 * cam->pitch) * sin(lbl_80201308 * cam->yaw);
        PSVECScale(v, v, cam->dist);
        PSVECAdd(cam->interest, v, cam->eye);
    }
    HSD_CObjSetEyePosition(cobj, cam->eye);
    HSD_CObjSetInterest(cobj, cam->interest);
    dbgMoveTo(0x14, 0x24);
}

void fxViewCamGXProc(void *arg0) {
    M2C_UNK parDraw(void *);
    M2C_UNK HSD_StateInvalidate(M2C_UNK);
    s32 HSD_CObjSetCurrent(s32);
    M2C_UNK HSD_CObjEndCurrent();
    M2C_UNK gobjRunGXLinks(void *, M2C_UNK);
    s32 temp_r31;
    s32 pad[2];

    temp_r31 = *(s32 *)((u8 *)arg0 + 0x28);
    HSD_StateInvalidate(-1);
    if (HSD_CObjSetCurrent(temp_r31) != 0) {
        gobjRunGXLinks(arg0, 7);
        HSD_CObjEndCurrent();
        parDraw(arg0);
    }
}

extern s32 lbl_801FEE30;
extern f32 lbl_80201370;

static inline f32 *cobj_get_interest(s32 cobj) {
    return *(f32 **)(cobj + 0x28);
}

void fxViewDrawTarget(void) {
    s32 m[12];
    s32 a[2];
    s32 obj = HSD_CObjGetCurrent();
    f32 *p, *q;

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 1, 1, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 1, 0, 2);
    a[0] = lbl_801FEE30;
    GXSetChanAmbColor(4, a);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(0, 4);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetZMode(0, 7, 0);
    GXSetBlendMode(1, 4, 6, 5);
    HSD_CObjGetViewingMtx(obj, m);
    GXLoadPosMtxImm(m, 0);
    GXSetCurrentMtx(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetLineWidth(0xC, 0);
    GXBegin(0xA8, 0, 6);
    p = cobj_get_interest(obj);
    GXPosition3f32(p[3] - lbl_80201370, p[4], p[5]);
    GXColor4u8(255, 0, 0, 32);
    GXPosition3f32(p[3] + lbl_80201370, p[4], p[5]);
    GXColor4u8(255, 0, 0, 255);
    GXPosition3f32(p[3], p[4] - lbl_80201370, p[5]);
    GXColor4u8(0, 255, 0, 32);
    GXPosition3f32(p[3], p[4] + lbl_80201370, p[5]);
    GXColor4u8(0, 255, 0, 255);
    GXPosition3f32(p[3], p[4], p[5] - lbl_80201370);
    GXColor4u8(0, 0, 255, 32);
    GXPosition3f32(p[3], p[4], p[5] + lbl_80201370);
    GXColor4u8(0, 0, 255, 255);
    GXSetPointSize(0xC, 0);
    GXBegin(0xB8, 0, 3);
    q = cobj_get_interest(obj);
    GXPosition3f32(q[3] + lbl_80201370, q[4], q[5]);
    GXColor4u8(255, 160, 160, 255);
    GXPosition3f32(q[3], q[4] + lbl_80201370, q[5]);
    GXColor4u8(160, 255, 160, 255);
    GXPosition3f32(q[3], q[4], q[5] + lbl_80201370);
    GXColor4u8(160, 160, 255, 255);
    HSD_StateInvalidate(-1);
}

void fxViewCamFree(s32 arg0) {
    extern char lbl_801A8760[];
    void heapFree(void *, s32);
    heapFree(lbl_801A8760, arg0);
}

extern f32 lbl_801FEE34;
HSD_WObjDesc lbl_801997E8 = {NULL, {200, 200, 200}, NULL};
HSD_WObjDesc lbl_801997FC = {NULL, {0, 0, 0}, NULL};
HSD_LObjDesc lbl_80199810 = {
    NULL, NULL, 13, 0, {255, 255, 255, 255}, &lbl_801997E8, &lbl_801997FC, &lbl_801FEE34,
};
HSD_LObjDesc lbl_8019982C = {NULL, &lbl_80199810, 0, 0, {40, 40, 40, 255}, NULL, NULL, NULL};

void fxViewLightCreate(void) {
    extern u8 lbl_8020000A;
    void *GObj_Create(s32, s32, s32);
    s32 HSD_LObjLoadDesc(void *);
    void gobjSetObj(void *, u8, s32);
    void GObj_SetupGXLink(void *, void *, s32, s32);
    void HSD_LObjSetCurrentAll(s32);
    void HSD_GObj_LObjCallback();
    void *a;
    s32 n;
    a = GObj_Create(0xD, 0xC, 0);
    n = HSD_LObjLoadDesc(&lbl_8019982C);
    gobjSetObj(a, lbl_8020000A, n);
    GObj_SetupGXLink(a, HSD_GObj_LObjCallback, 0xA, 0);
    HSD_LObjSetCurrentAll(n);
}

void fxViewStageCreate(void) {
    M2C_UNK fxViewGridCreate();
    fxViewGridCreate();
}

void fxViewGridCreate(void) {
    void *GObj_Create(s32, s32, s32);
    void GObj_SetupGXLink(void *, void *, s32, s32);
    void fxViewGridDraw();
    void *a = GObj_Create(0xE, 0xD, 0);
    GObj_SetupGXLink(a, fxViewGridDraw, 0xB, 0);
}

void fxViewGridDraw(void) {
    M2C_UNK GXSetTevOp(M2C_UNK, M2C_UNK);
    M2C_UNK GXLoadPosMtxImm(f32 (*)[4], M2C_UNK);
    M2C_UNK GXSetCurrentMtx(M2C_UNK);
    M2C_UNK HSD_CObjGetViewingMtx(M2C_UNK, f32 (*)[4]);
    M2C_UNK HSD_CObjGetCurrent();
    M2C_UNK GXSetBlendMode(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXSetZMode(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK HSD_StateInvalidate(M2C_UNK);
    f32 mtx[3][4];
    V3C5500 b, a;
    V3C5500 *pa = &a;
    V3C5500 *pb = &b;
    s32 lines;
    u8 grey;
    s32 i;

    GXSetZMode(1, 1, 1);
    GXSetBlendMode(0, 0, 0, 0);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(0, 4);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetCurrentMtx(0);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), mtx);
    GXLoadPosMtxImm(mtx, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxAttrFmt(0, 9, 1, 1, 0);
    GXSetVtxAttrFmt(0, 0xB, 0, 1, 0);
    GXSetLineWidth(6, 0);
    GXBegin(0xA8, 0, 0x54);
    pa->x = pb->x = -50.0f;
    pa->y = pb->y = 0.0f;
    pa->z = pb->z = -50.0f;
    grey = 0x80;
    lines = 21;
    for (i = 0; i < lines; i++) {
        GXPosition3s8(pb->x, pb->y, pb->z);
        GXColor3u8(grey, grey, grey);
        GXPosition3s8(100.0 + pb->x, pb->y, pb->z);
        GXColor3u8(grey, grey, grey);
        GXPosition3s8(a.x, pa->y, pa->z);
        GXColor3u8(grey, grey, grey);
        GXPosition3s8(a.x, pa->y, 100.0 + pa->z);
        GXColor3u8(grey, grey, grey);
        pb->z += 5.0;
        pa->x += 5.0;
    }
    HSD_StateInvalidate(-1);
}

void fxViewToolsCreate(void) {
    M2C_UNK fxViewFileCreate();
    M2C_UNK fxViewLoadParticles();
    M2C_UNK fxViewParticleCreate();
    fxViewFileCreate();
    fxViewLoadParticles();
    fxViewParticleCreate();
}

void fxViewFileCreate(void) {
    extern char lbl_801A8760[];
    extern char lbl_80199848[];
    extern char lbl_801FEE38;
    void *heapAlloc(void *, s32);
    void fxViewAddControl(s32, void *, void *, void *, void *);
    void strcpy(void *, void *);
    void *memset(void *, s32, u32);
    s32 fxViewFileUpdate();
    void fxViewFileFree();
    char *p = heapAlloc(lbl_801A8760, 0x2D0);
    fxViewAddControl(0, "EFFECT_VIEW", p, fxViewFileUpdate, fxViewFileFree);
    memset(p, 0, 0x2D0);
    strcpy(p + *(s32 *)(p + 0x240) * 0x18, &lbl_801FEE38);
}

extern void fxViewModelMenu(u8 *);
extern void fxViewTxgMenu(char *);
extern void fxViewParticleMenu(char *);
char lbl_80199854[3][12] = {"MDL LOAD", "TXG LOAD", "PTCL LOAD"};
void (*lbl_80199878[3])() = {fxViewModelMenu, fxViewTxgMenu, fxViewParticleMenu};

s32 fxViewFileUpdate(FileMenu *menu) {
    extern s32 lbl_801FEE3C;
    extern s32 lbl_801FEE40;
    extern char lbl_801FEE44[4];
    extern char lbl_801FEE48[8];
    extern char lbl_801FEE50[8];
    extern char lbl_801FEE58[8];
    extern char lbl_801FEE60[4];
    extern f64 pow(f64, f64);
    extern s32 DVDOpenDir(void *, void *);
    extern s32 DVDReadDir(void *, void *);
    extern void DVDCloseDir(void *);
    extern void strcpy(void *, void *);
    DVDDir dir;
    DVDDirEntry entry;
    char path[0x78];
    s32 color;
    s32 n;
    s32 i;
    s32 opened;

    if (menu->selected != 0) {
        lbl_80199878[menu->mode](menu);
        return;
    }
    dbgMoveTo(0x140, 0x30);
    dbgPrintfColor(0xFFFF00FF, "action: %s\n\n", lbl_80199854[menu->mode]);
    if (((PadEntry *)lbl_801A8C74)->unk14 > 0.0f) {
        menu->y += 10.0 * pow(((PadEntry *)lbl_801A8C74)->unk14, lbl_801FEE3C);
    }
    if (((PadEntry *)lbl_801A8C74)->unk18 > 0.0f) {
        menu->y -= 10.0 * pow(((PadEntry *)lbl_801A8C74)->unk18, lbl_801FEE40);
    }
    dbgMoveTo(0x1E, (s32)menu->y);
    memset(path, 0, 0x78);
    for (i = 1; i <= menu->depth; i++) {
        str_join(path, path, menu->names[i]);
        str_join(path, path, lbl_801FEE44);
    }
    dbgPrintf("p:/brc/brc/data/%s \n", path);
    opened = DVDOpenDir(path, &dir);
    if (!opened) {
        return opened;
    }
    color = menu->cursor == 0 ? 0xFF4040FF : -1;
    if (menu->depth != 0) {
        dbgPrintfColor(color, lbl_801FEE48);
        if (menu->cursor == 0 && (((PadEntry *)lbl_801A8C74)->unk20 & 0x100)) {
            menu->depth--;
        }
        if (((PadEntry *)lbl_801A8C74)->unk20 & 0x200) {
            menu->depth--;
            menu->cursor = 0;
        }
    } else {
        dbgPrintfColor(color, lbl_801FEE50);
    }
    for (n = 1; DVDReadDir(&dir, &entry); n++) {
        color = n == menu->cursor ? 0xFF4040FF : -1;
        if (entry.isDir == 1) {
            dbgPrintfColor(color, lbl_801FEE58, entry.name);
            if (n == menu->cursor && (((PadEntry *)lbl_801A8C74)->unk20 & 0x100)) {
                menu->cursor = 0;
                menu->depth++;
                strcpy(menu->names[menu->depth], entry.name);
            }
        } else {
            dbgPrintfColor(color, lbl_801FEE60, entry.name);
            if (n == menu->cursor && (((PadEntry *)lbl_801A8C74)->unk20 & 0x100)) {
                menu->selected = 1;
                str_join(menu->path, path, entry.name);
            }
        }
    }
    menu->count = n - 1;
    if (((PadEntry *)lbl_801A8C74)->unk20 & 8) {
        menu->cursor--;
    }
    if (((PadEntry *)lbl_801A8C74)->unk20 & 4) {
        menu->cursor++;
    }
    if (menu->cursor < 0) {
        menu->cursor = menu->count;
    }
    if (menu->cursor > menu->count) {
        menu->cursor = 0;
    }
    if (((PadEntry *)lbl_801A8C74)->unk20 & 1) {
        menu->mode--;
    }
    if (((PadEntry *)lbl_801A8C74)->unk20 & 2) {
        menu->mode++;
    }
    if (menu->mode < 0) {
        menu->mode = 2;
    }
    if (menu->mode > 2) {
        menu->mode = 0;
    }
    DVDCloseDir(&dir);
}

void fxViewFileFree(s32 arg0) {
    extern char lbl_801A8760[];
    void heapFree(void *, s32);
    heapFree(lbl_801A8760, arg0);
}

/* fxViewModelMenu's strings: as literals in the calls they cost its match (99.3%) */
char lbl_801998AC[] = "MODEL CONTROL: %s \n";
char lbl_801998C0[] = "  COPY NUM\n";
char lbl_801998CC[] = "  POSITION\n";
char lbl_801998D8[] = "    X  LCM(%f)\n";
char lbl_801998E8[] = "    Y  LCM(%f)\n";
char lbl_801998F8[] = "    Z  LCM(%f)\n";
char lbl_80199908[] = " A:SET  B:BACK \n";

void fxViewModelMenu(u8 *arg0) {
    extern u8 lbl_801A8C74[];
    extern u8 lbl_801C62E0[];
    extern u8 lbl_80198EC0[];
    extern s32 lbl_801FEE68;
    extern s32 lbl_801FF818;
    extern char lbl_801FEE6C;
    extern char lbl_801FEE70;
    extern char lbl_801FEE78;
    extern f64 lbl_80201348;
    extern f32 lbl_80201350;
    extern void fxViewModelCreate(void *, s32, void *);
    S7358B *b = (S7358B *)lbl_801C62E0;
    char *s = (char *)lbl_80198EC0;
    u32 *pad = (u32 *)(lbl_801A8C74 + 0x20);
    u32 flags = *pad;
    f32 *var;
    f32 *p1;
    f32 *p2;
    if (flags & 8) {
        lbl_801FF818 -= 1;
    }
    if (flags & 4) {
        lbl_801FF818 += 1;
    }
    switch (lbl_801FF818) {
    case 1:
        var = &b->f98;
        break;
    case 2:
        var = &b->f9C;
        break;
    case 3:
        var = &b->fA0;
        break;
    }
    switch (lbl_801FF818) {
    case 0:
        if (flags & 1) {
            lbl_801FEE68 -= 1;
        }
        if (flags & 2) {
            lbl_801FEE68 += 1;
        }
        if (lbl_801FEE68 < 1) {
            lbl_801FEE68 = 1;
        }
        break;
    case 1:
    case 2:
    case 3:
        if (flags & 1) {
            *var -= lbl_80201350;
        }
        if (*pad & 2) {
            *var += lbl_80201350;
        }
        *var += *(f32 *)(lbl_801A8C74 + 4);
        break;
    }
    dbgMoveTo(0x28, 0x24);
    dbgPrintf(s + 0x9EC, arg0 + 0x258);
    dbgPrintf(&lbl_801FEE6C);
    dbgPrintf(s + 0xA00);
    dbgPrintf(&lbl_801FEE70, lbl_801FEE68);
    dbgPrintf(s + 0xA0C);
    dbgPrintf(s + 0xA18, b->f98);
    p1 = &b->f9C;
    dbgPrintf(s + 0xA28, *p1);
    p2 = &b->fA0;
    dbgPrintf(s + 0xA38, *p2);
    dbgPrintf(&lbl_801FEE6C);
    dbgPrintf(s + 0xA48);
    dbgMoveTo(0x14, (lbl_801FF818 + 6) * 0xC);
    dbgPrintf(&lbl_801FEE78);
    if (*pad & 0x100) {
        f64 k;
        *(s32 *)(arg0 + 0x250) = 0;
        k = lbl_80201348;
        b->fA4 = k * b->f98;
        b->fA8 = k * *p1;
        b->fAC = k * *p2;
        fxViewModelCreate(arg0, lbl_801FEE68, &b->fA4);
    } else if (*pad & 0x200) {
        *(s32 *)(arg0 + 0x250) = 0;
    }
}

extern void fxViewModelDraw(void *, s32);
extern void fxViewModelUpdate();
extern void fxViewModelFree();
void fxViewModelCreate(s32 arg0, s32 arg1, f32 *arg2) {
    extern s32 modelAddChildren(s32 *, s32, s32);
    extern s32 modelAddAnim(void *, s32, s32);
    s32 *h;
    Obj75D4 *o;
    s32 i;
    s32 *p;
    s32 j;
    f32 *v;
    u8 c;
    h = modelCreate((void *)(arg0 + 0x258), 0, 0);
    if (h == 0) return;
    if (modelAddChildren(h, arg1, 0) == 0) {
        modelFreeTree((u32)h);
    }
    for (i = 0; i < arg1; i++) {
        o = (Obj75D4 *)modelGetChild(h, -1);
        o->flags |= 0x20000;
        o->flags &= ~1;
        o->unk2C = GObj_Create(0xE, 0xD, 0);
        c = lbl_80200009;
        gobjSetObj(o->unk2C, c, o->unk30);
        GObj_SetupGXLink(o->unk2C, fxViewModelDraw, 0xB, 0);
        p = (s32 *)heapAlloc(lbl_801A8760, 0x38);
        memset(p, 0, 0x38);
        p[0] = (s32)o;
        p[1] = fxViewAddControl(2, (void *)(arg0 + 0x258), p, fxViewModelUpdate, fxViewModelFree);
        o->flags |= 0x40;
        modelAddAnim(o, 0, 0);
        if (o->count != 0) {
            o->arr->flags |= 0x1E4;
            o->arr->flags &= ~0xA;
            v = (f32 *)((u8 *)o->arr + 0x74);
            v[3] = arg2[0];
            v[7] = arg2[1];
            v[11] = arg2[2];
            for (j = 1; j < o->count; j++) {
                *(u32 *)((u8 *)o->arr + j * 0xB4) |= 6;
            }
        }
    }
}

char lbl_8019991C[4][12] = {"trans", "scale", "quaternion", "rotation"};

void fxViewModelUpdate(JointViewer *arg0) {
    extern char lbl_80198EC0[];
    extern s32 lbl_801FEE7C;
    extern s32 lbl_801FEE80;
    extern char lbl_801FEE84[4];
    extern f64 pow(f64, f64);
    extern void modelReqAnim(void *, f32);
    extern void fxViewEditAObj(void *, void *, s32 *);
    extern void fxViewPrintMObj(void *, void *, s32 *);
    extern void fxViewRemoveControl(s32);
    extern void modelUpdate(void *);
    char *s = lbl_80198EC0;
    u32 *fl = &PAD0.unk20;
    s32 cnt;
    s32 *idx;
    JointSlot *e;
    f32 *v;
    u32 *w;
    s32 cursor;

    if (*fl & 0x200) {
        fxViewRemoveControl(arg0->unk4);
        *fl &= ~0x200;
        return;
    }
    if (PAD0.trigL > 0.0f) {
        arg0->y += 20.0 * pow(PAD0.trigL, lbl_801FEE7C);
    }
    if (PAD0.trigR > 0.0f) {
        arg0->y -= 20.0 * pow(PAD0.trigR, lbl_801FEE80);
    }
    if (*fl & 8) {
        arg0->cursor--;
    }
    if (*fl & 4) {
        arg0->cursor++;
    }
    cursor = arg0->cursor;
    switch (cursor) {
    case 0:
        idx = &arg0->joint;
        break;
    case 1:
        idx = &arg0->kind;
        break;
    }
    if (cursor < 2) {
        if (*fl & 1) {
            (*idx)--;
        }
        if (*fl & 2) {
            (*idx)++;
        }
        if (*idx < 0) {
            *idx = 0;
        }
        arg0->joint %= arg0->model->count;
        arg0->kind %= 4;
    }
    if (arg0->model->count != 0) {
        e = &arg0->model->slots[arg0->joint];
        switch (arg0->kind) {
        case 0:
            v = e->rot;
            break;
        case 1:
            v = e->trans;
            break;
        case 2:
        case 3:
            v = arg0->rot;
            break;
        }
        if (arg0->cursor >= 2 && arg0->cursor <= 5) {
            switch (arg0->kind) {
            case 0:
            case 1:
                if (*fl & 1) {
                    *(f32 *)((u8 *)v + arg0->cursor * 4 - 8) -= 0.2f;
                }
                if (*fl & 2) {
                    *(f32 *)((u8 *)v + arg0->cursor * 4 - 8) += 0.2f;
                }
                break;
            case 2:
                if (*fl & 1) {
                    *(f32 *)((u8 *)v + arg0->cursor * 4 - 8) -= 2.0f;
                }
                if (*fl & 2) {
                    *(f32 *)((u8 *)v + arg0->cursor * 4 - 8) += 2.0f;
                }
                {
                    s32 a = ((s32)(182.04445f * v[0]) + 2) >> 2;
                    s32 b = ((s32)(182.04445f * v[1]) + 2) >> 2;
                    f32 sn = lbl_801FF46C[a & 0x3FFF];
                    f32 x = sn * lbl_801FF46C[b & 0x3FFF];
                    f32 y = lbl_801FF46C[(a + 0x1000) & 0x3FFF];
                    f32 z = sn * lbl_801FF46C[(b + 0x1000) & 0x3FFF];
                    arg0->axis[0] = x;
                    arg0->axis[1] = y;
                    arg0->axis[2] = z;
                }
                arg0->axis[3] = v[3];
                e->axis[0] = arg0->axis[0];
                e->axis[1] = arg0->axis[1];
                e->axis[2] = arg0->axis[2];
            case 3:
                if (*fl & 1) {
                    *(f32 *)((u8 *)v + arg0->cursor * 4 - 8) -= 2.0f;
                }
                if (*fl & 2) {
                    *(f32 *)((u8 *)v + arg0->cursor * 4 - 8) += 2.0f;
                }
                e->quat[0] = 0.017453292f * arg0->rot[0];
                e->quat[1] = 0.017453292f * arg0->rot[1];
                e->quat[2] = 0.017453292f * arg0->rot[2];
                e->quat[3] = 0.017453292f * arg0->rot[3];
                break;
            }
            if ((*fl & 2) || (*fl & 1)) {
                e->flags |= 0x1C0;
                e->flags &= ~2;
            } else {
                e->flags |= 2;
                e->flags &= ~0x1C0;
            }
        }
    }
    if (*fl & 0x100) {
        modelReqAnim(arg0->model, 0.0f);
    }
    if (lbl_801AA1F8[0] != 0) {
        arg0->model->flags &= ~0x40;
    } else {
        arg0->model->flags |= 0x40;
    }
    modelUpdate(arg0->model);
    if (arg0->model->count == 0) {
        dbgMoveTo(0x28, arg0->y + 0x24);
        dbgPrintf("TSR NONE \n");
        return;
    }
    dbgMoveTo(0x14, arg0->y + (arg0->cursor + 3) * 0xC);
    dbgPrintf(lbl_801FEE84);
    dbgMoveTo(0x28, arg0->y + 0x24);
    dbgPrintf("TSR NO    %d \n", arg0->joint);
    dbgPrintf("TSR KIND  %s \n", lbl_8019991C[arg0->kind]);
    dbgPrintf("   X  %f(%8f) \n", v[0], arg0->axis[0], e->quat[0]);
    dbgPrintf("   Y  %f(%8f) \n", v[1], arg0->axis[1], e->quat[1]);
    dbgPrintf("   Z  %f(%8f) \n", v[2], arg0->axis[1], e->quat[2]);
    dbgPrintf("   W  %f(%8f) \n", v[3], arg0->axis[2], e->quat[3]);
    w = e->obj;
    cnt = 6;
    dbgPrintf("-- TSR --\n");
    cnt++;
    dbgPrintf("model  %x \n", e->unkA4);
    cnt++;
    dbgPrintf("jobj   %x \n", e->obj);
    cnt++;
    dbgPrintf("joint  %x \n", e->unkAC);
    cnt++;
    dbgPrintf("dobj   %x \n", e->link);
    cnt++;
    if (w != NULL) {
        dbgPrintf("-- JOBJ -- %x \n", w);
        cnt++;
        dbgPrintf("next       %x \n", w[2]);
        cnt++;
        dbgPrintf("parent     %x \n", w[3]);
        cnt++;
        dbgPrintf("child      %x \n", w[4]);
        cnt++;
        dbgPrintf("rotate     %8f %8f %8f \n", ((f32 *)w)[7], ((f32 *)w)[8], ((f32 *)w)[9]);
        cnt++;
        dbgPrintf("scale      %8f %8f %8f \n", ((f32 *)w)[11], ((f32 *)w)[12], ((f32 *)w)[13]);
        cnt++;
        dbgPrintf("translate  %8f %8f %8f \n", ((f32 *)w)[14], ((f32 *)w)[15], ((f32 *)w)[16]);
        cnt++;
        dbgPrintf("aobj       %x \n", w[31]);
        cnt++;
        if (w[31] != 0) {
            dbgPrintf("-- JOBJ ");
            fxViewEditAObj((void *)w[31], &arg0->cursor, &cnt);
        }
    }
    w = e->link;
    while (w != NULL) {
        dbgPrintf("-- DOBJ -- \n");
        cnt++;
        dbgPrintf("next  %x \n", w[1]);
        cnt++;
        dbgPrintf("mobj  %x \n", w[2]);
        cnt++;
        dbgPrintf("pobj  %x \n", w[3]);
        cnt++;
        dbgPrintf("aobj  %x \n", w[4]);
        cnt++;
        dbgPrintf("flags %x \n", w[5]);
        cnt++;
        if (w[2] != 0) {
            dbgPrintf("-- DOBJ ");
            fxViewPrintMObj((void *)w[2], &arg0->cursor, &cnt);
        }
        w = (u32 *)w[1];
    }
}

void fxViewPrintMObj(u32 *p, s32 arg1, s32 *arg2) {
    extern void fxViewEditAObj(void *, s32, s32 *);
    extern void fxViewPrintTObj(void *, s32, s32 *);
    extern void fxViewEditMaterial(void *, s32, s32 *);
    dbgPrintf("-- MOBJ -- \n");
    *arg2 += 1;
    dbgPrintf("  rendermode %x \n", p[1]);
    *arg2 += 1;
    dbgPrintf("  tobj       %x \n", p[2]);
    *arg2 += 1;
    dbgPrintf("  mat        %x \n", p[3]);
    *arg2 += 1;
    dbgPrintf("  pe         %x \n", p[4]);
    *arg2 += 1;
    dbgPrintf("  aobj       %x \n", p[5]);
    *arg2 += 1;
    dbgPrintf("  tevdesc    %x \n", p[6]);
    *arg2 += 1;
    dbgPrintf("  texp       %x \n", p[7]);
    *arg2 += 1;
    if (p[2] != 0) {
        dbgPrintf("-- MOBJ ");
        fxViewPrintTObj((void *)p[2], arg1, arg2);
    }
    if (p[5] != 0) {
        dbgPrintf("-- MOBJ ");
        fxViewEditAObj((void *)p[5], arg1, arg2);
    }
    if (p[3] != 0) {
        dbgPrintf("-- MOBJ ");
        fxViewEditMaterial((void *)p[3], arg1, arg2);
    }
}

void fxViewEditAObj(void *a, s32 arg1, s32 *arg2) {
    extern f32 lbl_80201350;
    extern u8 lbl_801A8C74[];
    extern char lbl_80198EC0[];
    u8 *arg0 = a;
    char *s = lbl_80198EC0;
    f32 *p;
    s32 d = *(s32 *)arg1 - *arg2;
    switch (d) {
    case 2:
        p = (f32 *)(arg0 + 4);
        break;
    case 3:
        p = (f32 *)(arg0 + 8);
        break;
    case 4:
        p = (f32 *)(arg0 + 0xC);
        break;
    case 5:
        p = (f32 *)(arg0 + 0x10);
        break;
    }
    switch (d) {
    case 2:
    case 3:
    case 4:
    case 5:
        *p += *(f32 *)(lbl_801A8C74 + 4);
        if (*(u32 *)(lbl_801A8C74 + 0x20) & 2) {
            *p += lbl_80201350;
        }
        if (*(u32 *)(lbl_801A8C74 + 0x20) & 1) {
            *p -= lbl_80201350;
        }
        break;
    }
    dbgPrintf("-- AOBJ -- \n");
    *arg2 += 1;
    dbgPrintf("    flags       %x \n", *(s32 *)arg0);
    *arg2 += 1;
    dbgPrintf("    frame       %f \n", *(f32 *)(arg0 + 4));
    *arg2 += 1;
    dbgPrintf("    startframe  %f \n", *(f32 *)(arg0 + 8));
    *arg2 += 1;
    dbgPrintf("    endframe    %f \n", *(f32 *)(arg0 + 0xC));
    *arg2 += 1;
    dbgPrintf("    rate        %f \n", *(f32 *)(arg0 + 0x10));
    *arg2 += 1;
    dbgPrintf("    fobj        %x \n", *(s32 *)(arg0 + 0x14));
    *arg2 += 1;
    dbgPrintf("    jobj        %x \n", *(s32 *)(arg0 + 0x18));
    *arg2 += 1;
}

extern char lbl_80198EC0[];
/*
 * GUESS: the next three functions are not in the game. The linker dropped them as unused, but
 * their strings are still in .data between those of fxViewEditAObj and fxViewPrintTObj. Only the
 * strings and their order are known; names, parameters and field offsets are stand-ins.
 */
void dumpTExpTevDesc(u32 *p, s32 *line) {
    dbgPrintf("-- TExpTevDesc -- \n");
    *line += 1;
    dbgPrintf("    desc  %x \n", p[0]);
    *line += 1;
    dbgPrintf("    tobj  %x \n", p[1]);
    *line += 1;
}

void dumpTevDesc(u32 *p, s32 *line) {
    dbgPrintf("-- TevDesc -- \n");
    *line += 1;
    dbgPrintf("    next   %x \n", p[0]);
    *line += 1;
    dbgPrintf("    flags  %x \n", p[1]);
    *line += 1;
    dbgPrintf("    stage  %d \n", p[2]);
    *line += 1;
    dbgPrintf("    coord  %d \n", p[3]);
    *line += 1;
    dbgPrintf("    map    %d \n", p[4]);
    *line += 1;
    dbgPrintf("    color  %d \n", p[5]);
    *line += 1;
}

void dumpTExp(u32 *p, s32 *line) {
    dbgPrintf("-- TExp -- \n");
    *line += 1;
    dbgPrintf("    type        %d \n", p[0]);
    *line += 1;
    dbgPrintf("    comm.type   %d \n", p[0]);
    *line += 1;
    dbgPrintf("    comm.next   %x \n", p[1]);
    *line += 1;
    dbgPrintf("    tev.type    %x \n", p[0]);
    *line += 1;
    dbgPrintf("    tev.next    %x \n", p[1]);
    *line += 1;
    dbgPrintf("    tev.c_ref   %d \n", p[2]);
    *line += 1;
    dbgPrintf("    tev.c_dst   %d \n", p[3]);
    *line += 1;
    dbgPrintf("    tev.c_op    %d \n", p[4]);
    *line += 1;
    dbgPrintf("    tev.c_clamp %d \n", p[5]);
    *line += 1;
    dbgPrintf("    tev.c_bias  %d \n", p[6]);
    *line += 1;
    dbgPrintf("    tev.c_scale %d \n", p[7]);
    *line += 1;
    dbgPrintf("    tev.a_ref   %d \n", p[8]);
    *line += 1;
    dbgPrintf("    tev.a_dst   %d \n", p[9]);
    *line += 1;
    dbgPrintf("    tev.a_op    %d \n", p[10]);
    *line += 1;
    dbgPrintf("    tev.a_clamp %d \n", p[11]);
    *line += 1;
    dbgPrintf("    tev.a_bias  %d \n", p[12]);
    *line += 1;
    dbgPrintf("    tev.a_scale %d \n", p[13]);
    *line += 1;
    dbgPrintf("    cnst.type   %d \n", p[0]);
    *line += 1;
    dbgPrintf("    cnst.next   %x \n", p[1]);
    *line += 1;
    dbgPrintf("    cnst.val    %x \n", p[2]);
    *line += 1;
    dbgPrintf("    cnst.comp   %d \n", p[3]);
    *line += 1;
    dbgPrintf("    cnst.ctype  %d \n", p[4]);
    *line += 1;
    dbgPrintf("    cnst.reg    %d \n", p[5]);
    *line += 1;
    dbgPrintf("    cnst.idx    %d \n", p[6]);
    *line += 1;
    dbgPrintf("    cnst.ref    %d \n", p[7]);
    *line += 1;
}

extern void fxViewEditAObj(void *, s32, s32 *);
void fxViewPrintTObj(void *a, s32 arg1, s32 *arg2) {
    u32 *p = a;
    while (p != NULL) {
        dbgPrintf("-- TOBJ -- \n");
        *arg2 += 1;
        dbgPrintf("  *next        %x \n", p[2]);
        *arg2 += 1;
        dbgPrintf("  id           %x \n", p[3]);
        *arg2 += 1;
        dbgPrintf("  *aobj        %x \n", p[0x19]);
        *arg2 += 1;
        if (p[0x19] != 0) {
            dbgPrintf("-- TOBJ ");
            fxViewEditAObj((void *)p[0x19], arg1, arg2);
        }
        p = (u32 *)p[2];
    }
}

void fxViewEditMaterial(u8 *arg0, s32 *arg1, s32 *arg2) {
    extern f32 lbl_80201350;
    extern f32 lbl_80201354;
    extern u8 lbl_801A8C74[];
    extern void fxViewEditColor(void *);
    char *s = lbl_80198EC0;
    switch (*arg1 - *arg2) {
    case 1:
        fxViewEditColor(arg0);
        break;
    case 2:
        fxViewEditColor(arg0 + 4);
        break;
    case 3:
        fxViewEditColor(arg0 + 8);
        break;
    case 4:
        if (*(u32 *)(lbl_801A8C74 + 0x20) & 2) {
            *(f32 *)(arg0 + 0xC) += lbl_80201354;
        }
        if (*(u32 *)(lbl_801A8C74 + 0x20) & 1) {
            *(f32 *)(arg0 + 0xC) -= lbl_80201354;
        }
        break;
    case 5:
        if (*(u32 *)(lbl_801A8C74 + 0x20) & 2) {
            *(f32 *)(arg0 + 0x10) += lbl_80201350;
        }
        if (*(u32 *)(lbl_801A8C74 + 0x20) & 1) {
            *(f32 *)(arg0 + 0x10) -= lbl_80201350;
        }
        break;
    }
    dbgPrintf("-- Material -- \n");
    *arg2 += 1;
    dbgPrintf("    ambient    %08x \n", *(s32 *)arg0);
    *arg2 += 1;
    dbgPrintf("    diffuse    %08x \n", *(s32 *)(arg0 + 4));
    *arg2 += 1;
    dbgPrintf("    specular   %08x \n", *(s32 *)(arg0 + 8));
    *arg2 += 1;
    dbgPrintf("    alpha      %08f \n", *(f32 *)(arg0 + 0xC));
    *arg2 += 1;
    dbgPrintf("    shininesst %08f \n", *(f32 *)(arg0 + 0x10));
    *arg2 += 1;
}

void fxViewEditColor(u8 *arg0) {
    extern f32 lbl_8020139C;
    extern f32 lbl_802013A0;
    f32 *p;

    p = &((f32 *)lbl_801A8C74)[1];
    if (((f32 *)lbl_801A8C74)[1] > lbl_8020139C) {
        arg0[0]++;
    }
    if (*p < lbl_802013A0) {
        arg0[0]--;
    }
    p = &((f32 *)lbl_801A8C74)[2];
    if (((f32 *)lbl_801A8C74)[2] > lbl_8020139C) {
        arg0[1]++;
    }
    if (*p < lbl_802013A0) {
        arg0[1]--;
    }
    p = &((f32 *)lbl_801A8C74)[3];
    if (((f32 *)lbl_801A8C74)[3] > lbl_8020139C) {
        arg0[2]++;
    }
    if (*p < lbl_802013A0) {
        arg0[2]--;
    }
    p = &((f32 *)lbl_801A8C74)[4];
    if (((f32 *)lbl_801A8C74)[4] > lbl_8020139C) {
        arg0[3]++;
    }
    if (*p < lbl_802013A0) {
        arg0[3]--;
    }
    if (((s32 *)lbl_801A8C74)[8] & 2) {
        *(s32 *)arg0 = -1;
    }
    if (((s32 *)lbl_801A8C74)[8] & 1) {
        *(s32 *)arg0 = 0;
    }
}

void fxViewModelDraw(void *arg0, s32 arg1) {
    M2C_UNK GXSetBlendMode(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXSetZMode(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK HSD_StateInvalidate(M2C_UNK);
    M2C_UNK HSD_JObjDispAll(s32, M2C_UNK, s32, M2C_UNK);
    s32 gobjGetRenderPass(s32);
    s32 temp_r31;

    GXSetZMode(1, 1, 1);
    GXSetBlendMode(1, 4, 1, 0);
    temp_r31 = M2C_FIELD(arg0, s32 *, 0x28);
    HSD_JObjDispAll(temp_r31, 0, gobjGetRenderPass(arg1), 0);
    HSD_StateInvalidate(-1);
}

extern s32 fxViewAddControl(s32, void *, void *, void *, void *);
extern char lbl_8019A04C[];
extern char lbl_8019A060[];
extern char lbl_8019A078[];
extern char lbl_80199908[];
extern char lbl_801FEE6C[4];
extern void fn_800C89D4(void);
extern void fn_800C89D8(void);
extern void fxViewTxgFree(s32);
void fxViewModelFree(s32 *arg0) {
    modelFreeTree(*arg0);
    heapFree(lbl_801A8760, (s32)arg0);
}

void fxViewTxgMenu(char *arg0) {
    dbgMoveTo(0x28, 0x24);
    dbgPrintf("TXG CONTROL: %s \n", arg0 + 0x258);
    dbgPrintf(lbl_801FEE6C);
    dbgPrintf(lbl_801FEE6C);
    dbgPrintf(lbl_80199908);
    if (*(u32 *)(lbl_801A8C74 + 0x20) & 0x100) {
        *(s32 *)(arg0 + 0x250) = 0;
        fxViewTxgCreate(arg0);
    } else if (*(u32 *)(lbl_801A8C74 + 0x20) & 0x200) {
        *(s32 *)(arg0 + 0x250) = 0;
    }
}

int fxViewTxgCreate(char *arg0) {
    s32 r;
    s32 *p;
    r = txgLoad((s32)(arg0 + 0x258), 0);
    if (r != 0) {
        p = (s32 *)heapAlloc(lbl_801A8760, 0x2C);
        memset(p, 0, 0x2C);
        p[0] = r;
        p[1] = GObj_Create(0xA, 0xE, 0);
        GObj_SetupGXLink(p[1], fn_800C89D8, 0xC, 0);
        p[2] = fxViewAddControl(2, arg0 + 0x258, p, fn_800C89D4, fxViewTxgFree);
    }
}

void fn_800C89D4(void) {

}

void fn_800C89D8(void) {

}

void fxViewTxgFree(s32 arg0) {
    extern char lbl_801A8760[];
    void heapFree(void *, s32);
    heapFree(lbl_801A8760, arg0);
}

void fxViewParticleMenu(char *arg0) {
    dbgMoveTo(0x1E, 0x24);
    dbgPrintf("PARTICLE CONTROL:%s \n", arg0 + 0x258);
    dbgPrintf("   A:SET / B:BACK \n");
    if (*(u32 *)(lbl_801A8C74 + 0x20) & 0x200) {
        *(s32 *)(arg0 + 0x250) = 0;
    } else if (*(u32 *)(lbl_801A8C74 + 0x20) & 0x100) {
        *(s32 *)(arg0 + 0x250) = 0;
    }
}

static char sCharBankNames[17][0x10] = {
    "chr/ali/2000", "chr/bak/2000", "chr/bus/2000", "chr/chr/2000", "chr/fan/2000", "chr/gad/2000",
    "chr/gan/2000", "chr/jen/2000", "chr/koh/2000", "chr/lon/2000", "chr/mar/2000", "chr/she/2000",
    "chr/stu/2000", "chr/uli/2000", "chr/ura/2000", "chr/xio/2000", "chr/yug/2000",
};

static inline s32 *getParticleBank(char *name) {
    u8 *o = assetLoad((s32)name, 4);
    if (o == NULL) {
        return NULL;
    }
    return *(s32 **)(o + 0x34);
}

extern void psInitDataBank(u16, void *, s32, s32, s32);
void fxViewLoadParticles(void) {
    s32 *v;
    s32 i;

    v = getParticleBank("chr/cmn/2000");
    psInitDataBank(((u16 *)v[0])[1], (void *)v[0], v[1], v[2], 0);
    v = getParticleBank("chr/cmn/2005");
    psInitDataBank(((u16 *)v[0])[1], (void *)v[0], v[1], v[2], 0);
    for (i = 0; i < 16; i++) {
        v = getParticleBank(sCharBankNames[i]);
        if (v != NULL) {
            psInitDataBank(((u16 *)v[0])[1], (void *)v[0], v[1], v[2], 0);
        }
    }
}

void fxViewParticleCreate(void) {
    extern char fxViewParticleDraw[], fxViewParticleUpdate[], fxViewParticleFree[], lbl_8019A70C[], lbl_801A8760[];
    void *heapAlloc(void *, s32);
    void fxViewAddControl(s32, void *, void *, void *, void *);
    void GObj_SetupGXLink(s32, void *, s32, s32);
    void *p;
    s32 h = GObj_Create(0x13, 0x10, 0);
    GObj_SetupGXLink(h, fxViewParticleDraw, 0xD, 0);
    p = heapAlloc(lbl_801A8760, 0x18);
    memset(p, 0, 0x18);
    fxViewAddControl(0, lbl_8019A70C, p, fxViewParticleUpdate, fxViewParticleFree);
}

extern void psStartParticle(s32, s32, s32);
extern char lbl_801FEE84[4];
void fxViewParticleUpdate(s32 *arg0) {
    extern u8 lbl_801A8C74[];
    s32 *p;
    u32 *flags = (u32 *)(lbl_801A8C74 + 0x20);
    char *s = lbl_80198EC0;

    if (*flags & 8) {
        arg0[2]--;
    }
    if (*flags & 4) {
        arg0[2]++;
    }
    if (arg0[2] < 0) {
        arg0[2] = 2;
    }
    if (arg0[2] > 2) {
        arg0[2] = 0;
    }
    switch (arg0[2]) {
    case 0:
        p = &arg0[3];
        break;
    case 1:
        p = &arg0[4];
        break;
    case 2:
        p = &arg0[5];
        break;
    }
    if (*flags & 1) {
        *p -= 1;
    }
    if (*flags & 2) {
        *p += 1;
    }
    if (*p < 0) {
        *p = 0;
    }
    dbgMoveTo(0x14, (arg0[2] + 3) * 0xC);
    dbgPrintf(lbl_801FEE84);
    dbgMoveTo(0x28, 0x24);
    dbgPrintf(s + 0x185C, arg0[3]);
    dbgPrintf(s + 0x1868, arg0[4]);
    dbgPrintf(s + 0x1874, arg0[5]);
    dbgPrintf(lbl_801FEE6C);
    dbgPrintf(s + 0x1880);
    dbgPrintf(s + 0x18A8);
    if (*flags & 0x100) {
        psStartGenerator(arg0[3], arg0[4], arg0[5]);
    }
    if (*flags & 0x200) {
        psStartParticle(arg0[3], arg0[4], arg0[5]);
    }
    if (*flags & 0x40) {
        psKillAllGenerators();
    }
    if (*flags & 0x20) {
        psKillAllParticles();
    }
}

void fxViewParticleDraw(void) {
    M2C_UNK psDispParticles(M2C_UNK);
    psDispParticles(0xFFFF);
}

void fxViewParticleFree(s32 arg0) {
    extern char lbl_801A8760[];
    void heapFree(void *, s32);
    heapFree(lbl_801A8760, arg0);
}

void fxViewControlInit(void) {
    extern char fxViewControlUpdate[], fxViewControlFree[], lbl_801A8760[];
    extern s32 lbl_801FF820;
    s32 poolCreate(s32, s32);
    void HSD_GObj_SetupProc(s32, void *, s32);
    void GObj_InitUserData(s32, s32, void *, void *);
    void *heapAlloc(void *, s32);
    s32 h;
    s32 *p;
    lbl_801FF820 = poolCreate(0x20, 0x44);
    h = GObj_Create(0xB, 0xA, 0);
    HSD_GObj_SetupProc(h, fxViewControlUpdate, 0);
    p = heapAlloc(lbl_801A8760, 0x18);
    GObj_InitUserData(h, 5, fxViewControlFree, p);
    p[0] = 0x80;
    p[1] = 1;
    p[2] = (s32)(p + 1);
    p[3] = (s32)(p + 1);
    p[5] = 0;
    p[4] = 0;
}

void fxViewControlFree(char *arg0) {
    extern char lbl_801A8760[];
    extern s32 lbl_801FF820;
    char *n = *(char **)(arg0 + 0xC);
    char *b;
    char *a;
    char *e;
    while ((e = *(char **)n) != (char *)1) {
        a = *(char **)(e + 8);
        b = *(char **)(e + 0xC);
        *(char **)(a + 8) = b;
        *(char **)(b + 4) = a;
        if (*(void **)(e + 0x40) != NULL) {
            (*(void (**)(s32))(e + 0x40))(*(s32 *)(e + 0x38));
        }
        n = *(char **)(n + 8);
    }
    heapFree(lbl_801A8760, lbl_801FF820);
    heapFree(lbl_801A8760, (s32)arg0);
}

extern s32 strcmp(const char *, void *);

static inline void linkItem(s32 *list, char *item) {
    *(char **)(list[3] + 4) = item + 4;
    *(char **)(item + 4) = item;
    *(s32 **)(item + 8) = list + 1;
    *(s32 *)(item + 0xC) = list[3];
    list[3] = (s32)(item + 4);
    list[4]++;
}

s32 fxViewAddControl(s32 arg0, void *arg1, void *arg2, void *arg3, void *arg4) {
    extern s32 **lbl_801FF820;
    extern char lbl_801FEE88;
    extern char *gobjFindInLink(s32, s32);
    extern void strcpy(void *, const char *);
    extern void sprintf(void *, void *, s32, s32, s32, ...);
    char *name = arg1;
    char *item;
    s32 *list;
    C91Node *n;
    s32 count;
    char *gobj;
    s32 *head;
    s32 pad[2];
    if ((u32)strlen(name) >= 0x20) {
        return 0;
    }
    gobj = gobjFindInLink(0xB, 0xA);
    if (gobj == NULL) {
        return 0;
    }
    list = *(s32 **)(gobj + 0x2C);
    head = *lbl_801FF820;
    if (head == NULL) {
        item = NULL;
    } else {
        item = (char *)(head + 1);
        *lbl_801FF820 = (s32 *)*head;
    }
    if (item == NULL) {
        return 0;
    }
    memset(item, 0, 0x44);
    *(s32 *)item = arg0;
    strcpy(item + 0x10, name);
    *(void **)(item + 0x38) = arg2;
    *(void **)(item + 0x3C) = arg3;
    *(void **)(item + 0x40) = arg4;
    linkItem(list, item);
    count = 0;
    for (n = (C91Node *)list[3]; (u32)n->item != 1; n = n->next) {
        if (strcmp(name, (char *)n->item + 0x10) == 0) {
            count++;
        }
    }
    if (count > 1) {
        sprintf(item + 0x30, &lbl_801FEE88, 0x28, count, 0x29);
    }
    return (s32)item;
}

extern char *gobjFindInLink(s32, s32);
extern s32 **lbl_801FF820;

static inline s32 removeItem(char *item) {
    char *a;
    char *b;
    s32 *list;
    char *gobj = gobjFindInLink(0xB, 0xA);
    if (gobj == NULL) {
        return (s32)gobj;
    }
    list = *(s32 **)(gobj + 0x2C);
    a = *(char **)(item + 8);
    b = *(char **)(item + 0xC);
    *(char **)(a + 8) = b;
    *(char **)(b + 4) = a;
    if (*(void (**)(s32))(item + 0x40) != NULL) {
        (*(void (**)(s32))(item + 0x40))(*(s32 *)(item + 0x38));
    }
    fl_push(lbl_801FF820, (s32 *)item);
    list[4]--;
    return 1;
}

void fxViewRemoveControl(char *arg0) {
    removeItem(arg0);
}

void fxViewControlUpdate(C91List *l) {
    C91Node *n;
    C91Item *it;
    s32 i;
    s32 pad[2];
    l = ((C91Arg *)l)->list;
    if (l->count != 0) {
        if (((C91Glob *)lbl_801A8C74)->unk24 & 0x400) {
            if (((C91Glob *)lbl_801A8C74)->unk20 & 8) {
                i = 0;
                for (n = l->head; (u32)n->item != 1; n = n->next) {
                    if (n->item->flags & 1) l->cur = i;
                    i++;
                }
            } else {
                if (((C91Glob *)lbl_801A8C74)->unk20 & 1) l->cur--;
                if (((C91Glob *)lbl_801A8C74)->unk20 & 2) l->cur++;
                if (l->cur < 0) l->cur = l->count - 1;
                if (l->cur >= l->count) l->cur = 0;
            }
        }
        i = 0;
        for (n = l->head; (u32)n->item != 1; n = n->next) {
            if (n->item->flags & 2) {
                n->item->flags &= ~2;
                l->cur = i;
            }
            i++;
        }
        n = l->head;
        for (i = 0; i < l->cur; i++) n = n->next;
        it = n->item;
        dbgMoveTo(0x14, 0xC);
        dbgPrintf(lbl_8019A830, (char *)it + 0x10, (char *)it + 0x30);
        if (!(((C91Glob *)lbl_801A8C74)->unk24 & 0x400)) {
            it->unk3C(it->unk38);
        }
    }
}
