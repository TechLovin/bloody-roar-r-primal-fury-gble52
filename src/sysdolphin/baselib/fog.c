/* 0x80156E5C-0x80157650. File name from an assert. */
#include "common.h"
#include "dolphin/gx/GXGet.h"
#include "dolphin/gx/GXPixel.h"

extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern void HSD_Panic(void *, s32, void *);
extern void __assert(void *, int, void *);
extern void HSD_FogAdjInit(u8 *a, u8 *b);
void __assert(void *, int, void *);
extern void *memcpy(void *, const void *, u32);
extern void HSD_Panic(void *, s32, void *);
void HSD_AObjRemove(void *);
typedef struct Obj8013F8EC {
    char pad[0x14];
    void *unk14;
    void *unk18;
} Obj8013F8EC;
void hsdInitClassInfo(void *, void *, void *, void *, int, int);
void HSD_AObjRemove(void *);
void HSD_AObjRemove(void *);
void HSD_AObjRemove();
void HSD_AObjRemove(Obj8013F8EC *arg0);
f32 HSD_CObjGetNear(void *arg0);
f32 HSD_CObjGetFar(void *arg0);
void *HSD_CObjGetCurrent(void);

typedef struct HSD_Obj HSD_Obj;

typedef struct HSD_ObjInfo {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ struct HSD_ObjInfo *parent;
    /* 0x18 */ u8 pad18[0x18];
    /* 0x30 */ void (*release)(HSD_Obj *);
    /* 0x34 */ void (*destroy)(HSD_Obj *);
} HSD_ObjInfo;

struct HSD_Obj {
    /* 0x00 */ HSD_ObjInfo *class_info;
    /* 0x04 */ u16 ref_count;
};

typedef struct HSD_FogAdj {
    /* 0x00 */ HSD_Obj object;
    /* 0x08 */ s32 flags;
    /* 0x0C */ s16 center;
    /* 0x0E */ u16 width;
    /* 0x10 */ f32 mtx[4][4];
} HSD_FogAdj;

typedef struct HSD_Fog {
    /* 0x00 */ HSD_Obj object;
    /* 0x08 */ GXFogType type;
    /* 0x0C */ HSD_Obj *fog_adj;
    /* 0x10 */ f32 start;
    /* 0x14 */ f32 end;
    /* 0x18 */ GXColor color;
    /* 0x1C */ Obj8013F8EC *aobj;
} HSD_Fog;

s32 fn_80157338(void *arg0);

static inline void FogSetParams(HSD_Fog *fog) {
    extern char lbl_801A6FF4[];
    extern char lbl_801FF2C0;
    void *cobj = HSD_CObjGetCurrent();

    if (cobj == NULL) {
        HSD_Panic(&lbl_801FF2C0, 0x4F, lbl_801A6FF4);
    }
    GXSetFog(fog->type, fog->start, fog->end, HSD_CObjGetNear(cobj), HSD_CObjGetFar(cobj), fog->color);
}

void HSD_FogSet(HSD_Fog *fog) {
    HSD_FogAdj *adj;
    s32 flags;

    if (fog == NULL) {
        GXColor color = { 0, 0, 0, 0 };
        GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, color);
        return;
    }
    FogSetParams(fog);
    adj = fog != NULL ? (HSD_FogAdj *)fog->fog_adj : NULL;
    flags = fn_80157338(adj);
    if (adj != NULL && (flags & 7)) {
        GXFogAdjTable table;
        f32 vp[6];
        f32 proj[4][4];
        f32 p[7];
        s32 center;
        s32 width;
        f32 (*mtx)[4];

        GXGetViewportv(vp);
        if (flags & 1) {
            center = vp[0] + vp[2] * (f32)((adj == NULL ? -1 : adj->center) + 320) / 640.0f;
        } else {
            center = vp[0] + vp[2] / 2.0f;
        }
        if (flags & 2) {
            width = adj == NULL ? -1 : adj->width;
        } else {
            width = vp[2];
        }
        if (flags & 4) {
            mtx = adj == NULL ? NULL : adj->mtx;
        } else {
            mtx = proj;
            memset(mtx, 0, sizeof(proj));
            GXGetProjectionv(p);
            switch ((s32)p[0]) {
            case GX_PERSPECTIVE:
                proj[0][0] = p[1];
                proj[0][2] = p[2];
                proj[1][1] = p[3];
                proj[1][2] = p[4];
                proj[2][2] = p[5];
                proj[2][3] = p[6];
                proj[3][2] = -1.0f;
                break;
            default:
                proj[0][0] = p[1];
                proj[0][3] = p[2];
                proj[1][1] = p[3];
                proj[1][3] = p[4];
                proj[2][2] = p[5];
                proj[2][3] = p[6];
                proj[3][3] = 1.0f;
                break;
            }
        }
        GXInitFogAdjTable(&table, width, mtx);
        GXSetFogRangeAdj(GX_ENABLE, center, &table);
        return;
    }
    GXSetFogRangeAdj(GX_DISABLE, 0, NULL);
}

void *HSD_FogLoadDesc(void *arg0) {
    extern char lbl_801A6F78[];
    extern char lbl_801FF2C0;
    extern char lbl_801FF2C8;
    extern void *hsdNew();
    extern void *HSD_FogAdjLoadDesc(void *);
    extern void HSD_FogInit(void *, void *);
    s32 pad[2];
    void *p = hsdNew(lbl_801A6F78);
    if (p == NULL) {
        __assert(&lbl_801FF2C0, 0x98, &lbl_801FF2C8);
    }
    if (p == NULL) {
        __assert(&lbl_801FF2C0, 0xA5, &lbl_801FF2C8);
    }
    HSD_FogInit(p, arg0);
    if (*(void **)((u8 *)arg0 + 4) != NULL) {
        *(void **)((u8 *)p + 0xC) = HSD_FogAdjLoadDesc(*(void **)((u8 *)arg0 + 4));
    }
    return p;
}

void HSD_FogInit(void *a, void *b) {
    extern void GXGetViewportv(f32 *);
    u8 *d = a;
    u8 *s = b;
    u8 tmp[0x10];
    if (d != NULL) {
        if (s != NULL) {
            *(u32 *)(d + 8) = *(u32 *)s;
            *(f32 *)(d + 0x10) = *(f32 *)(s + 8);
            *(f32 *)(d + 0x14) = *(f32 *)(s + 0xC);
            *(u32 *)(d + 0x18) = *(u32 *)(s + 0x10);
        } else {
            GXGetViewportv((f32 *)tmp);
            *(u32 *)(d + 8) = 2;
            *(f32 *)(d + 0x10) = *(f32 *)(tmp + 0x10);
            *(f32 *)(d + 0x14) = *(f32 *)(tmp + 0x14);
            d[0x18] = 0xFF;
            d[0x19] = 0xFF;
            d[0x1A] = 0xFF;
            d[0x1B] = 0xFF;
        }
    }
}

void *HSD_FogAdjLoadDesc(void *arg0) {
    extern u8 lbl_801A6FB8[];
    extern char lbl_801FF2C0;
    extern char lbl_801FF2CC;
    s32 pad[2];
    void *p = (void *)hsdNew(lbl_801A6FB8);
    if (p == NULL) {
        __assert(&lbl_801FF2C0, 0xE2, &lbl_801FF2CC);
    }
    if (p == NULL) {
        __assert(&lbl_801FF2C0, 0xF2, &lbl_801FF2CC);
    }
    HSD_FogAdjInit(p, arg0);
    return p;
}

void HSD_FogAdjInit(u8 *a, u8 *b) {
    if (a != NULL) {
        if (b != NULL) {
            *(s32 *)(a + 8) = *(s32 *)b;
            *(u16 *)(a + 0xE) = *(u16 *)(b + 6);
            *(s16 *)(a + 0xC) = *(s16 *)(b + 4);
            memcpy(a + 0x10, b + 8, 0x40);
        } else {
            *(s32 *)(a + 8) = 0;
            *(u16 *)(a + 0xE) = 0;
            *(s16 *)(a + 0xC) = 0;
            memset(a + 0x10, 0, 0x40);
        }
    }
}

s32 fn_80157338(void *arg0) {
    if (arg0 != NULL) {
        return M2C_FIELD(arg0, s32 *, 8);
    }
    return 0;
}

void FogUpdateFunc(u8 *p, u32 id, f32 *v) {
    if (p != NULL) {
        switch (id) {
        case 1:
            *(f32 *)(p + 0x10) = *v;
            break;
        case 2:
            *(f32 *)(p + 0x14) = *v;
            break;
        case 5:
            p[0x18] = (s32)(255.0f * *v);
            break;
        case 6:
            p[0x19] = (s32)(255.0f * *v);
            break;
        case 7:
            p[0x1A] = (s32)(255.0f * *v);
            break;
        case 8:
            p[0x1B] = (s32)(255.0f * *v);
            break;
        case 20: {
            s32 x = (s32)*v;
            u8 *q = p != NULL ? *(u8 **)(p + 0xC) : NULL;
            if (q != NULL) {
                if (x <= -0x140) {
                    *(s16 *)(q + 0xC) = -0x140;
                } else if (x >= 0x140) {
                    *(s16 *)(q + 0xC) = 0x140;
                } else {
                    *(s16 *)(q + 0xC) = x;
                }
            }
            break;
        }
        case 21: {
            s32 y = (s32)*v;
            u8 *q = p != NULL ? *(u8 **)(p + 0xC) : NULL;
            if (q != NULL) {
                if (y <= 0) {
                    *(s16 *)(q + 0xE) = 0;
                } else if (y >= 0x280) {
                    *(s16 *)(q + 0xE) = 0x280;
                } else {
                    *(u16 *)(q + 0xE) = y;
                }
            }
            break;
        }
        case 0: case 3: case 4:
            break;
        }
    }
}

static inline BOOL ref_DEC(void *o) {
    BOOL ret;
    if ((ret = (M2C_FIELD(o, u16 *, 4) == 0xFFFF))) {
        return ret;
    }
    return M2C_FIELD(o, u16 *, 4)-- == 0;
}

static inline void hsdDelete(HSD_Obj *o) {
    if (o != NULL) {
        o->class_info->release(o);
        o->class_info->destroy(o);
    }
}

static inline void HSD_FogAdjUnref(HSD_Obj *adj) {
    if (adj != NULL) {
        if (ref_DEC(adj)) {
            hsdDelete(adj);
        }
    }
}

void FogRelease(HSD_Obj *o) {
    extern HSD_ObjInfo lbl_801A6F78;
    HSD_Fog *fog = (HSD_Fog *)o;

    HSD_FogAdjUnref(fog->fog_adj);
    HSD_AObjRemove(fog->aobj);
    lbl_801A6F78.parent->release(o);
}

void FogInfoInit(void) {
    extern char lbl_801A6F78[];
    extern char lbl_801A71B0[];
    extern char lbl_801FF2D0[4];
    void hsdInitClassInfo(void *, void *, void *, void *, int, int);
    void FogUpdateFunc(void *);
    hsdInitClassInfo(lbl_801A6F78, lbl_801A71B0, lbl_801A6F78 + 0xF4, lbl_801FF2D0, 0x40, 0x20);
    *(void **)(lbl_801A6F78 + 0x30) = FogRelease;
    *(void **)(lbl_801A6F78 + 0x3C) = FogUpdateFunc;
}

void FogAdjInfoInit(void) {
    extern char lbl_801A6F78[];
    extern char lbl_801A71B0[];
    void hsdInitClassInfo(void *, void *, void *, void *, int, int);
    hsdInitClassInfo(lbl_801A6F78 + 0x40, lbl_801A71B0, lbl_801A6F78 + 0xF4, lbl_801A6F78 + 0x10C, 0x3C, 0x54);
}
