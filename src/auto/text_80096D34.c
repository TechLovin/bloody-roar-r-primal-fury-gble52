/* 0x80096D34-0x800A3C58. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "dolphin/gx/GXStruct.h"

extern u8 lbl_80200009;
extern f32 lbl_80200FA8, lbl_80200FB4, lbl_80200FB8, lbl_80200FBC;
typedef struct {
    s32 unk0, unk4, unk8, unkC, unk10, unk14;
    u8 pad18[0x10];
    u8 unk28[0xC];
    f32 unk34;
    u8 unk38[8];
    f32 unk40;
} S9D098;
extern char HSD_GObj_JObjCallback[];
typedef struct { s32 w[5]; } Fn97778A;
typedef struct { s32 w[14]; } Fn97778C;
typedef struct { Fn97778A a; Fn97778A b; Fn97778C c; } Fn97778Tbl;
static inline s16 Camera_GetFlagID(u32 flags) {
    return (flags & 0xFFFF00) >> 8;
}
extern void *hitMarkCreate(s32, f32 *, f32 *, f32, f32, f32);
typedef struct { s16 mode; s16 pad2; s16 s4; u16 flags; f32 f8; f32 fC; f32 f10; u8 pad14[0xC]; s32 i20; } Fn96F38A;
extern void textPutPos(s16, s16);
extern void textPutColor(u32);
extern void textPutStringPtr(u32);
extern void spriteCurSetColor(s32);
typedef struct { s32 w[5]; } W97BB4a;
typedef struct { s32 w[7]; } W97BB4b;
typedef struct { u32 *unk0; u32 **unk4; } E97E40;
typedef struct { u8 pad[0x28]; struct { u8 pad[8]; E97E40 **list; } *unk28; } H97E40;
typedef struct { s16 a; u8 b; u8 c; s16 d; s16 e; } P97E40;
typedef struct Node98 { u32 pad0; struct Node98 *next; } Node98;
typedef struct Out98 { u16 a, b, c, d; f32 f; u32 u0, u1; u32 count; Node98 **arr; } Out98;

static inline Node98 *Node98_GetNext(Node98 *node) {
    return node ? node->next : 0;
}

/* debug report, compiled out in this build: only the arguments are evaluated */
#define MODEL_REPORT (void)

void rotToAxis(f32 *out, f32 *in);
typedef union { u8 u8; u16 u16; u32 u32; f32 f32; } GXWGPipeF;
extern volatile GXWGPipeF GXWGFifoF : 0xCC008000;

/* Descriptors for the debug cube (0x80189460) and the ground grid (0x8018968C). */
typedef struct { s8 x, y, z; } S8Vtx;
typedef struct { f32 x, y, z; } GridVtx;
typedef struct { s32 attr; s32 attr_type; s32 comp_cnt; s32 comp_type; u8 frac; u16 stride; void *vertex; } VtxDescList98;
typedef struct { u32 ambient; u32 diffuse; u32 specular; f32 alpha; f32 shininess; } MaterialDesc98;
typedef struct { char *class_name; void *next; VtxDescList98 *verts; u16 flags; u16 n_display; void *display; void *u; } PObjDesc98;
typedef struct { char *class_name; u32 rendermode; void *texdesc; MaterialDesc98 *mat; void *renderdesc; void *pedesc; } MObjDesc98;
typedef struct { char *class_name; void *next; MObjDesc98 *mobjdesc; PObjDesc98 *pobjdesc; } DObjDesc98;
typedef struct { char *class_name; u32 flags; void *child; void *next; DObjDesc98 *dobjdesc; f32 rotation[3]; f32 scale[3]; f32 position[3]; void *mtx; void *robjdesc; } JObjDesc98;

static S8Vtx sCubePos[14] __attribute__((aligned(32))) = {
    { -100, 100, 100 }, { 100, 100, 100 }, { -100, -100, 100 }, { 100, -100, 100 }, { 100, -100, -100 },
    { 100, 100, 100 }, { 100, 100, -100 }, { -100, 100, 100 }, { -100, 100, -100 }, { -100, -100, 100 },
    { -100, -100, -100 }, { 100, -100, -100 }, { -100, 100, -100 }, { 100, 100, -100 }
};
static S8Vtx sCubeNrm[14] __attribute__((aligned(32))) = {
    { 1, 0, 0 }, { -1, 0, 0 }, { 0, 1, 0 }, { 0, -1, 0 }, { 0, 0, 1 }, { 0, 0, -1 }, { 1, 0, 0 },
    { -1, 0, 0 }, { 0, 1, 0 }, { 0, -1, 0 }, { 0, 0, 1 }, { 0, 0, -1 }, { 1, 0, 0 }, { -1, 0, 0 }
};
static u32 sCubeClr[14] __attribute__((aligned(32))) = {
    0xFF000080, 0xFF000080, 0xFF000080, 0xFF000080, 0x80000080, 0xFF000080, 0x80000080,
    0xFF000080, 0x80000080, 0xFF000080, 0x80000080, 0x80000080, 0x80000080, 0x80000080
};
static S8Vtx sSmallCubePos[14] __attribute__((aligned(32))) = {
    { -50, 50, 50 }, { 50, 50, 50 }, { -50, -50, 50 }, { 50, -50, 50 }, { 50, -50, -50 },
    { 50, 50, 50 }, { 50, 50, -50 }, { -50, 50, 50 }, { -50, 50, -50 }, { -50, -50, 50 },
    { -50, -50, -50 }, { 50, -50, -50 }, { -50, 50, -50 }, { 50, 50, -50 }
};
static u32 sSmallCubeClr[14] __attribute__((aligned(32))) = {
    0x00FF0080, 0x00FF0080, 0x00FF0080, 0x00FF0080, 0x00800080, 0x00FF0080, 0x00800080,
    0x00FF0080, 0x00800080, 0x00FF0080, 0x00800080, 0x00800080, 0x00800080, 0x00800080
};
static VtxDescList98 sCubeVtxDesc[4] = {
    { 9, 2, 1, 1, 0, 3, sCubePos },
    { 10, 2, 0, 1, 0, 3, sCubeNrm },
    { 11, 2, 1, 5, 0, 4, sCubeClr },
    { 0xFF, 2, 0, 4, 0, 0, NULL }
};
static MaterialDesc98 sCubeMaterial = { 0x808080FF, 0x808080FF, 0x808080FF, 1.0f, 100.0f };
static PObjDesc98 sCubePObjDesc = { NULL, NULL, sCubeVtxDesc, 0x8000, 0, NULL, NULL };
static MObjDesc98 sCubeMObjDesc = { NULL, 2, NULL, &sCubeMaterial, NULL, NULL };
static DObjDesc98 sCubeDObjDesc = { NULL, NULL, &sCubeMObjDesc, &sCubePObjDesc };
static JObjDesc98 sCubeJObjDesc = {
    NULL, 0x40000, NULL, NULL, &sCubeDObjDesc, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f }, NULL, NULL
};
static VtxDescList98 sGridVtxDesc[4] = {
    { 9, 3, 1, 4, 0, 12, NULL },
    { 10, 3, 0, 1, 0, 3, NULL },
    { 11, 3, 1, 5, 0, 4, NULL },
    { 0xFF, 2, 0, 4, 0, 0, NULL }
};
static MaterialDesc98 sGridMaterial = { 0x808080FF, 0x808080FF, 0x808080FF, 0.5f, 50.0f };
static PObjDesc98 sGridPObjDesc = { NULL, NULL, sGridVtxDesc, 0, 0, NULL, NULL };

extern GridVtx *lbl_801FF6BC;

static inline void GXPosition3f32_(f32 x, f32 y, f32 z) {
    GXWGFifoF.f32 = x;
    GXWGFifoF.f32 = y;
    GXWGFifoF.f32 = z;
}

static inline void GXColor1u32_(u32 c) {
    GXWGFifoF.u32 = c;
}

void GXBegin(u32, u32, u16);
typedef struct { s32 w; } Word13858;

/* head of HSD_LObj (sysdolphin/baselib/lobj.c) */
typedef struct HSD_LObj {
    /* 0x00 */ u8 pad00[0xC];
    /* 0x0C */ struct HSD_LObj *next;
} HSD_LObj;
typedef struct Unk911F8 { struct Unk911F8 *prev; struct Unk911F8 *next; s32 a; u32 flags; s32 (*cb)(void); } Unk911F8;
typedef struct St80026 { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; s32 f1C; s32 w[16][16]; u8 b[16][16]; s32 f520; u8 *f524; } St80026;
s32 taskSendAll(s32 n);
s32 sndRequest(s32, s32, s32, s32);
extern s32 testRun(s32);
void spriteBeginCentered(s16 arg0, s32 arg1);
void spriteCurSetPos(s16 arg0, s16 arg1);
void spriteCurSetSize(s16 arg0, s16 arg1);
void spriteCurClear(void);
/* CARDStat (dolphin/card/CARDStat.h); card.h conflicts with the prototypes in this file */
typedef struct CardStat98 {
    /* 0x00 */ char fileName[0x20];
    /* 0x20 */ u32 length;
    /* 0x24 */ u32 time;
    /* 0x28 */ u8 gameName[4];
    /* 0x2C */ u8 company[2];
    /* 0x2E */ u8 bannerFormat;
    /* 0x30 */ u32 iconAddr;
    /* 0x34 */ u16 iconFormat;
    /* 0x36 */ u16 iconSpeed;
    /* 0x38 */ u32 commentAddr;
    /* 0x3C */ u32 offsetBanner;
    /* 0x40 */ u32 offsetBannerTlut;
    /* 0x44 */ u32 offsetIcon[8];
    /* 0x64 */ u32 offsetIconTlut;
    /* 0x68 */ u32 offsetData;
} CardStat98;
typedef struct CardFileEntry { char name[0x20]; u32 size; u8 unk24[0x48]; } CardFileEntry;
/* Memory card debug menu: testCardTask runs it, testCardMenuDraw draws it. */
typedef struct CardMenu {
    /* 0x00 */ s32 state;
    /* 0x04 */ u8 pad4[8];
    /* 0x0C */ u32 result;
    /* 0x10 */ s32 mode;
    /* 0x14 */ u32 flags;
    /* 0x18 */ s32 sel;
    /* 0x1C */ u8 pad1C[8];
    /* 0x24 */ s32 chan;
    /* 0x28 */ s32 step;
    /* 0x2C */ s32 confirm;
    /* 0x30 */ u8 pad30[4];
    /* 0x34 */ s32 op;
    /* 0x38 */ u8 pad38[0xC];
    /* 0x44 */ s32 scrollY;
    /* 0x48 */ u8 pad48[0xC];
    /* 0x54 */ s32 timer;
    /* 0x58 */ u8 pad58[8];
    /* 0x60 */ s32 shortage;
    /* 0x64 */ s32 freeBytes;
    /* 0x68 */ s32 freeFiles;
    /* 0x6C */ s32 count; /* files found, or the banner/icon format of a new file */
    /* 0x70 */ s32 blocks;
    /* 0x74 */ u8 pad74[0x10];
    /* 0x84 */ char *newName;
    /* 0x88 */ CardStat98 *files;
} CardMenu;
typedef struct CalendarTime98 { s32 sec, min, hour, mday, mon, year, wday, yday, msec, usec; } CalendarTime98; /* OSCalendarTime */
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
extern u8 lbl_8020000A;
extern s32 GObj_Create(s32, s32, s32);
extern void gobjSetObj(s32, s32, s32);
extern void GObj_SetupGXLink(s32, void *, s32, s32);
extern s32 txgLoad(s32, s32);
extern u32 lbl_801A8C34[];
extern void *assetLoad(s32, s32);
extern char lbl_801A8760[];
extern int heapAlloc();
s32 *taskCreate(s32, void *, s32);
extern s32 dbgPrintf(const char *, ...);
typedef struct { u8 pad0[0xF60]; f32 rot[4]; u8 padF70[0x404]; } DebugWork;
extern DebugWork lbl_801A8D78;
/* Byte view for the code below that still uses raw offsets. */
#define lbl_801A8D78 ((u8 *)&lbl_801A8D78)
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA1F8[];
extern void PSMTXIdentity(void *);
typedef struct F9AA78 { u8 pad0[8]; s16 f8; s16 fA; u8 padC[4]; s32 f10; u8 pad14[0x4C]; s32 f60; s32 f64; s32 f68; s32 f6C; u8 pad70[4]; f32 f74[4]; void *f84; } F9AA78;
extern s16 lbl_801AA188[];
extern u8 lbl_801FAEA0[];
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
s32 *taskCreate(s32 arg0, void *arg1, s32 arg2);
void taskRunAll(void);
void taskRunLists(s32 a, s32 b);
void taskRun(void *arg0);
s32 taskSendAll(s32 arg0);
void taskDelete();
void dbgMoveTo(s32 arg0, s32 arg1);
void dbgSetPos(s32 arg0, s32 arg1, s32 arg2);
void dbgSetColor(u8 a, u8 b, u8 c, u8 d);
void dbgSetCharSize(f32 a, f32 b);
s32 dbgPrintf(const char *fmt, ...);
s32 dbgPrintfColor(s32 arg0, const char *fmt, ...);
u8 *padSetConfig(u8 *arg0);
u8 *padSetConfig(u8 *arg0);
void padUpdate(void);
void pauseInit(s32 arg0);
void pauseExit(void);
s32 pauseUpdate(void *arg);
void sysCheckReset(void);
extern void OSFreeToHeap(void *, void *);
extern void heapFree(void *, s32);
s32 assetFreeByFlags(u32 arg0, u32 arg1);
void *assetLoad(s32 arg0, s32 flags);
s32 ptrListCount(u32 **arg0);
void modelFreeAll(void);
extern M2C_UNK GObj_InitUserData(void *, s32, void *, void *);
extern void *HSD_JObjGetDObj(void);
void PSMTXIdentity(void *);
s32 txgLoad(s32 arg0, s32 arg1);
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA188[];
void gameApplyOptions(u8 *arg0);
void gameApplyDebugMenu(u8 *arg0);
extern void *movieStart(s32, s32);
extern void fightCreate(void);
extern void *chrCreate(s32, s32, s32, s32, s32, s32, s32);
extern void fightCreate();
extern u8 lbl_801A8C74[];
void editClear(void);
void editOpen(u8 *arg0, s32 arg1);
void editSelect(s32 arg0);
void editClearFlags(s32 arg0);
void editToggleFlags(s32 arg0);
void editCheckAction(void);
void editPrintText(s32 arg0);
void fn_80026594(void);
void editLeave(s32 arg0);
extern s32 taskSendAll(s32);
extern u8 lbl_801AB6B0[];
extern void textPutPos(s16, s16);
extern void textPutColor(u32);
extern void textPutStringPtr(u32);
s32 sprintf(char *s, const char *fmt, ...);
void fightCreate(void);
extern void fadeStart(s16, u16);
extern void fadeFromTo(u32, f32, f32, f32);
s32 dbgRunGameMenu(s32 arg0);
s32 dbgRunPadMenu(s32 arg0);
void textPutColor(u32);
void textPutSize(u8, u8);
void textPutPos(s16, s16);
void *chrCreate(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void HSD_CObjSetEyePosition(s32, f32 *);
extern u32 OSGetTick();
void mcStartLoad(s32);
void mcStartSave(s32);
extern void *assetLoad(s32, s32);
extern u8 lbl_80200009;
extern u8 lbl_8020000A;
extern u8 lbl_8020000B;
extern s32 txgLoad(s32, s32);
extern s32 DTKQueueTrack(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
void spriteBeginCentered(s16 arg0, s32 arg1);
void spriteCurFlagsOr(s32 a);
void spriteCurSetColor(s32 arg0);
int bgmStop(void);
s32 sndRequest(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void testCamInput(void *a, s32 b);
void testCamApply(void *a);
void testCamSelect(void) {
    extern s16 lbl_801FEB90;
    u16 testCamAddCount(s16);
    if ((lbl_801A8C34[9] & 0x10) && (lbl_801A8C34[10] & 0x800)) {
        lbl_801FEB90 += 1;
        if (lbl_801FEB90 > testCamAddCount(0)) {
            lbl_801FEB90 = 1;
        }
    }
}

void testCamApply(void *arg0) {
    M2C_UNK PSMTXRotRad(M2C_UNK *, M2C_UNK, f32);
    M2C_UNK PSMTXMultVecSR(M2C_UNK *, f32 *, f32 *);
    s32 HSD_CObjGetInterestWObj(s32);
    M2C_UNK HSD_CObjSetEyePosition(s32, f32 *);
    M2C_UNK HSD_WObjSetPositionX(s32, f32);
    M2C_UNK HSD_WObjSetPositionY(s32, f32);
    M2C_UNK HSD_WObjSetPositionZ(s32, f32);
    f32 HSD_WObjGetPositionX(s32);
    f32 HSD_WObjGetPositionY(s32);
    f32 HSD_WObjGetPositionZ(s32);
    extern f32 lbl_80200FA8;
    extern f32 lbl_80200FB0;
    void *temp_r31;
    s32 temp_r30;
    s32 temp_r29;
    s32 var_r31;
    f32 v[3];
    M2C_UNK sp34[12];
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 pad[7];

    temp_r31 = M2C_FIELD(arg0, void **, 0x2C);
    temp_r30 = M2C_FIELD(arg0, s32 *, 0x28);
    temp_r29 = HSD_CObjGetInterestWObj(M2C_FIELD(temp_r31, s32 *, 0x20));
    v[1] = lbl_80200FA8;
    v[0] = lbl_80200FA8;
    v[2] = M2C_FIELD(temp_r31, f32 *, 0x10);
    PSMTXRotRad(sp34, 0x78, M2C_FIELD(temp_r31, f32 *, 8));
    PSMTXMultVecSR(sp34, v, v);
    PSMTXRotRad(sp34, 0x79, M2C_FIELD(temp_r31, f32 *, 0xC));
    PSMTXMultVecSR(sp34, v, v);
    var_r31 = 0;
    sp30 = HSD_WObjGetPositionX(temp_r29);
    *(u32 *)&sp30 &= 0x7FFFFFFF;
    if (sp30 > lbl_80200FB0) {
        var_r31 |= 1;
    }
    sp2C = HSD_WObjGetPositionX(temp_r29);
    *(u32 *)&sp2C &= 0x7FFFFFFF;
    if (sp2C > lbl_80200FB0) {
        var_r31 |= 2;
    }
    sp28 = HSD_WObjGetPositionX(temp_r29);
    *(u32 *)&sp28 &= 0x7FFFFFFF;
    if (sp28 > lbl_80200FB0) {
        var_r31 |= 4;
    }
    if (var_r31 != 0) {
        HSD_WObjSetPositionX(temp_r29, lbl_80200FA8);
        HSD_WObjSetPositionY(temp_r29, lbl_80200FA8);
        HSD_WObjSetPositionZ(temp_r29, lbl_80200FA8);
    } else {
        v[0] += HSD_WObjGetPositionX(temp_r29);
        v[1] += HSD_WObjGetPositionY(temp_r29);
        v[2] += HSD_WObjGetPositionZ(temp_r29);
    }
    HSD_CObjSetEyePosition(temp_r30, v);
}

/* Removes the +-0.1 dead zone of an analog axis and rescales the rest to -1..1. */
static inline f32 Pad_ApplyDeadZone(f32 v) {
    if (v > -0.1f && v < 0.1f) {
        return 0.0f;
    }
    return (v - 0.1f * ((v > 0.0f) ? 1 : -1)) / 0.9f;
}

void testCamInput(void *arg0, s32 arg1) {
    extern s16 lbl_801FEB90;
    extern f32 lbl_801FB1DC[];
    extern s32 HSD_CObjGetInterestWObj(s32);
    extern void HSD_WObjGetPositionX();
    extern void HSD_WObjGetPositionY();
    extern void HSD_WObjGetPositionZ();
    extern void HSD_WObjSetPositionX(s32);
    extern void HSD_WObjSetPositionY(s32);
    extern void HSD_WObjSetPositionZ(s32);
    extern void PSMTXRotRad(void *, s32, f32);
    extern void PSMTXMultVecSR(void *, void *, void *);
    extern void wobjAddPositionX(s32, f32);
    extern void wobjAddPositionY(s32, f32);
    extern void wobjAddPositionZ(s32, f32);
    typedef struct { f32 x, y; } Stick;
    Fn96F38A *a = *(Fn96F38A **)((u8 *)arg0 + 0x2C);
    s32 b = *(s32 *)((u8 *)arg0 + 0x28);
    Stick stick;
    Stick trigger;
    f32 v[3];
    f32 tmp[12];

    if (a->s4 == lbl_801FEB90) {
        a->flags &= ~1;
    } else {
        a->flags |= 1;
    }
    if (a->flags & 2) {
        HSD_CObjGetInterestWObj(a->i20); HSD_WObjGetPositionX(); HSD_WObjSetPositionX(*(s32 *)(b + 0x28));
        HSD_CObjGetInterestWObj(a->i20); HSD_WObjGetPositionY(); HSD_WObjSetPositionY(*(s32 *)(b + 0x28));
        HSD_CObjGetInterestWObj(a->i20); HSD_WObjGetPositionZ(); HSD_WObjSetPositionZ(*(s32 *)(b + 0x28));
    }
    if (lbl_801A8C34[9] & 0x10) {
        a->mode = 1;
    } else {
        a->mode = 0;
    }
    stick.x = lbl_801FB1DC[10];
    stick.y = lbl_801FB1DC[11];
    trigger.x = lbl_801FB1DC[12];
    trigger.y = lbl_801FB1DC[13];
    stick.x = Pad_ApplyDeadZone(stick.x);
    stick.y = Pad_ApplyDeadZone(stick.y);
    switch (a->mode) {
    default:
        a->mode = 0;
    case 0:
        switch (arg1) {
        case 1: stick.y *= -1.0f; break;
        case 2: stick.x *= -1.0f; break;
        }
        a->fC += 0.05235987755982988 * stick.x;
        a->f8 -= 0.05235987755982988 * stick.y;
        if (a->f8 < -1.5533431f) a->f8 = -1.5533431f;
        if (a->f8 > 1.5533431f) a->f8 = 1.5533431f;
        a->f10 -= 0.025f * (a->f10 * (trigger.y - trigger.x));
        if (a->f10 < 10.0f) a->f10 = 10.0f;
        if (a->f10 > 10000.0f) a->f10 = 10000.0f;
        break;
    case 1:
        v[0] = stick.x;
        v[1] = stick.y;
        v[2] = trigger.x - trigger.y;
        PSMTXRotRad(tmp, 0x78, a->f8);
        PSMTXMultVecSR(tmp, v, v);
        PSMTXRotRad(tmp, 0x79, a->fC);
        PSMTXMultVecSR(tmp, v, v);
        wobjAddPositionX(*(s32 *)(b + 0x28), v[0]);
        wobjAddPositionY(*(s32 *)(b + 0x28), v[1]);
        wobjAddPositionZ(*(s32 *)(b + 0x28), v[2]);
        break;
    }
}

void testCamProcLeft(void *arg0) {
    testCamInput(arg0, 0);
    testCamApply(arg0);
}

void testCamInput(void *a, s32 b);
void testCamApply(void *a);
void testCamProcRight(void *arg0) {
    testCamInput(arg0, 1);
    testCamApply(arg0);
}

void testCamProcOther(void *arg0) {
    testCamInput(arg0, 2);
    testCamApply(arg0);
}

void testCamProcBounce(void *arg0) {
    extern s16 lbl_801FEB92, lbl_801FEB94, lbl_801FF69E, lbl_801FF6A0;
    extern void HSD_CObjSetScissor(s32, s16 *);
    extern void HSD_CObjSetViewport(s32, s16 *);
    s32 h = *(s32 *)((u8 *)arg0 + 0x28);
    s16 viewport[4] = { 0, 320, 0, 240 };
    u16 scissor[4] = { 0, 320, 0, 240 };
    s16 x, y;

    if (lbl_801FF69E != 0) {
        lbl_801FEB92 -= 0x18;
        if (lbl_801FEB92 <= 0) {
            lbl_801FEB92 = 0;
            lbl_801FF69E = 0;
        }
    } else {
        lbl_801FEB92 += 0x18;
        if (lbl_801FEB92 >= 0x1400) {
            lbl_801FEB92 -= lbl_801FEB92 - 0x1400;
            lbl_801FF69E = 1;
        }
    }
    if (lbl_801FF6A0 != 0) {
        lbl_801FEB94 -= 0x18;
        if (lbl_801FEB94 <= 0) {
            lbl_801FEB94 = 0;
            lbl_801FF6A0 = 0;
        }
    } else {
        lbl_801FEB94 += 0x18;
        if (lbl_801FEB94 >= 0xF00) {
            lbl_801FEB94 -= lbl_801FEB94 - 0xF00;
            lbl_801FF6A0 = 1;
        }
    }
    x = lbl_801FEB92;
    y = lbl_801FEB94;
    viewport[0] += x >> 4;
    viewport[1] += x >> 4;
    viewport[2] += y >> 4;
    viewport[3] += y >> 4;
    scissor[0] += x >> 4;
    scissor[1] += x >> 4;
    scissor[2] += y >> 4;
    scissor[3] += y >> 4;
    HSD_CObjSetViewport(h, viewport);
    HSD_CObjSetScissor(h, (s16 *)scissor);
    testCamInput(arg0, 0);
    testCamApply(arg0);
}

#pragma push
/* Moves the screen offset with a pad's analog stick, limited to one 320x240 screen. */
static inline void Pad_MoveScreenOffset(s32 port) {
    extern f32 lbl_801FB1DC[];
    extern f32 lbl_801FEB98, lbl_801FEB9C;
    f32 *pad = &lbl_801FB1DC[port * 17]; /* 0x44-byte pad status */
    f32 x = pad[8];
    f32 y = pad[9];
    s32 sign;

    if (x > -0.1f && x < 0.1f) {
        x = 0.0f;
    } else {
        sign = (x > 0.0f) ? 1 : -1;
        x = (x - 0.1f * sign) / 0.9f;
    }
    if (y > -0.1f && y < 0.1f) {
        y = 0.0f;
    } else {
        sign = (y > 0.0f) ? 1 : -1;
        y = (y - 0.1f * sign) / 0.9f;
    }
    lbl_801FEB98 += 3.0f * x;
    if (lbl_801FEB98 < 0.0f) {
        lbl_801FEB98 = 0.0f;
    } else if (lbl_801FEB98 > 320.0f) {
        lbl_801FEB98 = 320.0f;
    }
    lbl_801FEB9C -= 3.0f * y;
    if (lbl_801FEB9C < 0.0f) {
        lbl_801FEB9C = 0.0f;
    } else if (lbl_801FEB9C > 240.0f) {
        lbl_801FEB9C = 240.0f;
    }
}

void testCamProcWindow(void *arg0) {
    extern f32 lbl_801FEB98, lbl_801FEB9C;
    extern void HSD_CObjSetScissor(s32, s16 *);
    extern void HSD_CObjSetViewport(s32, s16 *);
    s32 h = *(s32 *)((u8 *)arg0 + 0x28);
    s16 viewport[4] = { 0, 320, 0, 240 };
    u16 scissor[4] = { 0, 320, 0, 240 };

    Pad_MoveScreenOffset(0);
    viewport[0] += (s32)lbl_801FEB98;
    viewport[1] += (s32)lbl_801FEB98;
    viewport[2] += (s32)lbl_801FEB9C;
    viewport[3] += (s32)lbl_801FEB9C;
    scissor[0] += (s32)lbl_801FEB98;
    scissor[1] += (s32)lbl_801FEB98;
    scissor[2] += (s32)lbl_801FEB9C;
    scissor[3] += (s32)lbl_801FEB9C;
    HSD_CObjSetViewport(h, viewport);
    HSD_CObjSetScissor(h, (s16 *)scissor);
    testCamInput(arg0, 0);
    testCamApply(arg0);
}
#pragma pop

void testCamProcPause(void *arg0) {
    testCamInput(arg0, 0);
    if (lbl_801AA1F8[0] != 0) {
        testCamApply(arg0);
    }
}

u16 testCamAddCount(s16 arg0) {
    extern s16 lbl_801FF69C;
    if (arg0 != 0) {
        lbl_801FF69C += arg0;
    }
    return (u16) lbl_801FF69C;
}

void *testCamCreate(u64 arg0, u32 arg2) {
    extern Fn97778Tbl lbl_80179DA8;
    extern s16 lbl_801FF69C;
    extern u32 lbl_801FF6A4;
    extern u8 lbl_8020000B;
    extern void *testCamCallback(u8, s32, s32);
    extern void HSD_CObjSetScissor(s32, s16 *);
    extern void HSD_CObjSetViewport(s32, s16 *);
    extern void testCamGXProc(char *);
    extern s32 objListLoadCObj(char *, s32, s32);
    extern void GObj_SetupGXLinkMax(s32, void *, s32);
    Fn97778A a = lbl_80179DA8.a;
    Fn97778A b = lbl_80179DA8.b;
    Fn97778C c = lbl_80179DA8.c;
    s32 h;
    u8 *e;
    s32 r30;
    h = GObj_Create(0, 0, 0x80);
    r30 = objListLoadCObj((char *)&c, (s32)&a, (s32)&b);
    gobjSetObj(h, lbl_8020000B, r30);
    if (lbl_801FF6A4 != 0) {
        e = testCamCallback(5, h, lbl_801FF6A4);
    } else {
        e = testCamCallback(5, h, r30);
    }
    if (arg2 & 0x80000000) {
        *(s16 *)(e + 4) = Camera_GetFlagID(arg2);
    } else {
        lbl_801FF69C++;
        *(s16 *)(e + 4) = lbl_801FF69C;
    }
    GObj_SetupGXLinkMax(h, testCamGXProc, 10);
    *(u64 *)(h + 0x20) = arg0;
    if (arg2 & 0x40000000) {
        *(u16 *)(e + 6) |= 2;
    }
    switch ((u8)arg2) {
    case 1:
        HSD_GObj_SetupProc(h, testCamProcRight, 0);
        break;
    case 2:
        HSD_GObj_SetupProc(h, testCamProcOther, 0);
        break;
    case 0x10: {
        s16 scissor[4] = { 0, 320, 0, 240 };
        s16 viewport[4] = { 0, 320, 0, 240 };
        HSD_CObjSetScissor(r30, scissor);
        HSD_CObjSetViewport(r30, viewport);
        HSD_GObj_SetupProc(h, testCamProcLeft, 0);
        break;
    }
    case 0x11: {
        s16 viewport[4] = { 320, 640, 0, 240 };
        s16 scissor[4] = { 320, 640, 0, 240 };
        HSD_CObjSetScissor(r30, scissor);
        HSD_CObjSetViewport(r30, viewport);
        HSD_GObj_SetupProc(h, testCamProcRight, 0);
        break;
    }
    case 0x12: {
        s16 viewport[4] = { 0, 320, 240, 480 };
        s16 scissor[4] = { 0, 320, 240, 480 };
        HSD_CObjSetScissor(r30, scissor);
        HSD_CObjSetViewport(r30, viewport);
        HSD_GObj_SetupProc(h, testCamProcOther, 0);
        break;
    }
    case 0x13: {
        s16 viewport[4] = { 320, 640, 240, 480 };
        s16 scissor[4] = { 320, 640, 240, 480 };
        HSD_CObjSetScissor(r30, scissor);
        HSD_CObjSetViewport(r30, viewport);
        HSD_GObj_SetupProc(h, testCamProcLeft, 0);
        break;
    }
    case 0x80:
        lbl_801FF6A4 = r30;
    case 0x81:
        HSD_GObj_SetupProc(h, testCamProcPause, 0);
        break;
    case 0xF0:
        HSD_GObj_SetupProc(h, testCamProcBounce, 0);
        break;
    case 0xF1:
        HSD_GObj_SetupProc(h, testCamProcWindow, 0);
        break;
    case 0:
        lbl_801FF6A4 = r30;
    default:
        HSD_GObj_SetupProc(h, testCamProcLeft, 0);
        break;
    }
    testCamApply((void *)h);
    return (void *)h;
}

void testLightFreeData(s32 arg0) {
    extern char lbl_801A8760[];
    void heapFree(void *, s32);
    heapFree(lbl_801A8760, arg0);
}

s32 testLightCreate(s32 arg0, u32 arg1) {
    extern void testLightGXProc(void);
    extern void fn_800B1104(void);
    extern HSD_LObj *objListLoadLObj(void *);
    extern f32 lbl_80200FA8;
    extern f32 lbl_80201068;
    extern u8 lbl_80179DA8[];
    void lightDescSet(void *, s32, s32, s32);
    extern void HSD_LObjSetColor(HSD_LObj *, GXColor);
    W97BB4a sp64 = *(W97BB4a *)(lbl_80179DA8 + 0x60);
    f32 sp60 = lbl_80201068;
    W97BB4b sp44 = *(W97BB4b *)(lbl_80179DA8 + 0x74);
    W97BB4b sp28 = *(W97BB4b *)(lbl_80179DA8 + 0x90);
    s32 h;
    HSD_LObj *lobj;
    P97E40 *pk;

    h = GObj_Create(0x6000, 10, 0x80);
    lightDescSet(&sp28, (s32)&sp44, 0, 0);
    lightDescSet(&sp44, 0, (s32)&sp64, (s32)&sp60);
    lobj = objListLoadLObj(&sp28);
    gobjSetObj(h, lbl_8020000A, (s32)lobj);
    pk = (P97E40 *)heapAlloc(lbl_801A8760, 8);
    pk->b = arg1 >> 16;
    pk->a = 0;
    pk->d = 0;
    pk->e = 0;
    GObj_InitUserData((void *)h, 5, testLightFreeData, pk);
    GObj_SetupGXLink(h, testLightGXProc, arg0, arg1 & 0xFF);
    HSD_LObjAddAnimAll(lobj, 0);
    HSD_LObjReqAnimAll(lobj, lbl_80200FA8);
    switch ((arg1 >> 8) & 0xFF) {
    case 1: {
        GXColor color = { 0x80, 0x00, 0x00, 0xFF };
        HSD_LObj *next = (lobj == NULL) ? NULL : lobj->next;
        HSD_LObjSetColor(next, color);
        break;
    }
    case 2: {
        GXColor color = { 0x00, 0x80, 0x00, 0xFF };
        HSD_LObj *next = (lobj == NULL) ? NULL : lobj->next;
        HSD_LObjSetColor(next, color);
        break;
    }
    case 3: {
        GXColor color = { 0x00, 0x00, 0x80, 0xFF };
        HSD_LObj *next = (lobj == NULL) ? NULL : lobj->next;
        HSD_LObjSetColor(next, color);
        break;
    }
    }
    HSD_GObj_SetupProc((void *)h, fn_800B1104, 0);
    return h;
}

s32 lightCountList(void *arg0) {
    u32 *p = *(u32 **)((char *)arg0 + 8);
    s32 i = 0;
    while (*p != 0) {
        p++;
        i++;
    }
    return i;
}

/* A light's NULL-terminated anim list. */
static inline u32 **getLightAnims(E97E40 *desc) {
    u32 **anims = desc->unk4;
    return anims;
}

s32 testLightLoad(s32 arg0, s32 arg1, u32 arg2) {
    extern void testLightGXProc(void);
    extern void fn_800B1104(void);
    extern void gobjAnimAll(void);
    extern s32 objListLoadLObj(void *);
    extern f32 lbl_80200FA8;
    s32 w;
    E97E40 **p;
    s32 obj;
    s32 i;
    u32 **anims;
    s32 count;
    s32 no;
    E97E40 **list;
    s32 n;
    H97E40 *h;
    P97E40 *pk;
    h = assetLoad(arg1, 1);
    if (h == NULL) {
        return 0;
    }
    w = 0;
    p = list = h->unk28->list;
    while (*p != NULL) {
        p++;
        w++;
    }
    n = w;
    for (i = 0; i < n; i++) {
        E97E40 *desc;
        w = GObj_Create(0x6000, 10, 0x80);
        obj = objListLoadLObj(list[i]->unk0);
        gobjSetObj(w, lbl_8020000A, obj);
        pk = (P97E40 *)heapAlloc(lbl_801A8760, 8);
        pk->b = arg2 >> 16;
        pk->a = 0;
        pk->d = 0;
        pk->e = 0;
        GObj_InitUserData((void *)w, 5, testLightFreeData, pk);
        GObj_SetupGXLink(w, testLightGXProc, arg0, 0x80);
        desc = list[i];
        no = 1;
        if (desc->unk4 != NULL) {
            anims = desc->unk4;
            count = 0;
            while (*anims != NULL) {
                anims++;
                count++;
            }
            if (no - 1 < count) {
                HSD_LObjAddAnimAll((void *)obj, (s32)getLightAnims(desc)[no - 1]);
            }
            HSD_LObjReqAnimAll((void *)obj, lbl_80200FA8);
            HSD_GObj_SetupProc((void *)w, gobjAnimAll, 0);
        } else {
            HSD_LObjAddAnimAll((void *)obj, 0);
            HSD_LObjReqAnimAll((void *)obj, lbl_80200FA8);
            HSD_GObj_SetupProc((void *)w, fn_800B1104, 0);
        }
    }
    return n;
}

/* Sends the cube's vertex indices from i on: position, normal and colour share one index. */
static inline void cubeSendIndices(s32 i) {
    for (; i < 14; i++) {
        GXWGFifoF.u8 = i;
        GXWGFifoF.u8 = i;
        GXWGFifoF.u8 = i;
    }
}

void testCubeCallback(s32 arg0) {
    extern s32 __OSCurrHeap;
    extern s32 lbl_801FF6AC;
    extern u32 lbl_801FF6B0;
    s32 OSAllocFromHeap(s32, s32);
    void OSFreeToHeap(s32, s32);
    void GXBeginDisplayList(s32, s32);
    u32 GXEndDisplayList();
    void GXCallDisplayList(s32, u32);
    void DCFlushRange(void *, s32);
    void DCInvalidateRange(void *, s32);

    switch (arg0) {
    case 0: case 1: case 2: case 4: case 5:
        lbl_801FF6AC = OSAllocFromHeap(__OSCurrHeap, 0xA0);
        DCInvalidateRange((void *)lbl_801FF6AC, 0xA0);
        GXBeginDisplayList(lbl_801FF6AC, 0x80);
        GXBegin(0x98, 0, 14);
        cubeSendIndices(0);
        lbl_801FF6B0 = GXEndDisplayList();
        DCFlushRange((void *)lbl_801FF6AC, 0xA0);
        sCubePObjDesc.n_display = lbl_801FF6B0 >> 5;
        sCubePObjDesc.display = (void *)lbl_801FF6AC;
        break;
    case 6: case 7: case 8:
        GXCallDisplayList(lbl_801FF6AC, lbl_801FF6B0);
        break;
    case 14: case 15:
        OSFreeToHeap(__OSCurrHeap, lbl_801FF6AC);
        break;
    }
}

void testGridSendLines(void) {
    s32 i, j;
    for (i = 0; i < 0x65; i++) {
        GXBegin(0xB0, 0, 0x65);
        for (j = 0; j < 0x65; j++) {
            GXWGFifoF.u16 = i * 0x65 + j;
            GXWGFifoF.u16 = i * 0x65 + j;
            GXWGFifoF.u16 = i * 0x65 + j;
        }
    }
    for (i = 0; i < 0x65; i++) {
        GXBegin(0xB0, 0, 0x65);
        for (j = 0; j < 0x65; j++) {
            GXWGFifoF.u16 = i + j * 0x65;
            GXWGFifoF.u16 = i + j * 0x65;
            GXWGFifoF.u16 = i + j * 0x65;
        }
    }
}

/* Uncached view of a cached address. */
static inline s32 gridGetUncached(GridVtx *vtx) {
    return (s32)vtx + 0x40000000;
}

void testGridCallback(s32 arg0, s32 arg1) {
    extern s32 __OSCurrHeap;
    extern s32 lbl_801FF6A8;
    extern s32 lbl_801FF6B4;
    extern u32 lbl_801FF6B8;
    extern u8 *lbl_801FF6C0;
    extern s32 *lbl_801FF6C4;
    s32 OSAllocFromHeap(s32, s32);
    void OSFreeToHeap(s32, s32);
    void GXBeginDisplayList(s32, s32);
    u32 GXEndDisplayList();
    void GXCallDisplayList(s32, u32);
    void DCFlushRange(void *, s32);
    void DCInvalidateRange(void *, s32);
    s32 j, i, k, n;

    switch (arg0) {
    case 0: case 1: case 2: case 4: case 5:
        lbl_801FF6BC = (GridVtx *)OSAllocFromHeap(__OSCurrHeap, 0x1DE2C);
        lbl_801FF6C0 = (u8 *)OSAllocFromHeap(__OSCurrHeap, 0x778B);
        lbl_801FF6C4 = (s32 *)OSAllocFromHeap(__OSCurrHeap, 0x9F64);
        DCInvalidateRange(lbl_801FF6BC, 0x1DE2C);
        DCInvalidateRange(lbl_801FF6C0, 0x778B);
        DCInvalidateRange(lbl_801FF6C4, 0x9F64);
        lbl_801FF6A8 = gridGetUncached(lbl_801FF6BC);
        n = 0;
        k = 0;
        for (i = 0; i < 0x65; i++) {
            for (j = 0; j < 0x65; j++) {
                lbl_801FF6BC[k].x = 100.0f * j + -5000.0f;
                lbl_801FF6BC[k].y = 0.0f;
                lbl_801FF6BC[k].z = -(100.0f * i - 5000.0f);
                lbl_801FF6C0[n] = 0;
                lbl_801FF6C0[n + 1] = 1;
                lbl_801FF6C0[n + 2] = 0;
                lbl_801FF6C4[k] = arg1;
                n += 3;
                k++;
            }
        }
        sGridVtxDesc[0].vertex = lbl_801FF6BC;
        sGridVtxDesc[1].vertex = lbl_801FF6C0;
        sGridVtxDesc[2].vertex = lbl_801FF6C4;
        DCFlushRange(lbl_801FF6BC, 0x1DE2C);
        DCFlushRange(lbl_801FF6C0, 0x778B);
        DCFlushRange(lbl_801FF6C4, 0x9F64);
        lbl_801FF6B4 = OSAllocFromHeap(__OSCurrHeap, 0x4EEA0);
        DCInvalidateRange((void *)lbl_801FF6B4, 0x4EEA0);
        GXBeginDisplayList(lbl_801FF6B4, 0x4EE80);
        testGridSendLines();
        lbl_801FF6B8 = GXEndDisplayList();
        DCFlushRange((void *)lbl_801FF6B4, 0x4EEA0);
        sGridPObjDesc.n_display = lbl_801FF6B8 >> 5;
        sGridPObjDesc.display = (void *)lbl_801FF6B4;
        break;
    case 6: case 7: case 8:
        GXCallDisplayList(lbl_801FF6B4, lbl_801FF6B8);
        break;
    case 14: case 15:
        OSFreeToHeap(__OSCurrHeap, (s32)lbl_801FF6BC);
        OSFreeToHeap(__OSCurrHeap, (s32)lbl_801FF6C0);
        OSFreeToHeap(__OSCurrHeap, (s32)lbl_801FF6C4);
        OSFreeToHeap(__OSCurrHeap, lbl_801FF6B4);
        break;
    }
}

extern char HSD_GObj_JObjCallback[];
extern s32 testModelCallback(u8, u32);
extern s32 objListLoadJObj();

/* Number of entries in the DObj list testModelCallback returns. */
static inline u32 list_getCount(u8 *list) {
    return *(u32 *)(list + 0x14);
}

/* Entry i of that list. */
static inline s32 *list_getDObj(u8 *list, u32 i) {
    return (*(s32 ***)(list + 0x18))[i];
}

/* Adds render flags to a material and recompiles its TEV setup. */
static inline void mobj_addFlags(u32 mobj, u32 flags) {
    HSD_MObjSetFlags(mobj, fn_8013DFC8(mobj) | flags);
    HSD_MObjCompileTev(mobj);
}

void testModelLoad(s32 arg0, s32 arg1, u32 arg2) {
    s32 sp20[2];
    s32 sp1C;
    u8 *list;
    u32 j;
    s32 *dobj;
    u32 mobj;
    s32 i;
    s32 n29;
    s32 n28;
    u32 ***obj;
    u32 **arr;
    u8 *t;

    t = assetLoad(arg1, 1);
    if (t == 0) return;
    obj = *(u32 ****)(t + 0x28);
    arr = *obj;
    for (i = 0; i < ptrListCount((u32 **)obj); i++) {
        n28 = objListLoadJObj(*arr[i]);
        n29 = GObj_Create(0x8000, 0x1E, 0x80);
        gobjSetObj(n29, lbl_80200009, n28);
        if (arg2 == 0) {
            list = (u8 *)testModelCallback(5, n29);
            for (j = 0; j < list_getCount(list); j++) {
                dobj = list_getDObj(list, j);
                if (dobj != 0) {
                    mobj = dobj ? dobj[2] : 0;
                    if (mobj != 0) {
                        mobj_addFlags(mobj, 0x40000000);
                    }
                }
            }
        }
        GObj_SetupGXLink(n29, HSD_GObj_JObjCallback, arg0, 0x80);
        jobjCountPolygons(n28, sp20, &sp1C);
    }
}

void testModelInitData(u8 *arg0, Out98 *arg1) {
    extern void jobjCountReset(void);
    extern u32 jobjCountGet(s32);
    extern void *jobjFindNth(u32, u32, s32);
    extern void jobjCountTree(u32, s32);
    extern Node98 **OSAllocFromHeap(s32, s32);
    extern Node98 *HSD_JObjGetDObj(void *);
    extern void DCInvalidateRange(void *, s32);
    extern s32 __OSCurrHeap;
    extern f32 lbl_80200FA8;
    Node98 *p;
    u32 n;
    u32 jobj;
    u32 i, cnt;
    arg1->b = 0;
    arg1->a = 0;
    arg1->d = 0;
    arg1->c = 0;
    arg1->f = lbl_80200FA8;
    arg1->u0 = 0;
    arg1->u1 = 0;
    if (arg0 != 0) {
        jobj = *(u32 *)(arg0 + 0x28);
    }
    if (jobj != 0) {
        jobjCountReset();
        jobjCountTree(jobj, 0xFF);
        n = jobjCountGet(0);
        arg1->count = jobjCountGet(1);
        arg1->arr = OSAllocFromHeap(__OSCurrHeap, arg1->count * 4);
        DCInvalidateRange(arg1->arr, arg1->count * 4);
        for (cnt = i = 0; i < n; i++) {
            jobjCountReset();
            for (p = HSD_JObjGetDObj(jobjFindNth(jobj, i, 0)); p != 0; p = Node98_GetNext(p)) {
                if (cnt >= arg1->count) {
                    /* GUESS: a report that the list is full; without one, blt + b becomes a single bge */
                    MODEL_REPORT(i);
                    break;
                }
                arg1->arr[cnt] = p;
                cnt++;
            }
        }
    } else {
        arg1->count = 0;
        arg1->arr = 0;
    }
}

/* initial values of the locals in testPrimTask, one group per debug primitive (part of lbl_80179DA8) */
typedef struct { GridVtx v[5]; } Fan98E58;
typedef struct { u32 c[5]; } FanColors98E58;
typedef struct { f32 st[4][2]; } SpriteUV98E58;
typedef struct { GridVtx v[10]; } Strip98E58;
typedef struct { u32 c[10]; } StripColors98E58;
typedef struct {
    u8 pad0[0x1AC];
    GridVtx lineStart;
    GridVtx lineEnd;
    Fan98E58 fan;
    FanColors98E58 fanColors;
    GridVtx spritePos;
    SpriteUV98E58 spriteUV;
    Strip98E58 strip;
    StripColors98E58 stripColors;
    GridVtx boxMin;
    GridVtx boxMax;
    GridVtx centre;
} PrimTable98E58;

extern void taskDelete();
s32 testPrimTask(s32 *arg0, u32 arg1) {
    extern void taskDelete(void);
    extern void spriteCurSetTexFlags(s8);
    extern void spriteCurSetUV(f32 (*)[2]);
    extern void primAddLine(GridVtx *, GridVtx *, s32, s32, s8, s32);
    extern void primAddLineStrip(GridVtx *, u32 *, u16, u8, u16);
    extern void primAddSprite(u16, GridVtx *, f32 *, s32, u32, s32, void *, u16, f32);
    extern void primAddTriFan(void *, s32, void *, void *, void *, u16, u32, s32, u16);
    extern void dbgDrawAxes(void *, void *, f32);
    extern void dbgDrawBox(s32, void *, GridVtx *, GridVtx *, u32, u32);
    extern void dbgDrawCross(void *, GridVtx *, s32, f32);
    extern void dbgDrawCircle(s32, GridVtx *, s32, f32);
    extern void PSMTXRotRad(void *, s32, f32);
    extern char lbl_80189460[];
    extern u8 lbl_80179DA8[];
    extern u32 lbl_801FF6C8;
    extern f32 lbl_801FF6CC;
    extern u8 lbl_801FF6D0;
    extern s32 lbl_801FF698;
    extern f32 lbl_801FEBA0, lbl_801FEBA4;
    extern u16 lbl_801FEBA8;
    char *b = lbl_80189460;
    PrimTable98E58 *t = (PrimTable98E58 *)lbl_80179DA8;
    f32 w, h, x, y;

    if (arg1 != 0) {
        if (arg1 & 1) {
            *arg0 = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (*arg0) {
    case 0:
        *arg0 += 1;
        break;
    case 1:
        if (lbl_801AA1F8[0] == 0) {
            lbl_801FF6C8 += 1;
        }
        {
            GridVtx start = t->lineStart;
            GridVtx end = t->lineEnd;
            primAddLine(&start, &end, 0xFF000040, 0xFFFF, 6, 0);
        }
        {
            Fan98E58 fan = t->fan;
            FanColors98E58 colors = t->fanColors;
            primAddLineStrip(fan.v, colors.c, 5, 6, 0x200);
        }
        {
            GridVtx pos = t->spritePos;
            f32 size[2] = { 32.0f, 32.0f };
            SpriteUV98E58 uv = t->spriteUV;
            primAddSprite(1, &pos, size, -0x40, 0x10000000, lbl_801FF6D0 << 8, NULL, 0x636, 0.0f);
            uv.st[0][1] += lbl_801FF6CC;
            uv.st[1][1] += lbl_801FF6CC;
            uv.st[2][1] += lbl_801FF6CC;
            uv.st[3][1] += lbl_801FF6CC;
            primAddSprite(0x71, &pos, size, -0xC0, 0x9010, (lbl_801FF6D0 << 8) | 0x10000, &uv, 0x236, 0.0f);
            uv.st[0][0] += lbl_801FF6CC;
            uv.st[1][0] += lbl_801FF6CC;
            uv.st[2][0] += lbl_801FF6CC;
            uv.st[3][0] += lbl_801FF6CC;
            pos.x = 64.0f;
            primAddSprite(0x31, &pos, size, -0xC0, 0x9010, (lbl_801FF6D0 << 8) | 0x20000, &uv, 0x236, 0.0f);
            pos.x = -64.0f;
            primAddSprite(9, &pos, size, -0xC0, 0x4000, 0, NULL, 0x236, (f32)(lbl_801FF6C8 * 8 % 360));
            pos.z += 64.0f;
            primAddSprite(9, &pos, size, -0xC0, 0x4000, 0, NULL, 0x236, (f32)(lbl_801FF6C8 * 8 % 360));
            pos.z += 64.0f;
            primAddSprite(9, &pos, size, -0xC0, 0x4000, 0, NULL, 0x236, (f32)(lbl_801FF6C8 * 8 % 360));
            pos.z += 64.0f;
            primAddSprite(9, &pos, size, -0xC0, 0x4000, 0, NULL, 0x236, (f32)(lbl_801FF6C8 * 8 % 360));
            pos.z = 0.0f;
            pos.x = 128.0f;
            primAddSprite(0x29, &pos, size, -0xC0, 0x9010, (lbl_801FF6D0 << 8) | 0x50000, NULL, 0x236, (f32)(lbl_801FF6C8 * 8 % 360));
        }
        if (lbl_801AA1F8[0] == 0) {
            lbl_801FF6CC += 0.01f;
            if (lbl_801FF6CC > 1.0f) {
                lbl_801FF6CC = 0.0f;
            }
            if (lbl_801FF698 % 60 == 0) {
                lbl_801FF6D0++;
            }
        }
        {
            Strip98E58 strip = t->strip;
            StripColors98E58 colors = t->stripColors;
            f32 rot[4];
            f32 pos[3];
            f32 scale[2];
            pos[0] = rot[0] = pos[1] = rot[1] = 0.0f;
            pos[2] = -64.0f;
            rot[2] = 0.0f;
            rot[3] = (f32)(lbl_801FF6C8 % 360);
            scale[0] = 0.9f;
            scale[1] = 0.9f;
            primAddTriFan(&strip, -0x80, scale, rot, pos, 10, 0x10000000, 0, 0x716);
        }
        {
            GridVtx boxMin = t->boxMin;
            GridVtx boxMax = t->boxMax;
            f32 mtx[3][4];
            PSMTXRotRad(mtx, 'y', 0.017453292f * (f32)(lbl_801FF6C8 * 8 % 360));
            mtx[0][3] = 0.0f;
            mtx[1][3] = -32.0f;
            mtx[2][3] = 32.0f;
            dbgDrawAxes(NULL, mtx, 1.0f);
            dbgDrawBox(0, mtx, &boxMin, &boxMax, -1, 0x1C0000);
        }
        {
            GridVtx centre = t->centre;
            dbgDrawCross(NULL, &centre, -0x80, 1.0f);
            dbgDrawCircle(0, &centre, -1, 16.0f);
        }
        w = lbl_801FEBA8 / 640.0f;
        h = lbl_801FEBA8 / 480.0f;
        x = lbl_801FEBA0 / 640.0f - w / 2.0f;
        y = lbl_801FEBA4 / 480.0f - h / 2.0f;
        ((f32 (*)[2])(b + 0xC600))[0][0] = x;
        ((f32 (*)[2])(b + 0xC600))[0][1] = y;
        ((f32 (*)[2])(b + 0xC600))[1][0] = x + w;
        ((f32 (*)[2])(b + 0xC600))[1][1] = y;
        ((f32 (*)[2])(b + 0xC600))[2][0] = x + w;
        ((f32 (*)[2])(b + 0xC600))[2][1] = y + h;
        ((f32 (*)[2])(b + 0xC600))[3][0] = x;
        ((f32 (*)[2])(b + 0xC600))[3][1] = y + h;
        spriteBeginCentered(0, 4);
        spriteCurFlagsOr(0x1000);
        spriteCurSetPos(lbl_801FEBA0, lbl_801FEBA4);
        spriteCurSetSize(lbl_801FEBA8, lbl_801FEBA8);
        spriteCurSetTexFlags(0x10);
        spriteCurSetUV((f32 (*)[2])(b + 0xC600));
        spriteCurClear();
        if (lbl_801AA1F8[0] == 0) {
            lbl_801FEBA0 += 4.0f * *(f32 *)(lbl_801A8C74 + 4);
            lbl_801FEBA4 -= 4.0f * *(f32 *)(lbl_801A8C74 + 8);
        }
        break;
    case 0xF0:
        *arg0 = 0xF1;
    case 0xF1:
        taskDelete();
        break;
    }
    return 0;
}

s32 testTextTask(s32 *arg0, u32 arg1) {
    extern void taskDelete(void);
    extern void spriteBeginCentered(s32, s32);
    extern void spriteCurFlagsOr(s32);
    extern void spriteCurSetPos(s32, s32);
    extern void spriteCurSetZ(s32);
    extern void spriteCurSetSize(s32, s32);
    extern void spriteCurSetRot(s32, f32);
    extern void spriteCurClear(void);
    extern void textPutStringPtr(void *);
    extern void textPutSize(s32, s32);
    extern void textPutColor(s32);
    extern void textPutPos(s32, s32);
    extern void textPutScissor(s32, s16, s32, s32);
    extern void textPutPushPos(s32, s32);
    extern void textPutPopPos(void);
    extern void textPutSprite(s32, s32, s32, s32, s32, s32, s32);
    extern void primFlagsOr(s32);
    extern void primFlagsAnd(s32);
    extern void primAddDisc(void *, s32, f32 *, s32, s32, s32, s32, f32, f32);
    extern char lbl_80189460[];
    extern u32 lbl_801A8C34[];
    extern u8 lbl_801A8C74[];
    extern s16 lbl_801AA1F8[];
    extern u8 lbl_801FAEA0[];
    extern char lbl_801FEBAC, lbl_801FEBB4, lbl_801FEBBC, lbl_801FEBC4, lbl_801FEBCC, lbl_801FEBD4;
    extern u32 lbl_801FF6D4;
    extern f32 lbl_801FF6D8;
    extern f32 lbl_80200FA8;
    extern f32 lbl_80200FBC;
    extern f32 lbl_802010A4;
    extern f32 lbl_802010C0;
    extern f32 lbl_802010C4;
    f32 sp10[2];
    char *b = lbl_80189460;

    if (arg1 != 0) {
        if (arg1 & 1) {
            *arg0 = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (*arg0) {
    case 0:
        lbl_801FF6D4 = 0;
        lbl_801FF6D8 = lbl_80200FA8;
        *arg0 += 1;
        break;
    case 1:
        if (lbl_801AA1F8[0] == 0) {
            lbl_801FF6D4 += 1;
        }
        textPutPos(0x10, 0x40);
        textPutSize(0x10, 0x10);
        textPutColor(-0x80);
        textPutStringPtr(&lbl_801FEBAC);
        textPutStringPtr(&lbl_801FEBB4);
        textPutScissor((lbl_801FF6D4 % 640) - 0x80, lbl_801FF6D4 % 640, 0xF0, 0x140);
        textPutSprite(0x4000, (lbl_801FF6D4 % 640) - 0x88, 0xE8, -0x80, 0x90, 0x60, 0);
        textPutPushPos((lbl_801FF6D4 % 640) - 0x80, 0x170 - (u8)lbl_801FF6D4);
        textPutStringPtr(&lbl_801FEBBC);
        textPutStringPtr(b + 0xC6D4);
        textPutStringPtr(&lbl_801FEBC4);
        textPutScissor(0x140, 0x1C0, 0x12C, 0x17C);
        textPutSprite(0, 0x138, 0x124, 0x80, 0x90, 0x60, 0);
        textPutPushPos(0x140, 0x1AC - (u8)lbl_801FF6D4);
        textPutStringPtr(&lbl_801FEBBC);
        textPutStringPtr(b + 0xC6E0);
        textPutStringPtr(b + 0xC6EC);
        textPutStringPtr(b + 0xC6F8);
        textPutStringPtr(&lbl_801FEBCC);
        textPutPopPos();
        textPutScissor(0, 0, 0, 0);
        textPutStringPtr(b + 0xC6D4);
        textPutStringPtr(&lbl_801FEBC4);
        textPutStringPtr(b + 0xC6D4);
        textPutStringPtr(&lbl_801FEBCC);
        textPutPopPos();
        textPutScissor(0, 0x280, 0, 0x1E0);
        textPutStringPtr(&lbl_801FEBB4);
        textPutStringPtr(&lbl_801FEBD4);
        spriteBeginCentered(0x4000, 0);
        spriteCurSetPos(0x140, 0xF0);
        spriteCurFlagsOr(0x4000);
        spriteCurClear();
        spriteBeginCentered(0x9010, 4);
        spriteCurSetPos(0x140, 0xF0);
        spriteCurSetSize(0x2D0, 0x2D0);
        spriteCurSetZ(-0x2710);
        {
            f32 t = lbl_802010C0;
            spriteCurSetRot(0x200, t);
        }
        spriteCurSetRot(0x800, (f32)(lbl_801FF6D4 * 2));
        spriteCurClear();
        if (lbl_801AA1F8[0] == 0) {
            f32 k = lbl_802010C4;
            *(f32 *)(b + 0xC6C8) = k * *(f32 *)(lbl_801A8C74 + 4) + *(f32 *)(b + 0xC6C8);
            *(f32 *)(b + 0xC6D0) = -(k * *(f32 *)(lbl_801A8C74 + 8) - *(f32 *)(b + 0xC6D0));
        }
        sp10[0] = lbl_80200FBC;
        sp10[1] = lbl_80200FBC;
        primFlagsOr(1);
        primAddDisc(b + 0xC6C8, -1, sp10, 0x20, 0x10000000, 0, 0x700, lbl_802010A4, lbl_80200FA8);
        primFlagsAnd(-2);
        if (lbl_801A8C34[9] & 0x10) {
            if (lbl_801A8C34[10] & 4) {
                lbl_801FAEA0[0x50] = 0;
            }
            if (lbl_801A8C34[10] & 8) {
                lbl_801FAEA0[0x50] = 1;
            }
        }
        break;
    case 0xF0:
        *arg0 = 0xF1;
    case 0xF1:
        taskDelete();
        break;
    }
    return 0;
}

typedef struct JObj99AF8 {
    u8 pad0[0x10];
    struct JObj99AF8 *child;
    u8 pad14[0x64];
    void *unk78;
} JObj99AF8;
typedef struct { u8 pad0[0xA8]; JObj99AF8 *jobj; u8 padAC[8]; } Joint99AF8;
typedef struct {
    u8 pad0[0x10];
    JObj99AF8 *unk10;
    u8 pad14[0x10];
    f32 unk24[4];
    f32 unk34[4];
    u8 pad44[0xC];
    void *unk50;
    u8 pad54[0x2C];
} Bone99AF8;
typedef struct { u8 pad0[0x34]; s32 count; Joint99AF8 *joints; u8 pad3C[0xC4]; Bone99AF8 *bones; } Model99AF8;
typedef struct { u8 pad0[0x48]; Model99AF8 *unk48; u8 pad4C[0x2C]; Model99AF8 *unk78; u8 pad7C[0x8C]; Model99AF8 *unk108; } Player99AF8;
typedef struct { s32 state; s32 unk4; u32 unk8; Player99AF8 *unkC; Player99AF8 *unk10; s32 joint; s32 unk18, unk1C, unk20, unk24; } Work99AF8;

static inline JObj99AF8 *JObj_GetChild(JObj99AF8 *jobj) {
    return jobj == NULL ? NULL : jobj->child;
}

static inline JObj99AF8 *getJointObj(Joint99AF8 *joints, s32 index) {
    return joints[index].jobj;
}

/* fields of the screen effect settings (lbl_801FF6E4): alpha in bits 8-15, mode in bits 4-7 */
static inline u8 getEffectAlpha(s32 settings) {
    return (settings >> 8) & 0xFF;
}

static inline u8 getEffectMode(s32 settings) {
    return settings & 0xF0;
}

static inline void setVec3(f32 *v, f32 x, f32 y, f32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

/* angle of the joint markers: swings between -20 and 20 degrees */
static inline f32 getMarkerAngle(s32 time) {
    if (time % 80 >= 40) {
        return 60.0f - (f32)(time % 80);
    }
    return -20.0f + (f32)(time % 80);
}

s32 testBoneTask(Work99AF8 *arg0, u32 arg1) {
    extern void spriteBegin(s32, s32);
    extern void spriteCurSetTexFlags(s8);
    extern void spriteCurSetRGB(u8, u8, u8);
    extern void spriteCurSetAlpha(u8);
    extern void primFlagsOr(s32);
    extern void primFlagsAnd(s32);
    extern void primAddTriFan(void *, s32, void *, void *, void *, u16, u32, s32, u16);
    extern void primAddDisc(f32 *, u32 *, f32 *, u8, u32, s32, u16, f32, f32);
    extern void dbgDrawAxes(void *, void *, f32);
    extern void vec4Zero(f32 *);
    extern void mtxGetTrans(void *, void *);
    extern void mtxMultVecSR(f32 *, void *, f32 *);
    extern s32 jobjGetMtx(JObj99AF8 *);
    extern void axisToRot(f32 *, f32 *);
    extern void boneUpdate(Model99AF8 *, Player99AF8 *);
    extern Strip98E58 lbl_8017A0AC;
    extern char lbl_80195B84[], lbl_80195B90[];
    extern u8 lbl_801FEBD9, lbl_801FEBDA;
    extern s32 lbl_801FF6DC;
    extern u32 lbl_801FF6E0;
    extern s32 lbl_801FF6E4;

    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0->state = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (arg0->state) {
    case 0:
        arg0->unk18 = 0;
        arg0->unk1C = 0;
        arg0->unk20 = 0;
        arg0->unk24 = 0;
        arg0->unk4 = 0;
        arg0->joint = 5;
        arg0->state++;
    case 1:
        if ((arg0->unkC = *(Player99AF8 **)((u8 *)&lbl_801AAFF8 + 0x668)) == NULL) {
            break;
        }
        arg0->unk8 = 2;
        if (arg0->unkC->unk48 != NULL) {
            if (arg0->unkC->unk48->count != 0) {
                MODEL_REPORT("%d %x\n", arg0->unkC->unk48->count, arg0->unkC->unk48->joints);
            }
        } else {
            arg0->unk8--;
        }
        if (arg0->unkC->unk78 != NULL) {
            if (arg0->unkC->unk78->count != 0) {
                MODEL_REPORT("%d %x\n", arg0->unkC->unk78->count, arg0->unkC->unk78->joints);
            }
        } else {
            arg0->unk8--;
        }
        if (arg0->unk8 < 2) {
            break;
        }
        if ((arg0->unk10 = *(Player99AF8 **)((u8 *)&lbl_801AAFF8 + 0x66C)) != NULL) {
            Model99AF8 *model = arg0->unkC->unk48;
            Model99AF8 *otherModel = arg0->unk10->unk48;
            Bone99AF8 *bone = &model->bones[6];
            Joint99AF8 *joint = &otherModel->joints[6];
            bone->unk10 = joint->jobj;
            arg0->state++;
        }
        break;
    case 2: {
        Model99AF8 *model;
        Joint99AF8 *joints;
        if ((model = arg0->unkC->unk108) == NULL) {
            break;
        }
        if ((lbl_801A8C34[9] & 0x800) && (lbl_801A8C34[10] & 0x200)) {
            arg0->unk4 ^= 1;
        }
        if (lbl_801AA1F8[0] != 0 && arg0->unk4 != 0) {
            boneUpdate(model, arg0->unkC);
        }
        if (model->count == 0) {
            break;
        }
        if (lbl_801A8C34[8] & 1) {
            arg0->joint--;
            if (arg0->joint < 0) {
                arg0->joint = model->count - 1;
            }
        } else if (lbl_801A8C34[8] & 2) {
            arg0->joint++;
        }
        if (arg0->joint >= model->count) {
            arg0->joint = 0;
        }
        joints = model->joints;
        if (joints != NULL) {
            JObj99AF8 *jobj;
            void *handMtx;
            if ((jobj = joints[arg0->joint].jobj) != NULL) {
                Bone99AF8 *bones = model->bones;
                void *mtx = (void *)jobjGetMtx(jobj);
                void *unk78 = jobj->unk78;
                dbgSetPos(0x10, 0xF0, 0);
                jobjGetMtx(JObj_GetChild(jobj));
                if (unk78 != NULL && bones[arg0->joint].unk50 != NULL) {
                    dbgDrawAxes(NULL, mtx, 1.0f);
                    if (lbl_801A8C34[10] & 0x10) {
                        vec4Zero(bones[arg0->joint].unk24);
                        vec4Zero(bones[arg0->joint].unk34);
                    }
                    if (lbl_801FF6E0 & 1) {
                        s32 i;
                        f32 angle;
                        GridVtx pos;
                        f32 size[3];
                        u32 colors[18];
                        if (lbl_801FF6DC & 0x200) {
                            colors[0] = 0xFFFF00FF;
                            angle = 0.0f;
                            for (i = 0; i < 17; i++) {
                                colors[i + 1] = 0;
                                if (angle >= 360.0f) {
                                    angle -= 360.0f;
                                }
                                angle += 22.5f;
                            }
                            for (i = 3; i < 21; i++) {
                                if (getJointObj(joints, i) != NULL) {
                                    mtxGetTrans((void *)jobjGetMtx(getJointObj(joints, i)), &pos);
                                    primAddDisc(&pos.x, colors, NULL, 0x10, 0, 0, 0x226, 3.2f, angle);
                                }
                            }
                        }
                        size[0] = 1.0f;
                        size[1] = 0.9f;
                        colors[0] = 0xFFFFFFC0;
                        angle = 0.0f;
                        for (i = 0; i < 17; i++) {
                            colors[i + 1] = 0xFFFFFF00;
                            if (angle >= 360.0f) {
                                angle -= 360.0f;
                            }
                            angle += 22.5f;
                        }
                        if (lbl_801FF6E0 & 2) {
                            angle = getMarkerAngle(lbl_801FF6DC);
                        } else {
                            angle = 0.0f;
                        }
                        for (i = 3; i < 21; i++) {
                            if (getJointObj(joints, i) != NULL) {
                                mtxGetTrans((void *)jobjGetMtx(getJointObj(joints, i)), &pos);
                                primAddDisc(&pos.x, colors, size, 0x10, 0x10000000, 0, 0x616, 3.2f, angle);
                            }
                        }
                        if (arg0->unk10->unk108 != NULL && arg0->unk10->unk108->count != 0) {
                            Joint99AF8 *other = arg0->unk10->unk108->joints;
                            if (other != NULL && other[arg0->joint].jobj != NULL && (void *)jobjGetMtx(other[arg0->joint].jobj) != NULL) {
                                colors[0] = lbl_801FEBD9 | 0xFFFF0000;
                                angle = 0.0f;
                                for (i = 0; i < 17; i++) {
                                    colors[i + 1] = lbl_801FEBDA;
                                    if (angle >= 360.0f) {
                                        angle -= 360.0f;
                                    }
                                    angle += 22.5f;
                                }
                                if (lbl_801FF6E0 & 2) {
                                    angle = getMarkerAngle(lbl_801FF6DC);
                                } else {
                                    angle = 0.0f;
                                }
                                for (i = 3; i < 21; i++) {
                                    if (getJointObj(other, i) != NULL) {
                                        mtxGetTrans((void *)jobjGetMtx(getJointObj(other, i)), &pos);
                                        primAddDisc(&pos.x, colors, size, 0x10, 0x20000000, 0, 0x626, 3.2f, angle);
                                    }
                                }
                            }
                        }
                    }
                    if ((lbl_801A8C34[9] & 0x810) == 0x810) {
                        if ((lbl_801FF6E0 & 1) && (lbl_801A8C34[10] & 0x400)) {
                            lbl_801FF6E0 ^= 2;
                        }
                        if (lbl_801A8C34[10] & 0x400) {
                            lbl_801FF6E0 ^= 1;
                        }
                    }
                }
                dbgMoveTo(0x10, 0x178);
                dbgPrintf(lbl_80195B84, arg0->unk4, arg0->joint);
                dbgSetPos(0, 0, 1);
            } else {
                if (lbl_801FF6E4 & 0x40000) {
                    s32 degrees;
                    Strip98E58 strip = lbl_8017A0AC;
                    f32 rot[4];
                    f32 centre[3];
                    f32 scale[2];
                    JObj99AF8 *leftHand;
                    JObj99AF8 *rightHand;
                    scale[0] = 0.5f;
                    scale[1] = 0.5f;
                    primFlagsOr(1);
                    if ((leftHand = getJointObj(joints, 10)) != NULL) {
                        handMtx = (void *)jobjGetMtx(leftHand);
                        setVec3(rot, 1.0f, 0.0f, 0.0f);
                        mtxMultVecSR(rot, handMtx, rot);
                        axisToRot(rot, rot);
                        degrees = lbl_801FF6DC * 8 % 360;
                        rot[3] = (f32)degrees;
                        mtxGetTrans(handMtx, centre);
                        primAddTriFan(&strip, -1, scale, rot, centre, 10, 0x10000000, 0, 0x716);
                    }
                    if ((rightHand = getJointObj(joints, 14)) != NULL) {
                        handMtx = (void *)jobjGetMtx(rightHand);
                        setVec3(rot, 1.0f, 0.0f, 0.0f);
                        mtxMultVecSR(rot, handMtx, rot);
                        axisToRot(rot, rot);
                        degrees = lbl_801FF6DC * 8 % 360;
                        rot[3] = (f32)degrees;
                        mtxGetTrans(handMtx, centre);
                        primAddTriFan(&strip, -1, scale, rot, centre, 10, 0x10000000, 0, 0x716);
                    }
                    primFlagsAnd(-2);
                }
                if (lbl_801A8C34[10] & 0x800) {
                    lbl_801FF6E4 ^= 0x10000;
                    if (lbl_801FF6E4 & 0x10000) {
                        lbl_801FF6E4 ^= 0x40000;
                    }
                }
                if (lbl_801FF6E4 & 0x10000) {
                    s32 blend;
                    s32 mode;
                    dbgSetPos(0x10, 0xF0, 0);
                    dbgMoveTo(0x10, 0x168);
                    dbgPrintf(lbl_80195B90, getEffectAlpha(lbl_801FF6E4), lbl_801FF6E4);
                    dbgSetPos(0, 0, 1);
                    spriteBegin(0, 3);
                    blend = lbl_801FF6E4 & 0xF;
                    switch (blend) {
                    default:
                        lbl_801FF6E4 &= ~0xF;
                    case 0:
                        spriteCurFlagsOr(6);
                        break;
                    case 1:
                        spriteCurFlagsOr(0x16);
                        break;
                    case 2:
                        spriteCurFlagsOr(0x26);
                        break;
                    case 3:
                        spriteCurFlagsOr(0x36);
                        break;
                    case 4:
                        spriteCurFlagsOr(0x46);
                        break;
                    case 5:
                        spriteCurFlagsOr(0x56);
                        break;
                    }
                    if (lbl_801A8C34[9] & 0x100) {
                        if (lbl_801A8C34[10] & 4) {
                            lbl_801FF6E4 += 1;
                        } else if (lbl_801A8C34[10] & 8) {
                            lbl_801FF6E4 += 0x10;
                        }
                        if ((lbl_801FF6E4 & 0xF0) > 0x80) {
                            lbl_801FF6E4 &= ~0xF0;
                        }
                    } else {
                        u8 alpha = getEffectAlpha(lbl_801FF6E4);
                        lbl_801FF6E4 &= ~0xFF00;
                        if (lbl_801A8C34[10] & 4) {
                            alpha += 0x10;
                        } else if (lbl_801A8C34[10] & 8) {
                            alpha -= 0x10;
                        }
                        lbl_801FF6E4 |= alpha << 8;
                    }
                    spriteCurSetPos(0, 0);
                    spriteCurSetSize(0x280, 0x1E0);
                    spriteCurSetAlpha(getEffectAlpha(lbl_801FF6E4));
                    mode = getEffectMode(lbl_801FF6E4);
                    switch (mode) {
                    case 0:
                        spriteCurSetTexFlags(0x10);
                        break;
                    case 0x10:
                        spriteCurSetTexFlags(0x20);
                        break;
                    case 0x30:
                        spriteCurSetTexFlags(0x10);
                        spriteCurSetRGB(0, 0, 0);
                        break;
                    case 0x40:
                        spriteCurSetTexFlags(0x20);
                        spriteCurSetRGB(0, 0, 0);
                        break;
                    case 0x50:
                        spriteCurSetRGB(0, 0, 0);
                        break;
                    case 0x60:
                        spriteCurSetTexFlags(0x10);
                        spriteCurSetRGB(0x80, 0x80, 0x80);
                        break;
                    case 0x70:
                        spriteCurSetTexFlags(0x20);
                        spriteCurSetRGB(0x80, 0x80, 0x80);
                        break;
                    case 0x80:
                        spriteCurSetRGB(0x80, 0x80, 0x80);
                        break;
                    }
                    spriteCurClear();
                }
            }
        }
        if (lbl_801AA1F8[0] == 0) {
            lbl_801FF6DC++;
        }
        break;
    }
    case 0xF0:
        arg0->state = 0xF1;
    case 0xF1:
        taskDelete(arg0);
        break;
    }
    return 0;
}

extern f32 lbl_80200FA8, lbl_802010DC, lbl_80201074, lbl_80201018, lbl_802010D4, lbl_80201080, lbl_802010E0, lbl_802010E4, lbl_802010E8;
void fadeStart(s16, u16);
void fadeSetHold(s16);
void fadeTo(u32, f32, f32);
void fadeFromTo(u32, f32, f32, f32);
void fadeSetLayer(s8);
void fadeFlagsOr(s32);
u8 fadeGetDone(void);
u16 fadeGetHold(void);
s32 testFadeTask(s32 *p, u32 arg1) {
    if (arg1 != 0) {
        if (arg1 & 1) {
            p[0] = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (p[0]) {
    case 0:
        p[1] = -1;
        p[0] = p[0] + 1;
        break;
    case 1:
        if ((lbl_801A8C34[9] & 0x810) == 0x810 && (lbl_801A8C34[10] & 0x100)) {
            p[1] = p[1] + 1;
            switch (p[1]) {
            default:
                p[1] = 0;
            case 0: case 1:
                fadeStart(0, 0x1438);
                fadeFromTo(1, lbl_802010DC, lbl_80200FA8, lbl_80200FA8);
                fadeFromTo(2, lbl_80201074, lbl_80200FA8, lbl_80200FA8);
                break;
            case 2: case 3:
                fadeStart(0, 0x1438);
                fadeFromTo(1, lbl_80201018, lbl_80200FA8, lbl_80200FA8);
                fadeFromTo(2, lbl_80201074, lbl_80200FA8, lbl_80200FA8);
                break;
            case 4: case 5:
                fadeStart(0, 0x14B8);
                fadeFromTo(1, lbl_802010DC, lbl_80200FA8, lbl_80200FA8);
                fadeFromTo(2, lbl_80201074, lbl_80200FA8, lbl_80200FA8);
                break;
            case 6: case 7:
                fadeStart(0, 0x1428);
                fadeFromTo(1, lbl_802010DC, lbl_80200FA8, lbl_80200FA8);
                break;
            case 8: case 9:
                fadeStart(0, 0x1428);
                fadeFromTo(1, lbl_80201018, lbl_80200FA8, lbl_80200FA8);
                break;
            case 10: case 11:
                fadeStart(0, 0x14A8);
                fadeFromTo(1, lbl_802010DC, lbl_80200FA8, lbl_80200FA8);
                break;
            }
            fadeFromTo(0, lbl_80200FA8, lbl_802010DC, lbl_802010D4);
            fadeFromTo(3, lbl_80201080, lbl_802010E0, lbl_802010E4);
            fadeSetLayer(2);
            fadeSetHold(0x78);
        }
        if (fadeGetDone() & 8) {
            if (!(fadeGetDone() & 1)) {
                switch (p[1]) {
                case 0: case 2: case 4: case 6: case 8: case 10:
                    fadeTo(3, lbl_802010E8, lbl_802010E4);
                    break;
                case 1: case 3: case 5: case 7: case 9:
                    break;
                }
            } else if (fadeGetHold() <= 0x3C) {
                fadeTo(3, lbl_80201080, lbl_802010D4);
                fadeTo(0, lbl_80200FA8, lbl_802010D4);
                fadeFlagsOr(0x800);
            }
        }
        break;
    case 0xF0:
        p[0] = 0xF1;
    case 0xF1:
        taskDelete(p);
        break;
    }
    return 0;
}

extern char lbl_80189460[];
extern char lbl_801FEBDC, lbl_801FEBE4, lbl_801FEBEC, lbl_801FEBF4, lbl_801FEBFC;
extern f32 lbl_802010EC, lbl_802010F0, lbl_802010F4;
void dbgDrawAxes(void *, void *, f32);
void testBoneMenuDraw(F9AA78 *p) {
    s32 i;
    s32 *pa = &p->f64;
    s32 *pb = &p->f68;
    s32 *pc = &p->f6C;
    s32 *pf = &p->f60;
    f32 *pq = p->f74;
    char *s = lbl_80189460;
    dbgSetPos(p->f8, p->fA, 0);
    dbgSetCharSize(lbl_802010EC, lbl_802010F0);
    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    dbgPrintf(s + 0xC76C);
    dbgPrintf(s + 0xC77C, *pf & 1);
    for (i = 0; i < 7; i++) {
        if (i == p->f10) {
            dbgPrintf(&lbl_801FEBDC);
        } else {
            dbgPrintf(&lbl_801FEBE4);
        }
        switch (i) {
        case 0:
            dbgPrintf(s + 0xC78C, *pa);
            break;
        case 1:
            dbgPrintf(s + 0xC79C, *pb);
            break;
        case 2:
            dbgPrintf(s + 0xC7AC);
            switch (*pc) {
            case 0:
                dbgPrintf(&lbl_801FEBEC);
                break;
            case 1:
                dbgPrintf(&lbl_801FEBF4);
                break;
            case 2:
                dbgPrintf(&lbl_801FEBFC);
                break;
            }
            break;
        case 3:
            dbgPrintf(s + 0xC7B8, pq[0]);
            break;
        case 4:
            dbgPrintf(s + 0xC7CC, pq[1]);
            break;
        case 5:
            dbgPrintf(s + 0xC7E0, pq[2]);
            break;
        case 6:
            dbgPrintf(s + 0xC7F4, pq[3]);
            break;
        }
    }
    if (p->f84 != NULL) {
        dbgDrawAxes(0, p->f84, lbl_802010F4);
    }
    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    dbgSetCharSize(lbl_802010F0, lbl_802010F0);
    dbgSetPos(0, 0, 1);
}

/* One joint of a model: the pose values the joint editor changes. */
typedef struct Joint9ACAC {
    s32 flags;
    f32 pos[4];
    f32 scale[4];
    f32 rot[4];
    u8 pad34[0x74];
    void *jobj;
    u8 padAC[8];
} Joint9ACAC;
typedef struct Model9ACAC { u8 pad0[0x34]; s32 count; Joint9ACAC *joints; } Model9ACAC;
typedef struct Player9ACAC { u8 pad0[0x108]; Model9ACAC *model; } Player9ACAC;
typedef struct Camera9ACAC { u8 pad0[0x30]; s32 *cobj; } Camera9ACAC;
typedef struct GSt9ACAC { u8 pad0[0x664]; Camera9ACAC *camera; Player9ACAC *players[2]; } GSt9ACAC;

/* One frame of the joint editor; returns whether it is open. */
static inline s32 JointEdit_Frame(F9AA78 *m, Model9ACAC **model, s32 *player, s32 *joint, s32 *kind, s32 *flags, f32 *val) {
    extern void padToggleFlagOnPress(void *, s32, s32);
    extern void testCamControl(void *, s32);
    extern s32 jobjGetMtx();
    extern void mtxGetTrans(void *, void *);
    extern void testCamSetTarget(void *, void *);
    extern void padAdjustWrapV(void *, s32, s32);
    extern void axisToRot(void *, void *);
    extern void padAdjustWrapH(void *, s32, s32);
    extern void padAdjustClampHF(void *, f32, f32);
    extern void testMenuDraw(void *);
    GSt9ACAC *gst;
    Joint9ACAC *e;
    u32 open;
    s32 k;
    f32 pos[3];

    if (lbl_801A8C34[9] & 0x10) {
        padToggleFlagOnPress(m->pad14, 0x200, 1);
    }
    open = *(u32 *)m->pad14 & 1;
    if (open == 0) {
        return open;
    }
    gst = (GSt9ACAC *)&lbl_801AAFF8;
    if (gst->players[*player] != NULL && (*model = gst->players[*player]->model) != NULL) {
        if (*joint >= (*model)->count) {
            *joint = 0;
        }
        e = &(*model)->joints[*joint];
        *flags = e->flags;
        if (((GSt9ACAC *)&lbl_801AAFF8)->camera != NULL && lbl_801AA1F8[0] == 0) {
            if (*(u32 *)(lbl_801A8C74 + 0x28) & 0x400) {
                *(s32 *)m->pad70 ^= 1;
            }
            if (((GSt9ACAC *)&lbl_801AAFF8)->camera->cobj != NULL) {
                if (((GSt9ACAC *)&lbl_801AAFF8)->camera->cobj[1] != 0x10) {
                    *(s32 *)(lbl_801A8D78 + 0x60) = 0;
                    *(s32 *)(lbl_801A8D78 + 0x64) = 0x10;
                    taskSendAll(0x400);
                }
                testCamControl(((GSt9ACAC *)&lbl_801AAFF8)->camera->cobj, 1);
                if (!(*(u32 *)m->pad70 & 1) && e->jobj != NULL) {
                    mtxGetTrans((void *)jobjGetMtx(e->jobj), pos);
                    testCamSetTarget(((GSt9ACAC *)&lbl_801AAFF8)->camera->cobj, pos);
                }
            }
        }
        if ((*model)->count != 0) {
            padAdjustWrapV(&m->f10, 1, 7);
            if (e->jobj != NULL) {
                m->f84 = (void *)jobjGetMtx(e->jobj);
            }
            switch (*kind) {
            case 0:
                if (!(lbl_801A8C34[9] & 0x10)) {
                    axisToRot(val, e->rot);
                } else {
                    val[0] = e->rot[0];
                    val[1] = e->rot[1];
                    val[2] = e->rot[2];
                    val[3] = e->rot[3];
                }
                break;
            case 1:
                val[0] = e->pos[0];
                val[1] = e->pos[1];
                val[2] = e->pos[2];
                val[3] = e->pos[3];
                break;
            case 2:
                val[0] = e->scale[0];
                val[1] = e->scale[1];
                val[2] = e->scale[2];
                val[3] = e->scale[3];
                break;
            }
            k = *kind;
            switch (m->f10) {
            case 0:
                padAdjustWrapH(player, 1, 2);
                m->f8 = *player * 0x140 + 0x10;
                break;
            case 1:
                padAdjustWrapH(joint, 1, (*model)->count);
                break;
            case 2:
                padAdjustWrapH(kind, 1, 3);
                break;
            case 3:
            case 4:
            case 5:
            case 6:
                switch (k) {
                case 0:
                    padAdjustClampHF(&m->f74[m->f10 - 3], lbl_80201080, lbl_80200FA8);
                    break;
                default:
                    padAdjustClampHF(&m->f74[m->f10 - 3], lbl_80200FB8, lbl_80200FA8);
                    break;
                }
                break;
            }
            switch (k) {
            case 0:
                if (!(lbl_801A8C34[9] & 0x10)) {
                    rotToAxis(e->rot, val);
                } else {
                    e->rot[0] = val[0];
                    e->rot[1] = val[1];
                    e->rot[2] = val[2];
                    e->rot[3] = val[3];
                }
                break;
            case 1:
                e->pos[0] = val[0];
                e->pos[1] = val[1];
                e->pos[2] = val[2];
                e->pos[3] = val[3];
                break;
            case 2:
                e->scale[0] = val[0];
                e->scale[1] = val[1];
                e->scale[2] = val[2];
                e->scale[3] = val[3];
                break;
            }
        }
        testMenuDraw(m);
    }
    return 1;
}

/* One frame of the joint editor; returns whether it is open. */

s32 testBoneMenuTask(F9AA78 *m, u32 arg1) {
    extern void testMenuInit(void *, void *, s32, s32);
    Model9ACAC *model;
    s32 *player = &m->f64;
    s32 *joint = &m->f68;
    s32 *kind = &m->f6C;
    s32 *flags = &m->f60;
    f32 *val = m->f74;

    if (arg1 != 0) {
        if (arg1 & 1) {
            *(s32 *)m = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (*(s32 *)m) {
    case 0:
        testMenuInit(m, (void *)testBoneMenuDraw, 0, 0x108);
        *player = 0;
        *joint = 0;
        *kind = 0;
        *(s32 *)m->pad70 = 0;
        *(s32 *)m = *(s32 *)m + 1;
        break;
    case 1:
        JointEdit_Frame(m, &model, player, joint, kind, flags, val);
        break;
    case 0xF0:
        *(s32 *)m = 0xF1;
    case 0xF1:
        taskDelete(m);
        break;
    }
    return 0;
}

s32 testCardDrawBanner(s32 arg0, s32 arg1, s32 arg2, u8 *arg3) {
    void drawSetVtxDesc(void *);
    void texSetTevMode(s32);
    void drawSetRenderMode(s32, s32);
    void PSMTXIdentity(void *);
    void GXSetTexCoordGen2(s32, s32, s32, s32, s32, s32);
    void GXSetNumTexGens(s32);
    void GXBegin(s32, s32, s32);
    void GXInitTexObj(void *, s32, s32, s32, s32, s32, s32, s32);
    void GXInitTexObjCI(void *, s32, s32, s32, s32, s32, s32, s32, s32);
    void GXInitTexObjLOD(void *, s32, s32, s32, s32, s32, f32, f32, f32);
    void GXLoadTexObj(void *, s32);
    void GXInitTlutObj(void *, s32, s32, s32);
    void GXLoadTlut(void *, s32);
    void GXInvalidateTexAll(void);
    void GXSetTevOrder(s32, s32, s32, s32);
    void GXSetNumTevStages(s32);
    void GXLoadPosMtxImm(void *, s32, f32, f32);
    void GXSetCurrentMtx(s32);
    void GXLoadTexMtxImm(void *, s32, s32);
    extern u8 lbl_80195C84[];
    extern f32 lbl_80200FA8;
    extern f32 lbl_802010F8;
    f32 sp4C[12];
    u8 sp40[0xc];
    u8 sp20[0x20];
    f32 temp_f1;
    f32 temp_f2;
    s32 temp_r31;

    if (!(arg3[0x2E] & 3)) {
        return 1;
    }
    drawSetVtxDesc(lbl_80195C84);
    PSMTXIdentity(sp4C);
    GXSetNumTexGens(1);
    GXLoadTexMtxImm(sp4C, 0x1E, 1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXInvalidateTexAll();
    temp_r31 = arg2 + *(s32 *)(arg3 + 0x3C);
    if ((arg3[0x2E] & 3) == 1) {
        GXInitTlutObj(sp40, arg2 + *(s32 *)(arg3 + 0x40), 2, 0x100);
        GXLoadTlut(sp40, 0);
        GXInitTexObjCI(sp20, temp_r31, 0x60, 0x20, 9, 0, 0, 0, 0);
    } else {
        GXInitTexObj(sp20, temp_r31, 0x60, 0x20, 5, 0, 0, 0);
    }
    GXLoadTexObj(sp20, 0);
    GXInitTexObjLOD(sp20, 5, 1, 0, 0, 0, lbl_80200FA8, lbl_80200FA8, lbl_80200FA8);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    texSetTevMode(0);
    drawSetRenderMode(0x16, 0);
    temp_f2 = (f32) arg0;
    temp_f1 = (f32) arg1;
    sp4C[3] = temp_f2;
    sp4C[7] = temp_f1;
    sp4C[11] = lbl_802010F8;
    GXLoadPosMtxImm(sp4C, 0, temp_f1, temp_f2);
    GXSetCurrentMtx(0);
    GXBegin(0x80, 0, 4);
    *(s8 *)0xCC008000 = -0x60;
    *(s8 *)0xCC008000 = -0x20;
    *(s32 *)0xCC008000 = -1;
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = 0x5F;
    *(s8 *)0xCC008000 = -0x20;
    *(s32 *)0xCC008000 = -1;
    *(u8 *)0xCC008000 = 0x80;
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = 0x5F;
    *(u8 *)0xCC008000 = 0x1F;
    *(s32 *)0xCC008000 = -1;
    *(u8 *)0xCC008000 = 0x80;
    *(u8 *)0xCC008000 = 0x80;
    *(s8 *)0xCC008000 = -0x60;
    *(u8 *)0xCC008000 = 0x1F;
    *(s32 *)0xCC008000 = -1;
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = 0x80;
    return 0;
}

s32 testCardDrawIcon(s32 arg0, s32 arg1, s32 arg2, s32 arg3, CardStat98 *stat) {
    void drawSetVtxDesc(void *);
    void texSetTevMode(s32);
    void drawSetRenderMode(s32, s32);
    void PSMTXIdentity(void *);
    void GXSetTexCoordGen2(s32, s32, s32, s32, s32, s32);
    void GXSetNumTexGens(s32);
    void GXBegin(s32, s32, s32);
    void GXInitTexObj(void *, s32, s32, s32, s32, s32, s32, s32);
    void GXInitTexObjCI(void *, s32, s32, s32, s32, s32, s32, s32, s32);
    void GXInitTexObjLOD(void *, s32, s32, s32, s32, s32, f32, f32, f32);
    void GXLoadTexObj(void *, s32);
    void GXInitTlutObj(void *, s32, s32, s32);
    void GXLoadTlut(void *, s32);
    void GXInvalidateTexAll(void);
    void GXSetTevOrder(s32, s32, s32, s32);
    void GXSetNumTevStages(s32);
    void GXLoadPosMtxImm(void *, s32, f32, f32);
    void GXSetCurrentMtx(s32);
    void GXLoadTexMtxImm(void *, s32, s32);
    extern u8 lbl_80195CE4[];
    extern f32 lbl_80200FA8;
    extern f32 lbl_802010F8;
    f32 sp50[12];
    u8 sp44[0xc];
    u8 sp24[0x20];
    f32 temp_f1;
    f32 temp_f2;
    s32 image;
    u16 speed;
    s32 n;

    speed = stat->iconSpeed;
    for (n = 0; n < 8; n++) {
        if (!(speed & 3)) {
            break;
        }
        speed >>= 2;
    }
    if (arg2 >= n) {
        return 1;
    }
    drawSetVtxDesc(lbl_80195CE4);
    PSMTXIdentity(sp50);
    GXSetNumTexGens(1);
    GXLoadTexMtxImm(sp50, 0x1E, 1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXInvalidateTexAll();
    image = arg3 + stat->offsetIcon[arg2];
    if (((stat->iconFormat >> (arg2 * 2)) & 3) == 1) {
        GXInitTlutObj(sp44, arg3 + stat->offsetIconTlut, 2, 0x100);
        GXLoadTlut(sp44, 0);
        GXInitTexObjCI(sp24, image, 0x20, 0x20, 9, 0, 0, 0, 0);
    } else {
        GXInitTexObj(sp24, image, 0x20, 0x20, 5, 0, 0, 0);
    }
    GXLoadTexObj(sp24, 0);
    GXInitTexObjLOD(sp24, 5, 1, 0, 0, 0, lbl_80200FA8, lbl_80200FA8, lbl_80200FA8);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    texSetTevMode(0);
    drawSetRenderMode(0x16, 0);
    temp_f2 = (f32) arg0;
    temp_f1 = (f32) arg1;
    sp50[3] = temp_f2;
    sp50[7] = temp_f1;
    sp50[11] = lbl_802010F8;
    GXLoadPosMtxImm(sp50, 0, temp_f1, temp_f2);
    GXSetCurrentMtx(0);
    GXBegin(0x80, 0, 4);
    *(s8 *)0xCC008000 = -0x20;
    *(s8 *)0xCC008000 = -0x20;
    *(s32 *)0xCC008000 = -1;
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = 0x1F;
    *(s8 *)0xCC008000 = -0x20;
    *(s32 *)0xCC008000 = -1;
    *(u8 *)0xCC008000 = 0x80;
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = 0x1F;
    *(u8 *)0xCC008000 = 0x1F;
    *(s32 *)0xCC008000 = -1;
    *(u8 *)0xCC008000 = 0x80;
    *(u8 *)0xCC008000 = 0x80;
    *(s8 *)0xCC008000 = -0x20;
    *(u8 *)0xCC008000 = 0x1F;
    *(s32 *)0xCC008000 = -1;
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = 0x80;
    return 0;
}

void testCardMenuDraw(void *arg0) {
    extern void dbgMoveTo(s32, s32);
    extern void dbgSetPos(s16, s16, s32);
    extern void dbgSetColor(s32, s32, s32, s32);
    extern void dbgPrintf(char *, ...);
    extern void dbgPrintfColor(u32, char *, ...);
    extern s32 mcIsAbsent(s32);
    extern s32 mcIsUnmounted(s32);
    extern u16 mcGetMemSize(s32);
    extern s32 mcGetSectorSize(s32);
    extern s32 mcGetHeaderBlocks(s32);
    extern u16 OSGetFontEncode(void);
    extern char lbl_80189460[];
    extern char lbl_801FEC04[4], lbl_801FEC0C[4], lbl_801FEC14[4], lbl_801FEC18[4], lbl_801FEC1C[4];
    extern char lbl_801FEC24[4], lbl_801FEC2C[4], lbl_801FEC34[4], lbl_801FEC3C[4], lbl_801FEC44[4], lbl_801FEC4C[4];
    char *b = lbl_80189460;
    u8 *p = arg0;
    s32 t, n;
    CardFileEntry *e;
    s32 i;

    dbgSetPos(*(s16 *)(p + 8), *(s16 *)(p + 0xA), 0);
    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    dbgPrintf(b + 0xC8E4);
    if (OSGetFontEncode() == 1) {
        dbgPrintf(lbl_801FEC04);
    } else {
        dbgPrintf(b + 0xC8F4);
    }
    dbgPrintf(b + 0xC900, *(s32 *)(p + 0x24));
    if (mcIsAbsent(*(s32 *)(p + 0x24)) != 0) {
        dbgPrintf(lbl_801FEC0C);
    } else {
        dbgPrintf(lbl_801FEC14);
    }
    dbgPrintf(b + 0xC914);
    if (mcIsUnmounted(*(s32 *)(p + 0x24)) != 0) {
        dbgPrintf(lbl_801FEC0C);
        return;
    }
    dbgPrintf(lbl_801FEC14);
    if (*(s32 *)(p + 0x10) == -1) {
        t = *(s32 *)(p + 0x14);
        if (t & 1) {
            if (t & 2) {
                dbgPrintfColor(0xFF0000FF, b + 0xC924);
                if (*(u32 *)(p + 0xC) == 1) {
                    dbgPrintf(lbl_801FEC14);
                    return;
                }
                if (*(u32 *)(p + 0xC) == 2) {
                    dbgPrintf(lbl_801FEC0C);
                    return;
                }
                dbgPrintf(lbl_801FEC18);
                return;
            }
            dbgPrintf(lbl_801FEC1C);
            if (*(s32 *)(p + 0x18) != 0) {
                dbgPrintf(b + 0xC930);
                return;
            }
            dbgPrintf(b + 0xC940);
            return;
        }
        dbgPrintfColor(0xFFFF00FF, lbl_801FEC1C);
        return;
    }
    dbgPrintf(b + 0xC950, mcGetMemSize(*(s32 *)(p + 0x24)), mcGetSectorSize(*(s32 *)(p + 0x24)));
    t = *(s32 *)(p + 0x14);
    if (t & 1) {
        switch (*(s32 *)(p + 0x10)) {
        case 0:
            dbgPrintf(b + 0xC978, *(s32 *)(p + 0x6C));
            dbgPrintf(b + 0xC984, *(s32 *)(p + 0x64) / 8192, *(s32 *)(p + 0x64), *(s32 *)(p + 0x68));
            n = *(s32 *)(p + 0x28);
            e = *(CardFileEntry **)(p + 0x88);
            switch (n) {
            case 2:
                dbgMoveTo(0x20, *(s32 *)(p + 0x44));
                for (i = 0; i < *(s32 *)(p + 0x6C); i++) {
                    if (*(s32 *)(p + 0x18) == i) {
                        dbgPrintfColor(0xFFFF00FF, b + 0xC9B0, e[i].name, e[i].size >> 13);
                    } else {
                        dbgPrintf(b + 0xC9B0, e[i].name, e[i].size >> 13);
                    }
                }
                return;
            case 3: {
                CardFileEntry *q = &e[*(s32 *)(p + 0x18)];
                dbgPrintfColor(0xFFFF00FF, b + 0xC9B0, q->name, q->size >> 13);
                for (i = 0; i < 5; i++) {
                    switch (i) {
                    case 0:
                        if (*(s32 *)(p + 0x34) == i) dbgPrintfColor(0xFFFF00FF, b + 0xC9C0);
                        else dbgPrintf(b + 0xC9C0);
                        break;
                    case 1:
                        if (*(s32 *)(p + 0x34) == i) dbgPrintfColor(0xFFFF00FF, b + 0xC9CC);
                        else dbgPrintf(b + 0xC9CC);
                        break;
                    case 2:
                        if (*(s32 *)(p + 0x34) == i) dbgPrintfColor(0xFFFF00FF, lbl_801FEC24);
                        else dbgPrintf(lbl_801FEC24);
                        break;
                    case 3:
                        if (*(s32 *)(p + 0x34) == i) dbgPrintfColor(0xFFFF00FF, lbl_801FEC2C);
                        else dbgPrintf(lbl_801FEC2C);
                        break;
                    case 4:
                        if (*(s32 *)(p + 0x34) == i) dbgPrintfColor(0xFFFF00FF, lbl_801FEC34);
                        else dbgPrintf(lbl_801FEC34);
                        break;
                    }
                }
                return;
            }
            case 4: {
                CardFileEntry *q = &e[*(s32 *)(p + 0x18)];
                dbgPrintfColor(0xFFFF00FF, b + 0xC9B0, q->name, q->size >> 13);
                if (*(u32 *)(p + 0x14) & 2) {
                    switch (*(s32 *)(p + 0x34)) {
                    case 0: dbgPrintf(b + 0xC9D8); break;
                    case 1: dbgPrintf(b + 0xC9E4); break;
                    case 2: dbgPrintf(b + 0xC9F0); break;
                    case 3: dbgPrintf(b + 0xC9FC); break;
                    case 4: dbgPrintf(b + 0xCA08); break;
                    }
                    if (*(u32 *)(p + 0xC) == 1) {
                        dbgPrintf(lbl_801FEC14);
                        return;
                    }
                    if (*(u32 *)(p + 0xC) == 2) {
                        dbgPrintf(lbl_801FEC0C);
                        return;
                    }
                    dbgPrintf(lbl_801FEC18);
                    return;
                }
                switch (*(s32 *)(p + 0x34)) {
                case 0: dbgPrintf(b + 0xC9C0); break;
                case 1: dbgPrintf(b + 0xC9CC); break;
                case 2: dbgPrintf(b + 0xCA14); break;
                case 3: dbgPrintf(b + 0xCA20); break;
                case 4: dbgPrintf(b + 0xCA2C); break;
                }
                if (*(s32 *)(p + 0x2C) != 0) {
                    dbgPrintf(b + 0xC930);
                    return;
                }
                dbgPrintf(b + 0xC940);
                return;
            }
            }
            break;
        case 1:
            dbgPrintf(lbl_801FEC3C);
            dbgPrintf(b + 0xCA38, *(s32 *)(p + 0x84));
            dbgPrintf(b + 0xC984, *(s32 *)(p + 0x64) / 8192, *(s32 *)(p + 0x64), *(s32 *)(p + 0x68));
            n = *(s32 *)(p + 0x6C);
            dbgPrintf(b + 0xCA48, *(s32 *)(p + 0x70) + 1, n & 3, (n >> 4) & 0xF, mcGetHeaderBlocks(n));
            if (*(u32 *)(p + 0x14) & 2) {
                dbgPrintfColor(0xFF0000FF, lbl_801FEC44);
                if (*(u32 *)(p + 0xC) == 1) {
                    dbgPrintf(lbl_801FEC14);
                    return;
                }
                if (*(u32 *)(p + 0xC) == 2) {
                    dbgPrintf(lbl_801FEC0C);
                    return;
                }
                if (*(u32 *)(p + 0xC) == 3) {
                    dbgPrintf(b + 0xCA70, *(s32 *)(p + 0x60));
                    return;
                }
                dbgPrintf(lbl_801FEC18);
                return;
            } else {
                if (*(s32 *)(p + 0x18) != 0) {
                    dbgPrintf(b + 0xC930);
                    return;
                }
                dbgPrintf(b + 0xC940);
                return;
            }
            break;
        case 2:
            if (t & 2) {
                dbgPrintfColor(0xFF0000FF, b + 0xC924);
                if (*(u32 *)(p + 0xC) == 1) {
                    dbgPrintf(lbl_801FEC14);
                    return;
                }
                if (*(u32 *)(p + 0xC) == 2) {
                    dbgPrintf(lbl_801FEC0C);
                    return;
                }
                dbgPrintf(lbl_801FEC18);
                return;
            }
            dbgPrintf(lbl_801FEC1C);
            if (*(s32 *)(p + 0x18) != 0) {
                dbgPrintf(b + 0xC930);
                return;
            }
            dbgPrintf(b + 0xC940);
            return;
        }
    } else {
        for (i = 0; i < 3; i++) {
            switch (i) {
            case 0:
                if (*(s32 *)(p + 0x10) == i) dbgPrintfColor(0xFFFF00FF, lbl_801FEC4C);
                else dbgPrintf(lbl_801FEC4C);
                break;
            case 1:
                if (*(s32 *)(p + 0x10) == i) dbgPrintfColor(0xFFFF00FF, lbl_801FEC3C);
                else dbgPrintf(lbl_801FEC3C);
                break;
            case 2:
                if (*(s32 *)(p + 0x10) == i) dbgPrintfColor(0xFFFF00FF, lbl_801FEC1C);
                else dbgPrintf(lbl_801FEC1C);
                break;
            }
        }
    }
}

/* Start of this file's own .bss (lbl_801ADDE8). */
static char sNewFileName[0x24];

static inline void CardMenu_CloseChan(s32 chan) {
    extern s32 mcIsUnmounted(s32);
    extern void mcUnmount(s32);

    if (mcIsUnmounted(chan) == 0) {
        mcUnmount(chan);
    }
}

static inline void CardMenu_SelectMode(CardMenu *m) {
    extern s32 padAdjustWrapV(s32 *, s32, s32);
    extern s32 padAdjustWrapH(s32 *, s32, s32);
    s32 chan = m->chan;

    if (padAdjustWrapH(&m->chan, 1, 2) != 0) {
        CardMenu_CloseChan(chan);
        m->mode = 0;
    } else {
        padAdjustWrapV(&m->mode, 1, 3);
    }
}

s32 testCardTask(CardMenu *m, u32 arg1) {
    extern char lbl_80189460[];
    extern CardStat98 *lbl_801FF6E8;
    extern void *lbl_801FF6EC;
    extern void testMenuInit(void *, void *, s32, s32);
    extern s32 padAdjustWrapV(s32 *, s32, s32);
    extern s32 padAdjustClampH(s32 *, s32, s32);
    extern s32 padAdjustWrapH(s32 *, s32, s32);
    extern s32 padSetFlagOnPress(u32 *, u32, u32);
    extern s32 padClearFlagOnPress(u32 *, u32, u32);
    extern void testMenuDraw(void *);
    extern s32 hostLoadFile(char *, void **, s32 *);
    extern s32 hostSaveFile(void *, void *, u32, s32);
    extern void mcInit(s32);
    extern s32 mcCheckRemoved(s32);
    extern s32 mcIsUnmounted(s32);
    extern void mcGetError(s32);
    extern u16 mcGetMemSize(s32);
    extern u32 mcGetSectorSize(s32);
    extern u32 mcGetEncoding(s32);
    extern void mcUnmount(s32);
    extern s32 mcClose(s32);
    extern s32 mcDelete(s32, char *);
    extern s32 mcRead(s32, void *, s32, s32, s32);
    extern s32 mcWrite(s32, void *, s32, s32, s32);
    extern s32 mcReadStat(s32);
    extern s32 mcWriteStat(s32);
    extern s32 mcBuildHeader(s32, char *, s32, void *, s32);
    extern s32 mcGetFree(s32, s32 *, s32 *);
    extern s32 mcLoadIconsType(char *, s32);
    extern void mcFreeTextures(void);
    extern void mcProbeFailed(s32);
    extern s32 mcMountMsg(s32);
    extern s32 mcFormatMsg(s32);
    extern s32 mcCheckMsg(s32);
    extern s32 mcOpenMsg(s32, char *, s32);
    extern s32 mcCreateMsg(s32, char *, s32);
    extern s32 CARDGetStatus(s32, s32, CardStat98 *);
    extern s64 OSGetTime(void);
    extern void OSTicksToCalendarTime(s64, CalendarTime98 *);
    extern void *memset(void *, int, u32);
    s32 size;
    CalendarTime98 td;
    char *b = lbl_80189460;
    s32 i;
    s32 n;
    s32 chan;

    if (arg1 != 0) {
        if (arg1 & 1) {
            m->state = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (m->state) {
    case 0:
        testMenuInit(m, (void *)testCardMenuDraw, 0x10, 0x20);
        mcInit(1);
        m->newName = sNewFileName;
        mcProbeFailed(m->chan);
        m->state++;
        break;
    case 1:
        if (mcCheckRemoved(m->chan) != 0) {
            padAdjustWrapH(&m->chan, 1, 2);
            mcProbeFailed(m->chan);
        } else if (mcIsUnmounted(m->chan) != 0) {
            if (padAdjustWrapH(&m->chan, 1, 2) == 0) {
                n = mcMountMsg(m->chan);
                if (n == 0) {
                    mcCheckMsg(m->chan);
                } else if (n == 0x2F) {
                    m->mode = -1;
                } else {
                    mcUnmount(m->chan);
                    m->mode = 0;
                }
            }
        } else if (m->mode == -1) {
            if (m->flags & 1) {
                if (m->flags & 2) {
                    if (m->result != 0) {
                        if (--m->timer < 0) {
                            m->flags &= ~3;
                            mcUnmount(m->chan);
                            m->mode = 0;
                        }
                    } else if (--m->timer < 0) {
                        if (mcFormatMsg(m->chan) != 0) {
                            m->result = 2;
                        } else {
                            m->result = 1;
                        }
                        m->timer = 60;
                    }
                } else {
                    padAdjustWrapH(&m->sel, 1, 2);
                    if (padSetFlagOnPress(&m->flags, 0x100, 2) != 0) {
                        if (m->sel != 0) {
                            m->timer = 60;
                        } else {
                            m->flags &= ~3;
                        }
                    } else {
                        padClearFlagOnPress(&m->flags, 0x200, 1);
                    }
                }
            } else {
                chan = m->chan;
                if (padAdjustWrapH(&m->chan, 1, 2) != 0) {
                    CardMenu_CloseChan(chan);
                    m->mode = 0;
                }
                if (padSetFlagOnPress(&m->flags, 0x100, 1) != 0) {
                    m->result = 0;
                    m->sel = 0;
                    m->flags &= ~2;
                }
            }
        } else {
            if (mcGetMemSize(m->chan) == 0 || mcGetSectorSize(m->chan) != 0x2000 || mcGetEncoding(m->chan) == 0xFFFF) {
                mcCheckMsg(m->chan);
                mcUnmount(m->chan);
                break;
            }
            if (m->flags & 1) {
                switch (m->mode) {
                case 0:
                    if (mcGetFree(m->chan, &m->freeBytes, &m->freeFiles) != 0) {
                        if (lbl_801FF6E8 != NULL) {
                            heapFree(lbl_801A8760, (s32)lbl_801FF6E8);
                            lbl_801FF6E8 = NULL;
                        }
                        m->flags &= ~3;
                        break;
                    }
                    switch (m->step) {
                    case 0:
                        lbl_801FF6E8 = (CardStat98 *)heapAlloc(lbl_801A8760, 0x6C00);
                        if (lbl_801FF6E8 == NULL) {
                            m->flags &= ~1;
                            break;
                        }
                        m->step++;
                    case 1:
                        m->count = 0;
                        for (i = 0; i < 256; i++) {
                            do {
                                n = CARDGetStatus(m->chan, i, &lbl_801FF6E8[m->count]);
                            } while (n == -1);
                            if (n == 0) {
                                m->count++;
                            }
                        }
                        if (m->count == 0) {
                            heapFree(lbl_801A8760, (s32)lbl_801FF6E8);
                            lbl_801FF6E8 = NULL;
                            m->flags &= ~1;
                            break;
                        }
                        m->files = lbl_801FF6E8;
                        m->op = 0;
                        m->scrollY = 0x68;
                        m->step++;
                        break;
                    case 2:
                        padAdjustClampH(&m->scrollY, -4, 0);
                        padAdjustWrapV(&m->sel, 1, m->count);
                        if (padSetFlagOnPress(&m->flags, 0x100, 1) != 0) {
                            m->step++;
                        } else if (padClearFlagOnPress(&m->flags, 0x200, 1) != 0) {
                            heapFree(lbl_801A8760, (s32)lbl_801FF6E8);
                            lbl_801FF6E8 = NULL;
                        }
                        break;
                    case 3:
                        padAdjustWrapV(&m->op, 1, 5);
                        if (padSetFlagOnPress(&m->flags, 0x100, 1) != 0) {
                            m->confirm = 0;
                            m->step++;
                        } else if (padClearFlagOnPress(&m->flags, 0x200, 2) != 0) {
                            m->step--;
                        }
                        break;
                    case 4:
                        if (m->flags & 2) {
                            if (m->result != 0) {
                                if (m->op > 2 && m->result == 1) {
                                    if (padClearFlagOnPress(&m->flags, 0x300, 2) != 0) {
                                        heapFree(lbl_801A8760, (s32)lbl_801FF6EC);
                                        lbl_801FF6EC = NULL;
                                        m->result = 0;
                                    } else if (m->op == 3) {
                                        if (testCardDrawBanner(0x80, 0xF0, (s32)lbl_801FF6EC, (u8 *)&lbl_801FF6E8[m->sel]) != 0) {
                                            heapFree(lbl_801A8760, (s32)lbl_801FF6EC);
                                            lbl_801FF6EC = NULL;
                                            m->flags &= ~2;
                                            m->result = 0;
                                        }
                                    } else {
                                        for (n = 0; testCardDrawIcon(n * 64 + 64, 0xF0, n, (s32)lbl_801FF6EC, &lbl_801FF6E8[m->sel]) == 0; n++) {
                                        }
                                    }
                                } else if (--m->timer < 0) {
                                    m->flags &= ~2;
                                    m->result = 0;
                                    m->sel = 0;
                                    m->step = 1;
                                }
                            } else if (--m->timer < 0) {
                                m->timer = 60;
                                switch (m->op) {
                                case 0:
                                    if (hostLoadFile(lbl_801FF6E8[m->sel].fileName, &lbl_801FF6EC, &size) != 0) {
                                        m->result = 2;
                                        break;
                                    }
                                    if (mcOpenMsg(m->chan, lbl_801FF6E8[m->sel].fileName, (size + 0x1FFF) / 0x2000) != 0) {
                                        m->result = 2;
                                        heapFree(lbl_801A8760, (s32)lbl_801FF6EC);
                                        lbl_801FF6EC = NULL;
                                        break;
                                    }
                                    if (mcWrite(m->chan, lbl_801FF6EC, (size + 0x1FFF) / 0x2000, 0, 2) != 0) {
                                        m->result = 2;
                                    } else {
                                        m->result = 1;
                                    }
                                    heapFree(lbl_801A8760, (s32)lbl_801FF6EC);
                                    lbl_801FF6EC = NULL;
                                    mcClose(m->chan);
                                    break;
                                case 1:
                                    if (mcOpenMsg(m->chan, lbl_801FF6E8[m->sel].fileName, lbl_801FF6E8[m->sel].length / 0x2000) != 0) {
                                        m->result = 2;
                                        break;
                                    }
                                    lbl_801FF6EC = (void *)heapAlloc(lbl_801A8760, lbl_801FF6E8[m->sel].length);
                                    if (lbl_801FF6EC == NULL) {
                                        mcClose(m->chan);
                                        m->result = 2;
                                        break;
                                    }
                                    if (mcRead(m->chan, lbl_801FF6EC, lbl_801FF6E8[m->sel].length / 0x2000, 0, 2) != 0) {
                                        heapFree(lbl_801A8760, (s32)lbl_801FF6EC);
                                        lbl_801FF6EC = NULL;
                                        mcClose(m->chan);
                                        m->result = 2;
                                        break;
                                    }
                                    if (hostSaveFile(lbl_801FF6E8[m->sel].fileName, NULL, 0, 0) == 0) {
                                        hostSaveFile(NULL, lbl_801FF6EC, lbl_801FF6E8[m->sel].length, 1);
                                        hostSaveFile(NULL, NULL, 0, 4);
                                        m->result = 1;
                                    } else {
                                        m->result = 2;
                                    }
                                    heapFree(lbl_801A8760, (s32)lbl_801FF6EC);
                                    lbl_801FF6EC = NULL;
                                    mcClose(m->chan);
                                    break;
                                case 2:
                                    if (mcDelete(m->chan, lbl_801FF6E8[m->sel].fileName) == 0) {
                                        m->result = 1;
                                    } else {
                                        m->result = 2;
                                    }
                                    mcCheckMsg(m->chan);
                                    break;
                                case 3:
                                case 4:
                                    if (mcOpenMsg(m->chan, lbl_801FF6E8[m->sel].fileName, lbl_801FF6E8[m->sel].length / 0x2000) != 0) {
                                        m->result = 2;
                                        mcGetError(m->chan);
                                        break;
                                    }
                                    lbl_801FF6EC = (void *)heapAlloc(lbl_801A8760, lbl_801FF6E8[m->sel].length);
                                    if (lbl_801FF6EC == NULL) {
                                        mcClose(m->chan);
                                        m->result = 2;
                                        break;
                                    }
                                    if (mcRead(m->chan, lbl_801FF6EC, lbl_801FF6E8[m->sel].length / 0x2000, 0, 2) != 0) {
                                        heapFree(lbl_801A8760, (s32)lbl_801FF6EC);
                                        lbl_801FF6EC = NULL;
                                        mcClose(m->chan);
                                        m->result = 2;
                                        break;
                                    }
                                    mcClose(m->chan);
                                    m->result = 1;
                                    break;
                                }
                            }
                        } else {
                            padAdjustWrapH(&m->confirm, 1, 2);
                            if (padSetFlagOnPress(&m->flags, 0x100, 2) != 0) {
                                if (m->confirm != 0) {
                                    m->timer = 60;
                                } else {
                                    m->flags &= ~2;
                                    m->step--;
                                }
                            } else if (padClearFlagOnPress(&m->flags, 0x200, 2) != 0) {
                                m->step--;
                            }
                        }
                        break;
                    }
                    break;
                case 1:
                    if (mcGetFree(m->chan, &m->freeBytes, &m->freeFiles) == 0) {
                        if (m->flags & 2) {
                            if (m->result != 0) {
                                if (--m->timer < 0) {
                                    m->flags &= ~3;
                                }
                            } else if (--m->timer < 0) {
                                m->timer = 60;
                                if (mcCreateMsg(m->chan, sNewFileName, m->blocks + 1) != 0) {
                                    m->result = 2;
                                    break;
                                }
                                if (mcReadStat(m->chan) != 0) {
                                    mcClose(m->chan);
                                    mcDelete(m->chan, sNewFileName);
                                    m->result = 2;
                                    break;
                                }
                                lbl_801FF6EC = (void *)heapAlloc(lbl_801A8760, (m->blocks + 1) * mcGetSectorSize(m->chan));
                                if (lbl_801FF6EC == NULL) {
                                    mcClose(m->chan);
                                    mcDelete(m->chan, sNewFileName);
                                    m->result = 2;
                                    break;
                                }
                                memset(lbl_801FF6EC, 0, (m->blocks + 1) * mcGetSectorSize(m->chan));
                                n = mcLoadIconsType(b + 0xCA88, m->count);
                                m->shortage = mcBuildHeader(m->chan, b + 0xCA88, n, lbl_801FF6EC, (m->blocks + 1) * mcGetSectorSize(m->chan));
                                mcFreeTextures();
                                if (m->shortage != 0) {
                                    heapFree(lbl_801A8760, (s32)lbl_801FF6EC);
                                    lbl_801FF6EC = NULL;
                                    mcClose(m->chan);
                                    mcDelete(m->chan, sNewFileName);
                                    m->shortage = (m->shortage + 0x1FFF) / 0x2000;
                                    m->result = 3;
                                    break;
                                }
                                if (mcWrite(m->chan, lbl_801FF6EC, m->blocks + 1, 0, 2) != 0) {
                                    heapFree(lbl_801A8760, (s32)lbl_801FF6EC);
                                    lbl_801FF6EC = NULL;
                                    mcClose(m->chan);
                                    mcDelete(m->chan, sNewFileName);
                                    m->result = 2;
                                    break;
                                }
                                if (mcWriteStat(m->chan) != 0) {
                                    mcClose(m->chan);
                                    mcDelete(m->chan, sNewFileName);
                                    m->result = 2;
                                } else {
                                    mcClose(m->chan);
                                    m->result = 1;
                                }
                                heapFree(lbl_801A8760, (s32)lbl_801FF6EC);
                                lbl_801FF6EC = NULL;
                            }
                        } else {
                            if (lbl_801A8C34[9] & 0x400) {
                                padAdjustClampH(&m->blocks, 1, 0x20);
                            } else if (lbl_801A8C34[9] & 0x800) {
                                n = m->count & 3;
                                m->count &= 0xFC;
                                if (lbl_801A8C34[8] & 1) {
                                    n--;
                                } else if (lbl_801A8C34[8] & 2) {
                                    n++;
                                }
                                n &= 3;
                                m->count |= n;
                                if (lbl_801A8C34[8] & 8) {
                                    m->count -= 0x10;
                                } else if (lbl_801A8C34[8] & 4) {
                                    m->count += 0x10;
                                }
                                if (m->count < 0) {
                                    m->count += 0x30;
                                } else if (m->count >= 0x30) {
                                    m->count -= 0x30;
                                }
                            } else {
                                padAdjustWrapH(&m->sel, 1, 2);
                            }
                            if (padSetFlagOnPress(&m->flags, 0x100, 2) != 0) {
                                if (m->sel != 0 && m->freeFiles != 0 && m->freeBytes >= (m->blocks + 1) * 0x2000) {
                                    m->timer = 60;
                                } else {
                                    m->flags &= ~3;
                                }
                            } else {
                                padClearFlagOnPress(&m->flags, 0x200, 1);
                            }
                        }
                    } else {
                        m->flags &= ~1;
                    }
                    break;
                case 2:
                    if (m->flags & 2) {
                        if (m->result != 0) {
                            if (--m->timer < 0) {
                                m->flags &= ~3;
                            }
                        } else if (--m->timer < 0) {
                            if (mcFormatMsg(m->chan) != 0) {
                                m->result = 2;
                            } else {
                                m->result = 1;
                            }
                            m->timer = 60;
                        }
                    } else {
                        padAdjustWrapH(&m->sel, 1, 2);
                        if (padSetFlagOnPress(&m->flags, 0x100, 2) != 0) {
                            if (m->sel != 0) {
                                m->timer = 60;
                            } else {
                                m->flags &= ~3;
                            }
                        } else {
                            padClearFlagOnPress(&m->flags, 0x200, 1);
                        }
                    }
                    break;
                }
            } else {
                CardMenu_SelectMode(m);
                if (padSetFlagOnPress(&m->flags, 0x100, 1) != 0) {
                    OSTicksToCalendarTime(OSGetTime(), &td);
                    sprintf(sNewFileName, b + 0xCBF8, td.year, td.mon + 1, td.mday, td.hour, td.min, td.sec);
                    m->result = 0;
                    m->sel = 0;
                    m->step = 0;
                    m->count = 0;
                    m->blocks = 0;
                    m->flags &= ~2;
                }
            }
        }
        testMenuDraw(m);
        break;
    case 0xF0:
        CardMenu_CloseChan(0);
        CardMenu_CloseChan(1);
        m->state = 0xF1;
    case 0xF1:
        taskDelete(m);
        break;
    }
    return 0;
}

extern f32 lbl_802010FC;
extern f32 lbl_80201100;
s32 hitMarkTask(S9D098 *arg0, u32 arg1) {
    extern void taskDelete(void *);
    extern void fn_8009E198(s32);
    extern void spriteBeginCentered(s16, s32);
    extern void spriteCurFlagsOr(s32);
    extern void spriteCurSetPos(s16, s16);
    extern void spriteCurSetSize(s16, s16);
    extern void spriteCurSetColor(s32);
    extern void spriteCurClear(void);
    extern void primAddDisc(void *, s32 *, void *, s32, s32, s32, f32, f32, s32);
    extern s16 lbl_801AA1F8[];
    s32 buf[0x22];
    s32 i;
    s32 flags;
    s32 t;
    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0->unk0 = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (arg0->unk0) {
    case 0:
        arg0->unk8 = 0x1C;
        arg0->unkC = 0x89;
        arg0->unk10 = 0xF00;
        if (arg0->unk4 & 0x400) {
            arg0->unk40 = arg0->unk34 / lbl_802010FC;
        }
        arg0->unk14 = 4;
        arg0->unk0++;
    case 1:
        flags = 0x600;
        switch (arg0->unk4 & 0xF) {
        case 0: flags |= 0x17; break;
        case 1: flags |= 0x27; break;
        case 2: flags |= 0x37; break;
        case 3: flags |= 0x47; break;
        case 4: flags |= 0x7; break;
        }
        switch (arg0->unk4 & 0xF0) {
        case 0x00:
            buf[0] = -0x100;
            for (i = 1; i < 0x22; i++) buf[i] = (arg0->unk10 >> 4) | 0xFFFFFF0F;
            break;
        case 0x10:
            buf[0] = 0;
            for (i = 1; i < 0x22; i++) buf[i] = (arg0->unk10 >> 4) | 0xF;
            break;
        case 0x20:
            buf[0] = -1;
            for (i = 1; i < 0x22; i++) buf[i] = (arg0->unk10 >> 4) | 0xFFFFFF0F;
            break;
        case 0x30:
            buf[0] = 0xFF;
            for (i = 1; i < 0x22; i++) buf[i] = (arg0->unk10 >> 4) | 0xF;
            break;
        case 0x80:
            buf[0] = -0x100;
            for (i = 1; i < 0x22; i++) buf[i] = ((arg0->unk10 >> 8) * 0x11111100) | 0xFF;
            break;
        case 0x90:
            buf[0] = -1;
            for (i = 1; i < 0x22; i++) buf[i] = ((arg0->unk10 >> 8) * 0x11111100) | 0xFF;
            break;
        case 0xA0:
            buf[0] = -0x100;
            for (i = 1; i < 0x22; i++) buf[i] = (arg0->unk10 >> 8) * 0x11111100;
            break;
        case 0xB0:
            buf[0] = -1;
            for (i = 1; i < 0x22; i++) buf[i] = (arg0->unk10 >> 8) * 0x11111100;
            break;
        }
        if (arg0->unk4 & 0x100) {
            primAddDisc(arg0->unk28, buf, arg0->unk38, 0x20, 0x20000000, 0, arg0->unk34, lbl_80200FA8, flags);
        } else if (arg0->unk4 & 0x200) {
            primAddDisc(arg0->unk28, buf, arg0->unk38, 0x20, 0, 0, arg0->unk34, lbl_80200FA8, flags);
        } else {
            primAddDisc(arg0->unk28, buf, arg0->unk38, 0x20, 0x10000000, 0, arg0->unk34, lbl_80200FA8, flags);
        }
        if ((arg0->unk4 & 0x1000) && arg0->unk14 != 0) {
            spriteBeginCentered(0, 0);
            spriteCurFlagsOr(0x46);
            spriteCurSetPos(0x140, 0xF0);
            spriteCurSetSize(0x280, 0x1E0);
            spriteCurSetColor(0xFF);
            spriteCurClear();
        }
        if (lbl_801AA1F8[0] == 0) {
            if (arg0->unk14 != 0) {
                arg0->unk14--;
            }
            arg0->unk10 -= arg0->unkC;
            t = arg0->unk8 - 1;
            arg0->unk8 = t;
            if (t <= 0) {
                arg0->unk0 = 0xF0;
            } else if (arg0->unk8 < 0xE) {
                if (arg0->unk4 & 0x400) {
                    arg0->unk34 -= arg0->unk40;
                } else {
                    arg0->unk34 *= lbl_80201100;
                }
            }
        } else {
            fn_8009E198(1);
        }
        break;
    case 0xF0:
        arg0->unk0 = 0xF1;
    case 0xF1:
        taskDelete(arg0);
        break;
    }
    return 0;
}

extern s32 hitMarkTask(S9D098 *, u32);
extern f32 lbl_80201078;
void *hitMarkCreate(s32 arg0, f32 *arg1, f32 *arg2, f32 farg0, f32 farg1, f32 farg2) {
    f32 *p = (f32 *)taskCreate(0xF, hitMarkTask, 0x48);
    if (arg1 != NULL && arg2 != NULL) {
        f32 h = lbl_80201078;
        p[10] = h * (arg1[0] + arg2[0]);
        p[11] = h * (arg1[1] + arg2[1]);
        p[12] = h * (arg1[2] + arg2[2]);
    } else if (arg1 != NULL) {
        p[10] = arg1[0];
        p[11] = arg1[1];
        p[12] = arg1[2];
    } else {
        p[10] = arg2[0];
        p[11] = arg2[1];
        p[12] = arg2[2];
    }
    p[13] = farg0;
    p[14] = farg1;
    p[15] = farg2;
    ((s32 *)p)[0] = 0;
    ((s32 *)p)[1] = arg0;
    taskRun(p);
    return p;
}

s32 fn_8009E198(void) {
    return 0;
}

s32 testMovieTask(s32 *arg0, u32 arg1) {
    extern char lbl_80196078[];
    extern char lbl_80196088[];
    extern s32 hvqmGetState();
    extern void *movieGetInfo(s32);
    extern void movieStart(s32, s32);
    extern void bgmStop();
    extern void taskDelete(void *);
    void *r;

    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0[0] = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (arg0[0]) {
    case 0:
        arg0[6] = 0xC;
        arg0[0] = arg0[0] + 1;
    case 1:
        if (lbl_801AA1F8[0] == 0) {
            if (hvqmGetState() == 5) {
                if (lbl_801A8C34[8] & 0x40001) {
                    arg0[6] = arg0[6] - 1;
                } else if (lbl_801A8C34[8] & 0x80002) {
                    arg0[6] = arg0[6] + 1;
                } else if (lbl_801A8C34[10] & 0x100) {
                    if (movieGetInfo(arg0[6]) != 0) {
                        movieStart(arg0[6], 0);
                    }
                } else if (lbl_801A8C34[10] & 0x400) {
                    sndRequest(0x203, arg0[6], 0, 0);
                    sndRequest(0x200, arg0[6], 0, 0);
                } else if (lbl_801A8C34[10] & 0x800) {
                    bgmStop();
                }
            }
            if (arg0[6] < 0xC) {
                arg0[6] = 0xC;
            }
        }
        dbgSetPos(0x10, 0x168, 0);
        dbgPrintf(lbl_80196078, arg0[6]);
        r = movieGetInfo(arg0[6]);
        if (r != 0) {
            dbgPrintf(lbl_80196088, r);
        }
        dbgSetPos(0, 0, 1);
        break;
    case 0xF0:
        arg0[0] = 0xF1;
    case 0xF1:
        taskDelete(arg0);
        break;
    }
    return 0;
}

s32 testMenu(u32 *arg0) {
    extern char lbl_801FEC54;
    extern s32 lbl_801FF698;
    extern void testInitData(void);
    extern void padAdjustWrapH(u32 *, s32, s32);
    extern s32 padClearFlagOnPress(u32 *, s32, s32);
    extern void frameInit(s32);
    extern void frameLoopBegin(void);
    extern void frameLoopEnd(void);
    extern void frameDraw(void);
    extern void frameExit(void);
    extern void taskRunAll(void);
    extern void taskRunLists(s32, s32);
    extern void padUpdate(void);
    extern void pauseInit(s32);
    extern void pauseExit(void);
    extern void assetFreeByFlags(s32, s32);
    extern void modelFreeAll(void);
    extern void drawInit(s32, s32);
    extern void drawExit(void);
    extern void fn_800A5C18(void);
    extern void gobjFreeList(u8);
    extern void testFrameWait(void);
    extern void testFrameStart(void);
    extern void HSD_GObj_RunProcs(void);
    extern u8 HSD_PadGetRawQueueCount(void);
    char *s = lbl_80189460;
    s32 *st = (s32 *)(lbl_801A8D78 + 0x4C);
    u32 *cnt;
    s32 i;
    u32 tmp;

    switch (*st) {
    case 0:
        *(s32 *)(lbl_801A8D78 + 0x5C) = 0;
        lbl_801FF698 = 0;
        pauseInit(0);
        frameInit(0);
        frameLoopBegin();
        drawInit(0x100, 0);
        testInitData();
        testFrameStart();
        *st = *st + 1;
        break;
    case 1:
        cnt = (u32 *)(lbl_801A8D78 + 0x3C);
        *cnt = 0;
        testFrameWait();
        padUpdate();
        tmp = *arg0 & 0xFF;
        padAdjustWrapH(&tmp, 1, 8);
        *arg0 = (*arg0 & ~0xFF) | tmp;
        dbgMoveTo(0x10, 0x10);
        dbgPrintf(s + 0x10000 - 0x33CC);
        dbgPrintf(&lbl_801FEBE4);
        switch (*arg0 & 0xFF) {
        case 0: dbgPrintf(s + 0x10000 - 0x33BC); break;
        case 1: dbgPrintf(s + 0x10000 - 0x33AC); break;
        case 2: dbgPrintf(s + 0x10000 - 0x33A0); break;
        case 3: dbgPrintf(s + 0x10000 - 0x3394); break;
        case 4: dbgPrintf(s + 0x10000 - 0x3388); break;
        case 5: dbgPrintf(s + 0x10000 - 0x337C); break;
        case 6: dbgPrintf(s + 0x10000 - 0x336C); break;
        case 7: dbgPrintf(&lbl_801FEC54); break;
        }
        if (padClearFlagOnPress(arg0, 0x1000, 0) != 0) {
            *st = *st + 1;
        }
        taskRunLists(5, 0x19);
        HSD_GObj_RunProcs();
        taskRunLists(0, 5);
        fn_800A5C18();
        frameDraw();
        *cnt = HSD_PadGetRawQueueCount();
        while (*cnt != 0) {
            padUpdate();
            taskRunLists(5, 0x19);
            HSD_GObj_RunProcs();
            taskRunLists(0, 5);
            *cnt = *cnt - 1;
        }
        break;
    case 2:
        *st = *st + 1;
        break;
    case 3:
        taskRunAll();
        frameLoopEnd();
        frameExit();
        pauseExit();
        modelFreeAll();
        assetFreeByFlags(0xFF, 0x10000);
        drawExit();
        i = 0x31;
        do {
            gobjFreeList(i);
        } while (--i >= 0);
        *arg0 &= ~0x200;
        *(s32 *)(lbl_801A8D78 + 0x50) = 0;
        *st = 0;
        break;
    }
    return *(s32 *)(lbl_801A8D78 + 0x5C);
}

static inline u32 SwapWordBytes(u8 *src) {
    u32 v = *(u32 *)src;
    return (v << 24) | ((v >> 16) & 0xFF00) | (v & 0xFF00) | ((v >> 16) & 0xFF);
}

/* One word of the byte swap test loops in testRun: read as bytes, then as a word. */
#define SWAP_BYTES(dst, src, n) \
    (dst)[n] = ((src)[(n) * 4 + 3] << 24) | ((src)[(n) * 4] << 16) | ((src)[(n) * 4 + 2] << 8) | (src)[(n) * 4 + 1]
#define SWAP_WORD(dst, src, n, v) \
    v = ((u32 *)(src))[n]; \
    (dst)[n] = ((v) << 24) | (((v) >> 16) & 0xFF00) | ((v) & 0xFF00) | (((v) >> 16) & 0xFF)

s32 testRun(s32 arg0) {
    extern char lbl_80196120[];
    extern u32 lbl_801FF6F0;
    extern s32 lbl_801FF698;
    extern void hostInit(void);
    extern void hostExit(void);
    extern s32 testMenu(u32 *);
    extern s32 testNormal(void);
    extern s32 testGame(void);
    extern s32 testFaceEdit(void);
    extern s32 testSeqEdit(void);
    extern s32 testTxgViewer(void);
    extern s32 testMemoryCard(void);
    extern s32 testMovie(void);
    u8 order[4] = { 0x10, 0x20, 0x30, 0x40 };
    char name[0x4C];
    s32 *st;
    s32 *work;
    s32 *done;
    u8 *a;
    u8 *b;
    u8 *src;
    u32 *dst;
    u32 v;
    u32 start;
    u32 end;
    u32 time;
    s32 i;

    /* Byte swap speed test. Nothing uses the results: the reports were probably compiled out. */
    (void)SwapWordBytes(order);
    a = (u8 *)heapAlloc(lbl_801A8760, 0x64000);
    b = (u8 *)heapAlloc(lbl_801A8760, 0x64000);
    if (b != 0 && a != 0) {
        src = a;
        start = OSGetTick();
        dst = (u32 *)b;
        for (i = 0x19000; i > 0; i -= 8) {
            SWAP_BYTES(dst, src, 0);
            SWAP_BYTES(dst, src, 1);
            SWAP_BYTES(dst, src, 2);
            SWAP_BYTES(dst, src, 3);
            SWAP_BYTES(dst, src, 4);
            SWAP_BYTES(dst, src, 5);
            SWAP_BYTES(dst, src, 6);
            SWAP_BYTES(dst, src, 7);
            src += 0x20;
            dst += 8;
        }
        end = OSGetTick();
        time = end - start;
        src = a;
        start = OSGetTick();
        dst = (u32 *)b;
        for (i = 0x19000; i > 0; i -= 8) {
            SWAP_WORD(dst, src, 0, v);
            SWAP_WORD(dst, src, 1, v);
            SWAP_WORD(dst, src, 2, v);
            SWAP_WORD(dst, src, 3, v);
            SWAP_WORD(dst, src, 4, v);
            SWAP_WORD(dst, src, 5, v);
            SWAP_WORD(dst, src, 6, v);
            SWAP_WORD(dst, src, 7, v);
            src += 0x20;
            dst += 8;
        }
        end = OSGetTick();
        time = end - start;
    }
    if (a != 0) {
        heapFree(lbl_801A8760, (s32)a);
    }
    if (b != 0) {
        heapFree(lbl_801A8760, (s32)b);
    }
    sprintf(name, lbl_80196120);
    for (i = 0; i < 64; i++) {
        if (name[i] == 0) {
            break;
        }
    }
    lbl_801FF6F0 &= 0xFF;
    lbl_801FF6F0 |= 0x200;
    work = (s32 *)lbl_801A8D78;
    work[0x50 / 4] = 0;
    st = &work[0x4C / 4];
    *st = 0;
    hostInit();
    do {
        done = &work[0x5C / 4];
        switch (lbl_801FF6F0 & 0x3FF) {
        default: testMenu(&lbl_801FF6F0); break;
        case 0: testNormal(); break;
        case 1: testGame(); break;
        case 2: testFaceEdit(); break;
        case 3: testSeqEdit(); break;
        case 4: testTxgViewer(); break;
        case 5: testMemoryCard(); break;
        case 6: testMovie(); break;
        case 7:
            work[0x5C / 4] = 1;
            *st = -1;
            break;
        }
        lbl_801FF698++;
    } while (*st != -1 || *done != 1);
    *done = 0;
    hostExit();
    return *done;
}

void testInitData(void) {
    M2C_UNK testCamCallback(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK testMtxCallback(M2C_UNK, M2C_UNK);
    M2C_UNK testJointCallback(M2C_UNK, M2C_UNK);
    M2C_UNK testModelCallback(M2C_UNK, M2C_UNK);
    M2C_UNK objListClear();
    extern s32 lbl_801FEC5C;
    if ((s32) lbl_801FEC5C != 0) {
        testCamCallback(0, 0, 0);
        testMtxCallback(0, 0);
        testJointCallback(0, 0);
        testModelCallback(0, 0);
        lbl_801FEC5C = 0;
    }
    objListClear();
}

void testZListProc(void) {
    extern u32 lbl_801A8C34[];
    void zlistSetMode(s32, s32);
    u32 pad[2];
    if (lbl_801A8C34[9] & 0x800) {
        if (lbl_801A8C34[10] & 1) {
            zlistSetMode(1, 1);
        }
        if (lbl_801A8C34[10] & 2) {
            zlistSetMode(0, 0);
        }
    }
}

void testDrawCross(f32 *p, u32 c0, u32 c1, f32 d) {
    void HSD_ClearVtxDesc();
    void GXSetVtxAttrFmt(u32, u32, u32, u32, u32);
    void HSD_StateInitTev();
    void HSD_SetupRenderMode(u32);
    void GXSetVtxDesc(u32, u32);
    void GXSetCurrentMtx(u32);
    void *HSD_CObjGetCurrent();
    void HSD_CObjGetViewingMtx(void *, void *);
    void GXLoadPosMtxImm(void *, u32);
    void HSD_StateSetLineWidth(u32, u32);
    f32 sp30[12];

    HSD_ClearVtxDesc();
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    HSD_StateInitTev();
    HSD_SetupRenderMode(0x48000002);
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetCurrentMtx(0);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), sp30);
    GXLoadPosMtxImm(sp30, 0);
    HSD_StateSetLineWidth(6, 5);
    GXBegin(0xA8, 0, 6);
    GXPosition3f32_(p[0] + d, p[1], p[2]); GXColor1u32_(c0);
    GXPosition3f32_(p[0] - d, p[1], p[2]); GXColor1u32_(c0);
    GXPosition3f32_(p[0], p[1] + d, p[2]); GXColor1u32_(c0);
    GXPosition3f32_(p[0], p[1] - d, p[2]); GXColor1u32_(c0);
    GXPosition3f32_(p[0], p[1], p[2] + d); GXColor1u32_(c1);
    GXPosition3f32_(p[0], p[1], p[2] - d); GXColor1u32_(c1);
}

void testDrawInterest(u32 arg0, u32 arg1) {
    void testDrawCross(void *, s32, s32, f32);
    void *HSD_CObjGetInterestWObj();
    u32 HSD_CObjGetCurrent();
    void HSD_WObjGetPosition(void *, void *);
    extern f32 lbl_80201080;
    u32 sp10[4];
    u32 temp_r3;
    void *p;

    temp_r3 = HSD_CObjGetCurrent();
    if ((arg1 == 0U) && (temp_r3 != 0U) && ((p = HSD_CObjGetInterestWObj()) != 0)) {
        HSD_WObjGetPosition(p, sp10);
        testDrawCross(sp10, -0x80, 0xFF000080, lbl_80201080);
    }
}

void testCamFreeData(s32 arg0) {
    extern char lbl_801ADE0C[];
    void HSD_ObjFree(void *, s32);
    HSD_ObjFree(lbl_801ADE0C, arg0);
}

void testMtxFreeData(s32 arg0) {
    extern char lbl_801ADE38[];
    void HSD_ObjFree(void *, s32);
    HSD_ObjFree(lbl_801ADE38, arg0);
}

void testJointFreeData(s32 arg0) {
    extern char lbl_801ADE64[];
    void HSD_ObjFree(void *, s32);
    HSD_ObjFree(lbl_801ADE64, arg0);
}

void testModelFreeData(u32 *arg0) {
    void OSFreeToHeap(s32, u32);
    void HSD_ObjFree(void *, void *);
    extern u32 lbl_801ADE90[];
    extern s32 __OSCurrHeap;
    u32 *p = &arg0[0];
    u32 v = *(u32 *)((u8 *)p + 0x18);
    if (v != 0U) {
        OSFreeToHeap(__OSCurrHeap, v);
    }
    HSD_ObjFree(lbl_801ADE90, p);
}

void *testCamCallback(u8 arg0, u32 arg1, s32 arg2) {
    extern u8 lbl_801ADDE8[];
    extern f32 lbl_80200FA8;
    extern f32 lbl_80200FAC;
    extern void *HSD_ObjAlloc(void *);
    u8 *q = lbl_801ADDE8;
    u16 *var_r31;
    f32 z;
    switch (arg0) {
    case 0:
        HSD_ObjAllocInit(q + 0x24, 0x24, 4);
        var_r31 = 0;
        break;
    case 4:
        var_r31 = HSD_ObjAlloc(q + 0x24);
        if (var_r31 != 0) {
            var_r31[3] = 0;
            var_r31[1] = 0;
            var_r31[0] = 0;
            z = lbl_80200FA8;
            *(f32 *)(var_r31 + 4) = z;
            *(f32 *)(var_r31 + 6) = z;
            *(f32 *)(var_r31 + 8) = lbl_80200FAC;
            *(s32 *)(var_r31 + 16) = arg2;
        }
        break;
    case 5:
        var_r31 = HSD_ObjAlloc(q + 0x24);
        if (var_r31 != 0) {
            var_r31[3] = 0;
            var_r31[1] = 0;
            var_r31[0] = 0;
            z = lbl_80200FA8;
            *(f32 *)(var_r31 + 4) = z;
            *(f32 *)(var_r31 + 6) = z;
            *(f32 *)(var_r31 + 8) = lbl_80200FAC;
            *(s32 *)(var_r31 + 16) = arg2;
            if (arg1 != 0) {
                GObj_InitUserData((void *)arg1, 0, testCamFreeData, var_r31);
            }
        }
        break;
    }
    return var_r31;
}

void *testMtxCallback(u8 arg0, void *arg1) {
    extern void mtxIdentity(void *);
    extern void *HSD_ObjAlloc(void *);
    extern void HSD_ObjAllocInit(void *, s32, s32);
    extern u8 lbl_801ADDE8[];
    extern f32 lbl_80200FA8;
    u8 *q = lbl_801ADDE8;
    f32 *var_r31;
    f32 z;
    switch (arg0) {
    case 0:
        HSD_ObjAllocInit(q + 0x50, 0x78, 4);
        var_r31 = 0;
        break;
    case 4:
        var_r31 = HSD_ObjAlloc(q + 0x50);
        if (var_r31 != 0) {
            z = lbl_80200FA8;
            var_r31[2] = z;
            var_r31[1] = z;
            var_r31[0] = z;
            var_r31[5] = z;
            var_r31[4] = z;
            var_r31[3] = z;
            mtxIdentity(var_r31 + 6);
            mtxIdentity(var_r31 + 18);
        }
        break;
    case 5:
        var_r31 = HSD_ObjAlloc(q + 0x50);
        if (var_r31 != 0) {
            z = lbl_80200FA8;
            var_r31[2] = z;
            var_r31[1] = z;
            var_r31[0] = z;
            var_r31[5] = z;
            var_r31[4] = z;
            var_r31[3] = z;
            mtxIdentity(var_r31 + 6);
            mtxIdentity(var_r31 + 18);
            if (arg1 != 0) {
                GObj_InitUserData(arg1, 1, testMtxFreeData, var_r31);
            }
        }
        break;
    }
    return var_r31;
}

void *testJointCallback(u8 arg0, u8 *arg1) {
    extern u8 lbl_801ADDE8[];
    extern void *HSD_ObjAlloc(void *);
    extern void jobjCountReset(void);
    extern void jobjCountTree(u8 *, s32);
    extern s32 jobjCountGet(s32);
    extern void testJointFreeData(void);
    u8 *q = lbl_801ADDE8;
    u8 *var_r31;
    u16 *var_r30;
    s32 pad[2];
    switch (arg0) {
    case 0:
        HSD_ObjAllocInit(q + 0x7C, 0x10, 4);
        var_r30 = 0;
        break;
    case 4:
        var_r30 = HSD_ObjAlloc(q + 0x7C);
        if (var_r30 != 0) {
            var_r30[1] = 0;
            var_r30[0] = 0;
            var_r30[3] = 0;
            var_r30[2] = 0;
            if (arg1 != 0) {
                var_r31 = *(u8 **)(arg1 + 0x28);
            }
            if (var_r31 != 0) {
                jobjCountReset();
                jobjCountTree(var_r31, 0xFF);
                var_r30[4] = (s16)jobjCountGet(0);
                *(u8 **)(var_r30 + 6) = var_r31;
            } else {
                *(u8 **)(var_r30 + 6) = 0;
            }
        }
        break;
    case 5:
        var_r30 = HSD_ObjAlloc(q + 0x7C);
        if (var_r30 != 0) {
            var_r30[1] = 0;
            var_r30[0] = 0;
            var_r30[3] = 0;
            var_r30[2] = 0;
            if (arg1 != 0) {
                var_r31 = *(u8 **)(arg1 + 0x28);
            }
            if (var_r31 != 0) {
                jobjCountReset();
                jobjCountTree(var_r31, 0xFF);
                var_r30[4] = (s16)jobjCountGet(0);
                *(u8 **)(var_r30 + 6) = var_r31;
            } else {
                *(u8 **)(var_r30 + 6) = 0;
            }
            if (arg1 != 0) {
                GObj_InitUserData(arg1, 2, testJointFreeData, var_r30);
            }
        }
        break;
    }
    return var_r30;
}

s32 testModelCallback(u8 arg0, u32 arg1) {
    extern void testModelInitData(u32, s32);
    extern s32 HSD_ObjAlloc(void *);
    extern void HSD_ObjAllocInit(void *, s32, s32);
    extern void testModelFreeData(void);
    extern u8 lbl_801ADDE8[];
    u8 *q = lbl_801ADDE8;
    s32 var_r31;
    switch (arg0) {
    case 0:
        HSD_ObjAllocInit(q + 0xA8, 0x1C, 4);
        var_r31 = 0;
        break;
    case 4:
        var_r31 = HSD_ObjAlloc(q + 0xA8);
        if (var_r31 != 0) {
            testModelInitData(arg1, var_r31);
        }
        break;
    case 5:
        var_r31 = HSD_ObjAlloc(q + 0xA8);
        if (var_r31 != 0) {
            testModelInitData(arg1, var_r31);
            if (arg1 != 0U) {
                GObj_InitUserData((void *)arg1, 3, testModelFreeData, (void *)var_r31);
            }
        }
        break;
    }
    return var_r31;
}

s32 testNormal(void) {
    extern void frameLoopBegin(void);
    extern void frameLoopEnd(void);
    extern void frameDraw(void);
    extern void frameInit(s32);
    extern void frameExit(void);
    extern void taskRunAll(void);
    extern void taskRunLists(s32, s32);
    extern void taskSendAll(s32);
    extern void padUpdate(void);
    extern void pauseInit(s32);
    extern void pauseExit(void);
    extern void sysCheckReset(void);
    extern void assetFreeByFlags(s32, s32);
    extern void modelFreeAll(void);
    extern void testGridCallback(s32, s32);
    extern void testNormalInit(void);
    extern void drawInit(s32, s32);
    extern void drawExit(void);
    extern void fn_800A5C18(void);
    extern void gobjFreeList(u8);
    extern void testFrameWait(void);
    extern void testFrameStart(void);
    extern void mcStartLoad(s32);
    extern void mcStartSave(s32);
    extern void fn_800C9A68(void);
    extern void fn_800C9A6C(void);
    extern void HSD_GObj_RunProcs(void);
    extern u8 HSD_PadGetRawQueueCount(void);
    extern s32 lbl_801FF698;
    s32 *st = (s32 *)(lbl_801A8D78 + 0x4C);
    u32 *cnt;
    s32 i;
    s32 pad;

    switch (*st) {
    case 0:
        lbl_801FF698 = 0;
        *(s32 *)(lbl_801A8D78 + 0x5C) = 0;
        drawInit(0x100, 0);
        mcRunStartup(0);
        fn_800C9A68();
        testNormalInit();
        pauseInit(1);
        frameInit(0);
        frameLoopBegin();
        *st = *st + 1;
        testFrameStart();
        break;
    case 1:
        cnt = (u32 *)(lbl_801A8D78 + 0x3C);
        *cnt = 0;
        testFrameWait();
        sysCheckReset();
        padUpdate();
        if (pauseUpdate(lbl_801A8C34) < 0) {
            *st = -1;
        }
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        if (lbl_801A8C34[9] & 0x10) {
            if (lbl_801A8C34[10] & 0x200) {
                mcStartLoad(0);
            } else if (lbl_801A8C34[10] & 0x400) {
                mcStartSave(0);
            }
        }
        fn_800A5C18();
        frameDraw();
        *cnt = HSD_PadGetRawQueueCount();
        while (*cnt != 0) {
            padUpdate();
            if (pauseUpdate(lbl_801A8C34) < 0) {
                *st = -1;
            }
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            *cnt = *cnt - 1;
        }
        break;
    case -1:
        testCubeCallback(0xE);
        testGridCallback(0xE, 0);
        taskSendAll(1);
        taskRunAll();
        frameLoopEnd();
        frameExit();
        pauseExit();
        modelFreeAll();
        assetFreeByFlags(0xFF, 0x10000);
        drawExit();
        fn_800C9A6C();
        i = 0x31;
        do {
            gobjFreeList(i);
        } while (--i >= 0);
        *(s32 *)(lbl_801A8D78 + 0x5C) = 1;
        break;
    }
    pad = 0;
    return *(s32 *)(lbl_801A8D78 + 0x5C);
}

/* Load a texture file and register it under an id. */
static inline s32 loadTexFile(char *name, s32 id) {
    extern s32 txgLoad(s32, s32);
    extern s32 texIdAdd(u32, s32);
    s32 tex = txgLoad((s32)name, 0x800);
    texIdAdd(tex, id);
    return tex;
}

void testNormalInit(void) {
    extern s32 testLightCreate(s32, u32);
    extern void testLightLoad(s32, void *, s32);
    extern void testCubeCallback(s32);
    extern void testGridCallback(s32, s32);
    extern void testModelLoad(s32, void *, s32);
    extern void HSD_GObj_SetupProc(void *, void *, s32);
    extern void *GObj_Create(s32, s32, s32);
    extern void GObj_SetupGXLink(void *, void *, s32, s32);
    extern void testCamSelect(void), testPrimTask(void), testTextTask(void), testFadeTask(void), testZListProc(void), testDrawInterest(void), fn_800B1104(void);
    extern char lbl_80189460[];
    extern s16 lbl_801FEB90;
    extern s16 lbl_801FF69C;
    char *b = lbl_80189460;
    void *h;
    s32 flags;

    testCubeCallback(0);
    testGridCallback(0, 0xFF0080);
    h = GObj_Create(0x9000, 0x14, 0);
    HSD_GObj_SetupProc(h, testZListProc, 0);
    h = GObj_Create(0x9000, 0x14, 0x80);
    HSD_GObj_SetupProc(h, testCamSelect, 0);
    lbl_801FEB90 = 1;
    lbl_801FF69C = 0;
    testCamCreate(0x100001, 0);
    testCamCreate(0x100002, 1);
    testCamCreate(0x100004, 2);
    testCamCreate(0x100008, 0);
    testCamCreate(0x100001, 0x10);
    flags = (testCamAddCount(0) << 8) & 0xFFFF00;
    testCamCreate(0x100002, flags | 0x80000000 | 0x11);
    testCamCreate(0x100004, flags | 0x80000000 | 0x12);
    testCamCreate(0x100008, flags | 0x80000000 | 0x13);
    testCamCreate(0x100001, 0xF0);
    flags = (testCamAddCount(0) << 8) & 0xFFFF00;
    testCamCreate(0x100001, flags | 0x80000000 | 0xF1);
    h = GObj_Create(0x8000, 0x1E, 0x80);
    GObj_SetupGXLink(h, testDrawInterest, 0x14, 0xFF);
    HSD_GObj_SetupProc(h, fn_800B1104, 0);
    testLightCreate(0, 0x80);
    testLightCreate(1, 0x80);
    testLightCreate(2, 0x80);
    testLightCreate(3, 0x80);
    testLightLoad(0, b + 0xCD58, 0x80);
    testModelLoad(0x14, b + 0xCD58, 0);
    loadTexFile(b + 0xCCEC, 0x4000);
    loadTexFile(b + 0xCCFC, 0x9010);
    loadTexFile(b + 0xCD10, 0x9011);
    loadTexFile(b + 0xCD28, 0x9000);
    loadTexFile(b + 0xCD38, 0x9001);
    loadTexFile(b + 0xCD48, 0x9002);
    *taskCreate(0xF, testPrimTask, 8) = 0;
    *taskCreate(0xF, testTextTask, 8) = 0;
    *taskCreate(0xF, testFadeTask, 0x38) = 0;
}

s32 testGame(void) {
    extern s16 lbl_801AA188[];
    extern u8 lbl_801FAEA0[];
    extern s32 lbl_801FF698;
    extern s32 lbl_80201108;
    extern void fightCreate();
    extern void frameInit();
    extern void testFrameStart();
    extern void fn_800BBB48();
    extern void testGameInit(void);
    extern void drawInit(s32, s32);
    extern void drawExit(void);
    extern s32 gobjFreeList(u8);
    extern void fn_800C9A68(void);
    extern void fn_800C9A6C(void);
    s32 pad[4];
    s32 *state = (s32 *)(lbl_801A8D78 + 0x4C);
    switch (*state) {
    case 0: {
        s32 t;
        drawInit(0x100, 0);
        lbl_801AA12C[0x1B] = 4;
        dbgRunGameMenu(0);
        dbgRunGameMenu(1);
        dbgRunPadMenu(0);
        *state = 0;
        *(s32 *)((u8 *)&lbl_801AAFF8 + 0x44) = lbl_801AA188[0x19];
        fightCreate(0);
        chrCreate(0, lbl_801AA188[0x27], lbl_801AA188[0x1B], lbl_801AA188[0x1F], lbl_801AA188[6], lbl_801AA188[0x23], 0);
        chrCreate(1, lbl_801AA188[0x28], lbl_801AA188[0x1C], lbl_801AA188[0x20], lbl_801AA188[7], lbl_801AA188[0x24], 0);
        chrCreate(2, lbl_801AA188[0x29], lbl_801AA188[0x1D], lbl_801AA188[0x21], lbl_801AA188[8], lbl_801AA188[0x25], 0);
        chrCreate(3, lbl_801AA188[0x2A], lbl_801AA188[0x1E], lbl_801AA188[0x22], lbl_801AA188[9], lbl_801AA188[0x26], 0);
        gameApplyOptions((u8 *)lbl_801AA12C);
        gameApplyDebugMenu((u8 *)lbl_801AA188);
        fn_800C9A68();
        testGameInit();
        lbl_801FF698 = 0;
        *(s32 *)(lbl_801A8D78 + 0x5C) = 0;
        pauseInit(1);
        frameInit(0);
        frameLoopBegin();
        t = *state;
        *state = t + 1;
        testFrameStart(t);
        break;
    }
    case 1: {
        u32 *cnt = (u32 *)lbl_801A8D78;
        frameWait();
        frameRender();
        *(cnt += 0xF) = 0;
        fn_800BBB48(0);
        padUpdate();
        if (pauseUpdate(lbl_801A8C34) < 0) {
            *state = -1;
        }
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        framePresent();
        taskSendAll(8);
        *cnt = (u8)HSD_PadGetRawQueueCount();
        while (*cnt != 0) {
            fn_800BBB48(0);
            padUpdate();
            if (pauseUpdate(lbl_801A8C34) < 0) {
                *state = -1;
            }
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            *cnt = *cnt - 1;
        }
        break;
    }
    case -1: {
        s32 i;
        *(s32 *)(lbl_801FAEA0 + 0x48) = lbl_80201108;
        taskSendAll(1);
        taskRunAll();
        frameLoopEnd();
        frameExit();
        pauseExit();
        drawExit();
        fn_800C9A6C();
        i = 0x31;
        do {
            gobjFreeList((u8)i);
            i -= 1;
        } while (i >= 0);
        modelFreeAll();
        assetFreeByFlags(0xFF, 0x10000);
        padSetConfig(0);
        *(s32 *)(lbl_801A8D78 + 0x5C) = 1;
        break;
    }
    }
    return *(s32 *)(lbl_801A8D78 + 0x5C);
}

void testGameInit(void) {
    extern void testZListProc(void);
    extern void testDrawInterest(void);
    extern void fn_800B1104(void);
    extern void testBoneMenuTask(void);
    extern void testFadeTask(void);
    extern void testBoneTask(void);
    extern void testCamSelect(void);
    s32 buf[6];
    s32 h;
    s32 *p;
    h = GObj_Create(0x9000, 0x14, 0);
    HSD_GObj_SetupProc(h, testZListProc, 0);
    h = GObj_Create(0x9000, 0x14, 0x80);
    HSD_GObj_SetupProc(h, testCamSelect, 0);
    h = GObj_Create(0x8000, 0x1E, 0x80);
    GObj_SetupGXLink(h, testDrawInterest, 0x14, 0xFF);
    HSD_GObj_SetupProc(h, fn_800B1104, 0);
    p = taskCreate(0xF, testBoneTask, 0x28);
    *p = 0;
    p = taskCreate(0xF, testFadeTask, 0x38);
    *p = 0;
    p = taskCreate(0xF, testBoneMenuTask, 0xA8);
    *p = 0;
}

s32 testTxgViewer(void) {
    extern void frameLoopBegin(void);
    extern void frameLoopEnd(void);
    extern void frameDraw(void);
    extern void frameInit(s32);
    extern void frameExit(void);
    extern void taskRunAll(void);
    extern void taskRunLists(s32, s32);
    extern void padUpdate(void);
    extern void pauseInit(s32);
    extern void pauseExit(void);
    extern void assetFreeByFlags(s32, s32);
    extern void modelFreeAll(void);
    extern void drawInit(s32, s32);
    extern void drawExit(void);
    extern void fn_800A5C18(void);
    extern void gobjFreeList(u8);
    extern void testFrameWait(void);
    extern void testFrameStart(void);
    extern void sysCheckReset(void);
    extern void fn_800C9A68(void);
    extern void fn_800C9A6C(void);
    extern void HSD_GObj_RunProcs(void);
    extern u8 HSD_PadGetRawQueueCount(void);
    extern void testTxgTask(void);
    extern s32 lbl_801FF698;
    s32 *st = (s32 *)(lbl_801A8D78 + 0x4C);
    u32 *cnt;
    s32 i;

    switch (*st) {
    case 0:
        lbl_801FF698 = 0;
        *(s32 *)(lbl_801A8D78 + 0x5C) = 0;
        drawInit(0x100, 0);
        fn_800C9A68();
        pauseInit(1);
        frameInit(0);
        frameLoopBegin();
        *taskCreate(0xF, testTxgTask, 0x38) = 0;
        testFrameStart();
        *st = *st + 1;
        break;
    case 1:
        cnt = (u32 *)(lbl_801A8D78 + 0x3C);
        *cnt = 0;
        testFrameWait();
        sysCheckReset();
        padUpdate();
        if (pauseUpdate(lbl_801A8C34) < 0) {
            *st = -1;
        }
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        fn_800A5C18();
        frameDraw();
        *cnt = HSD_PadGetRawQueueCount();
        while (*cnt != 0) {
            padUpdate();
            if (pauseUpdate(lbl_801A8C34) < 0) {
                *st = -1;
            }
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            *cnt = *cnt - 1;
        }
        break;
    case -1:
        taskSendAll(1);
        taskRunAll();
        frameLoopEnd();
        frameExit();
        pauseExit();
        modelFreeAll();
        assetFreeByFlags(0xFF, 0x10000);
        drawExit();
        fn_800C9A6C();
        i = 0x31;
        do {
            gobjFreeList(i);
        } while (--i >= 0);
        *(s32 *)(lbl_801A8D78 + 0x5C) = 1;
        break;
    }
    return *(s32 *)(lbl_801A8D78 + 0x5C);
}

s32 testMemoryCard(void) {
    extern void frameLoopBegin(void);
    extern void frameLoopEnd(void);
    extern void frameDraw(void);
    extern void frameInit(s32);
    extern void frameExit(void);
    extern void taskRunAll(void);
    extern void taskRunLists(s32, s32);
    extern void padUpdate(void);
    extern void pauseInit(s32);
    extern void pauseExit(void);
    extern void assetFreeByFlags(s32, s32);
    extern void modelFreeAll(void);
    extern void drawInit(s32, s32);
    extern void drawExit(void);
    extern void gobjFreeList(u8);
    extern void testFrameWait(void);
    extern void testFrameStart(void);
    extern void sysCheckReset(void);
    extern void fn_800C9A68(void);
    extern void fn_800C9A6C(void);
    extern void HSD_GObj_RunProcs(void);
    extern u8 HSD_PadGetRawQueueCount(void);
    extern void testCardTask(void);
    extern s32 lbl_801FF698;
    s32 *st = (s32 *)(lbl_801A8D78 + 0x4C);
    u32 *cnt;
    s32 i;

    switch (*st) {
    case 0:
        lbl_801FF698 = 0;
        *(s32 *)(lbl_801A8D78 + 0x5C) = 0;
        drawInit(0x100, 0);
        fn_800C9A68();
        pauseInit(1);
        frameInit(0);
        frameLoopBegin();
        *taskCreate(0xF, testCardTask, 0xA8) = 0;
        testFrameStart();
        *st = *st + 1;
        break;
    case 1:
        cnt = (u32 *)(lbl_801A8D78 + 0x3C);
        *cnt = 0;
        testFrameWait();
        sysCheckReset();
        padUpdate();
        if (pauseUpdate(lbl_801A8C34) < 0) {
            *st = -1;
        }
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        frameDraw();
        *cnt = HSD_PadGetRawQueueCount();
        while (*cnt != 0) {
            padUpdate();
            if (pauseUpdate(lbl_801A8C34) < 0) {
                *st = -1;
            }
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            *cnt = *cnt - 1;
        }
        break;
    case -1:
        taskSendAll(1);
        taskRunAll();
        frameLoopEnd();
        frameExit();
        pauseExit();
        modelFreeAll();
        assetFreeByFlags(0xFF, 0x10000);
        drawExit();
        fn_800C9A6C();
        i = 0x31;
        do {
            gobjFreeList(i);
        } while (--i >= 0);
        *(s32 *)(lbl_801A8D78 + 0x5C) = 1;
        break;
    }
    return *(s32 *)(lbl_801A8D78 + 0x5C);
}

s32 testMovie(void) {
    extern void frameLoopBegin(void);
    extern void frameLoopEnd(void);
    extern s32 frameWait();
    extern void frameDraw(void);
    extern void frameInit(s32);
    extern void frameExit(void);
    extern void taskRunAll(void);
    extern void taskRunLists(s32, s32);
    extern void padUpdate(void);
    extern void pauseInit(s32);
    extern void pauseExit(void);
    extern void modelFreeAll(void);
    extern void drawInit(s32, s32);
    extern void drawExit(void);
    extern void gobjFreeList(u8);
    extern void testFrameStart(void);
    extern void fn_800C9A68(void);
    extern void fn_800C9A6C(void);
    extern void OSCheckActiveThreads(void);
    extern void HSD_GObj_RunProcs(void);
    extern void testMovieTask(void);
    extern s32 lbl_801FF698;
    s32 *st = (s32 *)(lbl_801A8D78 + 0x4C);
    s32 i;

    switch (*st) {
    case 0:
        lbl_801FF698 = 0;
        *(s32 *)(lbl_801A8D78 + 0x5C) = 0;
        drawInit(0x100, 0);
        fn_800C9A68();
        pauseInit(1);
        frameInit(0);
        frameLoopBegin();
        *taskCreate(0x13, testMovieTask, 0x38) = 0;
        testFrameStart();
        OSCheckActiveThreads();
        *st = *st + 1;
        break;
    case 1:
        frameWait();
        *(s32 *)(lbl_801A8D78 + 0x3C) = 0;
        padUpdate();
        if (pauseUpdate(lbl_801A8C34) < 0) {
            *st = -1;
        }
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        frameDraw();
        break;
    case -1:
        taskSendAll(1);
        taskRunAll();
        frameLoopEnd();
        frameExit();
        pauseExit();
        modelFreeAll();
        assetFreeByFlags(0xFF, 0x10000);
        drawExit();
        fn_800C9A6C();
        i = 0x31;
        do {
            gobjFreeList(i);
        } while (--i >= 0);
        *(s32 *)(lbl_801A8D78 + 0x5C) = 1;
        break;
    }
    return *(s32 *)(lbl_801A8D78 + 0x5C);
}

typedef struct { u8 pad0[0x34]; u32 frame; } DebugState;
typedef struct { f32 x, y, z, w; } QuatA0128;
static inline void quatCopy(QuatA0128 *dst, QuatA0128 *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = src->w;
}

void faceEditDraw(u8 *arg0) {
    typedef struct Menu_800A0128 {
        u8 pad0[8];
        s16 x, y;
        u8 padC[4];
        s32 mode;
        u32 flags;
        s32 kind;
        s32 frame;
        s32 joint;
        u8 pad24[0x10];
        s32 unk34;
        s32 unk38;
        u8 pad3C[0x18];
        s32 unk54;
        u8 pad58[0xC];
        s32 unk64;
        u8 pad68[0xC];
        f32 unk74, unk78, unk7C, unk80;
    } Menu_800A0128;
    extern char lbl_80189460[];
    extern char lbl_801FEBF4, lbl_801FEBFC, lbl_801FEC18, lbl_801FEC54, lbl_801FEC60, lbl_801FEC68, lbl_801FEC70, lbl_801FEC78, lbl_801FEC80, lbl_801FEC88, lbl_801FEC90, lbl_801FEC98, lbl_801FECA0, lbl_801FECA4, lbl_801FECAC, lbl_801FECB4, lbl_801FECBC;
    extern f32 lbl_80200FDC, lbl_802010F4;
    extern s32 jobjGetMtx();
    extern void dbgDrawAxes(void *, void *, f32);
    extern void axisToRot(void *, void *);
    char *s = lbl_80189460;
    Menu_800A0128 *m = (Menu_800A0128 *)arg0;
    u8 *o = *(u8 **)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x668) + 0x108);
    u8 *e;
    s32 i;
    f32 v[4];

    dbgSetPos(m->x, m->y, 0);
    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    dbgPrintf(s + 0xCD6C);
    if (m->flags & 1) {
        switch (m->mode) {
        case 0:
            if (m->flags & 0x200) {
                dbgPrintf(s + 0xCD78, m->frame, m->unk64);
                if (m->flags & 0x8000) {
                    dbgPrintf(s + 0xCD8C, m->unk64, m->frame);
                } else if (m->flags & 0x4000) {
                    dbgPrintf(s + 0xCD9C);
                } else if (m->flags & 0x400) {
                    dbgPrintf(s + 0xCDA8);
                } else if (m->flags & 0x1800) {
                    dbgPrintf(s + 0xCDB4, m->unk74, m->unk78);
                } else {
                    dbgPrintf(s + 0xCDC8, m->unk78);
                    dbgPrintf(s + 0xCDD8, m->unk7C);
                }
                dbgPrintf(&lbl_801FEC18);
                dbgPrintf(s + 0xCDE4);
                dbgPrintf(s + 0xCDF8);
                dbgPrintf(s + 0xCE0C);
                dbgPrintf(s + 0xCE20);
                dbgPrintf(s + 0xCE34);
                dbgPrintf(s + 0xCE44);
            } else {
                if (m->kind == 0) {
                    dbgPrintf(s + 0xCE5C, m->joint + 0x5A, lbl_80200FDC * m->unk80);
                } else {
                    dbgPrintf(s + 0xCE5C, m->joint + 0x5A, m->unk80);
                }
                e = *(u8 **)(o + 0x38) + (m->joint + 0x5A) * 0xB4;
                if ((m->flags & 0x400) || m->unk54 != 0) {
                    dbgDrawAxes(0, (void *)jobjGetMtx(*(s32 *)(e + 0xA8)), lbl_802010F4);
                    if (m->unk54 != 0) {
                        m->unk54--;
                    }
                }
                if (m->flags & 2) {
                    switch (m->kind) {
                    case 0:
                        dbgPrintf(&lbl_801FEC60);
                        quatCopy((QuatA0128 *)&v, (QuatA0128 *)(e + 0x24));
                        axisToRot(lbl_801A8D78 + 0xF60, e + 0x24);
                        dbgPrintf(s + 0xCE6C, *(f32 *)(lbl_801A8D78 + 0xF60));
                        dbgPrintf(s + 0xCE78, *(f32 *)(lbl_801A8D78 + 0xF64));
                        dbgPrintf(s + 0xCE84, *(f32 *)(lbl_801A8D78 + 0xF6C));
                        break;
                    case 1:
                        dbgPrintf(&lbl_801FEBF4);
                        quatCopy((QuatA0128 *)&v, (QuatA0128 *)(e + 4));
                        break;
                    case 2:
                        dbgPrintf(&lbl_801FEBFC);
                        quatCopy((QuatA0128 *)&v, (QuatA0128 *)(e + 0x14));
                        break;
                    }
                    if (m->kind == 0) {
                        dbgDrawAxes(0, (void *)jobjGetMtx(*(s32 *)(e + 0xA8)), lbl_802010F4);
                    } else {
                        dbgPrintf(&lbl_801FEC68, v[0]);
                        dbgPrintf(&lbl_801FEC70, v[1]);
                        dbgPrintf(&lbl_801FEC78, v[2]);
                    }
                } else {
                    for (i = 0; i < 3; i++) {
                        if (m->kind == i) {
                            dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                        } else {
                            dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                        }
                        switch (i) {
                        case 0: dbgPrintf(&lbl_801FEC60); break;
                        case 1: dbgPrintf(&lbl_801FEBF4); break;
                        case 2: dbgPrintf(&lbl_801FEBFC); break;
                        }
                    }
                }
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                dbgPrintf(&lbl_801FEC18);
                if (m->flags & 2) {
                    dbgPrintf(s + 0xCE90);
                } else {
                    dbgPrintf(s + 0xCE9C);
                }
                if (m->flags & 0x400) {
                    dbgPrintf(&lbl_801FEC80);
                } else {
                    dbgPrintf(&lbl_801FEC18);
                }
                if (m->flags & 2) {
                    dbgPrintf(s + 0xCEA8);
                } else {
                    dbgPrintf(s + 0xCEB4);
                }
                if (m->flags & 0x800) {
                    dbgPrintf(&lbl_801FEC80);
                } else {
                    dbgPrintf(&lbl_801FEC18);
                }
            }
            break;
        case 1:
            dbgPrintf(s + 0xCEC0, m->unk38);
            dbgPrintf(&lbl_801FEC88);
            if (m->flags & 2) {
                if (m->unk34 != 0) {
                    if (*(u32 *)(lbl_801A8D78 + 0x34) & 8) {
                        dbgSetColor(0xFF, 0, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf(&lbl_801FEC90);
                    dbgPrintf(s + 0xCECC);
                } else {
                    if (*(u32 *)(lbl_801A8D78 + 0x34) & 8) {
                        dbgSetColor(0xFF, 0, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf(&lbl_801FEC98);
                }
            } else if (m->unk34 != 0) {
                if (*(u32 *)(lbl_801A8D78 + 0x34) & 8) {
                    dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                } else {
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                }
                dbgPrintf(&lbl_801FEC90);
            } else {
                if (*(u32 *)(lbl_801A8D78 + 0x34) & 8) {
                    dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                } else {
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                }
                dbgPrintf(&lbl_801FECA0);
            }
            break;
        case 2:
            dbgPrintf(&lbl_801FECA4);
            if (m->flags & 2) {
                if (m->unk34 != 0) {
                    if (*(u32 *)(lbl_801A8D78 + 0x34) & 8) {
                        dbgSetColor(0xFF, 0, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf(&lbl_801FEC90);
                    dbgPrintf(s + 0xCED8);
                } else {
                    if (*(u32 *)(lbl_801A8D78 + 0x34) & 8) {
                        dbgSetColor(0xFF, 0, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf(&lbl_801FECA0);
                }
            } else if (m->unk34 != 0) {
                if (*(u32 *)(lbl_801A8D78 + 0x34) & 8) {
                    dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                } else {
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                }
                dbgPrintf(&lbl_801FEC90);
            } else {
                if (*(u32 *)(lbl_801A8D78 + 0x34) & 8) {
                    dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                } else {
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                }
                dbgPrintf(&lbl_801FECA0);
            }
            break;
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (m->mode == i && (((DebugState *)lbl_801A8D78)->frame & 8)) {
                dbgSetColor(0xFF, 0xFF, 0, 0xFF);
            } else {
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            }
            switch (i) {
            case 0: dbgPrintf(&lbl_801FECAC); break;
            case 1: dbgPrintf(&lbl_801FECB4); break;
            case 2: dbgPrintf(&lbl_801FECBC); break;
            case 3: dbgPrintf(&lbl_801FEC54); break;
            }
        }
    }
    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    dbgSetPos(0, 0, 1);
}

/* Uses the work area by member; the byte view comes back after the function. */
#undef lbl_801A8D78
void faceEditUpdate(void *arg0) {
    typedef struct {
        f32 rot[4];
        f32 pos[4];
        f32 scale[4];
    } JointPose;
    typedef struct {
        u8 pad0[0x10];
        s32 mode;
        u32 flags;
        s32 kind;
        s32 frame;
        s32 joint;
        u8 pad24[0x10];
        s32 unk34;
        s32 unk38;
        u8 pad3C[0x18];
        s32 unk54;
        u8 pad58[0xC];
        s32 unk64;
        u8 pad68[0xC];
        f32 unk74, unk78, unk7C, unk80;
        JointPose *poses;
        JointPose *cur;
    } PoseEditor;
    extern char lbl_80189460[];
    extern f32 lbl_801FF6F4;
    extern s32 padAdjustWrapV(s32 *, s32, s32);
    extern s32 padAdjustWrapH(s32 *, s32, s32);
    extern s32 padSetFlagOnPress(u32 *, u32, u32);
    extern s32 padClearFlagOnPress(u32 *, u32, u32);
    extern s32 padToggleFlagOnPress(u32 *, u32, u32);
    extern void axisToRot(void *, void *);
    extern void poseCopy(void *, void *);
    extern void poseToJoint(void *, void *);
    extern void poseFromJoint(void *, void *);
    extern s32 boneCountUp(f32 *, f32, f32);
    extern void poseBlendJoint(void *, void *, f32);
    extern s32 hostLoadFile(char *, void **, u32 *);
    extern s32 hostSaveFile(void *, void *, u32, s32);
    extern char *strcat(char *, const char *);
    extern u32 strlen(const char *);
    PoseEditor *m = arg0;
    char *s = lbl_80189460;
    u8 *chr = *(u8 **)((u8 *)&lbl_801AAFF8 + 0x668);
    JointPose *poses = m->poses;
    u8 *obj = *(u8 **)(chr + 0x108);
    JointPose tmp[13];
    JointPose *file;
    char path[0x100];
    JointPose *out;
    s32 costume;
    s32 both;
    int i, j;
    f32 left;

    switch (m->mode) {
    case 0:
        if (padToggleFlagOnPress(&m->flags, 0x40, 0x200) != 0) {
            m->unk54 = 0;
            m->flags &= ~0x3C00;
            if (!(m->flags & 0x200)) {
                for (i = 0; i < 13; i++) {
                    poseToJoint(*(u8 **)(obj + 0x38) + (i + 0x5A) * 0xB4, &m->cur[i]);
                }
            }
        }
        if (m->flags & 0x200) {
            if (!(lbl_801A8C34[9] & 0xC10) && !(m->flags & 0xC400)) {
                if (padAdjustWrapH(&m->frame, 1, 0x10) != 0) {
                    m->unk74 = 0.0f;
                }
            }
            if (!(lbl_801A8C34[9] & 0x20)) {
                if (padToggleFlagOnPress(&m->flags, 0x400, 0x1000) != 0) {
                    m->unk74 = 0.0f;
                }
            }
            if (m->flags & 0x8000) {
                if (m->unk54 == 0 && poses != NULL) {
                    for (i = 0; i < 13; i++) {
                        poseCopy(&tmp[i], &poses[i + m->unk64 * 13]);
                    }
                    for (i = 0; i < 13; i++) {
                        poseCopy(&poses[i + m->unk64 * 13], &poses[i + m->frame * 13]);
                    }
                    for (i = 0; i < 13; i++) {
                        poseCopy(&poses[i + m->frame * 13], &tmp[i]);
                    }
                }
                if (++m->unk54 > 20) {
                    m->flags &= ~0x8000;
                }
            } else if (m->flags & 0x4000) {
                if (m->unk54 == 0) {
                    for (i = 0; i < 13; i++) {
                        poseFromJoint(&m->cur[i], *(u8 **)(obj + 0x38) + (i + 0x5A) * 0xB4);
                    }
                }
                if (++m->unk54 > 20) {
                    m->flags &= ~0x4000;
                }
            } else if (m->flags & 0x1C00) {
                if (m->flags & 0x400) {
                    if (m->unk54 == 0 && poses != NULL) {
                        for (i = 0; i < 13; i++) {
                            poses[i + m->frame * 13] = m->cur[i];
                        }
                    }
                    if (++m->unk54 > 20) {
                        m->flags &= ~0x400;
                    }
                } else if (m->unk74 >= 0.0f) {
                    if (boneCountUp(&m->unk74, m->unk78, m->unk7C) != 0) {
                        if (poses != NULL) {
                            for (i = 0; i < 13; i++) {
                                poseToJoint(*(u8 **)(obj + 0x38) + (i + 0x5A) * 0xB4, &poses[i + m->frame * 13]);
                            }
                        }
                        m->unk74 = -1.0f;
                    } else {
                        left = m->unk78 - m->unk74;
                        if (poses != NULL) {
                            for (i = 0; i < 13; i++) {
                                poseBlendJoint(*(u8 **)(obj + 0x38) + (i + 0x5A) * 0xB4, &poses[i + m->frame * 13], left);
                            }
                        }
                    }
                } else if (m->flags & 0x1000) {
                    m->frame++;
                    if (m->frame >= 16) {
                        m->frame = 0;
                    }
                    m->unk74 = 0.0f;
                } else {
                    m->flags &= ~0x800;
                }
            } else if (lbl_801A8C34[9] & 0x20) {
                if (padSetFlagOnPress(&m->flags, 0x800, 0x8000) != 0) {
                    m->unk54 = 0;
                }
                if (lbl_801A8C34[10] & 0x100) {
                    m->unk64 = m->frame;
                }
            } else if (!(m->flags & 0x1000)) {
                if (padSetFlagOnPress(&m->flags, 0x100, 0x800) != 0) {
                    m->unk74 = 0.0f;
                }
                if (lbl_801A8C34[9] & 0x10) {
                    if (!(m->flags & 0x800)) {
                        if (lbl_801A8C34[8] & 1) {
                            m->unk78 -= 1.0f;
                            if (m->unk78 <= 1.0f) {
                                m->unk78 = 1.0f;
                            }
                        } else if (lbl_801A8C34[8] & 2) {
                            m->unk78 += 1.0f;
                        }
                        if (lbl_801A8C34[8] & 8) {
                            m->unk7C += 0.1f;
                        } else if (lbl_801A8C34[8] & 4) {
                            m->unk7C -= 0.1f;
                            if (m->unk7C <= 0.1f) {
                                m->unk7C = 0.1f;
                            }
                        }
                        if (padSetFlagOnPress(&m->flags, 0x800, 0x4000) != 0) {
                            m->unk54 = 0;
                        }
                    }
                } else if (padSetFlagOnPress(&m->flags, 0x800, 0x400) != 0) {
                    m->unk54 = 0;
                }
            }
            padClearFlagOnPress(&m->flags, 0x200, 1);
        } else {
            if (!(lbl_801A8C34[9] & 0xC10)) {
                if (padAdjustWrapH(&m->joint, 1, 13) != 0) {
                    m->unk54 = 20;
                }
                both = 0;
            } else if (m->flags & 0x800) {
                both = 1;
            } else {
                both = 0;
            }
            if (m->flags & 2) {
                u8 *e = *(u8 **)(obj + 0x38) + (m->joint + 0x5A) * 0xB4;
                if (!(lbl_801A8C34[9] & 0xC10)) {
                    if (lbl_801A8C34[8] & 8) {
                        m->unk80 += 0.01f;
                    } else if (lbl_801A8C34[8] & 4) {
                        m->unk80 -= 0.01f;
                    }
                    if (m->unk80 < 0.01f) {
                        m->unk80 = 0.01f;
                    }
                }
                switch (m->kind) {
                case 0:
                    axisToRot(lbl_801A8D78.rot, e + 0x24);
                    if (lbl_801A8C34[9] & 0x400) {
                        if (lbl_801A8C34[9] & 1) {
                            if (m->flags & 0x1000) {
                                if (lbl_801A8C34[8] & 1) {
                                    lbl_801A8D78.rot[0] += 10.0f * m->unk80;
                                }
                                if (m->flags & 0x2000) {
                                    if (lbl_801A8D78.rot[0] >= 0.1f) {
                                        if (lbl_801FF6F4 < 0.0f) {
                                            lbl_801A8D78.rot[1] = 180.0f + lbl_801FF6F4;
                                        } else {
                                            lbl_801A8D78.rot[1] = lbl_801FF6F4 - 180.0f;
                                        }
                                        m->flags &= ~0x2000;
                                    }
                                }
                            } else {
                                if (lbl_801A8C34[8] & 1) {
                                    lbl_801A8D78.rot[0] -= 10.0f * m->unk80;
                                }
                                if (lbl_801A8D78.rot[0] < 0.0f) {
                                    lbl_801FF6F4 = lbl_801A8D78.rot[1];
                                    m->flags |= 0x3000;
                                    lbl_801A8D78.rot[0] = 0.0f;
                                }
                            }
                        } else {
                            if (lbl_801A8C34[8] & 2) {
                                lbl_801A8D78.rot[0] += 10.0f * m->unk80;
                            }
                            m->flags &= ~0x3000;
                        }
                        if (lbl_801A8D78.rot[0] > 90.0f) {
                            lbl_801A8D78.rot[0] = 90.0f;
                        }
                    }
                    if (lbl_801A8C34[9] & 0x800) {
                        if (lbl_801A8C34[8] & 1) {
                            lbl_801A8D78.rot[1] -= 10.0f * m->unk80;
                        } else if (lbl_801A8C34[8] & 2) {
                            lbl_801A8D78.rot[1] += 10.0f * m->unk80;
                        }
                        if (lbl_801A8D78.rot[1] <= -180.0f) {
                            lbl_801A8D78.rot[1] += 360.0f;
                        }
                        if (lbl_801A8D78.rot[1] > 180.0f) {
                            lbl_801A8D78.rot[1] -= -360.0f;
                        }
                    }
                    if (lbl_801A8C34[9] & 0x10) {
                        if (lbl_801A8C34[8] & 1) {
                            lbl_801A8D78.rot[3] -= 10.0f * m->unk80;
                        } else if (lbl_801A8C34[8] & 2) {
                            lbl_801A8D78.rot[3] += 10.0f * m->unk80;
                        }
                        if (lbl_801A8D78.rot[3] <= -180.0f) {
                            lbl_801A8D78.rot[3] += 360.0f;
                        }
                        if (lbl_801A8D78.rot[3] > 180.0f) {
                            lbl_801A8D78.rot[3] -= -360.0f;
                        }
                    }
                    rotToAxis((f32 *)(e + 0x24), lbl_801A8D78.rot);
                    break;
                case 1:
                    if ((lbl_801A8C34[9] & 0x400) || both != 0) {
                        if (lbl_801A8C34[8] & 1) {
                            *(f32 *)(e + 4) -= m->unk80;
                        } else if (lbl_801A8C34[8] & 2) {
                            *(f32 *)(e + 4) += m->unk80;
                        }
                    }
                    if ((lbl_801A8C34[9] & 0x800) || both != 0) {
                        if (lbl_801A8C34[8] & 1) {
                            *(f32 *)(e + 8) -= m->unk80;
                        } else if (lbl_801A8C34[8] & 2) {
                            *(f32 *)(e + 8) += m->unk80;
                        }
                    }
                    if ((lbl_801A8C34[9] & 0x10) || both != 0) {
                        if (lbl_801A8C34[8] & 1) {
                            *(f32 *)(e + 0xC) -= m->unk80;
                        } else if (lbl_801A8C34[8] & 2) {
                            *(f32 *)(e + 0xC) += m->unk80;
                        }
                    }
                    break;
                case 2:
                    if ((lbl_801A8C34[9] & 0x400) || both != 0) {
                        if (lbl_801A8C34[8] & 1) {
                            *(f32 *)(e + 0x14) -= m->unk80;
                        } else if (lbl_801A8C34[8] & 2) {
                            *(f32 *)(e + 0x14) += m->unk80;
                        }
                    }
                    if ((lbl_801A8C34[9] & 0x800) || both != 0) {
                        if (lbl_801A8C34[8] & 1) {
                            *(f32 *)(e + 0x18) -= m->unk80;
                        } else if (lbl_801A8C34[8] & 2) {
                            *(f32 *)(e + 0x18) += m->unk80;
                        }
                    }
                    if ((lbl_801A8C34[9] & 0x10) || both != 0) {
                        if (lbl_801A8C34[8] & 1) {
                            *(f32 *)(e + 0x1C) -= m->unk80;
                        } else if (lbl_801A8C34[8] & 2) {
                            *(f32 *)(e + 0x1C) += m->unk80;
                        }
                    }
                    break;
                }
                padClearFlagOnPress(&m->flags, 0x200, 2);
            } else {
                padAdjustWrapV(&m->kind, 1, 3);
                padToggleFlagOnPress(&m->flags, 0x400, 0x400);
                padToggleFlagOnPress(&m->flags, 0x800, 0x800);
                padToggleFlagOnPress(&m->flags, 0x100, 2);
                padClearFlagOnPress(&m->flags, 0x200, 1);
            }
            for (i = 0; i < 13; i++) {
                poseFromJoint(&m->cur[i], *(u8 **)(obj + 0x38) + (i + 0x5A) * 0xB4);
            }
        }
        break;
    case 1:
        if (m->flags & 2) {
            if (m->unk34 != 0) {
                if (*(s32 *)(chr + 0x20) != 0) {
                    costume = 10;
                } else {
                    costume = 0;
                }
                switch (*(s32 *)(chr + 0x18)) {
                case 0:
                case 5:
                default: sprintf(path, s + 0xCEE4, *(s32 *)(chr + 0x1C), costume); break;
                case 1: sprintf(path, s + 0xCF04, *(s32 *)(chr + 0x1C), costume); break;
                case 2: sprintf(path, s + 0xCF24, *(s32 *)(chr + 0x1C), costume); break;
                case 3: sprintf(path, s + 0xCF44, *(s32 *)(chr + 0x1C), costume); break;
                case 4: sprintf(path, s + 0xCF64, *(s32 *)(chr + 0x1C), costume); break;
                case 6: sprintf(path, s + 0xCF84, *(s32 *)(chr + 0x1C), costume); break;
                case 7: sprintf(path, s + 0xCFA4, *(s32 *)(chr + 0x1C), costume); break;
                case 8: sprintf(path, s + 0xCFC4, *(s32 *)(chr + 0x1C), costume); break;
                case 9: sprintf(path, s + 0xCFE4, *(s32 *)(chr + 0x1C), costume); break;
                case 10: sprintf(path, s + 0xD004, *(s32 *)(chr + 0x1C), costume); break;
                case 11: sprintf(path, s + 0xD024, *(s32 *)(chr + 0x1C), costume); break;
                case 12: sprintf(path, s + 0xD044, *(s32 *)(chr + 0x1C), costume); break;
                case 13: sprintf(path, s + 0xD064, *(s32 *)(chr + 0x1C), costume); break;
                case 14: sprintf(path, s + 0xD084, *(s32 *)(chr + 0x1C), costume); break;
                case 15: sprintf(path, s + 0xD0A4, *(s32 *)(chr + 0x1C), costume); break;
                case 16: sprintf(path, s + 0xD0C4, *(s32 *)(chr + 0x1C), costume); break;
                case 17: sprintf(path, s + 0xD0E4, *(s32 *)(chr + 0x1C), costume); break;
                }
                if (hostLoadFile(path, (void **)&file, NULL) == 0) {
                    for (j = 0; j < 16; j++) {
                        for (i = 0; i < 13; i++) {
                            poses[i + j * 13] = file[i + j * 13];
                        }
                    }
                    heapFree(lbl_801A8760, (s32)file);
                }
            } else {
                m->flags &= ~1;
            }
            m->flags &= ~2;
        } else {
            padAdjustWrapH(&m->unk34, 1, 2);
            if (*(s32 *)(chr + 0x20) != 0) {
                m->unk38 = 10;
            } else {
                m->unk38 = 0;
            }
            padToggleFlagOnPress(&m->flags, 0x100, 2);
            padClearFlagOnPress(&m->flags, 0x200, 1);
        }
        break;
    case 2:
        if (m->flags & 2) {
            if (m->unk34 != 0) {
                s32 costume;
                char *buf;
                char *line;
                if (*(s32 *)(chr + 0x20) != 0) {
                    costume = 10;
                } else {
                    costume = 0;
                }
                buf = (char *)heapAlloc(lbl_801A8760, 0xA000);
                line = (char *)heapAlloc(lbl_801A8760, 0x100);
                if (buf != NULL && line != NULL) {
                    switch (*(s32 *)(chr + 0x18)) {
                    case 0:
                    case 5:
                    default: sprintf(buf, s + 0xCEE4, *(s32 *)(chr + 0x1C), costume); break;
                    case 1: sprintf(buf, s + 0xCF04, *(s32 *)(chr + 0x1C), costume); break;
                    case 2: sprintf(buf, s + 0xCF24, *(s32 *)(chr + 0x1C), costume); break;
                    case 3: sprintf(buf, s + 0xCF44, *(s32 *)(chr + 0x1C), costume); break;
                    case 4: sprintf(buf, s + 0xCF64, *(s32 *)(chr + 0x1C), costume); break;
                    case 6: sprintf(buf, s + 0xCF84, *(s32 *)(chr + 0x1C), costume); break;
                    case 7: sprintf(buf, s + 0xCFA4, *(s32 *)(chr + 0x1C), costume); break;
                    case 8: sprintf(buf, s + 0xCFC4, *(s32 *)(chr + 0x1C), costume); break;
                    case 9: sprintf(buf, s + 0xCFE4, *(s32 *)(chr + 0x1C), costume); break;
                    case 10: sprintf(buf, s + 0xD004, *(s32 *)(chr + 0x1C), costume); break;
                    case 11: sprintf(buf, s + 0xD024, *(s32 *)(chr + 0x1C), costume); break;
                    case 12: sprintf(buf, s + 0xD044, *(s32 *)(chr + 0x1C), costume); break;
                    case 13: sprintf(buf, s + 0xD064, *(s32 *)(chr + 0x1C), costume); break;
                    case 14: sprintf(buf, s + 0xD084, *(s32 *)(chr + 0x1C), costume); break;
                    case 15: sprintf(buf, s + 0xD0A4, *(s32 *)(chr + 0x1C), costume); break;
                    case 16: sprintf(buf, s + 0xD0C4, *(s32 *)(chr + 0x1C), costume); break;
                    case 17: sprintf(buf, s + 0xD0E4, *(s32 *)(chr + 0x1C), costume); break;
                    }
                    if (hostSaveFile(buf, NULL, 0, 0) == 0) {
                        out = (JointPose *)heapAlloc(lbl_801A8760, 0x2700);
                        for (j = 0; j < 16; j++) {
                            for (i = 0; i < 13; i++) {
                                out[i + j * 13] = poses[i + j * 13];
                            }
                        }
                        hostSaveFile(NULL, out, 0x2700, 1);
                        hostSaveFile(NULL, NULL, 0, 4);
                    }
                    switch (*(s32 *)(chr + 0x18)) {
                    case 0:
                    case 5:
                    default: sprintf(buf, s + 0xD104, *(s32 *)(chr + 0x1C), costume); break;
                    case 1: sprintf(buf, s + 0xD120, *(s32 *)(chr + 0x1C), costume); break;
                    case 2: sprintf(buf, s + 0xD13C, *(s32 *)(chr + 0x1C), costume); break;
                    case 3: sprintf(buf, s + 0xD158, *(s32 *)(chr + 0x1C), costume); break;
                    case 4: sprintf(buf, s + 0xD174, *(s32 *)(chr + 0x1C), costume); break;
                    case 6: sprintf(buf, s + 0xD190, *(s32 *)(chr + 0x1C), costume); break;
                    case 7: sprintf(buf, s + 0xD1AC, *(s32 *)(chr + 0x1C), costume); break;
                    case 8: sprintf(buf, s + 0xD1C8, *(s32 *)(chr + 0x1C), costume); break;
                    case 9: sprintf(buf, s + 0xD1E4, *(s32 *)(chr + 0x1C), costume); break;
                    case 10: sprintf(buf, s + 0xD200, *(s32 *)(chr + 0x1C), costume); break;
                    case 11: sprintf(buf, s + 0xD21C, *(s32 *)(chr + 0x1C), costume); break;
                    case 12: sprintf(buf, s + 0xD238, *(s32 *)(chr + 0x1C), costume); break;
                    case 13: sprintf(buf, s + 0xD254, *(s32 *)(chr + 0x1C), costume); break;
                    case 14: sprintf(buf, s + 0xD270, *(s32 *)(chr + 0x1C), costume); break;
                    case 15: sprintf(buf, s + 0xD28C, *(s32 *)(chr + 0x1C), costume); break;
                    case 16: sprintf(buf, s + 0xD2A8, *(s32 *)(chr + 0x1C), costume); break;
                    case 17: sprintf(buf, s + 0xD2C4, *(s32 *)(chr + 0x1C), costume); break;
                    }
                    if (hostSaveFile(buf, NULL, 0, 0) == 0) {
                        sprintf(buf, s + 0xD2E0, *(s32 *)(chr + 0x1C), costume);
                        for (j = 0; j < 16; j++) {
                            sprintf(line, s + 0xD2F4, j);
                            strcat(buf, line);
                            for (i = 0; i < 13; i++) {
                                sprintf(line, s + 0xD30C, i + 0x5A, poses[i + j * 13].rot[0], poses[i + j * 13].rot[1], poses[i + j * 13].rot[2], poses[i + j * 13].rot[3]);
                                strcat(buf, line);
                                sprintf(line, s + 0xD33C, poses[i + j * 13].pos[0], poses[i + j * 13].pos[1], poses[i + j * 13].pos[2], poses[i + j * 13].pos[3]);
                                strcat(buf, line);
                                sprintf(line, s + 0xD35C, poses[i + j * 13].scale[0], poses[i + j * 13].scale[1], poses[i + j * 13].scale[2], poses[i + j * 13].scale[3]);
                                strcat(buf, line);
                            }
                        }
                        hostSaveFile(NULL, buf, strlen(buf), 1);
                        hostSaveFile(NULL, NULL, 0, 4);
                    }
                }
                if (buf != NULL) {
                    heapFree(lbl_801A8760, (s32)buf);
                }
                if (line != NULL) {
                    heapFree(lbl_801A8760, (s32)line);
                }
            } else {
                m->flags &= ~1;
            }
            m->flags &= ~2;
        } else {
            padAdjustWrapH(&m->unk34, 1, 2);
            padToggleFlagOnPress(&m->flags, 0x100, 2);
            padClearFlagOnPress(&m->flags, 0x200, 1);
        }
        break;
    default:
        m->mode = -1;
        break;
    }
}

#define lbl_801A8D78 ((u8 *)&lbl_801A8D78)

extern char lbl_801968B4[];
extern f32 lbl_80200FA8, lbl_8020107C, lbl_80201080, lbl_802010E4;
extern void mtxGetTrans(void *, void *);
extern s32 jobjGetMtx(s32);
extern s32 padAdjustWrapV(s32 *, s32, s32);
extern s32 padSetFlagOnPress(u32 *, u32, u32);
extern s32 padClearFlagOnPress(u32 *, u32, u32);
extern s32 testMenuDraw(u8 *);
extern void testCamSetTarget(void *, void *);
extern void testCamControl(s32, s32);
extern void boneOptionsOr(s32);
extern void boneFlagsOr(void *, s32, s32);
extern void boneFlagsClear(void *, s32, s32);
extern void poseFromJoint(void *, void *);
extern void fileSelectFree(void);
extern void faceEditUpdate(void *);

#pragma push
#pragma inline_depth(0)
s32 faceEditTask(void *arg0, u32 arg1) {
    typedef struct {
        f32 rot[4];
        f32 pos[4];
        f32 scale[4];
    } JointPose;
    typedef struct {
        s32 state;
        u8 pad4[0xC];
        s32 mode;
        u32 flags;
        u8 pad18[0x1C];
        s32 unk34;
        s32 unk38;
        s32 unk3C;
        s32 unk40;
        u8 pad44[0x20];
        s32 unk64;
        u8 pad68[8];
        s32 unk70;
        f32 unk74, unk78, unk7C, unk80;
        JointPose *poses;
        JointPose *cur;
    } PoseEditor;
    extern s32 taskSendAll();
    PoseEditor *m = arg0;
    u8 *obj;
    u8 *data;
    int joint;
    u8 *initObj;
    int i;
    int frame;
    f32 pos[3];

    if (arg1 != 0) {
        if (arg1 & 1) {
            m->state = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (m->state) {
    case 0:
        if ((initObj = *(u8 **)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x668) + 0x108)) != NULL) {
            m->cur = (JointPose *)heapAlloc(lbl_801A8760, 0x270);
            m->unk64 = 0xF;
            m->unk74 = lbl_80200FA8;
            m->unk78 = lbl_802010E4;
            m->unk7C = lbl_80201080;
            m->unk80 = lbl_8020107C;
            for (i = 0; i < 13; i++) {
                poseFromJoint(&m->cur[i], *(u8 **)(initObj + 0x38) + (i + 0x5A) * 0xB4);
            }
            m->state++;
        }
        break;
    case 1:
        if ((obj = *(u8 **)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x668) + 0x108)) != NULL) {
            boneOptionsOr(1);
            if (m->flags & 0x100) {
                if (*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) != NULL && lbl_801AA1F8[0] == 0) {
                    if (!(m->flags & 1) && (*(u32 *)(lbl_801A8C74 + 0x28) & 0x400)) {
                        m->unk70 ^= 1;
                    }
                    if (*(u8 **)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x30) != NULL) {
                        if (*(s32 *)(*(u8 **)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x30) + 4) != 0x10) {
                            *(s32 *)(lbl_801A8D78 + 0x60) = 0;
                            *(s32 *)(lbl_801A8D78 + 0x64) = 0x10;
                            taskSendAll(0x400, lbl_801A8D78);
                        }
                        if (!(m->flags & 1)) {
                            testCamControl(*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x30), 1);
                        } else {
                            testCamControl(*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x30), 0x11);
                        }
                        if (!(m->unk70 & 1)) {
                            mtxGetTrans((void *)jobjGetMtx(*(s32 *)(*(u8 **)(obj + 0x38) + 0x4E0)), (void *)pos);
                            testCamSetTarget(*(void **)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x30), (void *)pos);
                        }
                    }
                }
                if (!(m->flags & 1)) {
                    testMenuDraw(arg0);
                    if (padAdjustWrapV(&m->mode, 1, 4) != 0) {
                        m->unk40 = 0;
                        m->unk3C = 0;
                        m->unk38 = 0;
                        m->unk34 = 0;
                        m->flags &= ~2;
                    }
                    if (padSetFlagOnPress(&m->flags, 0x100, 1) != 0) {
                        m->flags &= ~0x3C00;
                    }
                    if (padClearFlagOnPress(&m->flags, 0x200, 1) != 0) {
                        m->mode = -1;
                    }
                } else {
                    faceEditUpdate(arg0);
                    testMenuDraw(arg0);
                }
                if ((u32)m->mode == 0xFFFFFFFF) {
                    m->flags &= ~0x100;
                }
            } else if (lbl_801A8C34[9] & 0x10) {
                if (padSetFlagOnPress(&m->flags, 0x800, 0x100) != 0) {
                    data = *(u8 **)(obj + 0x100);
                    m->poses = *(JointPose **)(data + 0x90);
                    if (m->poses == NULL) {
                        m->poses = (JointPose *)heapAlloc(lbl_801A8760, 0x2700);
                        for (frame = 0; frame < 16; frame++) {
                            for (joint = 0; joint < 13; joint++) {
                                poseFromJoint(&m->poses[frame * 13 + joint], *(u8 **)(obj + 0x38) + (joint + 0x5A) * 0xB4);
                            }
                        }
                        m->unk70 = 0x100;
                        *(JointPose **)(data + 0x90) = m->poses;
                    } else {
                        m->unk70 = 0;
                    }
                    m->flags &= ~3;
                    m->mode = 0;
                }
                if (lbl_801A8C34[10] & 0x400) {
                    if (m->flags & 0x100000) {
                        m->flags &= ~0x100000;
                        boneFlagsClear(obj, 1, 0x30000);
                    } else {
                        m->flags |= 0x100000;
                        boneFlagsOr(obj, 1, 0x30000);
                    }
                }
            }
            if (m->flags & 0x100000) {
                dbgPrintf(lbl_801968B4);
            }
        }
        break;
    case 0xF0:
        fileSelectFree();
        m->state = 0xF1;
    case 0xF1:
        if ((m->unk70 & 0x100) && m->poses != NULL) {
            heapFree(lbl_801A8760, (s32)m->poses);
        }
        if (m->cur != NULL) {
            heapFree(lbl_801A8760, (s32)m->cur);
        }
        taskDelete(arg0);
        break;
    }
    return 0;
}
#pragma pop

s32 testFaceEdit(void) {
    extern void frameLoopBegin(void);
    extern void frameLoopEnd(void);
    extern void frameRender(void);
    extern void framePresent(void);
    extern void frameInit(s32);
    extern void frameExit(void);
    extern void taskRunAll(void);
    extern void taskRunLists(s32, s32);
    extern void taskSendAll(s32);
    extern void padSetConfig(s32);
    extern void padUpdate(void);
    extern void pauseInit(s32);
    extern void pauseExit(void);
    extern s32 pauseUpdate(u32 *);
    extern void sysCheckReset(void);
    extern void assetFreeByFlags(s32, s32);
    extern void modelFreeAll(void);
    extern void gameApplyOptions(void *);
    extern void gameApplyDebugMenu(void *);
    extern void fightCreate(s32);
    extern void dbgRunGameMenu(s32);
    extern void dbgRunPadMenu(s32);
    extern void chrCreate(s32, s32, s16, s16, s16, s16, s32);
    extern void testFaceEditInit(void);
    extern void drawInit(s32, s32);
    extern void drawExit(void);
    extern void gobjFreeList(u8);
    extern void testFrameWait(void);
    extern void testFrameStart(s32);
    extern void boneSetWind(f32, f32, f32);
    extern void fn_800BBB48(s32);
    extern void fn_800C9A68(void);
    extern void fn_800C9A6C(void);
    extern u8 HSD_PadGetRawQueueCount(void);
    extern void HSD_GObj_RunProcs(void);
    extern s32 lbl_801FF698;
    extern f32 lbl_80200FA8;
    extern s32 lbl_8020111C;
    s32 pad[4];
    u8 *g = lbl_801A8D78;
    s32 *st = (s32 *)(g + 0x4C);
    u32 *cnt;
    s32 i, t;

    switch (*st) {
    case 0:
        drawInit(0x100, 0);
        lbl_801AA12C[0x1B] = 4;
        dbgRunGameMenu(0);
        dbgRunGameMenu(1);
        dbgRunPadMenu(0);
        *st = 0;
        *(s32 *)((u8 *)&lbl_801AAFF8 + 0x44) = lbl_801AA188[0x19];
        fightCreate(0);
        chrCreate(0, 0, lbl_801AA188[0x1B], lbl_801AA188[0x1F], lbl_801AA188[6], lbl_801AA188[0x23], 1);
        chrCreate(1, 0, lbl_801AA188[0x1C], lbl_801AA188[0x20], lbl_801AA188[7], lbl_801AA188[0x24], 1);
        gameApplyOptions(lbl_801AA12C);
        gameApplyDebugMenu(lbl_801AA188);
        fn_800C9A68();
        testFaceEditInit();
        lbl_801FF698 = 0;
        *(s32 *)(g + 0x5C) = 0;
        pauseInit(1);
        frameInit(0);
        frameLoopBegin();
        boneSetWind(lbl_80200FA8, lbl_80200FA8, lbl_80200FA8);
        t = *st;
        *st = t + 1;
        testFrameStart(t);
        break;
    case 1:
        testFrameWait();
        sysCheckReset();
        frameRender();
        cnt = (u32 *)(g + 0x3C);
        *cnt = 0;
        fn_800BBB48(1);
        padUpdate();
        if (pauseUpdate(lbl_801A8C34) < 0) {
            *st = -1;
        }
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        framePresent();
        taskSendAll(8);
        *cnt = HSD_PadGetRawQueueCount();
        while (*cnt != 0) {
            fn_800BBB48(1);
            padUpdate();
            if (pauseUpdate(lbl_801A8C34) < 0) {
                *st = -1;
            }
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            *cnt = *cnt - 1;
        }
        break;
    case -1:
        *(s32 *)(lbl_801FAEA0 + 0x48) = lbl_8020111C;
        taskSendAll(1);
        taskRunAll();
        frameLoopEnd();
        frameExit();
        pauseExit();
        drawExit();
        fn_800C9A6C();
        i = 0x31;
        do {
            gobjFreeList(i);
        } while (--i >= 0);
        modelFreeAll();
        assetFreeByFlags(0xFF, 0x10000);
        padSetConfig(0);
        *(s32 *)(lbl_801A8D78 + 0x5C) = 1;
        break;
    }
    return *(s32 *)(lbl_801A8D78 + 0x5C);
}

extern void testMenuInit(s32 *, s32, s16, s16);
void testFaceEditInit(void) {
    extern void testZListProc(void);
    extern void testDrawInterest(void);
    extern void fn_800B1104(void);
    extern void testBoneMenuTask(void);
    extern void faceEditTask(void);
    extern void faceEditDraw(void);
    extern void testCamSelect(void);
    s32 h;
    s32 *p;
    h = GObj_Create(0x9000, 0x14, 0);
    HSD_GObj_SetupProc(h, testZListProc, 0);
    h = GObj_Create(0x9000, 0x14, 0x80);
    HSD_GObj_SetupProc(h, testCamSelect, 0);
    h = GObj_Create(0x8000, 0x1E, 0x80);
    GObj_SetupGXLink(h, testDrawInterest, 0x14, 0xFF);
    HSD_GObj_SetupProc(h, fn_800B1104, 0);
    p = taskCreate(0xF, faceEditTask, 0xA8);
    p[1] = 0;
    p[0] = 0;
    testMenuInit(p, (s32)faceEditDraw, 8, 0xF0);
    p = taskCreate(0xF, testBoneMenuTask, 0xA8);
    *p = 0;
}

extern s32 padAdjustWrapH(s32 *, s32, s32);
extern u8 lbl_801ADEBC[];
extern s32 lbl_801FF6F8;
extern char lbl_801FEC18[4];
extern char lbl_801FECC4[4];
extern char lbl_801FECCC[4];
s32 seqEditTask(s32 *arg0, u32 arg1) {
    u8 *g = *(u8 **)((u8 *)&lbl_801AAFF8 + 0x668);
    char *b = lbl_80189460;
    St80026 *s = (St80026 *)&lbl_801AB6B0;
    if (arg1 != 0) {
        if (arg1 & 1) {
            *arg0 = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (*arg0) {
    case 0:
        if (g != 0) {
            editOpen(lbl_801ADEBC, 0);
            *arg0 += 1;
        case 1:
            if (g != 0) {
                editCheckAction();
                editLeave(1);
                if (lbl_801AA1F8[0] != 0) {
                    if (!(s->fC & 2)) {
                        if ((lbl_801A8C34[9] & 0x900) == 0x900) {
                            if (lbl_801A8C34[10] & 0x600) {
                                fn_80026594();
                            }
                        } else if (lbl_801A8C34[9] & 0x800) {
                            if (s->fC & 0x81) {
                                if (lbl_801A8C34[10] & 0x200) {
                                    editToggleFlags(0x10);
                                    editClearFlags(0x20);
                                } else if (lbl_801A8C34[10] & 0x400) {
                                    editToggleFlags(0x20);
                                    editClearFlags(0x10);
                                }
                            }
                        } else if (lbl_801A8C34[9] & 0x100) {
                            padAdjustWrapH(&lbl_801FF6F8, 1, 0x100);
                            if (lbl_801A8C34[10] & 0x200) {
                                editSelect(lbl_801FF6F8);
                            } else if (lbl_801A8C34[10] & 0x400) {
                                lbl_801FF6F8 = *(s32 *)(g + 0x230);
                                editSelect(lbl_801FF6F8);
                            }
                        } else if (lbl_801A8C34[10] & 0x200) {
                            *s->f524 = 0;
                        } else if (lbl_801A8C34[10] & 0x400) {
                            editToggleFlags(0x80);
                        }
                    } else if ((s->fC & 0x80) && !(s->fC & 1) && (lbl_801A8C34[10] & 0x800)) {
                        s->fC = s->fC & ~0x40;
                    }
                }
                dbgMoveTo(0x10, 0x40);
                dbgPrintf(b + 0xD460, lbl_801FF6F8, s->f10, s->f14);
                if (s->fC & 0x10) {
                    dbgPrintf(b + 0xD47C);
                } else if (s->fC & 0x20) {
                    dbgPrintf(b + 0xD488);
                } else if (s->fC & 1) {
                    dbgPrintf(b + 0xD494);
                }
                if (s->fC & 0x80) {
                    dbgPrintf(lbl_801FECC4);
                }
                if (s->fC & 2) {
                    dbgPrintf(lbl_801FECCC);
                }
                if (s->fC & 8) {
                    dbgSetColor(0xFF, 0, 0, 0xFF);
                    dbgPrintf(b + 0xD4A0);
                }
                dbgPrintf(lbl_801FEC18);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                dbgPrintf(b + 0xD4B0, *(s32 *)(g + 0x230), *(s32 *)(g + 0x21C));
                editPrintText(0);
                dbgMoveTo(0x10, 0x18);
            }
        }
        break;
    case 0xF0:
        *arg0 = 0xF1;
    case 0xF1:
        taskDelete(arg0);
        break;
    }
    return 0;
}

s32 testSeqEdit(void) {
    extern void frameLoopBegin(void);
    extern void frameLoopEnd(void);
    extern void frameRender(void);
    extern void framePresent(void);
    extern void frameInit(s32);
    extern void frameExit(void);
    extern void taskRunAll(void);
    extern void taskRunLists(s32, s32);
    extern void taskSendAll(s32);
    extern void padSetConfig(s32);
    extern void padUpdate(void);
    extern void pauseInit(s32);
    extern void pauseExit(void);
    extern s32 pauseUpdate(u32 *);
    extern void sysCheckReset(void);
    extern void assetFreeByFlags(s32, s32);
    extern void modelFreeAll(void);
    extern void gameApplyOptions(void *);
    extern void gameApplyDebugMenu(void *);
    extern void editClear(void *);
    extern void fightCreate(s32);
    extern void dbgRunGameMenu(s32);
    extern void dbgRunPadMenu(s32);
    extern void chrCreate(s32, s32, s16, s16, s16, s16, s32);
    extern void testSeqEditInit(void);
    extern void drawInit(s32, s32);
    extern void drawExit(void);
    extern void gobjFreeList(u8);
    extern void testFrameWait(void);
    extern void testFrameStart(s32);
    extern void boneSetWind(f32, f32, f32);
    extern void fn_800BBB48(s32);
    extern void fn_800C9A68(void);
    extern void fn_800C9A6C(void);
    extern u8 HSD_PadGetRawQueueCount(void);
    extern void HSD_GObj_RunProcs(void);
    extern s32 lbl_801FF698;
    extern f32 lbl_80200FA8;
    extern s32 lbl_80201120;
    s32 pad[4];
    u8 *g = lbl_801A8D78;
    s32 *st = (s32 *)(g + 0x4C);
    u32 *cnt;
    s32 i, t;

    switch (*st) {
    case 0:
        lbl_801AA12C[0x1B] = 4;
        dbgRunGameMenu(0);
        dbgRunGameMenu(1);
        dbgRunPadMenu(0);
        *st = 0;
        drawInit(0x100, 0);
        *(s32 *)((u8 *)&lbl_801AAFF8 + 0x44) = lbl_801AA188[0x19];
        fightCreate(0);
        chrCreate(0, 0, lbl_801AA188[0x1B], lbl_801AA188[0x1F], lbl_801AA188[6], lbl_801AA188[0x23], 0);
        chrCreate(1, 0, lbl_801AA188[0x1C], lbl_801AA188[0x20], lbl_801AA188[7], lbl_801AA188[0x24], 0);
        gameApplyOptions(lbl_801AA12C);
        gameApplyDebugMenu(lbl_801AA188);
        fn_800C9A68();
        testSeqEditInit();
        lbl_801FF698 = 0;
        *(s32 *)(g + 0x5C) = 0;
        pauseInit(1);
        frameInit(0);
        frameLoopBegin();
        boneSetWind(lbl_80200FA8, lbl_80200FA8, lbl_80200FA8);
        t = *st;
        *st = t + 1;
        testFrameStart(t);
        break;
    case 1:
        testFrameWait();
        sysCheckReset();
        frameRender();
        cnt = (u32 *)(g + 0x3C);
        *cnt = 0;
        fn_800BBB48(1);
        padUpdate();
        if (pauseUpdate(lbl_801A8C34) < 0) {
            *st = -1;
        }
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        framePresent();
        taskSendAll(8);
        *cnt = HSD_PadGetRawQueueCount();
        while (*cnt != 0) {
            fn_800BBB48(1);
            padUpdate();
            if (pauseUpdate(lbl_801A8C34) < 0) {
                *st = -1;
            }
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            *cnt = *cnt - 1;
        }
        break;
    case -1:
        *(s32 *)(lbl_801FAEA0 + 0x48) = lbl_80201120;
        editClear(lbl_801FAEA0);
        taskSendAll(1);
        taskRunAll();
        frameLoopEnd();
        frameExit();
        pauseExit();
        drawExit();
        fn_800C9A6C();
        i = 0x31;
        do {
            gobjFreeList(i);
        } while (--i >= 0);
        modelFreeAll();
        assetFreeByFlags(0xFF, 0x10000);
        padSetConfig(0);
        *(s32 *)(lbl_801A8D78 + 0x5C) = 1;
        break;
    }
    return *(s32 *)(lbl_801A8D78 + 0x5C);
}

extern s32 *taskCreate(s32, void *, s32);
void testSeqEditInit(void) {
    extern void testZListProc(void);
    extern void testDrawInterest(void);
    extern void fn_800B1104(void);
    extern void testBoneMenuTask(void);
    extern void seqEditTask(void);
    extern void testCamSelect(void);
    s32 h;
    s32 *p;
    h = GObj_Create(0x9000, 0x14, 0);
    HSD_GObj_SetupProc(h, testZListProc, 0);
    h = GObj_Create(0x9000, 0x14, 0x80);
    HSD_GObj_SetupProc(h, testCamSelect, 0);
    h = GObj_Create(0x8000, 0x1E, 0x80);
    GObj_SetupGXLink(h, testDrawInterest, 0x14, 0xFF);
    HSD_GObj_SetupProc(h, fn_800B1104, 0);
    p = taskCreate(0xF, testBoneMenuTask, 0xA8);
    *p = 0;
    p = taskCreate(0xF, seqEditTask, 0x38);
    *p = 0;
}
