/* 0x80157C30-0x801588A4. File name from an assert. */
#include "common.h"

extern void GXBegin(int, int, int);
extern void GXBegin(int, int, int);
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern void PSVECScale(void *, void *, f32);
extern void PSVECCrossProduct(void *, void *, void *);
extern void PSMTXConcat(void *, void *, void *);
typedef struct S8015818C_Rect { u32 f0; u16 w; u16 h; } S8015818C_Rect;
typedef struct S8015818C_Inner { u8 pad[0x58]; S8015818C_Rect *f58; } S8015818C_Inner;
typedef struct S8015818C_Node { struct S8015818C_Node *next; u32 f4; } S8015818C_Node;
typedef struct S8015818C { S8015818C_Node *list; u32 f4; S8015818C_Inner *f8; u8 pad[0x14]; u8 f20; } S8015818C;
extern void __assert(void *, int, void *);
typedef struct N14C1B8 { u8 pad0[8]; struct N14C1B8 *next; u32 padC; struct N14C1B8 *child; u32 flags; } N14C1B8;
void *HSD_ObjAlloc(void *);
extern s32 HSD_MemAlloc(s32);
void __assert(void *, int, void *);
extern u8 lbl_801A7218[];
extern u8 lbl_801FF32C;
extern f32 lbl_80201DD0;
extern f32 lbl_80201DD4;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct S801587CC {
    s32 a, b, c;
    V3 v0C;
    V3 v18;
    V3 v24;
    V3 v30;
    f32 f3C, f40, f44, f48, f4C;
    s32 f50;
} S801587CC;
typedef struct ListNode80164 {
    struct ListNode80164 *next;
    u32 *data;
} ListNode80164;
extern ListNode80164 *HSD_SListAllocAndPrepend(ListNode80164 *, void *);
void HSD_CObjGetInterest(void *arg0, s32 arg1);
void HSD_CObjSetEyePosition(void *arg0, s32 arg1);
void HSD_Free(void *);
void HSD_ObjAllocInit(void *, int, int);
typedef struct List8013F2B8 {
    char pad[8];
    struct List8013F2B8 *next;
} List8013F2B8;
void HSD_StateSetNumTexGens(void);
void HSD_SetupPEMode(s32, s32);
typedef struct Node8013 {
    struct Node8013 *next;
    s32 unk4;
    s32 unk8;
} Node8013;
void *HSD_TObjAlloc(void);
void HSD_TObjFree(void **arg0);
s32 HSD_ImageDescAlloc(void);
void HSD_ImageDescFree(void *a);
void HSD_Free(void *);
void HSD_SetupPEMode(s32 arg0, s32 arg1_);
void HSD_StateSetCullMode(s32 arg0);
void HSD_SetupChannelAll(Node8013 *arg0);
void HSD_StateSetNumTexGens(void);
void HSD_StateInitTev(void);
void HSD_SetupTevStageAll(Node8013 *arg0);
void HSD_MObjAddShadowTexture(void *arg0);
void HSD_MObjDeleteShadowTexture(List8013F2B8 *arg0);
s32 HSD_LObjGetPosition(void *arg0);
s32 HSD_CObjSetCurrent(char *p);
void HSD_CObjEndCurrent(void);
void HSD_CObjGetInterest(void *arg0, s32 arg1);
void HSD_CObjSetEyePosition(void *arg0, s32 arg1);
f32 HSD_CObjGetTop(void *arg0);
f32 HSD_CObjGetBottom(void *arg0);
f32 HSD_CObjGetLeft(void *arg0);
f32 HSD_CObjGetRight(void *arg0);
f32 HSD_CObjGetNear(void *arg0);
void HSD_CObjSetScissorx4(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
void HSD_CObjSetViewportfx4(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3);
s32 HSD_CObjGetProjectionType(void *arg0);
void *HSD_CObjAlloc(void);
void HSD_ObjFree(void *, s32);
void HSD_ClearVtxDesc(void);
extern void GXSetVtxDesc(s32, s32);
extern void GXSetVtxAttrFmt(s32, s32, s32, s32, u8);
extern void GXLoadPosMtxImm(s32, s32);
extern void GXSetCurrentMtx(s32);
void HSD_JObjDispAll(N14C1B8 *arg0, void *arg1, s32 arg2, s32 arg3);
void HSD_JObjUnref(void *arg0);
extern void PSMTXConcat(void *, void *, void *);
extern void GXInvalidateTexAll(void);
void *HSD_ObjAlloc(void *a0);
void HSD_ObjFree(void *a0, s32 a1);
void HSD_ObjAllocInit(void *arg0, int arg1, int arg2);

ListNode80164 *HSD_SListAllocAndPrepend(ListNode80164 *arg0, void *arg1);
s32 HSD_SListRemove(s32 *arg0);
void HSD_Free(void *arg0);
s32 HSD_MemAlloc(s32 arg0);
void *HSD_ShadowGetAllocData(void) {
    extern char lbl_801FB5E8[];
    return lbl_801FB5E8;
}

void HSD_ShadowInitAllocData(void) {
    extern char lbl_801FB5E8[];
    HSD_ObjAllocInit(lbl_801FB5E8, 0x28, 4);
}

static inline void *shadowTObjAlloc(void) {
    char *tobj = HSD_TObjAlloc();
    *(int *)(tobj + 0x10) = 0;
    *(int *)(tobj + 0x40) = 0;
    *(int *)(tobj + 0x44) = 0;
    *(int *)(tobj + 0x4C) = 0x540103;
    *(s32 *)(tobj + 0x58) = HSD_ImageDescAlloc();
    return tobj;
}

void *HSD_ShadowAlloc(void) {
    extern char lbl_801FB5E8[];
    extern f32 lbl_80201DB0;
    extern f32 lbl_80201DB4;
    extern f32 lbl_80201DB8;
    extern f32 lbl_80201DBC;
    char *p = HSD_ObjAlloc(lbl_801FB5E8);
    f32 z;
    f32 a, b;
    memset(p, 0, 0x28);
    *(void **)(p + 4) = HSD_CObjAlloc();
    *(void **)(p + 8) = shadowTObjAlloc();
    z = lbl_80201DB0;
    *(f32 *)(p + 0xC) = z;
    *(f32 *)(p + 0x10) = lbl_80201DB4;
    *(f32 *)(p + 0x14) = z;
    *(f32 *)(p + 0x18) = z;
    *(u8 *)(p + 0x20) = 0;
    *(int *)(*(char **)(*(char **)(p + 8) + 0x58) + 8) = 0;
    *(s16 *)(*(char **)(*(char **)(p + 8) + 0x58) + 4) = 0x100;
    *(s16 *)(*(char **)(*(char **)(p + 8) + 0x58) + 6) = 0x100;
    a = lbl_80201DB8;
    b = lbl_80201DBC;
    HSD_CObjSetViewportfx4(*(void **)(p + 4), a, b, a, b);
    HSD_CObjSetScissorx4(*(void **)(p + 4), 0, 0x100, 0, 0x100);
    return p;
}

void HSD_ShadowRemove(void *arg0) {
    extern void HSD_TObjFree(void *);
    extern void HSD_ImageDescFree(u32 *);
    extern void HSD_MObjDeleteShadowTexture(void *);
    extern void HSD_ObjFree(char *, void *);
    extern void HSD_Free(u32);
    extern void HSD_ShadowDeleteObject(void *, int);
    extern char lbl_801FB5E8[];
    u8 *self = arg0;
    u32 *q;
    void **o;
    if (self != NULL) {
        if ((o = *(void ***)(self + 4)) != NULL) {
            int v;
            u16 c = ((u16 *)o)[2];
            v = (u16)0xFFFF == c;
            switch (v) {
            case 0:
                ((u16 *)o)[2] = c - 1;
                v = c == 0;
                break;
            default:
                break;
            }
            if (v != 0 && o != NULL) {
                (*(void (**)(void *))((u8 *)*o + 0x30))(o);
                (*(void (**)(void *))((u8 *)*o + 0x34))(o);
            }
        }
        HSD_ShadowDeleteObject(self, 0);
        if (*(s32 *)(self + 0x1C) != 0) {
            HSD_MObjDeleteShadowTexture(*(void **)(self + 8));
        }
        q = *(u32 **)(*(u8 **)(self + 8) + 0x58);
        if (*q != 0) {
            HSD_Free(*q);
        }
        o = *(void ***)(self + 8);
        HSD_ImageDescFree(*(u32 **)((u8 *)o + 0x58));
        HSD_TObjFree(o);
        HSD_ObjFree(lbl_801FB5E8, self);
    }
}

void HSD_ShadowInit(void *arg0) {
    extern char lbl_801FF318;
    u8 *t;
    if (arg0 == NULL) {
        __assert(lbl_801A7218, 0xF5, &lbl_801FF318);
    }
    t = *(u8 **)(*(u8 **)((u8 *)arg0 + 8) + 0x58);
    GXSetTexCopySrc(0, 0, *(u16 *)(t + 4), *(u16 *)(t + 6));
    GXSetTexCopyDst(*(u16 *)(t + 4), *(u16 *)(t + 6), 0x20, 0);
}

extern s32 GXGetTexBufferSize(u16, u16, s32, s32, s32);
extern void HSD_CObjSetScissorx4(void *, short, short, short, short);
extern void HSD_CObjSetViewportfx4(void *, f32, f32, f32, f32);
void HSD_ShadowSetSize(void *arg0, u16 w, u16 h) {
    extern f32 lbl_80201DB8;
    S8015818C *shadow = arg0;
    S8015818C_Rect *t;
    s32 size;
    if (shadow == NULL) {
        __assert("shadow.c", 0x115, "shadow");
    }
    if (w == 0) {
        __assert("shadow.c", 0x116, "width > 0");
    }
    if (h == 0) {
        __assert("shadow.c", 0x117, "height > 0");
    }
    t = shadow->f8->f58;
    if (t->f0 == 0 || t->w != w || t->h != h) {
        if (t->f0 != 0) {
            HSD_Free((void *)t->f0);
        }
        size = GXGetTexBufferSize(w, h, 0, 0, 0);
        if (size == 0) {
            __assert("shadow.c", 0x122, "size > 0");
        }
        t->f0 = HSD_MemAlloc(size);
        t->w = w;
        t->h = h;
        HSD_CObjSetViewportfx4((void *)shadow->f4, lbl_80201DB8, (f32)w, lbl_80201DB8, (f32)h);
        HSD_CObjSetScissorx4((void *)shadow->f4, 0, w, 0, h);
    }
}

void drawBackgroundRect(void *arg0) {
    extern char lbl_801A6CF0[];
    struct S7120 { s32 a; s32 b; s32 c; s32 d; };
    extern struct S7120 lbl_801A7120;
    extern f32 lbl_80201DC8, lbl_80201DCC;
    extern void HSD_ClearVtxDesc(void);
    extern void GXSetVtxDesc(s32, s32);
    extern void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
    extern void HSD_StateSetCullMode(s32);
    extern f32 HSD_CObjGetBottom(void *);
    extern f32 HSD_CObjGetLeft(void *);
    extern f32 HSD_CObjGetRight(void *);
    extern f32 HSD_CObjGetNear(void *);
    extern void GXBegin(int, int, int);
    void *obj = *(void **)((u8 *)arg0 + 4);
    f32 a, b, c, d, e;
    GXLoadPosMtxImm((s32)lbl_801A6CF0, 0);
    lbl_801A7120.d++;
    GXSetCurrentMtx(0);
    HSD_ClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    HSD_StateSetCullMode(2);
    a = HSD_CObjGetTop(obj);
    b = HSD_CObjGetBottom(obj);
    c = HSD_CObjGetLeft(obj);
    d = HSD_CObjGetRight(obj);
    e = HSD_CObjGetNear(obj);
    a = a * lbl_80201DC8;
    b = b * lbl_80201DC8;
    c = c * lbl_80201DC8;
    d = d * lbl_80201DC8;
    e = e * lbl_80201DCC;
    GXBegin(0x80, 0, 4);
    *(volatile f32 *)0xCC008000 = c;
    *(volatile f32 *)0xCC008000 = a;
    *(volatile f32 *)0xCC008000 = e;
    *(volatile f32 *)0xCC008000 = d;
    *(volatile f32 *)0xCC008000 = a;
    *(volatile f32 *)0xCC008000 = e;
    *(volatile f32 *)0xCC008000 = d;
    *(volatile f32 *)0xCC008000 = b;
    *(volatile f32 *)0xCC008000 = e;
    *(volatile f32 *)0xCC008000 = c;
    *(volatile f32 *)0xCC008000 = b;
    *(volatile f32 *)0xCC008000 = e;
}

typedef struct ShadowColor { u8 r, g, b, a; } ShadowColor;

typedef struct ShadowChan {
    struct ShadowChan *next;
    s32 chan;
    u32 flags;
    ShadowColor amb_color;
    ShadowColor mat_color;
    u8 enable;
    s32 amb_src;
    s32 mat_src;
    s32 light_mask;
    s32 diff_fn;
    s32 attn_fn;
    void *aobj;
} ShadowChan;

typedef struct ShadowTevDesc {
    struct ShadowTevDesc *next;
    u32 flags;
    s32 stage;
    s32 coord;
    s32 map;
    s32 color;
    s32 clr_op;
    s32 clr_a, clr_b, clr_c, clr_d;
    s32 clr_scale;
    s32 clr_bias;
    u8 clr_clamp;
    s32 clr_out_reg;
    s32 alpha_op;
    s32 alpha_a, alpha_b, alpha_c, alpha_d;
    s32 alpha_scale;
    s32 alpha_bias;
    u8 alpha_clamp;
    s32 alpha_out_reg;
    s32 mode;
    s32 ras_swap;
    s32 tex_swap;
    s32 kcsel;
    s32 kasel;
} ShadowTevDesc;

typedef struct ShadowPEDesc {
    u8 flags;
    u8 ref0;
    u8 ref1;
    u8 dst_alpha;
    u8 type;
    u8 src_factor;
    u8 dst_factor;
    u8 logic_op;
    u8 z_comp;
    u8 alpha_comp0;
    u8 alpha_op;
    u8 alpha_comp1;
} ShadowPEDesc;

static ShadowChan shadow_chan = {
    NULL, 4, 0, { 0, 0, 0, 0 }, { 0, 0, 0, 0xFF }, 0, 0, 0, 0, 2, 2, NULL,
};

static ShadowTevDesc shadow_tev = {
    NULL, 1, 0, 0xFF, 0xFF, 4,
    0, 15, 15, 15, 10, 0, 0, 1, 0,
    0, 7, 7, 7, 5, 0, 0, 1, 0,
    0, 0, 0, 0, 0,
};

static ShadowPEDesc shadow_pe = { 9, 0, 0, 0, 0, 4, 5, 15, 7, 7, 0, 7 };

u32 HSD_ShadowStartRender(S8015818C *arg0) {
    extern u32 HSD_CObjSetCurrent(u32);
    extern void HSD_StateInitTev(void);
    extern void HSD_SetupTevStageAll(void *);
    extern void HSD_StateSetNumTexGens(void);
    extern void HSD_SetupPEMode(int, void *);
    extern void HSD_SetupChannelAll(void *);
    extern void GXSetScissor(int, int, int, int);
    extern void HSD_JObjDispAll(u32, int, int, int);
    extern u32 HSD_CObjEndCurrent(void);
    S8015818C_Rect *t;
    S8015818C_Node *n;
    u32 ret;
    if (arg0 == NULL) {
        __assert("shadow.c", 0x167, "shadow");
    }
    if (arg0->f4 == 0) {
        __assert("shadow.c", 0x168, "shadow->camera");
    }
    if (arg0->f8 == 0) {
        __assert("shadow.c", 0x169, "shadow->texture");
    }
    if (arg0->f8->f58 == 0) {
        __assert("shadow.c", 0x16A, "shadow->texture->imagedesc");
    }
    ret = arg0->f4;
    t = arg0->f8->f58;
    if (arg0->list != 0) {
        HSD_CObjSetCurrent(ret);
        HSD_StateInitTev();
        HSD_SetupTevStageAll(&shadow_tev);
        HSD_StateSetNumTexGens();
        HSD_SetupPEMode(0, &shadow_pe);
        shadow_chan.mat_color.r = 0xFF;
        shadow_chan.mat_color.g = 0xFF;
        shadow_chan.mat_color.b = 0xFF;
        HSD_SetupChannelAll(&shadow_chan);
        GXSetScissor(0, 0, t->w, t->h);
        drawBackgroundRect(arg0);
        shadow_chan.mat_color.r = arg0->f20;
        shadow_chan.mat_color.g = arg0->f20;
        shadow_chan.mat_color.b = arg0->f20;
        HSD_SetupChannelAll(&shadow_chan);
        GXSetScissor(2, 2, t->w - 4, t->h - 4);
        n = arg0->list;
        while (n != NULL) {
            HSD_JObjDispAll(n->f4, 0, 5, 0x4000000);
            n = n->next;
        }
        ret = HSD_CObjEndCurrent();
    }
    return ret;
}

void HSD_ShadowEndRender(void *arg0) {
    extern char lbl_801FF318;
    extern void HSD_ShadowSetSize(void *, u16, u16);
    extern void GXCopyTex(u32, int);
    extern void GXPixModeSync();
    extern void GXInvalidateTexAll();
    extern void makeMatrix(void *);
    u32 *p;
    if (arg0 == NULL) {
        __assert(lbl_801A7218, 0x1F5, &lbl_801FF318);
    }
    p = *(u32 **)(*(u8 **)((u8 *)arg0 + 8) + 0x58);
    if (p[0] == 0) {
        HSD_ShadowSetSize(arg0, ((u16 *)p)[2], ((u16 *)p)[3]);
    }
    GXCopyTex(p[0], 1);
    GXPixModeSync();
    GXInvalidateTexAll();
    makeMatrix(arg0);
}

void fn_80158390(s32 *arg0, void *arg1, f32 farg0) {
    M2C_UNK PSVECAdd(void *, void *, void *);
    M2C_UNK PSVECScale(void *, void *, f32);
    f32 PSVECMag(void *);
    M2C_UNK HSD_LObjGetPosition(void *, void *);
    M2C_UNK HSD_CObjGetInterest(s32, void *);
    M2C_UNK HSD_CObjSetEyePosition(s32, void *);
    extern M2C_UNK lbl_801FF318;
    extern M2C_UNK lbl_801FF320;
    extern M2C_UNK lbl_801FF328;
    extern f32 lbl_80201DB8;
    f32 sp2C[3];
    f32 sp20[3];
    f32 sp14[3];
    u8 *file = lbl_801A7218;

    if (arg0 == NULL) {
        __assert(file, 0x219, &lbl_801FF318);
    }
    if (arg1 == NULL) {
        __assert(file, 0x21A, &lbl_801FF320);
    }
    switch (M2C_FIELD(arg1, u16 *, 8) & 3) {
    case 1:
        if (!(farg0 > lbl_80201DB8)) {
            __assert(file, 0x21E, file + 0x11C);
        }
        HSD_CObjGetInterest(arg0[1], sp20);
        HSD_LObjGetPosition(arg1, sp14);
        PSVECScale(sp14, sp14, farg0 / PSVECMag(sp14));
        PSVECAdd(sp20, sp14, sp2C);
        HSD_CObjSetEyePosition(arg0[1], sp2C);
        break;
    case 2:
    case 3:
        HSD_LObjGetPosition(arg1, sp2C);
        HSD_CObjSetEyePosition(arg0[1], sp2C);
        break;
    default:
        __assert(file, 0x22E, &lbl_801FF328);
        break;
    }
}

void HSD_ShadowSetActive(char *obj, s32 val) {
    extern void HSD_ShadowSetSize(void *, u16, u16);
    extern char lbl_801FF318;
    if (obj == NULL) {
        __assert(lbl_801A7218, 0x244, &lbl_801FF318);
    }
    if ((*(s32 *)(obj + 0x1c) != 0 && val != 0) || (*(s32 *)(obj + 0x1c) == 0 && val == 0)) {
        return;
    }
    *(s32 *)(obj + 0x1c) = val;
    if (val != 0) {
        u32 *r = *(u32 **)(*(char **)(obj + 8) + 0x58);
        if (r[0] == 0) {
            HSD_ShadowSetSize(obj, ((u16 *)r)[2], ((u16 *)r)[3]);
        }
        HSD_MObjAddShadowTexture(*(void **)(obj + 8));
    } else {
        HSD_MObjDeleteShadowTexture(*(void **)(obj + 8));
    }
}

void HSD_ShadowAddObject(void **head, void *item) {
    extern char lbl_801A7344[];
    extern char lbl_801A7350[];
    void **p;
    if (head == NULL || item == NULL) {
        return;
    }
    for (p = *head; p != NULL; p = (void **)*p) {
        if (p[1] == item) {
            return;
        }
    }
    *head = HSD_SListAllocAndPrepend(*head, item);
    if (item != NULL) {
        u16 *cnt = (u16 *)((char *)item + 4);
        *cnt = *cnt + 1;
        if (*cnt == 0xFFFF) {
            __assert(lbl_801A7344, 0x5d, lbl_801A7350);
        }
    }
}

void HSD_ShadowDeleteObject(void **arg0, void *arg1) {
    if (arg0 != 0) {
        if (arg1 != 0) {
            while (*arg0 != 0) {
                if (((void **)*arg0)[1] == arg1) {
                    HSD_JObjUnref(arg1);
                    *arg0 = (void *)HSD_SListRemove((s32 *)*arg0);
                    return;
                }
                arg0 = (void **)*arg0;
            }
        } else {
            while (*arg0 != 0) {
                HSD_JObjUnref(((void **)*arg0)[1]);
                *arg0 = (void *)HSD_SListRemove((s32 *)*arg0);
            }
        }
    }
}

extern void C_MTXLightFrustum(f32 *m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 sx, f32 sy, f32 ox, f32 oy);
extern void C_MTXLightPerspective(f32 *m, f32 fov, f32 aspect, f32 a, f32 b, f32 c, f32 d);
extern void C_MTXLightOrtho(f32 m[4][4], f32 t, f32 b, f32 l, f32 r, f32 sS, f32 sT, f32 tS, f32 tT);
extern u8 lbl_801FF328;
void makeMatrix(u8 *arg0) {
    f32 mtx[12];
    f32 pad[1];
    u8 *p = *(u8 **)(arg0 + 4);
    pad[0] = 0;
    switch (HSD_CObjGetProjectionType(p)) {
    case 1:
        p = *(u8 **)(arg0 + 4);
        C_MTXLightPerspective(mtx, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(arg0 + 0xC), *(f32 *)(arg0 + 0x10), *(f32 *)(arg0 + 0x14), *(f32 *)(arg0 + 0x18));
        break;
    case 2:
        p = *(u8 **)(arg0 + 4);
        C_MTXLightFrustum(mtx, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(arg0 + 0xC), *(f32 *)(arg0 + 0x10), *(f32 *)(arg0 + 0x14), *(f32 *)(arg0 + 0x18));
        break;
    case 3:
        p = *(u8 **)(arg0 + 4);
        C_MTXLightOrtho((void *)mtx, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(arg0 + 0xC), *(f32 *)(arg0 + 0x10), *(f32 *)(arg0 + 0x14), *(f32 *)(arg0 + 0x18));
        break;
    default:
        __assert(lbl_801A7218, 0x2BA, &lbl_801FF328);
        break;
    }
    PSMTXConcat(mtx, *(u8 **)(arg0 + 4) + 0x54, *(u8 **)(arg0 + 8) + 0x74);
}

extern u8 lbl_801A7218[];
extern u8 lbl_801FF32C;
extern f32 lbl_80201DD0;
extern f32 lbl_80201DD4;
void HSD_ViewingRectInit(S801587CC *arg0, S801587CC *arg1, s32 arg2, void *arg3, s32 arg4) {
    V3 sp1C;
    void __assert(void *, int, void *);
    void PSVECSubtract(s32, void *, void *);
    void PSVECNormalize(void *, void *);
    f32 PSVECMag(void *);
    void PSVECCrossProduct(void *, void *, void *);

    if (arg0 == NULL) {
        __assert(lbl_801A7218, 0x31B, &lbl_801FF32C);
    }
    *(V3 *)arg0 = *(V3 *)arg1;
    PSVECSubtract(arg2, arg1, &arg0->v24);
    PSVECNormalize(&arg0->v24, &arg0->v30);
    PSVECNormalize(arg3, &sp1C);
    PSVECCrossProduct(&arg0->v30, &sp1C, &arg0->v18);
    PSVECCrossProduct(&arg0->v18, &arg0->v30, &arg0->v0C);
    arg0->f3C = PSVECMag(&arg0->v24);
    arg0->f40 = arg0->f4C = lbl_80201DD0;
    arg0->f44 = arg0->f48 = lbl_80201DD4;
    arg0->f50 = arg4;
}
