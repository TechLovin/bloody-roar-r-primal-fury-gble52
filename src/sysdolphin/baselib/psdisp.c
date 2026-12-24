/* 0x8016C470-0x8016FCF4. File name as in Melee's sysdolphin, whose compiled functions are identical (docs/library_functions.tsv). */
#include "common.h"

extern void GXSetVtxDesc(s32, s32);
extern void GXClearVtxDesc(void);
f32 cos(f32);
f32 sin(f32);
void setVtxDesc(s32 arg0) {
    M2C_UNK GXSetVtxDesc(M2C_UNK, M2C_UNK);
    GXClearVtxDesc();
    switch (arg0) {                                 /* irregular */
    case 0:
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xD, 2);
        return;
    case 1:
        GXSetVtxDesc(9, 1);
        return;
    case 2:
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        GXSetVtxDesc(0xD, 2);
        return;
    case 3:
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        return;
    case 4:
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xD, 1);
        return;
    case 5:
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        GXSetVtxDesc(0xD, 1);
        return;
    }
}

void calcTornadoLastPos(u8 *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    f32 tanf(f32);
    f32 cos(f32);
    f32 sin(f32);
    f32 sx, dy, dz, mag, c0, c1, s0, s1, a, b, t5, t6;
    u8 *p;

    p = *(u8 **)(arg0 + 0x88);
    if (p == NULL) {
        *arg1 = *(f32 *)(arg0 + 0x40);
        *arg2 = *(f32 *)(arg0 + 0x44);
        *arg3 = *(f32 *)(arg0 + 0x48);
        return;
    }
    c0 = sin(*(f32 *)(arg0 + 0x38));
    c1 = sin(*(f32 *)(arg0 + 0x3C));
    s0 = cos(*(f32 *)(arg0 + 0x38));
    s1 = cos(*(f32 *)(arg0 + 0x3C));
    dz = *(f32 *)(arg0 + 0x34) - *(f32 *)(p + 0x60);
    dy = *(f32 *)(arg0 + 0x2C) - *(f32 *)(p + 0x3C);
    mag = *(f32 *)(p + 0x48);
    if (mag < 0.0f) {
        mag = -mag;
    }
    a = *(f32 *)(p + 0x4C);
    if (a < 0.0f) {
        a = -a;
    }
    mag += dz * tanf(a);
    mag *= *(f32 *)(arg0 + 0x30);
    sx = mag * cos(dy);
    t6 = mag * sin(dy);
    t5 = -sx;
    b = (c1 * (t5 * c0)) + (t6 * s0);
    *arg1 = *(f32 *)(p + 0x24) + ((sx * s1) + (dz * c1));
    *arg2 = *(f32 *)(p + 0x28) + ((s1 * (dz * c0)) + b);
    *arg3 = *(f32 *)(p + 0x2C) + ((s1 * (dz * s0)) + ((c1 * (t5 * s0)) - (t6 * c0)));
}

void getColorPrimEnv(u8 *arg0, u8 *arg1, u8 *arg2) {
    u16 d0 = *(u16 *)(arg0 + 0xE);
    if (d0 != 0) {
        u8 a;
        s32 t = (s32)(*(u16 *)(arg0 + 0x68) << 16) / (s32)d0;
        a = arg0[0x6C]; arg1[0] = ((a << 16) + t * (arg0[0x12] - a)) >> 16;
        a = arg0[0x6D]; arg1[1] = ((a << 16) + t * (arg0[0x13] - a)) >> 16;
        a = arg0[0x6E]; arg1[2] = ((a << 16) + t * (arg0[0x14] - a)) >> 16;
        a = arg0[0x6F]; arg1[3] = ((a << 16) + t * (arg0[0x15] - a)) >> 16;
    } else {
        *(u32 *)arg1 = *(u32 *)(arg0 + 0x12);
    }
    {
        u16 d1 = *(u16 *)(arg0 + 0x10);
        if (d1 != 0) {
            u8 a;
            s32 t = (s32)(*(u16 *)(arg0 + 0x6A) << 16) / (s32)d1;
            a = arg0[0x70]; arg2[0] = ((a << 16) + t * (arg0[0x16] - a)) >> 16;
            a = arg0[0x71]; arg2[1] = ((a << 16) + t * (arg0[0x17] - a)) >> 16;
            a = arg0[0x72]; arg2[2] = ((a << 16) + t * (arg0[0x18] - a)) >> 16;
            a = arg0[0x73]; arg2[3] = ((a << 16) + t * (arg0[0x19] - a)) >> 16;
        } else {
            *(u32 *)arg2 = *(u32 *)(arg0 + 0x16);
        }
    }
}

void getColorMatAmb(void *arg0, void *arg1, void *arg2) {
    s32 temp_r0;
    s32 temp_r0_3;
    s32 temp_r6_2;
    s32 temp_r9;
    u16 temp_r6;
    u16 temp_r7;
    u8 temp_r0_2;
    u8 temp_r0_4;
    u8 temp_r4;
    u8 temp_r7_2;
    u8 temp_r7_3;
    u8 temp_r8;

    temp_r7 = M2C_FIELD(arg0, u16 *, 0x5A);
    if (temp_r7 != 0) {
        temp_r8 = M2C_FIELD(arg0, u8 *, 0x80);
        temp_r9 = (s32) (M2C_FIELD(arg0, u16 *, 0x74) << 0x10) / (s32) temp_r7;
        temp_r0 = (s32) ((temp_r8 << 0x10) + (temp_r9 * (M2C_FIELD(arg0, u8 *, 0x7C) - temp_r8))) >> 0x10;
        M2C_FIELD(arg1, u8 *, 2) = (u8) temp_r0;
        M2C_FIELD(arg1, u8 *, 1) = (u8) temp_r0;
        M2C_FIELD(arg1, u8 *, 0) = (u8) temp_r0;
        temp_r7_2 = M2C_FIELD(arg0, u8 *, 0x81);
        M2C_FIELD(arg1, u8 *, 3) = (u8) ((s32) ((temp_r7_2 << 0x10) + (temp_r9 * (M2C_FIELD(arg0, u8 *, 0x7D) - temp_r7_2))) >> 0x10);
    } else {
        temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x7C);
        M2C_FIELD(arg1, u8 *, 2) = temp_r0_2;
        M2C_FIELD(arg1, u8 *, 1) = temp_r0_2;
        M2C_FIELD(arg1, u8 *, 0) = temp_r0_2;
        M2C_FIELD(arg1, u8 *, 3) = (u8) M2C_FIELD(arg0, u8 *, 0x7D);
    }
    temp_r6 = M2C_FIELD(arg0, u16 *, 0x5C);
    if (temp_r6 != 0) {
        temp_r7_3 = M2C_FIELD(arg0, u8 *, 0x82);
        temp_r6_2 = (s32) (M2C_FIELD(arg0, u16 *, 0x76) << 0x10) / (s32) temp_r6;
        temp_r0_3 = (s32) ((temp_r7_3 << 0x10) + (temp_r6_2 * (M2C_FIELD(arg0, u8 *, 0x7E) - temp_r7_3))) >> 0x10;
        M2C_FIELD(arg2, u8 *, 2) = (u8) temp_r0_3;
        M2C_FIELD(arg2, u8 *, 1) = (u8) temp_r0_3;
        M2C_FIELD(arg2, u8 *, 0) = (u8) temp_r0_3;
        temp_r4 = M2C_FIELD(arg0, u8 *, 0x83);
        M2C_FIELD(arg2, u8 *, 3) = (u8) ((s32) ((temp_r4 << 0x10) + (temp_r6_2 * (M2C_FIELD(arg0, u8 *, 0x7F) - temp_r4))) >> 0x10);
        return;
    }
    temp_r0_4 = M2C_FIELD(arg0, u8 *, 0x7E);
    M2C_FIELD(arg2, u8 *, 2) = temp_r0_4;
    M2C_FIELD(arg2, u8 *, 1) = temp_r0_4;
    M2C_FIELD(arg2, u8 *, 0) = temp_r0_4;
    M2C_FIELD(arg2, u8 *, 3) = (u8) M2C_FIELD(arg0, u8 *, 0x7F);
}

typedef f32 Mtx[3][4];
typedef struct Vec {
    f32 x, y, z;
} Vec;
typedef struct MtxCopy {
    Mtx m;
} MtxCopy;
typedef struct GXColor {
    u8 r, g, b, a;
} GXColor;
typedef struct GXTexObj {
    u32 dummy[8];
} GXTexObj;
typedef struct GXTlutObj {
    u32 dummy[3];
} GXTlutObj;

typedef struct HSD_Tlut {
    void *lut;
    s32 fmt;
    u32 tlut_name;
    u16 n_entries;
} HSD_Tlut;

/* Where a particle's joint is: rebuilt once a frame. */
typedef struct HSD_psAppSRT {
    u8 pad0[8];
    Vec translate;
    f32 rot[4];
    Vec scale;
    u8 status;
    u8 frame;
    u8 pad32[2];
    Mtx mtx;
    Mtx mmtx;
    f32 size_x;
    f32 size_y;
    u8 pad9C[6];
    u8 billboard;
} HSD_psAppSRT;

typedef struct HSD_Particle {
    struct HSD_Particle *next;
    u32 kind;
    u8 bank;
    u8 texGroup;
    u8 poseNum;
    u8 palNum;
    u8 padC[0x20];
    Vec vel;
    u8 pad38[8];
    Vec pos;
    f32 size;
    f32 rotate;
    u16 aCmpCount;
    u8 aCmpMode;
    u8 aCmpParam1;
    u8 aCmpParam2;
    u8 pad59[0x1F];
    u16 aCmpRemain;
    u8 aCmpParam1Target;
    u8 aCmpParam2Target;
    u8 pad7C[8];
    f32 trail;
    void *gen;
    HSD_psAppSRT *appsrt;
} HSD_Particle;

typedef struct HSD_psTexGroup {
    u32 num;
    s32 fmt;
    s32 tlutfmt;
    u32 width;
    u32 height;
    u32 palnum;
    void *texTable[1];
} HSD_psTexGroup;

typedef struct HSD_psFormGroup {
    u32 num;
    u32 *formTable[1];
} HSD_psFormGroup;

typedef struct PSCamera {
    Mtx view;
    Mtx inv;
    f32 proj[7];
    f32 projview[2][4];
} PSCamera;

typedef union {
    u8 u8;
    u16 u16;
    u32 u32;
    f32 f32;
} GXWGPipeF;
extern volatile GXWGPipeF GXWGFifoF : 0xCC008000;

extern PSCamera lbl_801FCC98;
extern HSD_psTexGroup **lbl_801FC878[];
extern HSD_psFormGroup **lbl_801FC978[];
extern char lbl_801A8460[];
extern const MtxCopy lbl_8017B3B8;
extern char lbl_801FF444;
extern u8 lbl_801FF440;       /* frame count */
extern void *lbl_80200088;    /* fog */
extern s32 lbl_8020008C;      /* point size */
extern s32 lbl_80200090;      /* line width */
extern f32 lbl_80200094;      /* billboard corners */
extern f32 lbl_80200098;
extern f32 lbl_8020009C;
extern f32 lbl_802000A0;
extern f32 lbl_802000A4;
extern f32 lbl_802000A8;
extern s32 lbl_802000AC;      /* blend mode */
extern s32 lbl_802000B0;      /* lighting mode */
extern GXColor lbl_802000B4;  /* material */
extern GXColor lbl_802000B8;  /* ambient */
extern GXColor lbl_802000BC;  /* TEVREG0 */
extern GXColor lbl_802000C0;  /* TEVREG1 */
extern GXColor lbl_802000C4;  /* TEVREG2 */
extern s32 lbl_802000C8;      /* current matrix */

extern f32 atan2(f32, f32);
extern double __frsqrte(double);
extern float __fabsf(float);
extern void OSReport(const char *, ...);
extern void __assert(void *, int, void *);
extern void particleSort(s32, HSD_Particle **, HSD_Particle **);
extern void psSetupTevInvalidState(void);
extern void psSetupTevCommon(void);
extern void psSetupTev(void *);
extern void HSD_FogSet(void *);
extern void HSD_StateInvalidate(s32);
extern void *HSD_CObjGetCurrent(void);
extern void HSD_CObjGetViewingMtx(void *, Mtx);
extern s32 HSD_LObjGetLightMaskAttnFunc(void);
extern s32 HSD_LObjGetLightMaskDiffuse(void);
extern u8 *HSD_LObjGetActiveByID(s32);
extern void HSD_MulColor(void *, void *, void *);
extern void HSD_MtxSRT(Mtx, Vec *, f32 *, Vec *, Vec *);
extern void HSD_MtxGetScale(Mtx, Vec *);
extern void PSMTXInverse(Mtx, Mtx);
extern void PSMTXConcat(Mtx, Mtx, Mtx);
extern void PSMTXCopy(Mtx, Mtx);
extern void PSMTXIdentity(Mtx);
extern void PSMTXScale(Mtx, f32, f32, f32);
extern void PSMTXRotAxisRad(Mtx, Vec *, f32);
extern void GXGetProjectionv(f32 *);
extern void GXSetChanMatColor(s32, GXColor);
extern void GXSetChanAmbColor(s32, GXColor);
extern void GXSetTevColor(s32, GXColor);
extern void GXSetZCompLoc(s32);
extern void GXLoadPosMtxImm(Mtx, u32);
extern void GXSetCurrentMtx(u32);
extern void GXEnableTexOffsets(s32, s32, s32);
extern void GXSetCullMode(s32);
extern void GXSetArray(s32, void *, u8);
extern void GXSetVtxAttrFmt(s32, s32, s32, s32, u8);
extern void GXSetBlendMode(s32, s32, s32, s32);
extern void GXSetAlphaCompare(s32, u8, s32, s32, u8);
extern void GXSetNumChans(u8);
extern void GXSetChanCtrl(s32, s32, s32, s32, s32, s32, s32);
extern void GXSetZMode(s32, s32, s32);
extern void GXLoadTexMtxImm(Mtx, u32, s32);
extern void GXSetTexCoordGen2(s32, s32, s32, u32, s32, u32);
extern void GXInitTlutObj(GXTlutObj *, void *, s32, u16);
extern void GXLoadTlut(GXTlutObj *, u32);
extern void GXInitTexObj(GXTexObj *, void *, u16, u16, s32, s32, s32, s32);
extern void GXInitTexObjCI(GXTexObj *, void *, u16, u16, s32, s32, s32, s32, u32);
extern void GXInitTexObjLOD(GXTexObj *, s32, s32, f32, f32, f32, s32, s32, s32);
extern void GXLoadTexObj(GXTexObj *, s32);
extern void GXSetLineWidth(u8, s32);
extern void GXSetPointSize(u8, s32);
extern void GXBegin(s32, s32, u16);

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

static inline void GXTexCoord1x8(u8 i) {
    GXWGFifoF.u8 = i;
}

static inline void GXTexCoord2f32(f32 s, f32 t) {
    GXWGFifoF.f32 = s;
    GXWGFifoF.f32 = t;
}

static inline f32 sqrtf(f32 x) {
    volatile f32 y;
    if (x > 0.0f) {
        f64 guess = __frsqrte((f64) x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        y = (f32) (x * guess);
        return y;
    }
    return x;
}

static inline f32 fabsf(f32 x) {
    *(u32 *) &x &= 0x7FFFFFFF;
    return x;
}

static inline f32 vecLength(f32 x, f32 y, f32 z) {
    f32 xx = x * x;
    f32 yy = y * y;
    f32 zz = z * z;
    return sqrtf(xx + yy + zz);
}

static inline void setCurrentMtx(s32 id) {
    if (lbl_802000C8 != id) {
        lbl_802000C8 = id;
        GXSetCurrentMtx(id);
    }
}

static inline u32 *getForm(HSD_Particle *p) {
    HSD_psFormGroup **bank = lbl_801FC978[p->bank];
    if (bank != NULL && bank[p->texGroup] != NULL && bank[p->texGroup]->formTable != NULL) {
        return bank[p->texGroup]->formTable[p->poseNum];
    }
    return NULL;
}

static inline void getVtxColor(HSD_Particle *p, GXColor *color) {
    GXColor env;
    switch ((s32) (p->kind & 0x80000080)) {
    case 0:
    case 0x80000000:
        getColorPrimEnv((u8 *) p, (u8 *) color, (u8 *) &env);
        break;
    case 0x80:
    case 0x80000080:
        color->r = color->g = color->b = color->a = 0xFF;
        break;
    }
}

static inline void updateAppSRT(HSD_Particle *p, Mtx m, Vec *scale) {
    if (p->appsrt != NULL && p->appsrt->frame != lbl_801FF440) {
        if (p->appsrt->status != 2) {
            HSD_MtxSRT(p->appsrt->mtx, &p->appsrt->scale, p->appsrt->rot, &p->appsrt->translate, NULL);
        }
        if (p->appsrt->status == 1) {
            p->appsrt->status = 2;
        }
        PSMTXConcat(lbl_801FCC98.view, p->appsrt->mtx, p->appsrt->mmtx);
        p->appsrt->size_x = vecLength(p->appsrt->mmtx[0][0], p->appsrt->mmtx[1][0], p->appsrt->mmtx[2][0]);
        p->appsrt->size_y = vecLength(p->appsrt->mmtx[0][1], p->appsrt->mmtx[1][1], p->appsrt->mmtx[2][1]);
        if (p->appsrt->billboard) {
            PSMTXIdentity(m);
            m[0][3] = p->appsrt->translate.x;
            m[1][3] = p->appsrt->translate.y;
            m[2][3] = p->appsrt->translate.z;
            PSMTXConcat(lbl_801FCC98.view, m, m);
            HSD_MtxGetScale(m, scale);
            PSMTXScale(p->appsrt->mmtx, scale->x, scale->y, scale->z);
            p->appsrt->mmtx[0][3] = m[0][3];
            p->appsrt->mmtx[1][3] = m[1][3];
            p->appsrt->mmtx[2][3] = m[2][3];
        }
        p->appsrt->frame = lbl_801FF440;
    }
}

#define COLOR_RGB_NE(c0, c1) ((c0).r != (c1).r || (c0).g != (c1).g || (c0).b != (c1).b)
#define COLOR_NE(c0, c1) (COLOR_RGB_NE(c0, c1) || (c0).a != (c1).a)

void psDispParticles(int arg0, unsigned int arg1) {
    if (arg1 == 0) {
        return;
    }
}
