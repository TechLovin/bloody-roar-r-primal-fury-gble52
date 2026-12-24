/* 0x800B3848-0x800BBB4C. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern f32 PSVECMag(void *);
extern u32 HSD_Rand();
typedef struct { u32 flags; s16 a; s16 b; f32 c; f32 d; } SrcEnt;
typedef struct { u32 w0; u32 w4; s32 w8; s32 wC; u8 pad[0x10]; f32 f20, f24, f28, f2C, f30, f34, f38, f3C; } DstEnt;
extern f32 PSVECMag(void *);
extern void PSMTXConcat(void *, void *, void *);
extern f32 PSVECMag(void *);
extern void PSMTXConcat(void *, void *, void *);
typedef struct B8288Ent { u8 pad0[0xA8]; s32 unkA8; u8 padAC[0xB4 - 0xAC]; } B8288Ent;
extern f32 PSVECMag(void *);
typedef struct B6F9C_Obj { u8 pad0[4]; u32 flags; } B6F9C_Obj;
typedef struct B6F9C_Node { u8 pad0[0xC]; struct B6F9C_Node *next; u8 pad10[0x70]; B6F9C_Obj *obj; } B6F9C_Node;
typedef struct B6F9C_Ent { u8 pad0[0xA8]; B6F9C_Node *node; u8 padAC[8]; } B6F9C_Ent;
typedef struct B6F9C_Ctx { u8 pad0[0x34]; s32 count; B6F9C_Ent *ents; } B6F9C_Ctx;
typedef struct G16 {
    struct G16 *self;
    struct G16 *owner;
    struct G16 *next;
    s32 unkC;
    f32 f10, f14, f18, f1C;
    s32 unk20;
    s32 pad24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 count;
    s32 pad38;
    u8 *ents;
} G16;
typedef struct O16 {
    s32 pad[2];
    G16 *head;
    s32 pad2[2];
    s32 cnt;
} O16;
void fn_800B7A10(f32 *out, f32 *in);

static inline f32 fabs_bits(f32 v) {
    *(u32 *)&v &= 0x7FFFFFFF;
    return v;
}

typedef struct LstHead { s32 pad0; s32 pad4; struct LstNode *list; struct LstEnt *res; s32 cnt; } LstHead;
typedef struct LstNode { struct LstEnt *ent; s32 pad4; struct LstNode *next; } LstNode;
typedef struct LstEnt { s32 pad0[3]; struct LstEnt *chain; s32 pad10[8]; s32 flags; } LstEnt;
typedef struct BoneSlot {
    u8 pad0[8];
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x3C];
    s32 f50;
    f32 f54;
    s16 f58;
    s16 f5A;
    s16 h5C[8];
    f32 f6C[4];
    s32 w7C[1];
    u8 pad80[0x80 - 0x80];
} BoneSlot;
typedef struct Unk911F8 { struct Unk911F8 *prev; struct Unk911F8 *next; s32 a; u32 flags; s32 (*cb)(void); } Unk911F8;
extern char lbl_801AA480[];
void fn_800B7170(s32 *arg0);
typedef struct Chan80 { s32 a; s32 b; char pad[0x78]; } Chan80;
extern f32 *lbl_801FF46C;
extern char lbl_801A8760[];
extern int fn_80007870();
extern u8 lbl_801A8D78[];
extern void PSMTXIdentity(void *);
extern void __assert(void *, int, void *);
extern void PSMTXCopy(void *, void *);
typedef struct EVt { u8 pad[0x40]; void *f40; } EVt;
typedef struct EObj { EVt *vt; u8 pad4[0x10]; u32 f14; void *f18; u8 pad1C[0x68]; void *f84; } EObj;
s32 fn_80006854(f32 x, f32 y);
extern f32 *lbl_801FF46C;
extern f32 *lbl_801FF46C;
void fn_800077F8();
int fn_80007870();
extern void fn_800077F8(void *, s32);
extern void PSMTXCopy(void *dst, void *src);
void PSMTXIdentity(void *);

G16 *fn_80016DE4(s32 arg0, O16 *arg1);
void fn_80017030(u8 *arg0, u8 *arg1);
f32 fn_80017730(LstHead *arg0);
void *fn_80017C74(char *arg0, s32 arg1, s32 arg2, s32 arg3, LstHead *arg4);
extern f32 PSVECMag(void *);
extern u32 HSD_Rand();
extern u32 HSD_Rand();
f32 PSVECMag(void *);
extern s32 fn_800911F8(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
void fn_80094694(EObj *o);
extern void fn_800B0A8C(void *, void *);
extern s32 fn_800B10FC(s32);
extern void fn_800B7188(s32);
extern void fn_800B71A8(void *, s32, s32);
extern void fn_800B71C4(void *, s32, s32);
extern void fn_800B7DA8(void *, void *);
void fn_800B08DC(void *, u8, void *);
extern void fn_800B083C(f32 *);
void fn_800B083C(f32 *v);
void fn_800B0850(f32 *v);
void fn_800B0868(f32 *v);
void fn_800B08DC(void *arg0, u8 arg1, void *arg2);
void fn_800B0974(f32 *arg0, f32 *arg1, f32 lo, f32 hi);
void fn_800B0A8C(void *arg0, void *arg1);
void fn_800B0AA8(f32 *arg0);
void fn_800B0AD8(void *arg0, f32 farg0, f32 farg1, f32 farg2);
void fn_800B0BC8(f32 *out, void *a, f32 *v);
s32 fn_800B0D54(f32 *arg0, f32 *arg1, u8 arg2);
s32 fn_800B10FC(s32 arg0);
s32 fn_800B3848(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    return 0;
}

void fn_800B6CD4(char *arg0, s32 arg1, u32 arg2, f32 *arg3) {
    char *a = *(char **)(arg0 + 0x100);
    char *b = *(char **)(arg0 + 0x38);
    char *p, *q;
    if (a == NULL) return;
    p = a + (arg1 << 7);
    q = b + arg1 * 0xB4;
    switch (arg2) {
    case 0:
        *(f32 *)(p + 0x34) = arg3[0];
        *(f32 *)(p + 0x38) = arg3[1];
        *(f32 *)(p + 0x3C) = arg3[2];
        *(f32 *)(p + 0x40) = arg3[3];
        break;
    case 1:
        *(f32 *)(p + 0x24) = arg3[0];
        *(f32 *)(p + 0x28) = arg3[1];
        *(f32 *)(p + 0x2C) = arg3[2];
        *(f32 *)(p + 0x30) = arg3[3];
        break;
    case 2:
        fn_800B7A10((f32 *)(p + 0x34), arg3);
        *(f32 *)(p + 0x40) = arg3[3];
        break;
    case 3:
        fn_800B7A10((f32 *)(p + 0x24), arg3);
        *(f32 *)(p + 0x30) = arg3[3];
        break;
    case 8:
        *(f32 *)(q + 0x24) = arg3[0];
        *(f32 *)(q + 0x28) = arg3[1];
        *(f32 *)(q + 0x2C) = arg3[2];
        *(f32 *)(q + 0x30) = arg3[3];
        break;
    case 9:
        fn_800B7A10((f32 *)(q + 0x24), arg3);
        *(f32 *)(q + 0x30) = arg3[3];
        break;
    }
}

void fn_800B6DFC(u8 *obj, s32 i, s32 k, s32 v) {
    BoneSlot *p = *(BoneSlot **)(obj + 0x100);
    if (p != NULL) {
        p += i;
        switch (k) {
        default:
            if (k < 1) p->w7C[k] = v;
            break;
        case 1: p->f10 = v; break;
        case 2: p->f50 = v; break;
        case 3: p->f8 = v; break;
        case 4: p->fC = v; break;
        }
    }
}

u32 fn_800B76E4(s32, u8 *);
void fn_800B6E70(u8 *obj, s32 i, s32 k, f32 v) {
    BoneSlot *p = *(BoneSlot **)(obj + 0x100);
    if (p != NULL) {
        p += i;
        if (k != 4) {
            if (k < 4) {
                p->f6C[k] = v;
            }
        } else {
            p->f54 = v;
        }
    }
}

void fn_800B6EA8(u8 *obj, s32 i, s32 k, s16 v) {
    BoneSlot *p = *(BoneSlot **)(obj + 0x100);
    if (p != NULL) {
        p += i;
        switch (k) {
        default:
            if (k < 8) p->h5C[k] = v;
            break;
        case 8: p->f58 = v; break;
        case 9: p->f5A = v; break;
        }
    }
}

f32 fn_800B6EF8(void *arg0) {
    extern f32 lbl_80201288;
    return lbl_80201288 * (f32) fn_80006854(M2C_FIELD(arg0, f32 *, 4), M2C_FIELD(arg0, f32 *, 0));
}

void fn_800B6F44(f32 *out, f32 x) {
    extern f32 lbl_8020128C;
    extern f32 lbl_802011F8;
    s32 a = ((s32)(lbl_8020128C * x) + 2) >> 2;
    out[0] = lbl_801FF46C[(a + 0x1000) & 0x3FFF];
    out[1] = lbl_801FF46C[a & 0x3FFF];
    out[2] = out[3] = lbl_802011F8;
}

s32 fn_800B6F9C(B6F9C_Ctx *arg0, s32 arg1, s32 arg2) {
    extern void fn_801544DC(void *);
    extern void HSD_RObjSetFlags(void *, u32);
    extern void fn_8015450C(void *, u32);
    extern void HSD_RObjRemoveAll(void *);
    extern void __assert(void *, int, void *);
    extern char lbl_801FED58;
    extern char lbl_801FED60;
    B6F9C_Obj *q;
    B6F9C_Node *p;
    s32 ok;
    s32 pad[2];

    if (arg1 >= arg0->count) {
        return 0;
    }
    p = arg0->ents[arg1].node;
    if (!(arg2 & 0x100)) {
        p = (p == NULL) ? NULL : p->next;
    }
    if (p != NULL) {
        if (p == NULL) {
            __assert(&lbl_801FED58, 0x193, &lbl_801FED60);
        }
        if ((q = p->obj) != NULL) {
            fn_801544DC(q);
            if (!(q->flags & 0x70000000)) {
                ok = 1;
            } else {
                ok = 0;
            }
            if (ok != 0) {
                if (arg2 & 0x10) {
                    if (arg2 & 1) {
                        HSD_RObjSetFlags(q, 0x80000000);
                    } else {
                        fn_8015450C(q, 0x80000000);
                    }
                } else {
                    HSD_RObjRemoveAll(q);
                    p->obj = NULL;
                }
                return 1;
            }
        }
    }
    return 0;
}

void fn_800B70B4(char *arg0, s32 arg1, s32 arg2, s32 arg3) {
    char *base = *(char **)(arg0 + 0x100);
    if (base != 0) {
        u32 *p = (u32 *)(base + (arg1 << 7));
        p[1] |= 9;
        p[2] = arg2;
        if (arg3 & 1) {
            fn_800B7170((s32 *)(*(char **)(arg0 + 0x38) + arg1 * 0xB4));
        }
        if (arg3 & 2) {
            p[1] |= 0x02000000;
        }
        if (arg3 & 4) {
            p[1] |= 0x4000;
        }
        if (arg3 & 8) {
            p[1] |= 0x8000;
        }
        if (arg3 & 0x10) {
            p[1] |= 0x20;
        }
    }
}

void fn_800B7170(s32 *arg0) {
    *arg0 |= 1;
}

void fn_800B7180(s32 arg0) {
    extern s32 lbl_801FF780;
    lbl_801FF780 = arg0;
}

void fn_800B7188(s32 arg0) {
    extern s32 lbl_801FF780;
    lbl_801FF780 |= arg0;
}

void fn_800B7198(s32 arg0) {
    extern s32 lbl_801FF780;
    lbl_801FF780 &= ~arg0;
}

void fn_800B71A8(void *arg0, s32 arg1, s32 arg2) {
    Chan80 *c = *(Chan80 **)((char *)arg0 + 0x100);
    c[arg1].b |= arg2;
}

void fn_800B71C4(void *arg0, s32 arg1, s32 arg2) {
    Chan80 *c = *(Chan80 **)((char *)arg0 + 0x100);
    Chan80 *e = &c[arg1];
    u32 v = e->b;
    e->b = v & ~arg2;
}

void fn_800B71E0(void *arg0, s32 arg1, s32 arg2) {
    s32 *p = (s32 *)(*(char **)((char *)arg0 + 0x100) + (arg1 << 7));
    p[0] |= arg2;
}

void fn_800B71F8(void *arg0, s32 arg1, s32 arg2) {
    u8 *base = *(u8 **)((u8 *)arg0 + 0x100);
    *(u32 *)(base + (arg1 << 7)) &= ~arg2;
}

extern f32 lbl_80197548[4];
extern f32 lbl_801B1D60[32];
void fn_800B7210(f32 x, f32 y, f32 z) {
    f32 *s = lbl_80197548;
    f32 *d = lbl_801B1D60;
    int i;
    s[0] = x;
    s[1] = y;
    s[2] = z;
    for (i = 0; i < 8; i++) {
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        d[3] = s[3];
        d += 4;
    }
}

#pragma push
#pragma inline_depth(0)
void fn_800B7340(char *p, s32 n, s32 unused) {
    extern f32 lbl_802011F8;
    f32 tmp[6];
    char *q = p;
    s32 i = 0;
    f32 z = lbl_802011F8;
    tmp[0] = z;
    for (; i < n; i++, q += 0x80) {
        *(s32 *)(q + 0x0) = 0;
        *(s32 *)(q + 0x4) = 0;
        *(s32 *)(q + 0x8) = 0;
        *(s32 *)(q + 0xC) = 0;
        *(s32 *)(q + 0x10) = 0;
        fn_800B0868((f32 *)(q + 0x14));
        fn_800B0850((f32 *)(q + 0x24));
        fn_800B0850((f32 *)(q + 0x34));
        fn_800B083C((f32 *)(q + 0x44));
        *(s32 *)(q + 0x50) = 0;
        *(f32 *)(q + 0x54) = z;
        *(s16 *)(q + 0x5A) = 0;
        *(s16 *)(q + 0x58) = 0;
        *(s16 *)(q + 0x5C) = 0;
        *(s16 *)(q + 0x5E) = 0;
        *(s16 *)(q + 0x60) = 0;
        *(s16 *)(q + 0x62) = -1;
        *(s16 *)(q + 0x64) = -1;
        *(s16 *)(q + 0x66) = -1;
        *(s16 *)(q + 0x68) = -1;
        *(s16 *)(q + 0x6A) = -1;
        *(f32 *)(q + 0x6C) = z;
        *(f32 *)(q + 0x70) = z;
        *(f32 *)(q + 0x74) = z;
        *(f32 *)(q + 0x78) = z;
        *(s32 *)(q + 0x7C) = 0;
    }
}
#pragma pop

extern f32 lbl_802011F8, lbl_80201218, lbl_80201248;
void fn_800B0868(f32 *);
void fn_800B083C(f32 *);
void fn_800B7AA0(f32 *, f32 *);
void fn_800B7428(char *arg0, char *arg1, s32 arg2, s32 arg3) {
    char *a = *(char **)(arg0 + 0x100);
    char *p;
    f32 sp44[12];
    f32 sp34[4];
    union { f32 f; u32 u; } b;
    f32 pad[8];
    if (a == NULL) return;
    p = a + (arg2 << 7);
    *(u32 *)(p + 4) |= 0x17;
    fn_800B0868((f32 *)(p + 0x14));
    fn_800B0850((f32 *)(p + 0x24));
    fn_800B083C((f32 *)(p + 0x44));
    *(s16 *)(p + 0x5A) = 0;
    *(f32 *)(p + 0x54) = lbl_802011F8;
    if (arg3 != 0) {
        *(u32 *)(*(char **)(arg0 + 0x38) + arg2 * 0xB4) |= 1;
    }
    *(char **)(p + 0xC) = arg1;
    if (*(f32 *)(arg1 + 0x10) != lbl_802011F8) {
        *(u32 *)p |= 1;
    }
    switch (*(u32 *)arg1 & 0xF) {
    case 0:
        fn_800B0850((f32 *)(p + 0x34));
        break;
    case 1: {
        f32 y = *(f32 *)(arg1 + 0x28);
        f32 x = *(f32 *)(arg1 + 0x24);
        f32 z = lbl_802011F8;
        *(f32 *)(p + 0x34) = z;
        *(f32 *)(p + 0x38) = z;
        *(f32 *)(p + 0x3C) = x;
        *(f32 *)(p + 0x40) = y;
        break;
    }
    case 2: {
        f32 y = *(f32 *)(arg1 + 0x28);
        if (y != lbl_802011F8) {
            if (y < lbl_802011F8) {
                f32 v;
                b.f = y;
                b.u &= 0x7FFFFFFF;
                v = b.f;
                if (v > lbl_80201218) v -= lbl_80201248;
                sp34[0] = *(f32 *)(arg1 + 0x24);
                sp34[1] = v;
                sp34[2] = lbl_802011F8;
                sp34[3] = lbl_802011F8;
            } else {
                sp34[0] = *(f32 *)(arg1 + 0x24);
                sp34[1] = *(f32 *)(p + 0x54);
                sp34[2] = lbl_802011F8;
                sp34[3] = lbl_802011F8;
            }
        } else {
            sp34[0] = *(f32 *)(arg1 + 0x24);
            sp34[1] = lbl_802011F8;
            sp34[2] = lbl_802011F8;
            sp34[3] = lbl_802011F8;
            if (sp34[0] > lbl_80201218) {
                sp34[0] = lbl_80201218 - (sp34[0] - lbl_80201218);
                sp34[1] += lbl_80201218;
            } else if (sp34[0] < lbl_802011F8) {
                sp34[0] = -sp34[0];
                sp34[1] += lbl_80201218;
            }
        }
        fn_800B7A10(sp34, sp34);
        fn_800B7AA0(sp34, sp44);
        {
            char *m = *(char **)(arg0 + 0x38) + arg2 * 0xB4 + 0x74;
            PSMTXConcat(m, sp44, m);
        }
        fn_800B0850((f32 *)(p + 0x34));
        break;
    }
    }
}

void fn_800B764C(u8 *obj) {
    u8 *p = *(u8 **)(obj + 0x100);
    u8 *q = *(u8 **)(obj + 0x38);
    s32 i;
    if (p != NULL) {
        for (i = 0; i < *(s32 *)(obj + 0x34); i++) {
            fn_800B76E4(*(s32 *)(q + i * 0xB4 + 0xA8), p + i * 0x80);
        }
        *(s32 *)(obj + 0x108) = 0;
        *(s32 *)(obj + 0x104) = 0;
    }
}

u32 fn_800B76E4(s32 a0, u8 *a1) {
    extern char lbl_801FED58, lbl_801FED60;
    s32 pad[4];
    u32 v;
    if (a0 != 0) {
        if (a0 == 0) {
            __assert(&lbl_801FED58, 0x476, &lbl_801FED60);
        }
        fn_80094694((struct EObj *)a0);
        if ((u32)a0 == 0) {
            v = 0;
        } else {
            v = *(u32 *)(a0 + 0xC);
        }
        if (v != 0) {
            *(u32 *)(a1 + 0x50) = v;
            return v;
        }
    }
    *(u32 *)(a1 + 0x50) = 0;
    return 0;
}

s32 fn_800B7768(f32 *a, f32 *b, f32 f) {
    extern f32 lbl_802011F8;
    extern f32 lbl_80201200;
    *a -= f;
    if (*a <= lbl_802011F8) {
        *a = *b = lbl_802011F8;
        return 1;
    }
    *b = lbl_80201200 / *a;
    return 0;
}

void fn_800B77AC(f32 *a, f32 *b, f32 *c, f32 t) {
    f32 d[3];
    f32 *p;
    int i;
    p = d;
    for (i = 0; i < 3; i++) p[i] = b[i] - a[i];
    for (i = 0; i < 3; i++) p[i] *= t;
    for (i = 0; i < 3; i++) c[i] = a[i] + p[i];
}

extern f32 lbl_80201200;
void fn_800B783C(f32 *a, f32 *b, f32 *c, f32 t) {
    f32 d[4];
    f32 *p;
    int i;
    p = d;
    for (i = 0; i < 4; i++) p[i] = b[i] - a[i];
    for (i = 0; i < 4; i++) p[i] *= t;
    for (i = 0; i < 4; i++) c[i] = a[i] + p[i];
}

void fn_800B78F8(f32 *arg0, f32 *arg1) {
    extern s32 fn_80006854(f32, f32);
    extern f32 lbl_802011F8;
    extern f64 lbl_80201290;
    extern f64 lbl_80201298;
    extern f32 lbl_80201288;
    f32 y = arg1[1];
    f32 d;
    arg0[1] = lbl_80201288 * (f32) fn_80006854(arg1[2], y);
    d = y * y + arg1[2] * arg1[2];
    if (d > lbl_802011F8) {
        volatile f32 s;
        f64 r = __frsqrte(d);
        r = lbl_80201290 * r * -(((f64) d * (r * r)) - lbl_80201298);
        r = lbl_80201290 * r * -(((f64) d * (r * r)) - lbl_80201298);
        r = lbl_80201290 * r * -(((f64) d * (r * r)) - lbl_80201298);
        s = (f32) ((f64) d * r);
        d = s;
    }
    arg0[0] = lbl_80201288 * (f32) fn_80006854(d, arg1[0]);
    arg0[2] = lbl_802011F8;
    arg0[3] = arg1[3];
}

extern f32 lbl_8020128C;
void fn_800B7A10(f32 *out, f32 *in) {
    f32 *tbl = lbl_801FF46C;
    s32 a = ((s32)(lbl_8020128C * in[0]) + 2) >> 2;
    s32 b = ((s32)(lbl_8020128C * in[1]) + 2) >> 2;
    f32 c = tbl[a & 0x3FFF];
    f32 d = tbl[(a + 0x1000) & 0x3FFF];
    f32 e = tbl[(b + 0x1000) & 0x3FFF];
    f32 f = tbl[b & 0x3FFF];
    out[0] = d;
    out[1] = c * e;
    out[2] = c * f;
    out[3] = in[3];
}

extern f32 lbl_802011F8, lbl_80201200, lbl_8020128C;
extern f64 lbl_80201290, lbl_80201298;
void fn_800B7AA0(f32 *in, f32 *out) {
    f32 m[11];
    f32 d = in[0] * in[0] + in[1] * in[1] + in[2] * in[2];
    f32 inv, one;
    if (d > lbl_802011F8) {
        volatile f32 t;
        f64 r = __frsqrte(d);
        r = lbl_80201290 * r * -(((f64) d * (r * r)) - lbl_80201298);
        r = lbl_80201290 * r * -(((f64) d * (r * r)) - lbl_80201298);
        r = lbl_80201290 * r * -(((f64) d * (r * r)) - lbl_80201298);
        t = (f32) ((f64) d * r);
        d = t;
    }
    one = lbl_80201200;
    inv = one / d;
    out[0] = in[0] * inv;
    out[4] = in[1] * inv;
    out[8] = in[2] * inv;
    {
        f32 bb = out[4] * out[4];
        f32 cc = out[8] * out[8];
        f32 s = bb + cc;
        if (lbl_802011F8 != s) {
            f32 k;
            out[1] = -out[4];
            k = (one - out[0]) / s;
            out[5] = cc * k + out[0];
            out[9] = k * (-out[8] * out[4]);
            out[2] = -out[8];
            out[6] = k * (-out[8] * out[4]);
            out[10] = bb * k + out[0];
            if (lbl_802011F8 != in[3]) {
                s32 a = ((s32)(lbl_8020128C * in[3]) + 2) >> 2;
                f32 sn = *(f32 *)((char *)lbl_801FF46C + ((a * 4) & 0xFFFC));
                f32 cs = *(f32 *)((char *)lbl_801FF46C + (((a + 0x1000) * 4) & 0xFFFC));
                m[0] = one;
                m[1] = lbl_802011F8;
                m[2] = lbl_802011F8;
                m[4] = lbl_802011F8;
                m[5] = cs;
                m[6] = -sn;
                m[8] = lbl_802011F8;
                m[9] = sn;
                m[10] = cs;
                PSMTXConcat(out, m, out);
            }
        } else {
            s32 a = ((s32)(lbl_8020128C * in[3]) + 2) >> 2;
            f32 sn = *(f32 *)((char *)lbl_801FF46C + ((a * 4) & 0xFFFC));
            f32 cs = *(f32 *)((char *)lbl_801FF46C + (((a + 0x1000) * 4) & 0xFFFC));
            out[1] = lbl_802011F8;
            out[2] = lbl_802011F8;
            out[5] = cs;
            out[6] = -sn;
            out[9] = sn;
            out[10] = cs;
        }
    }
    out[3] = lbl_802011F8;
    out[7] = lbl_802011F8;
    out[11] = lbl_802011F8;
}

void fn_800B7CD4(void *arg0, void *arg1) {
    M2C_FIELD(arg0, f32 *, 0) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) M2C_FIELD(arg1, f32 *, 0xC);
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) M2C_FIELD(arg1, f32 *, 0x1C);
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) M2C_FIELD(arg1, f32 *, 0x20);
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) M2C_FIELD(arg1, f32 *, 0x24);
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) M2C_FIELD(arg1, f32 *, 0x28);
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) M2C_FIELD(arg1, f32 *, 0x2C);
}

void fn_800B7D38(void *arg0, void *arg1) {
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x30) = (f32) M2C_FIELD(arg1, f32 *, 0xC);
    M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) M2C_FIELD(arg1, f32 *, 0x1C);
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) M2C_FIELD(arg1, f32 *, 0x20);
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) M2C_FIELD(arg1, f32 *, 0x24);
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) M2C_FIELD(arg1, f32 *, 0x28);
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) M2C_FIELD(arg1, f32 *, 0x2C);
    M2C_FIELD(arg0, s32 *, 0) = (s32) (M2C_FIELD(arg0, s32 *, 0) | 0x1C0);
}

void fn_800B7DA8(void *arg0, void *arg1) {
    M2C_FIELD(arg0, f32 *, 0) = (f32) M2C_FIELD(arg1, f32 *, 0x24);
    M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(arg1, f32 *, 0x28);
    M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(arg1, f32 *, 0x2C);
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) M2C_FIELD(arg1, f32 *, 0x30);
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) M2C_FIELD(arg1, f32 *, 0xC);
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) M2C_FIELD(arg1, f32 *, 0x1C);
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) M2C_FIELD(arg1, f32 *, 0x20);
}

s32 fn_800B7E0C(f32 *a, f32 f1, f32 f2) {
    extern f32 lbl_802011F8;
    *a += f2;
    if (*a >= f1 || f2 == lbl_802011F8) {
        return 1;
    }
    return 0;
}

void fn_800B7E44(f32 *o, f32 *s, f32 t) {
    extern f32 lbl_80201200;
    f32 c[4], b[4], a[4];
    f32 inv = lbl_80201200 / t;
    f32 *pa = &o[9];
    f32 *pb = &o[1];
    f32 *pc = &o[5];
    int i;
    for (i = 0; i < 4; i++) {
        a[i] = s[i] - pa[i];
    }
    for (i = 0; i < 4; i++) {
        b[i] = s[4 + i] - pb[i];
    }
    for (i = 0; i < 4; i++) {
        c[i] = s[8 + i] - pc[i];
    }
    a[0] *= inv; a[1] *= inv; a[2] *= inv; a[3] *= inv;
    b[0] *= inv; b[1] *= inv; b[2] *= inv; b[3] *= inv;
    c[0] *= inv; c[1] *= inv; c[2] *= inv; c[3] *= inv;
    pa[0] += a[0]; pa[1] += a[1]; pa[2] += a[2]; pa[3] += a[3];
    pb[0] += b[0]; pb[1] += b[1]; pb[2] += b[2]; pb[3] += b[3];
    pc[0] += c[0]; pc[1] += c[1]; pc[2] += c[2]; pc[3] += c[3];
    *(u32 *)o |= 0x1C0;
}

extern void PSMTXInverse(void *, void *);
extern f32 lbl_802012A0;
extern f64 lbl_802012A8;
void fn_800B80A0(u8 *arg0, u8 *arg1) {
    u8 *g;
    u8 *m1;
    u8 *m2;
    f32 *b;
    f32 *ax;
    f32 *ay;
    f32 *az;
    f32 f;
    f32 s;
    u8 *r31;
    s32 t;

    r31 = *(u8 **)(arg0 + 0xC);
    if (*(u32 *)(arg0 + 0x50) != 0) {
        PSMTXConcat((void *)fn_800B10FC(*(s32 *)(arg0 + 0x50)), arg1 + 0x74, lbl_801A8D78 + 0xC60);
    } else {
        PSMTXCopy(arg1 + 0x74, lbl_801A8D78 + 0xC60);
    }
    g = lbl_801A8D78;
    m1 = g + 0xC60;
    m2 = g + 0xC90;
    PSMTXInverse(m1, m2);
    PSMTXCopy(m1, g + 0xCC0);
    fn_800B0AA8((f32 *)m1);
    fn_800B0AA8((f32 *)m2);
    t = fn_800B10FC(*(s32 *)(arg1 + 0xA8));
    b = (f32 *)(g + 0x1060);
    fn_800B0A8C((void *)t, b);
    ax = (f32 *)(g + 0x1070);
    ay = ax + 1;
    az = ax + 2;
    *(f32 *)(g + 0x1070) = *(f32 *)(arg0 + 0x44) - b[0];
    *(f32 *)(g + 0x1074) = *(f32 *)(arg0 + 0x48) - b[1];
    *(f32 *)(g + 0x1078) = *(f32 *)(arg0 + 0x4C) - b[2];
    if (*(u32 *)r31 & 0x10) {
        *(f32 *)(g + 0xFE0) = *ax + *(f32 *)(arg0 + 0x24);
        *(f32 *)(g + 0xFE4) = *ay + *(f32 *)(arg0 + 0x28);
        *(f32 *)(g + 0xFE8) = *az + *(f32 *)(arg0 + 0x2C);
        *(f32 *)(g + 0xFF0) = *(f32 *)(arg0 + 0x24) + *(f32 *)(g + 0xFE0);
        *(f32 *)(g + 0xFF4) = *(f32 *)(arg0 + 0x28) + *(f32 *)(g + 0xFE4);
        *(f32 *)(g + 0xFF8) = *(f32 *)(arg0 + 0x2C) + *(f32 *)(g + 0xFE8);
        *(f32 *)(arg0 + 0x24) = *(f32 *)(g + 0xFF0) * (s = lbl_802012A0);
        *(f32 *)(arg0 + 0x28) = *(f32 *)(g + 0xFF4) * s;
        *(f32 *)(arg0 + 0x2C) = *(f32 *)(g + 0xFF8) * s;
    } else {
        *(f32 *)(g + 0xFE0) = *ax;
        *(f32 *)(g + 0xFE4) = *ay;
        *(f32 *)(g + 0xFE8) = *az;
        *(f32 *)(g + 0xFEC) = ax[3];
    }
    f = lbl_802012A8 * *(f32 *)(r31 + 8);
    {
        f32 *c = (f32 *)(lbl_801A8D78 + 0xFE0);
        c[0] = c[0] * f;
        c[1] = c[1] * f;
        c[2] = c[2] * f;
    }
}

extern f32 lbl_80201204;
extern f32 lbl_80201208;
void fn_800B8288(u8 *arg0, B8288Ent *arg1, s32 arg2, f32 *arg3) {
    f32 a[3];
    f32 b[3];
    u8 *p = *(u8 **)(arg0 + 0xC);

    if (*(u32 *)p & 0x200) {
        fn_800B0A8C((void *)fn_800B10FC(arg1[(u8)*(s16 *)(p + 0x22)].unkA8), a);
        fn_800B0A8C((void *)fn_800B10FC(arg1[(*(s16 *)(p + 0x22) >> 8) & 0xFF].unkA8), b);
        a[0] = a[0] + b[0];
        a[1] = a[1] + b[1];
        a[2] = a[2] + b[2];
        a[0] = a[0] * lbl_80201204;
        a[1] = a[1] * lbl_80201204;
        a[2] = a[2] * lbl_80201204;
        fn_800B0A8C((void *)fn_800B10FC(arg1[arg2].unkA8), b);
        a[0] = b[0] - a[0];
        a[1] = b[1] - a[1];
        a[2] = b[2] - a[2];
        a[0] = a[0] * lbl_80201208;
        a[1] = a[1] * lbl_80201208;
        a[2] = a[2] * lbl_80201208;
        arg3[0] = arg3[0] + a[0];
        arg3[1] = arg3[1] + a[1];
        arg3[2] = arg3[2] + a[2];
    }
    if (*(u32 *)p & 0x2000) {
        f32 s;
        switch (*(s16 *)(p + 0x22)) {
        case 0:
            fn_800B08DC((void *)fn_800B10FC(arg1->unkA8), 0x79, a);
            s = *(f32 *)(arg0 + 0x6C);
            a[0] = a[0] * s;
            a[1] = a[1] * s;
            a[2] = a[2] * s;
            arg3[0] = arg3[0] + a[0];
            arg3[1] = arg3[1] + a[1];
            arg3[2] = arg3[2] + a[2];
            break;
        }
    }
}

void fn_800B848C(u8 *arg0, B8288Ent *arg1, s32 arg2) {
    extern s32 fn_80006854(f32, f32);
    extern f32 lbl_802011F8;
    extern f32 lbl_80201218;
    extern f32 lbl_80201248;
    extern f64 lbl_80201290;
    extern f64 lbl_80201298;
    extern f32 lbl_80201288;
    f32 v[4];
    f32 w[4];
    f32 t;
    volatile f32 s;
    f32 pad[2];
    u8 *p = *(u8 **)(arg0 + 0xC);
    s16 i;
    if (*(u32 *)(arg0 + 4) & 0x10) {
        i = *(s16 *)(p + 0x20);
        if (i >= 0) {
            f32 d, y;
            fn_800B0A8C((void *)fn_800B10FC(arg1[i].unkA8), v);
            fn_800B0A8C((void *)fn_800B10FC(arg1[arg2].unkA8), w);
            v[0] -= w[0];
            v[1] -= w[1];
            v[2] -= w[2];
            fn_800B0D54(v, v, 0x78);
            fn_800B0BC8(v, lbl_801A8D78 + 0xC90, v);
            y = v[1];
            v[1] = lbl_80201288 * (f32) fn_80006854(v[2], y);
            d = y * y + v[2] * v[2];
            if (d > lbl_802011F8) {
                f64 r = __frsqrte(d);
                r = lbl_80201290 * r * -(((f64) d * (r * r)) - lbl_80201298);
                r = lbl_80201290 * r * -(((f64) d * (r * r)) - lbl_80201298);
                r = lbl_80201290 * r * -(((f64) d * (r * r)) - lbl_80201298);
                s = (f32) ((f64) d * r);
                d = s;
            }
            v[0] = lbl_80201288 * (f32) fn_80006854(d, v[0]);
            v[2] = lbl_802011F8;
            *(f32 *)(arg0 + 0x54) = v[1];
        } else {
            f32 a;
            t = (f32) i;
            *(u32 *)&t &= 0x7FFFFFFF;
            a = t;
            if (a > lbl_80201218) {
                a -= lbl_80201248;
            }
            *(f32 *)(arg0 + 0x54) = a;
        }
        *(u32 *)(arg0 + 4) &= ~0x10;
    }
}

static inline f32 sqrtf_800B86AC(f32 x) {
    extern f32 lbl_802011F8;
    extern f64 lbl_80201290;
    extern f64 lbl_80201298;
    if (x > lbl_802011F8) {
        f64 r = __frsqrte(x);
        volatile f32 y;
        r = lbl_80201290 * r * -(((f64)x * (r * r)) - lbl_80201298);
        r = lbl_80201290 * r * -(((f64)x * (r * r)) - lbl_80201298);
        r = lbl_80201290 * r * -(((f64)x * (r * r)) - lbl_80201298);
        y = (f32)((f64)x * r);
        return y;
    }
    return x;
}

/* Unit direction from the pitch and yaw in ang; w is passed through. */
static inline void angleToDir(f32 *out, f32 *ang) {
    extern f32 lbl_8020128C;
    s32 a = ((s32)(lbl_8020128C * ang[0]) + 2) >> 2;
    s32 b = ((s32)(lbl_8020128C * ang[1]) + 2) >> 2;
    f32 s = lbl_801FF46C[a & 0x3FFF];
    out[0] = lbl_801FF46C[(a + 0x1000) & 0x3FFF];
    out[1] = s * lbl_801FF46C[(b + 0x1000) & 0x3FFF];
    out[2] = s * lbl_801FF46C[b & 0x3FFF];
    out[3] = ang[3];
}

void fn_800B86AC(char *arg0, char *arg1, s32 arg2, f32 *arg3) {
    extern void *fn_80017C74(char *, s32, s32, s32, LstHead *);
    extern f32 fn_80017730(LstHead *);
    extern void fn_800B0BC8(f32 *, void *, f32 *);
    extern f32 PSVECMag(void *);
    extern s32 fn_80006854(f32, f32);
    extern char lbl_801AA480[];
    extern u8 lbl_801A8D78[];
    extern f32 *lbl_801FF46C;
    extern char *lbl_801FF778;
    extern f32 lbl_802011F8;
    extern f32 lbl_80201200;
    extern f32 lbl_80201288;
    extern f32 lbl_8020128C;
    extern f32 lbl_802012B4;
    s16 *p;
    char *q;
    char *m;
    s32 i;
    s32 found;
    f32 v[4];
    f32 w[4];
    f32 k;
    f32 y;
    f32 len;
    s32 a;
    s32 b;
    u32 flags;

    if (*(u32 *)(arg0 + 0x104) != 0 && (*(u32 *)(arg1 + 4) & 0x40000000)) {
        flags = *(u32 *)(lbl_801FF778 + 0x120);
        if ((flags & 0x30000) == 0 || (flags & 0x08000000)) {
            q = lbl_801AA480 + 0xA8;
            p = (s16 *)(arg1 + 6);
            found = 0;
            for (i = 3; i < 8; i++, p++) {
                if (p[0x2E] >= 0) {
                    if (fn_80017C74(*(char **)(arg0 + 0x104), p[0x2E], 0x4000, 0, (LstHead *)q) != 0) {
                        f32 *g;
                        fn_80017730((LstHead *)q);
                        g = (f32 *)(lbl_801A8D78 + 0xF60);
                        m = (char *)lbl_801A8D78 + 0xC60;
                        w[0] = g[0] * lbl_80201200;
                        w[1] = g[1] * lbl_80201200;
                        w[2] = g[2] * lbl_80201200;
                        fn_800B0BC8(v, m, w);
                        len = PSVECMag(v);
                        if (lbl_802011F8 != len) {
                            len = lbl_80201200 / len;
                            v[0] *= len;
                            v[1] *= len;
                            v[2] *= len;
                        }
                        y = v[1];
                        v[1] = lbl_80201288 * (f32)fn_80006854(v[2], y);
                        v[0] = lbl_80201288 * (f32)fn_80006854(sqrtf_800B86AC(y * y + v[2] * v[2]), v[0]);
                        v[2] = lbl_802011F8;
                        k = lbl_802012B4 * PSVECMag(w);
                        if (!(*(u32 *)(arg1 + 4) & 0x20000000)) {
                            v[1] = *(f32 *)(arg1 + 0x54);
                        }
                        a = ((s32)(lbl_8020128C * v[0]) + 2) >> 2;
                        b = ((s32)(lbl_8020128C * v[1]) + 2) >> 2;
                        {
                            f32 sa = lbl_801FF46C[a & 0x3FFF];
                            f32 cb = lbl_801FF46C[(b + 0x1000) & 0x3FFF];
                            f32 ca = lbl_801FF46C[(a + 0x1000) & 0x3FFF];
                            f32 sb = lbl_801FF46C[b & 0x3FFF];
                            w[0] = ca;
                            w[1] = sa * cb;
                            w[2] = sa * sb;
                        }
                        w[3] = v[3];
                        fn_800B0BC8(w, m, w);
                        w[0] *= k;
                        w[1] *= k;
                        w[2] *= k;
                        if (!(*(u32 *)(arg1 + 4) & 0x100)) {
                            *(u32 *)(arg1 + 4) |= 0x100;
                        }
                        found = 1;
                        arg3[0] = w[0];
                        arg3[1] = w[1];
                        arg3[2] = w[2];
                        arg3[3] = w[3];
                        break;
                    }
                }
            }
            if (found == 0) {
                if (*(u32 *)(arg1 + 4) & 0x100) {
                    *(u32 *)(arg1 + 4) &= ~0x100;
                }
            }
        }
    }
}

void fn_800B89FC(u8 *arg0, u8 *arg1, f32 *arg2) {
    extern f32 lbl_801FF77C;
    extern f32 lbl_802011F8;
    extern f32 lbl_8020124C;
    extern f32 lbl_80201254;
    extern f32 lbl_8020128C;
    extern f64 lbl_80201290;
    extern f32 lbl_802012B8;
    extern f32 lbl_802012BC;
    extern f32 lbl_802012C0;
    extern f32 *lbl_801FF46C;
    f32 w[4];
    f32 v[3];
    f32 m[12];
    f32 *p;
    f32 thr;
    f32 t;
    if (**(u32 **)(arg0 + 0xC) & 0x40) {
        p = (f32 *)fn_800B10FC(*(s32 *)(arg1 + 0xA8));
        PSMTXIdentity(m);
        fn_800B0AD8(m, lbl_8020124C, lbl_802011F8, lbl_802011F8);
        PSMTXConcat(p, m, m);
        thr = (*(u32 *)(arg0 + 4) & 0x40) ? (f32)(lbl_80201290 + lbl_801FF77C) : lbl_801FF77C;
        if (m[7] < thr || p[7] < thr) {
            v[0] = m[3] - p[3];
            v[1] = thr - m[7];
            v[2] = m[11] - p[11];
            w[0] = m[3] - p[3];
            w[1] = m[7] - p[7];
            w[2] = m[11] - p[11];
            v[0] += w[0];
            v[1] += w[1];
            v[2] += w[2];
            if (v[1] > lbl_802011F8) {
                v[1] = lbl_802011F8;
            }
            if (fabs_bits(v[0]) + fabs_bits(v[2]) < lbl_802012B8) {
                t = lbl_802012C0 * fabs_bits(v[1] / lbl_8020124C) + lbl_802012BC;
                if (t > lbl_80201254) {
                    t = lbl_80201254;
                }
                w[0] = t;
                w[1] = *(f32 *)(arg0 + 0x54);
                w[2] = lbl_802011F8;
                w[3] = lbl_802011F8;
                {
                    s32 a = ((s32)(lbl_8020128C * w[0]) + 2) >> 2;
                    s32 b = ((s32)(lbl_8020128C * w[1]) + 2) >> 2;
                    f32 c = lbl_801FF46C[a & 0x3FFF];
                    arg2[0] = lbl_801FF46C[(a + 0x1000) & 0x3FFF];
                    arg2[1] = c * lbl_801FF46C[(b + 0x1000) & 0x3FFF];
                    arg2[2] = c * lbl_801FF46C[b & 0x3FFF];
                    arg2[3] = w[3];
                }
            } else {
                fn_800B0D54(v, v, 0x78);
                fn_800B0BC8(arg2, lbl_801A8D78 + 0xC90, v);
            }
            if (!(*(u32 *)(arg0 + 4) & 0x40)) {
                *(u32 *)(arg0 + 4) |= 0x40;
            }
        } else if (*(u32 *)(arg0 + 4) & 0x40) {
            *(u32 *)(arg0 + 4) &= ~0x40;
        }
    }
}

extern f32 lbl_8020123C;
extern f32 lbl_802012C4;
extern f32 lbl_802012C8;
extern f32 lbl_802012CC;
void fn_800B0974(f32 *arg0, f32 *arg1, f32 lo, f32 hi);
void fn_800B8CBC(char *base, char *base2, s32 idx, f32 *in) {
    char *p = base + (idx << 7);
    char *q = base2 + idx * 0xB4;
    f32 *out = in + 4;
    u32 *cfg = *(u32 **)(p + 0xC);
    f32 *out1;
    f32 *out2;
    f32 *pos1;
    f32 *pos2;
    f32 d[3];
    f32 *t;

    *(u32 *)(p + 4) |= 0x80000000;
    if ((cfg[0] & 0xF) == 1) {
        s32 a = ((s32)(lbl_8020128C * *(f32 *)(p + 0x34)) + 2) >> 2;
        s32 b = ((s32)(lbl_8020128C * *(f32 *)(p + 0x38)) + 2) >> 2;
        f32 *tbl = lbl_801FF46C;
        f32 s = tbl[a & 0x3FFF];
        f32 e = tbl[(b + 0x1000) & 0x3FFF];
        f32 c = tbl[(a + 0x1000) & 0x3FFF];
        f32 g = tbl[b & 0x3FFF];
        *(f32 *)(p + 0x14) = c;
        *(f32 *)(p + 0x18) = s * e;
        *(f32 *)(p + 0x1C) = s * g;
        *(f32 *)(p + 0x20) = *(f32 *)(p + 0x40);
        *(f32 *)(p + 0x20) = lbl_802011F8;
    }
    pos1 = (f32 *)(p + 0x18);
    pos2 = (f32 *)(p + 0x1C);
    out1 = out + 1;
    out2 = out + 2;
    out[0] = in[0] + *(f32 *)(p + 0x14);
    out[1] = in[1] + *(f32 *)(p + 0x18);
    out[2] = in[2] + *(f32 *)(p + 0x1C);
    out[0] = out[0] * lbl_80201204;
    out[1] = out[1] * lbl_80201204;
    out[2] = out[2] * lbl_80201204;
    out[0] = out[0] - *(f32 *)(p + 0x14);
    out[1] = out[1] - *(f32 *)(p + 0x18);
    out[2] = out[2] - *(f32 *)(p + 0x1C);
    if (cfg[0] & 0x20) {
        f32 k = ((f32 *)cfg)[5];
        out[0] = out[0] * k;
        *out1 = *out1 * k;
        *out2 = *out2 * k;
        if (*(u32 *)p & 0x20) {
            fn_800B0974(out, out, lbl_802012C4, lbl_802012C8);
        }
        *(f32 *)(p + 0x24) = *(f32 *)(p + 0x24) + out[0];
        *(f32 *)(p + 0x28) = *(f32 *)(p + 0x28) + *out1;
        *(f32 *)(p + 0x2C) = *(f32 *)(p + 0x2C) + *out2;
        *(f32 *)(p + 0x24) = *(f32 *)(p + 0x24) * lbl_802012CC;
        *(f32 *)(p + 0x28) = *(f32 *)(p + 0x28) * lbl_802012CC;
        *(f32 *)(p + 0x2C) = *(f32 *)(p + 0x2C) * lbl_802012CC;
        *(f32 *)(p + 0x14) = *(f32 *)(p + 0x14) + *(f32 *)(p + 0x24);
        *pos1 = *pos1 + *(f32 *)(p + 0x28);
        *pos2 = *pos2 + *(f32 *)(p + 0x2C);
        return;
    }
    out[0] = out[0] * lbl_8020123C;
    *out1 = *out1 * lbl_8020123C;
    *out2 = *out2 * lbl_8020123C;
    if (*(u32 *)p & 0x20) {
        fn_800B0974(out, out, lbl_802012C4, lbl_802012C8);
    }
    *(f32 *)(p + 0x14) = *(f32 *)(p + 0x14) + out[0];
    *pos1 = *pos1 + *out1;
    *pos2 = *pos2 + *out2;
    if (*(u32 *)p & 0x10) {
        t = (f32 *)(base + (*(s16 *)(p + 0x60) << 7) + 0x14);
        d[0] = *(f32 *)(q + 0x24) - t[0];
        d[1] = *(f32 *)(q + 0x28) - t[1];
        d[2] = *(f32 *)(q + 0x2C) - t[2];
        d[0] = d[0] * lbl_802012C8;
        d[1] = d[1] * lbl_802012C8;
        d[2] = d[2] * lbl_802012C8;
        t = (f32 *)(base + (*(s16 *)(p + 0x60) << 7) + 0x14);
        t[0] = t[0] + d[0];
        t[1] = t[1] + d[1];
        t[2] = t[2] + d[2];
    }
}

extern float lbl_80201288;
void fn_800B9048(void *a0, char *a1, int a2, char *a3) {
    float f = *(float *)((char *)a0 + 0x18);
    *(float *)(a3 + 0x14) = lbl_80201288 * (float)fn_80006854(*(float *)((char *)a0 + 0x1c), f);
}

void fn_800BA0AC(s32 a, s32 b, s32 c, s32 d) {
    fn_800B80A0((void *)(b + (d << 7)), (void *)(c + d * 0xB4));
}

void fn_800BABCC(u8 *arg0, u8 *arg1, u8 *arg2, s32 arg3) {
    extern void fn_800B3848(u8 *, u8 *, u8 *, s32);
    extern void fn_800BA0AC(u8 *, u8 *, u8 *, s32);
    extern f32 lbl_80197548[];
    extern f32 lbl_802011F8, lbl_80201200, lbl_80201210, lbl_802012D0;
    extern f64 lbl_80201228;
    f32 *g = lbl_80197548;
    u8 *e;
    u32 *flags;
    u8 *o;
    s32 r4;
    if (arg1 != 0) {
        f32 one;
        e = arg1 + (arg3 << 7);
        flags = *(u32 **)(e + 0xC);
        o = arg2 + arg3 * 0xB4;
        if (*(u32 *)(e + 4) & 0x2000) {
            fn_800B0868((f32 *)(e + 0x14));
            fn_800B0868((f32 *)(o + 0x24));
            if (*(u32 *)(e + 4) & 0x8000) {
                one = lbl_80201200;
                *(f32 *)(o + 0x14) = one;
                *(f32 *)(o + 0x18) = one;
                *(f32 *)(o + 0x1C) = one;
                *(f32 *)(o + 0x20) = lbl_802011F8;
            }
            fn_800B0A8C((void *)fn_800B10FC(*(s32 *)(o + 0xA8)), e + 0x44);
            if (*(u32 *)(e + 4) & 0x2000000) {
                u8 *t = *(u8 **)(e + 8);
                if (t != 0) {
                    *(f32 *)(o + 8) = lbl_80201228 * *(f32 *)(t + 4);
                }
            }
            *(u32 *)(e + 4) &= ~0x2000;
        }
        r4 = 0;
        if (*(u32 *)(e + 4) & 8) {
            if (!(*(u32 *)(e + 4) & 4)) {
                if ((*(u32 *)o & 1) && (*(u32 *)(e + 4) & 0x1000)) {
                    f32 d[3];
                    f32 a, b;
                    d[0] = g[4] - *(f32 *)(e + 0x14);
                    d[1] = g[5] - *(f32 *)(e + 0x18);
                    d[2] = g[6] - *(f32 *)(e + 0x1C);
                    d[0] = d[0] * lbl_80201210;
                    d[1] = d[1] * lbl_80201210;
                    d[2] = d[2] * lbl_80201210;
                    *(f32 *)(e + 0x14) = *(f32 *)(e + 0x14) + d[0];
                    *(f32 *)(e + 0x18) = *(f32 *)(e + 0x18) + d[1];
                    *(f32 *)(e + 0x1C) = *(f32 *)(e + 0x1C) + d[2];
                    d[0] = g[4] - *(f32 *)(o + 0x24);
                    d[1] = g[5] - *(f32 *)(o + 0x28);
                    d[2] = g[6] - *(f32 *)(o + 0x2C);
                    d[0] = d[0] * lbl_80201210;
                    d[1] = d[1] * lbl_80201210;
                    d[2] = d[2] * lbl_80201210;
                    *(f32 *)(o + 0x24) = *(f32 *)(o + 0x24) + d[0];
                    *(f32 *)(o + 0x28) = *(f32 *)(o + 0x28) + d[1];
                    *(f32 *)(o + 0x2C) = *(f32 *)(o + 0x2C) + d[2];
                    a = *(f32 *)(o + 0x2C);
                    *(u32 *)&a &= 0x7FFFFFFF;
                    b = *(f32 *)(o + 0x28);
                    *(u32 *)&b &= 0x7FFFFFFF;
                    if (b + a < lbl_802012D0) {
                        s16 k = *(s16 *)(e + 0x6A);
                        if (k != 0) {
                            if (!(*(u32 *)(arg1 + (k << 7) + 4) & 0x1000)) {
                                *(u32 *)(e + 4) &= ~0x1000;
                            }
                        } else {
                            *(u32 *)(e + 4) &= ~0x1000;
                        }
                    }
                } else {
                    fn_800B3848(arg0, arg1, arg2, arg3);
                }
            } else {
                fn_800B3848(arg0, arg1, arg2, arg3);
            }
            r4 = 1;
            *(u32 *)o |= 0x1C0;
        }
        if ((*(u32 *)o & 1) && (*(u32 *)(e + 4) & 4)) {
            if (r4 != 0 && (*(u32 *)(e + 4) & 0x20)) {
                *(f32 *)(e + 0x14) = *(f32 *)(o + 0x24);
                *(f32 *)(e + 0x18) = *(f32 *)(o + 0x28);
                *(f32 *)(e + 0x1C) = *(f32 *)(o + 0x2C);
            }
            if (*(u32 *)(e + 4) & 0x1000) {
                f32 d[3];
                f32 a, b;
                d[0] = g[4] - *(f32 *)(e + 0x14);
                d[1] = g[5] - *(f32 *)(e + 0x18);
                d[2] = g[6] - *(f32 *)(e + 0x1C);
                d[0] = d[0] * lbl_80201210;
                d[1] = d[1] * lbl_80201210;
                d[2] = d[2] * lbl_80201210;
                *(f32 *)(e + 0x14) = *(f32 *)(e + 0x14) + d[0];
                *(f32 *)(e + 0x18) = *(f32 *)(e + 0x18) + d[1];
                *(f32 *)(e + 0x1C) = *(f32 *)(e + 0x1C) + d[2];
                d[0] = g[4] - *(f32 *)(o + 0x24);
                d[1] = g[5] - *(f32 *)(o + 0x28);
                d[2] = g[6] - *(f32 *)(o + 0x2C);
                d[0] = d[0] * lbl_80201210;
                d[1] = d[1] * lbl_80201210;
                d[2] = d[2] * lbl_80201210;
                *(f32 *)(o + 0x24) = *(f32 *)(o + 0x24) + d[0];
                *(f32 *)(o + 0x28) = *(f32 *)(o + 0x28) + d[1];
                *(f32 *)(o + 0x2C) = *(f32 *)(o + 0x2C) + d[2];
                a = *(f32 *)(o + 0x2C);
                *(u32 *)&a &= 0x7FFFFFFF;
                b = *(f32 *)(o + 0x28);
                *(u32 *)&b &= 0x7FFFFFFF;
                if (b + a < lbl_802012D0) {
                    *(u32 *)(e + 4) &= ~0x1000;
                }
            } else {
                if (*(u32 *)(e + 4) & 0x802) {
                    if (*(u32 *)(e + 4) & 2) {
                        if (*flags & 0x3000000) {
                            fn_800B0868((f32 *)(e + 0x34));
                        }
                        fn_800B0850((f32 *)(e + 0x24));
                        if (*flags & 0x100) {
                            u8 *t = (u8 *)*(s32 *)(o + 0xA8);
                            *(u32 *)(t + 0x14) |= 0x3800000;
                        }
                    }
                    fn_800B0A8C((void *)fn_800B10FC(*(s32 *)(o + 0xA8)), e + 0x44);
                    *(u32 *)(e + 4) &= ~0x802;
                }
                if (!(*flags & 0x100)) {
                    fn_800BA0AC(arg0, arg1, arg2, arg3);
                }
            }
        }
    }
}

void fn_800BB0CC(char *arg0, s32 arg1) {
    char *p;
    u32 *q;
    s32 i;
    if (arg0 == NULL) return;
    p = *(char **)(arg0 + 0x104);
    if (p != NULL) {
        q = *(u32 **)(p + 0x3C);
        i = 0;
        if (arg1 != 0) {
            while (i < *(s32 *)(p + 0x34)) {
                i++;
                *q &= ~3;
                q += 0x10;
            }
        } else {
            while (i < *(s32 *)(p + 0x34)) {
                i++;
                *q |= 3;
                q += 0x10;
            }
        }
    }
    p = *(char **)(arg0 + 0x108);
    if (p != NULL) {
        q = *(u32 **)(p + 0x3C);
        i = 0;
        if (arg1 != 0) {
            while (i < *(s32 *)(p + 0x34)) {
                i++;
                *q &= ~3;
                q += 0x10;
            }
        } else {
            while (i < *(s32 *)(p + 0x34)) {
                i++;
                *q |= 3;
                q += 0x10;
            }
        }
    }
}

void fn_800BB1A8(char *arg0, char *arg1) {
    extern s32 HSD_Rand();
    extern void fn_800BABCC(void *, void *, s32, s32);
    extern void *lbl_801FF778;
    extern f32 lbl_801FF77C;
    extern f32 lbl_80201238;
    extern f32 lbl_802011F8;
    f32 *src = lbl_80197548;
    f32 *d;
    f32 *p1;
    f32 *p2;
    s32 s = *(s32 *)(arg0 + 0x38);
    char *chan = *(char **)(arg0 + 0x100);
    s32 i;
    s32 r;
    char *c;
    f32 v;
    f32 scale;
    f32 zero;
    if (arg1 != NULL && chan != NULL) {
        lbl_801FF778 = arg1;
        if (arg1 != NULL) {
            lbl_801FF77C = *(f32 *)(arg1 + 0x154);
        } else {
            lbl_801FF77C = lbl_802011F8;
        }
        r = ((s32)(u16)HSD_Rand() * 16) / 65536;
        if (r < 8) {
            zero = lbl_802011F8;
            scale = lbl_80201238;
            p1 = src + 1;
            p2 = src + 2;
            i = *(s32 *)(arg1 + 4) * 4;
            d = lbl_801B1D60 + *(s32 *)(arg1 + 4) * 16;
            for (; i < (*(s32 *)(arg1 + 4) + 1) * 4; i++) {
                v = src[0];
                if (v > zero) {
                    d[0] = (src[0] * (f32)HSD_Rand()) / scale;
                } else if (v < zero) {
                    d[0] = v + ((-v * (f32)HSD_Rand()) / scale);
                } else {
                    d[0] = zero;
                }
                v = *p1;
                if (v > zero) {
                    d[1] = (*p1 * (f32)HSD_Rand()) / scale;
                } else if (v < zero) {
                    d[1] = v + ((-v * (f32)HSD_Rand()) / scale);
                } else {
                    d[1] = zero;
                }
                v = *p2;
                if (v > zero) {
                    d[2] = (*p2 * (f32)HSD_Rand()) / scale;
                } else if (v < zero) {
                    d[2] = v + ((-v * (f32)HSD_Rand()) / scale);
                } else {
                    d[2] = zero;
                }
                d += 4;
            }
        }
        fn_800BB0CC(arg0, 1);
        c = chan;
        for (i = 0; i < *(s32 *)(arg0 + 0x34); i++) {
            if (*(u32 *)(c + 4) & 1) {
                if (r < 8 && (*(u32 *)c & 1)) {
                    *(s16 *)((short)c + 0x58) = *(s32 *)(arg1 + 4) * 4 + ((s32)((u16)HSD_Rand() * 4) / 65536);
                }
                fn_800BABCC(arg0, chan, s, i);
            }
            c += 0x80;
        }
        fn_800BB0CC(arg0, 0);
    }
}

s32 fn_800BB47C(void *arg0, void **arg1, SrcEnt *src, u32 arg3) {
    extern char lbl_801AA480[];
    extern f32 lbl_802011F8;
    extern f32 lbl_80201200;
    extern f64 lbl_80201228;
    extern f64 lbl_80201268;
    s32 pad[12];
    f32 z;
    f64 k2;
    f64 k1;
    f32 o;
    DstEnt *dst;
    u32 nomask;
    u8 *base = *(u8 **)((u8 *)arg0 + 0x100);
    s32 i;
    u8 *tbl = *(u8 **)((u8 *)arg0 + 0x38);
    s32 count;
    s32 idx;
    u8 *obj;

    if (base != NULL && *arg1 == NULL) {
        count = 0;
        idx = 0;
        for (;;) {
            SrcEnt *s = (SrcEnt *)((u8 *)src + idx * 16);
            if (s->a < 0) break;
            switch (s->flags & 0xFF) {
            case 0x12: idx += 1; break;
            case 0x22: idx += 2; break;
            }
            idx++;
            count++;
        }
        if (count != 0) {
        obj = (u8 *)fn_80016DE4(count, (O16 *)(lbl_801AA480 + 0xA8));
        if (arg3 & 0x10000) *(u32 *)(obj + 0x2C) |= 0x40000000;
        *(u32 *)(obj + 0x30) |= arg3 & 0xFFFF;
        nomask = arg3 & 0x80000;
        *arg1 = obj;
        dst = *(DstEnt **)(obj + 0x3C);
        k1 = lbl_80201268;
        k2 = lbl_80201228;
        z = lbl_802011F8;
        o = lbl_80201200;
        for (i = 0; i < count; i++) {
            u8 *e = base + (src->a << 7);
            s32 j;
            if (src->flags & 0x10000) *(u32 *)(e + 4) |= 0x20000000;
            if (nomask == 0) *(u32 *)(e + 4) |= 0x40000000;
            *(f32 *)(e + 0x78) = k2 * src->d;
            for (j = 3; j < 8; j++) {
                if (*(s16 *)(e + 0x5C + j * 2) == -1) {
                    *(s16 *)(e + 0x5C + j * 2) = i;
                    break;
                }
            }
            if (j == 8) *(u32 *)1 = 0;
            dst->w8 = src->a;
            dst->w4 = fn_800B10FC(*(s32 *)(tbl + src->a * 0xB4 + 0xA8));
            switch (src->flags & 0xFF) {
            default:
                dst->w0 = 0x10008;
                dst->f20 = z; dst->f24 = z; dst->f28 = z;
                dst->f2C = k1 * src->c;
                if (src->flags & 0x200) {
                    dst->w0 |= 0x10000000;
                    fn_800B0A8C((void *)dst->w4, &dst->f30);
                    dst->f3C = o;
                } else if (src->flags & 0x100) {
                    dst->wC = fn_800B10FC(*(s32 *)(tbl + src->b * 0xB4 + 0xA8));
                    dst->f30 = z; dst->f34 = z; dst->f38 = z; dst->f3C = o;
                } else {
                    dst->wC = dst->w4;
                    dst->f30 = k2 * *(f32 *)(e + 0x78);
                    dst->f34 = z; dst->f38 = z; dst->f3C = o;
                    dst->f3C = o;
                }
                break;
            case 1:
                dst->w0 = 0x10008;
                dst->f20 = k2 * *(f32 *)(e + 0x78);
                dst->f24 = z; dst->f28 = z;
                dst->f2C = k1 * src->c;
                if (src->flags & 0x200) {
                    dst->w0 |= 0x10000000;
                    fn_800B0A8C((void *)dst->w4, &dst->f30);
                    dst->f3C = o;
                } else if (src->flags & 0x100) {
                    dst->wC = fn_800B10FC(*(s32 *)(tbl + src->b * 0xB4 + 0xA8));
                    dst->f30 = k2 * *(f32 *)(base + (src->b << 7) + 0x78);
                    dst->f34 = z; dst->f38 = z; dst->f3C = o;
                    dst->f3C = o;
                } else {
                    dst->wC = dst->w4;
                    dst->f30 = z; dst->f34 = z; dst->f38 = z; dst->f3C = o;
                }
                break;
            case 0x10:
                dst->w0 = 0x10004;
                dst->f20 = z; dst->f24 = z; dst->f28 = z;
                dst->f2C = k1 * src->c;
                break;
            case 0x11:
                dst->w0 = 0x10004;
                dst->f20 = k2 * *(f32 *)(e + 0x78);
                dst->f24 = z; dst->f28 = z;
                dst->f2C = k1 * src->c;
                break;
            case 0x12: {
                f32 *p = (f32 *)((u8 *)src + 0x10);
                dst->w0 = 0x10004;
                dst->f20 = k2 * p[0];
                dst->f24 = k2 * p[1];
                dst->f28 = k2 * p[2];
                dst->f2C = k1 * src->c;
                src = (SrcEnt *)((u8 *)src + 0x10);
                break;
            }
            case 0x21:
                dst->w0 = 0x3F0010;
                dst->f20 = -(k1 * src->c);
                dst->f24 = dst->f20; dst->f28 = dst->f20;
                dst->f2C = z;
                dst->f30 = k1 * src->c;
                dst->f34 = dst->f30; dst->f38 = dst->f30;
                dst->f3C = z;
                break;
            case 0x22: {
                f32 *p = (f32 *)((u8 *)src + 0x10);
                dst->w0 = 0x3F0010;
                src = (SrcEnt *)((u8 *)src + 0x20);
                dst->f20 = k2 * p[0];
                dst->f24 = k2 * p[1];
                dst->f28 = k2 * p[2];
                dst->f2C = k2 * p[3];
                dst->f30 = k2 * p[4];
                dst->f34 = k2 * p[5];
                dst->f38 = k2 * p[6];
                dst->f3C = k2 * p[7];
                break;
            }
            }
            src = (SrcEnt *)((u8 *)src + 0x10);
            dst++;
        }
        return count;
        }
    }
    return 0;
}

void fn_800BB9A0(char *arg0) {
    if (*(u32 *)(arg0 + 0x100) == 0) {
        if (*(s32 *)(arg0 + 0x34) != 0) {
            *(void **)(arg0 + 0x100) = (void *)fn_80007870(lbl_801A8760, *(s32 *)(arg0 + 0x34) << 7);
            fn_800B7340(*(char **)(arg0 + 0x100), *(s32 *)(arg0 + 0x34), 0);
        } else {
            *(u32 *)(arg0 + 0x100) = 0;
        }
    }
    *(u32 *)(arg0 + 0x108) = 0;
    *(u32 *)(arg0 + 0x104) = 0;
}

void fn_800BBA1C(u8 *arg0) {
    extern void fn_800077F8(void *, void *);
    extern void fn_80017030(void *, void *);
    extern char lbl_801A8760[];
    extern char lbl_801AA480[];
    if (*(void **)(arg0 + 0x100) != NULL) {
        if (*(void **)(arg0 + 0x104) != NULL) {
            fn_80017030(*(void **)(arg0 + 0x104), lbl_801AA480 + 0xA8);
            *(void **)(arg0 + 0x104) = NULL;
        }
        if (*(void **)(arg0 + 0x108) != NULL) {
            fn_80017030(*(void **)(arg0 + 0x108), lbl_801AA480 + 0xA8);
            *(void **)(arg0 + 0x108) = NULL;
        }
        fn_800077F8(lbl_801A8760, *(void **)(arg0 + 0x100));
        *(void **)(arg0 + 0x100) = NULL;
    }
}

void fn_800BBAB0(u8 *arg0) {
    u32 *p;
    s32 i;
    if (*(u32 **)(arg0 + 0x100) != NULL) {
        p = *(u32 **)(arg0 + 0x100);
        for (i = 0; i < *(s32 *)(arg0 + 0x34); p += 0x20, i++) {
            u32 f = p[1];
            if ((f & 1) && (f & 4)) {
                p[1] = f | 2;
            }
        }
    }
}

void fn_800BBAFC(u8 *arg0) {
    u32 *p;
    s32 i;
    if (*(u32 **)(arg0 + 0x100) != NULL) {
        p = *(u32 **)(arg0 + 0x100);
        for (i = 0; i < *(s32 *)(arg0 + 0x34); p += 0x20, i++) {
            u32 f = p[1];
            if ((f & 1) && (f & 0x4004)) {
                p[1] = f | 0x2000;
            }
        }
    }
}

void fn_800BBB48(void) {

}
