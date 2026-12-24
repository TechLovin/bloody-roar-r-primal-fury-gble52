/* 0x80096D34-0x800A3C58. Original file name unknown; boundaries from constant pools. */
#include "common.h"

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
extern void *fn_8009E05C(s32, f32 *, f32 *, f32, f32, f32);
typedef struct { s16 mode; s16 pad2; s16 s4; u16 flags; f32 f8; f32 fC; f32 f10; u8 pad14[0xC]; s32 i20; } Fn96F38A;
extern void fn_800A76F0(s16, s16);
extern void fn_800A73DC(u32);
extern void fn_800A6B0C(u32);
extern void fn_800A6050(s32);
typedef struct { s32 w[5]; } W97BB4a;
typedef struct { s32 w[7]; } W97BB4b;
typedef struct { u32 *unk0; u32 **unk4; } E97E40;
typedef struct { u8 pad[0x28]; struct { u8 pad[8]; E97E40 **list; } *unk28; } H97E40;
typedef struct { s16 a; u8 b; u8 c; s16 d; s16 e; } P97E40;
typedef struct Node98 { u32 pad0; struct Node98 *next; } Node98;
typedef struct Out98 { u16 a, b, c, d; f32 f; u32 u0, u1; u32 count; Node98 **arr; } Out98;
void fn_800B7A10(f32 *out, f32 *in);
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
typedef struct Unk911F8 { struct Unk911F8 *prev; struct Unk911F8 *next; s32 a; u32 flags; s32 (*cb)(void); } Unk911F8;
typedef struct St80026 { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; s32 f1C; s32 w[16][16]; u8 b[16][16]; s32 f520; u8 *f524; } St80026;
s32 fn_800083E8(s32 n);
s32 fn_8008F5E8(s32, s32, s32, s32);
extern s32 fn_8009E680(s32);
void fn_800A5F34(s16 arg0, s32 arg1);
void fn_800A600C(s16 arg0, s16 arg1);
void fn_800A6038(s16 arg0, s16 arg1);
void fn_800A6218(void);
typedef struct CardFileEntry { char name[0x20]; u32 size; u8 unk24[0x48]; } CardFileEntry;
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
extern u8 lbl_8020000A;
extern s32 GObj_Create(s32, s32, s32);
extern void fn_801631CC(s32, s32, s32);
extern void GObj_SetupGXLink(s32, void *, s32, s32);
extern s32 fn_8001A3C4(s32, s32);
extern u32 lbl_801A8C34[];
extern void *fn_8000F478(s32, s32);
extern char lbl_801A8760[];
extern int fn_80007870();
s32 *fn_80007F88(s32, void *, s32);
extern s32 fn_80008924(const char *, ...);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA1F8[];
extern void PSMTXIdentity(void *);
typedef struct F9AA78 { u8 pad0[8]; s16 f8; s16 fA; u8 padC[4]; s32 f10; u8 pad14[0x4C]; s32 f60; s32 f64; s32 f68; s32 f6C; u8 pad70[4]; f32 f74[4]; void *f84; } F9AA78;
extern s16 lbl_801AA188[];
extern u8 lbl_801FAEA0[];
void fn_8000709C(void);
void fn_800070DC(void);
u8 fn_80007108(void);
void fn_80007178(void);
void fn_8000726C(void);
void fn_800072EC(void);
void fn_80007420(void);
void fn_80007564(void);
void fn_800077F8();
int fn_80007870();
s32 *fn_80007F88(s32 arg0, void *arg1, s32 arg2);
void fn_800082A8(void);
void fn_80008310(s32 a, s32 b);
void fn_800083A0(void *arg0);
s32 fn_800083E8(s32 arg0);
void fn_800085D0();
void fn_800087DC(s32 arg0, s32 arg1);
void fn_8000885C(s32 arg0, s32 arg1, s32 arg2);
void fn_800088F4(u8 a, u8 b, u8 c, u8 d);
void fn_80008910(f32 a, f32 b);
s32 fn_80008924(const char *fmt, ...);
s32 fn_80008AA0(s32 arg0, const char *fmt, ...);
u8 *fn_80009974(u8 *arg0);
u8 *fn_80009974(u8 *arg0);
void fn_80009DF8(void);
void fn_8000AC94(s32 arg0);
void fn_8000AD30(void);
s32 fn_8000AD80(void *arg);
void fn_8000B278(void);
extern void OSFreeToHeap(void *, void *);
extern void fn_800077F8(void *, s32);
s32 fn_8000EDFC(u32 arg0, u32 arg1);
void *fn_8000F478(s32 arg0, s32 flags);
s32 fn_800101EC(u32 **arg0);
void fn_800105A8(void);
extern M2C_UNK GObj_InitUserData(void *, s32, void *, void *);
extern void *HSD_JObjGetDObj(void);
void PSMTXIdentity(void *);
s32 fn_8001A3C4(s32 arg0, s32 arg1);
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA188[];
void fn_8002306C(u8 *arg0);
void fn_80023140(u8 *arg0);
extern void *fn_800E8C14(s32, s32);
extern void fn_8002FBC8(void);
extern void *fn_8003CE54(s32, s32, s32, s32, s32, s32, s32);
extern void fn_8002FBC8();
extern u8 lbl_801A8C74[];
void fn_80025EE4(void);
void fn_80025FD0(u8 *arg0, s32 arg1);
void fn_800260CC(s32 arg0);
void fn_800261E8(s32 arg0);
void fn_80026200(s32 arg0);
void fn_80026370(void);
void fn_800264A8(s32 arg0);
void fn_80026594(void);
void fn_800265E4(s32 arg0);
extern s32 fn_800083E8(s32);
extern u8 lbl_801AB6B0[];
extern void fn_800A76F0(s16, s16);
extern void fn_800A73DC(u32);
extern void fn_800A6B0C(u32);
s32 sprintf(char *s, const char *fmt, ...);
void fn_8002FBC8(void);
extern void fn_800B1A68(s16, u16);
extern void fn_800B1B6C(u32, f32, f32, f32);
s32 fn_80037284(s32 arg0);
s32 fn_80038A74(s32 arg0);
void fn_800A73DC(u32);
void fn_800A71CC(u8, u8);
void fn_800A76F0(s16, s16);
void *fn_8003CE54(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void HSD_CObjSetEyePosition(s32, f32 *);
extern u32 OSGetTick();
void fn_800C0414(s32);
void fn_800C1678(s32);
extern void *fn_8000F478(s32, s32);
extern u8 lbl_80200009;
extern u8 lbl_8020000A;
extern u8 lbl_8020000B;
extern s32 fn_8001A3C4(s32, s32);
extern s32 fn_800911F8(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
void fn_800A5F34(s16 arg0, s32 arg1);
void fn_800A5FDC(s32 a);
void fn_800A6050(s32 arg0);
int fn_8008F00C(void);
s32 fn_8008F5E8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void fn_80096F38(void *a, s32 b);
void fn_80096D9C(void *a);
void fn_80096D34(void) {
    extern s16 lbl_801FEB90;
    u16 fn_8009775C(s16);
    if ((lbl_801A8C34[9] & 0x10) && (lbl_801A8C34[10] & 0x800)) {
        lbl_801FEB90 += 1;
        if (lbl_801FEB90 > fn_8009775C(0)) {
            lbl_801FEB90 = 1;
        }
    }
}

void fn_80096D9C(void *arg0) {
    M2C_UNK PSMTXRotRad(M2C_UNK *, M2C_UNK, f32);
    M2C_UNK PSMTXMultVecSR(M2C_UNK *, f32 *, f32 *);
    s32 HSD_CObjGetInterestWObj(s32);
    M2C_UNK HSD_CObjSetEyePosition(s32, f32 *);
    M2C_UNK HSD_WObjSetPositionX(s32, f32);
    M2C_UNK HSD_WObjSetPositionY(s32, f32);
    M2C_UNK HSD_WObjSetPositionZ(s32, f32);
    f32 fn_8015682C(s32);
    f32 fn_801568F0(s32);
    f32 fn_801569B4(s32);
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
    sp30 = fn_8015682C(temp_r29);
    *(u32 *)&sp30 &= 0x7FFFFFFF;
    if (sp30 > lbl_80200FB0) {
        var_r31 |= 1;
    }
    sp2C = fn_8015682C(temp_r29);
    *(u32 *)&sp2C &= 0x7FFFFFFF;
    if (sp2C > lbl_80200FB0) {
        var_r31 |= 2;
    }
    sp28 = fn_8015682C(temp_r29);
    *(u32 *)&sp28 &= 0x7FFFFFFF;
    if (sp28 > lbl_80200FB0) {
        var_r31 |= 4;
    }
    if (var_r31 != 0) {
        HSD_WObjSetPositionX(temp_r29, lbl_80200FA8);
        HSD_WObjSetPositionY(temp_r29, lbl_80200FA8);
        HSD_WObjSetPositionZ(temp_r29, lbl_80200FA8);
    } else {
        v[0] += fn_8015682C(temp_r29);
        v[1] += fn_801568F0(temp_r29);
        v[2] += fn_801569B4(temp_r29);
    }
    HSD_CObjSetEyePosition(temp_r30, v);
}

#pragma push
#pragma opt_common_subs off
void fn_80096F38(void *arg0, s32 arg1) {
    extern s16 lbl_801FEB90;
    extern u32 lbl_801A8C34[];
    extern f32 lbl_801FB1DC[];
    extern f32 lbl_80200FA8, lbl_80200FB4, lbl_80200FB8, lbl_80200FBC, lbl_80200FC0, lbl_80200FD0, lbl_80200FD4, lbl_80200FD8, lbl_80200FDC, lbl_80200FE0;
    extern f64 lbl_80200FC8;
    extern s32 HSD_CObjGetInterestWObj(s32);
    extern void fn_8015682C();
    extern void fn_801568F0();
    extern void fn_801569B4();
    extern void HSD_WObjSetPositionX(s32);
    extern void HSD_WObjSetPositionY(s32);
    extern void HSD_WObjSetPositionZ(s32);
    extern void PSMTXRotRad(void *, s32, f32);
    extern void PSMTXMultVecSR(void *, void *, void *);
    extern void fn_80156A78(s32, f32);
    extern void fn_80156B48(s32, f32);
    extern void fn_80156C18(s32, f32);
    Fn96F38A *a = *(Fn96F38A **)((u8 *)arg0 + 0x2C);
    s32 b = *(s32 *)((u8 *)arg0 + 0x28);
    f32 tmp[12], v[3], pad[4];
    f32 y, x, c, d;
    s32 sgn;

    if (a->s4 == lbl_801FEB90) {
        a->flags &= ~1;
    } else {
        a->flags |= 1;
    }
    if (a->flags & 2) {
        HSD_CObjGetInterestWObj(a->i20); fn_8015682C(); HSD_WObjSetPositionX(*(s32 *)(b + 0x28));
        HSD_CObjGetInterestWObj(a->i20); fn_801568F0(); HSD_WObjSetPositionY(*(s32 *)(b + 0x28));
        HSD_CObjGetInterestWObj(a->i20); fn_801569B4(); HSD_WObjSetPositionZ(*(s32 *)(b + 0x28));
    }
    if (lbl_801A8C34[9] & 0x10) {
        a->mode = 1;
    } else {
        a->mode = 0;
    }
    x = lbl_801FB1DC[10];
    y = lbl_801FB1DC[11];
    c = lbl_801FB1DC[12];
    d = lbl_801FB1DC[13];
    if (x > lbl_80200FB4 && x < lbl_80200FB8) {
        x = lbl_80200FA8;
    } else {
        sgn = (x > lbl_80200FA8) ? 1 : -1;
        x = (x - lbl_80200FB8 * sgn) / lbl_80200FBC;
    }
    if (y > lbl_80200FB4 && y < lbl_80200FB8) {
        y = lbl_80200FA8;
    } else {
        sgn = (y > lbl_80200FA8) ? 1 : -1;
        y = (y - lbl_80200FB8 * sgn) / lbl_80200FBC;
    }
    switch (a->mode) {
    default:
        a->mode = 0;
    case 0:
        switch (arg1) {
        case 1: y *= lbl_80200FC0; break;
        case 2: x *= lbl_80200FC0; break;
        }
        a->fC = lbl_80200FC8 * x + a->fC;
        a->f8 = a->f8 - lbl_80200FC8 * y;
        if (a->f8 < lbl_80200FD0) a->f8 = lbl_80200FD0;
        if (a->f8 > lbl_80200FD4) a->f8 = lbl_80200FD4;
        a->f10 = a->f10 - lbl_80200FD8 * (a->f10 * (d - c));
        if (a->f10 < lbl_80200FDC) a->f10 = lbl_80200FDC;
        if (a->f10 > lbl_80200FE0) a->f10 = lbl_80200FE0;
        break;
    case 1:
        v[0] = x;
        v[1] = y;
        v[2] = c - d;
        PSMTXRotRad(tmp, 0x78, a->f8);
        PSMTXMultVecSR(tmp, v, v);
        PSMTXRotRad(tmp, 0x79, a->fC);
        PSMTXMultVecSR(tmp, v, v);
        fn_80156A78(*(s32 *)(b + 0x28), v[0]);
        fn_80156B48(*(s32 *)(b + 0x28), v[1]);
        fn_80156C18(*(s32 *)(b + 0x28), v[2]);
        break;
    }
}
#pragma pop

void fn_80097244(void *arg0) {
    fn_80096F38(arg0, 0);
    fn_80096D9C(arg0);
}

void fn_80096F38(void *a, s32 b);
void fn_80096D9C(void *a);
void fn_8009727C(void *arg0) {
    fn_80096F38(arg0, 1);
    fn_80096D9C(arg0);
}

void fn_800972B4(void *arg0) {
    fn_80096F38(arg0, 2);
    fn_80096D9C(arg0);
}

void fn_800972EC(void *arg0) {
    typedef struct { s16 a, b, c, d; } R972EC;
    typedef struct { u16 a, b, c, d; } U972EC;
    typedef union { R972EC r; s64 al; } RU972EC;
    typedef union { U972EC r; s64 al; } UU972EC;
    extern s16 lbl_801FEB92, lbl_801FEB94, lbl_801FF69E, lbl_801FF6A0;
    extern s32 lbl_80200FF0, lbl_80200FF4, lbl_80200FF8, lbl_80200FFC;
    extern void HSD_CObjSetScissor(s32, s16 *);
    extern void HSD_CObjSetViewport(s32, s16 *);
    RU972EC x18;
    UU972EC x10;
    s32 h = *(s32 *)((u8 *)arg0 + 0x28);
    s32 t, u;
    ((s32 *)&x18)[0] = lbl_80200FF0;
    ((s32 *)&x10)[0] = lbl_80200FF8;
    ((s32 *)&x18)[1] = lbl_80200FF4;
    ((s32 *)&x10)[1] = lbl_80200FFC;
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
    t = lbl_801FEB92 >> 4;
    u = lbl_801FEB94 >> 4;
    x18.r.a += t;
    x10.r.a += t;
    x18.r.b += t;
    x10.r.b += t;
    x18.r.c += u;
    x10.r.c += u;
    x18.r.d += u;
    x10.r.d += u;
    HSD_CObjSetViewport(h, (s16 *)&x18);
    HSD_CObjSetScissor(h, (s16 *)&x10);
    fn_80096F38(arg0, 0);
    fn_80096D9C(arg0);
}

#pragma push
#pragma opt_common_subs off
void fn_8009749C(void *arg0) {
    typedef struct { s16 a, b, c, d; } R9749C;
    typedef struct { u16 a, b, c, d; } U9749C;
    extern f32 lbl_801FB1DC[];
    extern f32 lbl_801FEB98, lbl_801FEB9C;
    extern f32 lbl_80200FA8, lbl_80200FB4, lbl_80200FB8, lbl_80200FBC;
    extern f32 lbl_80201010, lbl_80201014, lbl_80201018;
    extern s32 lbl_80201000, lbl_80201004, lbl_80201008, lbl_8020100C;
    extern void HSD_CObjSetScissor(s32, s16 *);
    extern void HSD_CObjSetViewport(s32, s16 *);
    R9749C sp18;
    U9749C sp10;
    s32 h = *(s32 *)((u8 *)arg0 + 0x28);
    f32 fx, fy;
    ((s32 *)&sp18)[0] = lbl_80201000;
    ((s32 *)&sp10)[0] = lbl_80201008;
    ((s32 *)&sp18)[1] = lbl_80201004;
    ((s32 *)&sp10)[1] = lbl_8020100C;
    {
        f32 y = lbl_801FB1DC[9];
        f32 x = lbl_801FB1DC[8];
        if (x > lbl_80200FB4 && x < lbl_80200FB8) {
            fx = lbl_80200FA8;
        } else {
            fx = (x - lbl_80200FB8 * (f32)((x > lbl_80200FA8) ? 1 : -1)) / lbl_80200FBC;
        }
        if (y > lbl_80200FB4 && y < lbl_80200FB8) {
            fy = lbl_80200FA8;
        } else {
            fy = (y - lbl_80200FB8 * (f32)((y > lbl_80200FA8) ? 1 : -1)) / lbl_80200FBC;
        }
    }
    lbl_801FEB98 += lbl_80201010 * fx;
    if (lbl_801FEB98 < lbl_80200FA8) {
        lbl_801FEB98 = lbl_80200FA8;
    } else if (lbl_801FEB98 > lbl_80201014) {
        lbl_801FEB98 = lbl_80201014;
    }
    lbl_801FEB9C -= lbl_80201010 * fy;
    if (lbl_801FEB9C < lbl_80200FA8) {
        lbl_801FEB9C = lbl_80200FA8;
    } else if (lbl_801FEB9C > lbl_80201018) {
        lbl_801FEB9C = lbl_80201018;
    }
    sp18.a += (s32)lbl_801FEB98;
    sp10.a += (s32)lbl_801FEB98;
    sp18.b += (s32)lbl_801FEB98;
    sp10.b += (s32)lbl_801FEB98;
    sp18.c += (s32)lbl_801FEB9C;
    sp10.c += (s32)lbl_801FEB9C;
    sp18.d += (s32)lbl_801FEB9C;
    sp10.d += (s32)lbl_801FEB9C;
    HSD_CObjSetViewport(h, (s16 *)&sp18);
    HSD_CObjSetScissor(h, (s16 *)&sp10);
    fn_80096F38(arg0, 0);
    fn_80096D9C(arg0);
}
#pragma pop

void fn_80097714(void *arg0) {
    fn_80096F38(arg0, 0);
    if (lbl_801AA1F8[0] != 0) {
        fn_80096D9C(arg0);
    }
}

u16 fn_8009775C(s16 arg0) {
    extern s16 lbl_801FF69C;
    if (arg0 != 0) {
        lbl_801FF69C += arg0;
    }
    return (u16) lbl_801FF69C;
}

void *fn_80097778(u64 arg0, u32 arg2) {
    extern Fn97778Tbl lbl_80179DA8;
    extern s16 lbl_801FF69C;
    extern u32 lbl_801FF6A4;
    extern u8 lbl_8020000B;
    extern void *fn_8009EE9C(u8, s32, s32);
    extern void HSD_CObjSetScissor(s32, s16 *);
    extern void HSD_CObjSetViewport(s32, s16 *);
    extern void fn_800B3454(char *);
    extern s32 fn_800B3660(char *, s32, s32);
    extern void GObj_SetupGXLinkMax(s32, void *, s32);
    Fn97778A a = lbl_80179DA8.a;
    Fn97778A b = lbl_80179DA8.b;
    Fn97778C c = lbl_80179DA8.c;
    s32 h;
    u8 *e;
    s32 r30;
    h = GObj_Create(0, 0, 0x80);
    r30 = fn_800B3660((char *)&c, (s32)&a, (s32)&b);
    fn_801631CC(h, lbl_8020000B, r30);
    if (lbl_801FF6A4 != 0) {
        e = fn_8009EE9C(5, h, lbl_801FF6A4);
    } else {
        e = fn_8009EE9C(5, h, r30);
    }
    if (arg2 & 0x80000000) {
        *(s16 *)(e + 4) = Camera_GetFlagID(arg2);
    } else {
        lbl_801FF69C++;
        *(s16 *)(e + 4) = lbl_801FF69C;
    }
    GObj_SetupGXLinkMax(h, fn_800B3454, 10);
    *(u64 *)(h + 0x20) = arg0;
    if (arg2 & 0x40000000) {
        *(u16 *)(e + 6) |= 2;
    }
    switch ((u8)arg2) {
    case 1:
        HSD_GObj_SetupProc(h, fn_8009727C, 0);
        break;
    case 2:
        HSD_GObj_SetupProc(h, fn_800972B4, 0);
        break;
    case 0x10: {
        s16 scissor[4] = { 0, 320, 0, 240 };
        s16 viewport[4] = { 0, 320, 0, 240 };
        HSD_CObjSetScissor(r30, scissor);
        HSD_CObjSetViewport(r30, viewport);
        HSD_GObj_SetupProc(h, fn_80097244, 0);
        break;
    }
    case 0x11: {
        s16 viewport[4] = { 320, 640, 0, 240 };
        s16 scissor[4] = { 320, 640, 0, 240 };
        HSD_CObjSetScissor(r30, scissor);
        HSD_CObjSetViewport(r30, viewport);
        HSD_GObj_SetupProc(h, fn_8009727C, 0);
        break;
    }
    case 0x12: {
        s16 viewport[4] = { 0, 320, 240, 480 };
        s16 scissor[4] = { 0, 320, 240, 480 };
        HSD_CObjSetScissor(r30, scissor);
        HSD_CObjSetViewport(r30, viewport);
        HSD_GObj_SetupProc(h, fn_800972B4, 0);
        break;
    }
    case 0x13: {
        s16 viewport[4] = { 320, 640, 240, 480 };
        s16 scissor[4] = { 320, 640, 240, 480 };
        HSD_CObjSetScissor(r30, scissor);
        HSD_CObjSetViewport(r30, viewport);
        HSD_GObj_SetupProc(h, fn_80097244, 0);
        break;
    }
    case 0x80:
        lbl_801FF6A4 = r30;
    case 0x81:
        HSD_GObj_SetupProc(h, fn_80097714, 0);
        break;
    case 0xF0:
        HSD_GObj_SetupProc(h, fn_800972EC, 0);
        break;
    case 0xF1:
        HSD_GObj_SetupProc(h, fn_8009749C, 0);
        break;
    case 0:
        lbl_801FF6A4 = r30;
    default:
        HSD_GObj_SetupProc(h, fn_80097244, 0);
        break;
    }
    fn_80096D9C((void *)h);
    return (void *)h;
}

void fn_80097B88(s32 arg0) {
    extern char lbl_801A8760[];
    void fn_800077F8(void *, s32);
    fn_800077F8(lbl_801A8760, arg0);
}

s32 fn_80097BB4(s32 arg0, u32 arg1) {
    extern void fn_800B34CC(void);
    extern void fn_800B1104(void);
    extern s32 fn_800B36B4(void *);
    extern f32 lbl_80200FA8;
    extern f32 lbl_80201068;
    extern Word13858 lbl_8020105C;
    extern Word13858 lbl_80201060;
    extern Word13858 lbl_80201064;
    extern u8 lbl_80179DA8[];
    void fn_800B3704(void *, s32, s32, s32);
    extern void HSD_LObjSetColor(s32, Word13858 *);
    W97BB4a sp64;
    f32 sp60;
    W97BB4b sp44;
    W97BB4b sp28;
    Word13858 sp24, sp20, sp1c, sp18, sp14, sp10;
    s32 h;
    s32 obj;
    P97E40 *pk;
    s32 *o;
    s32 v;
    sp64 = *(W97BB4a *)(lbl_80179DA8 + 0x60);
    sp60 = lbl_80201068;
    sp44 = *(W97BB4b *)(lbl_80179DA8 + 0x74);
    sp28 = *(W97BB4b *)(lbl_80179DA8 + 0x90);
    h = GObj_Create(0x6000, 10, 0x80);
    fn_800B3704(&sp28, (s32)&sp44, 0, 0);
    fn_800B3704(&sp44, 0, (s32)&sp64, (s32)&sp60);
    obj = fn_800B36B4(&sp28);
    fn_801631CC(h, lbl_8020000A, obj);
    pk = (P97E40 *)fn_80007870(lbl_801A8760, 8);
    pk->b = arg1 >> 16;
    v = 0;
    pk->a = v;
    pk->d = v;
    pk->e = v;
    GObj_InitUserData((void *)h, 5, fn_80097B88, pk);
    GObj_SetupGXLink(h, fn_800B34CC, arg0, (u8)arg1);
    HSD_LObjAddAnimAll((void *)obj, 0);
    HSD_LObjReqAnimAll((void *)obj, lbl_80200FA8);
    o = (s32 *)obj;
    switch ((arg1 >> 8) & 0xFF) {
    case 1:
        sp24 = lbl_8020105C;
        if (o == NULL) {
        } else {
            v = o[3];
        }
        sp18 = sp24;
        HSD_LObjSetColor(v, &sp18);
        break;
    case 2:
        sp20 = lbl_80201060;
        if (o == NULL) {
        } else {
            v = o[3];
        }
        sp14 = sp20;
        HSD_LObjSetColor(v, &sp14);
        break;
    case 3:
        sp1c = lbl_80201064;
        if (o == NULL) {
        } else {
            v = o[3];
        }
        sp10 = sp1c;
        HSD_LObjSetColor(v, &sp10);
        break;
    }
    HSD_GObj_SetupProc((void *)h, fn_800B1104, 0);
    return h;
}

s32 fn_80097E1C(void *arg0) {
    u32 *p = *(u32 **)((char *)arg0 + 8);
    s32 i = 0;
    while (*p != 0) {
        p++;
        i++;
    }
    return i;
}

s32 fn_80097E40(s32 arg0, s32 arg1, u32 arg2) {
    extern void fn_800B34CC(void);
    extern void fn_800B1104(void);
    extern void fn_800B1108(void);
    extern s32 fn_800B36B4(void *);
    extern f32 lbl_80200FA8;
    E97E40 **list;
    s32 w;
    E97E40 **p;
    s32 obj;
    s32 i;
    s32 n;
    H97E40 *h;
    P97E40 *pk;
    h = fn_8000F478(arg1, 1);
    if (h == NULL) {
        return 0;
    }
    list = h->unk28->list;
    p = list;
    n = 0;
    while (*p != NULL) {
        p++;
        n++;
    }
    for (i = 0; i < n; i++) {
        w = GObj_Create(0x6000, 10, 0x80);
        obj = fn_800B36B4(*(void **)list[i]);
        fn_801631CC(w, lbl_8020000A, obj);
        pk = (P97E40 *)fn_80007870(lbl_801A8760, 8);
        pk->b = arg2 >> 16;
        pk->a = 0;
        pk->d = 0;
        pk->e = 0;
        GObj_InitUserData((void *)w, 5, fn_80097B88, pk);
        GObj_SetupGXLink(w, fn_800B34CC, arg0, 0x80);
        if (list[i]->unk4 != NULL) {
            u32 **q = list[i]->unk4;
            s32 c = 0;
            u32 **r = q;
            while (*r != NULL) {
                c++;
                r++;
            }
            if (0 < c) {
                HSD_LObjAddAnimAll((void *)obj, (s32)q[c - 1]);
            }
            HSD_LObjReqAnimAll((void *)obj, lbl_80200FA8);
            HSD_GObj_SetupProc((void *)w, fn_800B1108, 0);
        } else {
            HSD_LObjAddAnimAll((void *)obj, 0);
            HSD_LObjReqAnimAll((void *)obj, lbl_80200FA8);
            HSD_GObj_SetupProc((void *)w, fn_800B1104, 0);
        }
    }
    return n;
}

void fn_80098018(s32 arg0) {
    extern s32 __OSCurrHeap;
    extern s32 lbl_801FF6AC;
    extern u32 lbl_801FF6B0;
    extern u8 lbl_8018960C[];
    s32 OSAllocFromHeap(s32, s32);
    void OSFreeToHeap(s32, s32);
    void GXBegin(s32, s32, s32);
    void GXBeginDisplayList(s32, s32);
    u32 GXEndDisplayList();
    void GXCallDisplayList(s32, u32);
    void DCFlushRange(s32, s32);
    void DCInvalidateRange(s32, s32);
    s32 i;

    switch (arg0) {
    case 0: case 1: case 2: case 4: case 5:
        lbl_801FF6AC = OSAllocFromHeap(__OSCurrHeap, 0xA0);
        DCInvalidateRange(lbl_801FF6AC, 0xA0);
        GXBeginDisplayList(lbl_801FF6AC, 0x80);
        GXBegin(0x98, 0, 0xE);
        for (i = 0; i < 0xE; i++) {
            GXWGFifoF.u8 = i;
            GXWGFifoF.u8 = i;
            GXWGFifoF.u8 = i;
        }
        lbl_801FF6B0 = GXEndDisplayList();
        DCFlushRange(lbl_801FF6AC, 0xA0);
        *(u16 *)(lbl_8018960C + 0xE) = lbl_801FF6B0 >> 5;
        *(s32 *)(lbl_8018960C + 0x10) = lbl_801FF6AC;
        break;
    case 6: case 7: case 8:
        GXCallDisplayList(lbl_801FF6AC, lbl_801FF6B0);
        break;
    case 14: case 15:
        OSFreeToHeap(__OSCurrHeap, lbl_801FF6AC);
        break;
    }
}

void fn_800981B4(void) {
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

void fn_80098540(s32 arg0, s32 arg1) {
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
        lbl_801FF6A8 = (s32)lbl_801FF6BC + 0x40000000;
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
        fn_800981B4();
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
extern s32 fn_8009F248(u8, u32);
extern s32 fn_800B3714();
void fn_80098BCC(s32 arg0, s32 arg1, u32 arg2) {
    s32 sp20[2];
    s32 sp1C;
    u32 ***obj;
    u32 **p;
    u32 **arr;
    s32 i;
    s32 n28;
    s32 n29;
    u8 *r23;
    u32 j;
    s32 *e;
    u32 h;
    u8 *t;

    t = fn_8000F478(arg1, 1);
    if (t == 0) return;
    obj = *(u32 ****)(t + 0x28);
    i = 0;
    arr = *obj;
    p = arr + i;
    for (; i < fn_800101EC((u32 **)obj); i++, p++) {
        n28 = fn_800B3714(**p);
        n29 = GObj_Create(0x8000, 0x1E, 0x80);
        fn_801631CC(n29, lbl_80200009, n28);
        if (arg2 == 0) {
            r23 = (u8 *)fn_8009F248(5, n29);
            for (j = 0; j < *(u32 *)(r23 + 0x14); j++) {
                e = (*(s32 ***)(r23 + 0x18))[j];
                if (e != 0) {
                    h = e ? e[2] : 0;
                    if (h != 0) {
                        HSD_MObjSetFlags(h, fn_8013DFC8(h) | 0x40000000);
                        HSD_MObjCompileTev(h);
                    }
                }
            }
        }
        GObj_SetupGXLink(n29, HSD_GObj_JObjCallback, arg0, 0x80);
        fn_8014C584(n28, sp20, &sp1C);
    }
}

void fn_80098D20(u8 *arg0, Out98 *arg1) {
    extern void fn_800B116C(void);
    extern u32 fn_800B1188(s32);
    extern void fn_800B11CC(u32, u32, s32);
    extern void fn_800B12B8(u32, s32);
    extern Node98 **OSAllocFromHeap(s32, s32);
    extern Node98 *HSD_JObjGetDObj(void);
    extern void DCInvalidateRange(void *, s32);
    extern s32 __OSCurrHeap;
    extern f32 lbl_80200FA8;
    s32 pad[2];
    u32 n;
    s32 off;
    u32 var_r29;
    u32 i, cnt;
    Node98 *p;
    arg1->b = 0;
    arg1->a = 0;
    arg1->d = 0;
    arg1->c = 0;
    arg1->f = lbl_80200FA8;
    arg1->u0 = 0;
    arg1->u1 = 0;
    if (arg0 != 0) {
        var_r29 = *(u32 *)(arg0 + 0x28);
    }
    if (var_r29 != 0) {
        fn_800B116C();
        fn_800B12B8(var_r29, 0xFF);
        n = fn_800B1188(0);
        arg1->count = fn_800B1188(1);
        arg1->arr = OSAllocFromHeap(__OSCurrHeap, arg1->count * 4);
        DCInvalidateRange(arg1->arr, arg1->count * 4);
        cnt = 0;
        off = cnt * 4;
        for (i = 0; i < n; i++) {
            s32 k;
            fn_800B116C();
            fn_800B11CC(var_r29, i, 0);
            p = HSD_JObjGetDObj();
            k = off;
            while (p != 0) {
                if (cnt >= arg1->count) break;
                cnt++;
                *(Node98 **)((u8 *)arg1->arr + k) = p;
                k += 4;
                off += 4;
                p = p ? p->next : 0;
            }
        }
    } else {
        arg1->count = 0;
        arg1->arr = 0;
    }
}

/* initial values of the locals in fn_80098E58, one group per debug primitive (part of lbl_80179DA8) */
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

extern void fn_800085D0();
s32 fn_80098E58(s32 *arg0, u32 arg1) {
    extern void fn_800085D0(void);
    extern void fn_800AB7C4(GridVtx *, GridVtx *, s32, s32, s8, s32);
    extern void fn_800AB8D0(GridVtx *, u32 *, u16, u8, u16);
    extern void fn_800ABDBC(u16, GridVtx *, f32 *, s32, u32, s32, void *, u16, f32);
    extern void fn_800AC820(void *, s32, void *, void *, void *, u16, u32, s32, u16);
    extern void fn_800AEDB8(void *, void *, f32);
    extern void fn_800AF0DC(s32, void *, GridVtx *, GridVtx *, u32, u32);
    extern void fn_800AEFC4(void *, GridVtx *, s32, f32);
    extern void fn_800AF63C(s32, GridVtx *, s32, f32);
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
            fn_800AB7C4(&start, &end, 0xFF000040, 0xFFFF, 6, 0);
        }
        {
            Fan98E58 fan = t->fan;
            FanColors98E58 colors = t->fanColors;
            fn_800AB8D0(fan.v, colors.c, 5, 6, 0x200);
        }
        {
            GridVtx pos = t->spritePos;
            f32 size[2] = { 32.0f, 32.0f };
            SpriteUV98E58 uv = t->spriteUV;
            fn_800ABDBC(1, &pos, size, -0x40, 0x10000000, lbl_801FF6D0 << 8, NULL, 0x636, 0.0f);
            uv.st[0][1] += lbl_801FF6CC;
            uv.st[1][1] += lbl_801FF6CC;
            uv.st[2][1] += lbl_801FF6CC;
            uv.st[3][1] += lbl_801FF6CC;
            fn_800ABDBC(0x71, &pos, size, -0xC0, 0x9010, (lbl_801FF6D0 << 8) | 0x10000, &uv, 0x236, 0.0f);
            pos.x = 64.0f;
            uv.st[0][0] += lbl_801FF6CC;
            uv.st[1][0] += lbl_801FF6CC;
            uv.st[2][0] += lbl_801FF6CC;
            uv.st[3][0] += lbl_801FF6CC;
            fn_800ABDBC(0x31, &pos, size, -0xC0, 0x9010, (lbl_801FF6D0 << 8) | 0x20000, &uv, 0x236, 0.0f);
            pos.x = -64.0f;
            fn_800ABDBC(9, &pos, size, -0xC0, 0x4000, 0, NULL, 0x236, (f32)(lbl_801FF6C8 * 8 % 360));
            pos.z += 64.0f;
            fn_800ABDBC(9, &pos, size, -0xC0, 0x4000, 0, NULL, 0x236, (f32)(lbl_801FF6C8 * 8 % 360));
            pos.z += 64.0f;
            fn_800ABDBC(9, &pos, size, -0xC0, 0x4000, 0, NULL, 0x236, (f32)(lbl_801FF6C8 * 8 % 360));
            pos.z += 64.0f;
            fn_800ABDBC(9, &pos, size, -0xC0, 0x4000, 0, NULL, 0x236, (f32)(lbl_801FF6C8 * 8 % 360));
            pos.x = 128.0f;
            pos.z = 0.0f;
            fn_800ABDBC(0x29, &pos, size, -0xC0, 0x9010, (lbl_801FF6D0 << 8) | 0x50000, NULL, 0x236, (f32)(lbl_801FF6C8 * 8 % 360));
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
            rot[0] = rot[1] = 0.0f;
            rot[2] = 0.0f;
            rot[3] = (f32)(lbl_801FF6C8 % 360);
            pos[0] = pos[1] = 0.0f;
            pos[2] = -64.0f;
            scale[0] = 0.9f;
            scale[1] = 0.9f;
            fn_800AC820(&strip, -0x80, scale, rot, pos, 10, 0x10000000, 0, 0x716);
        }
        {
            GridVtx boxMin = t->boxMin;
            GridVtx boxMax = t->boxMax;
            f32 mtx[3][4];
            PSMTXRotRad(mtx, 'y', 0.017453292f * (f32)(lbl_801FF6C8 * 8 % 360));
            mtx[0][3] = 0.0f;
            mtx[1][3] = -32.0f;
            mtx[2][3] = 32.0f;
            fn_800AEDB8(NULL, mtx, 1.0f);
            fn_800AF0DC(0, mtx, &boxMin, &boxMax, -1, 0x1C0000);
        }
        {
            GridVtx centre = t->centre;
            fn_800AEFC4(NULL, &centre, -0x80, 1.0f);
            fn_800AF63C(0, &centre, -1, 16.0f);
        }
        {
            GridVtx *quad = (GridVtx *)(b + 0xC600);
            f32 x = lbl_801FEBA0 / 640.0f;
            f32 y = lbl_801FEBA4 / 480.0f;
            f32 w = (f32)lbl_801FEBA8 / 640.0f;
            f32 h = (f32)lbl_801FEBA8 / 480.0f;
            quad[0].x = x - w * 0.5f;
            quad[0].y = y - h * 0.5f;
            quad[1].x = x + w * 0.5f;
            quad[1].y = y - h * 0.5f;
            quad[2].x = x - w * 0.5f;
            quad[2].y = y + h * 0.5f;
            quad[3].x = x + w * 0.5f;
            quad[3].y = y + h * 0.5f;
        }
        break;
    case 0xF0:
        *arg0 = 0xF1;
    case 0xF1:
        fn_800085D0();
        break;
    }
    return 0;
}

s32 fn_80099704(s32 *arg0, u32 arg1) {
    extern void fn_800085D0(void);
    extern void fn_800A5F34(s32, s32);
    extern void fn_800A5FDC(s32);
    extern void fn_800A600C(s32, s32);
    extern void fn_800A6024(s32);
    extern void fn_800A6038(s32, s32);
    extern void fn_800A60EC(s32, f32);
    extern void fn_800A6218(void);
    extern void fn_800A6B0C(void *);
    extern void fn_800A71CC(s32, s32);
    extern void fn_800A73DC(s32);
    extern void fn_800A76F0(s32, s32);
    extern void fn_800A8158(s32, s16, s32, s32);
    extern void fn_800A8278(s32, s32);
    extern void fn_800A834C(void);
    extern void fn_800A83C0(s32, s32, s32, s32, s32, s32, s32);
    extern void fn_800AB444(s32);
    extern void fn_800AB470(s32);
    extern void fn_800AD040(void *, s32, f32 *, s32, s32, s32, s32, f32, f32);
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
        fn_800A76F0(0x10, 0x40);
        fn_800A71CC(0x10, 0x10);
        fn_800A73DC(-0x80);
        fn_800A6B0C(&lbl_801FEBAC);
        fn_800A6B0C(&lbl_801FEBB4);
        fn_800A8158((lbl_801FF6D4 % 640) - 0x80, lbl_801FF6D4 % 640, 0xF0, 0x140);
        fn_800A83C0(0x4000, (lbl_801FF6D4 % 640) - 0x88, 0xE8, -0x80, 0x90, 0x60, 0);
        fn_800A8278((lbl_801FF6D4 % 640) - 0x80, 0x170 - (u8)lbl_801FF6D4);
        fn_800A6B0C(&lbl_801FEBBC);
        fn_800A6B0C(b + 0xC6D4);
        fn_800A6B0C(&lbl_801FEBC4);
        fn_800A8158(0x140, 0x1C0, 0x12C, 0x17C);
        fn_800A83C0(0, 0x138, 0x124, 0x80, 0x90, 0x60, 0);
        fn_800A8278(0x140, 0x1AC - (u8)lbl_801FF6D4);
        fn_800A6B0C(&lbl_801FEBBC);
        fn_800A6B0C(b + 0xC6E0);
        fn_800A6B0C(b + 0xC6EC);
        fn_800A6B0C(b + 0xC6F8);
        fn_800A6B0C(&lbl_801FEBCC);
        fn_800A834C();
        fn_800A8158(0, 0, 0, 0);
        fn_800A6B0C(b + 0xC6D4);
        fn_800A6B0C(&lbl_801FEBC4);
        fn_800A6B0C(b + 0xC6D4);
        fn_800A6B0C(&lbl_801FEBCC);
        fn_800A834C();
        fn_800A8158(0, 0x280, 0, 0x1E0);
        fn_800A6B0C(&lbl_801FEBB4);
        fn_800A6B0C(&lbl_801FEBD4);
        fn_800A5F34(0x4000, 0);
        fn_800A600C(0x140, 0xF0);
        fn_800A5FDC(0x4000);
        fn_800A6218();
        fn_800A5F34(0x9010, 4);
        fn_800A600C(0x140, 0xF0);
        fn_800A6038(0x2D0, 0x2D0);
        fn_800A6024(-0x2710);
        {
            f32 t = lbl_802010C0;
            fn_800A60EC(0x200, t);
        }
        fn_800A60EC(0x800, (f32)(lbl_801FF6D4 * 2));
        fn_800A6218();
        if (lbl_801AA1F8[0] == 0) {
            f32 k = lbl_802010C4;
            *(f32 *)(b + 0xC6C8) = k * *(f32 *)(lbl_801A8C74 + 4) + *(f32 *)(b + 0xC6C8);
            *(f32 *)(b + 0xC6D0) = -(k * *(f32 *)(lbl_801A8C74 + 8) - *(f32 *)(b + 0xC6D0));
        }
        sp10[0] = lbl_80200FBC;
        sp10[1] = lbl_80200FBC;
        fn_800AB444(1);
        fn_800AD040(b + 0xC6C8, -1, sp10, 0x20, 0x10000000, 0, 0x700, lbl_802010A4, lbl_80200FA8);
        fn_800AB470(-2);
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
        fn_800085D0();
        break;
    }
    return 0;
}

int fn_80099AF8(void *arg0, unsigned arg1) {
    if (arg1 != 0) {
        if (arg1 & 1) {
            *(int *)arg0 = 0xF0;
            return 1;
        }
        return 0;
    }
    return 0;
}

extern f32 lbl_80200FA8, lbl_802010DC, lbl_80201074, lbl_80201018, lbl_802010D4, lbl_80201080, lbl_802010E0, lbl_802010E4, lbl_802010E8;
void fn_800B1A68(s16, u16);
void fn_800B1ACC(s16);
void fn_800B1AE0(u32, f32, f32);
void fn_800B1B6C(u32, f32, f32, f32);
void fn_800B1C04(s8);
void fn_800B1C2C(s32);
u8 fn_800B1C88(void);
u16 fn_800B1CA4(void);
s32 fn_8009A770(s32 *p, u32 arg1) {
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
                fn_800B1A68(0, 0x1438);
                fn_800B1B6C(1, lbl_802010DC, lbl_80200FA8, lbl_80200FA8);
                fn_800B1B6C(2, lbl_80201074, lbl_80200FA8, lbl_80200FA8);
                break;
            case 2: case 3:
                fn_800B1A68(0, 0x1438);
                fn_800B1B6C(1, lbl_80201018, lbl_80200FA8, lbl_80200FA8);
                fn_800B1B6C(2, lbl_80201074, lbl_80200FA8, lbl_80200FA8);
                break;
            case 4: case 5:
                fn_800B1A68(0, 0x14B8);
                fn_800B1B6C(1, lbl_802010DC, lbl_80200FA8, lbl_80200FA8);
                fn_800B1B6C(2, lbl_80201074, lbl_80200FA8, lbl_80200FA8);
                break;
            case 6: case 7:
                fn_800B1A68(0, 0x1428);
                fn_800B1B6C(1, lbl_802010DC, lbl_80200FA8, lbl_80200FA8);
                break;
            case 8: case 9:
                fn_800B1A68(0, 0x1428);
                fn_800B1B6C(1, lbl_80201018, lbl_80200FA8, lbl_80200FA8);
                break;
            case 10: case 11:
                fn_800B1A68(0, 0x14A8);
                fn_800B1B6C(1, lbl_802010DC, lbl_80200FA8, lbl_80200FA8);
                break;
            }
            fn_800B1B6C(0, lbl_80200FA8, lbl_802010DC, lbl_802010D4);
            fn_800B1B6C(3, lbl_80201080, lbl_802010E0, lbl_802010E4);
            fn_800B1C04(2);
            fn_800B1ACC(0x78);
        }
        if (fn_800B1C88() & 8) {
            if (!(fn_800B1C88() & 1)) {
                switch (p[1]) {
                case 0: case 2: case 4: case 6: case 8: case 10:
                    fn_800B1AE0(3, lbl_802010E8, lbl_802010E4);
                    break;
                case 1: case 3: case 5: case 7: case 9:
                    break;
                }
            } else if (fn_800B1CA4() <= 0x3C) {
                fn_800B1AE0(3, lbl_80201080, lbl_802010D4);
                fn_800B1AE0(0, lbl_80200FA8, lbl_802010D4);
                fn_800B1C2C(0x800);
            }
        }
        break;
    case 0xF0:
        p[0] = 0xF1;
    case 0xF1:
        fn_800085D0(p);
        break;
    }
    return 0;
}

extern char lbl_80189460[];
extern char lbl_801FEBDC, lbl_801FEBE4, lbl_801FEBEC, lbl_801FEBF4, lbl_801FEBFC;
extern f32 lbl_802010EC, lbl_802010F0, lbl_802010F4;
void fn_800AEDB8(void *, void *, f32);
void fn_8009AA78(F9AA78 *p) {
    s32 i;
    s32 *pa = &p->f64;
    s32 *pb = &p->f68;
    s32 *pc = &p->f6C;
    s32 *pf = &p->f60;
    f32 *pq = p->f74;
    char *s = lbl_80189460;
    fn_8000885C(p->f8, p->fA, 0);
    fn_80008910(lbl_802010EC, lbl_802010F0);
    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
    fn_80008924(s + 0xC76C);
    fn_80008924(s + 0xC77C, *pf & 1);
    for (i = 0; i < 7; i++) {
        if (i == p->f10) {
            fn_80008924(&lbl_801FEBDC);
        } else {
            fn_80008924(&lbl_801FEBE4);
        }
        switch (i) {
        case 0:
            fn_80008924(s + 0xC78C, *pa);
            break;
        case 1:
            fn_80008924(s + 0xC79C, *pb);
            break;
        case 2:
            fn_80008924(s + 0xC7AC);
            switch (*pc) {
            case 0:
                fn_80008924(&lbl_801FEBEC);
                break;
            case 1:
                fn_80008924(&lbl_801FEBF4);
                break;
            case 2:
                fn_80008924(&lbl_801FEBFC);
                break;
            }
            break;
        case 3:
            fn_80008924(s + 0xC7B8, pq[0]);
            break;
        case 4:
            fn_80008924(s + 0xC7CC, pq[1]);
            break;
        case 5:
            fn_80008924(s + 0xC7E0, pq[2]);
            break;
        case 6:
            fn_80008924(s + 0xC7F4, pq[3]);
            break;
        }
    }
    if (p->f84 != NULL) {
        fn_800AEDB8(0, p->f84, lbl_802010F4);
    }
    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
    fn_80008910(lbl_802010F0, lbl_802010F0);
    fn_8000885C(0, 0, 1);
}

s32 fn_8009ACAC(u8 *arg0, u32 arg1) {
    extern u8 lbl_801A8C74[];
    extern f32 lbl_80200FA8;
    extern f32 lbl_80200FB8;
    extern f32 lbl_80201080;
    extern void fn_800B16DC(void *, void *, s32, s32);
    extern void fn_800B19FC(void *, s32, s32);
    extern void fn_800B20B0(void *, s32);
    extern s32 fn_800B10FC();
    extern void fn_800B0A8C(void *);
    extern void fn_800B2094(void *, void *);
    extern void fn_800B178C(void *, s32, s32);
    extern void fn_800B78F8(void *, void *);
    extern void fn_800B1894(void *, s32, s32);
    extern void fn_800B1918(void *, f32, f32);
    extern void fn_800B1A2C(void *);
    s32 *p64 = (s32 *)(arg0 + 0x64);
    s32 *p68 = (s32 *)(arg0 + 0x68);
    s32 *p6C = (s32 *)(arg0 + 0x6C);
    s32 *p60 = (s32 *)(arg0 + 0x60);
    f32 *p74 = (f32 *)(arg0 + 0x74);
    u8 *o108;
    u8 *e;
    u8 *c;
    s32 sw;
    s32 m;
    f32 v[4];

    if (arg1 != 0) {
        if (arg1 & 1) {
            *(s32 *)arg0 = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (*(s32 *)arg0) {
    case 0:
        fn_800B16DC(arg0, (void *)fn_8009AA78, 0, 0x108);
        *p64 = 0;
        *p68 = 0;
        *p6C = 0;
        *(s32 *)(arg0 + 0x70) = 0;
        *(s32 *)arg0 = *(s32 *)arg0 + 1;
        break;
    case 1:
        if (lbl_801A8C34[9] & 0x10) {
            fn_800B19FC(arg0 + 0x14, 0x200, 1);
        }
        if (!(*(u32 *)(arg0 + 0x14) & 1)) {
            break;
        }
        c = *(u8 **)((u8 *)&lbl_801AAFF8 + *p64 * 4 + 0x668);
        if (c == 0) {
            break;
        }
        o108 = *(u8 **)(c + 0x108);
        if (o108 == 0) {
            break;
        }
        if (*p68 >= *(s32 *)(o108 + 0x34)) {
            *p68 = 0;
        }
        e = *(u8 **)(o108 + 0x38) + *p68 * 0xB4;
        *p60 = *(s32 *)e;
        if (*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) != 0 && lbl_801AA1F8[0] == 0) {
            u8 *s;
            if (*(u32 *)(lbl_801A8C74 + 0x28) & 0x400) {
                *(s32 *)(arg0 + 0x70) ^= 1;
            }
            s = *(u8 **)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x30);
            if (s != 0) {
                if (*(s32 *)(s + 4) != 0x10) {
                    *(s32 *)(lbl_801A8D78 + 0x60) = 0;
                    *(s32 *)(lbl_801A8D78 + 0x64) = 0x10;
                    fn_800083E8(0x400);
                }
                fn_800B20B0(*(u8 **)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x30), 1);
                if (!(*(u32 *)(arg0 + 0x70) & 1) && *(u8 **)(e + 0xA8) != 0) {
                    fn_800B10FC();
                    fn_800B0A8C(v);
                    fn_800B2094(*(u8 **)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x30), v);
                }
            }
        }
        if (*(s32 *)(o108 + 0x34) != 0) {
            fn_800B178C(arg0 + 0x10, 1, 7);
            if (*(u8 **)(e + 0xA8) != 0) {
                *(s32 *)(arg0 + 0x84) = fn_800B10FC();
            }
            switch (*p6C) {
            case 0:
                if (!(lbl_801A8C34[9] & 0x10)) {
                    fn_800B78F8(p74, e + 0x24);
                } else {
                    p74[0] = *(f32 *)(e + 0x24);
                    p74[1] = *(f32 *)(e + 0x28);
                    p74[2] = *(f32 *)(e + 0x2C);
                    p74[3] = *(f32 *)(e + 0x30);
                }
                break;
            case 1:
                p74[0] = *(f32 *)(e + 4);
                p74[1] = *(f32 *)(e + 8);
                p74[2] = *(f32 *)(e + 0xC);
                p74[3] = *(f32 *)(e + 0x10);
                break;
            case 2:
                p74[0] = *(f32 *)(e + 0x14);
                p74[1] = *(f32 *)(e + 0x18);
                p74[2] = *(f32 *)(e + 0x1C);
                p74[3] = *(f32 *)(e + 0x20);
                break;
            }
            sw = *(s32 *)(arg0 + 0x10);
            m = *p6C;
            switch (sw) {
            case 0:
                fn_800B1894(p64, 1, 2);
                *(s16 *)(arg0 + 8) = *p64 * 0x140 + 0x10;
                break;
            case 1:
                fn_800B1894(p68, 1, *(s32 *)(o108 + 0x34));
                break;
            case 2:
                fn_800B1894(p6C, 1, 3);
                break;
            default:
                if (m != 0) {
                    fn_800B1918(arg0 + (sw - 3) * 4 + 0x74, lbl_80200FB8, lbl_80200FA8);
                } else {
                    fn_800B1918(arg0 + (sw - 3) * 4 + 0x74, lbl_80201080, lbl_80200FA8);
                }
                break;
            }
            switch (m) {
            case 0:
                if (!(lbl_801A8C34[9] & 0x10)) {
                    fn_800B7A10((f32 *)(e + 0x24), p74);
                } else {
                    *(f32 *)(e + 0x24) = p74[0];
                    *(f32 *)(e + 0x28) = p74[1];
                    *(f32 *)(e + 0x2C) = p74[2];
                    *(f32 *)(e + 0x30) = p74[3];
                }
                break;
            case 1:
                *(f32 *)(e + 4) = p74[0];
                *(f32 *)(e + 8) = p74[1];
                *(f32 *)(e + 0xC) = p74[2];
                *(f32 *)(e + 0x10) = p74[3];
                break;
            case 2:
                *(f32 *)(e + 0x14) = p74[0];
                *(f32 *)(e + 0x18) = p74[1];
                *(f32 *)(e + 0x1C) = p74[2];
                *(f32 *)(e + 0x20) = p74[3];
                break;
            }
        }
        fn_800B1A2C(arg0);
        break;
    case 0xF0:
        *(s32 *)arg0 = 0xF1;
    case 0xF1:
        fn_800085D0(arg0);
        break;
    }
    return 0;
}

s32 fn_8009B144(s32 arg0, s32 arg1, s32 arg2, u8 *arg3) {
    void fn_800A3F68(void *);
    void fn_800A537C(s32);
    void fn_800A561C(s32, s32);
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
    fn_800A3F68(lbl_80195C84);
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
    fn_800A537C(0);
    fn_800A561C(0x16, 0);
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

s32 fn_8009B3A4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4) {
    void fn_800A3F68(void *);
    void fn_800A537C(s32);
    void fn_800A561C(s32, s32);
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
    s32 temp_r27;
    u16 v;
    s32 n;

    v = *(u16 *)(arg4 + 0x36);
    for (n = 0; n < 8; n++) {
        if (!(v & 3)) {
            break;
        }
        v = v >> 2;
    }
    if (arg2 >= n) {
        return 1;
    }
    fn_800A3F68(lbl_80195CE4);
    PSMTXIdentity(sp50);
    GXSetNumTexGens(1);
    GXLoadTexMtxImm(sp50, 0x1E, 1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXInvalidateTexAll();
    temp_r27 = arg3 + *(s32 *)(arg4 + 0x44 + arg2 * 4);
    if (((*(u16 *)(arg4 + 0x34) >> (arg2 * 2)) & 3) == 1) {
        GXInitTlutObj(sp44, arg3 + *(s32 *)(arg4 + 0x64), 2, 0x100);
        GXLoadTlut(sp44, 0);
        GXInitTexObjCI(sp24, temp_r27, 0x20, 0x20, 9, 0, 0, 0, 0);
    } else {
        GXInitTexObj(sp24, temp_r27, 0x20, 0x20, 5, 0, 0, 0);
    }
    GXLoadTexObj(sp24, 0);
    GXInitTexObjLOD(sp24, 5, 1, 0, 0, 0, lbl_80200FA8, lbl_80200FA8, lbl_80200FA8);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    fn_800A537C(0);
    fn_800A561C(0x16, 0);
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

void fn_8009B6B0(void *arg0) {
    extern void fn_800087DC(s32, s32);
    extern void fn_8000885C(s16, s16, s32);
    extern void fn_800088F4(s32, s32, s32, s32);
    extern void fn_80008924(char *, ...);
    extern void fn_80008AA0(u32, char *, ...);
    extern s32 fn_800BDA5C(s32);
    extern s32 fn_800BDB00(s32);
    extern u16 fn_800BDB34(s32);
    extern s32 fn_800BDB44(s32);
    extern s32 fn_800BF208(s32);
    extern u16 OSGetFontEncode(void);
    extern char lbl_80189460[];
    extern char lbl_801FEC04[4], lbl_801FEC0C[4], lbl_801FEC14[4], lbl_801FEC18[4], lbl_801FEC1C[4];
    extern char lbl_801FEC24[4], lbl_801FEC2C[4], lbl_801FEC34[4], lbl_801FEC3C[4], lbl_801FEC44[4], lbl_801FEC4C[4];
    char *b = lbl_80189460;
    u8 *p = arg0;
    s32 a, t, n;
    u8 *e;
    s32 i;

    fn_8000885C(*(s16 *)(p + 8), *(s16 *)(p + 0xA), 0);
    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
    fn_80008924(b + 0xC8E4);
    if (OSGetFontEncode() == 1) {
        fn_80008924(lbl_801FEC04);
    } else {
        fn_80008924(b + 0xC8F4);
    }
    fn_80008924(b + 0xC900, *(s32 *)(p + 0x24));
    if (fn_800BDA5C(*(s32 *)(p + 0x24)) != 0) {
        fn_80008924(lbl_801FEC0C);
    } else {
        fn_80008924(lbl_801FEC14);
    }
    fn_80008924(b + 0xC914);
    if (fn_800BDB00(*(s32 *)(p + 0x24)) != 0) {
        fn_80008924(lbl_801FEC0C);
        return;
    }
    fn_80008924(lbl_801FEC14);
    if (*(s32 *)(p + 0x10) == -1) {
        t = *(s32 *)(p + 0x14);
        if (t & 1) {
            if (t & 2) {
                fn_80008AA0(0xFF0000FF, b + 0xC924);
                if (*(u32 *)(p + 0xC) == 1) {
                    fn_80008924(lbl_801FEC14);
                    return;
                }
                if (*(u32 *)(p + 0xC) == 2) {
                    fn_80008924(lbl_801FEC0C);
                    return;
                }
                fn_80008924(lbl_801FEC18);
                return;
            }
            fn_80008924(lbl_801FEC1C);
            if (*(s32 *)(p + 0x18) != 0) {
                fn_80008924(b + 0xC930);
                return;
            }
            fn_80008924(b + 0xC940);
            return;
        }
        fn_80008AA0(0xFFFF00FF, lbl_801FEC1C);
        return;
    }
    a = fn_800BDB44(*(s32 *)(p + 0x24));
    fn_80008924(b + 0xC950, (s32)fn_800BDB34(*(s32 *)(p + 0x24)), a);
    t = *(s32 *)(p + 0x14);
    if (t & 1) {
        switch (*(s32 *)(p + 0x10)) {
        case 0:
            fn_80008924(b + 0xC978, *(s32 *)(p + 0x6C));
            fn_80008924(b + 0xC984, *(s32 *)(p + 0x64) / 8192, *(s32 *)(p + 0x64), *(s32 *)(p + 0x68));
            n = *(s32 *)(p + 0x28);
            e = *(u8 **)(p + 0x88);
            switch (n) {
            case 2:
                fn_800087DC(0x20, *(s32 *)(p + 0x44));
                i = 0;
                e = e + i * 0x6C;
                for (; i < *(s32 *)(p + 0x6C); e += 0x6C, i++) {
                    if (*(s32 *)(p + 0x18) == i) {
                        fn_80008AA0(0xFFFF00FF, b + 0xC9B0, e, *(u32 *)(e + 0x20) >> 13);
                    } else {
                        fn_80008924(b + 0xC9B0, e, *(u32 *)(e + 0x20) >> 13);
                    }
                }
                return;
            case 3: {
                u8 *q = e + *(s32 *)(p + 0x18) * 0x6C;
                fn_80008AA0(0xFFFF00FF, b + 0xC9B0, q, *(u32 *)(q + 0x20) >> 13);
                i = 0;
                do {
                    switch (i) {
                    case 0:
                        if (*(s32 *)(p + 0x34) == i) fn_80008AA0(0xFFFF00FF, b + 0xC9C0);
                        else fn_80008924(b + 0xC9C0);
                        break;
                    case 1:
                        if (*(s32 *)(p + 0x34) == i) fn_80008AA0(0xFFFF00FF, b + 0xC9CC);
                        else fn_80008924(b + 0xC9CC);
                        break;
                    case 2:
                        if (*(s32 *)(p + 0x34) == i) fn_80008AA0(0xFFFF00FF, lbl_801FEC24);
                        else fn_80008924(lbl_801FEC24);
                        break;
                    case 3:
                        if (*(s32 *)(p + 0x34) == i) fn_80008AA0(0xFFFF00FF, lbl_801FEC2C);
                        else fn_80008924(lbl_801FEC2C);
                        break;
                    case 4:
                        if (*(s32 *)(p + 0x34) == i) fn_80008AA0(0xFFFF00FF, lbl_801FEC34);
                        else fn_80008924(lbl_801FEC34);
                        break;
                    }
                    i++;
                } while (i < 5);
                return;
            }
            case 4: {
                u8 *q = e + *(s32 *)(p + 0x18) * 0x6C;
                fn_80008AA0(0xFFFF00FF, b + 0xC9B0, q, *(u32 *)(q + 0x20) >> 13);
                if (*(u32 *)(p + 0x14) & 2) {
                    switch (*(s32 *)(p + 0x34)) {
                    case 0: fn_80008924(b + 0xC9D8); break;
                    case 1: fn_80008924(b + 0xC9E4); break;
                    case 2: fn_80008924(b + 0xC9F0); break;
                    case 3: fn_80008924(b + 0xC9FC); break;
                    case 4: fn_80008924(b + 0xCA08); break;
                    }
                    if (*(u32 *)(p + 0xC) == 1) {
                        fn_80008924(lbl_801FEC14);
                        return;
                    }
                    if (*(u32 *)(p + 0xC) == 2) {
                        fn_80008924(lbl_801FEC0C);
                        return;
                    }
                    fn_80008924(lbl_801FEC18);
                    return;
                }
                switch (*(s32 *)(p + 0x34)) {
                case 0: fn_80008924(b + 0xC9C0); break;
                case 1: fn_80008924(b + 0xC9CC); break;
                case 2: fn_80008924(b + 0xCA14); break;
                case 3: fn_80008924(b + 0xCA20); break;
                case 4: fn_80008924(b + 0xCA2C); break;
                }
                if (*(s32 *)(p + 0x2C) != 0) {
                    fn_80008924(b + 0xC930);
                    return;
                }
                fn_80008924(b + 0xC940);
                return;
            }
            }
            break;
        case 1:
            fn_80008924(lbl_801FEC3C);
            fn_80008924(b + 0xCA38, *(s32 *)(p + 0x84));
            fn_80008924(b + 0xC984, *(s32 *)(p + 0x64) / 8192, *(s32 *)(p + 0x64), *(s32 *)(p + 0x68));
            n = *(s32 *)(p + 0x6C);
            fn_80008924(b + 0xCA48, *(s32 *)(p + 0x70) + 1, n & 3, (n >> 4) & 0xF, fn_800BF208(n));
            if (*(u32 *)(p + 0x14) & 2) {
                fn_80008AA0(0xFF0000FF, lbl_801FEC44);
                if (*(u32 *)(p + 0xC) == 1) {
                    fn_80008924(lbl_801FEC14);
                    return;
                }
                if (*(u32 *)(p + 0xC) == 2) {
                    fn_80008924(lbl_801FEC0C);
                    return;
                }
                if (*(u32 *)(p + 0xC) == 3) {
                    fn_80008924(b + 0xCA70, *(s32 *)(p + 0x60));
                    return;
                }
                fn_80008924(lbl_801FEC18);
                return;
            } else {
                if (*(s32 *)(p + 0x18) != 0) {
                    fn_80008924(b + 0xC930);
                    return;
                }
                fn_80008924(b + 0xC940);
                return;
            }
            break;
        case 2:
            if (t & 2) {
                fn_80008AA0(0xFF0000FF, b + 0xC924);
                if (*(u32 *)(p + 0xC) == 1) {
                    fn_80008924(lbl_801FEC14);
                    return;
                }
                if (*(u32 *)(p + 0xC) == 2) {
                    fn_80008924(lbl_801FEC0C);
                    return;
                }
                fn_80008924(lbl_801FEC18);
                return;
            }
            fn_80008924(lbl_801FEC1C);
            if (*(s32 *)(p + 0x18) != 0) {
                fn_80008924(b + 0xC930);
                return;
            }
            fn_80008924(b + 0xC940);
            return;
        }
    } else {
        i = 0;
        do {
            switch (i) {
            case 0:
                if (*(s32 *)(p + 0x10) == i) fn_80008AA0(0xFFFF00FF, lbl_801FEC4C);
                else fn_80008924(lbl_801FEC4C);
                break;
            case 1:
                if (*(s32 *)(p + 0x10) == i) fn_80008AA0(0xFFFF00FF, lbl_801FEC3C);
                else fn_80008924(lbl_801FEC3C);
                break;
            case 2:
                if (*(s32 *)(p + 0x10) == i) fn_80008AA0(0xFFFF00FF, lbl_801FEC1C);
                else fn_80008924(lbl_801FEC1C);
                break;
            }
            i++;
        } while (i < 3);
    }
}

s32 fn_8009BFA0(s32 *arg0, u32 arg1) {
    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0[0] = 0xF0;
            return 1;
        }
        return 0;
    }
    return 0;
}

extern f32 lbl_802010FC;
extern f32 lbl_80201100;
s32 fn_8009D098(S9D098 *arg0, u32 arg1) {
    extern void fn_800085D0(void *);
    extern void fn_8009E198(s32);
    extern void fn_800A5F34(s16, s32);
    extern void fn_800A5FDC(s32);
    extern void fn_800A600C(s16, s16);
    extern void fn_800A6038(s16, s16);
    extern void fn_800A6050(s32);
    extern void fn_800A6218(void);
    extern void fn_800AD040(void *, s32 *, void *, s32, s32, s32, f32, f32, s32);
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
            fn_800AD040(arg0->unk28, buf, arg0->unk38, 0x20, 0x20000000, 0, arg0->unk34, lbl_80200FA8, flags);
        } else if (arg0->unk4 & 0x200) {
            fn_800AD040(arg0->unk28, buf, arg0->unk38, 0x20, 0, 0, arg0->unk34, lbl_80200FA8, flags);
        } else {
            fn_800AD040(arg0->unk28, buf, arg0->unk38, 0x20, 0x10000000, 0, arg0->unk34, lbl_80200FA8, flags);
        }
        if ((arg0->unk4 & 0x1000) && arg0->unk14 != 0) {
            fn_800A5F34(0, 0);
            fn_800A5FDC(0x46);
            fn_800A600C(0x140, 0xF0);
            fn_800A6038(0x280, 0x1E0);
            fn_800A6050(0xFF);
            fn_800A6218();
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
        fn_800085D0(arg0);
        break;
    }
    return 0;
}

extern s32 fn_8009D098(S9D098 *, u32);
extern f32 lbl_80201078;
void *fn_8009E05C(s32 arg0, f32 *arg1, f32 *arg2, f32 farg0, f32 farg1, f32 farg2) {
    f32 *p = (f32 *)fn_80007F88(0xF, fn_8009D098, 0x48);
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
    fn_800083A0(p);
    return p;
}

s32 fn_8009E198(void) {
    return 0;
}

s32 fn_8009E1A0(s32 *arg0, u32 arg1) {
    extern char lbl_80196078[];
    extern char lbl_80196088[];
    extern s32 fn_800EACF0();
    extern void *fn_800E82B4(s32);
    extern void fn_800E8C14(s32, s32);
    extern void fn_8008F00C();
    extern void fn_800085D0(void *);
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
            if (fn_800EACF0() == 5) {
                if (lbl_801A8C34[8] & 0x40001) {
                    arg0[6] = arg0[6] - 1;
                } else if (lbl_801A8C34[8] & 0x80002) {
                    arg0[6] = arg0[6] + 1;
                } else if (lbl_801A8C34[10] & 0x100) {
                    if (fn_800E82B4(arg0[6]) != 0) {
                        fn_800E8C14(arg0[6], 0);
                    }
                } else if (lbl_801A8C34[10] & 0x400) {
                    fn_8008F5E8(0x203, arg0[6], 0, 0);
                    fn_8008F5E8(0x200, arg0[6], 0, 0);
                } else if (lbl_801A8C34[10] & 0x800) {
                    fn_8008F00C();
                }
            }
            if (arg0[6] < 0xC) {
                arg0[6] = 0xC;
            }
        }
        fn_8000885C(0x10, 0x168, 0);
        fn_80008924(lbl_80196078, arg0[6]);
        r = fn_800E82B4(arg0[6]);
        if (r != 0) {
            fn_80008924(lbl_80196088, r);
        }
        fn_8000885C(0, 0, 1);
        break;
    case 0xF0:
        arg0[0] = 0xF1;
    case 0xF1:
        fn_800085D0(arg0);
        break;
    }
    return 0;
}

s32 fn_8009E38C(u32 *arg0) {
    extern char lbl_801FEC54;
    extern s32 lbl_801FF698;
    extern void fn_8009EB24(void);
    extern void fn_800B1894(u32 *, s32, s32);
    extern s32 fn_800B19CC(u32 *, s32, s32);
    extern void fn_80007420(s32);
    extern void fn_8000709C(void);
    extern void fn_800070DC(void);
    extern void fn_800072EC(void);
    extern void fn_80007564(void);
    extern void fn_800082A8(void);
    extern void fn_80008310(s32, s32);
    extern void fn_80009DF8(void);
    extern void fn_8000AC94(s32);
    extern void fn_8000AD30(void);
    extern void fn_8000EDFC(s32, s32);
    extern void fn_800105A8(void);
    extern void fn_800A3C58(s32, s32);
    extern void fn_800A3EA8(void);
    extern void fn_800A5C18(void);
    extern void fn_800B1598(u8);
    extern void fn_800B3764(void);
    extern void fn_800B37D8(void);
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
        fn_8000AC94(0);
        fn_80007420(0);
        fn_8000709C();
        fn_800A3C58(0x100, 0);
        fn_8009EB24();
        fn_800B37D8();
        *st = *st + 1;
        break;
    case 1:
        cnt = (u32 *)(lbl_801A8D78 + 0x3C);
        *cnt = 0;
        fn_800B3764();
        fn_80009DF8();
        tmp = *arg0 & 0xFF;
        fn_800B1894(&tmp, 1, 8);
        *arg0 = (*arg0 & ~0xFF) | tmp;
        fn_800087DC(0x10, 0x10);
        fn_80008924(s + 0x10000 - 0x33CC);
        fn_80008924(&lbl_801FEBE4);
        switch (*arg0 & 0xFF) {
        case 0: fn_80008924(s + 0x10000 - 0x33BC); break;
        case 1: fn_80008924(s + 0x10000 - 0x33AC); break;
        case 2: fn_80008924(s + 0x10000 - 0x33A0); break;
        case 3: fn_80008924(s + 0x10000 - 0x3394); break;
        case 4: fn_80008924(s + 0x10000 - 0x3388); break;
        case 5: fn_80008924(s + 0x10000 - 0x337C); break;
        case 6: fn_80008924(s + 0x10000 - 0x336C); break;
        case 7: fn_80008924(&lbl_801FEC54); break;
        }
        if (fn_800B19CC(arg0, 0x1000, 0) != 0) {
            *st = *st + 1;
        }
        fn_80008310(5, 0x19);
        HSD_GObj_RunProcs();
        fn_80008310(0, 5);
        fn_800A5C18();
        fn_800072EC();
        *cnt = HSD_PadGetRawQueueCount();
        while (*cnt != 0) {
            fn_80009DF8();
            fn_80008310(5, 0x19);
            HSD_GObj_RunProcs();
            fn_80008310(0, 5);
            *cnt = *cnt - 1;
        }
        break;
    case 2:
        *st = *st + 1;
        break;
    case 3:
        fn_800082A8();
        fn_800070DC();
        fn_80007564();
        fn_8000AD30();
        fn_800105A8();
        fn_8000EDFC(0xFF, 0x10000);
        fn_800A3EA8();
        i = 0x31;
        do {
            fn_800B1598(i);
        } while (--i >= 0);
        *arg0 &= ~0x200;
        *(s32 *)(lbl_801A8D78 + 0x50) = 0;
        *st = 0;
        break;
    }
    return *(s32 *)(lbl_801A8D78 + 0x5C);
}

s32 fn_8009E680(s32 arg0) {
    extern char lbl_80196120[];
    extern u32 lbl_801FF6F0;
    extern s32 lbl_801FF698;
    extern u32 lbl_80201104;
    extern int sprintf(char *, char *, ...);
    extern void fn_800BBBF8(void);
    extern void fn_800BBD34(void);
    extern s32 fn_8009E38C(u32 *);
    extern s32 fn_8009F320(void);
    extern s32 fn_8009F81C(void);
    extern s32 fn_800A31E8(void);
    extern s32 fn_800A38E0(void);
    extern s32 fn_8009FBD4(void);
    extern s32 fn_8009FDC4(void);
    extern s32 fn_8009FFB0(void);
    u32 guard[2];
    u8 *a = (u8 *)fn_80007870(lbl_801A8760, 0x64000);
    u8 *b = (u8 *)fn_80007870(lbl_801A8760, 0x64000);
    char name[0x4C];
    s32 len;
    s32 *st;
    s32 *st2;
    char *p;
    u8 *src;
    s32 i;
    guard[1] = lbl_80201104;
    if (b != 0 && a != 0) {
        src = a;
        OSGetTick();
        {
            u32 *dst = (u32 *)b;
            for (i = 0x19000; i > 0; i -= 8) {
                dst[0] = (src[3] << 24) | (src[0] << 16) | (src[2] << 8) | src[1];
                dst[1] = (src[7] << 24) | (src[4] << 16) | (src[6] << 8) | src[5];
                dst[2] = (src[11] << 24) | (src[8] << 16) | (src[10] << 8) | src[9];
                dst[3] = (src[15] << 24) | (src[12] << 16) | (src[14] << 8) | src[13];
                dst[4] = (src[19] << 24) | (src[16] << 16) | (src[18] << 8) | src[17];
                dst[5] = (src[23] << 24) | (src[20] << 16) | (src[22] << 8) | src[21];
                dst[6] = (src[27] << 24) | (src[24] << 16) | (src[26] << 8) | src[25];
                dst[7] = (src[31] << 24) | (src[28] << 16) | (src[30] << 8) | src[29];
                src += 0x20;
                dst += 8;
            }
        }
        OSGetTick();
        src = a;
        OSGetTick();
        {
            u32 *dst = (u32 *)b;
            for (i = 0x19000; i > 0; i -= 8) {
                u32 v;
                v = ((u32 *)src)[0]; dst[0] = (((v >> 16) & 0xFF00) | ((v >> 8) << 24 >> 0 & 0xFF000000)) | (v & 0xFF00) | ((v >> 16) & 0xFF);
                v = ((u32 *)src)[1]; dst[1] = (((v >> 16) & 0xFF00) | ((v >> 8) << 24 >> 0 & 0xFF000000)) | (v & 0xFF00) | ((v >> 16) & 0xFF);
                v = ((u32 *)src)[2]; dst[2] = (((v >> 16) & 0xFF00) | ((v >> 8) << 24 >> 0 & 0xFF000000)) | (v & 0xFF00) | ((v >> 16) & 0xFF);
                v = ((u32 *)src)[3]; dst[3] = (((v >> 16) & 0xFF00) | ((v >> 8) << 24 >> 0 & 0xFF000000)) | (v & 0xFF00) | ((v >> 16) & 0xFF);
                v = ((u32 *)src)[4]; dst[4] = (((v >> 16) & 0xFF00) | ((v >> 8) << 24 >> 0 & 0xFF000000)) | (v & 0xFF00) | ((v >> 16) & 0xFF);
                v = ((u32 *)src)[5]; dst[5] = (((v >> 16) & 0xFF00) | ((v >> 8) << 24 >> 0 & 0xFF000000)) | (v & 0xFF00) | ((v >> 16) & 0xFF);
                v = ((u32 *)src)[6]; dst[6] = (((v >> 16) & 0xFF00) | ((v >> 8) << 24 >> 0 & 0xFF000000)) | (v & 0xFF00) | ((v >> 16) & 0xFF);
                v = ((u32 *)src)[7]; dst[7] = (((v >> 16) & 0xFF00) | ((v >> 8) << 24 >> 0 & 0xFF000000)) | (v & 0xFF00) | ((v >> 16) & 0xFF);
                src += 0x20;
                dst += 8;
            }
        }
        OSGetTick();
    }
    if (a != 0) fn_800077F8(lbl_801A8760, (s32)a);
    if (b != 0) fn_800077F8(lbl_801A8760, (s32)b);
    sprintf(name, lbl_80196120);
    len = 0;
    p = name;
    while (*p != 0 && len < 64) {
        p++;
        len++;
    }
    lbl_801FF6F0 = (lbl_801FF6F0 & 0xFF) | 0x200;
    st = (s32 *)(lbl_801A8D78 + 0x4C);
    st[1] = 0;
    st[0] = 0;
    fn_800BBBF8();
    st2 = (s32 *)(lbl_801A8D78 + 0x5C);
    do {
        switch (lbl_801FF6F0 & 0x3FF) {
        case 0: return fn_8009E38C(&lbl_801FF6F0);
        case 1: return fn_8009F320();
        case 2: return fn_8009F81C();
        case 3: return fn_800A31E8();
        case 4: return fn_800A38E0();
        case 5: return fn_8009FBD4();
        case 6: return fn_8009FDC4();
        case 7: return fn_8009FFB0();
        default:
            *st2 = 1;
            *st = -1;
            lbl_801FF698++;
            break;
        }
    } while (*st != -1 || *st2 != 1);
    *st2 = 0;
    fn_800BBD34();
    return *st2;
}

void fn_8009EB24(void) {
    M2C_UNK fn_8009EE9C(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8009EFB8(M2C_UNK, M2C_UNK);
    M2C_UNK fn_8009F0D0(M2C_UNK, M2C_UNK);
    M2C_UNK fn_8009F248(M2C_UNK, M2C_UNK);
    M2C_UNK fn_800B3510();
    extern s32 lbl_801FEC5C;
    if ((s32) lbl_801FEC5C != 0) {
        fn_8009EE9C(0, 0, 0);
        fn_8009EFB8(0, 0);
        fn_8009F0D0(0, 0);
        fn_8009F248(0, 0);
        lbl_801FEC5C = 0;
    }
    fn_800B3510();
}

void fn_8009EB8C(void) {
    extern u32 lbl_801A8C34[];
    void fn_8014EF50(s32, s32);
    u32 pad[2];
    if (lbl_801A8C34[9] & 0x800) {
        if (lbl_801A8C34[10] & 1) {
            fn_8014EF50(1, 1);
        }
        if (lbl_801A8C34[10] & 2) {
            fn_8014EF50(0, 0);
        }
    }
}

void fn_8009EBF8(f32 *p, u32 c0, u32 c1, f32 d) {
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

void fn_8009ED64(u32 arg0, u32 arg1) {
    void fn_8009EBF8(void *, s32, s32, f32);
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
        fn_8009EBF8(sp10, -0x80, 0xFF000080, lbl_80201080);
    }
}

void fn_8009EDCC(s32 arg0) {
    extern char lbl_801ADE0C[];
    void HSD_ObjFree(void *, s32);
    HSD_ObjFree(lbl_801ADE0C, arg0);
}

void fn_8009EDF8(s32 arg0) {
    extern char lbl_801ADE38[];
    void HSD_ObjFree(void *, s32);
    HSD_ObjFree(lbl_801ADE38, arg0);
}

void fn_8009EE24(s32 arg0) {
    extern char lbl_801ADE64[];
    void HSD_ObjFree(void *, s32);
    HSD_ObjFree(lbl_801ADE64, arg0);
}

void fn_8009EE50(u32 *arg0) {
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

void *fn_8009EE9C(u8 arg0, u32 arg1, s32 arg2) {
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
                GObj_InitUserData((void *)arg1, 0, fn_8009EDCC, var_r31);
            }
        }
        break;
    }
    return var_r31;
}

void *fn_8009EFB8(u8 arg0, void *arg1) {
    extern void fn_800B08A0(void *);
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
            fn_800B08A0(var_r31 + 6);
            fn_800B08A0(var_r31 + 18);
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
            fn_800B08A0(var_r31 + 6);
            fn_800B08A0(var_r31 + 18);
            if (arg1 != 0) {
                GObj_InitUserData(arg1, 1, fn_8009EDF8, var_r31);
            }
        }
        break;
    }
    return var_r31;
}

void *fn_8009F0D0(u8 arg0, u8 *arg1) {
    extern u8 lbl_801ADDE8[];
    extern void *HSD_ObjAlloc(void *);
    extern void fn_800B116C(void);
    extern void fn_800B12B8(u8 *, s32);
    extern s32 fn_800B1188(s32);
    extern void fn_8009EE24(void);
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
                fn_800B116C();
                fn_800B12B8(var_r31, 0xFF);
                var_r30[4] = (s16)fn_800B1188(0);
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
                fn_800B116C();
                fn_800B12B8(var_r31, 0xFF);
                var_r30[4] = (s16)fn_800B1188(0);
                *(u8 **)(var_r30 + 6) = var_r31;
            } else {
                *(u8 **)(var_r30 + 6) = 0;
            }
            if (arg1 != 0) {
                GObj_InitUserData(arg1, 2, fn_8009EE24, var_r30);
            }
        }
        break;
    }
    return var_r30;
}

s32 fn_8009F248(u8 arg0, u32 arg1) {
    extern void fn_80098D20(u32, s32);
    extern s32 HSD_ObjAlloc(void *);
    extern void HSD_ObjAllocInit(void *, s32, s32);
    extern void fn_8009EE50(void);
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
            fn_80098D20(arg1, var_r31);
        }
        break;
    case 5:
        var_r31 = HSD_ObjAlloc(q + 0xA8);
        if (var_r31 != 0) {
            fn_80098D20(arg1, var_r31);
            if (arg1 != 0U) {
                GObj_InitUserData((void *)arg1, 3, fn_8009EE50, (void *)var_r31);
            }
        }
        break;
    }
    return var_r31;
}

s32 fn_8009F320(void) {
    extern void fn_8000709C(void);
    extern void fn_800070DC(void);
    extern void fn_800072EC(void);
    extern void fn_80007420(s32);
    extern void fn_80007564(void);
    extern void fn_800082A8(void);
    extern void fn_80008310(s32, s32);
    extern void fn_800083E8(s32);
    extern void fn_80009DF8(void);
    extern void fn_8000AC94(s32);
    extern void fn_8000AD30(void);
    extern void fn_8000B278(void);
    extern void fn_8000EDFC(s32, s32);
    extern void fn_800105A8(void);
    extern void fn_80098540(s32, s32);
    extern void fn_8009F554(void);
    extern void fn_800A3C58(s32, s32);
    extern void fn_800A3EA8(void);
    extern void fn_800A5C18(void);
    extern void fn_800B1598(u8);
    extern void fn_800B3764(void);
    extern void fn_800B37D8(void);
    extern void fn_800C0414(s32);
    extern void fn_800C1678(s32);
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
        fn_800A3C58(0x100, 0);
        fn_800BF774(0);
        fn_800C9A68();
        fn_8009F554();
        fn_8000AC94(1);
        fn_80007420(0);
        fn_8000709C();
        *st = *st + 1;
        fn_800B37D8();
        break;
    case 1:
        cnt = (u32 *)(lbl_801A8D78 + 0x3C);
        *cnt = 0;
        fn_800B3764();
        fn_8000B278();
        fn_80009DF8();
        if (fn_8000AD80(lbl_801A8C34) < 0) {
            *st = -1;
        }
        fn_80008310(0, 5);
        HSD_GObj_RunProcs();
        fn_80008310(5, 0x19);
        if (lbl_801A8C34[9] & 0x10) {
            if (lbl_801A8C34[10] & 0x200) {
                fn_800C0414(0);
            } else if (lbl_801A8C34[10] & 0x400) {
                fn_800C1678(0);
            }
        }
        fn_800A5C18();
        fn_800072EC();
        *cnt = HSD_PadGetRawQueueCount();
        while (*cnt != 0) {
            fn_80009DF8();
            if (fn_8000AD80(lbl_801A8C34) < 0) {
                *st = -1;
            }
            fn_80008310(0, 5);
            HSD_GObj_RunProcs();
            fn_80008310(5, 0x19);
            *cnt = *cnt - 1;
        }
        break;
    case -1:
        fn_80098018(0xE);
        fn_80098540(0xE, 0);
        fn_800083E8(1);
        fn_800082A8();
        fn_800070DC();
        fn_80007564();
        fn_8000AD30();
        fn_800105A8();
        fn_8000EDFC(0xFF, 0x10000);
        fn_800A3EA8();
        fn_800C9A6C();
        i = 0x31;
        do {
            fn_800B1598(i);
        } while (--i >= 0);
        *(s32 *)(lbl_801A8D78 + 0x5C) = 1;
        break;
    }
    pad = 0;
    return *(s32 *)(lbl_801A8D78 + 0x5C);
}

void fn_8009F554(void) {
    extern s32 *fn_80007F88(s32, void *, s32);
    extern void *fn_8001A3C4(void *, s32);
    extern void fn_80097778(s32, s32, s32);
    extern void fn_80097BB4(s32, s32);
    extern void fn_80097E40(s32, void *, s32);
    extern void fn_80098018(s32);
    extern void fn_80098540(s32, s32);
    extern void fn_80098BCC(s32, void *, s32);
    extern void fn_800A5A24(void *, s32);
    extern void HSD_GObj_SetupProc(void *, void *, s32);
    extern void *GObj_Create(s32, s32, s32);
    extern void GObj_SetupGXLink(void *, void *, s32, s32);
    extern void fn_80096D34(void), fn_80098E58(void), fn_80099704(void), fn_8009A770(void), fn_8009EB8C(void), fn_8009ED64(void), fn_800B1104(void);
    extern char lbl_80189460[];
    extern s16 lbl_801FEB90;
    extern u16 lbl_801FF69C;
    s32 z;
    s32 k;
    char *b = lbl_80189460;
    s32 m;
    void *temp_r28;
    s32 temp_r27;

    fn_80098018(0);
    fn_80098540(0, 0xFF0080);
    k = 0x10000;
    HSD_GObj_SetupProc(GObj_Create(k - 0x7000, 0x14, 0), fn_8009EB8C, 0);
    HSD_GObj_SetupProc(GObj_Create(k - 0x7000, 0x14, 0x80), fn_80096D34, 0);
    lbl_801FEB90 = 1;
    z = 0;
    m = 0x100000;
    lbl_801FF69C = z;
    fn_80097778(0, m + 1, 0);
    fn_80097778(0, m + 2, 1);
    fn_80097778(0, m + 4, 2);
    fn_80097778(0, m + 8, 0);
    fn_80097778(0, m + 1, 0x10);
    temp_r27 = (lbl_801FF69C << 8) & 0xFFFF00;
    fn_80097778(0, m + 2, temp_r27 | 0x80000000 | 0x11);
    fn_80097778(0, m + 4, temp_r27 | 0x80000000 | 0x12);
    fn_80097778(0, m + 8, temp_r27 | 0x80000000 | 0x13);
    fn_80097778(0, m + 1, 0xF0);
    fn_80097778(0, m + 1, ((lbl_801FF69C << 8) & 0xFFFF00) | 0x80000000 | 0xF1);
    temp_r28 = GObj_Create(k - 0x8000, 0x1E, 0x80);
    GObj_SetupGXLink(temp_r28, fn_8009ED64, 0x14, 0xFF);
    HSD_GObj_SetupProc(temp_r28, fn_800B1104, 0);
    fn_80097BB4(0, 0x80);
    fn_80097BB4(1, 0x80);
    fn_80097BB4(2, 0x80);
    fn_80097BB4(3, 0x80);
    fn_80097E40(0, b + 0xCD58, 0x80);
    fn_80098BCC(0x14, b + 0xCD58, 0);
    fn_800A5A24(fn_8001A3C4(b + 0xCCEC, 0x800), 0x4000);
    fn_800A5A24(fn_8001A3C4(b + 0xCCFC, 0x800), k - 0x6FF0);
    fn_800A5A24(fn_8001A3C4(b + 0xCD10, 0x800), k - 0x6FEF);
    fn_800A5A24(fn_8001A3C4(b + 0xCD28, 0x800), k - 0x7000);
    fn_800A5A24(fn_8001A3C4(b + 0xCD38, 0x800), k - 0x6FFF);
    fn_800A5A24(fn_8001A3C4(b + 0xCD48, 0x800), k - 0x6FFE);
    *fn_80007F88(0xF, fn_80098E58, 8) = z;
    *fn_80007F88(0xF, fn_80099704, 8) = z;
    *fn_80007F88(0xF, fn_8009A770, 0x38) = z;
}

s32 fn_8009F81C(void) {
    extern s16 lbl_801AA188[];
    extern u8 lbl_801FAEA0[];
    extern s32 lbl_801FF698;
    extern s32 lbl_80201108;
    extern void fn_8002FBC8();
    extern void fn_80007420();
    extern void fn_800B37D8();
    extern void fn_800BBB48();
    extern void fn_8009FAE4(void);
    extern void fn_800A3C58(s32, s32);
    extern void fn_800A3EA8(void);
    extern s32 fn_800B1598(u8);
    extern void fn_800C9A68(void);
    extern void fn_800C9A6C(void);
    s32 pad[4];
    s32 *state = (s32 *)(lbl_801A8D78 + 0x4C);
    switch (*state) {
    case 0: {
        s32 t;
        fn_800A3C58(0x100, 0);
        lbl_801AA12C[0x1B] = 4;
        fn_80037284(0);
        fn_80037284(1);
        fn_80038A74(0);
        *state = 0;
        *(s32 *)((u8 *)&lbl_801AAFF8 + 0x44) = lbl_801AA188[0x19];
        fn_8002FBC8(0);
        fn_8003CE54(0, lbl_801AA188[0x27], lbl_801AA188[0x1B], lbl_801AA188[0x1F], lbl_801AA188[6], lbl_801AA188[0x23], 0);
        fn_8003CE54(1, lbl_801AA188[0x28], lbl_801AA188[0x1C], lbl_801AA188[0x20], lbl_801AA188[7], lbl_801AA188[0x24], 0);
        fn_8003CE54(2, lbl_801AA188[0x29], lbl_801AA188[0x1D], lbl_801AA188[0x21], lbl_801AA188[8], lbl_801AA188[0x25], 0);
        fn_8003CE54(3, lbl_801AA188[0x2A], lbl_801AA188[0x1E], lbl_801AA188[0x22], lbl_801AA188[9], lbl_801AA188[0x26], 0);
        fn_8002306C((u8 *)lbl_801AA12C);
        fn_80023140((u8 *)lbl_801AA188);
        fn_800C9A68();
        fn_8009FAE4();
        lbl_801FF698 = 0;
        *(s32 *)(lbl_801A8D78 + 0x5C) = 0;
        fn_8000AC94(1);
        fn_80007420(0);
        fn_8000709C();
        t = *state;
        *state = t + 1;
        fn_800B37D8(t);
        break;
    }
    case 1: {
        u32 *cnt = (u32 *)lbl_801A8D78;
        fn_80007108();
        fn_80007178();
        *(cnt += 0xF) = 0;
        fn_800BBB48(0);
        fn_80009DF8();
        if (fn_8000AD80(lbl_801A8C34) < 0) {
            *state = -1;
        }
        fn_80008310(0, 5);
        HSD_GObj_RunProcs();
        fn_80008310(5, 0x19);
        fn_8000726C();
        fn_800083E8(8);
        *cnt = (u8)HSD_PadGetRawQueueCount();
        while (*cnt != 0) {
            fn_800BBB48(0);
            fn_80009DF8();
            if (fn_8000AD80(lbl_801A8C34) < 0) {
                *state = -1;
            }
            fn_80008310(0, 5);
            HSD_GObj_RunProcs();
            fn_80008310(5, 0x19);
            *cnt = *cnt - 1;
        }
        break;
    }
    case -1: {
        s32 i;
        *(s32 *)(lbl_801FAEA0 + 0x48) = lbl_80201108;
        fn_800083E8(1);
        fn_800082A8();
        fn_800070DC();
        fn_80007564();
        fn_8000AD30();
        fn_800A3EA8();
        fn_800C9A6C();
        i = 0x31;
        do {
            fn_800B1598((u8)i);
            i -= 1;
        } while (i >= 0);
        fn_800105A8();
        fn_8000EDFC(0xFF, 0x10000);
        fn_80009974(0);
        *(s32 *)(lbl_801A8D78 + 0x5C) = 1;
        break;
    }
    }
    return *(s32 *)(lbl_801A8D78 + 0x5C);
}

void fn_8009FAE4(void) {
    extern void fn_8009EB8C(void);
    extern void fn_8009ED64(void);
    extern void fn_800B1104(void);
    extern void fn_8009ACAC(void);
    extern void fn_8009A770(void);
    extern void fn_80099AF8(void);
    extern void fn_80096D34(void);
    s32 buf[6];
    s32 h;
    s32 *p;
    h = GObj_Create(0x9000, 0x14, 0);
    HSD_GObj_SetupProc(h, fn_8009EB8C, 0);
    h = GObj_Create(0x9000, 0x14, 0x80);
    HSD_GObj_SetupProc(h, fn_80096D34, 0);
    h = GObj_Create(0x8000, 0x1E, 0x80);
    GObj_SetupGXLink(h, fn_8009ED64, 0x14, 0xFF);
    HSD_GObj_SetupProc(h, fn_800B1104, 0);
    p = fn_80007F88(0xF, fn_80099AF8, 0x28);
    *p = 0;
    p = fn_80007F88(0xF, fn_8009A770, 0x38);
    *p = 0;
    p = fn_80007F88(0xF, fn_8009ACAC, 0xA8);
    *p = 0;
}

s32 fn_8009FBD4(void) {
    extern void fn_8000709C(void);
    extern void fn_800070DC(void);
    extern void fn_800072EC(void);
    extern void fn_80007420(s32);
    extern void fn_80007564(void);
    extern void fn_800082A8(void);
    extern void fn_80008310(s32, s32);
    extern void fn_80009DF8(void);
    extern void fn_8000AC94(s32);
    extern void fn_8000AD30(void);
    extern void fn_8000EDFC(s32, s32);
    extern void fn_800105A8(void);
    extern void fn_800A3C58(s32, s32);
    extern void fn_800A3EA8(void);
    extern void fn_800A5C18(void);
    extern void fn_800B1598(u8);
    extern void fn_800B3764(void);
    extern void fn_800B37D8(void);
    extern void fn_8000B278(void);
    extern void fn_800C9A68(void);
    extern void fn_800C9A6C(void);
    extern void HSD_GObj_RunProcs(void);
    extern u8 HSD_PadGetRawQueueCount(void);
    extern void fn_800B21F8(void);
    extern s32 lbl_801FF698;
    s32 *st = (s32 *)(lbl_801A8D78 + 0x4C);
    u32 *cnt;
    s32 i;

    switch (*st) {
    case 0:
        lbl_801FF698 = 0;
        *(s32 *)(lbl_801A8D78 + 0x5C) = 0;
        fn_800A3C58(0x100, 0);
        fn_800C9A68();
        fn_8000AC94(1);
        fn_80007420(0);
        fn_8000709C();
        *fn_80007F88(0xF, fn_800B21F8, 0x38) = 0;
        fn_800B37D8();
        *st = *st + 1;
        break;
    case 1:
        cnt = (u32 *)(lbl_801A8D78 + 0x3C);
        *cnt = 0;
        fn_800B3764();
        fn_8000B278();
        fn_80009DF8();
        if (fn_8000AD80(lbl_801A8C34) < 0) {
            *st = -1;
        }
        fn_80008310(0, 5);
        HSD_GObj_RunProcs();
        fn_80008310(5, 0x19);
        fn_800A5C18();
        fn_800072EC();
        *cnt = HSD_PadGetRawQueueCount();
        while (*cnt != 0) {
            fn_80009DF8();
            if (fn_8000AD80(lbl_801A8C34) < 0) {
                *st = -1;
            }
            fn_80008310(0, 5);
            HSD_GObj_RunProcs();
            fn_80008310(5, 0x19);
            *cnt = *cnt - 1;
        }
        break;
    case -1:
        fn_800083E8(1);
        fn_800082A8();
        fn_800070DC();
        fn_80007564();
        fn_8000AD30();
        fn_800105A8();
        fn_8000EDFC(0xFF, 0x10000);
        fn_800A3EA8();
        fn_800C9A6C();
        i = 0x31;
        do {
            fn_800B1598(i);
        } while (--i >= 0);
        *(s32 *)(lbl_801A8D78 + 0x5C) = 1;
        break;
    }
    return *(s32 *)(lbl_801A8D78 + 0x5C);
}

s32 fn_8009FDC4(void) {
    extern void fn_8000709C(void);
    extern void fn_800070DC(void);
    extern void fn_800072EC(void);
    extern void fn_80007420(s32);
    extern void fn_80007564(void);
    extern void fn_800082A8(void);
    extern void fn_80008310(s32, s32);
    extern void fn_80009DF8(void);
    extern void fn_8000AC94(s32);
    extern void fn_8000AD30(void);
    extern void fn_8000EDFC(s32, s32);
    extern void fn_800105A8(void);
    extern void fn_800A3C58(s32, s32);
    extern void fn_800A3EA8(void);
    extern void fn_800B1598(u8);
    extern void fn_800B3764(void);
    extern void fn_800B37D8(void);
    extern void fn_8000B278(void);
    extern void fn_800C9A68(void);
    extern void fn_800C9A6C(void);
    extern void HSD_GObj_RunProcs(void);
    extern u8 HSD_PadGetRawQueueCount(void);
    extern void fn_8009BFA0(void);
    extern s32 lbl_801FF698;
    s32 *st = (s32 *)(lbl_801A8D78 + 0x4C);
    u32 *cnt;
    s32 i;

    switch (*st) {
    case 0:
        lbl_801FF698 = 0;
        *(s32 *)(lbl_801A8D78 + 0x5C) = 0;
        fn_800A3C58(0x100, 0);
        fn_800C9A68();
        fn_8000AC94(1);
        fn_80007420(0);
        fn_8000709C();
        *fn_80007F88(0xF, fn_8009BFA0, 0xA8) = 0;
        fn_800B37D8();
        *st = *st + 1;
        break;
    case 1:
        cnt = (u32 *)(lbl_801A8D78 + 0x3C);
        *cnt = 0;
        fn_800B3764();
        fn_8000B278();
        fn_80009DF8();
        if (fn_8000AD80(lbl_801A8C34) < 0) {
            *st = -1;
        }
        fn_80008310(0, 5);
        HSD_GObj_RunProcs();
        fn_80008310(5, 0x19);
        fn_800072EC();
        *cnt = HSD_PadGetRawQueueCount();
        while (*cnt != 0) {
            fn_80009DF8();
            if (fn_8000AD80(lbl_801A8C34) < 0) {
                *st = -1;
            }
            fn_80008310(0, 5);
            HSD_GObj_RunProcs();
            fn_80008310(5, 0x19);
            *cnt = *cnt - 1;
        }
        break;
    case -1:
        fn_800083E8(1);
        fn_800082A8();
        fn_800070DC();
        fn_80007564();
        fn_8000AD30();
        fn_800105A8();
        fn_8000EDFC(0xFF, 0x10000);
        fn_800A3EA8();
        fn_800C9A6C();
        i = 0x31;
        do {
            fn_800B1598(i);
        } while (--i >= 0);
        *(s32 *)(lbl_801A8D78 + 0x5C) = 1;
        break;
    }
    return *(s32 *)(lbl_801A8D78 + 0x5C);
}

s32 fn_8009FFB0(void) {
    extern void fn_8000709C(void);
    extern void fn_800070DC(void);
    extern s32 fn_80007108();
    extern void fn_800072EC(void);
    extern void fn_80007420(s32);
    extern void fn_80007564(void);
    extern void fn_800082A8(void);
    extern void fn_80008310(s32, s32);
    extern void fn_80009DF8(void);
    extern void fn_8000AC94(s32);
    extern void fn_8000AD30(void);
    extern void fn_800105A8(void);
    extern void fn_800A3C58(s32, s32);
    extern void fn_800A3EA8(void);
    extern void fn_800B1598(u8);
    extern void fn_800B37D8(void);
    extern void fn_800C9A68(void);
    extern void fn_800C9A6C(void);
    extern void OSCheckActiveThreads(void);
    extern void HSD_GObj_RunProcs(void);
    extern void fn_8009E1A0(void);
    extern s32 lbl_801FF698;
    s32 *st = (s32 *)(lbl_801A8D78 + 0x4C);
    s32 i;

    switch (*st) {
    case 0:
        lbl_801FF698 = 0;
        *(s32 *)(lbl_801A8D78 + 0x5C) = 0;
        fn_800A3C58(0x100, 0);
        fn_800C9A68();
        fn_8000AC94(1);
        fn_80007420(0);
        fn_8000709C();
        *fn_80007F88(0x13, fn_8009E1A0, 0x38) = 0;
        fn_800B37D8();
        OSCheckActiveThreads();
        *st = *st + 1;
        break;
    case 1:
        fn_80007108();
        *(s32 *)(lbl_801A8D78 + 0x3C) = 0;
        fn_80009DF8();
        if (fn_8000AD80(lbl_801A8C34) < 0) {
            *st = -1;
        }
        fn_80008310(0, 5);
        HSD_GObj_RunProcs();
        fn_80008310(5, 0x19);
        fn_800072EC();
        break;
    case -1:
        fn_800083E8(1);
        fn_800082A8();
        fn_800070DC();
        fn_80007564();
        fn_8000AD30();
        fn_800105A8();
        fn_8000EDFC(0xFF, 0x10000);
        fn_800A3EA8();
        fn_800C9A6C();
        i = 0x31;
        do {
            fn_800B1598(i);
        } while (--i >= 0);
        *(s32 *)(lbl_801A8D78 + 0x5C) = 1;
        break;
    }
    return *(s32 *)(lbl_801A8D78 + 0x5C);
}

void fn_800A0128(u8 *arg0) {
    typedef struct V4_800A0128 { f32 x, y, z, w; } V4_800A0128;
    extern char lbl_80189460[];
    extern char lbl_801FEBF4, lbl_801FEBFC, lbl_801FEC18, lbl_801FEC54, lbl_801FEC60, lbl_801FEC68, lbl_801FEC70, lbl_801FEC78, lbl_801FEC80, lbl_801FEC88, lbl_801FEC90, lbl_801FEC98, lbl_801FECA0, lbl_801FECA4, lbl_801FECAC, lbl_801FECB4, lbl_801FECBC;
    extern f32 lbl_80200FDC, lbl_802010F4;
    extern s32 fn_800B10FC();
    extern void fn_800AEDB8(void *, void *, f32);
    extern void fn_800B78F8(void *, void *);
    char *s = lbl_80189460;
    V4_800A0128 v;
    u8 *e;
    s32 i;
    u8 *o = *(u8 **)((u8 *)&lbl_801AAFF8 + 0x668);
    o = *(u8 **)(o + 0x108);
    fn_8000885C(*(s16 *)(arg0 + 8), *(s16 *)(arg0 + 0xA), 0);
    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
    fn_80008924(s + 0xCD6C);
    if (*(u32 *)(arg0 + 0x14) & 1) {
        switch (*(s32 *)(arg0 + 0x10)) {
        case 0:
            if (*(u32 *)(arg0 + 0x14) & 0x200) {
                fn_80008924(s + 0xCD78, *(s32 *)(arg0 + 0x1C), *(s32 *)(arg0 + 0x64));
                if (*(u32 *)(arg0 + 0x14) & 0x8000) {
                    fn_80008924(s + 0xCD8C, *(s32 *)(arg0 + 0x64), *(s32 *)(arg0 + 0x1C));
                } else if (*(u32 *)(arg0 + 0x14) & 0x4000) {
                    fn_80008924(s + 0xCD9C);
                } else if (*(u32 *)(arg0 + 0x14) & 0x400) {
                    fn_80008924(s + 0xCDA8);
                } else if (*(u32 *)(arg0 + 0x14) & 0x1800) {
                    fn_80008924(s + 0xCDB4, *(f32 *)(arg0 + 0x74), *(f32 *)(arg0 + 0x78));
                } else {
                    fn_80008924(s + 0xCDC8, *(f32 *)(arg0 + 0x78));
                    fn_80008924(s + 0xCDD8, *(f32 *)(arg0 + 0x7C));
                }
                fn_80008924(&lbl_801FEC18);
                fn_80008924(s + 0xCDE4);
                fn_80008924(s + 0xCDF8);
                fn_80008924(s + 0xCE0C);
                fn_80008924(s + 0xCE20);
                fn_80008924(s + 0xCE34);
                fn_80008924(s + 0xCE44);
            } else {
                if (*(s32 *)(arg0 + 0x18) == 0) {
                    fn_80008924(s + 0xCE5C, *(s32 *)(arg0 + 0x20) + 0x5A, lbl_80200FDC * *(f32 *)(arg0 + 0x80));
                } else {
                    fn_80008924(s + 0xCE5C, *(s32 *)(arg0 + 0x20) + 0x5A, *(f32 *)(arg0 + 0x80));
                }
                e = *(u8 **)(o + 0x38) + (*(s32 *)(arg0 + 0x20) + 0x5A) * 0xB4;
                if ((*(u32 *)(arg0 + 0x14) & 0x400) || *(s32 *)(arg0 + 0x54) != 0) {
                    fn_800AEDB8(0, (void *)fn_800B10FC(*(s32 *)(e + 0xA8)), lbl_802010F4);
                    if (*(s32 *)(arg0 + 0x54) != 0) {
                        *(s32 *)(arg0 + 0x54) = *(s32 *)(arg0 + 0x54) - 1;
                    }
                }
                if (*(u32 *)(arg0 + 0x14) & 2) {
                    switch (*(s32 *)(arg0 + 0x18)) {
                    case 0: {
                        u8 *g;
                        fn_80008924(&lbl_801FEC60);
                        v = *(V4_800A0128 *)(e + 0x24);
                        g = lbl_801A8D78;
                        o = g + 0xF60;
                        fn_800B78F8(o, e + 0x24);
                        fn_80008924(s + 0xCE6C, *(f32 *)o);
                        fn_80008924(s + 0xCE78, *(f32 *)(g + 0xF64));
                        fn_80008924(s + 0xCE84, *(f32 *)(g + 0xF6C));
                        break;
                    }
                    case 1:
                        fn_80008924(&lbl_801FEBF4);
                        v = *(V4_800A0128 *)(e + 4);
                        break;
                    case 2:
                        fn_80008924(&lbl_801FEBFC);
                        v = *(V4_800A0128 *)(e + 0x14);
                        break;
                    }
                    if (*(s32 *)(arg0 + 0x18) == 0) {
                        fn_800AEDB8(0, (void *)fn_800B10FC(*(s32 *)(e + 0xA8)), lbl_802010F4);
                    } else {
                        fn_80008924(&lbl_801FEC68, v.x);
                        fn_80008924(&lbl_801FEC70, v.y);
                        fn_80008924(&lbl_801FEC78, v.z);
                    }
                } else {
                    i = 0;
                    do {
                        if (*(s32 *)(arg0 + 0x18) == i) {
                            fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                        } else {
                            fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                        }
                        switch (i) {
                        case 0: fn_80008924(&lbl_801FEC60); break;
                        case 1: fn_80008924(&lbl_801FEBF4); break;
                        case 2: fn_80008924(&lbl_801FEBFC); break;
                        }
                        i++;
                    } while (i < 3);
                }
                fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                fn_80008924(&lbl_801FEC18);
                if (*(u32 *)(arg0 + 0x14) & 2) {
                    fn_80008924(s + 0xCE90);
                } else {
                    fn_80008924(s + 0xCE9C);
                }
                if (*(u32 *)(arg0 + 0x14) & 0x400) {
                    fn_80008924(&lbl_801FEC80);
                } else {
                    fn_80008924(&lbl_801FEC18);
                }
                if (*(u32 *)(arg0 + 0x14) & 2) {
                    fn_80008924(s + 0xCEA8);
                } else {
                    fn_80008924(s + 0xCEB4);
                }
                if (*(u32 *)(arg0 + 0x14) & 0x800) {
                    fn_80008924(&lbl_801FEC80);
                } else {
                    fn_80008924(&lbl_801FEC18);
                }
            }
            break;
        case 1:
            fn_80008924(s + 0xCEC0, *(s32 *)(arg0 + 0x38));
            fn_80008924(&lbl_801FEC88);
            if (*(u32 *)(arg0 + 0x14) & 2) {
                if (*(s32 *)(arg0 + 0x34) != 0) {
                    if (*(u32 *)(lbl_801A8D78 + 0x34) & 8) {
                        fn_800088F4(0xFF, 0, 0, 0xFF);
                    } else {
                        fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    fn_80008924(&lbl_801FEC90);
                    fn_80008924(s + 0xCECC);
                } else {
                    if (*(u32 *)(lbl_801A8D78 + 0x34) & 8) {
                        fn_800088F4(0xFF, 0, 0, 0xFF);
                    } else {
                        fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    fn_80008924(&lbl_801FEC98);
                }
            } else if (*(s32 *)(arg0 + 0x34) != 0) {
                if (*(u32 *)(lbl_801A8D78 + 0x34) & 8) {
                    fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                } else {
                    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                }
                fn_80008924(&lbl_801FEC90);
            } else {
                if (*(u32 *)(lbl_801A8D78 + 0x34) & 8) {
                    fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                } else {
                    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                }
                fn_80008924(&lbl_801FECA0);
            }
            break;
        case 2:
            fn_80008924(&lbl_801FECA4);
            if (*(u32 *)(arg0 + 0x14) & 2) {
                if (*(s32 *)(arg0 + 0x34) != 0) {
                    if (*(u32 *)(lbl_801A8D78 + 0x34) & 8) {
                        fn_800088F4(0xFF, 0, 0, 0xFF);
                    } else {
                        fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    fn_80008924(&lbl_801FEC90);
                    fn_80008924(s + 0xCED8);
                } else {
                    if (*(u32 *)(lbl_801A8D78 + 0x34) & 8) {
                        fn_800088F4(0xFF, 0, 0, 0xFF);
                    } else {
                        fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    fn_80008924(&lbl_801FECA0);
                }
            } else if (*(s32 *)(arg0 + 0x34) != 0) {
                if (*(u32 *)(lbl_801A8D78 + 0x34) & 8) {
                    fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                } else {
                    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                }
                fn_80008924(&lbl_801FEC90);
            } else {
                if (*(u32 *)(lbl_801A8D78 + 0x34) & 8) {
                    fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                } else {
                    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                }
                fn_80008924(&lbl_801FECA0);
            }
            break;
        }
    } else {
        i = 0;
        do {
            if (*(s32 *)(arg0 + 0x10) == i && (*(u32 *)(lbl_801A8D78 + 0x34) & 8)) {
                fn_800088F4(0xFF, 0xFF, 0, 0xFF);
            } else {
                fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
            }
            switch (i) {
            case 0: fn_80008924(&lbl_801FECAC); break;
            case 1: fn_80008924(&lbl_801FECB4); break;
            case 2: fn_80008924(&lbl_801FECBC); break;
            case 3: fn_80008924(&lbl_801FEC54); break;
            }
            i++;
        } while (i < 4);
    }
    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
    fn_8000885C(0, 0, 1);
}

void fn_800A0A88(void *p) {
}

extern char lbl_801968B4[];
extern f32 lbl_80200FA8, lbl_8020107C, lbl_80201080, lbl_802010E4;
extern void fn_800B0A8C(void *, void *);
extern s32 fn_800B10FC(s32);
extern s32 fn_800B178C(s32 *, s32, s32);
extern s32 fn_800B199C(u32 *, u32, u32);
extern s32 fn_800B19CC(u32 *, u32, u32);
extern s32 fn_800B1A2C(u8 *);
extern void fn_800B2094(void *, void *);
extern void fn_800B20B0(s32, s32);
extern void fn_800B7188(s32);
extern void fn_800B71A8(void *, s32, s32);
extern void fn_800B71C4(void *, s32, s32);
extern void fn_800B7DA8(void *, void *);
extern void fn_800BD6EC(void);
extern void fn_800A0A88(void *);

#pragma push
#pragma inline_depth(0)
s32 fn_800A2D60(void *arg0, u32 arg1) {
    s32 *w = arg0;
    u32 *wu = arg0;
    f32 *fw = arg0;
    extern s32 fn_800083E8();
    if (arg1 != 0) {
        if (arg1 & 1) {
            w[0] = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (w[0]) {
    case 0: {
        s32 i;
        u8 *obj26;
        if ((obj26 = *(u8 **)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x668) + 0x108)) != NULL) {
            w[0x88 / 4] = fn_80007870(lbl_801A8760, 0x270);
            w[0x64 / 4] = 0xF;
            fw[0x74 / 4] = lbl_80200FA8;
            fw[0x78 / 4] = lbl_802010E4;
            fw[0x7C / 4] = lbl_80201080;
            fw[0x80 / 4] = lbl_8020107C;
            for (i = 0; i < 0xD; i++) {
                fn_800B7DA8((void *)(w[0x88 / 4] + i * 0x30), *(u8 **)(obj26 + 0x38) + (i + 0x5A) * 0xB4);
            }
            w[0]++;
        }
        break;
    }
    case 1: {
        u8 *obj30;
        u8 *obj27;
        s32 j, i;
        s32 sp10[2];
        if ((obj30 = *(u8 **)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x668) + 0x108)) != NULL) {
            fn_800B7188(1);
            if (w[0x14 / 4] & 0x100) {
                if (*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) != NULL && lbl_801AA1F8[0] == 0) {
                    if (!(w[0x14 / 4] & 1) && (*(u32 *)(lbl_801A8C74 + 0x28) & 0x400)) {
                        w[0x70 / 4] ^= 1;
                    }
                    if (*(u8 **)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x30) != NULL) {
                        if (*(s32 *)(*(u8 **)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x30) + 4) != 0x10) {
                            *(s32 *)(lbl_801A8D78 + 0x60) = 0;
                            *(s32 *)(lbl_801A8D78 + 0x64) = 0x10;
                            fn_800083E8(0x400, lbl_801A8D78);
                        }
                        if (!(w[0x14 / 4] & 1)) {
                            fn_800B20B0(*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x30), 1);
                        } else {
                            fn_800B20B0(*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x30), 0x11);
                        }
                        if (!(w[0x70 / 4] & 1)) {
                            fn_800B0A8C((void *)fn_800B10FC(*(s32 *)(*(u8 **)(obj30 + 0x38) + 0x4E0)), sp10);
                            fn_800B2094(*(void **)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x30), sp10);
                        }
                    }
                }
                if (!(w[0x14 / 4] & 1)) {
                    fn_800B1A2C(arg0);
                    if (fn_800B178C(&w[0x10 / 4], 1, 4) != 0) {
                        w[0x40 / 4] = 0;
                        w[0x3C / 4] = 0;
                        w[0x38 / 4] = 0;
                        w[0x34 / 4] = 0;
                        w[0x14 / 4] &= ~2;
                    }
                    if (fn_800B199C((u32 *)&w[0x14 / 4], 0x100, 1) != 0) {
                        w[0x14 / 4] &= ~0x3C00;
                    }
                    if (fn_800B19CC((u32 *)&w[0x14 / 4], 0x200, 1) != 0) {
                        w[0x10 / 4] = -1;
                    }
                } else {
                    fn_800A0A88(arg0);
                    fn_800B1A2C(arg0);
                }
                if ((u32)(w[0x10 / 4] + 0x10000) == 0xFFFF) {
                    w[0x14 / 4] &= ~0x100;
                }
            } else if (lbl_801A8C34[9] & 0x10) {
                if (fn_800B199C((u32 *)&w[0x14 / 4], 0x800, 0x100) != 0) {
                    obj27 = *(u8 **)(obj30 + 0x100);
                    wu[0x84 / 4] = *(u32 *)(obj27 + 0x90);
                    if (wu[0x84 / 4] == 0) {
                        w[0x84 / 4] = fn_80007870(lbl_801A8760, 0x2700);
                        for (i = 0; i < 0x10; i++) {
                            for (j = 0; j < 0xD; j++) {
                                fn_800B7DA8((void *)(w[0x84 / 4] + (i * 0xD + j) * 0x30), *(u8 **)(obj30 + 0x38) + (j + 0x5A) * 0xB4);
                            }
                        }
                        w[0x70 / 4] = 0x100;
                        *(s32 *)(obj27 + 0x90) = w[0x84 / 4];
                    } else {
                        w[0x70 / 4] = 0;
                    }
                    w[0x14 / 4] &= ~3;
                    w[0x10 / 4] = 0;
                }
                if (lbl_801A8C34[10] & 0x400) {
                    if (w[0x14 / 4] & 0x100000) {
                        w[0x14 / 4] &= ~0x100000;
                        fn_800B71C4(obj30, 1, 0x30000);
                    } else {
                        w[0x14 / 4] |= 0x100000;
                        fn_800B71A8(obj30, 1, 0x30000);
                    }
                }
            }
            if (w[0x14 / 4] & 0x100000) {
                fn_80008924(lbl_801968B4);
            }
        }
        break;
    }
    case 0xF0:
        fn_800BD6EC();
        w[0] = 0xF1;
    case 0xF1:
        if ((w[0x70 / 4] & 0x100) && wu[0x84 / 4] != 0) {
            fn_800077F8(lbl_801A8760, w[0x84 / 4]);
        }
        if (wu[0x88 / 4] != 0) {
            fn_800077F8(lbl_801A8760, w[0x88 / 4]);
        }
        fn_800085D0(arg0);
        break;
    }
    return 0;
}
#pragma pop

s32 fn_800A31E8(void) {
    extern void fn_8000709C(void);
    extern void fn_800070DC(void);
    extern void fn_80007178(void);
    extern void fn_8000726C(void);
    extern void fn_80007420(s32);
    extern void fn_80007564(void);
    extern void fn_800082A8(void);
    extern void fn_80008310(s32, s32);
    extern void fn_800083E8(s32);
    extern void fn_80009974(s32);
    extern void fn_80009DF8(void);
    extern void fn_8000AC94(s32);
    extern void fn_8000AD30(void);
    extern s32 fn_8000AD80(u32 *);
    extern void fn_8000B278(void);
    extern void fn_8000EDFC(s32, s32);
    extern void fn_800105A8(void);
    extern void fn_8002306C(void *);
    extern void fn_80023140(void *);
    extern void fn_8002FBC8(s32);
    extern void fn_80037284(s32);
    extern void fn_80038A74(s32);
    extern void fn_8003CE54(s32, s32, s16, s16, s16, s16, s32);
    extern void fn_800A3484(void);
    extern void fn_800A3C58(s32, s32);
    extern void fn_800A3EA8(void);
    extern void fn_800B1598(u8);
    extern void fn_800B3764(void);
    extern void fn_800B37D8(s32);
    extern void fn_800B7210(f32, f32, f32);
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
        fn_800A3C58(0x100, 0);
        lbl_801AA12C[0x1B] = 4;
        fn_80037284(0);
        fn_80037284(1);
        fn_80038A74(0);
        *st = 0;
        *(s32 *)((u8 *)&lbl_801AAFF8 + 0x44) = lbl_801AA188[0x19];
        fn_8002FBC8(0);
        fn_8003CE54(0, 0, lbl_801AA188[0x1B], lbl_801AA188[0x1F], lbl_801AA188[6], lbl_801AA188[0x23], 1);
        fn_8003CE54(1, 0, lbl_801AA188[0x1C], lbl_801AA188[0x20], lbl_801AA188[7], lbl_801AA188[0x24], 1);
        fn_8002306C(lbl_801AA12C);
        fn_80023140(lbl_801AA188);
        fn_800C9A68();
        fn_800A3484();
        lbl_801FF698 = 0;
        *(s32 *)(g + 0x5C) = 0;
        fn_8000AC94(1);
        fn_80007420(0);
        fn_8000709C();
        fn_800B7210(lbl_80200FA8, lbl_80200FA8, lbl_80200FA8);
        t = *st;
        *st = t + 1;
        fn_800B37D8(t);
        break;
    case 1:
        fn_800B3764();
        fn_8000B278();
        fn_80007178();
        cnt = (u32 *)(g + 0x3C);
        *cnt = 0;
        fn_800BBB48(1);
        fn_80009DF8();
        if (fn_8000AD80(lbl_801A8C34) < 0) {
            *st = -1;
        }
        fn_80008310(0, 5);
        HSD_GObj_RunProcs();
        fn_80008310(5, 0x19);
        fn_8000726C();
        fn_800083E8(8);
        *cnt = HSD_PadGetRawQueueCount();
        while (*cnt != 0) {
            fn_800BBB48(1);
            fn_80009DF8();
            if (fn_8000AD80(lbl_801A8C34) < 0) {
                *st = -1;
            }
            fn_80008310(0, 5);
            HSD_GObj_RunProcs();
            fn_80008310(5, 0x19);
            *cnt = *cnt - 1;
        }
        break;
    case -1:
        *(s32 *)(lbl_801FAEA0 + 0x48) = lbl_8020111C;
        fn_800083E8(1);
        fn_800082A8();
        fn_800070DC();
        fn_80007564();
        fn_8000AD30();
        fn_800A3EA8();
        fn_800C9A6C();
        i = 0x31;
        do {
            fn_800B1598(i);
        } while (--i >= 0);
        fn_800105A8();
        fn_8000EDFC(0xFF, 0x10000);
        fn_80009974(0);
        *(s32 *)(lbl_801A8D78 + 0x5C) = 1;
        break;
    }
    return *(s32 *)(lbl_801A8D78 + 0x5C);
}

extern void fn_800B16DC(s32 *, s32, s16, s16);
void fn_800A3484(void) {
    extern void fn_8009EB8C(void);
    extern void fn_8009ED64(void);
    extern void fn_800B1104(void);
    extern void fn_8009ACAC(void);
    extern void fn_800A2D60(void);
    extern void fn_800A0128(void);
    extern void fn_80096D34(void);
    s32 h;
    s32 *p;
    h = GObj_Create(0x9000, 0x14, 0);
    HSD_GObj_SetupProc(h, fn_8009EB8C, 0);
    h = GObj_Create(0x9000, 0x14, 0x80);
    HSD_GObj_SetupProc(h, fn_80096D34, 0);
    h = GObj_Create(0x8000, 0x1E, 0x80);
    GObj_SetupGXLink(h, fn_8009ED64, 0x14, 0xFF);
    HSD_GObj_SetupProc(h, fn_800B1104, 0);
    p = fn_80007F88(0xF, fn_800A2D60, 0xA8);
    p[1] = 0;
    p[0] = 0;
    fn_800B16DC(p, (s32)fn_800A0128, 8, 0xF0);
    p = fn_80007F88(0xF, fn_8009ACAC, 0xA8);
    *p = 0;
}

extern s32 fn_800B1894(s32 *, s32, s32);
extern u8 lbl_801ADEBC[];
extern s32 lbl_801FF6F8;
extern char lbl_801FEC18[4];
extern char lbl_801FECC4[4];
extern char lbl_801FECCC[4];
s32 fn_800A3574(s32 *arg0, u32 arg1) {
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
            fn_80025FD0(lbl_801ADEBC, 0);
            *arg0 += 1;
        case 1:
            if (g != 0) {
                fn_80026370();
                fn_800265E4(1);
                if (lbl_801AA1F8[0] != 0) {
                    if (!(s->fC & 2)) {
                        if ((lbl_801A8C34[9] & 0x900) == 0x900) {
                            if (lbl_801A8C34[10] & 0x600) {
                                fn_80026594();
                            }
                        } else if (lbl_801A8C34[9] & 0x800) {
                            if (s->fC & 0x81) {
                                if (lbl_801A8C34[10] & 0x200) {
                                    fn_80026200(0x10);
                                    fn_800261E8(0x20);
                                } else if (lbl_801A8C34[10] & 0x400) {
                                    fn_80026200(0x20);
                                    fn_800261E8(0x10);
                                }
                            }
                        } else if (lbl_801A8C34[9] & 0x100) {
                            fn_800B1894(&lbl_801FF6F8, 1, 0x100);
                            if (lbl_801A8C34[10] & 0x200) {
                                fn_800260CC(lbl_801FF6F8);
                            } else if (lbl_801A8C34[10] & 0x400) {
                                lbl_801FF6F8 = *(s32 *)(g + 0x230);
                                fn_800260CC(lbl_801FF6F8);
                            }
                        } else if (lbl_801A8C34[10] & 0x200) {
                            *s->f524 = 0;
                        } else if (lbl_801A8C34[10] & 0x400) {
                            fn_80026200(0x80);
                        }
                    } else if ((s->fC & 0x80) && !(s->fC & 1) && (lbl_801A8C34[10] & 0x800)) {
                        s->fC = s->fC & ~0x40;
                    }
                }
                fn_800087DC(0x10, 0x40);
                fn_80008924(b + 0xD460, lbl_801FF6F8, s->f10, s->f14);
                if (s->fC & 0x10) {
                    fn_80008924(b + 0xD47C);
                } else if (s->fC & 0x20) {
                    fn_80008924(b + 0xD488);
                } else if (s->fC & 1) {
                    fn_80008924(b + 0xD494);
                }
                if (s->fC & 0x80) {
                    fn_80008924(lbl_801FECC4);
                }
                if (s->fC & 2) {
                    fn_80008924(lbl_801FECCC);
                }
                if (s->fC & 8) {
                    fn_800088F4(0xFF, 0, 0, 0xFF);
                    fn_80008924(b + 0xD4A0);
                }
                fn_80008924(lbl_801FEC18);
                fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                fn_80008924(b + 0xD4B0, *(s32 *)(g + 0x230), *(s32 *)(g + 0x21C));
                fn_800264A8(0);
                fn_800087DC(0x10, 0x18);
            }
        }
        break;
    case 0xF0:
        *arg0 = 0xF1;
    case 0xF1:
        fn_800085D0(arg0);
        break;
    }
    return 0;
}

s32 fn_800A38E0(void) {
    extern void fn_8000709C(void);
    extern void fn_800070DC(void);
    extern void fn_80007178(void);
    extern void fn_8000726C(void);
    extern void fn_80007420(s32);
    extern void fn_80007564(void);
    extern void fn_800082A8(void);
    extern void fn_80008310(s32, s32);
    extern void fn_800083E8(s32);
    extern void fn_80009974(s32);
    extern void fn_80009DF8(void);
    extern void fn_8000AC94(s32);
    extern void fn_8000AD30(void);
    extern s32 fn_8000AD80(u32 *);
    extern void fn_8000B278(void);
    extern void fn_8000EDFC(s32, s32);
    extern void fn_800105A8(void);
    extern void fn_8002306C(void *);
    extern void fn_80023140(void *);
    extern void fn_80025EE4(void *);
    extern void fn_8002FBC8(s32);
    extern void fn_80037284(s32);
    extern void fn_80038A74(s32);
    extern void fn_8003CE54(s32, s32, s16, s16, s16, s16, s32);
    extern void fn_800A3B80(void);
    extern void fn_800A3C58(s32, s32);
    extern void fn_800A3EA8(void);
    extern void fn_800B1598(u8);
    extern void fn_800B3764(void);
    extern void fn_800B37D8(s32);
    extern void fn_800B7210(f32, f32, f32);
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
        fn_80037284(0);
        fn_80037284(1);
        fn_80038A74(0);
        *st = 0;
        fn_800A3C58(0x100, 0);
        *(s32 *)((u8 *)&lbl_801AAFF8 + 0x44) = lbl_801AA188[0x19];
        fn_8002FBC8(0);
        fn_8003CE54(0, 0, lbl_801AA188[0x1B], lbl_801AA188[0x1F], lbl_801AA188[6], lbl_801AA188[0x23], 0);
        fn_8003CE54(1, 0, lbl_801AA188[0x1C], lbl_801AA188[0x20], lbl_801AA188[7], lbl_801AA188[0x24], 0);
        fn_8002306C(lbl_801AA12C);
        fn_80023140(lbl_801AA188);
        fn_800C9A68();
        fn_800A3B80();
        lbl_801FF698 = 0;
        *(s32 *)(g + 0x5C) = 0;
        fn_8000AC94(1);
        fn_80007420(0);
        fn_8000709C();
        fn_800B7210(lbl_80200FA8, lbl_80200FA8, lbl_80200FA8);
        t = *st;
        *st = t + 1;
        fn_800B37D8(t);
        break;
    case 1:
        fn_800B3764();
        fn_8000B278();
        fn_80007178();
        cnt = (u32 *)(g + 0x3C);
        *cnt = 0;
        fn_800BBB48(1);
        fn_80009DF8();
        if (fn_8000AD80(lbl_801A8C34) < 0) {
            *st = -1;
        }
        fn_80008310(0, 5);
        HSD_GObj_RunProcs();
        fn_80008310(5, 0x19);
        fn_8000726C();
        fn_800083E8(8);
        *cnt = HSD_PadGetRawQueueCount();
        while (*cnt != 0) {
            fn_800BBB48(1);
            fn_80009DF8();
            if (fn_8000AD80(lbl_801A8C34) < 0) {
                *st = -1;
            }
            fn_80008310(0, 5);
            HSD_GObj_RunProcs();
            fn_80008310(5, 0x19);
            *cnt = *cnt - 1;
        }
        break;
    case -1:
        *(s32 *)(lbl_801FAEA0 + 0x48) = lbl_80201120;
        fn_80025EE4(lbl_801FAEA0);
        fn_800083E8(1);
        fn_800082A8();
        fn_800070DC();
        fn_80007564();
        fn_8000AD30();
        fn_800A3EA8();
        fn_800C9A6C();
        i = 0x31;
        do {
            fn_800B1598(i);
        } while (--i >= 0);
        fn_800105A8();
        fn_8000EDFC(0xFF, 0x10000);
        fn_80009974(0);
        *(s32 *)(lbl_801A8D78 + 0x5C) = 1;
        break;
    }
    return *(s32 *)(lbl_801A8D78 + 0x5C);
}

extern s32 *fn_80007F88(s32, void *, s32);
void fn_800A3B80(void) {
    extern void fn_8009EB8C(void);
    extern void fn_8009ED64(void);
    extern void fn_800B1104(void);
    extern void fn_8009ACAC(void);
    extern void fn_800A3574(void);
    extern void fn_80096D34(void);
    s32 h;
    s32 *p;
    h = GObj_Create(0x9000, 0x14, 0);
    HSD_GObj_SetupProc(h, fn_8009EB8C, 0);
    h = GObj_Create(0x9000, 0x14, 0x80);
    HSD_GObj_SetupProc(h, fn_80096D34, 0);
    h = GObj_Create(0x8000, 0x1E, 0x80);
    GObj_SetupGXLink(h, fn_8009ED64, 0x14, 0xFF);
    HSD_GObj_SetupProc(h, fn_800B1104, 0);
    p = fn_80007F88(0xF, fn_8009ACAC, 0xA8);
    *p = 0;
    p = fn_80007F88(0xF, fn_800A3574, 0x38);
    *p = 0;
}
