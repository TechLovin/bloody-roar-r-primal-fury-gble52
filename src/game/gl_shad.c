/* 0x8001AD70-0x8001BE98. Original file name, from an assert; boundaries from constant pools. */
#include "common.h"

typedef struct F2A8 { s32 *unk0; void *unk4; u8 pad8[0x18]; u8 unk20; u8 pad21[3]; struct F2AC *unk24; } F2A8;
typedef struct F2AC { u8 pad[8]; u16 unk8; u8 padA[6]; u8 unk10, unk11, unk12; } F2AC;
typedef struct F2V { f32 x, y, z; } F2V;

static inline f32 fabs_bits(f32 v) {
    *(u32 *)&v &= 0x7FFFFFFF;
    return v;
}

s32 fn_800083E8(s32 n);
typedef struct LNode { struct LNode *prev; struct LNode *next; struct LObj *obj; } LNode;
typedef struct LObj { int unk0; u32 flags; } LObj;
typedef struct LOwner { char pad[0x14]; u32 flags; LNode *list; } LOwner;
typedef struct ZSub { u8 pad[8]; u16 flags; u8 padA[2]; struct ZSub *next; } ZSub;
typedef struct ZNode { u16 id; u8 pad2[6]; struct ZNode *next; u8 padC[0x1C]; ZSub *sub; } ZNode;
extern void HSD_JObjWalkTree(void *, void *, int);
extern u8 lbl_801A8D78[];
extern void __assert(void *, int, void *);
s32 fn_800083E8(s32 arg0);
void fn_8000A244(s32 a, s32 b);
extern void fn_80012FBC(void *, s32, s32);
extern void fn_800130F8(void *, s32, s32);
void fn_80012FBC(void *arg0, s32 idx, s32 mode);
void fn_800130F8(void *arg0, s32 idx, s32 mode);
void fn_8001B2A8();
void fn_8001AD70(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg0 != NULL) {
        ((s32 *)(arg0 + 0x110))[arg2] = fn_8001AF94(arg1, arg3);
        HSD_ShadowAddObject(((s32 *)(arg0 + 0x110))[arg2], *(s32 *)(arg0 + 0x30));
        HSD_ShadowSetActive(((s32 *)(arg0 + 0x110))[arg2], 1);
    }
}

void fn_8001ADD8(u8 *arg0, s32 arg1) {
    s32 i;
    if (arg0 != NULL) {
        if (*(u32 *)arg0 & 0x800) {
            fn_80012FBC(arg0, *(s32 *)(arg0 + 0x10C), 1);
            fn_800130F8(arg0, *(s32 *)(arg0 + 0x10C), 0);
        }
        for (i = 0; i < 2; i++) {
            if (*(u32 *)(arg0 + 0x110 + i * 4) != 0) {
                fn_8001B2A8(*(u32 *)(arg0 + 0x110 + i * 4), *(s32 *)(*(u8 **)(arg0 + 0x38) + 0x2C4), *(s32 *)(arg0 + 0x118 + i * 4), arg1);
            }
        }
    }
}

ZSub *fn_8001AE84(s32 arg0) {
    extern ZNode **lbl_801FFFEC;
    extern u8 lbl_801FFFC8;
    s32 i;
    s32 cnt = -1;
    ZSub *s;
    ZNode *n;
    ZSub *next;
    for (i = 0; i <= lbl_801FFFC8; i++) {
        for (n = lbl_801FFFEC[i & 0xFF]; n != 0; n = n->next) {
            if (n->id == 0x6000) {
                if (n == 0) {
                    break;
                }
                for (s = n->sub; s != 0; s = next) {
                    next = (s == 0) ? 0 : s->next;
                    if (s->flags & 3) {
                        cnt++;
                        if (cnt == arg0) {
                            return s;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

void fn_8001AF28(u8 *arg0, s32 arg1) {
    s32 i;
    if (arg0 != NULL) {
        for (i = 0; i < 2; i++) {
            if (*(u32 *)(arg0 + 0x110 + i * 4) != 0) {
                HSD_ShadowSetActive(*(u32 *)(arg0 + 0x110 + i * 4), arg1);
            }
        }
    }
}

int fn_8001AF94(arg0)
u8 *arg0;
{
    extern char lbl_8017C760[], lbl_8017C76C[], lbl_801FD9F0, lbl_801FD9F8;
    extern f32 lbl_80200330, lbl_80200334;
    extern void *HSD_ShadowAlloc();
    extern void __assert(void *, int, void *);
    extern void HSD_CObjSetProjectionType(void *, s32);
    extern void HSD_ShadowSetSize(void *, s32, s32);
    extern void HSD_CObjSetNear(void *, f32);
    extern void HSD_CObjSetFar(void *, f32);
    u8 *p = HSD_ShadowAlloc();
    if (p == NULL) {
        __assert(lbl_8017C760, 0x73, &lbl_801FD9F0);
    }
    *(u8 **)(p + 0x24) = arg0;
    switch (*(u16 *)(arg0 + 8) & 3) {
    case 1:
        HSD_CObjSetProjectionType(*(void **)(p + 4), 3);
        break;
    case 2:
    case 3:
        HSD_CObjSetProjectionType(*(void **)(p + 4), 2);
        break;
    default:
        __assert(lbl_8017C76C, 0x12D, &lbl_801FD9F8);
        break;
    }
    HSD_ShadowSetSize(p, 0x200, 0x200);
    HSD_CObjSetNear(*(void **)(p + 4), lbl_80200330);
    HSD_CObjSetFar(*(void **)(p + 4), lbl_80200334);
    return (int)p;
}

void fn_8001B068(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    extern void atan2(f32, f32);
    extern f32 HSD_CObjGetEyeDistance(s32);
    extern void HSD_CObjSetFov(s32);
    extern void HSD_CObjSetAspect(s32, f32);
    extern f32 HSD_CObjGetNear(s32);
    extern s32 HSD_CObjGetProjectionType(s32);
    extern void HSD_CObjSetFrustum(s32, f32, f32, f32, f32);
    extern void HSD_CObjSetOrtho(s32, f32, f32, f32, f32);
    extern void __assert(void *, s32, void *);
    extern char lbl_8017C760[];
    extern char lbl_801FD9F0, lbl_801FD9F8;
    extern f32 lbl_80200338;
    extern f32 lbl_8020033C;
    char *file = lbl_8017C760;
    s32 obj;
    f32 var_f2;
    f32 var_f31;
    f32 var_f30;
    f32 var_f29;

    if (arg0 == NULL) {
        __assert(file + 0xC, 0x13D, &lbl_801FD9F0);
    }
    obj = ((s32 *)arg0)[1];
    var_f31 = HSD_CObjGetEyeDistance(obj);
    if (!(var_f31 > lbl_80200338)) {
        var_f31 = lbl_8020033C;
    }
    if (!(var_f31 > 0.0f)) {
        __assert(file + 0xC, 0x14E, file + 0x18);
    }
    switch (HSD_CObjGetProjectionType(obj)) {
    case 1:
        if (fabs_bits(farg0) > fabs_bits(farg1)) {
            var_f2 = fabs_bits(farg0);
        } else {
            var_f2 = fabs_bits(farg1);
        }
        if (fabs_bits(farg2) > fabs_bits(farg3)) {
            var_f30 = fabs_bits(farg2);
        } else {
            var_f30 = fabs_bits(farg3);
        }
        HSD_CObjSetAspect(obj, var_f30 / var_f2);
        atan2(var_f30, var_f31);
        HSD_CObjSetFov(obj);
        return;
    case 3:
        HSD_CObjSetOrtho(obj, farg0, farg1, farg2, farg3);
        return;
    case 2:
        var_f29 = HSD_CObjGetNear(obj) / var_f31;
        if (!(var_f29 > lbl_80200338)) {
            __assert(file + 0xC, 0x16B, file + 0x28);
        }
        HSD_CObjSetFrustum(obj, var_f29 * farg0, var_f29 * farg1, var_f29 * farg2, var_f29 * farg3);
        return;
    default:
        __assert(file + 0xC, 0x173, &lbl_801FD9F8);
        return;
    }
}

void fn_8001B2A8(arg0, arg1, arg2)
F2A8 *arg0;
u32 arg1;
s32 arg2;
{
    extern void HSD_MtxGetTranslate(s32, void *);
    extern void HSD_CObjSetInterest(void *, void *);
    extern void HSD_CObjGetEyePosition(void *, void *);
    extern void fn_80158390(void *, void *, f32);
    extern void HSD_CObjGetUpVector(void *, void *);
    extern void HSD_ViewingRectInit(void *, void *, void *, void *, s32);
    extern void fn_8001B068(void *, f32, f32, f32, f32);
    extern void HSD_StartRender(s32);
    extern void HSD_ShadowInit(void *);
    extern void HSD_ShadowStartRender(void *);
    extern void HSD_ShadowEndRender(void *);
    extern void fn_8014F6A8(void);
    extern void __assert(void *, s32, void *);
    extern char lbl_8017C760[];
    extern char lbl_801FD9F0;
    extern f32 lbl_80200340, lbl_80200344, lbl_80200348, lbl_8020034C, lbl_80200350;
    extern f32 lbl_80200354, lbl_80200358, lbl_8020035C;
    F2V sp8C;
    char sp38[0x54];
    F2V sp2C;
    F2V sp20;
    F2V sp14;
    char *file = lbl_8017C760;
    F2AC *p;
    s32 v;
    f32 t;
    if (arg0 == NULL) {
        __assert(file, 0x7F, &lbl_801FD9F0);
    }
    p = *(F2AC **)((char *)arg0 + 0x24);
    if (!(p->unk8 & 0x20)) {
        if (arg1 == 0) {
            arg1 = arg0->unk0[1];
        }
        HSD_MtxGetTranslate(arg1 + 0x44, &sp8C);
        HSD_CObjSetInterest(arg0->unk4, &sp8C);
        HSD_CObjGetEyePosition(arg0->unk4, &sp2C);
        fn_80158390(arg0, p, lbl_80200340);
        HSD_CObjGetUpVector(arg0->unk4, &sp20);
        HSD_ViewingRectInit(sp38, &sp2C, &sp8C, &sp20, (u32)(p->unk8 & 3) == 1 ? 0 : 1);
        fn_8001B068(arg0, lbl_80200344, lbl_80200348, lbl_8020034C, lbl_80200350);
        if (arg2 < 0) {
            t = lbl_80200354 * (f32)p->unk12 + (lbl_80200358 * (f32)p->unk10 + lbl_8020035C * (f32)p->unk11);
            v = (s32)t;
            if ((s32)t > 0xFF) {
                v = 0xFF;
            }
            if (arg0 == NULL) {
                __assert(file, 0x63, &lbl_801FD9F0);
            }
            arg0->unk20 = 0xFF - v;
        } else {
            if (arg0 == NULL) {
                __assert(file, 0x63, &lbl_801FD9F0);
            }
            arg0->unk20 = arg2;
        }
        HSD_StartRender(3);
        HSD_ShadowInit(arg0);
        HSD_ShadowStartRender(arg0);
        HSD_ShadowEndRender(arg0);
        fn_8014F6A8();
    }
}

void fn_8001B484(LOwner *arg0) {
    LNode *n;
    int ok;
    if (arg0->flags & 0x4020) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (ok) {
        for (n = arg0->list; n != 0; n = n->next) {
            if (n->obj != 0) {
                n->obj->flags |= 0x04000000;
            }
        }
    }
}

void fn_8001B4D4(LOwner *arg0) {
    LNode *n;
    int ok;
    if (arg0->flags & 0x4020) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (ok) {
        for (n = arg0->list; n != 0; n = n->next) {
            if (n->obj != 0) {
                n->obj->flags &= ~0x04000000;
            }
        }
    }
}

void fn_8001B524(char *arg0) {
    if (arg0 != 0) {
        HSD_JObjWalkTree(*(void **)(arg0 + 0x30), fn_8001B484, 0);
    }
}

void fn_8001B55C(char *arg0) {
    if (arg0 != 0) {
        HSD_JObjWalkTree(*(void **)(arg0 + 0x30), fn_8001B4D4, 0);
    }
}

void fn_8001B594(char *arg0, int arg1) {
    if (arg0 != 0) {
        char *p = *(char **)(arg0 + 0x38) + arg1 * 0xB4;
        HSD_JObjWalkTree(*(void **)(p + 0xA8), fn_8001B484, 0);
    }
}

void fn_8001B5D8(char *arg0, int arg1) {
    if (arg0 != 0) {
        char *p = *(char **)(arg0 + 0x38) + arg1 * 0xB4;
        HSD_JObjWalkTree(*(void **)(p + 0xA8), fn_8001B4D4, 0);
    }
}

void fn_8001B61C(void *arg0, s32 arg1) {
    struct E { char pad[0xB0]; char *list; };
    struct E *ents;
    char *n;
    if (arg0 != 0) {
        ents = *(struct E **)((char *)arg0 + 0x38);
        for (n = ents[arg1].list; n != 0; n = *(char **)(n + 4)) {
            char *o = *(char **)(n + 8);
            if (o != 0) {
                *(unsigned *)(o + 4) |= 0x04000000;
            }
        }
    }
}

void fn_8001B660(void *arg0, int arg1) {
    struct E { char pad[0xB0]; char *list; };
    struct E *ents;
    char *n;
    if (arg0 != 0) {
        ents = *(struct E **)((char *)arg0 + 0x38);
        for (n = ents[arg1].list; n != 0; n = *(char **)(n + 4)) {
            char *o = *(char **)(n + 8);
            if (o != 0) {
                *(unsigned *)(o + 4) &= ~0x04000000;
            }
        }
    }
}

void fn_8001B954(void *, s32);
void fn_8001B6A4(int *p) {
    f32 fn_80047458(M2C_UNK);
    p[0x48] = 0;
    p[0x49] = 0;
    p[0x4A] = 0;
    p[0x4B] = 0;
    p[0x4C] = 0;
    p[0x4D] = 0;
    p[0x4E] = 0;
    p[0x86] = 0x100;
    p[0x87] = -1;
    p[0x88] = -1;
    p[0x89] = -1;
    p[0x8B] = -1;
    p[0x8C] = -1;
    p[0x8D] = -1;
    p[0x8D] = -1;
    p[0x8E] = 0;
    p[0x9A] = 0;
    p[0x9B] = 0;
    p[0x9C] = 0;
    p[0x9D] = 0;
    p[0x9E] = 0;
    p[0x9F] = 0;
    p[0xA0] = 0;
    p[0xA1] = 0;
    p[0xA3] = 0;
    p[0xA4] = 0;
    p[0xA5] = 0;
    p[0xA6] = 0;
    p[0xA7] = 0;
    p[0xA8] = 0;
    p[0xA9] = 0x1E00;
    p[0xAA] = 0;
    p[0xAB] = 0;
    p[0xAC] = 0;
    p[0xAD] = 0;
    p[0xAE] = 0;
    *(f32 *)&p[0x55] = fn_80047458(0);
    p[0x207] = 0x208;
    p[0x208] = 0x100;
    p[0x209] = 0x100;
    p[0x20A] = 0x100;
    fn_8001B954(p, 0);
}

void fn_8001B7A0(void *arg0, int arg1, int arg2) {
    void fn_8000A244(s32, s32, s32);
    s32 fn_8003FF88(s32);
    switch (fn_8003FF88(-1)) {
    case 3:
    case 4:
    case 5:
        return;
    case 6:
    default:
        break;
    }
    if (*(int *)((char *)arg0 + 0x10) == 0) {
        fn_8000A244(*(int *)((char *)arg0 + 4), arg1, arg2);
    }
}

void fn_800225B0(s16 *p);
void fn_8001B820(void *arg0, int unused) {
    u8 *a = arg0;
    if (*(s16 *)(a + 0x506) != 0) {
        (*(s16 *)(a + 0x506))--;
        if (*(s16 *)(a + 0x506) == 0) {
            *(s16 *)(a + 0x504) = -1;
        }
    }
    if (*(s16 *)(a + 0x7EE) != 0) {
        (*(s16 *)(a + 0x7EE))--;
        if (*(s16 *)(a + 0x7EE) == 0) {
            *(s16 *)(a + 0x7EC) = -1;
        }
    }
    if (*(s16 *)(a + 0x7DE) != 0 && !(*(u32 *)(a + 0x7D8) & 0x8000)) {
        (*(s16 *)(a + 0x7DE))--;
        if (*(s16 *)(a + 0x7DE) == 0) {
            *(s16 *)(a + 0x7DC) = -1;
            *(s16 *)(a + 0x7E4) = -1;
        }
    }
    if (!(*(u32 *)(a + 0x120) & 0x80000000) && *(s16 *)(a + 0x7D2) != *(s16 *)(a + 0x7D4)) {
        *(s16 *)(a + 0x7D4) = 0;
        *(s16 *)(a + 0x7D2) = 0;
        *(s16 *)(a + 0x7D6) = -1;
    }
    if ((*(u16 *)(a + 0x370) & 0x200) && !(*(u16 *)(a + 0x36E) & 0x7F)) {
        *(u32 *)(a + 0x128) |= 0x40000;
        fn_800225B0((s16 *)(a + 0x508));
        *(u32 *)(a + 0x134) &= 0xFDFFFFFF;
    } else if (!(*(u32 *)(a + 0x120) & 0x80000000)) {
        *(u32 *)(a + 0x128) &= 0xFFFBFFFF;
    }
}

void fn_8001B954(void *arg0, s32 arg1) {
    unsigned *p = arg0;
    p[0] &= 0xFFE07FFF;
    *(unsigned *)((char *)arg0 + 0x124) &= 0x7FF7FFFF;
}

void fn_8001C1B8(void *, s32, s32);

static inline void getTranslate(f32 (*m)[4], F2V *v) {
    v->x = m[0][3];
    v->y = m[1][3];
    v->z = m[2][3];
}

static inline void sendEvent(char *p, s32 arg) {
    *(s32 *)(lbl_801A8D78 + 0x60) = 12;
    *(s32 *)(lbl_801A8D78 + 0x64) = arg;
    *(s32 *)(lbl_801A8D78 + 0x68) = *(s32 *)(p + 4);
    fn_800083E8(0x200);
}

s32 fn_8001B978(void *arg0) {
    s32 fn_800474AC(F2V *, f32 *, s32);
    f32 fn_80047458(M2C_UNK);
    char *p = arg0;
    s32 res;
    s32 ret = 0;
    s32 was;
    s32 ok = 3;
    u32 old0;
    f32 best;
    f32 out;
    F2V v;

    was = *(u32 *)(p + 0x124) & 0x80000;
    *(u32 *)(p + 0x124) &= ~0x80000;
    getTranslate((f32 (*)[4])(*(char **)(*(char **)(*(char **)(p + 0x108) + 0x38) + 0x42C) + 0x44), &v);
    v.y += 10.0;
    if (fn_800474AC(&v, &out, 0) == 0) {
        ok = 0;
        *(f32 *)(p + 0x154) = out;
    } else {
        best = out;
    }
    getTranslate((f32 (*)[4])(*(char **)(*(char **)(*(char **)(p + 0x108) + 0x38) + 0x2C4) + 0x44), &v);
    v.y += 10.0;
    if (fn_800474AC(&v, &out, 0) == 0) {
        ok = 0;
        *(f32 *)(p + 0x154) = out;
    } else {
        best = out;
    }
    v.x = *(f32 *)(p + 0x17C);
    v.y = *(f32 *)(p + 0x180);
    v.z = *(f32 *)(p + 0x184);
    v.y += 10.0;
    res = fn_800474AC(&v, &out, 1);
    if (!(res & 1)) {
        ok = 0;
        *(f32 *)(p + 0x154) = out;
    } else {
        best = out;
    }
    old0 = *(u32 *)p;
    *(u32 *)p &= ~0x1F8000;
    if (res & 0x1000) {
        if (!(old0 & 0x8000)) {
            *(s32 *)(lbl_801A8D78 + 0x60) = 12;
            *(s32 *)(lbl_801A8D78 + 0x64) = 0x8000;
            *(s32 *)(lbl_801A8D78 + 0x68) = *(s32 *)(p + 4);
            fn_800083E8(0x200);
        }
        *(u32 *)p |= 0x8000;
    } else if (res & 0x2000) {
        if (!(old0 & 0x10000)) {
            *(s32 *)(lbl_801A8D78 + 0x60) = 12;
            *(s32 *)(lbl_801A8D78 + 0x64) = 0x10000;
            *(s32 *)(lbl_801A8D78 + 0x68) = *(s32 *)(p + 4);
            fn_800083E8(0x200);
        }
        *(u32 *)p |= 0x10000;
    }
    if (res & 0x4000) {
        if (!(old0 & 0x20000)) {
            *(s32 *)(lbl_801A8D78 + 0x60) = 12;
            *(s32 *)(lbl_801A8D78 + 0x64) = 0x20000;
            *(s32 *)(lbl_801A8D78 + 0x68) = *(s32 *)(p + 4);
            fn_800083E8(0x200);
        }
        *(u32 *)p |= 0x20000;
    }
    if (res & 0x8000) {
        if (!(old0 & 0x40000)) {
            *(s32 *)(lbl_801A8D78 + 0x60) = 12;
            *(s32 *)(lbl_801A8D78 + 0x64) = 0x40000;
            *(s32 *)(lbl_801A8D78 + 0x68) = *(s32 *)(p + 4);
            fn_800083E8(0x200);
        }
        *(u32 *)p |= 0x40000;
    }
    if (res & 0x40000000) {
        *(u32 *)p |= 0x80000;
    }
    if (ok != 0) {
        *(f32 *)(p + 0x154) = best;
        if (was == 0) {
            *(u32 *)(p + 0x124) &= ~0x1000000;
            *(u32 *)(p + 0x134) &= ~7;
            *(s32 *)(lbl_801A8D78 + 0x60) = 12;
            *(s32 *)(lbl_801A8D78 + 0x64) = 0;
            *(s32 *)(lbl_801A8D78 + 0x68) = *(s32 *)(p + 4);
            fn_800083E8(0x200);
            ret = 1;
        }
        *(u32 *)(p + 0x124) |= 0x80000;
        best = fn_80047458(0);
        if ((*(u32 *)(p + 0x134) & 0x80000) && !(old0 & 0x20000) && (old0 & 0x40000)) {
            fn_8001C1B8(p, 0x40, 0);
        }
        if ((!(*(u32 *)(p + 0x124) & 0x80) ||
             *(f32 *)(*(char **)(*(char **)(*(char **)(p + 0x108) + 0x38) + 0x2C4) + 0x60) <= best - 20.0) &&
            !(*(u32 *)(p + 0x11C) & 2)) {
            *(u32 *)p |= 0x10;
            *(s32 *)(p + 0x240) = -1;
            *(s32 *)(p + 0x244) = -1;
            *(s32 *)(p + 0x23C) = -1;
        }
        if (*(u32 *)p & 0x10) {
            *(s32 *)(p + 0x298) = -1;
            *(u32 *)p |= 0x20;
        }
    }
    if (ret != 0) {
        *(s32 *)(p + 0x1D0) = *(s32 *)(p + 0x190) + (*(s32 *)(p + 0x194) + 0x8000);
        *(f32 *)(p + 0x1D4) = 2.0f;
        *(f32 *)(p + 0x1D8) = 0.8f;
    }
    return ret;
}

extern f32 lbl_80200378;
extern f32 lbl_8020037C;
s32 fn_8001BD6C(void *arg0, s32 arg1) {
    extern f32 lbl_80200378;
    extern f32 lbl_8020037C;
    u32 old;
    u32 v;
    s32 ret;
    s32 was;
    u8 *p = arg0;
    old = *(u32 *)(p + 0x124);
    ret = 0;
    *(u32 *)(p + 0x124) = old & 0x7FFFFFFF;
    was = old & 0x80000000;
    v = *(u32 *)(p + 0x124);
    if (v & 0x80000) {
        *(u32 *)(p + 0x124) = v | 0x80000000;
    } else if ((*(u32 *)p & 0x10000) && (**(u32 **)(p + 0x38) & 0x8000)) {
        *(u32 *)(p + 0x124) = v | 0x80000000;
        if (was == 0) {
            ret = 1;
        }
    }
    if (ret != 0) {
        *(s32 *)(p + 0x1D0) = *(s32 *)(p + 0x190) + *(s32 *)(p + 0x194) + 0x8000;
        *(f32 *)(p + 0x1D4) = lbl_80200378;
        *(f32 *)(p + 0x1D8) = lbl_8020037C;
    }
    return ret;
}

void fn_8001BE00(void *arg0, s32 arg1) {
    u8 *p = arg0;
    u8 *q;
    u32 f;
    *(u32 *)(p + 0x134) &= 0xFFFFF7FF;
    *(u32 *)(p + 0x124) &= 0xEFFFA5FC;
    q = *(u8 **)(p + 0x38);
    if (q != 0) {
        if (*(u32 *)(q + 0x120) & 0x80000000) {
            *(u32 *)(p + 0x124) |= 0x1000;
        }
        f = *(u32 *)(*(u8 **)(p + 0x38) + 0x120);
        if ((f & 0x30000) && !(f & 0x40800)) {
            *(u32 *)(p + 0x124) |= 0xA00;
        }
        f = *(u32 *)(*(u8 **)(p + 0x38) + 0x120);
        if ((f & 0x08000000) && !(f & 0x40000)) {
            *(u32 *)(p + 0x124) |= 0x200;
        }
    }
}
