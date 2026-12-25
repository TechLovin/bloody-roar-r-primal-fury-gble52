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

static inline f32 absf(f32 x) {
    if (x < 0.0f) {
        x = -x;
    }
    return x;
}

void calcTornadoLastPos(u8 *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    f32 tanf(f32);
    f32 cos(f32);
    f32 sin(f32);
    f32 dz, mag, sx, dy, c0, c1, s0, s1, b, t5, t6;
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
    mag = absf(*(f32 *)(p + 0x48));
    mag += dz * tanf(absf(*(f32 *)(p + 0x4C)));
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

/* The texture last loaded. */
typedef struct HSD_psTexObj {
    GXTexObj obj;
    HSD_Tlut tlut;
} HSD_psTexObj;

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

typedef union {
    u8 u8;
    u16 u16;
    u32 u32;
    f32 f32;
} GXWGPipeF;
extern volatile GXWGPipeF GXWGFifoF : 0xCC008000;

extern HSD_psTexGroup **psTexBanks[];
extern HSD_psFormGroup **psFormBanks[];
extern const MtxCopy lbl_8017B3B8;
extern u8 psFrame;       /* frame count */
extern void *psFog;    /* fog */
extern s32 psPointSize;      /* point size */
extern s32 psLineWidth;      /* line width */
extern f32 lbl_80200094;      /* billboard corners */
extern f32 lbl_80200098;
extern f32 lbl_8020009C;
extern f32 lbl_802000A0;
extern f32 lbl_802000A4;
extern f32 lbl_802000A8;
extern s32 psBlendMode;      /* blend mode */
extern s32 psLightMode;      /* lighting mode */
extern GXColor psMatColor;  /* material */
extern GXColor psAmbColor;  /* ambient */
extern GXColor psTevColor0;  /* TEVREG0 */
extern GXColor psTevColor1;  /* TEVREG1 */
extern GXColor psTevColor2;  /* TEVREG2 */
typedef enum GXPosNrmMtx {
    GX_PNMTX0 = 0,
    GX_PNMTX1 = 3
} GXPosNrmMtx;
extern GXPosNrmMtx psCurrentMtx; /* current matrix */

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

static Mtx viewMtx;
static Mtx viewInv;
static f32 projection[7];
static f32 projView[2][4];  /* projection * viewMtx */

/* object.h's strings: only its unused inlines refer to them. */
char objectFile[] = "object.h";
char objectNoRef[] = "HSD_OBJ(o)->ref_count != HSD_OBJ_NOREF";

/* Corners of a quad, one row for each flip and rotation. */
static u8 texCoords[16][2] __attribute__((aligned(32))) = {
    { 0, 1 }, { 0, 0 }, { 1, 0 }, { 1, 1 },
    { 1, 1 }, { 1, 0 }, { 0, 0 }, { 0, 1 },
    { 0, 0 }, { 0, 1 }, { 1, 1 }, { 1, 0 },
    { 1, 0 }, { 1, 1 }, { 0, 1 }, { 0, 0 },
};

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

static inline void setCurrentMtx(s32 id) {
    if (psCurrentMtx != id) {
        psCurrentMtx = id;
        GXSetCurrentMtx(id);
    }
}

static inline void setLineWidth(u8 width) {
    if (psLineWidth != width) {
        psLineWidth = width;
        GXSetLineWidth(width, 5);
    }
}

static inline void setPointSize(u8 size) {
    if (psPointSize != size) {
        psPointSize = size;
        GXSetPointSize(size, 5);
    }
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

/* Length of a matrix's column. */
#define COLUMN_LENGTH(len, m, i)                                                                                \
    {                                                                                                           \
        f32 zz, xx, yy;                                                                                         \
        xx = (m)[0][i];                                                                                         \
        xx *= xx;                                                                                               \
        yy = (m)[1][i];                                                                                         \
        yy *= yy;                                                                                               \
        zz = (m)[2][i];                                                                                         \
        zz *= zz;                                                                                               \
        len = sqrtf(xx + yy + zz);                                                                              \
    }

/* The matrix of a joint's scale, rotation and translation. */
static inline void psMakeMtxSRT(Mtx mtx, Vec *scale, f32 *rot, Vec *translate) {
    HSD_MtxSRT(mtx, scale, rot, translate, NULL);
}

/* Rebuilds the joint's matrix; tmp and scl are work space. */
#define UPDATE_APPSRT(p, tmp, scl)                                                                          \
    {                                                                                                       \
        if ((p)->appsrt->status != 2) {                                                                     \
                          psMakeMtxSRT((p)->appsrt->mtx, &(p)->appsrt->scale, (p)->appsrt->rot, &(p)->appsrt->translate);     \
        }                                                                                                   \
        if ((p)->appsrt->status == 1) {                                                                     \
            (p)->appsrt->status = 2;                                                                        \
        }                                                                                                   \
        PSMTXConcat(viewMtx, (p)->appsrt->mtx, (p)->appsrt->mmtx);                                          \
        COLUMN_LENGTH((p)->appsrt->size_x, (p)->appsrt->mmtx, 0)                                            \
        COLUMN_LENGTH((p)->appsrt->size_y, (p)->appsrt->mmtx, 1)                                            \
        if ((p)->appsrt->billboard) {                                                                       \
            PSMTXIdentity(tmp);                                                                             \
            (tmp)[0][3] = (p)->appsrt->translate.x;                                                         \
            (tmp)[1][3] = (p)->appsrt->translate.y;                                                         \
            (tmp)[2][3] = (p)->appsrt->translate.z;                                                         \
            PSMTXConcat(viewMtx, tmp, tmp);                                                                 \
            HSD_MtxGetScale(tmp, &(scl));                                                                   \
            PSMTXScale((p)->appsrt->mmtx, (scl).x, (scl).y, (scl).z);                                       \
            (p)->appsrt->mmtx[0][3] = (tmp)[0][3];                                                          \
            (p)->appsrt->mmtx[1][3] = (tmp)[1][3];                                                          \
            (p)->appsrt->mmtx[2][3] = (tmp)[2][3];                                                          \
        }                                                                                                         \
    }

#define COLOR_RGB_NE(c0, c1) ((c0).r != (c1).r || (c0).g != (c1).g || (c0).b != (c1).b)
#define COLOR_NE(c0, c1) (COLOR_RGB_NE(c0, c1) || (c0).a != (c1).a)

static inline void setupChanColor(HSD_Particle *p) {
    GXColor prim;
    GXColor amb;
    GXColor mat;
    u8 *lobj;

    if (p->kind & 0x80000000) {
        getColorMatAmb(p, &mat, &amb);
        if (p->kind & 0x80) {
            prim.r = prim.g = prim.b = 0xFF;
        } else {
            getColorPrimEnv((u8 *) p, (u8 *) &prim, (u8 *) &mat);
            amb.r = (amb.r * prim.r) >> 8;
            amb.g = (amb.g * prim.g) >> 8;
            amb.b = (amb.b * prim.b) >> 8;
        }
        if (COLOR_RGB_NE(prim, psMatColor)) {
            psMatColor = prim;
            GXSetChanMatColor(0, prim);
        }
        lobj = HSD_LObjGetActiveByID(0x100);
        if (lobj != NULL) {
            HSD_MulColor(&amb, lobj + 0x10, &amb);
        } else {
            amb.r = amb.g = amb.b = 0;
        }
        if (COLOR_RGB_NE(amb, psAmbColor)) {
            psAmbColor = amb;
            GXSetChanAmbColor(0, amb);
        }
    }
}

static inline void setupTevColor(HSD_Particle *p) {
    GXColor prim;
    GXColor env;
    GXColor mat;
    GXColor amb;

    getColorPrimEnv((u8 *) p, (u8 *) &prim, (u8 *) &env);
    if ((p->kind & 0x80) || (!(p->kind & 0x80000000) && !(p->kind & 0x100000))) {
        if (COLOR_NE(psTevColor0, prim)) {
            psTevColor0 = prim;
            GXSetTevColor(1, prim);
        }
        if (p->kind & 0x80) {
            if (COLOR_NE(psTevColor1, env)) {
                psTevColor1 = env;
                GXSetTevColor(2, env);
            }
        } else if (psTevColor1.r != 0 || psTevColor1.g != 0 || psTevColor1.b != 0 || psTevColor1.a != 0) {
            psTevColor1.r = psTevColor1.g = psTevColor1.b = psTevColor1.a = 0;
            GXSetTevColor(2, psTevColor1);
        }
    }
    if (p->kind & 0x80000000) {
        getColorMatAmb(p, &mat, &amb);
        if (p->kind & 0x80) {
            if (COLOR_NE(psTevColor2, mat)) {
                psTevColor2 = mat;
                GXSetTevColor(3, mat);
            }
        } else {
            mat.a = (mat.a * prim.a) >> 8;
            if (COLOR_NE(psTevColor2, mat)) {
                psTevColor2 = mat;
                GXSetTevColor(3, mat);
            }
        }
    }
}

/* A point or a line, on a joint. */
static inline void dispPointAppSRT(HSD_Particle *p) {
    Mtx m;
    Vec scale;
    f32 lx, ly, lz;
          GXColor color;
      f32 x, y, z;
      f32 px, py, pz;
          f32 width;
      u8 size;
  


    setCurrentMtx(3);
          if (p->appsrt != NULL) {
          if (p->appsrt->frame != psFrame) {
              UPDATE_APPSRT(p, m, scale);
          }
          p->appsrt->frame = psFrame;
      }
    x = p->appsrt->mmtx[0][0] * p->pos.x + p->appsrt->mmtx[0][1] * p->pos.y + p->appsrt->mmtx[0][2] * p->pos.z + p->appsrt->mmtx[0][3];
    y = p->appsrt->mmtx[1][0] * p->pos.x + p->appsrt->mmtx[1][1] * p->pos.y + p->appsrt->mmtx[1][2] * p->pos.z + p->appsrt->mmtx[1][3];
    z = p->appsrt->mmtx[2][0] * p->pos.x + p->appsrt->mmtx[2][1] * p->pos.y + p->appsrt->mmtx[2][2] * p->pos.z + p->appsrt->mmtx[2][3];
    if (p->kind & 4) {
        calcTornadoLastPos((u8 *) p, &lx, &ly, &lz);
        px = p->appsrt->mmtx[0][0] * lx + p->appsrt->mmtx[0][1] * ly + p->appsrt->mmtx[0][2] * lz + p->appsrt->mmtx[0][3];
        py = p->appsrt->mmtx[1][0] * lx + p->appsrt->mmtx[1][1] * ly + p->appsrt->mmtx[1][2] * lz + p->appsrt->mmtx[1][3];
        pz = p->appsrt->mmtx[2][0] * lx + p->appsrt->mmtx[2][1] * ly + p->appsrt->mmtx[2][2] * lz + p->appsrt->mmtx[2][3];
    } else {
        px = p->appsrt->mmtx[0][0] * (p->pos.x - p->vel.x) + p->appsrt->mmtx[0][1] * (p->pos.y - p->vel.y) + p->appsrt->mmtx[0][2] * (p->pos.z - p->vel.z) + p->appsrt->mmtx[0][3];
        py = p->appsrt->mmtx[1][0] * (p->pos.x - p->vel.x) + p->appsrt->mmtx[1][1] * (p->pos.y - p->vel.y) + p->appsrt->mmtx[1][2] * (p->pos.z - p->vel.z) + p->appsrt->mmtx[1][3];
        pz = p->appsrt->mmtx[2][0] * (p->pos.x - p->vel.x) + p->appsrt->mmtx[2][1] * (p->pos.y - p->vel.y) + p->appsrt->mmtx[2][2] * (p->pos.z - p->vel.z) + p->appsrt->mmtx[2][3];
    }
    if (p->size > 42.5) {
        width = 255.0f;
    } else {
        width = 6.0f * p->size;
    }
    size = width;
    if (p->kind & 0x100000) {
                                        s32 lineWidth = size;
            if (psLineWidth != lineWidth) {
                psLineWidth = lineWidth;
                GXSetLineWidth(size, 5);
            }
            getVtxColor(p, &color);
          if (p->kind & 0x400) {
              setVtxDesc(2);
              GXBegin(0xA8, 2, 2);
          } else {
              setVtxDesc(3);
              GXBegin(0xA8, 3, 2);
          }
          GXPosition3f32(px, py, pz);
        GXColor4u8(color.r, color.g, color.b, color.a * p->trail);
        if (p->kind & 0x400) {
            GXTexCoord1x8(0);
        }
        GXPosition3f32(x, y, z);
        GXColor4u8(color.r, color.g, color.b, color.a);
        if (p->kind & 0x400) {
            GXTexCoord1x8(1);
        }
          } else {
                      s32 pointSize = size;
            if (psPointSize != pointSize) {
                psPointSize = pointSize;
                GXSetPointSize(size, 5);
          }
        if (p->kind & 0x400) {
            setVtxDesc(0);
            GXBegin(0xB8, 0, 1);
        } else {
            setVtxDesc(1);
            GXBegin(0xB8, 1, 1);
        }
        GXPosition3f32(x, y, z);
        if (p->kind & 0x400) {
            GXTexCoord1x8(1);
        }
    }
}

/* A point or a line. */
static inline void dispPoint(HSD_Particle *p) {
    if (p->kind & 0x100000) {
        f32 lx, ly, lz;
        GXColor color;
                  f32 size;
  
          setCurrentMtx(0);
          size = p->size > 42.5 ? 255.0f : 6.0f * p->size;
          setLineWidth(size);
        if (p->kind & 4) {
            calcTornadoLastPos((u8 *) p, &lx, &ly, &lz);
        } else {
            lx = p->pos.x - p->vel.x;
            ly = p->pos.y - p->vel.y;
            lz = p->pos.z - p->vel.z;
        }
        getVtxColor(p, &color);
        if (p->kind & 0x400) {
            setVtxDesc(2);
            GXBegin(0xA8, 2, 2);
        } else {
            setVtxDesc(3);
            GXBegin(0xA8, 3, 2);
        }
                  GXPosition3f32(lx, ly, lz);

        GXColor4u8(color.r, color.g, color.b, color.a * p->trail);
        if (p->kind & 0x400) {
            GXTexCoord1x8(0);
        }
        GXPosition3f32(p->pos.x, p->pos.y, p->pos.z);
        GXColor4u8(color.r, color.g, color.b, color.a);
        if (p->kind & 0x400) {
            GXTexCoord1x8(1);
        }
    } else {
        f32 size;

        setCurrentMtx(0);
        if (p->size > 42.5) {
            size = 255.0f;
        } else {
            size = 6.0f * p->size;
        }
        setPointSize(size);
        if (p->kind & 0x400) {
            setVtxDesc(0);
            GXBegin(0xB8, 0, 1);
        } else {
            setVtxDesc(1);
            GXBegin(0xB8, 1, 1);
        }
        GXPosition3f32(p->pos.x, p->pos.y, p->pos.z);
        if (p->kind & 0x400) {
            GXTexCoord1x8(1);
        }
    }
}

/* A textured quad or a form, on a joint. */
static inline void dispFormAppSRT(HSD_Particle *p, u32 *form) {
    Mtx m;
          Vec diff;

    Vec scale;
    f32 lx, ly, lz;
    f32 sx, sy;
    f32 ax, ay, bx, by;
          f32 angle;
      f32 x, y, z;
      f32 px, py, pz;
  
      if (p->appsrt->frame != psFrame) {
        UPDATE_APPSRT(p, m, scale);
        p->appsrt->frame = psFrame;
    }
          PSMTXCopy(p->appsrt->mmtx, m);
      x = m[0][0] * p->pos.x + m[0][1] * p->pos.y + m[0][2] * p->pos.z + m[0][3];
    y = m[1][0] * p->pos.x + m[1][1] * p->pos.y + m[1][2] * p->pos.z + m[1][3];
    z = m[2][0] * p->pos.x + m[2][1] * p->pos.y + m[2][2] * p->pos.z + m[2][3];
    if (p->kind & 4) {
        calcTornadoLastPos((u8 *) p, &lx, &ly, &lz);
                  px = m[0][0] * lx + m[0][1] * ly + m[0][2] * lz + m[0][3];
          py = m[1][0] * lx + m[1][1] * ly + m[1][2] * lz + m[1][3];
          pz = m[2][0] * lx + m[2][1] * ly + m[2][2] * lz + m[2][3];
      } else {
          px = m[0][0] * (p->pos.x - p->vel.x) + m[0][1] * (p->pos.y - p->vel.y) + m[0][2] * (p->pos.z - p->vel.z) + m[0][3];
          py = m[1][0] * (p->pos.x - p->vel.x) + m[1][1] * (p->pos.y - p->vel.y) + m[1][2] * (p->pos.z - p->vel.z) + m[1][3];
          pz = m[2][0] * (p->pos.x - p->vel.x) + m[2][1] * (p->pos.y - p->vel.y) + m[2][2] * (p->pos.z - p->vel.z) + m[2][3];
      }
    m[0][0] *= p->size;
    m[1][0] *= p->size;
    m[2][0] *= p->size;
    m[0][1] *= p->size;
    m[1][1] *= p->size;
    m[2][1] *= p->size;
    m[0][2] *= p->size;
    m[1][2] *= p->size;
    m[2][2] *= p->size;

        sx = p->appsrt->size_x * p->size;
    sy = p->appsrt->size_y * p->size;
    if (form == NULL) {
        ay = sy;
        by = -sy;
        ax = bx = sx;
    } else {
          ax = sx;
            by = -sy;
            bx = ay = 0.0f;
      }

    if ((p->kind & 0x100000) || (p->kind & 0x200000)) {
                  f32 dx, dy;
          Mtx pm; /* projection * mmtx */
          if (0.0f == projection[0]) {
                  f32 lx, ly, lz;
                f32 lw, w;
              if (p->kind & 4) {
                calcTornadoLastPos((u8 *) p, &lx, &ly, &lz);
            } else {
                lx = p->pos.x - p->vel.x;
                ly = p->pos.y - p->vel.y;
                lz = p->pos.z - p->vel.z;
            }
                pm[0][0] = projection[1] * p->appsrt->mmtx[0][0] + projection[2] * p->appsrt->mmtx[2][0];
              pm[0][1] = projection[1] * p->appsrt->mmtx[0][1] + projection[2] * p->appsrt->mmtx[2][1];
              pm[0][2] = projection[1] * p->appsrt->mmtx[0][2] + projection[2] * p->appsrt->mmtx[2][2];
              pm[0][3] = projection[1] * p->appsrt->mmtx[0][3] + projection[2] * p->appsrt->mmtx[2][3];
              pm[1][0] = projection[3] * p->appsrt->mmtx[1][0] + projection[4] * p->appsrt->mmtx[2][0];
              pm[1][1] = projection[3] * p->appsrt->mmtx[1][1] + projection[4] * p->appsrt->mmtx[2][1];
              pm[1][2] = projection[3] * p->appsrt->mmtx[1][2] + projection[4] * p->appsrt->mmtx[2][2];
                              pm[1][3] = projection[3] * p->appsrt->mmtx[1][3] + projection[4] * p->appsrt->mmtx[2][3];
                                  w = -1.0f / (p->appsrt->mmtx[2][0] * p->pos.x + p->appsrt->mmtx[2][1] * p->pos.y + p->appsrt->mmtx[2][2] * p->pos.z + p->appsrt->mmtx[2][3]);
                    lw = -1.0f / (p->appsrt->mmtx[2][0] * lx + p->appsrt->mmtx[2][1] * ly + p->appsrt->mmtx[2][2] * lz + p->appsrt->mmtx[2][3]);

                                  dx = w * (pm[0][0] * p->pos.x + pm[0][1] * p->pos.y + pm[0][2] * p->pos.z + pm[0][3]) - lw * (pm[0][0] * lx + pm[0][1] * ly + pm[0][2] * lz + pm[0][3]);
                  dy = w * (pm[1][0] * p->pos.x + pm[1][1] * p->pos.y + pm[1][2] * p->pos.z + pm[1][3]) - lw * (pm[1][0] * lx + pm[1][1] * ly + pm[1][2] * lz + pm[1][3]);
        } else {
            f32 lx, ly, lz;
                          pm[0][0] = projection[1] * p->appsrt->mmtx[0][0] + projection[2];
              pm[0][1] = projection[1] * p->appsrt->mmtx[0][1] + projection[2];
              pm[0][2] = projection[1] * p->appsrt->mmtx[0][2] + projection[2];
              pm[1][0] = projection[3] * p->appsrt->mmtx[1][0] + projection[4];
              pm[1][1] = projection[3] * p->appsrt->mmtx[1][1] + projection[4];
              pm[1][2] = projection[3] * p->appsrt->mmtx[1][2] + projection[4];
              if (p->kind & 4) {
                  calcTornadoLastPos((u8 *) p, &lx, &ly, &lz);
                  dx = pm[0][0] * (p->pos.x - lx) + pm[0][1] * (p->pos.y - ly) + pm[0][2] * (p->pos.z - lz);
                  dy = pm[1][0] * (p->pos.x - lx) + pm[1][1] * (p->pos.y - ly) + pm[1][2] * (p->pos.z - lz);
              } else {
                  dx = pm[0][0] * p->vel.x + pm[0][1] * p->vel.y + pm[0][2] * p->vel.z;
                  dy = pm[1][0] * p->vel.x + pm[1][1] * p->vel.y + pm[1][2] * p->vel.z;
              }
        }
        if (fabsf(dy) < 1.17549435e-38f) {
                          if (-dx >= 0.0f) {
                angle = 1.5707963705062866f;
            } else {
                angle = -1.5707963705062866f;
            }
        } else {
            angle = atan2(-dx, dy);
        }
        if (p->kind & 0x200000) {
            angle += p->rotate;
        }
    } else {
        angle = p->rotate;
    }

    if (fabsf(angle) > 0.01) {
        f32 c = cos(angle);
        f32 s = sin(angle);
                  Vec old;
          old.x = ax;
          old.y = ay;
          ax = c * old.x - s * old.y;
          ay = s * old.x + c * old.y;
          old.x = bx;
          old.y = by;
          bx = c * old.x - s * old.y;
          by = s * old.x + c * old.y;
    }

    setCurrentMtx(3);
    if (p->kind & 0x100000) {
        GXColor color;
        getVtxColor(p, &color);
        if (form == NULL) {
            if (p->kind & 0x400) {
                setVtxDesc(2);
                GXBegin(0x80, 2, 4);
            } else {
                setVtxDesc(3);
                GXBegin(0x80, 3, 4);
            }
            GXPosition3f32(-ax + px, -ay + py, pz);
            GXColor4u8(color.r, color.g, color.b, color.a * p->trail);
            if (p->kind & 0x400) {
                GXTexCoord1x8((p->kind >> 16) & 0xC);
            }
            GXPosition3f32(-bx + x, -by + y, z);
            GXColor4u8(color.r, color.g, color.b, color.a);
            if (p->kind & 0x400) {
                GXTexCoord1x8(((p->kind >> 16) & 0xC) + 1);
            }
            GXPosition3f32(ax + x, ay + y, z);
            GXColor4u8(color.r, color.g, color.b, color.a);
            if (p->kind & 0x400) {
                GXTexCoord1x8(((p->kind >> 16) & 0xC) + 2);
            }
            GXPosition3f32(bx + px, by + py, pz);
            GXColor4u8(color.r, color.g, color.b, color.a * p->trail);
            if (p->kind & 0x400) {
                GXTexCoord1x8(((p->kind >> 16) & 0xC) + 3);
            }
        } else {
            f32 fade = 255.0f * (1.0f - p->trail);
            f32 len = sqrtf(bx * bx + by * by);
                          f32 stretch;

            f32 *vtx;
            u32 n;
            if (fabsf(len) < 1.17549435e-38f) {
                return;
            }
                                        diff.x = x - px;
              diff.y = y - py;
              diff.z = z - pz;
              diff.x *= diff.x;
              diff.y *= diff.y;
              diff.z *= diff.z;
              stretch = sqrtf(diff.x + diff.y + diff.z) / len;
            if (stretch < 1.0f) {
                stretch = 1.0f;
            }
            bx *= stretch;
            by *= stretch;
            n = *form;
            vtx = (f32 *) (form + 1);
            while (n != 0) {
                s32 prim = ((u8 *) vtx)[0];
                s32 count = ((u8 *) vtx)[1];
                int j;
                vtx++;
                if (p->kind & 0x400) {
                    setVtxDesc(5);
                    GXBegin(prim, 5, count);
                } else {
                    setVtxDesc(3);
                    GXBegin(prim, 3, count);
                }
                for (j = 0; j < count; j++) {
                    f32 u, v, fx, fy;
                    f32 a;
                    s32 alpha;
                    u = vtx[0];
                    fx = 2.0f * (u - 0.5f);
                    if (p->kind & 0x40000) {
                        u = 1.0f - u;
                    }
                    v = vtx[1];
                    vtx += 2;
                    a = 255.0f - v * fade;
                    alpha = a;
                    if ((s32) a < 0) {
                        alpha = 0;
                    }
                    if (alpha > 0xFF) {
                        alpha = 0xFF;
                    }
                    fy = 2.0f * (v - 0.5f);
                    if (p->kind & 0x80000) {
                        v = 1.0f - v;
                    }
                    GXPosition3f32(ax * fx + x + bx * fy, ay * fx + y + by * fy, z);
                    GXColor4u8(color.r, color.g, color.b, alpha);
                    if (p->kind & 0x400) {
                        GXTexCoord2f32(u, v);
                    }
                }
                n--;
            }
        }
    } else if (form == NULL) {
        if (p->kind & 0x400) {
            setVtxDesc(0);
            GXBegin(0x80, 0, 4);
        } else {
            setVtxDesc(1);
            GXBegin(0x80, 1, 4);
        }
        GXPosition3f32(-ax + x, -ay + y, z);
        if (p->kind & 0x400) {
            GXTexCoord1x8((p->kind >> 16) & 0xC);
        }
        GXPosition3f32(-bx + x, -by + y, z);
        if (p->kind & 0x400) {
            GXTexCoord1x8(((p->kind >> 16) & 0xC) + 1);
        }
        GXPosition3f32(ax + x, ay + y, z);
        if (p->kind & 0x400) {
            GXTexCoord1x8(((p->kind >> 16) & 0xC) + 2);
        }
        GXPosition3f32(bx + x, by + y, z);
        if (p->kind & 0x400) {
            GXTexCoord1x8(((p->kind >> 16) & 0xC) + 3);
        }
    } else {
        u32 n = *form;
        f32 *vtx = (f32 *) (form + 1);
        while (n != 0) {
            s32 prim = ((u8 *) vtx)[0];
            s32 count = ((u8 *) vtx)[1];
            int j;
            vtx++;
            if (p->kind & 0x400) {
                setVtxDesc(4);
                GXBegin(prim, 4, count);
            } else {
                setVtxDesc(1);
                GXBegin(prim, 1, count);
            }
            for (j = 0; j < count; j++) {
                f32 u, v, fx, fy;
                u = vtx[0];
                fx = 2.0f * (u - 0.5f);
                if (p->kind & 0x40000) {
                    u = 1.0f - u;
                }
                v = vtx[1];
                vtx += 2;
                fy = 2.0f * (v - 0.5f);
                if (p->kind & 0x80000) {
                    v = 1.0f - v;
                }
                GXPosition3f32(ax * fx + x + bx * fy, ay * fx + y + by * fy, z);
                if (p->kind & 0x400) {
                    GXTexCoord2f32(u, v);
                }
            }
            n--;
        }
    }
}

/* A textured quad or a form facing the camera. */
static inline void dispForm(HSD_Particle *p, u32 *form) {
    f32 ax, ay, az, bx, by, bz;
    f32 angle;
    f32 x, y, z;

    x = p->pos.x;
    y = p->pos.y;
    z = p->pos.z;
    if (form != NULL) {
        ax = viewInv[0][0] * p->size;
                  bx = -viewInv[0][1] * p->size;
        ay = viewInv[1][0] * p->size;
          by = -viewInv[1][1] * p->size;
        az = viewInv[2][0] * p->size;
          bz = -viewInv[2][1] * p->size;
    } else {
        ax = lbl_80200094 * p->size;
        bx = lbl_80200098 * p->size;
        ay = lbl_8020009C * p->size;
        by = lbl_802000A0 * p->size;
        az = lbl_802000A4 * p->size;
        bz = lbl_802000A8 * p->size;
    }

    if ((p->kind & 0x100000) || (p->kind & 0x200000)) {
                  f32 dx, dy;
          if (0.0f == projection[0]) {
                          f32 lx, ly, lz;
            f32 lw, w;
            if (p->kind & 4) {
                calcTornadoLastPos((u8 *) p, &lx, &ly, &lz);
            } else {
                lx = p->pos.x - p->vel.x;
                ly = p->pos.y - p->vel.y;
                lz = p->pos.z - p->vel.z;
            }
                                        w = -1.0f / (viewMtx[2][0] * p->pos.x + viewMtx[2][1] * p->pos.y + viewMtx[2][2] * p->pos.z + viewMtx[2][3]);
              lw = -1.0f / (viewMtx[2][0] * lx + viewMtx[2][1] * ly + viewMtx[2][2] * lz + viewMtx[2][3]);
                            dx = w * (projView[0][0] * p->pos.x + projView[0][1] * p->pos.y + projView[0][2] * p->pos.z + projView[0][3]) - lw * (projView[0][0] * lx + projView[0][1] * ly + projView[0][2] * lz + projView[0][3]);
                dy = w * (projView[1][0] * p->pos.x + projView[1][1] * p->pos.y + projView[1][2] * p->pos.z + projView[1][3]) - lw * (projView[1][0] * lx + projView[1][1] * ly + projView[1][2] * lz + projView[1][3]);




        } else if (p->kind & 4) {
            f32 lx, ly, lz;
            calcTornadoLastPos((u8 *) p, &lx, &ly, &lz);
            dx = projView[0][0] * (p->pos.x - lx) + projView[0][1] * (p->pos.y - ly) + projView[0][2] * (p->pos.z - lz);
            dy = projView[1][0] * (p->pos.x - lx) + projView[1][1] * (p->pos.y - ly) + projView[1][2] * (p->pos.z - lz);
        } else {
            dx = projView[0][0] * p->vel.x + projView[0][1] * p->vel.y + projView[0][2] * p->vel.z;
            dy = projView[1][0] * p->vel.x + projView[1][1] * p->vel.y + projView[1][2] * p->vel.z;
        }
        if (fabsf(dy) < 1.17549435e-38f) {
            if (dx >= 0.0f) {
                angle = 1.5707963705062866f;
            } else {
                angle = -1.5707963705062866f;
            }
        } else {
            angle = atan2(dx, dy);
        }
        if (p->kind & 0x200000) {
            angle += p->rotate;
        }
    } else {
        angle = p->rotate;
    }

    if (fabsf(angle) > 0.01) {
        Mtx rot;
        Vec axis;
                          Vec a;
            Vec b;
            axis.x = ay * bz - az * by;
            axis.y = az * bx - ax * bz;
            axis.z = ax * by - ay * bx;
            PSMTXRotAxisRad(rot, &axis, angle);
            a.x = ax;
            a.y = ay;
            a.z = az;
            b.x = bx;
            b.y = by;
            b.z = bz;
            bx = rot[0][0] * b.x + rot[0][1] * b.y + rot[0][2] * b.z;
            by = rot[1][0] * b.x + rot[1][1] * b.y + rot[1][2] * b.z;
            bz = rot[2][0] * b.x + rot[2][1] * b.y + rot[2][2] * b.z;
            ax = rot[0][0] * a.x + rot[0][1] * a.y + rot[0][2] * a.z;
            ay = rot[1][0] * a.x + rot[1][1] * a.y + rot[1][2] * a.z;
            az = rot[2][0] * a.x + rot[2][1] * a.y + rot[2][2] * a.z;


    }

    setCurrentMtx(0);
    if (p->kind & 0x100000) {
        GXColor color;
        f32 lx, ly, lz;
        if (p->kind & 4) {
            calcTornadoLastPos((u8 *) p, &lx, &ly, &lz);
        } else {
            lx = x - p->vel.x;
            ly = y - p->vel.y;
            lz = z - p->vel.z;
        }
        getVtxColor(p, &color);
        if (form == NULL) {
            if (p->kind & 0x400) {
                setVtxDesc(2);
                GXBegin(0x80, 2, 4);
            } else {
                setVtxDesc(3);
                GXBegin(0x80, 3, 4);
            }
            GXPosition3f32(lx - ax, ly - ay, lz - az);
            GXColor4u8(color.r, color.g, color.b, color.a * p->trail);
            if (p->kind & 0x400) {
                GXTexCoord1x8((p->kind >> 16) & 0xC);
            }
            GXPosition3f32(x - bx, y - by, z - bz);
            GXColor4u8(color.r, color.g, color.b, color.a);
            if (p->kind & 0x400) {
                GXTexCoord1x8(((p->kind >> 16) & 0xC) + 1);
            }
            GXPosition3f32(x + ax, y + ay, z + az);
            GXColor4u8(color.r, color.g, color.b, color.a);
            if (p->kind & 0x400) {
                GXTexCoord1x8(((p->kind >> 16) & 0xC) + 2);
            }
            GXPosition3f32(lx + bx, ly + by, lz + bz);
            GXColor4u8(color.r, color.g, color.b, color.a * p->trail);
            if (p->kind & 0x400) {
                GXTexCoord1x8(((p->kind >> 16) & 0xC) + 3);
            }
        } else {
            f32 fade = 255.0f * (1.0f - p->trail);
            f32 len = sqrtf(bx * bx + by * by + bz * bz);
                                                          f32 *vtx;
                u32 n;
                if (fabsf(len) < 1.17549435e-38f) {
                    return;
                }
                {
                    Vec diff;

                    diff.x = x - lx;
                    diff.y = y - ly;
                    diff.z = z - lz;
                    diff.x *= diff.x;
                    diff.y *= diff.y;
                    diff.z *= diff.z;
                    len = sqrtf(diff.x + diff.y + diff.z) / len;
                }
              if (len < 1.0f) {
                  len = 1.0f;
              }
              bx *= len;
              by *= len;
              bz *= len;
            n = *form;
            vtx = (f32 *) (form + 1);
            while (n != 0) {
                s32 prim = ((u8 *) vtx)[0];
                s32 count = ((u8 *) vtx)[1];
                int j;
                vtx++;
                if (p->kind & 0x400) {
                    setVtxDesc(5);
                    GXBegin(prim, 5, count);
                } else {
                    setVtxDesc(3);
                    GXBegin(prim, 3, count);
                }
                for (j = 0; j < count; j++) {
                    f32 u, v, fx, fy;
                                          f32 a;
                      s32 alpha;
                      u = vtx[0];
                      fx = 2.0f * (u - 0.5f);
                      if (p->kind & 0x40000) {
                          u = 1.0f - u;
                      }
                      v = vtx[1];
                      vtx += 2;
                      a = 255.0f - v * fade;
                      alpha = a;
                      if ((s32) a < 0) {
                          alpha = 0;
                      }
                      if (alpha > 0xFF) {
                          alpha = 0xFF;
                      }
                      fy = 2.0f * (v - 0.5f);
                      if (p->kind & 0x80000) {
                          v = 1.0f - v;
                      }
                                            GXPosition3f32(ax * fx + x + bx * fy, ay * fx + y + by * fy, az * fx + z + bz * fy);
                      GXColor4u8(color.r, color.g, color.b, alpha);
                    if (p->kind & 0x400) {
                        GXTexCoord2f32(u, v);
                    }
                }
                n--;
            }
        }
    } else if (form == NULL) {
        if (p->kind & 0x400) {
            setVtxDesc(0);
            GXBegin(0x80, 0, 4);
        } else {
            setVtxDesc(1);
            GXBegin(0x80, 1, 4);
        }
                  GXPosition3f32(x - ax, y - ay, z - az);
          if (p->kind & 0x400) {
              GXTexCoord1x8((p->kind >> 16) & 0xC);
          }
          GXPosition3f32(x - bx, y - by, z - bz);
        if (p->kind & 0x400) {
            GXTexCoord1x8(((p->kind >> 16) & 0xC) + 1);
        }
        GXPosition3f32(x + ax, y + ay, z + az);
        if (p->kind & 0x400) {
            GXTexCoord1x8(((p->kind >> 16) & 0xC) + 2);
        }
        GXPosition3f32(x + bx, y + by, z + bz);
        if (p->kind & 0x400) {
            GXTexCoord1x8(((p->kind >> 16) & 0xC) + 3);
        }
    } else {
        u32 n = *form;
        f32 *vtx = (f32 *) (form + 1);
        while (n != 0) {
            s32 prim = ((u8 *) vtx)[0];
            s32 count = ((u8 *) vtx)[1];
            int j;
            vtx++;
            if (p->kind & 0x400) {
                setVtxDesc(4);
                GXBegin(prim, 4, count);
            } else {
                setVtxDesc(1);
                GXBegin(prim, 1, count);
            }
            for (j = 0; j < count; j++) {
                f32 u, v, fx, fy;
                u = vtx[0];
                fx = 2.0f * (u - 0.5f);
                if (p->kind & 0x40000) {
                    u = 1.0f - u;
                }
                v = vtx[1];
                vtx += 2;
                fy = 2.0f * (v - 0.5f);
                if (p->kind & 0x80000) {
                    v = 1.0f - v;
                }
                GXPosition3f32(ax * fx + x + bx * fy, ay * fx + y + by * fy, az * fx + z + bz * fy);
                                  if (p->kind & 0x400) {
                      GXTexCoord2f32(u, v);
                  }
              }
                                                              n--;
              }
          }
      }
      
void psDispParticles(int arg0, unsigned int arg1) {
    HSD_psTexObj tex;
    HSD_Particle *head;
    HSD_Particle *tail;
    s32 i;
    HSD_Particle *p;
    s32 aCmpMode = 0;
    s32 interp = 0;
    void *lastImage;
    u32 lastKind;
    s32 lastZMode;
    u32 lastFlip;
    u8 aCmpParam1 = 0;
    u8 aCmpParam2 = 0xFF;
    s32 first = 1;
    void *lastTlut;

    if (arg1 == 0) {
        if (psFrame < 0xFF) {
            psFrame++;
        } else {
            psFrame = 1;
        }
        return;
    }

    for (i = 0; i < 16; i++) {
        if (!(arg0 & (1 << i))) {
            continue;
        }
        particleSort(i, &head, &tail);
        switch (arg1) {
        case 1:
            p = head;
            break;
        case 2:
            p = tail;
            break;
        default:
            continue;
        }

        while (p != NULL) {
            u32 *form;

            if (arg1 == 1 && !(p->kind & 8)) {
                break;
            }
            if (p->size < 1.1920929e-07f) {
                goto next;
            }

            if (first) {
                MtxCopy identity;

                psPointSize = -1;
                psLineWidth = -1;
                lastImage = NULL;
                lastTlut = NULL;
                psLightMode = -1;
                psSetupTevInvalidState();
                lastFlip = -1;
                lastKind &= ~0x01000000;
                lastZMode = -1;
                HSD_FogSet(NULL);

                psMatColor.r = psMatColor.g = psMatColor.b = 0xFF;
                psAmbColor.r = psAmbColor.g = psAmbColor.b = 0xFF;
                psMatColor.a = psAmbColor.a = 0xFF;
                GXSetChanMatColor(4, psMatColor);
                GXSetChanAmbColor(4, psAmbColor);
                psSetupTevInvalidState();
                psSetupTevCommon();
                psTevColor0.r = 0xFF;
                psTevColor0.g = 0xFF;
                psTevColor0.b = 0xFF;
                psTevColor0.a = 0xFF;
                psTevColor1.r = 0;
                psTevColor1.g = 0;
                psTevColor1.b = 0;
                psTevColor1.a = 0;
                psTevColor2.r = 0xFF;
                psTevColor2.g = 0xFF;
                psTevColor2.b = 0xFF;
                psTevColor2.a = 0xFF;
                GXSetTevColor(1, psTevColor0);
                GXSetTevColor(2, psTevColor1);
                GXSetTevColor(3, psTevColor2);
                psBlendMode = -1;
                GXSetZCompLoc(0);

                HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), viewMtx);
                PSMTXInverse(viewMtx, viewInv);
                GXGetProjectionv(projection);
                if (0.0f == projection[0]) {
                    projView[0][0] = projection[1] * viewMtx[0][0] + projection[2] * viewMtx[2][0];
                    projView[0][1] = projection[1] * viewMtx[0][1] + projection[2] * viewMtx[2][1];
                    projView[0][2] = projection[1] * viewMtx[0][2] + projection[2] * viewMtx[2][2];
                    projView[0][3] = projection[1] * viewMtx[0][3] + projection[2] * viewMtx[2][3];
                    projView[1][0] = projection[3] * viewMtx[1][0] + projection[4] * viewMtx[2][0];
                    projView[1][1] = projection[3] * viewMtx[1][1] + projection[4] * viewMtx[2][1];
                    projView[1][2] = projection[3] * viewMtx[1][2] + projection[4] * viewMtx[2][2];
                    projView[1][3] = projection[3] * viewMtx[1][3] + projection[4] * viewMtx[2][3];
                } else {
                    projView[0][0] = projection[1] * viewMtx[0][0] + projection[2];
                    projView[0][1] = projection[1] * viewMtx[0][1] + projection[2];
                    projView[0][2] = projection[1] * viewMtx[0][2] + projection[2];
                    projView[0][3] = projection[1] * viewMtx[0][3] + projection[2];
                    projView[1][0] = projection[3] * viewMtx[1][0] + projection[4];
                    projView[1][1] = projection[3] * viewMtx[1][1] + projection[4];
                    projView[1][2] = projection[3] * viewMtx[1][2] + projection[4];
                    projView[1][3] = projection[3] * viewMtx[1][3] + projection[4];
                }
                lbl_80200094 = viewInv[0][0] + viewInv[0][1];
                lbl_80200098 = viewInv[0][0] - viewInv[0][1];
                lbl_8020009C = viewInv[1][0] + viewInv[1][1];
                lbl_802000A0 = viewInv[1][0] - viewInv[1][1];
                lbl_802000A4 = viewInv[2][0] + viewInv[2][1];
                lbl_802000A8 = viewInv[2][0] - viewInv[2][1];

                GXLoadPosMtxImm(viewMtx, 0);
                identity = lbl_8017B3B8;
                GXLoadPosMtxImm(identity.m, 3);
                psCurrentMtx = 3;
                setCurrentMtx(0);
                GXEnableTexOffsets(0, 1, 1);
                GXSetCullMode(2);
                GXSetArray(0xD, texCoords, 2);
                GXSetVtxAttrFmt(0, 9, 1, 4, 0);
                GXSetVtxAttrFmt(0, 0xD, 1, 0, 0);
                GXSetVtxAttrFmt(1, 9, 1, 4, 0);
                GXSetVtxAttrFmt(2, 9, 1, 4, 0);
                GXSetVtxAttrFmt(2, 0xB, 1, 5, 0);
                GXSetVtxAttrFmt(2, 0xD, 1, 0, 0);
                GXSetVtxAttrFmt(3, 9, 1, 4, 0);
                GXSetVtxAttrFmt(3, 0xB, 1, 5, 0);
                GXSetVtxAttrFmt(4, 9, 1, 4, 0);
                GXSetVtxAttrFmt(4, 0xD, 1, 4, 0);
                GXSetVtxAttrFmt(5, 9, 1, 4, 0);
                GXSetVtxAttrFmt(5, 0xB, 1, 5, 0);
                GXSetVtxAttrFmt(5, 0xD, 1, 4, 0);
                first = 0;
            }

            {
                s32 blend = (p->kind >> 22) & 3;
                if (psBlendMode != blend) {
                    psBlendMode = blend;
                    switch (blend) {
                    case 0:
                        GXSetBlendMode(1, 4, 5, 0);
                        break;
                    case 1:
                        GXSetBlendMode(1, 4, 1, 0);
                        break;
                    default:
                        OSReport("Particle:setBlendMode:Unknown mode\n");
                        break;
                    }
                }
            }

            {
                u8 param1;
                u8 param2;
                if (p->aCmpCount != 0) {
                    s32 t = (p->aCmpRemain << 16) / p->aCmpCount;
                    param1 = ((p->aCmpParam1Target << 16) + t * (p->aCmpParam1 - p->aCmpParam1Target)) >> 16;
                    param2 = ((p->aCmpParam2Target << 16) + t * (p->aCmpParam2 - p->aCmpParam2Target)) >> 16;
                } else {
                    param1 = p->aCmpParam1;
                    param2 = p->aCmpParam2;
                }
                if (aCmpMode != p->aCmpMode || aCmpParam1 != param1 || aCmpParam2 != param2) {
                    aCmpMode = p->aCmpMode;
                    aCmpParam1 = param1;
                    aCmpParam2 = param2;
                    GXSetAlphaCompare((aCmpMode >> 3) & 7, aCmpParam1, (aCmpMode >> 6) & 3, aCmpMode & 7, aCmpParam2);
                }
            }

            psSetupTev(p);

            {
                u32 lighting = p->kind & 0x80100000;
                if (lighting != psLightMode) {
                    psLightMode = lighting;
                    GXSetNumChans(1);
                    switch (psLightMode) {
                    case 0x100000:
                        GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
                        break;
                    case 0x80000000:
                        GXSetChanCtrl(0, 1, 0, 0, HSD_LObjGetLightMaskDiffuse(), 0, HSD_LObjGetLightMaskAttnFunc() ? 1 : 2);
                        GXSetChanCtrl(2, 0, 0, 0, 0, 0, 2);
                        break;
                    case 0x80100000:
                        GXSetChanCtrl(0, 1, 0, 0, HSD_LObjGetLightMaskDiffuse(), 0, HSD_LObjGetLightMaskAttnFunc() ? 1 : 2);
                        GXSetChanCtrl(2, 0, 1, 1, 0, 0, 2);
                        break;
                    default:
                        GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
                        break;
                    }
                }
            }

            setupChanColor(p);
            setupTevColor(p);

            if ((p->kind & 8) != lastZMode) {
                lastZMode = p->kind & 8;
                if (lastZMode) {
                    GXSetZMode(1, 3, 1);
                } else {
                    GXSetZMode(1, 3, 0);
                }
            }

            if ((p->kind ^ lastKind) & 0x01000000) {
                if (p->kind & 0x01000000) {
                    HSD_FogSet(psFog);
                } else {
                    HSD_FogSet(NULL);
                }
            }

            {
                HSD_psFormGroup **bank = psFormBanks[p->bank];
                if (bank != NULL && bank[p->texGroup] != NULL && bank[p->texGroup]->formTable != NULL) {
                    u32 poseNum = p->poseNum;
                    form = bank[p->texGroup]->formTable[poseNum];
                } else {
                    form = NULL;
                }
            }

            if (p->kind & 0x400) {
                f32 scaleS;
                f32 scaleT;
                s32 wrapS;
                GXTlutObj tlutobj;
                HSD_psTexGroup **bank;
                HSD_psTexGroup *group;
                void **images;
                void **palettes;
                void *image;
                u32 poseNum;
                s32 fmt;
                u32 width;
                u32 height;
                s32 wrapT;

                if (p->kind & 0x20) {
                    scaleS = 2.0f;
                    wrapS = 2;
                } else {
                    scaleS = 1.0f;
                    wrapS = 0;
                }
                if (p->kind & 0x40) {
                    scaleT = 2.0f;
                    wrapT = 2;
                } else {
                    scaleT = 1.0f;
                    wrapT = 0;
                }
                if ((p->kind & 0x60) != lastFlip) {
                    Mtx texmtx;
                    lastFlip = p->kind & 0x60;
                    lastImage = NULL;
                    PSMTXScale(texmtx, scaleS, scaleT, 1.0f);
                    if (p->kind & 0x40) {
                        texmtx[1][3] = 1.0f;
                    }
                    GXLoadTexMtxImm(texmtx, 0x1E, 1);
                    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
                }

                bank = psTexBanks[p->bank];
                group = bank[p->texGroup];
                if (group != NULL) {
                    fmt = group->fmt;
                    width = group->width;
                    height = group->height;
                    images = group->texTable;
                } else {
                    width = height = fmt = 0;
                    images = NULL;
                }
                if (images != NULL) {
                    poseNum = p->poseNum;
                    image = images[poseNum];
                } else {
                    image = NULL;
                }

                if ((fmt == 8 || fmt == 9) && images != NULL && (palettes = images + group->num) != NULL) {
                    void *palette;
                    if (p->palNum != 0xFF) {
                        palette = palettes[p->palNum];
                    } else if (!(p->kind & 0x10)) {
                        palette = palettes[p->poseNum];
                    } else {
                        palette = palettes[0];
                    }
                    if (palette != lastTlut) {
                        tex.tlut.fmt = group->tlutfmt;
                        tex.tlut.tlut_name = 0;
                        tex.tlut.n_entries = fmt == 8 ? 0x10 : 0x100;
                        GXInitTlutObj(&tlutobj, palette, tex.tlut.fmt, tex.tlut.n_entries);
                        GXLoadTlut(&tlutobj, tex.tlut.tlut_name);
                    }
                    lastImage = NULL;
                }

                if (lastImage != image && image != NULL) {
                    lastImage = image;
                    switch (fmt) {
                    case 8:
                    case 9:
                        GXInitTexObjCI(&tex.obj, image, width, height, fmt, wrapS, wrapT, 0, 0);
                        break;
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 0xE:
                        GXInitTexObj(&tex.obj, image, width, height, fmt, wrapS, wrapT, 0);
                        break;
                    default:
                        __assert("psdisp.c", 0x7C0, "0");
                        break;
                    }
                    interp = p->kind & 0x200;
                    GXInitTexObjLOD(&tex.obj, interp ? 0 : 1, interp ? 0 : 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
                    GXLoadTexObj(&tex.obj, 0);
                }
                if (interp != (p->kind & 0x200)) {
                    interp = p->kind & 0x200;
                    GXInitTexObjLOD(&tex.obj, interp ? 0 : 1, interp ? 0 : 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
                    GXLoadTexObj(&tex.obj, 0);
                }
            }

            if (p->kind & 0x40000000) {
                if (p->appsrt != NULL) {
                    dispPointAppSRT(p);
                } else {
                    dispPoint(p);
                }
            } else if (p->appsrt != NULL) {
                dispFormAppSRT(p, form);
            } else {
                dispForm(p, form);
            }
next:
            lastKind = p->kind;
            p = p->next;
        }
    }

    if (first == 0) {
        HSD_StateInvalidate(-1);
    }
}
