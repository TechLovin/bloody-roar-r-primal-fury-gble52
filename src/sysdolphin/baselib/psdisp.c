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
        if (COLOR_RGB_NE(prim, lbl_802000B4)) {
            GXSetChanMatColor(0, lbl_802000B4 = prim);
        }
        lobj = HSD_LObjGetActiveByID(0x100);
        if (lobj != NULL) {
            HSD_MulColor(&amb, lobj + 0x10, &amb);
        } else {
            amb.r = amb.g = amb.b = 0;
        }
        if (COLOR_RGB_NE(amb, lbl_802000B8)) {
            GXSetChanAmbColor(0, lbl_802000B8 = amb);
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
        if (COLOR_NE(lbl_802000BC, prim)) {
            GXSetTevColor(1, lbl_802000BC = prim);
        }
        if (p->kind & 0x80) {
            if (COLOR_NE(lbl_802000C0, env)) {
                GXSetTevColor(2, lbl_802000C0 = env);
            }
        } else if (lbl_802000C0.r != 0 || lbl_802000C0.g != 0 || lbl_802000C0.b != 0 || lbl_802000C0.a != 0) {
            lbl_802000C0.r = lbl_802000C0.g = lbl_802000C0.b = lbl_802000C0.a = 0;
            GXSetTevColor(2, lbl_802000C0);
        }
    }
    if (p->kind & 0x80000000) {
        getColorMatAmb(p, &mat, &amb);
        if (p->kind & 0x80) {
            if (COLOR_NE(lbl_802000C4, mat)) {
                GXSetTevColor(3, lbl_802000C4 = mat);
            }
        } else {
            mat.a = (mat.a * prim.a) >> 8;
            if (COLOR_NE(lbl_802000C4, mat)) {
                GXSetTevColor(3, lbl_802000C4 = mat);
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
    u8 size;

    setCurrentMtx(3);
    updateAppSRT(p, m, &scale);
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
    size = p->size > 42.5 ? 255.0f : 6.0f * p->size;
    if (p->kind & 0x100000) {
        if (lbl_80200090 != size) {
            lbl_80200090 = size;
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
        if (lbl_8020008C != size) {
            lbl_8020008C = size;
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
    f32 lx, ly, lz;
    GXColor color;
    f32 size;

    if (p->kind & 0x100000) {
        setCurrentMtx(0);
        size = p->size > 42.5 ? 255.0f : 6.0f * p->size;
        if (lbl_80200090 != (u8) size) {
            lbl_80200090 = (u8) size;
            GXSetLineWidth(size, 5);
        }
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
        setCurrentMtx(0);
        size = p->size > 42.5 ? 255.0f : 6.0f * p->size;
        if (lbl_8020008C != (u8) size) {
            lbl_8020008C = (u8) size;
            GXSetPointSize(size, 5);
        }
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
    Vec scale;
    f32 lx, ly, lz;
    f32 x, y, z;
    f32 px, py, pz;
    f32 ax, ay, bx, by;
    f32 sy;
    f32 angle;

    updateAppSRT(p, m, &scale);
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

    bx = p->appsrt->size_x * p->size;
    sy = p->appsrt->size_y * p->size;
    if (form == NULL) {
        ax = bx;
        ay = sy;
        by = -sy;
    } else {
        ax = bx;
        ay = 0.0f;
        bx = 0.0f;
        by = -sy;
    }

    if ((p->kind & 0x100000) || (p->kind & 0x200000)) {
        f32 dx, dy;
        if (0.0f == lbl_801FCC98.proj[0]) {
            f32 lx, ly, lz;
            f32 w, lw;
            f32 m00, m01, m02, m03, m10, m11, m12, m13;
            if (p->kind & 4) {
                calcTornadoLastPos((u8 *) p, &lx, &ly, &lz);
            } else {
                lx = p->pos.x - p->vel.x;
                ly = p->pos.y - p->vel.y;
                lz = p->pos.z - p->vel.z;
            }
            lw = -1.0f / (p->appsrt->mmtx[2][0] * lx + p->appsrt->mmtx[2][1] * ly + p->appsrt->mmtx[2][2] * lz + p->appsrt->mmtx[2][3]);
            w = -1.0f / (p->appsrt->mmtx[2][0] * p->pos.x + p->appsrt->mmtx[2][1] * p->pos.y + p->appsrt->mmtx[2][2] * p->pos.z + p->appsrt->mmtx[2][3]);
            m00 = lbl_801FCC98.proj[1] * p->appsrt->mmtx[0][0] + lbl_801FCC98.proj[2] * p->appsrt->mmtx[2][0];
            m01 = lbl_801FCC98.proj[1] * p->appsrt->mmtx[0][1] + lbl_801FCC98.proj[2] * p->appsrt->mmtx[2][1];
            m02 = lbl_801FCC98.proj[1] * p->appsrt->mmtx[0][2] + lbl_801FCC98.proj[2] * p->appsrt->mmtx[2][2];
            m03 = lbl_801FCC98.proj[1] * p->appsrt->mmtx[0][3] + lbl_801FCC98.proj[2] * p->appsrt->mmtx[2][3];
            m10 = lbl_801FCC98.proj[3] * p->appsrt->mmtx[1][0] + lbl_801FCC98.proj[4] * p->appsrt->mmtx[2][0];
            m11 = lbl_801FCC98.proj[3] * p->appsrt->mmtx[1][1] + lbl_801FCC98.proj[4] * p->appsrt->mmtx[2][1];
            m12 = lbl_801FCC98.proj[3] * p->appsrt->mmtx[1][2] + lbl_801FCC98.proj[4] * p->appsrt->mmtx[2][2];
            m13 = lbl_801FCC98.proj[3] * p->appsrt->mmtx[1][3] + lbl_801FCC98.proj[4] * p->appsrt->mmtx[2][3];
            dx = w * (m00 * p->pos.x + m01 * p->pos.y + m02 * p->pos.z + m03) - lw * (m00 * lx + m01 * ly + m02 * lz + m03);
            dy = w * (m10 * p->pos.x + m11 * p->pos.y + m12 * p->pos.z + m13) - lw * (m10 * lx + m11 * ly + m12 * lz + m13);
        } else {
            f32 lx, ly, lz;
            f32 m00, m01, m02, m10, m11, m12;
            m00 = lbl_801FCC98.proj[1] * p->appsrt->mmtx[0][0] + lbl_801FCC98.proj[2];
            m01 = lbl_801FCC98.proj[1] * p->appsrt->mmtx[0][1] + lbl_801FCC98.proj[2];
            m02 = lbl_801FCC98.proj[1] * p->appsrt->mmtx[0][2] + lbl_801FCC98.proj[2];
            m10 = lbl_801FCC98.proj[3] * p->appsrt->mmtx[1][0] + lbl_801FCC98.proj[4];
            m11 = lbl_801FCC98.proj[3] * p->appsrt->mmtx[1][1] + lbl_801FCC98.proj[4];
            m12 = lbl_801FCC98.proj[3] * p->appsrt->mmtx[1][2] + lbl_801FCC98.proj[4];
            if (p->kind & 4) {
                calcTornadoLastPos((u8 *) p, &lx, &ly, &lz);
                dx = m00 * (p->pos.x - lx) + m01 * (p->pos.y - ly) + m02 * (p->pos.z - lz);
                dy = m10 * (p->pos.x - lx) + m11 * (p->pos.y - ly) + m12 * (p->pos.z - lz);
            } else {
                dx = m00 * p->vel.x + m01 * p->vel.y + m02 * p->vel.z;
                dy = m10 * p->vel.x + m11 * p->vel.y + m12 * p->vel.z;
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
        f32 t;
        t = ax;
        ax = c * ax - s * ay;
        ay = s * t + c * ay;
        t = bx;
        bx = c * bx - s * by;
        by = s * t + c * by;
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
            stretch = vecLength(x - px, y - py, z - pz) / len;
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
                    s32 alpha;
                    u = vtx[0];
                    fx = 2.0f * (u - 0.5f);
                    if (p->kind & 0x40000) {
                        u = 1.0f - u;
                    }
                    v = vtx[1];
                    alpha = 255.0f - v * fade;
                    if (alpha < 0) {
                        alpha = 0;
                    }
                    if (alpha > 0xFF) {
                        alpha = 0xFF;
                    }
                    fy = 2.0f * (v - 0.5f);
                    if (p->kind & 0x80000) {
                        v = 1.0f - v;
                    }
                    vtx += 2;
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
                fy = 2.0f * (v - 0.5f);
                if (p->kind & 0x80000) {
                    v = 1.0f - v;
                }
                vtx += 2;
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
    f32 x, y, z;
    f32 ax, ay, az, bx, by, bz;
    f32 angle;

    x = p->pos.x;
    y = p->pos.y;
    z = p->pos.z;
    if (form != NULL) {
        ax = lbl_801FCC98.inv[0][0] * p->size;
        ay = lbl_801FCC98.inv[1][0] * p->size;
        az = lbl_801FCC98.inv[2][0] * p->size;
        bx = -lbl_801FCC98.inv[0][1] * p->size;
        by = -lbl_801FCC98.inv[1][1] * p->size;
        bz = -lbl_801FCC98.inv[2][1] * p->size;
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
        if (0.0f == lbl_801FCC98.proj[0]) {
            f32 lx, ly, lz;
            f32 w, lw;
            if (p->kind & 4) {
                calcTornadoLastPos((u8 *) p, &lx, &ly, &lz);
            } else {
                lx = p->pos.x - p->vel.x;
                ly = p->pos.y - p->vel.y;
                lz = p->pos.z - p->vel.z;
            }
            w = -1.0f / (lbl_801FCC98.view[2][0] * p->pos.x + lbl_801FCC98.view[2][1] * p->pos.y + lbl_801FCC98.view[2][2] * p->pos.z + lbl_801FCC98.view[2][3]);
            lw = -1.0f / (lbl_801FCC98.view[2][0] * lx + lbl_801FCC98.view[2][1] * ly + lbl_801FCC98.view[2][2] * lz + lbl_801FCC98.view[2][3]);
            dx = w * (lbl_801FCC98.projview[0][0] * p->pos.x + lbl_801FCC98.projview[0][1] * p->pos.y + lbl_801FCC98.projview[0][2] * p->pos.z + lbl_801FCC98.projview[0][3]) - lw * (lbl_801FCC98.projview[0][0] * lx + lbl_801FCC98.projview[0][1] * ly + lbl_801FCC98.projview[0][2] * lz + lbl_801FCC98.projview[0][3]);
            dy = w * (lbl_801FCC98.projview[1][0] * p->pos.x + lbl_801FCC98.projview[1][1] * p->pos.y + lbl_801FCC98.projview[1][2] * p->pos.z + lbl_801FCC98.projview[1][3]) - lw * (lbl_801FCC98.projview[1][0] * lx + lbl_801FCC98.projview[1][1] * ly + lbl_801FCC98.projview[1][2] * lz + lbl_801FCC98.projview[1][3]);
        } else if (p->kind & 4) {
            f32 lx, ly, lz;
            calcTornadoLastPos((u8 *) p, &lx, &ly, &lz);
            dx = lbl_801FCC98.projview[0][0] * (p->pos.x - lx) + lbl_801FCC98.projview[0][1] * (p->pos.y - ly) + lbl_801FCC98.projview[0][2] * (p->pos.z - lz);
            dy = lbl_801FCC98.projview[1][0] * (p->pos.x - lx) + lbl_801FCC98.projview[1][1] * (p->pos.y - ly) + lbl_801FCC98.projview[1][2] * (p->pos.z - lz);
        } else {
            dx = lbl_801FCC98.projview[0][0] * p->vel.x + lbl_801FCC98.projview[0][1] * p->vel.y + lbl_801FCC98.projview[0][2] * p->vel.z;
            dy = lbl_801FCC98.projview[1][0] * p->vel.x + lbl_801FCC98.projview[1][1] * p->vel.y + lbl_801FCC98.projview[1][2] * p->vel.z;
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
        f32 tx, ty, tz;
        axis.x = ay * bz - az * by;
        axis.y = az * bx - ax * bz;
        axis.z = ax * by - ay * bx;
        PSMTXRotAxisRad(rot, &axis, angle);
        tx = rot[0][0] * ax + rot[0][1] * ay + rot[0][2] * az;
        ty = rot[1][0] * ax + rot[1][1] * ay + rot[1][2] * az;
        tz = rot[2][0] * ax + rot[2][1] * ay + rot[2][2] * az;
        ax = tx;
        ay = ty;
        az = tz;
        tx = rot[0][0] * bx + rot[0][1] * by + rot[0][2] * bz;
        ty = rot[1][0] * bx + rot[1][1] * by + rot[1][2] * bz;
        tz = rot[2][0] * bx + rot[2][1] * by + rot[2][2] * bz;
        bx = tx;
        by = ty;
        bz = tz;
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
            f32 stretch;
            f32 *vtx;
            u32 n;
            if (fabsf(len) < 1.17549435e-38f) {
                return;
            }
            stretch = vecLength(x - lx, y - ly, z - lz) / len;
            if (stretch < 1.0f) {
                stretch = 1.0f;
            }
            bx *= stretch;
            by *= stretch;
            bz *= stretch;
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
                    s32 alpha;
                    u = vtx[0];
                    fx = 2.0f * (u - 0.5f);
                    if (p->kind & 0x40000) {
                        u = 1.0f - u;
                    }
                    v = vtx[1];
                    alpha = 255.0f - v * fade;
                    if (alpha < 0) {
                        alpha = 0;
                    }
                    if (alpha > 0xFF) {
                        alpha = 0xFF;
                    }
                    fy = 2.0f * (v - 0.5f);
                    if (p->kind & 0x80000) {
                        v = 1.0f - v;
                    }
                    vtx += 2;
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
                fy = 2.0f * (v - 0.5f);
                if (p->kind & 0x80000) {
                    v = 1.0f - v;
                }
                vtx += 2;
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
    HSD_Particle *tail;
    HSD_Particle *head;
    GXTexObj texobj;
    HSD_Tlut tlut;
    PSCamera *cam = &lbl_801FCC98;
    char *base = lbl_801A8460;
    HSD_Particle *p;
    u32 *form;
    void *lastImage;
    void *lastTlut;
    u32 lastKind;
    u32 lastFlip;
    u32 lastZMode;
    u32 interp = 0;
    s32 aCmpMode = 0;
    u8 aCmpParam1 = 0;
    u8 aCmpParam2 = 0xFF;
    s32 first = 1;
    s32 i;

    if (arg1 == 0) {
        if (lbl_801FF440 < 0xFF) {
            lbl_801FF440++;
        } else {
            lbl_801FF440 = 1;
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
            if (arg1 == 1 && !(p->kind & 8)) {
                break;
            }
            if (p->size < 1.1920929e-07f) {
                goto next;
            }

            if (first) {
                MtxCopy identity;

                lbl_8020008C = -1;
                lbl_80200090 = -1;
                lastImage = NULL;
                lastTlut = NULL;
                lbl_802000B0 = -1;
                psSetupTevInvalidState();
                lastFlip = -1;
                lastKind &= ~0x01000000;
                lastZMode = -1;
                HSD_FogSet(NULL);

                lbl_802000B4.r = lbl_802000B4.g = lbl_802000B4.b = 0xFF;
                lbl_802000B8.r = lbl_802000B8.g = lbl_802000B8.b = 0xFF;
                lbl_802000B4.a = lbl_802000B8.a = 0xFF;
                GXSetChanMatColor(4, lbl_802000B4);
                GXSetChanAmbColor(4, lbl_802000B8);
                psSetupTevInvalidState();
                psSetupTevCommon();
                lbl_802000BC.r = 0xFF;
                lbl_802000BC.g = 0xFF;
                lbl_802000BC.b = 0xFF;
                lbl_802000BC.a = 0xFF;
                lbl_802000C0.r = 0;
                lbl_802000C0.g = 0;
                lbl_802000C0.b = 0;
                lbl_802000C0.a = 0;
                lbl_802000C4.r = 0xFF;
                lbl_802000C4.g = 0xFF;
                lbl_802000C4.b = 0xFF;
                lbl_802000C4.a = 0xFF;
                GXSetTevColor(1, lbl_802000BC);
                GXSetTevColor(2, lbl_802000C0);
                GXSetTevColor(3, lbl_802000C4);
                lbl_802000AC = -1;
                GXSetZCompLoc(0);

                HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), cam->view);
                PSMTXInverse(cam->view, cam->inv);
                GXGetProjectionv(cam->proj);
                if (0.0f == cam->proj[0]) {
                    cam->projview[0][0] = cam->proj[1] * cam->view[0][0] + cam->proj[2] * cam->view[2][0];
                    cam->projview[0][1] = cam->proj[1] * cam->view[0][1] + cam->proj[2] * cam->view[2][1];
                    cam->projview[0][2] = cam->proj[1] * cam->view[0][2] + cam->proj[2] * cam->view[2][2];
                    cam->projview[0][3] = cam->proj[1] * cam->view[0][3] + cam->proj[2] * cam->view[2][3];
                    cam->projview[1][0] = cam->proj[3] * cam->view[1][0] + cam->proj[4] * cam->view[2][0];
                    cam->projview[1][1] = cam->proj[3] * cam->view[1][1] + cam->proj[4] * cam->view[2][1];
                    cam->projview[1][2] = cam->proj[3] * cam->view[1][2] + cam->proj[4] * cam->view[2][2];
                    cam->projview[1][3] = cam->proj[3] * cam->view[1][3] + cam->proj[4] * cam->view[2][3];
                } else {
                    cam->projview[0][0] = cam->proj[1] * cam->view[0][0] + cam->proj[2];
                    cam->projview[0][1] = cam->proj[1] * cam->view[0][1] + cam->proj[2];
                    cam->projview[0][2] = cam->proj[1] * cam->view[0][2] + cam->proj[2];
                    cam->projview[0][3] = cam->proj[1] * cam->view[0][3] + cam->proj[2];
                    cam->projview[1][0] = cam->proj[3] * cam->view[1][0] + cam->proj[4];
                    cam->projview[1][1] = cam->proj[3] * cam->view[1][1] + cam->proj[4];
                    cam->projview[1][2] = cam->proj[3] * cam->view[1][2] + cam->proj[4];
                    cam->projview[1][3] = cam->proj[3] * cam->view[1][3] + cam->proj[4];
                }
                lbl_80200094 = cam->inv[0][0] + cam->inv[0][1];
                lbl_80200098 = cam->inv[0][0] - cam->inv[0][1];
                lbl_8020009C = cam->inv[1][0] + cam->inv[1][1];
                lbl_802000A0 = cam->inv[1][0] - cam->inv[1][1];
                lbl_802000A4 = cam->inv[2][0] + cam->inv[2][1];
                lbl_802000A8 = cam->inv[2][0] - cam->inv[2][1];

                GXLoadPosMtxImm(cam->view, 0);
                identity = lbl_8017B3B8;
                GXLoadPosMtxImm(identity.m, 3);
                lbl_802000C8 = 3;
                setCurrentMtx(0);
                GXEnableTexOffsets(0, 1, 1);
                GXSetCullMode(2);
                GXSetArray(0xD, base + 0x40, 2);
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
                if (lbl_802000AC != blend) {
                    lbl_802000AC = blend;
                    switch (blend) {
                    case 0:
                        GXSetBlendMode(1, 4, 5, 0);
                        break;
                    case 1:
                        GXSetBlendMode(1, 4, 1, 0);
                        break;
                    default:
                        OSReport(base + 0x60);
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
                if (lighting != lbl_802000B0) {
                    s32 attn;
                    lbl_802000B0 = lighting;
                    GXSetNumChans(1);
                    switch (lbl_802000B0) {
                    case 0x100000:
                        GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
                        break;
                    case 0x80000000:
                        attn = HSD_LObjGetLightMaskAttnFunc() ? 1 : 2;
                        GXSetChanCtrl(0, 1, 0, 0, HSD_LObjGetLightMaskDiffuse(), 0, attn);
                        GXSetChanCtrl(2, 0, 0, 0, 0, 0, 2);
                        break;
                    case 0x80100000:
                        attn = HSD_LObjGetLightMaskAttnFunc() ? 1 : 2;
                        GXSetChanCtrl(0, 1, 0, 0, HSD_LObjGetLightMaskDiffuse(), 0, attn);
                        GXSetChanCtrl(2, 0, 1, 1, 0, 0, 2);
                        break;
                    default:
                        GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
                        break;
                    }
                }
            }

            if (p->kind & 0x80000000) {
                GXColor prim;
                GXColor amb;
                GXColor mat;
                u8 *lobj;

                getColorMatAmb(p, &mat, &amb);
                if (p->kind & 0x80) {
                    prim.r = prim.g = prim.b = 0xFF;
                } else {
                    getColorPrimEnv((u8 *) p, (u8 *) &prim, (u8 *) &mat);
                    amb.r = (amb.r * prim.r) >> 8;
                    amb.g = (amb.g * prim.g) >> 8;
                    amb.b = (amb.b * prim.b) >> 8;
                }
                if (COLOR_RGB_NE(prim, lbl_802000B4)) {
                    GXSetChanMatColor(0, lbl_802000B4 = prim);
                }
                lobj = HSD_LObjGetActiveByID(0x100);
                if (lobj != NULL) {
                    HSD_MulColor(&amb, lobj + 0x10, &amb);
                } else {
                    amb.r = amb.g = amb.b = 0;
                }
                if (COLOR_RGB_NE(amb, lbl_802000B8)) {
                    GXSetChanAmbColor(0, lbl_802000B8 = amb);
                }
            }

            {
                GXColor prim;
                GXColor env;
                GXColor mat;
                GXColor amb;

                getColorPrimEnv((u8 *) p, (u8 *) &prim, (u8 *) &env);
                if ((p->kind & 0x80) || (!(p->kind & 0x80000000) && !(p->kind & 0x100000))) {
                    if (COLOR_NE(lbl_802000BC, prim)) {
                        GXSetTevColor(1, lbl_802000BC = prim);
                    }
                    if (p->kind & 0x80) {
                        if (COLOR_NE(lbl_802000C0, env)) {
                            GXSetTevColor(2, lbl_802000C0 = env);
                        }
                    } else if (lbl_802000C0.r != 0 || lbl_802000C0.g != 0 || lbl_802000C0.b != 0 || lbl_802000C0.a != 0) {
                        lbl_802000C0.r = lbl_802000C0.g = lbl_802000C0.b = lbl_802000C0.a = 0;
                        GXSetTevColor(2, lbl_802000C0);
                    }
                }
                if (p->kind & 0x80000000) {
                    getColorMatAmb(p, &mat, &amb);
                    if (p->kind & 0x80) {
                        if (COLOR_NE(lbl_802000C4, mat)) {
                            GXSetTevColor(3, lbl_802000C4 = mat);
                        }
                    } else {
                        mat.a = (mat.a * prim.a) >> 8;
                        if (COLOR_NE(lbl_802000C4, mat)) {
                            GXSetTevColor(3, lbl_802000C4 = mat);
                        }
                    }
                }
            }

            {
                u32 zmode = p->kind & 8;
                if (zmode != lastZMode) {
                    lastZMode = zmode;
                    if (zmode) {
                        GXSetZMode(1, 3, 1);
                    } else {
                        GXSetZMode(1, 3, 0);
                    }
                }
            }

            if ((p->kind ^ lastKind) & 0x01000000) {
                if (p->kind & 0x01000000) {
                    HSD_FogSet(lbl_80200088);
                } else {
                    HSD_FogSet(NULL);
                }
            }

            form = getForm(p);

            if (p->kind & 0x400) {
                f32 scaleS;
                f32 scaleT;
                s32 wrapS;
                s32 wrapT;
                HSD_psTexGroup *group;
                void **images;
                void **palettes;
                void *image;
                s32 fmt;
                u32 width;
                u32 height;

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

                group = lbl_801FC878[p->bank][p->texGroup];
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
                    image = images[p->poseNum];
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
                        GXTlutObj tlutobj;
                        tlut.fmt = group->tlutfmt;
                        tlut.tlut_name = 0;
                        tlut.n_entries = fmt == 8 ? 0x10 : 0x100;
                        GXInitTlutObj(&tlutobj, palette, tlut.fmt, tlut.n_entries);
                        GXLoadTlut(&tlutobj, tlut.tlut_name);
                    }
                    lastImage = NULL;
                }

                if (lastImage != image && image != NULL) {
                    lastImage = image;
                    switch (fmt) {
                    case 8:
                    case 9:
                        GXInitTexObjCI(&texobj, image, width, height, fmt, wrapS, wrapT, 0, 0);
                        break;
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 0xE:
                        GXInitTexObj(&texobj, image, width, height, fmt, wrapS, wrapT, 0);
                        break;
                    default:
                        __assert(base + 0x84, 0x7C0, &lbl_801FF444);
                        break;
                    }
                    interp = p->kind & 0x200;
                    GXInitTexObjLOD(&texobj, interp ? 0 : 1, interp ? 0 : 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
                    GXLoadTexObj(&texobj, 0);
                }
                if (interp != (p->kind & 0x200)) {
                    interp = p->kind & 0x200;
                    GXInitTexObjLOD(&texobj, interp ? 0 : 1, interp ? 0 : 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
                    GXLoadTexObj(&texobj, 0);
                }
            }

            if (p->kind & 0x40000000) {
                if (p->appsrt != NULL) {
                    Mtx m;
                    Vec scale;
                    f32 lx, ly, lz;
                    GXColor color;
                    f32 x, y, z;
                    f32 px, py, pz;
                    u8 size;

                    setCurrentMtx(3);
                    updateAppSRT(p, m, &scale);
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
                    size = p->size > 42.5 ? 255.0f : 6.0f * p->size;
                    if (p->kind & 0x100000) {
                        if (lbl_80200090 != size) {
                            lbl_80200090 = size;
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
                        if (lbl_8020008C != size) {
                            lbl_8020008C = size;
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
                } else if (p->kind & 0x100000) {
                    f32 lx, ly, lz;
                    GXColor color;
                    f32 size;

                    setCurrentMtx(0);
                    size = p->size > 42.5 ? 255.0f : 6.0f * p->size;
                    if (lbl_80200090 != (u8) size) {
                        lbl_80200090 = (u8) size;
                        GXSetLineWidth(size, 5);
                    }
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
                    size = p->size > 42.5 ? 255.0f : 6.0f * p->size;
                    if (lbl_8020008C != (u8) size) {
                        lbl_8020008C = (u8) size;
                        GXSetPointSize(size, 5);
                    }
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
            } else if (p->appsrt != NULL) {
                Mtx m;
                Vec scale;
                f32 lx, ly, lz;
                f32 x, y, z;
                f32 px, py, pz;
                f32 ax, ay, bx, by;
                f32 sy;
                f32 angle;

                updateAppSRT(p, m, &scale);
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

                bx = p->appsrt->size_x * p->size;
                sy = p->appsrt->size_y * p->size;
                if (form == NULL) {
                    ax = bx;
                    ay = sy;
                    by = -sy;
                } else {
                    ax = bx;
                    ay = 0.0f;
                    bx = 0.0f;
                    by = -sy;
                }

                if ((p->kind & 0x100000) || (p->kind & 0x200000)) {
                    f32 dx, dy;
                    if (0.0f == cam->proj[0]) {
                        f32 lx, ly, lz;
                        f32 w, lw;
                        f32 m00, m01, m02, m03, m10, m11, m12, m13;
                        if (p->kind & 4) {
                            calcTornadoLastPos((u8 *) p, &lx, &ly, &lz);
                        } else {
                            lx = p->pos.x - p->vel.x;
                            ly = p->pos.y - p->vel.y;
                            lz = p->pos.z - p->vel.z;
                        }
                        lw = -1.0f / (p->appsrt->mmtx[2][0] * lx + p->appsrt->mmtx[2][1] * ly + p->appsrt->mmtx[2][2] * lz + p->appsrt->mmtx[2][3]);
                        w = -1.0f / (p->appsrt->mmtx[2][0] * p->pos.x + p->appsrt->mmtx[2][1] * p->pos.y + p->appsrt->mmtx[2][2] * p->pos.z + p->appsrt->mmtx[2][3]);
                        m00 = cam->proj[1] * p->appsrt->mmtx[0][0] + cam->proj[2] * p->appsrt->mmtx[2][0];
                        m01 = cam->proj[1] * p->appsrt->mmtx[0][1] + cam->proj[2] * p->appsrt->mmtx[2][1];
                        m02 = cam->proj[1] * p->appsrt->mmtx[0][2] + cam->proj[2] * p->appsrt->mmtx[2][2];
                        m03 = cam->proj[1] * p->appsrt->mmtx[0][3] + cam->proj[2] * p->appsrt->mmtx[2][3];
                        m10 = cam->proj[3] * p->appsrt->mmtx[1][0] + cam->proj[4] * p->appsrt->mmtx[2][0];
                        m11 = cam->proj[3] * p->appsrt->mmtx[1][1] + cam->proj[4] * p->appsrt->mmtx[2][1];
                        m12 = cam->proj[3] * p->appsrt->mmtx[1][2] + cam->proj[4] * p->appsrt->mmtx[2][2];
                        m13 = cam->proj[3] * p->appsrt->mmtx[1][3] + cam->proj[4] * p->appsrt->mmtx[2][3];
                        dx = w * (m00 * p->pos.x + m01 * p->pos.y + m02 * p->pos.z + m03) - lw * (m00 * lx + m01 * ly + m02 * lz + m03);
                        dy = w * (m10 * p->pos.x + m11 * p->pos.y + m12 * p->pos.z + m13) - lw * (m10 * lx + m11 * ly + m12 * lz + m13);
                    } else {
                        f32 lx, ly, lz;
                        f32 m00, m01, m02, m10, m11, m12;
                        m00 = cam->proj[1] * p->appsrt->mmtx[0][0] + cam->proj[2];
                        m01 = cam->proj[1] * p->appsrt->mmtx[0][1] + cam->proj[2];
                        m02 = cam->proj[1] * p->appsrt->mmtx[0][2] + cam->proj[2];
                        m10 = cam->proj[3] * p->appsrt->mmtx[1][0] + cam->proj[4];
                        m11 = cam->proj[3] * p->appsrt->mmtx[1][1] + cam->proj[4];
                        m12 = cam->proj[3] * p->appsrt->mmtx[1][2] + cam->proj[4];
                        if (p->kind & 4) {
                            calcTornadoLastPos((u8 *) p, &lx, &ly, &lz);
                            dx = m00 * (p->pos.x - lx) + m01 * (p->pos.y - ly) + m02 * (p->pos.z - lz);
                            dy = m10 * (p->pos.x - lx) + m11 * (p->pos.y - ly) + m12 * (p->pos.z - lz);
                        } else {
                            dx = m00 * p->vel.x + m01 * p->vel.y + m02 * p->vel.z;
                            dy = m10 * p->vel.x + m11 * p->vel.y + m12 * p->vel.z;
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
                    f32 t;
                    t = ax;
                    ax = c * ax - s * ay;
                    ay = s * t + c * ay;
                    t = bx;
                    bx = c * bx - s * by;
                    by = s * t + c * by;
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
                            goto next;
                        }
                        stretch = vecLength(x - px, y - py, z - pz) / len;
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
                                s32 alpha;
                                u = vtx[0];
                                fx = 2.0f * (u - 0.5f);
                                if (p->kind & 0x40000) {
                                    u = 1.0f - u;
                                }
                                v = vtx[1];
                                alpha = 255.0f - v * fade;
                                if (alpha < 0) {
                                    alpha = 0;
                                }
                                if (alpha > 0xFF) {
                                    alpha = 0xFF;
                                }
                                fy = 2.0f * (v - 0.5f);
                                if (p->kind & 0x80000) {
                                    v = 1.0f - v;
                                }
                                vtx += 2;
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
                            fy = 2.0f * (v - 0.5f);
                            if (p->kind & 0x80000) {
                                v = 1.0f - v;
                            }
                            vtx += 2;
                            GXPosition3f32(ax * fx + x + bx * fy, ay * fx + y + by * fy, z);
                            if (p->kind & 0x400) {
                                GXTexCoord2f32(u, v);
                            }
                        }
                        n--;
                    }
                }
            } else {
                f32 x, y, z;
                f32 ax, ay, az, bx, by, bz;
                f32 angle;

                x = p->pos.x;
                y = p->pos.y;
                z = p->pos.z;
                if (form != NULL) {
                    ax = cam->inv[0][0] * p->size;
                    ay = cam->inv[1][0] * p->size;
                    az = cam->inv[2][0] * p->size;
                    bx = -cam->inv[0][1] * p->size;
                    by = -cam->inv[1][1] * p->size;
                    bz = -cam->inv[2][1] * p->size;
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
                    if (0.0f == cam->proj[0]) {
                        f32 lx, ly, lz;
                        f32 w, lw;
                        if (p->kind & 4) {
                            calcTornadoLastPos((u8 *) p, &lx, &ly, &lz);
                        } else {
                            lx = p->pos.x - p->vel.x;
                            ly = p->pos.y - p->vel.y;
                            lz = p->pos.z - p->vel.z;
                        }
                        w = -1.0f / (cam->view[2][0] * p->pos.x + cam->view[2][1] * p->pos.y + cam->view[2][2] * p->pos.z + cam->view[2][3]);
                        lw = -1.0f / (cam->view[2][0] * lx + cam->view[2][1] * ly + cam->view[2][2] * lz + cam->view[2][3]);
                        dx = w * (cam->projview[0][0] * p->pos.x + cam->projview[0][1] * p->pos.y + cam->projview[0][2] * p->pos.z + cam->projview[0][3]) - lw * (cam->projview[0][0] * lx + cam->projview[0][1] * ly + cam->projview[0][2] * lz + cam->projview[0][3]);
                        dy = w * (cam->projview[1][0] * p->pos.x + cam->projview[1][1] * p->pos.y + cam->projview[1][2] * p->pos.z + cam->projview[1][3]) - lw * (cam->projview[1][0] * lx + cam->projview[1][1] * ly + cam->projview[1][2] * lz + cam->projview[1][3]);
                    } else if (p->kind & 4) {
                        f32 lx, ly, lz;
                        calcTornadoLastPos((u8 *) p, &lx, &ly, &lz);
                        dx = cam->projview[0][0] * (p->pos.x - lx) + cam->projview[0][1] * (p->pos.y - ly) + cam->projview[0][2] * (p->pos.z - lz);
                        dy = cam->projview[1][0] * (p->pos.x - lx) + cam->projview[1][1] * (p->pos.y - ly) + cam->projview[1][2] * (p->pos.z - lz);
                    } else {
                        dx = cam->projview[0][0] * p->vel.x + cam->projview[0][1] * p->vel.y + cam->projview[0][2] * p->vel.z;
                        dy = cam->projview[1][0] * p->vel.x + cam->projview[1][1] * p->vel.y + cam->projview[1][2] * p->vel.z;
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
                    f32 tx, ty, tz;
                    axis.x = ay * bz - az * by;
                    axis.y = az * bx - ax * bz;
                    axis.z = ax * by - ay * bx;
                    PSMTXRotAxisRad(rot, &axis, angle);
                    tx = rot[0][0] * ax + rot[0][1] * ay + rot[0][2] * az;
                    ty = rot[1][0] * ax + rot[1][1] * ay + rot[1][2] * az;
                    tz = rot[2][0] * ax + rot[2][1] * ay + rot[2][2] * az;
                    ax = tx;
                    ay = ty;
                    az = tz;
                    tx = rot[0][0] * bx + rot[0][1] * by + rot[0][2] * bz;
                    ty = rot[1][0] * bx + rot[1][1] * by + rot[1][2] * bz;
                    tz = rot[2][0] * bx + rot[2][1] * by + rot[2][2] * bz;
                    bx = tx;
                    by = ty;
                    bz = tz;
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
                        f32 stretch;
                        f32 *vtx;
                        u32 n;
                        if (fabsf(len) < 1.17549435e-38f) {
                            goto next;
                        }
                        stretch = vecLength(x - lx, y - ly, z - lz) / len;
                        if (stretch < 1.0f) {
                            stretch = 1.0f;
                        }
                        bx *= stretch;
                        by *= stretch;
                        bz *= stretch;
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
                                s32 alpha;
                                u = vtx[0];
                                fx = 2.0f * (u - 0.5f);
                                if (p->kind & 0x40000) {
                                    u = 1.0f - u;
                                }
                                v = vtx[1];
                                alpha = 255.0f - v * fade;
                                if (alpha < 0) {
                                    alpha = 0;
                                }
                                if (alpha > 0xFF) {
                                    alpha = 0xFF;
                                }
                                fy = 2.0f * (v - 0.5f);
                                if (p->kind & 0x80000) {
                                    v = 1.0f - v;
                                }
                                vtx += 2;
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
                            fy = 2.0f * (v - 0.5f);
                            if (p->kind & 0x80000) {
                                v = 1.0f - v;
                            }
                            vtx += 2;
                            GXPosition3f32(ax * fx + x + bx * fy, ay * fx + y + by * fy, az * fx + z + bz * fy);
                            if (p->kind & 0x400) {
                                GXTexCoord2f32(u, v);
                            }
                        }
                        n--;
                    }
                }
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
