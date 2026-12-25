/* 0x8008B190-0x8008DFB4. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern f32 lbl_80200DB4;
extern f64 lbl_80200E10;
extern f64 lbl_80200E18;
extern f32 lbl_801FEA2C;
extern f32 lbl_801FEA30;
extern f32 lbl_801FEA34;
extern f32 lbl_801FEA38;
extern f32 lbl_801FEA3C;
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
extern u32 lbl_801A8C34[];
extern u8 lbl_80188450[];
extern f32 lbl_801FE9A8, lbl_801FE9AC, lbl_801FE9B0, lbl_801FE9B4, lbl_801FE9B8, lbl_801FE9BC, lbl_801FE9C0, lbl_801FE9C4, lbl_801FE9C8;
extern f32 lbl_801FE9CC, lbl_801FE9D0, lbl_801FE9D4, lbl_801FE9D8, lbl_801FE9DC, lbl_801FE9E0, lbl_801FE9E4, lbl_801FE9E8, lbl_801FE9EC;
extern f32 lbl_80200E48, lbl_80200E4C;
extern f32 lbl_80200DC0, lbl_80200DE0, lbl_80200DE8, lbl_80200E24, lbl_80200E38, lbl_80200E3C, lbl_80200E40, lbl_80200E44;
extern s32 texIdSet(s32, s32);
extern f32 *lbl_801FF46C;
extern char lbl_801A8760[];
extern int heapAlloc();
void versusTestCreate(void);
void versusTestGridCreate(void);
s32 *taskCreate(s32, void *, s32);
extern s32 dbgPrintf(const char *, ...);
extern f32 *lbl_801FF46C;
extern f32 *lbl_801FF46C;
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
extern u8 lbl_801A8C74[];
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
extern u8 lbl_8020000B;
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
#define SIN_DEG(deg) (lbl_801FF46C[(((s32)(182.04445f * (deg)) + 2) >> 2) & 0x3FFF])
#define COS_DEG(deg) (lbl_801FF46C[((((s32)(182.04445f * (deg)) + 2) >> 2) + 0x1000) & 0x3FFF])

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
    extern s32 lbl_801FF608;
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
        if (lbl_801A8C34[10] & 0x10) {
            lbl_801FF608 = (lbl_801FF608 >= 10) ? 0 : lbl_801FF608 + 1;
        }
        switch (lbl_801FF608) {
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
        switch (lbl_801FF608) {
        case 0: versusTestEditChr1(); break;
        case 2: versusTestEditChr2(); break;
        case 3: versusTestEditName1(); break;
        case 5: versusTestEditName2(); break;
        case 6: versusTestEditPlate1(); break;
        case 8: versusTestEditPlate2(); break;
        case 9: break;
        }
        switch (lbl_801FF608) {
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
    extern u8 lbl_8020000B;
    extern f32 lbl_80200DB0;
    extern char lbl_801A8760[];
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
    gobjSetObj(n, lbl_8020000B, o);
    GObj_SetupGXLinkMax(n, camGXProc, 0xA);
    *(s32 *)(n + 0x24) = 0x40100001;
    *(s32 *)(n + 0x20) = 0;
    HSD_GObj_SetupProc(n, versusTestCamUpdate, 0);
    p = heapAlloc(lbl_801A8760, 0x2C);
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
    extern u8 lbl_801A8C74[];
    extern u8 lbl_801FE9A0;
    DebugCam *cam = *(DebugCam **)((char *)arg0 + 0x2C);
    int a = *(int *)((char *)arg0 + 0x28);
    u8 *s = lbl_80188450;
    s16 v;
    int x;
    if (*(u32 *)(lbl_801A8C74 + 0x28) & 1) {
        v = cam->mode;
        x = (0 >= v) ? (0) : (v - 1);
        cam->mode = x;
    }
    if (*(u32 *)(lbl_801A8C74 + 0x28) & 2) {
        v = cam->mode;
        if (3 <= v) x = 3; else x = v + 1;
        cam->mode = x;
    }
    switch (cam->mode) {
    case 0:
        versusTestCamOrbit(a, cam, *(f32 *)(lbl_801A8C74 + 0xC), *(f32 *)(lbl_801A8C74 + 0x10));
        break;
    case 1:
        versusTestCamTrack(a, cam, *(f32 *)(lbl_801A8C74 + 0xC), *(f32 *)(lbl_801A8C74 + 0x10));
        break;
    case 2:
        versusTestCamDolly(a, cam, *(f32 *)(lbl_801A8C74 + 0xC), *(f32 *)(lbl_801A8C74 + 0x10));
        break;
    case 3:
        if (0.0f != *(f32 *)(lbl_801A8C74 + 0xC) || 0.0f != *(f32 *)(lbl_801A8C74 + 0x10)) {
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
    extern DebugCamVec lbl_80179D20;
    DebugCamVec dir;
    DebugCamVec axis;
    DebugCamVec up = lbl_80179D20;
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
    extern void **lbl_801FFFEC;
    while (*lbl_801FFFEC != 0) {
        HSD_GObjFree();
    }
    return *lbl_801FFFEC;
}

void versusTestCamFreeData(s32 arg0) {
    extern char lbl_801A8760[];
    void heapFree(void *, s32);
    heapFree(lbl_801A8760, arg0);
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
    extern s32 lbl_801FF608;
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
    if (lbl_801FF608 > 10) {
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
    extern struct { u8 pad[0xA0]; void *unkA0; } *lbl_801FFFEC;
    while (lbl_801FFFEC->unkA0 != 0) {
        HSD_GObjFree();
    }
    return lbl_801FFFEC->unkA0;
}

void versusTestEditChr1(void) {
    char *s = (char *)lbl_80188450;
    if (lbl_801A8C34[9] & 0x40) {
        if (lbl_801A8C34[10] & 0x80000) {
            lbl_801FE9BC += 1.0f;
        } else if (lbl_801A8C34[10] & 0x40000) {
            lbl_801FE9BC -= 1.0f;
        }
        if (lbl_801A8C34[10] & 0x10000) {
            lbl_801FE9C0 += 1.0f;
        } else if (lbl_801A8C34[10] & 0x20000) {
            lbl_801FE9C0 -= 1.0f;
        }
        if (lbl_801A8C34[10] & 0x100) {
            lbl_801FE9C4 += 1.0f;
        } else if (lbl_801A8C34[10] & 0x200) {
            lbl_801FE9C4 -= 1.0f;
        }
        if (lbl_801A8C34[10] & 0x800) {
            lbl_801FE9C8 += 1.0f;
        } else if (lbl_801A8C34[10] & 0x400) {
            lbl_801FE9C8 -= 1.0f;
        }
    } else if (lbl_801A8C34[9] & 0x20) {
        if (lbl_801A8C34[10] & 0x80000) {
            lbl_801FE9B4 += 1.0f;
        } else if (lbl_801A8C34[10] & 0x40000) {
            lbl_801FE9B4 -= 1.0f;
        }
        if (lbl_801A8C34[10] & 0x10000) {
            lbl_801FE9B8 += 1.0f;
        } else if (lbl_801A8C34[10] & 0x20000) {
            lbl_801FE9B8 -= 1.0f;
        }
    } else {
        if (lbl_801A8C34[10] & 0x80000) {
            lbl_801FE9A8 += 1.0f;
        } else if (lbl_801A8C34[10] & 0x40000) {
            lbl_801FE9A8 -= 1.0f;
        }
        if (lbl_801A8C34[10] & 0x10000) {
            lbl_801FE9AC += 1.0f;
        } else if (lbl_801A8C34[10] & 0x20000) {
            lbl_801FE9AC -= 1.0f;
        }
        if (lbl_801A8C34[10] & 0x100) {
            lbl_801FE9B0 += 1.0f;
        } else if (lbl_801A8C34[10] & 0x200) {
            lbl_801FE9B0 -= 1.0f;
        }
    }
    if (lbl_801A8C34[10] & 0x1000) {
        lbl_801FE9A8 = -4.0f;
        lbl_801FE9AC = 10.0f;
        lbl_801FE9B0 = -1.0f;
        lbl_801FE9B4 = 3.0f;
        lbl_801FE9B8 = 4.0f;
        lbl_801FE9BC = 6.0f;
        lbl_801FE9C0 = 5.0f;
        lbl_801FE9C4 = 10.0f;
        lbl_801FE9C8 = 1.0f;
    }
    dbgPrintf(s + 0x190, lbl_801FE9A8, lbl_801FE9AC, lbl_801FE9B0);
    dbgPrintf(s + 0x1AC, lbl_801FE9B4, lbl_801FE9B8);
    dbgPrintf(s + 0x1C0, lbl_801FE9BC, lbl_801FE9C0, lbl_801FE9C4);
    dbgPrintf(s + 0x1DC, lbl_801FE9C8);
}

void versusTestEditChr2(void) {
    char *s = (char *)lbl_80188450;
    if (lbl_801A8C34[9] & 0x40) {
        if (lbl_801A8C34[10] & 0x80000) {
            lbl_801FE9E0 += 1.0f;
        } else if (lbl_801A8C34[10] & 0x40000) {
            lbl_801FE9E0 -= 1.0f;
        }
        if (lbl_801A8C34[10] & 0x10000) {
            lbl_801FE9E4 += 1.0f;
        } else if (lbl_801A8C34[10] & 0x20000) {
            lbl_801FE9E4 -= 1.0f;
        }
        if (lbl_801A8C34[10] & 0x100) {
            lbl_801FE9E8 += 1.0f;
        } else if (lbl_801A8C34[10] & 0x200) {
            lbl_801FE9E8 -= 1.0f;
        }
        if (lbl_801A8C34[10] & 0x800) {
            lbl_801FE9EC += 1.0f;
        } else if (lbl_801A8C34[10] & 0x400) {
            lbl_801FE9EC -= 1.0f;
        }
    } else if (lbl_801A8C34[9] & 0x20) {
        if (lbl_801A8C34[10] & 0x80000) {
            lbl_801FE9D8 += 1.0f;
        } else if (lbl_801A8C34[10] & 0x40000) {
            lbl_801FE9D8 -= 1.0f;
        }
        if (lbl_801A8C34[10] & 0x10000) {
            lbl_801FE9DC += 1.0f;
        } else if (lbl_801A8C34[10] & 0x20000) {
            lbl_801FE9DC -= 1.0f;
        }
    } else {
        if (lbl_801A8C34[10] & 0x80000) {
            lbl_801FE9CC += 1.0f;
        } else if (lbl_801A8C34[10] & 0x40000) {
            lbl_801FE9CC -= 1.0f;
        }
        if (lbl_801A8C34[10] & 0x10000) {
            lbl_801FE9D0 += 1.0f;
        } else if (lbl_801A8C34[10] & 0x20000) {
            lbl_801FE9D0 -= 1.0f;
        }
        if (lbl_801A8C34[10] & 0x100) {
            lbl_801FE9D4 += 1.0f;
        } else if (lbl_801A8C34[10] & 0x200) {
            lbl_801FE9D4 -= 1.0f;
        }
    }
    if (lbl_801A8C34[10] & 0x1000) {
        lbl_801FE9CC = -9.0f;
        lbl_801FE9D0 = 6.0f;
        lbl_801FE9D4 = -11.0f;
        lbl_801FE9D8 = 3.0f;
        lbl_801FE9DC = 4.0f;
        lbl_801FE9E0 = 6.0f;
        lbl_801FE9E4 = 5.0f;
        lbl_801FE9E8 = 10.0f;
        lbl_801FE9EC = 1.0f;
    }
    dbgPrintf(s + 0x190, lbl_801FE9CC, lbl_801FE9D0, lbl_801FE9D4);
    dbgPrintf(s + 0x1AC, lbl_801FE9D8, lbl_801FE9DC);
    dbgPrintf(s + 0x1C0, lbl_801FE9E0, lbl_801FE9E4, lbl_801FE9E8);
    dbgPrintf(s + 0x1DC, lbl_801FE9EC);
}

void versusTestEditName1(void) {
    extern u32 lbl_801A8C34[];
    extern char lbl_801885FC[], lbl_8018863C[];
    extern f32 lbl_801FE9F0, lbl_801FE9F4, lbl_801FE9F8, lbl_801FE9FC, lbl_801FEA00;
    if (!(lbl_801A8C34[9] & 0x40)) {
        if (lbl_801A8C34[9] & 0x20) {
            if (lbl_801A8C34[10] & 0x80000) {
                lbl_801FE9FC += 0.1f;
            } else if (lbl_801A8C34[10] & 0x40000) {
                lbl_801FE9FC -= 0.1f;
            }
            if (lbl_801A8C34[10] & 0x10000) {
                lbl_801FEA00 += 0.1f;
            } else if (lbl_801A8C34[10] & 0x20000) {
                lbl_801FEA00 -= 0.1f;
            }
        } else {
            if (lbl_801A8C34[10] & 0x80000) {
                lbl_801FE9F0 += 0.1f;
            } else if (lbl_801A8C34[10] & 0x40000) {
                lbl_801FE9F0 -= 0.1f;
            }
            if (lbl_801A8C34[10] & 0x10000) {
                lbl_801FE9F4 += 0.1f;
            } else if (lbl_801A8C34[10] & 0x20000) {
                lbl_801FE9F4 -= 0.1f;
            }
            if (lbl_801A8C34[10] & 0x100) {
                lbl_801FE9F8 += 0.1f;
            } else if (lbl_801A8C34[10] & 0x200) {
                lbl_801FE9F8 -= 0.1f;
            }
        }
    }
    if (lbl_801A8C34[10] & 0x1000) {
        lbl_801FE9F0 = -5.0f;
        lbl_801FE9F4 = 6.0f;
        lbl_801FE9F8 = 9.0f;
        lbl_801FE9FC = 6.0f;
        lbl_801FEA00 = 2.0f;
    }
    dbgPrintf(lbl_8018863C, lbl_801FE9F0, lbl_801FE9F4, lbl_801FE9F8);
    dbgPrintf(lbl_801885FC, lbl_801FE9FC, lbl_801FEA00);
}

void versusTestEditName2(void) {
    extern u32 lbl_801A8C34[];
    extern char lbl_801885FC[], lbl_8018863C[];
    extern f32 lbl_801FEA04, lbl_801FEA08, lbl_801FEA0C, lbl_801FEA10, lbl_801FEA14;
    if (!(lbl_801A8C34[9] & 0x40)) {
        if (lbl_801A8C34[9] & 0x20) {
            if (lbl_801A8C34[10] & 0x80000) {
                lbl_801FEA10 += 0.1f;
            } else if (lbl_801A8C34[10] & 0x40000) {
                lbl_801FEA10 -= 0.1f;
            }
            if (lbl_801A8C34[10] & 0x10000) {
                lbl_801FEA14 += 0.1f;
            } else if (lbl_801A8C34[10] & 0x20000) {
                lbl_801FEA14 -= 0.1f;
            }
        } else {
            if (lbl_801A8C34[10] & 0x80000) {
                lbl_801FEA04 += 0.1f;
            } else if (lbl_801A8C34[10] & 0x40000) {
                lbl_801FEA04 -= 0.1f;
            }
            if (lbl_801A8C34[10] & 0x10000) {
                lbl_801FEA08 += 0.1f;
            } else if (lbl_801A8C34[10] & 0x20000) {
                lbl_801FEA08 -= 0.1f;
            }
            if (lbl_801A8C34[10] & 0x100) {
                lbl_801FEA0C += 0.1f;
            } else if (lbl_801A8C34[10] & 0x200) {
                lbl_801FEA0C -= 0.1f;
            }
        }
    }
    if (lbl_801A8C34[10] & 0x1000) {
        lbl_801FEA04 = -3.0f;
        lbl_801FEA08 = 6.0f;
        lbl_801FEA0C = 9.0f;
        lbl_801FEA10 = 6.0f;
        lbl_801FEA14 = 2.0f;
    }
    dbgPrintf(lbl_8018863C, lbl_801FEA04, lbl_801FEA08, lbl_801FEA0C);
    dbgPrintf(lbl_801885FC, lbl_801FEA10, lbl_801FEA14);
}

void versusTestEditPlate1(void) {
    extern u32 lbl_801A8C34[];
    extern char lbl_801885FC[], lbl_8018863C[];
    extern f32 lbl_801FEA18, lbl_801FEA1C, lbl_801FEA20, lbl_801FEA24, lbl_801FEA28;
    if (!(lbl_801A8C34[9] & 0x40)) {
        if (lbl_801A8C34[9] & 0x20) {
            if (lbl_801A8C34[10] & 0x80000) {
                lbl_801FEA24 += 0.1f;
            } else if (lbl_801A8C34[10] & 0x40000) {
                lbl_801FEA24 -= 0.1f;
            }
            if (lbl_801A8C34[10] & 0x10000) {
                lbl_801FEA28 += 0.1f;
            } else if (lbl_801A8C34[10] & 0x20000) {
                lbl_801FEA28 -= 0.1f;
            }
        } else {
            if (lbl_801A8C34[10] & 0x80000) {
                lbl_801FEA18 += 0.1f;
            } else if (lbl_801A8C34[10] & 0x40000) {
                lbl_801FEA18 -= 0.1f;
            }
            if (lbl_801A8C34[10] & 0x10000) {
                lbl_801FEA1C += 0.1f;
            } else if (lbl_801A8C34[10] & 0x20000) {
                lbl_801FEA1C -= 0.1f;
            }
            if (lbl_801A8C34[10] & 0x100) {
                lbl_801FEA20 += 0.1f;
            } else if (lbl_801A8C34[10] & 0x200) {
                lbl_801FEA20 -= 0.1f;
            }
        }
    }
    if (lbl_801A8C34[10] & 0x1000) {
        lbl_801FEA18 = -5.0f;
        lbl_801FEA1C = 6.0f;
        lbl_801FEA20 = 9.0f;
        lbl_801FEA24 = 6.0f;
        lbl_801FEA28 = 2.0f;
    }
    dbgPrintf(lbl_8018863C, lbl_801FEA18, lbl_801FEA1C, lbl_801FEA20);
    dbgPrintf(lbl_801885FC, lbl_801FEA24, lbl_801FEA28);
}

void versusTestEditPlate2(void) {
    if (!(lbl_801A8C34[9] & 0x40)) {
        if (lbl_801A8C34[9] & 0x20) {
            if (lbl_801A8C34[10] & 0x80000) {
                lbl_801FEA38 += 0.1f;
            } else if (lbl_801A8C34[10] & 0x40000) {
                lbl_801FEA38 -= 0.1f;
            }
            if (lbl_801A8C34[10] & 0x10000) {
                lbl_801FEA3C += 0.1f;
            } else if (lbl_801A8C34[10] & 0x20000) {
                lbl_801FEA3C -= 0.1f;
            }
        } else {
            if (lbl_801A8C34[10] & 0x80000) {
                lbl_801FEA2C += 0.1f;
            } else if (lbl_801A8C34[10] & 0x40000) {
                lbl_801FEA2C -= 0.1f;
            }
            if (lbl_801A8C34[10] & 0x10000) {
                lbl_801FEA30 += 0.1f;
            } else if (lbl_801A8C34[10] & 0x20000) {
                lbl_801FEA30 -= 0.1f;
            }
            if (lbl_801A8C34[10] & 0x100) {
                lbl_801FEA34 += 0.1f;
            } else if (lbl_801A8C34[10] & 0x200) {
                lbl_801FEA34 -= 0.1f;
            }
        }
    }
    if (lbl_801A8C34[10] & 0x1000) {
        lbl_801FEA2C = -3.0f;
        lbl_801FEA30 = 6.0f;
        lbl_801FEA34 = 9.0f;
        lbl_801FEA38 = 6.0f;
        lbl_801FEA3C = 2.0f;
    }
    dbgPrintf(lbl_8018863C, lbl_801FEA2C, lbl_801FEA30, lbl_801FEA34);
    dbgPrintf(lbl_801885FC, lbl_801FEA38, lbl_801FEA3C);
}

extern f32 lbl_801FE9A8, lbl_801FE9AC, lbl_801FE9B0, lbl_801FE9B4, lbl_801FE9B8, lbl_801FE9BC, lbl_801FE9C0, lbl_801FE9C4, lbl_801FE9C8;
extern f32 lbl_801FE9CC, lbl_801FE9D0, lbl_801FE9D4, lbl_801FE9D8, lbl_801FE9DC, lbl_801FE9E0, lbl_801FE9E4, lbl_801FE9E8, lbl_801FE9EC;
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
        x = lbl_801FE9CC; y = lbl_801FE9D0; z = lbl_801FE9D4;
        e0 = lbl_801FE9D8; e1 = lbl_801FE9DC;
        sx = lbl_801FE9E0; sy = lbl_801FE9E4; sz = lbl_801FE9E8; sw = lbl_801FE9EC;
    } else {
        x = lbl_801FE9A8; y = lbl_801FE9AC; z = lbl_801FE9B0;
        e0 = lbl_801FE9B4; e1 = lbl_801FE9B8;
        sx = lbl_801FE9BC; sy = lbl_801FE9C0; sz = lbl_801FE9C4; sw = lbl_801FE9C8;
    }
    for (i = 0; i < 18; i++) {
        s32 angle;
        pos[i][0] = sx * SIN_DEG(20.0f * i - 10.0f);
        pos[i][1] = sy * SIN_DEG(180.0f + 20.0f * i);
        angle = 182.04445f * (20.0f * i);
        pos[i][2] = sz * lbl_801FF46C[(((angle + 2) >> 2) + 0x1000) & 0x3FFF];
        dy[i] = sw * lbl_801FF46C[(((angle + 2) >> 2) + 0x1000) & 0x3FFF];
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
        x = lbl_801FE9CC; y = lbl_801FE9D0; z = lbl_801FE9D4;
        e0 = -lbl_801FE9D8; e1 = lbl_801FE9DC;
        sx = lbl_801FE9E0; sy = lbl_801FE9E4; sz = lbl_801FE9E8; sw = lbl_801FE9EC;
    } else {
        x = lbl_801FE9A8; y = lbl_801FE9AC; z = lbl_801FE9B0;
        e0 = -lbl_801FE9B4; e1 = lbl_801FE9B8;
        sx = lbl_801FE9BC; sy = lbl_801FE9C0; sz = lbl_801FE9C4; sw = lbl_801FE9C8;
    }
    for (i = 0; i < 18; i++) {
        s32 angle;
        pos[i][0] = sx * SIN_DEG(20.0f * i - 10.0f);
        pos[i][1] = sy * SIN_DEG(180.0f + 20.0f * i);
        angle = 182.04445f * (20.0f * i);
        pos[i][2] = sz * lbl_801FF46C[(((angle + 2) >> 2) + 0x1000) & 0x3FFF];
        dy[i] = sw * lbl_801FF46C[(((angle + 2) >> 2) + 0x1000) & 0x3FFF];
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
    extern f32 lbl_801FE9F0, lbl_801FE9F4, lbl_801FE9F8, lbl_801FE9FC, lbl_801FEA00;
    extern f32 lbl_801FEA04, lbl_801FEA08, lbl_801FEA0C, lbl_801FEA10, lbl_801FEA14;
    extern f32 lbl_80200DB4;
    f32 b[2];
    f32 a[3];
    if (arg0 != 0) {
        a[0] = lbl_801FEA04;
        a[1] = lbl_801FEA08;
        a[2] = lbl_801FEA0C;
        b[0] = lbl_801FEA10;
        b[1] = lbl_801FEA14;
    } else {
        a[0] = lbl_801FE9F0;
        a[1] = lbl_801FE9F4;
        a[2] = lbl_801FE9F8;
        b[0] = lbl_801FE9FC;
        b[1] = lbl_801FEA00;
    }
    primAddSprite(0x61, a, b, -1, 0x6A, 0x10000, 0, 0x214, lbl_80200DB4);
}

void versusTestDrawNameMirror(s32 arg0) {
    extern void primAddSprite(s32, f32 *, f32 *, s32, s32, s32, s32, s32, f32);
    extern f32 lbl_801FE9F0, lbl_801FE9F4, lbl_801FE9F8, lbl_801FE9FC, lbl_801FEA00;
    extern f32 lbl_801FEA04, lbl_801FEA08, lbl_801FEA0C, lbl_801FEA10, lbl_801FEA14;
    extern f32 lbl_80200DB4;
    f32 b[2];
    f32 a[3];
    if (arg0 != 0) {
        a[0] = -lbl_801FEA04;
        a[1] = lbl_801FEA08;
        a[2] = lbl_801FEA0C;
        b[0] = lbl_801FEA10;
        b[1] = lbl_801FEA14;
    } else {
        a[0] = -lbl_801FE9F0;
        a[1] = lbl_801FE9F4;
        a[2] = lbl_801FE9F8;
        b[0] = lbl_801FE9FC;
        b[1] = lbl_801FEA00;
    }
    primAddSprite(0x61, a, b, -1, 0x6A, 0x11010, 0, 0x214, lbl_80200DB4);
}

void versusTestDrawPlate(s32 arg0) {
    extern void primAddSprite(s32, f32 *, f32 *, s32, s32, s32, s32, s32, f32);
    extern f32 lbl_801FEA18, lbl_801FEA1C, lbl_801FEA20, lbl_801FEA24, lbl_801FEA28;
    extern f32 lbl_801FEA2C, lbl_801FEA30, lbl_801FEA34, lbl_801FEA38, lbl_801FEA3C;
    extern f32 lbl_80200DB4;
    f32 b[2];
    f32 a[3];
    if (arg0 != 0) {
        a[0] = lbl_801FEA2C;
        a[1] = lbl_801FEA30;
        a[2] = lbl_801FEA34;
        b[0] = lbl_801FEA38;
        b[1] = lbl_801FEA3C;
    } else {
        a[0] = lbl_801FEA18;
        a[1] = lbl_801FEA1C;
        a[2] = lbl_801FEA20;
        b[0] = lbl_801FEA24;
        b[1] = lbl_801FEA28;
    }
    primAddSprite(0x61, a, b, -1, 0x6A, 0x30000, 0, 0x214, lbl_80200DB4);
}

void versusTestDrawPlateMirror(s32 arg0) {
    extern void primAddSprite(s32, f32 *, f32 *, s32, s32, s32, s32, s32, f32);
    extern f32 lbl_801FEA18, lbl_801FEA1C, lbl_801FEA20, lbl_801FEA24, lbl_801FEA28;
    extern f32 lbl_801FEA2C, lbl_801FEA30, lbl_801FEA34, lbl_801FEA38, lbl_801FEA3C;
    extern f32 lbl_80200DB4;
    f32 b[2];
    f32 a[3];
    if (arg0 != 0) {
        a[0] = -lbl_801FEA2C;
        a[1] = lbl_801FEA30;
        a[2] = lbl_801FEA34;
        b[0] = -lbl_801FEA38;
        b[1] = lbl_801FEA3C;
    } else {
        a[0] = -lbl_801FEA18;
        a[1] = lbl_801FEA1C;
        a[2] = lbl_801FEA20;
        b[0] = -lbl_801FEA24;
        b[1] = lbl_801FEA28;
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
