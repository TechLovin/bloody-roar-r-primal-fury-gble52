/* 0x8008B190-0x8008DFB4. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern f32 lbl_80200DB4;
extern f64 lbl_80200E10;
extern f64 lbl_80200E18;
extern f32 versusTestPlate2X;
extern f32 versusTestPlate2Y;
extern f32 versusTestPlate2Z;
extern f32 versusTestPlate2W;
extern f32 versusTestPlate2H;
extern f32 lbl_80200DB0;
extern f32 lbl_80200DF4;
extern f32 lbl_80200E44;
extern f32 lbl_80200E50;
extern f32 lbl_80200E54;
extern char lbl_8018863C[];
extern char lbl_801885FC[];
extern f32 PSVECMag(void *);
extern f32 PSVECMag(void *);
extern f32 PSVECMag(void *);
void primAddSprite(u16, f32 *, f32 *, s32, u32, s32, f32 *, u16, f32);
extern void spriteCurSetColor(s32);
extern f32 PSVECMag(void *);
typedef union { u8 u8; u16 u16; u32 u32; f32 f32; } GXWGPipeF;
extern volatile GXWGPipeF GXWGFifoF : 0xCC008000;

#define PV_80091CEC(x, y, z, r, g, b, a) \
    GXWGFifoF.f32 = x; GXWGFifoF.f32 = y; GXWGFifoF.f32 = z; \
    GXWGFifoF.u8 = r; GXWGFifoF.u8 = g; GXWGFifoF.u8 = b; GXWGFifoF.u8 = a;
void GXBegin(u32, u32, u16);
void versusTestCamCreate(void);
void spriteBegin(s32, s32);
void spriteBeginCentered(s16 arg0, s32 arg1);
void spriteCurSetTex(s8 a, s8 b, s8 c);
void spriteCurSetPos(s16 arg0, s16 arg1);
void spriteCurSetSize(s16 arg0, s16 arg1);
void spriteCurClear(void);
extern s32 GObj_Create(s32, s32, s32);
extern void gobjSetObj(s32, s32, s32);
extern void GObj_SetupGXLink(s32, void *, s32, s32);
extern s32 txgLoad(s32, s32);
extern u32 padAll[];
extern u8 lbl_80188450[];
extern f32 versusTestChr1X, versusTestChr1Y, versusTestChr1Z, versusTestChr1W, versusTestChr1H, versusTestChr1RotX, versusTestChr1RotY, versusTestChr1RotZ, versusTestChr1Angle;
extern f32 versusTestChr2X, versusTestChr2Y, versusTestChr2Z, versusTestChr2W, versusTestChr2H, versusTestChr2RotX, versusTestChr2RotY, versusTestChr2RotZ, versusTestChr2Angle;
extern f32 lbl_80200E48, lbl_80200E4C;
extern f32 lbl_80200DC0, lbl_80200DE0, lbl_80200DE8, lbl_80200E24, lbl_80200E38, lbl_80200E3C, lbl_80200E40, lbl_80200E44;
extern s32 texIdSet(s32, s32);
extern f32 *sinTable;
extern char mainHeap[];
extern int heapAlloc();
void versusTestCreate(void);
void versusTestGridCreate(void);
s32 *taskCreate(s32, void *, s32);
extern s32 dbgPrintf(const char *, ...);
extern f32 *sinTable;
extern f32 *sinTable;
void *memset(void *, int, unsigned long);
void heapFree();
int heapAlloc();
s32 *taskCreate(s32 arg0, void *arg1, s32 arg2);
void taskDelete();
void dbgMoveTo(s32 arg0, s32 arg1);
s32 dbgPrintf(const char *fmt, ...);
extern void heapFree(void *, s32);
extern M2C_UNK GObj_InitUserData(void *, s32, void *, void *);
void camGXProc(u8 *arg0);
s32 txgLoad(s32 arg0, s32 arg1);
extern u8 padStates[];
extern void *memset(void *, int, u32);
extern f32 PSVECMag(void *);
void PSVECSubtract(s32, void *, void *);
void PSVECNormalize(void *, void *);
f32 PSVECMag(void *);
void PSVECScale(void *, void *, f32);
extern f32 HSD_CObjGetFov();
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
extern u8 gobjKindCObj;
void camGXProc(u8 *);
extern s32 txgLoad(s32, s32);
void versusTestInit(void);
void versusTestExit(void);

static inline void vecScale_8008C154(f32 *v, f32 s) {
    v[0] *= s;
    v[1] *= s;
    v[2] *= s;
}

/* Sine table lookups, angle in degrees. */
#define SIN_DEG(deg) (sinTable[(((s32)(182.04445f * (deg)) + 2) >> 2) & 0x3FFF])
#define COS_DEG(deg) (sinTable[((((s32)(182.04445f * (deg)) + 2) >> 2) + 0x1000) & 0x3FFF])

typedef struct DebugCamVec {
    f32 x, y, z;
} DebugCamVec;

/* Same layout as the debug camera in game/ochi_put.c. */
typedef struct DebugCam {
    s32 unk0;
    s16 mode;
    DebugCamVec eye;
    DebugCamVec interest;
    f32 speed;
    f32 fov;
    f32 roll;
} DebugCam;

/* Field of view in radians. */
static inline f32 debugCam_getFovRad(DebugCam *cam) {
    return 0.01745329238474369f * cam->fov;
}

extern f32 __fabsf(f32);

static inline f32 fabsf_8008BD1C(f32 x) {
    return __fabsf(x);
}

static inline f32 sqrt_8008BD1C(f32 d) {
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

void versusTestInit(void) {
    extern void *txgLoad(void *, s32);
    extern u8 lbl_80188450[];
    texIdSet((s32)txgLoad(lbl_80188450, 0x800), 0x6A);
    texIdSet((s32)txgLoad(lbl_80188450 + 0x10, 0x800), 0x6B);
    texIdSet((s32)txgLoad(lbl_80188450 + 0x20, 0x800), 0x69);
    versusTestCamCreate();
    versusTestGridCreate();
    versusTestCreate();
}

void versusTestExit(void) {
    M2C_UNK versusTestCamFree();
    M2C_UNK versusTestGridFree();
    M2C_UNK fn_8008B5EC();
    versusTestCamFree();
    versusTestGridFree();
    fn_8008B5EC();
}

void versusTestCreate(void) {
    s32 *taskCreate(s32, void *, s32);
    void *memset(void *, s32, s32);
    extern char versusTestTask[];
    s32 *temp_r3;

    temp_r3 = taskCreate(0xF, versusTestTask, 8);
    if (temp_r3 != NULL) {
        memset(temp_r3, 0, 8);
        *temp_r3 = 0;
    }
}

s32 versusTestTask(s32 *arg0, u32 arg1) {
    extern s32 versusTestGridFrame;
    extern u8 lbl_80188450[];
    extern void dbgPrintf(const char *, ...);
    extern void taskDelete(void);
    extern void versusTestEditChr1(void);
    extern void versusTestEditChr2(void);
    extern void versusTestEditName1(void);
    extern void versusTestEditName2(void);
    extern void versusTestEditPlate1(void);
    extern void versusTestEditPlate2(void);
    extern void versusTestDrawChr(s32);
    extern void versusTestDrawChrMirror(s32);
    extern void versusTestDrawName(s32);
    extern void versusTestDrawNameMirror(s32);
    extern void versusTestDrawPlate(s32);
    extern void versusTestDrawPlateMirror(s32);
    extern void versusTestDrawStage(void);
    extern void versusTestDrawBack(s32);
    char *s = (char *)lbl_80188450;

    if (arg1 != 0) {
        if (arg1 & 1) {
            *arg0 = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (*arg0) {
    case 0:
        *arg0 = 2;
        break;
    case 2:
        if (padAll[10] & 0x10) {
            versusTestGridFrame = (versusTestGridFrame >= 10) ? 0 : versusTestGridFrame + 1;
        }
        switch (versusTestGridFrame) {
        case 0: dbgPrintf(s + 0x30); break;
        case 2: dbgPrintf(s + 0x40); break;
        case 3: dbgPrintf(s + 0x54); break;
        case 4: dbgPrintf(s + 0x64); break;
        case 5: dbgPrintf(s + 0x74); break;
        case 6: dbgPrintf(s + 0x88); break;
        case 7: dbgPrintf(s + 0x9C); break;
        case 8: dbgPrintf(s + 0xB0); break;
        case 9: dbgPrintf(s + 0xC4); break;
        case 10: dbgPrintf(s + 0xD4); break;
        }
        switch (versusTestGridFrame) {
        case 0: versusTestEditChr1(); break;
        case 2: versusTestEditChr2(); break;
        case 3: versusTestEditName1(); break;
        case 5: versusTestEditName2(); break;
        case 6: versusTestEditPlate1(); break;
        case 8: versusTestEditPlate2(); break;
        case 9: break;
        }
        switch (versusTestGridFrame) {
        case 0:
            versusTestDrawChr(0);
            versusTestDrawBack(0);
            break;
        case 1:
            versusTestDrawChrMirror(0);
            versusTestDrawBack(0);
            break;
        case 2:
            versusTestDrawChr(1);
            versusTestDrawChrMirror(1);
            versusTestDrawBack(0);
            break;
        case 3:
            versusTestDrawChr(0);
            versusTestDrawPlate(0);
            versusTestDrawName(0);
            versusTestDrawBack(0);
            break;
        case 4:
            versusTestDrawChrMirror(0);
            versusTestDrawPlateMirror(0);
            versusTestDrawNameMirror(0);
            versusTestDrawBack(0);
            break;
        case 5:
            versusTestDrawChr(1);
            versusTestDrawChrMirror(1);
            versusTestDrawName(1);
            versusTestDrawNameMirror(1);
            versusTestDrawBack(0);
            break;
        case 6:
            versusTestDrawChr(0);
            versusTestDrawPlate(0);
            versusTestDrawName(0);
            versusTestDrawBack(0);
            break;
        case 7:
            versusTestDrawChrMirror(0);
            versusTestDrawPlateMirror(0);
            versusTestDrawNameMirror(0);
            versusTestDrawBack(0);
            break;
        case 8:
            versusTestDrawChr(1);
            versusTestDrawChrMirror(1);
            versusTestDrawPlate(1);
            versusTestDrawPlateMirror(1);
            versusTestDrawName(1);
            versusTestDrawNameMirror(1);
            versusTestDrawBack(0);
            break;
        case 9:
            versusTestDrawName(1);
            versusTestDrawNameMirror(1);
            versusTestDrawStage();
            versusTestDrawBack(0);
            break;
        }
        break;
    case 0xF0:
        *arg0 = 0xF1;
        break;
    case 0xF1:
        *arg0 = -1;
        taskDelete();
        break;
    }
    return 0;
}

void fn_8008B5EC(void) {

}

void versusTestCamCreate(void) {
    extern u8 gobjKindCObj;
    extern f32 lbl_80200DB0;
    extern char mainHeap[];
    extern void camGXProc(u8 *);
    extern void versusTestCamUpdate();
    extern void versusTestCamFreeData();
    extern s32 versusTestCamLoad(void);
    void *GObj_Create(s32, s32, s32);
    void gobjSetObj(void *, u8, s32);
    void GObj_SetupGXLinkMax(void *, void *, s32);
    void HSD_GObj_SetupProc(void *, void *, s32);
    void *heapAlloc(void *, s32);
    void GObj_InitUserData(void *, s32, void *, void *);
    void HSD_CObjGetInterest(s32, f32 *);
    void HSD_CObjGetEyePosition(s32, f32 *);
    f32 HSD_CObjGetRoll(s32);
    f32 HSD_CObjGetFov(s32);
    u8 *n = GObj_Create(0, 0, 0x80);
    s32 o = versusTestCamLoad();
    f32 *p;
    gobjSetObj(n, gobjKindCObj, o);
    GObj_SetupGXLinkMax(n, camGXProc, 0xA);
    *(s32 *)(n + 0x24) = 0x40100001;
    *(s32 *)(n + 0x20) = 0;
    HSD_GObj_SetupProc(n, versusTestCamUpdate, 0);
    p = heapAlloc(mainHeap, 0x2C);
    memset(p, 0, 0x2C);
    HSD_CObjGetInterest(o, p + 5);
    HSD_CObjGetEyePosition(o, p + 2);
    p[9] = HSD_CObjGetFov(o);
    p[10] = HSD_CObjGetRoll(o);
    p[8] = 0.1f;
    GObj_InitUserData(n, 0, versusTestCamFreeData, p);
}

s32 versusTestCamLoad(void) {
    u8 sp24[12];
    u8 sp14[16];
    f32 v[3];
    f32 *p;
    s32 o;

    o = HSD_CObjAlloc();
    HSD_CObjSetFlags(o, 0);
    HSD_CObjSetProjectionType(o, 1);
    HSD_CObjGetViewportf(o, sp14);
    HSD_CObjGetScissor(o, sp24);
    HSD_CObjSetViewportfx4(o, 0.0f, 640.0f, 0.0f, 480.0f);
    HSD_CObjSetScissorx4(o, 0, 0x280, 0, 0x1E0);
    p = v;
    p[0] = 0.0f;
    p[1] = 10.0f;
    p[2] = 150.0f;
    HSD_CObjSetEyePosition(o, p);
    p[0] = 0.0f;
    p[1] = 10.0f;
    p[2] = 0.0f;
    HSD_CObjSetInterest(o, p);
    HSD_CObjSetRoll(o, 0.0f);
    HSD_CObjSetNear(o, 0.1f);
    HSD_CObjSetFar(o, 32768.0f);
    HSD_CObjSetOrtho(o, 0.0f, 480.0f, 0.0f, 640.0f);
    HSD_CObjSetPerspective(o, 10.0f, 1.27f);
    return o;
}

void versusTestCamUpdate(void *arg0) {
    extern void versusTestCamOrbit(int, void *, f32, f32);
    extern void versusTestCamTrack(int, void *, f32, f32);
    extern void versusTestCamDolly(int, void *, f32, f32);
    extern void versusTestCamApply(int, void *);
    extern u8 lbl_80188450[];
    extern u8 padStates[];
    extern u8 lbl_801FE9A0;
    DebugCam *cam = *(DebugCam **)((char *)arg0 + 0x2C);
    int a = *(int *)((char *)arg0 + 0x28);
    u8 *s = lbl_80188450;
    s16 v;
    int x;
    if (*(u32 *)(padStates + 0x28) & 1) {
        v = cam->mode;
        x = (0 >= v) ? (0) : (v - 1);
        cam->mode = x;
    }
    if (*(u32 *)(padStates + 0x28) & 2) {
        v = cam->mode;
        if (3 <= v) x = 3; else x = v + 1;
        cam->mode = x;
    }
    switch (cam->mode) {
    case 0:
        versusTestCamOrbit(a, cam, *(f32 *)(padStates + 0xC), *(f32 *)(padStates + 0x10));
        break;
    case 1:
        versusTestCamTrack(a, cam, *(f32 *)(padStates + 0xC), *(f32 *)(padStates + 0x10));
        break;
    case 2:
        versusTestCamDolly(a, cam, *(f32 *)(padStates + 0xC), *(f32 *)(padStates + 0x10));
        break;
    case 3:
        if (0.0f != *(f32 *)(padStates + 0xC) || 0.0f != *(f32 *)(padStates + 0x10)) {
            cam->eye.x = 0.0f;
            cam->eye.y = 11.0f;
            cam->eye.z = 30.0f;
            cam->interest.x = 0.0f;
            cam->interest.y = 11.0f;
            cam->interest.z = 0.0f;
            cam->fov = 40.0f;
            cam->roll = 0.0f;
        }
        break;
    }
    versusTestCamApply(a, cam);
    dbgMoveTo(0x30, 0x20);
    switch (cam->mode) {
    case 0: dbgPrintf((char *)s + 0x160); return;
    case 1: dbgPrintf((char *)s + 0x170); return;
    case 2: dbgPrintf((char *)s + 0x180); return;
    case 3: dbgPrintf((char *)&lbl_801FE9A0); return;
    }
}

void versusTestCamOrbit(s32 arg0, DebugCam *cam, f32 dx, f32 dy) {
    void versusTestCamGetDir(DebugCam *, DebugCamVec *);
    f32 versusTestCamGetDist(DebugCam *);
    f32 acosf(f32);
    void PSMTXRotAxisRad(void *, void *, f32);
    void PSMTXMultVec(void *, void *, void *);
    void PSVECSubtract(void *, void *, void *);
    void PSVECNormalize(void *, void *);
    f32 PSVECDotProduct(void *, void *);
    void PSVECCrossProduct(void *, void *, void *);
    extern DebugCamVec versusTestCamUp;
    DebugCamVec dir;
    DebugCamVec axis;
    DebugCamVec up = versusTestCamUp;
    f32 mtx[3][4];
    f32 angle;
    f32 delta;

    if (0.0f != dx || 0.0f != dy) {
        versusTestCamGetDir(cam, &dir);
        angle = 57.29578f * acosf(PSVECDotProduct(&dir, &up));
        delta = 4.0f * dy;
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
        delta = versusTestCamGetDist(cam);
        PSMTXRotAxisRad(mtx, &up, 0.01745329238474369f * (4.0f * dx));
        PSMTXMultVec(mtx, &dir, &dir);
        PSVECScale(&dir, &dir, delta);
        PSVECSubtract(&cam->interest, &dir, &cam->eye);
    }
}

extern f32 lbl_80200DB4;
extern f64 lbl_80200E10;
extern f64 lbl_80200E18;
void versusTestCamTrack(s32 arg0, DebugCam *cam, f32 dx, f32 dy) {
    void versusTestCamGetRight(DebugCam *, DebugCamVec *);
    void versusTestCamGetUp(DebugCam *, DebugCamVec *);
    f32 versusTestCamGetDist(DebugCam *);
    f32 tanf(f32);
    void PSVECAdd(void *, void *, void *);
    DebugCamVec right;
    DebugCamVec up;
    f32 dist;
    f32 scale;

    if (0.0f != dx || 0.0f != dy) {
        versusTestCamGetRight(cam, &right);
        versusTestCamGetUp(cam, &up);
        dist = versusTestCamGetDist(cam);
        scale = 0.03f * (2.0f * (dist * tanf(debugCam_getFovRad(cam) / 2.0f)));
        PSVECScale(&right, &right, scale * -dx);
        PSVECScale(&up, &up, scale * dy);
        PSVECAdd(&cam->interest, &right, &cam->interest);
        PSVECAdd(&cam->interest, &up, &cam->interest);
        PSVECAdd(&cam->eye, &right, &cam->eye);
        PSVECAdd(&cam->eye, &up, &cam->eye);
    }
}

void versusTestCamDolly(s32 arg0, s32 arg1, f32 farg0, f32 farg1) {
    extern f32 lbl_80200DB0;
    extern f32 lbl_80200DB4;
    extern f32 lbl_80200DE8;
    char sp18[12];
    void versusTestCamGetDir(s32, void *);
    f32 versusTestCamGetDist(s32);
    void PSVECSubtract(s32, void *, s32);
    void PSVECScale(void *, void *, f32, f32);
    if (0.0f != farg1) {
        f32 len;
        versusTestCamGetDir(arg1, sp18);
        len = versusTestCamGetDist(arg1);
        PSVECScale(sp18, sp18, len * (1.0f - (0.1f * farg1)), 0.1f);
        PSVECSubtract(arg1 + 0x14, sp18, arg1 + 8);
    }
}

void versusTestCamGetUp(DebugCam *cam, void *arg1) {
    void versusTestCamGetDir(DebugCam *, void *);
    void PSMTXRotAxisRad(void *, void *, f32);
    void PSMTXMultVecSR(void *, void *, void *);
    void PSVECNormalize(void *, void *);
    f32 a[3];
    f32 b[3];
    f32 q[3];
    f32 m[12];

    versusTestCamGetDir(cam, a);
    if (1.0 - fabsf_8008BD1C(a[1]) < 0.0001) {
        b[0] = sqrt_8008BD1C(a[1] * a[1] + a[2] * a[2]);
        b[1] = a[1] * (-a[0] / b[0]);
        b[2] = a[2] * (-a[0] / b[0]);
    } else {
        b[1] = sqrt_8008BD1C(a[0] * a[0] + a[2] * a[2]);
        b[0] = a[0] * (-a[1] / b[1]);
        b[2] = a[2] * (-a[1] / b[1]);
    }
    PSMTXRotAxisRad(m, a, -cam->roll);
    PSMTXMultVecSR(m, b, q);
    PSVECNormalize(q, arg1);
}

void versusTestCamGetRight(DebugCam *cam, void *arg1) {
    void versusTestCamGetDir(DebugCam *, void *);
    void PSVECNormalize(void *, void *);
    void PSVECCrossProduct(void *, void *, void *);
    f32 up[3];
    f32 dir[3];

    versusTestCamGetDir(cam, dir);
    versusTestCamGetUp(cam, up);
    PSVECCrossProduct(up, dir, arg1);
    PSVECNormalize(arg1, arg1);
}

void versusTestCamGetDir(s32 arg0, s32 arg1) {
    M2C_UNK PSVECSubtract(s32, s32, s32, s32);
    M2C_UNK PSVECNormalize(s32, s32);
    PSVECSubtract(arg0 + 0x14, arg0 + 8, arg1, arg0);
    PSVECNormalize(arg1, arg1);
}

void versusTestCamGetDist(s32 arg0) {
    void PSVECSubtract(s32, s32, void *);
    void PSVECMag(void *);
    char spC[8];
    PSVECSubtract(arg0 + 0x14, arg0 + 8, spC);
    PSVECMag(spC);
}

void HSD_CObjGetEyePosition(s32, f32 *);
void HSD_CObjGetInterest(s32, f32 *);
f32 HSD_CObjGetRoll(s32);
f32 HSD_CObjGetFov(s32);
void HSD_CObjSetFov(s32, f32);
void versusTestCamApply(s32 o, f32 *p) {
    f32 v;
    f32 *dp;
    f32 b[3];
    f32 a[3];
    f32 d[3];

    dp = d;
    HSD_CObjGetEyePosition(o, a);
    dp[0] = p[2] - a[0];
    dp[1] = p[3] - a[1];
    dp[2] = p[4] - a[2];
    vecScale_8008C154(dp, p[8]);
    a[0] += dp[0];
    a[1] += dp[1];
    a[2] += dp[2];
    HSD_CObjSetEyePosition(o, a);
    HSD_CObjGetInterest(o, b);
    dp[0] = p[5] - b[0];
    dp[1] = p[6] - b[1];
    dp[2] = p[7] - b[2];
    vecScale_8008C154(dp, p[8]);
    b[0] += dp[0];
    b[1] += dp[1];
    b[2] += dp[2];
    HSD_CObjSetInterest(o, b);
    v = HSD_CObjGetRoll(o);
    HSD_CObjSetRoll(o, p[8] * (p[10] - v) + v);
    v = HSD_CObjGetFov(o);
    HSD_CObjSetFov(o, p[8] * (p[9] - v) + v);
}

void *versusTestCamFree(void) {
    extern void **gobjPLinkHeads;
    while (*gobjPLinkHeads != 0) {
        HSD_GObjFree();
    }
    return *gobjPLinkHeads;
}

void versusTestCamFreeData(s32 arg0) {
    extern char mainHeap[];
    void heapFree(void *, s32);
    heapFree(mainHeap, arg0);
}

void versusTestGridCreate(void) {
    s32 GObj_Create(s32, s32, s32);
    void GObj_SetupGXLink(s32, void *, s32, s32);
    void HSD_GObj_SetupProc(s32, void *, s32);
    extern char fn_8008C3C8[];
    extern char versusTestGridDraw[];
    s32 temp = GObj_Create(0xA000, 0x28, 0x80);
    GObj_SetupGXLink(temp, versusTestGridDraw, 0x1E, 0x80);
    HSD_GObj_SetupProc(temp, fn_8008C3C8, 0);
}

void fn_8008C3C8(void) {

}

void versusTestGridDraw(void) {
    extern s32 versusTestGridFrame;
    extern f32 lbl_80200DB4;
    extern f32 lbl_80200DC0;
    extern f32 lbl_80200E20;
    extern f32 lbl_80200E24;
    extern f32 lbl_80200E28;
    extern void HSD_StateSetZMode(s32, s32, s32);
    u8 sp14[0x30];
    s32 pad[3];
    s32 i;
    f32 lim, nlim, x;
    if (versusTestGridFrame > 10) {
        HSD_StateInitDirect(0, 2);
        HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (void *)sp14);
        GXLoadPosMtxImm(sp14, 0);
        HSD_StateSetLineWidth(0xC, 5);
        GXBegin(0xA8, 0, 6);
        PV_80091CEC(lbl_80200E20, lbl_80200DB4, lbl_80200DB4, 0xFF, 0, 0, 0xFF)
        PV_80091CEC(lbl_80200E24, lbl_80200DB4, lbl_80200DB4, 0xFF, 0, 0, 0xFF)
        PV_80091CEC(lbl_80200DB4, lbl_80200E20, lbl_80200DB4, 0, 0xFF, 0, 0xFF)
        PV_80091CEC(lbl_80200DB4, lbl_80200E24, lbl_80200DB4, 0, 0xFF, 0, 0xFF)
        PV_80091CEC(lbl_80200DB4, lbl_80200DB4, lbl_80200E20, 0, 0, 0xFF, 0xFF)
        PV_80091CEC(lbl_80200DB4, lbl_80200DB4, lbl_80200E24, 0, 0, 0xFF, 0xFF)
        HSD_StateInitDirect(0, 2);
        HSD_StateSetZMode(1, 3, 1);
        HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (void *)sp14);
        GXLoadPosMtxImm(sp14, 0);
        HSD_StateSetLineWidth(6, 5);
        GXBegin(0xA8, 0, 0x54);
        lim = lbl_80200E28;
        nlim = -lim;
        for (i = -10; i < 11; i++) {
            x = lbl_80200DC0 * (f32)i;
            PV_80091CEC(x, lbl_80200DB4, nlim, 0x7F, 0x7F, 0x7F, 0xFF)
            PV_80091CEC(x, lbl_80200DB4, lim, 0x7F, 0x7F, 0x7F, 0xFF)
            PV_80091CEC(nlim, lbl_80200DB4, x, 0x7F, 0x7F, 0x7F, 0xFF)
            PV_80091CEC(lim, lbl_80200DB4, x, 0x7F, 0x7F, 0x7F, 0xFF)
        }
    }
}

void *versusTestGridFree(void) {
    extern struct { u8 pad[0xA0]; void *unkA0; } *gobjPLinkHeads;
    while (gobjPLinkHeads->unkA0 != 0) {
        HSD_GObjFree();
    }
    return gobjPLinkHeads->unkA0;
}

void versusTestEditChr1(void) {
    char *s = (char *)lbl_80188450;
    if (padAll[9] & 0x40) {
        if (padAll[10] & 0x80000) {
            versusTestChr1RotX += 1.0f;
        } else if (padAll[10] & 0x40000) {
            versusTestChr1RotX -= 1.0f;
        }
        if (padAll[10] & 0x10000) {
            versusTestChr1RotY += 1.0f;
        } else if (padAll[10] & 0x20000) {
            versusTestChr1RotY -= 1.0f;
        }
        if (padAll[10] & 0x100) {
            versusTestChr1RotZ += 1.0f;
        } else if (padAll[10] & 0x200) {
            versusTestChr1RotZ -= 1.0f;
        }
        if (padAll[10] & 0x800) {
            versusTestChr1Angle += 1.0f;
        } else if (padAll[10] & 0x400) {
            versusTestChr1Angle -= 1.0f;
        }
    } else if (padAll[9] & 0x20) {
        if (padAll[10] & 0x80000) {
            versusTestChr1W += 1.0f;
        } else if (padAll[10] & 0x40000) {
            versusTestChr1W -= 1.0f;
        }
        if (padAll[10] & 0x10000) {
            versusTestChr1H += 1.0f;
        } else if (padAll[10] & 0x20000) {
            versusTestChr1H -= 1.0f;
        }
    } else {
        if (padAll[10] & 0x80000) {
            versusTestChr1X += 1.0f;
        } else if (padAll[10] & 0x40000) {
            versusTestChr1X -= 1.0f;
        }
        if (padAll[10] & 0x10000) {
            versusTestChr1Y += 1.0f;
        } else if (padAll[10] & 0x20000) {
            versusTestChr1Y -= 1.0f;
        }
        if (padAll[10] & 0x100) {
            versusTestChr1Z += 1.0f;
        } else if (padAll[10] & 0x200) {
            versusTestChr1Z -= 1.0f;
        }
    }
    if (padAll[10] & 0x1000) {
        versusTestChr1X = -4.0f;
        versusTestChr1Y = 10.0f;
        versusTestChr1Z = -1.0f;
        versusTestChr1W = 3.0f;
        versusTestChr1H = 4.0f;
        versusTestChr1RotX = 6.0f;
        versusTestChr1RotY = 5.0f;
        versusTestChr1RotZ = 10.0f;
        versusTestChr1Angle = 1.0f;
    }
    dbgPrintf(s + 0x190, versusTestChr1X, versusTestChr1Y, versusTestChr1Z);
    dbgPrintf(s + 0x1AC, versusTestChr1W, versusTestChr1H);
    dbgPrintf(s + 0x1C0, versusTestChr1RotX, versusTestChr1RotY, versusTestChr1RotZ);
    dbgPrintf(s + 0x1DC, versusTestChr1Angle);
}

void versusTestEditChr2(void) {
    char *s = (char *)lbl_80188450;
    if (padAll[9] & 0x40) {
        if (padAll[10] & 0x80000) {
            versusTestChr2RotX += 1.0f;
        } else if (padAll[10] & 0x40000) {
            versusTestChr2RotX -= 1.0f;
        }
        if (padAll[10] & 0x10000) {
            versusTestChr2RotY += 1.0f;
        } else if (padAll[10] & 0x20000) {
            versusTestChr2RotY -= 1.0f;
        }
        if (padAll[10] & 0x100) {
            versusTestChr2RotZ += 1.0f;
        } else if (padAll[10] & 0x200) {
            versusTestChr2RotZ -= 1.0f;
        }
        if (padAll[10] & 0x800) {
            versusTestChr2Angle += 1.0f;
        } else if (padAll[10] & 0x400) {
            versusTestChr2Angle -= 1.0f;
        }
    } else if (padAll[9] & 0x20) {
        if (padAll[10] & 0x80000) {
            versusTestChr2W += 1.0f;
        } else if (padAll[10] & 0x40000) {
            versusTestChr2W -= 1.0f;
        }
        if (padAll[10] & 0x10000) {
            versusTestChr2H += 1.0f;
        } else if (padAll[10] & 0x20000) {
            versusTestChr2H -= 1.0f;
        }
    } else {
        if (padAll[10] & 0x80000) {
            versusTestChr2X += 1.0f;
        } else if (padAll[10] & 0x40000) {
            versusTestChr2X -= 1.0f;
        }
        if (padAll[10] & 0x10000) {
            versusTestChr2Y += 1.0f;
        } else if (padAll[10] & 0x20000) {
            versusTestChr2Y -= 1.0f;
        }
        if (padAll[10] & 0x100) {
            versusTestChr2Z += 1.0f;
        } else if (padAll[10] & 0x200) {
            versusTestChr2Z -= 1.0f;
        }
    }
    if (padAll[10] & 0x1000) {
        versusTestChr2X = -9.0f;
        versusTestChr2Y = 6.0f;
        versusTestChr2Z = -11.0f;
        versusTestChr2W = 3.0f;
        versusTestChr2H = 4.0f;
        versusTestChr2RotX = 6.0f;
        versusTestChr2RotY = 5.0f;
        versusTestChr2RotZ = 10.0f;
        versusTestChr2Angle = 1.0f;
    }
    dbgPrintf(s + 0x190, versusTestChr2X, versusTestChr2Y, versusTestChr2Z);
    dbgPrintf(s + 0x1AC, versusTestChr2W, versusTestChr2H);
    dbgPrintf(s + 0x1C0, versusTestChr2RotX, versusTestChr2RotY, versusTestChr2RotZ);
    dbgPrintf(s + 0x1DC, versusTestChr2Angle);
}

void versusTestEditName1(void) {
    extern u32 padAll[];
    extern char lbl_801885FC[], lbl_8018863C[];
    extern f32 versusTestName1X, versusTestName1Y, versusTestName1Z, versusTestName1W, versusTestName1H;
    if (!(padAll[9] & 0x40)) {
        if (padAll[9] & 0x20) {
            if (padAll[10] & 0x80000) {
                versusTestName1W += 0.1f;
            } else if (padAll[10] & 0x40000) {
                versusTestName1W -= 0.1f;
            }
            if (padAll[10] & 0x10000) {
                versusTestName1H += 0.1f;
            } else if (padAll[10] & 0x20000) {
                versusTestName1H -= 0.1f;
            }
        } else {
            if (padAll[10] & 0x80000) {
                versusTestName1X += 0.1f;
            } else if (padAll[10] & 0x40000) {
                versusTestName1X -= 0.1f;
            }
            if (padAll[10] & 0x10000) {
                versusTestName1Y += 0.1f;
            } else if (padAll[10] & 0x20000) {
                versusTestName1Y -= 0.1f;
            }
            if (padAll[10] & 0x100) {
                versusTestName1Z += 0.1f;
            } else if (padAll[10] & 0x200) {
                versusTestName1Z -= 0.1f;
            }
        }
    }
    if (padAll[10] & 0x1000) {
        versusTestName1X = -5.0f;
        versusTestName1Y = 6.0f;
        versusTestName1Z = 9.0f;
        versusTestName1W = 6.0f;
        versusTestName1H = 2.0f;
    }
    dbgPrintf(lbl_8018863C, versusTestName1X, versusTestName1Y, versusTestName1Z);
    dbgPrintf(lbl_801885FC, versusTestName1W, versusTestName1H);
}

void versusTestEditName2(void) {
    extern u32 padAll[];
    extern char lbl_801885FC[], lbl_8018863C[];
    extern f32 versusTestName2X, versusTestName2Y, versusTestName2Z, versusTestName2W, versusTestName2H;
    if (!(padAll[9] & 0x40)) {
        if (padAll[9] & 0x20) {
            if (padAll[10] & 0x80000) {
                versusTestName2W += 0.1f;
            } else if (padAll[10] & 0x40000) {
                versusTestName2W -= 0.1f;
            }
            if (padAll[10] & 0x10000) {
                versusTestName2H += 0.1f;
            } else if (padAll[10] & 0x20000) {
                versusTestName2H -= 0.1f;
            }
        } else {
            if (padAll[10] & 0x80000) {
                versusTestName2X += 0.1f;
            } else if (padAll[10] & 0x40000) {
                versusTestName2X -= 0.1f;
            }
            if (padAll[10] & 0x10000) {
                versusTestName2Y += 0.1f;
            } else if (padAll[10] & 0x20000) {
                versusTestName2Y -= 0.1f;
            }
            if (padAll[10] & 0x100) {
                versusTestName2Z += 0.1f;
            } else if (padAll[10] & 0x200) {
                versusTestName2Z -= 0.1f;
            }
        }
    }
    if (padAll[10] & 0x1000) {
        versusTestName2X = -3.0f;
        versusTestName2Y = 6.0f;
        versusTestName2Z = 9.0f;
        versusTestName2W = 6.0f;
        versusTestName2H = 2.0f;
    }
    dbgPrintf(lbl_8018863C, versusTestName2X, versusTestName2Y, versusTestName2Z);
    dbgPrintf(lbl_801885FC, versusTestName2W, versusTestName2H);
}

void versusTestEditPlate1(void) {
    extern u32 padAll[];
    extern char lbl_801885FC[], lbl_8018863C[];
    extern f32 versusTestPlate1X, versusTestPlate1Y, versusTestPlate1Z, versusTestPlate1W, versusTestPlate1H;
    if (!(padAll[9] & 0x40)) {
        if (padAll[9] & 0x20) {
            if (padAll[10] & 0x80000) {
                versusTestPlate1W += 0.1f;
            } else if (padAll[10] & 0x40000) {
                versusTestPlate1W -= 0.1f;
            }
            if (padAll[10] & 0x10000) {
                versusTestPlate1H += 0.1f;
            } else if (padAll[10] & 0x20000) {
                versusTestPlate1H -= 0.1f;
            }
        } else {
            if (padAll[10] & 0x80000) {
                versusTestPlate1X += 0.1f;
            } else if (padAll[10] & 0x40000) {
                versusTestPlate1X -= 0.1f;
            }
            if (padAll[10] & 0x10000) {
                versusTestPlate1Y += 0.1f;
            } else if (padAll[10] & 0x20000) {
                versusTestPlate1Y -= 0.1f;
            }
            if (padAll[10] & 0x100) {
                versusTestPlate1Z += 0.1f;
            } else if (padAll[10] & 0x200) {
                versusTestPlate1Z -= 0.1f;
            }
        }
    }
    if (padAll[10] & 0x1000) {
        versusTestPlate1X = -5.0f;
        versusTestPlate1Y = 6.0f;
        versusTestPlate1Z = 9.0f;
        versusTestPlate1W = 6.0f;
        versusTestPlate1H = 2.0f;
    }
    dbgPrintf(lbl_8018863C, versusTestPlate1X, versusTestPlate1Y, versusTestPlate1Z);
    dbgPrintf(lbl_801885FC, versusTestPlate1W, versusTestPlate1H);
}

void versusTestEditPlate2(void) {
    if (!(padAll[9] & 0x40)) {
        if (padAll[9] & 0x20) {
            if (padAll[10] & 0x80000) {
                versusTestPlate2W += 0.1f;
            } else if (padAll[10] & 0x40000) {
                versusTestPlate2W -= 0.1f;
            }
            if (padAll[10] & 0x10000) {
                versusTestPlate2H += 0.1f;
            } else if (padAll[10] & 0x20000) {
                versusTestPlate2H -= 0.1f;
            }
        } else {
            if (padAll[10] & 0x80000) {
                versusTestPlate2X += 0.1f;
            } else if (padAll[10] & 0x40000) {
                versusTestPlate2X -= 0.1f;
            }
            if (padAll[10] & 0x10000) {
                versusTestPlate2Y += 0.1f;
            } else if (padAll[10] & 0x20000) {
                versusTestPlate2Y -= 0.1f;
            }
            if (padAll[10] & 0x100) {
                versusTestPlate2Z += 0.1f;
            } else if (padAll[10] & 0x200) {
                versusTestPlate2Z -= 0.1f;
            }
        }
    }
    if (padAll[10] & 0x1000) {
        versusTestPlate2X = -3.0f;
        versusTestPlate2Y = 6.0f;
        versusTestPlate2Z = 9.0f;
        versusTestPlate2W = 6.0f;
        versusTestPlate2H = 2.0f;
    }
    dbgPrintf(lbl_8018863C, versusTestPlate2X, versusTestPlate2Y, versusTestPlate2Z);
    dbgPrintf(lbl_801885FC, versusTestPlate2W, versusTestPlate2H);
}

extern f32 versusTestChr1X, versusTestChr1Y, versusTestChr1Z, versusTestChr1W, versusTestChr1H, versusTestChr1RotX, versusTestChr1RotY, versusTestChr1RotZ, versusTestChr1Angle;
extern f32 versusTestChr2X, versusTestChr2Y, versusTestChr2Z, versusTestChr2W, versusTestChr2H, versusTestChr2RotX, versusTestChr2RotY, versusTestChr2RotZ, versusTestChr2Angle;
extern f32 lbl_80200DB4, lbl_80200DC0, lbl_80200E58, lbl_80200E5C, lbl_80200E60;
void versusTestDrawChr(s32 arg0) {
    f32 pos[18][3];
    f32 dy[18];
    f32 a[2];
    f32 e0, e1;
    f32 sx, sy, sz, sw;
    f32 x, y, z;
    s32 i;

    if (arg0 != 0) {
        x = versusTestChr2X; y = versusTestChr2Y; z = versusTestChr2Z;
        e0 = versusTestChr2W; e1 = versusTestChr2H;
        sx = versusTestChr2RotX; sy = versusTestChr2RotY; sz = versusTestChr2RotZ; sw = versusTestChr2Angle;
    } else {
        x = versusTestChr1X; y = versusTestChr1Y; z = versusTestChr1Z;
        e0 = versusTestChr1W; e1 = versusTestChr1H;
        sx = versusTestChr1RotX; sy = versusTestChr1RotY; sz = versusTestChr1RotZ; sw = versusTestChr1Angle;
    }
    for (i = 0; i < 18; i++) {
        s32 angle;
        pos[i][0] = sx * SIN_DEG(20.0f * i - 10.0f);
        pos[i][1] = sy * SIN_DEG(180.0f + 20.0f * i);
        angle = 182.04445f * (20.0f * i);
        pos[i][2] = sz * sinTable[(((angle + 2) >> 2) + 0x1000) & 0x3FFF];
        dy[i] = sw * sinTable[(((angle + 2) >> 2) + 0x1000) & 0x3FFF];
    }
    a[0] = e0;
    a[1] = e1;
    for (i = 0; i < 18; i++) {
        f32 b[3];
        s32 color;
        b[0] = x + pos[i][0];
        b[1] = (y + pos[i][1]) - dy[i];
        b[2] = z + pos[i][2];
        color = (i == 0) ? -1 : 0x808080FF;
        primAddSprite(0x61, b, a, color, 0x6A, 0, 0, 0x214, 0.0f);
    }
}

void versusTestDrawChrMirror(s32 arg0) {
    f32 pos[18][3];
    f32 dy[18];
    f32 a[2];
    f32 e0, e1;
    f32 sx, sy, sz, sw;
    f32 x, y, z;
    s32 i;

    if (arg0 != 0) {
        x = versusTestChr2X; y = versusTestChr2Y; z = versusTestChr2Z;
        e0 = -versusTestChr2W; e1 = versusTestChr2H;
        sx = versusTestChr2RotX; sy = versusTestChr2RotY; sz = versusTestChr2RotZ; sw = versusTestChr2Angle;
    } else {
        x = versusTestChr1X; y = versusTestChr1Y; z = versusTestChr1Z;
        e0 = -versusTestChr1W; e1 = versusTestChr1H;
        sx = versusTestChr1RotX; sy = versusTestChr1RotY; sz = versusTestChr1RotZ; sw = versusTestChr1Angle;
    }
    for (i = 0; i < 18; i++) {
        s32 angle;
        pos[i][0] = sx * SIN_DEG(20.0f * i - 10.0f);
        pos[i][1] = sy * SIN_DEG(180.0f + 20.0f * i);
        angle = 182.04445f * (20.0f * i);
        pos[i][2] = sz * sinTable[(((angle + 2) >> 2) + 0x1000) & 0x3FFF];
        dy[i] = sw * sinTable[(((angle + 2) >> 2) + 0x1000) & 0x3FFF];
    }
    a[0] = e0;
    a[1] = e1;
    for (i = 0; i < 18; i++) {
        f32 b[3];
        s32 color;
        b[0] = -(x + pos[i][0]);
        b[1] = (y + pos[i][1]) - dy[i];
        b[2] = z + pos[i][2];
        color = (i == 0) ? -1 : 0x808080FF;
        primAddSprite(0x61, b, a, color, 0x6A, 0, 0, 0x214, 0.0f);
    }
}

void versusTestDrawName(s32 arg0) {
    extern void primAddSprite(s32, f32 *, f32 *, s32, s32, s32, s32, s32, f32);
    extern f32 versusTestName1X, versusTestName1Y, versusTestName1Z, versusTestName1W, versusTestName1H;
    extern f32 versusTestName2X, versusTestName2Y, versusTestName2Z, versusTestName2W, versusTestName2H;
    extern f32 lbl_80200DB4;
    f32 b[2];
    f32 a[3];
    if (arg0 != 0) {
        a[0] = versusTestName2X;
        a[1] = versusTestName2Y;
        a[2] = versusTestName2Z;
        b[0] = versusTestName2W;
        b[1] = versusTestName2H;
    } else {
        a[0] = versusTestName1X;
        a[1] = versusTestName1Y;
        a[2] = versusTestName1Z;
        b[0] = versusTestName1W;
        b[1] = versusTestName1H;
    }
    primAddSprite(0x61, a, b, -1, 0x6A, 0x10000, 0, 0x214, lbl_80200DB4);
}

void versusTestDrawNameMirror(s32 arg0) {
    extern void primAddSprite(s32, f32 *, f32 *, s32, s32, s32, s32, s32, f32);
    extern f32 versusTestName1X, versusTestName1Y, versusTestName1Z, versusTestName1W, versusTestName1H;
    extern f32 versusTestName2X, versusTestName2Y, versusTestName2Z, versusTestName2W, versusTestName2H;
    extern f32 lbl_80200DB4;
    f32 b[2];
    f32 a[3];
    if (arg0 != 0) {
        a[0] = -versusTestName2X;
        a[1] = versusTestName2Y;
        a[2] = versusTestName2Z;
        b[0] = versusTestName2W;
        b[1] = versusTestName2H;
    } else {
        a[0] = -versusTestName1X;
        a[1] = versusTestName1Y;
        a[2] = versusTestName1Z;
        b[0] = versusTestName1W;
        b[1] = versusTestName1H;
    }
    primAddSprite(0x61, a, b, -1, 0x6A, 0x11010, 0, 0x214, lbl_80200DB4);
}

void versusTestDrawPlate(s32 arg0) {
    extern void primAddSprite(s32, f32 *, f32 *, s32, s32, s32, s32, s32, f32);
    extern f32 versusTestPlate1X, versusTestPlate1Y, versusTestPlate1Z, versusTestPlate1W, versusTestPlate1H;
    extern f32 versusTestPlate2X, versusTestPlate2Y, versusTestPlate2Z, versusTestPlate2W, versusTestPlate2H;
    extern f32 lbl_80200DB4;
    f32 b[2];
    f32 a[3];
    if (arg0 != 0) {
        a[0] = versusTestPlate2X;
        a[1] = versusTestPlate2Y;
        a[2] = versusTestPlate2Z;
        b[0] = versusTestPlate2W;
        b[1] = versusTestPlate2H;
    } else {
        a[0] = versusTestPlate1X;
        a[1] = versusTestPlate1Y;
        a[2] = versusTestPlate1Z;
        b[0] = versusTestPlate1W;
        b[1] = versusTestPlate1H;
    }
    primAddSprite(0x61, a, b, -1, 0x6A, 0x30000, 0, 0x214, lbl_80200DB4);
}

void versusTestDrawPlateMirror(s32 arg0) {
    extern void primAddSprite(s32, f32 *, f32 *, s32, s32, s32, s32, s32, f32);
    extern f32 versusTestPlate1X, versusTestPlate1Y, versusTestPlate1Z, versusTestPlate1W, versusTestPlate1H;
    extern f32 versusTestPlate2X, versusTestPlate2Y, versusTestPlate2Z, versusTestPlate2W, versusTestPlate2H;
    extern f32 lbl_80200DB4;
    f32 b[2];
    f32 a[3];
    if (arg0 != 0) {
        a[0] = -versusTestPlate2X;
        a[1] = versusTestPlate2Y;
        a[2] = versusTestPlate2Z;
        b[0] = -versusTestPlate2W;
        b[1] = versusTestPlate2H;
    } else {
        a[0] = -versusTestPlate1X;
        a[1] = versusTestPlate1Y;
        a[2] = versusTestPlate1Z;
        b[0] = -versusTestPlate1W;
        b[1] = versusTestPlate1H;
    }
    primAddSprite(0x61, a, b, -1, 0x6A, 0x30000, 0, 0x214, lbl_80200DB4);
}

void versusTestDrawStage(void) {
    extern f32 lbl_80200DB4;
    extern f32 lbl_80200DE8;
    void spriteBeginCentered(s16 arg0, s32 arg1);
    void spriteCurFlagsOr(s32 a);
    void spriteCurSetColor(s32 arg0);
    void spriteCurSetScale(f32 farg0);
    void spriteCurSetRotZ(f32 farg0);
    spriteBeginCentered(0x6B, 7);
    spriteCurSetTex(1, 0, 0);
    spriteCurSetPos(0x140, 0xA0);
    spriteCurSetSize(0x280, 0xF0);
    spriteCurSetColor(-1);
    spriteCurSetScale(lbl_80200DE8);
    spriteCurSetRotZ(lbl_80200DB4);
    spriteCurFlagsOr(0x4000);
    spriteCurClear();
    spriteBeginCentered(0x6B, 6);
    spriteCurSetTex(4, 0, 0);
    spriteCurSetPos(0x140, 0xA0);
    spriteCurSetSize(0x140, 0xC0);
    spriteCurSetColor(-1);
    spriteCurSetScale(lbl_80200DE8);
    spriteCurSetRotZ(lbl_80200DB4);
    spriteCurFlagsOr(0x4000);
    spriteCurClear();
}

typedef struct Work80188450 {
    u8 pad0[0x204];
    f32 unk204[4];
    f32 unk214[4];
} Work80188450;


void versusTestDrawBack(s32 arg0) {
    extern f32 lbl_80200DB4, lbl_80200DE8, lbl_80200E68;
    void spriteBegin(s32, s32);
    void spriteBeginCentered(s16 arg0, s32 arg1);
    void spriteCurSetTex(s8 a, s8 b, s8 c);
    void spriteCurFlagsOr(s32 a);
    void spriteCurSetPos(s16 arg0, s16 arg1);
    void spriteCurSetSize(s16 arg0, s16 arg1);
    void spriteCurClear(void);
    void spriteCurSetScale(f32 farg0);
    void spriteCurSetRotZ(f32 farg0);
    void spriteCurSetColor(s32);
    Work80188450 *work = (Work80188450 *)lbl_80188450;
    s32 j;
    s32 i;
    s32 a[4][2] = {{3, 0}, {3, 1}, {2, 0}, {1, 0}};
    s32 b[4][2] = {{0x200, 0x200}, {0x200, 0x200}, {0x1A0, 0x1A0}, {0x160, 0x180}};
    work->unk204[0] += 0.1f;
    work->unk204[1] -= 0.1f;
    work->unk204[2] += 0.1f;
    work->unk214[0] += 0.2f;
    work->unk214[1] -= 0.2f;
    work->unk214[2] += 0.2f;
    for (i = 0; i < 4; i++) {
        spriteBeginCentered(0x69, 3);
        spriteCurSetTex((u8)a[i][0], (u8)a[i][1], 0);
        spriteCurSetPos(0xA0, 0x78);
        spriteCurSetSize(b[i][0], b[i][0]);
        spriteCurSetColor(0xFF000080);
        spriteCurSetScale(lbl_80200DE8);
        spriteCurSetRotZ(*(f32 *)((s32)work->unk204 + i * 4));
        spriteCurFlagsOr(0x4000);
        spriteCurClear();
    }
    for (j = 0; j < 4; j++) {
        spriteBeginCentered(0x69, 4);
        spriteCurSetTex((u8)a[j][0], (u8)a[j][1], 0);
        spriteCurSetPos(0x280, 0x1E0);
        spriteCurSetSize(b[j][0], b[j][0]);
        spriteCurSetColor(0x808080);
        spriteCurSetScale(1.75f);
        spriteCurSetRotZ(*(f32 *)((s32)work->unk214 + j * 4));
        spriteCurFlagsOr(0x4000);
        spriteCurClear();
    }
    if (arg0 == 0) return;
    if (arg0 == 1) {
        spriteBegin(0x6A, 5);
        spriteCurSetTex(2, 0, 0);
        spriteCurSetPos(0x140, 0);
        spriteCurSetSize(0x140, 0x1E0);
        spriteCurSetColor(-1);
        spriteCurSetScale(lbl_80200DE8);
        spriteCurSetRotZ(lbl_80200DB4);
        spriteCurFlagsOr(0x4000);
        spriteCurClear();
    } else if (arg0 == 2) {
        spriteBegin(0x6A, 5);
        spriteCurSetTex(2, 0, 0);
        spriteCurSetPos(0x140, 0);
        spriteCurSetSize(-0x140, 0x1E0);
        spriteCurSetColor(-1);
        spriteCurSetScale(lbl_80200DE8);
        spriteCurSetRotZ(lbl_80200DB4);
        spriteCurFlagsOr(0x4000);
        spriteCurClear();
    } else if (arg0 == 3) {
        spriteBegin(0x6A, 5);
        spriteCurSetTex(2, 0, 0);
        spriteCurSetPos(0x140, 0);
        spriteCurSetSize(0x140, 0x1E0);
        spriteCurSetColor(-1);
        spriteCurSetScale(lbl_80200DE8);
        spriteCurSetRotZ(lbl_80200DB4);
        spriteCurFlagsOr(0x4000);
        spriteCurClear();
        spriteBegin(0x6A, 5);
        spriteCurSetTex(2, 0, 0);
        spriteCurSetPos(0x140, 0);
        spriteCurSetSize(-0x140, 0x1E0);
        spriteCurSetColor(-1);
        spriteCurSetScale(lbl_80200DE8);
        spriteCurSetRotZ(lbl_80200DB4);
        spriteCurFlagsOr(0x4000);
        spriteCurClear();
    }
}
