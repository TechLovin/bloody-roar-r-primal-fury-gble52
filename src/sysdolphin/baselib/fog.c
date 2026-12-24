/* 0x80156E5C-0x80157650. File name from an assert. */
#include "common.h"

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
s32 HSD_CObjGetCurrent(void);
void HSD_FogSet(u8 *o) {
    extern s32 lbl_80201D80;
    extern f32 lbl_80201D84;
    extern f32 lbl_80201D88;
    extern f32 lbl_80201D8C;
    extern f32 lbl_80201D90;
    extern f32 lbl_80201D94;
    extern char lbl_801A6FF4[];
    extern char lbl_801FF2C0;
    extern void GXSetFog(s32, void *, f32, f32, f32, f32);
    extern void GXInitFogAdjTable(void *, u16, void *);
    extern void GXSetFogRangeAdj(u8, u16, void *);
    extern void GXGetProjectionv(f32 *);
    extern void GXGetViewportv(f32 *);
    extern void HSD_Panic(void *, s32, void *);
    extern s32 fn_80157338(void *);
    u8 sp88[0x18];
    f32 sp70[4];
    f32 sp30[16];
    s32 spC;
    f32 sp14[7];
    s32 sp10;
    s32 *pC;
    u8 *c;
    s32 g;
    s32 flags;
    s32 a;
    s32 b;
    void *m;
    f32 f0;

    if (o == NULL) {
        sp10 = lbl_80201D80;
        GXSetFog(0, &sp10, lbl_80201D84, lbl_80201D84, lbl_80201D84, lbl_80201D84);
        return;
    }
    g = HSD_CObjGetCurrent();
    if (g == 0) {
        HSD_Panic(&lbl_801FF2C0, 0x4F, lbl_801A6FF4);
    }
    pC = &spC;
    spC = *(s32 *)(o + 0x18);
    f0 = HSD_CObjGetFar((void *)g);
    GXSetFog(*(s32 *)(o + 8), pC, *(f32 *)(o + 0x10), *(f32 *)(o + 0x14), HSD_CObjGetNear((void *)g), f0);
    c = o != NULL ? *(u8 **)(o + (s32)0xC) : NULL;
    flags = fn_80157338(c);
    if (c != NULL && (flags & 7)) {
        GXGetViewportv(sp70);
        if (flags & 1) {
            s32 v = c == NULL ? -1 : *(s16 *)(c + 0xC);
            a = (s32)(sp70[0] + sp70[1] * (f32)(v + 0x140) / lbl_80201D88);
        } else {
            a = (s32)(sp70[1] * lbl_80201D8C + sp70[0]);
        }
        if (flags & 2) {
            b = c == NULL ? -1 : *(u16 *)(c + 0xE);
        } else {
            b = sp70[1];
        }
        if (flags & 4) {
            m = c == NULL ? NULL : c + 0x10;
        } else {
            m = sp30;
            memset(m, 0, 0x40);
            GXGetProjectionv(sp14);
            if ((s32)*(sp14 + 0) != 0) {
                sp30[0] = sp14[1];
                sp30[3] = sp14[2];
                sp30[5] = sp14[3];
                sp30[10] = sp14[5];
                sp30[7] = sp14[4];
                sp30[11] = sp14[6];
                sp30[15] = lbl_80201D94;
            } else {
                sp30[0] = sp14[1];
                sp30[2] = sp14[2];
                sp30[5] = sp14[3];
                sp30[6] = sp14[4];
                sp30[10] = sp14[5];
                sp30[11] = sp14[6];
                sp30[14] = lbl_80201D90;
            }
        }
        GXInitFogAdjTable(sp88, b, m);
        GXSetFogRangeAdj(1, a, sp88);
        return;
    }
    GXSetFogRangeAdj(0, 0, NULL);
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
    extern void GXGetViewportv(void *);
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
            GXGetViewportv(tmp);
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
    extern f32 lbl_80201DA0;
    if (p != NULL) {
        switch (id) {
        case 1:
            *(f32 *)(p + 0x10) = *v;
            break;
        case 2:
            *(f32 *)(p + 0x14) = *v;
            break;
        case 5:
            p[0x18] = (s32)(lbl_80201DA0 * *v);
            break;
        case 6:
            p[0x19] = (s32)(lbl_80201DA0 * *v);
            break;
        case 7:
            p[0x1A] = (s32)(lbl_80201DA0 * *v);
            break;
        case 8:
            p[0x1B] = (s32)(lbl_80201DA0 * *v);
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

typedef struct HSD_Fog {
    /* 0x00 */ HSD_Obj object;
    /* 0x08 */ u32 type;
    /* 0x0C */ HSD_Obj *fog_adj;
    /* 0x10 */ f32 start;
    /* 0x14 */ f32 end;
    /* 0x18 */ u8 color[4];
    /* 0x1C */ Obj8013F8EC *aobj;
} HSD_Fog;

static inline BOOL ref_DEC(HSD_Obj *o) {
    BOOL ret;
    if ((ret = (o->ref_count == 0xFFFF))) {
        return ret;
    }
    return o->ref_count-- == 0;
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

void FogRelease(void *arg0) {
    M2C_UNK HSD_AObjRemove(s32);
    extern char lbl_801A6F78[];
    void *self = arg0;
    s32 var_r0;
    u16 temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;
    void *temp_r30;

    if ((temp_r30 = M2C_FIELD(self, void **, 0xC)) != NULL) {
        temp_r4 = M2C_FIELD(temp_r30, u16 *, 4);
        var_r0 = temp_r4 == 0xFFFF;
        switch (var_r0) {
        case 0:
            M2C_FIELD(temp_r30, u16 *, 4) = (u16) (temp_r4 - 1);
            var_r0 = temp_r4 == 0;
            break;
        default:
            break;
        }
        if ((var_r0 != 0) && (temp_r30 != NULL)) {
            temp_r4_2 = M2C_FIELD(temp_r30, void **, 0);
            M2C_FIELD(temp_r4_2, M2C_UNK (**)(void *, void *), 0x30)(temp_r30, temp_r4_2);
            temp_r4_3 = M2C_FIELD(temp_r30, void **, 0);
            M2C_FIELD(temp_r4_3, M2C_UNK (**)(void *, void *), 0x34)(temp_r30, temp_r4_3);
        }
    }
    HSD_AObjRemove(M2C_FIELD(self, s32 *, 0x1C));
    M2C_FIELD(M2C_FIELD(lbl_801A6F78, void **, 0x14), M2C_UNK (**)(void *, void *), 0x30)(self, M2C_FIELD(lbl_801A6F78, void **, 0x14));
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
