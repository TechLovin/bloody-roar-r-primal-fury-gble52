/* 0x8014070C-0x80142BCC. File name from an assert. */
#include "common.h"

extern void fn_8013F5B0();
typedef struct RcObj142200 { void **vt; u16 cnt; } RcObj142200;
typedef struct Dst142200 {
    u8 pad0[8]; u16 flags; u16 pad0A; u8 pad0C[4]; s32 i10; u8 pad14[4];
    RcObj142200 *objA; RcObj142200 *objB; f32 f20; f32 f24; f32 f28; f32 f2C; f32 f30; f32 f34;
} Dst142200;
typedef struct Src142200 {
    u8 pad0[8]; u16 flags; u16 flagsA; s32 i0C; s32 i10; s32 i14; f32 *vals;
} Src142200;

#define REL_SET2(self, fld, nv) \
    do { \
        RcObj142200 *o_; \
        u16 v_; \
        u16 *cp_; \
        s32 r_; \
        if ((self) != NULL) { \
            if ((o_ = (self)->fld) != NULL) { \
                cp_ = &o_->cnt; \
                v_ = *cp_; \
                                                  r_ = ((u16)0xFFFF == v_); \
                  switch (r_) { \
                  case 0: \
                      *cp_ = v_ - 1; \
                      r_ = (v_ == 0); \
                      break; \
                  default: \
                      break; \
                  } \
                  if (r_ != 0 && o_ != NULL) { \
                      (*(void (**)(void *))((u8 *)o_->vt + 0x30))(o_); \
                    (*(void (**)(void *))((u8 *)o_->vt + 0x34))(o_); \
                } \
            } \
            (self)->fld = (nv); \
        } \
    } while (0)

extern s32 *tbl;
extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
extern void fn_8016164C(void *, s32, void *);

struct Vec12_80140DBC { s32 a, b, c; };
extern void OSReport(const char *, ...);
extern void fn_801615F4(void *, int, void *);
extern s32 fn_8013F7BC(s32);
void fn_80140C74(s32);
void fn_801615F4(void *, int, void *);
typedef struct ListNode80164 {
    struct ListNode80164 *next;
    u32 *data;
} ListNode80164;
extern ListNode80164 *fn_801579CC(ListNode80164 *, void *);
extern M2C_UNK lbl_801FF0D0;
extern M2C_UNK lbl_801FF0D8;
extern void fn_8016164C(void *, s32, void *);
typedef struct Obj141EDC Obj141EDC;

struct Obj141EDC {
    void **vtbl;
    u16 cnt;
    u16 pad;
    s32 unk8;
    Obj141EDC *next;
};
void fn_801417DC(Obj141EDC *);
typedef struct LNode141D4C {
    struct LNode141D4C *next;
    struct { u8 pad[8]; u16 flags; } *data;
} LNode141D4C;
typedef struct LNode14179C {
    u8 pad[0xC];
    struct LNode14179C *next;
} LNode14179C;
void fn_8014167C(void *);
typedef struct Obj14167C { void *vt; u16 cnt; u16 pad; u16 pad8; u16 prio; } Obj14167C;
typedef struct LNode14167C { struct LNode14167C *next; struct { u8 pad[0xA]; u16 prio; } *data; } LNode14167C;

static inline u8 prio14167C(Obj14167C *p) {
    extern u8 lbl_801FF0DC, lbl_801FF0E4;
    if (p == 0) {
        fn_801615F4(&lbl_801FF0DC, 0x164, &lbl_801FF0E4);
    }
    return p->prio;
}

void fn_801437A8(void *arg0, s32 arg1);
void fn_801436D0(void *arg0, s32 arg1);
void fn_8014373C(void *arg0, s32 arg1);
void fn_80143814(void *arg0, s32 arg1);
void fn_80144C2C(void *arg0, f32 farg0);
void fn_80144EEC(void *arg0, f32 farg0);
void fn_80144F14(void *arg0, f32 farg0);
void fn_80144888(void *arg0, f32 farg0);
void fn_8013F8EC(void *);
typedef struct Obj8013F8EC {
    char pad[0x14];
    void *unk14;
    void *unk18;
} Obj8013F8EC;
void fn_8015A960(void *, void *, void *, void *, int, int);
void fn_8013F8EC(void *);
void fn_8013F8EC(void *);
void fn_8013F8EC();
s32 fn_8013F7BC(s32);
void fn_8013F570(void *, f32);
void fn_8013F570(void *arg0, f32 farg0);
void fn_8013F5B0(s32 arg0, void *arg1, s32 arg2);
s32 fn_8013F7BC(s32 a0);
void fn_8013F8EC(Obj8013F8EC *arg0);
extern s32 fn_80141D80();
extern s32 lbl_801F99D0[];
void fn_8014070C(void *arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(u16 *)((u8 *)arg0 + 8) |= arg1;
    }
}

void fn_80140724(void *arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(u16 *)((u8 *)arg0 + 8) &= ~arg1;
    }
}

s32 fn_8014073C(void) {
    extern s32 lbl_801FFEEC;
    return lbl_801FFEEC;
}

s32 fn_80140744(void) {
    extern s32 lbl_801FFEF4;
    return lbl_801FFEF4;
}

s32 fn_8014074C(void) {
    extern s32 lbl_801FFEF8;
    return lbl_801FFEF8;
}

s32 fn_80140754(void) {
    extern s32 lbl_801FFEF0;
    return lbl_801FFEF0;
}

s32 fn_8014075C(void) {
    extern s32 lbl_801FFEE8;
    return lbl_801FFEE8;
}

extern s32 fn_80141D80();
extern s32 lbl_801F99D0[];
s32 fn_80140764(void) {
    s32 i = fn_80141D80();
    if (i >= 0 && i < 9) {
        return lbl_801F99D0[i];
    }
    return 0;
}

s32 fn_801407B0(s32 i) {
    if (i >= 0 && i < 8) {
        return lbl_801F99D0[i];
    }
    return 0;
}

void fn_801407E0(void *obj, u32 cmd, f32 *val) {
    u8 *o = obj;
    f32 *f = (f32 *)o;
    if (obj != NULL) {
        switch (cmd) {
        case 12:
            if (*val >= 0.5) {
                *(u16 *)(o + 8) &= ~0x20;
            } else {
                *(u16 *)(o + 8) |= 0x20;
            }
            break;
        case 13:
        case 19:
            if (*(u16 *)(o + 8) & 0x40) {
                f[8] = *val;
            } else {
                f[8] = *val;
            }
            break;
        case 14:
        case 20:
            if (*(u16 *)(o + 8) & 0x40) {
                f[9] = *val;
            } else {
                f[11] = *val;
            }
            break;
        case 15:
        case 21:
            if (*(u16 *)(o + 8) & 0x40) {
                f[10] = *val;
            } else {
                f[10] = *val;
            }
            break;
        case 16:
            if (*(u16 *)(o + 8) & 0x40) {
                f[11] = *val;
            }
            break;
        case 17:
            if (*(u16 *)(o + 8) & 0x40) {
                f[12] = *val;
            }
            break;
        case 18:
            if (*(u16 *)(o + 8) & 0x40) {
                f[13] = *val;
            }
            break;
        case 9:
            o[0x10] = 255.0 * *val;
            break;
        case 10:
            o[0x11] = 255.0 * *val;
            break;
        case 11:
            o[0x12] = 255.0 * *val;
            break;
        case 22:
            o[0x13] = 255.0 * *val;
            break;
        }
    }
}

s32 fn_801421D0(void *);
s32 fn_801421E8(void *);
void fn_801562C0(void *);
void fn_8014097C(void *arg0) {
    void *p;

    if (arg0 != NULL) {
        for (p = arg0; p != NULL; p = *(void **)((char *)p + 0xC)) {
            if (p != NULL) {
                fn_8013F5B0(*(s32 *)((char *)p + 0x48), p, *(s32 *)(*(char **)p + 0x40));
                fn_801562C0((void *)fn_801421D0(p));
                fn_801562C0((void *)fn_801421E8(p));
            }
        }
    }
}

void fn_801409F0(void *arg0, f32 farg0) {
    extern void fn_8013F570(s32, f32);
    extern void fn_801421D0(void *);
    extern void fn_801421E8(void *);
    extern void fn_801560B8(f32);
    void *p;
    if (arg0 == NULL) {
        return;
    }
    for (p = arg0; p != NULL; p = M2C_FIELD(p, void **, 0xC)) {
        if (p != NULL) {
            fn_8013F570(M2C_FIELD(p, s32 *, 0x48), farg0);
            fn_801421D0(p);
            fn_801560B8(farg0);
            fn_801421E8(p);
            fn_801560B8(farg0);
        }
    }
}

void fn_80140A70(void *arg0, void *arg1) {
    extern void PSVECSubtract(void *, void *, void *);
    extern void PSVECNormalize(void *, void *);
    extern void fn_8014206C(void *, void *);
    extern void fn_80142134(void *, void *);
    struct V12 { s32 a, b, c; };
    extern struct V12 lbl_8017B2D0;
    extern struct V12 lbl_8017B2DC;
    struct V12 v1 = lbl_8017B2D0;
    struct V12 v2 = lbl_8017B2DC;
    if (arg0 != NULL) {
        fn_8014206C(arg0, &v1);
        fn_80142134(arg0, &v2);
        PSVECSubtract(&v2, &v1, arg1);
        PSVECNormalize(arg1, arg1);
    }
}

void fn_80140B18(u8* self, u8* col, f32 val) {
    extern f32 lbl_80201B08;
    extern f32 lbl_80201B0C;
    extern f32 lbl_80201B10;
    extern void GXInitLightAttn(void*, f32, f32, f32, f32, f32, f32);
    extern void GXInitLightColor(void*, s32*);
    extern void GXLoadLightObjImm(void*, s32);
    s32 tmp;
    s32 pad;
    u16 fl = *(u16*)(self + 8);
    if (!(fl & 0x20) && ((fl & 3) != 0)) {
        if (fl & 0x14) {
            if (self[0x14] != col[0] || self[0x15] != col[1] || self[0x16] != col[2] || self[0x17] != col[3]) {
                s32 *p = &tmp;
                tmp = *(s32*)col;
                GXInitLightColor(self + 0x50, p);
                *(s32*)(self + 0x14) = *(s32*)col;
                *(u16*)(self + 8) |= 0x80;
            }
            if (*(u16*)(self + 8) & 0x80) {
                GXLoadLightObjImm(self + 0x50, *(s32*)(self + 0x4c));
                *(u16*)(self + 8) &= ~0x80;
            }
        }
        if (*(s32*)(self + 0x90) != 0) {
            if (*(f32*)(self + 0x38) != val) {
                f32 t;
                *(f32*)(self + 0x38) = val;
                t = val * lbl_80201B08;
                GXInitLightAttn(self + 0x94, lbl_80201B0C, lbl_80201B0C, lbl_80201B10, t, lbl_80201B0C, lbl_80201B10 - t);
                *(u16*)(self + 8) |= 0x100;
            }
            if (*(u16*)(self + 8) & 0x100) {
                GXLoadLightObjImm(self + 0x94, *(s32*)(self + 0x90));
                *(u16*)(self + 8) &= ~0x100;
            }
        }
    }
}

void fn_80140C74(s32 arg) {
    extern void PSVECSubtract(void *, void *, void *);
    extern void PSVECAdd(void *, void *, void *);
    extern void GXInitLightDir(void *, f32, f32, f32);
    extern s32 lbl_801F99D0[];
    extern s32 lbl_801FFEE8;
    f32 *arg0 = (f32 *)arg;
    f32 sp30[3];
    f32 sp24[3];
    f32 sp18[3];
    f32 spC[3];
    s32 n;
    u8 *o;
    s32 i;
    sp24[0] = arg0[3];
    sp24[1] = arg0[7];
    sp24[2] = arg0[11];
    PSVECNormalize(sp24, sp30);
    n = lbl_801FFEE8;
    for (i = 0; i < n; i++) {
        if (i >= 0 && i < 8) {
            o = (u8 *)lbl_801F99D0[i];
        } else {
            o = NULL;
        }
        if (*(s32 *)(o + 0x90) != 0) {
            switch (*(u16 *)(o + 8) & 3) {
            case 2:
            case 3:
                PSVECSubtract(sp24, o + 0x3C, spC);
                PSVECNormalize(spC, spC);
                PSVECAdd(spC, sp30, sp18);
                break;
            case 1:
                PSVECAdd(o + 0x3C, sp30, sp18);
                break;
            default:
                fn_801615F4(&lbl_801FF0D0, 0x26B, &lbl_801FF0D8);
                break;
            }
            PSVECNormalize(sp18, sp18);
            GXInitLightDir(o + 0x94, sp18[0], sp18[1], sp18[2]);
            *(u16 *)(o + 8) |= 0x100;
        }
    }
}

void fn_80140DBC(u8 *self, void *arg1, s32 arg2) {
    extern void GXInitLightColor(void *, void *);
    extern void GXInitLightAttn(void *, f32, f32, f32, f32, f32, f32);
    extern void fn_8014206C(void *, void *);
    extern void fn_80142134(void *, void *);
    extern void PSMTXMultVec(void *, void *, void *);
    extern void PSMTXMultVecSR(void *, void *, void *);
    extern void PSVECSubtract(void *, void *, void *);
    extern void PSVECNormalize(void *, void *);
    extern struct Vec12_80140DBC lbl_8017B2D0;
    extern struct Vec12_80140DBC lbl_8017B2DC;
    extern f32 lbl_80201B08, lbl_80201B0C, lbl_80201B10, lbl_80201B14;
    extern s32 lbl_801FFEF0;
    s32 sp2C;
    *(s32 *)(self + 0x90) = arg2;
    if (arg2 != 0) {
        f32 t;
        s32 *p = &sp2C;
        sp2C = *(s32 *)(self + 0x10);
        GXInitLightColor(self + 0x94, p);
        *(f32 *)(self + 0x38) = lbl_80201B14;
        t = *(f32 *)(self + 0x38) * lbl_80201B08;
        GXInitLightAttn(self + 0x94, lbl_80201B0C, lbl_80201B0C, lbl_80201B10, t, lbl_80201B0C, lbl_80201B10 - t);
        switch (*(u16 *)(self + 8) & 3) {
        case 2:
        case 3:
            fn_8014206C(self, self + 0x3C);
            PSMTXMultVec(arg1, self + 0x3C, self + 0x3C);
            break;
        case 1: {
            struct Vec12_80140DBC v2;
            struct Vec12_80140DBC v1;
            v1 = lbl_8017B2D0;
            v2 = lbl_8017B2DC;
            if (self != 0) {
                fn_8014206C(self, &v1);
                fn_80142134(self, &v2);
                PSVECSubtract(&v2, &v1, self + 0x3C);
                PSVECNormalize(self + 0x3C, self + 0x3C);
            }
            PSMTXMultVecSR(arg1, self + 0x3C, self + 0x3C);
            PSVECNormalize(self + 0x3C, self + 0x3C);
            break;
        }
        default:
            fn_801615F4(&lbl_801FF0D0, 0x2AB, &lbl_801FF0D8);
            break;
        }
        *(u16 *)(self + 8) |= 0x100;
        lbl_801FFEF0 |= arg2;
    }
}

void fn_80140F48(u8 *arg0, void *arg1) {
    extern f32 lbl_80201B0C;
    extern f32 lbl_80201B10;
    extern void GXInitLightAttn(void *, f32, f32, f32, f32, f32, f32);
    extern void GXInitLightSpot(void *, s32, f32);
    extern void GXInitLightDistAttn(void *, s32, f32, f32);
    extern void GXInitLightPos(void *, f32, f32, f32);
    extern void GXInitLightColor(void *, s32 *);
    extern void PSMTXMultVec(void *, f32 *, f32 *);
    extern void fn_8014206C(void *, void *);
    f32 v[3];
    s32 sp10[1];
    s32 *p = sp10;
    sp10[0] = *(s32 *)(arg0 + 0x10);
    GXInitLightColor(arg0 + 0x50, p);
    *(s32 *)(arg0 + 0x14) = *(s32 *)(arg0 + 0x10);
    fn_8014206C(arg0, v);
    PSMTXMultVec(arg1, v, v);
    GXInitLightPos(arg0 + 0x50, v[0], v[1], v[2]);
    GXInitLightPos(arg0 + 0x94, v[0], v[1], v[2]);
    if (*(u16 *)(arg0 + 8) & 0x40) {
        GXInitLightAttn(arg0 + 0x50, lbl_80201B10, lbl_80201B0C, lbl_80201B0C, *(f32 *)(arg0 + 0x2C), *(f32 *)(arg0 + 0x30), *(f32 *)(arg0 + 0x34));
        return;
    } else {
        f32 a = *(f32 *)(arg0 + 0x28);
        f32 b = *(f32 *)(arg0 + 0x2C);
        s32 c = *(s32 *)(arg0 + 0x30);
        GXInitLightDistAttn(arg0 + 0x50, c, b, a);
        GXInitLightSpot(arg0 + 0x50, 0, lbl_80201B0C);
        GXInitLightDistAttn(arg0 + 0x94, c, b, a);
    }
}

void fn_80141064(u8 *arg0, void *arg1) {
    typedef struct { s32 x, y, z; } V3i;
    extern V3i lbl_8017B2D0;
    extern V3i lbl_8017B2DC;
    extern void GXInitLightAttn(void *, f32, f32, f32, f32, f32, f32);
    extern void GXInitLightSpot(void *, s32, f32);
    extern void GXInitLightDistAttn(void *, s32, f32, f32);
    extern void GXInitLightPos(void *, f32, f32, f32);
    extern void GXInitLightDir(void *, f32, f32, f32);
    extern void PSMTXMultVec(void *, f32 *, f32 *);
    extern void PSMTXMultVecSR(void *, f32 *, f32 *);
    extern void PSVECSubtract(void *, void *, f32 *);
    extern void PSVECNormalize(f32 *, f32 *);
    extern void fn_8014206C(void *, void *);
    extern void fn_80142134(void *, void *);
    f32 v[3];
    f32 w[3];
    V3i sp1C;
    V3i sp10;
    fn_8014206C(arg0, v);
    PSMTXMultVec(arg1, v, v);
    sp10 = lbl_8017B2D0;
    sp1C = lbl_8017B2DC;
    if (arg0 != NULL) {
        fn_8014206C(arg0, &sp10);
        fn_80142134(arg0, &sp1C);
        PSVECSubtract(&sp1C, &sp10, w);
        PSVECNormalize(w, w);
    }
    PSMTXMultVecSR(arg1, w, w);
    PSVECNormalize(w, w);
    GXInitLightPos(arg0 + 0x50, v[0], v[1], v[2]);
    GXInitLightPos(arg0 + 0x94, v[0], v[1], v[2]);
    GXInitLightDir(arg0 + 0x50, w[0], w[1], w[2]);
    if (*(u16 *)(arg0 + 8) & 0x40) {
        GXInitLightAttn(arg0 + 0x50, *(f32 *)(arg0 + 0x20), *(f32 *)(arg0 + 0x24), *(f32 *)(arg0 + 0x28), *(f32 *)(arg0 + 0x2C), *(f32 *)(arg0 + 0x30), *(f32 *)(arg0 + 0x34));
    } else {
        s32 e;
        s32 c;
        f32 a = *(f32 *)(arg0 + 0x28);
        f32 b = *(f32 *)(arg0 + 0x2C);
        f32 d;
        c = *(s32 *)(arg0 + 0x30);
        d = *(f32 *)(arg0 + 0x20);
        e = *(s32 *)(arg0 + 0x24);
        GXInitLightDistAttn(arg0 + 0x50, c, b, a);
        GXInitLightDistAttn(arg0 + 0x94, c, b, a);
        GXInitLightSpot(arg0 + 0x50, e, d);
    }
}

void fn_80141220(u8 *arg0) {
    typedef struct LN141220 { struct LN141220 *next; u8 *data; } LN141220;
    extern LN141220 *lbl_801FFEE4;
    extern s32 lbl_801F99D0[];
    extern s32 lbl_801FFEE8, lbl_801FFEEC, lbl_801FFEF0, lbl_801FFEF4, lbl_801FFEF8;
    extern f32 lbl_80201B0C, lbl_80201B10, lbl_80201B18;
    extern void PSMTXMultVec(void *, f32 *, f32 *);
    extern void GXInitLightAttn(void *, f32, f32, f32, f32, f32, f32);
    extern void GXInitLightPos(void *, f32, f32, f32);
    extern void GXInitLightColor(void *, s32 *);
    extern void fn_80140B18(s32 *, f32);
    extern void fn_80140DBC(void *, void *, s32);
    extern void fn_80140F48(void *, void *);
    extern void fn_80141064(void *, void *);
    extern s32 fn_80141D80(s32);
    extern s32 fn_80141E6C(s32);
    extern void fn_8014206C(void *, f32 *);
    s32 sp34;
    f32 sp28[3];
    s32 sp24;
    s32 *p24 = &sp24;
    s32 *p34 = &sp34;
    u8 *vec = arg0 + 0x54;
    u8 **tbl = (u8 **)lbl_801F99D0;
    s32 cnt = 0;
    s32 i;
    s32 n;
    LN141220 *node;
    u8 *o;
    s32 idx;
    s32 flags;
    s32 kind;
    f32 scale;
    lbl_801FFEEC = 0;
    lbl_801FFEF0 = 0;
    lbl_801FFEF4 = 0;
    lbl_801FFEF8 = 0;
    for (i = 0; i < 9; i++) {
        tbl[i] = NULL;
    }
    node = lbl_801FFEE4;
    lbl_801FFEE8 = 0;
    scale = lbl_80201B18;
    for (; cnt < 8 && node != NULL; node = node->next) {
        o = node->data;
        if (o == NULL) continue;
        if (*(u16 *)(o + 8) & 0x20) continue;
        flags = *(u16 *)(o + 8) & 0x1C;
        kind = *(u16 *)(o + 8) & 3;
        if (flags == 0) continue;
        if (kind == 0) {
            idx = 8;
            if (tbl[8] != NULL) continue;
        } else {
            idx = lbl_801FFEE8++;
        }
        tbl[idx] = o;
        *(s32 *)(o + 0x4C) = fn_80141E6C(idx);
        cnt = lbl_801FFEE8;
        *(s32 *)(o + 0x90) = 0;
        switch (kind) {
        case 0:
            continue;
        case 1:
            fn_8014206C(o, sp28);
            sp28[0] *= scale;
            sp28[1] *= scale;
            sp28[2] *= scale;
            PSMTXMultVec(vec, sp28, sp28);
            if (*(u16 *)(o + 8) & 4) {
                GXInitLightPos(o + 0x50, sp28[0], sp28[1], sp28[2]);
                GXInitLightAttn(o + 0x50, lbl_80201B10, lbl_80201B0C, lbl_80201B0C, lbl_80201B10, lbl_80201B0C, lbl_80201B0C);
            }
            if (*(u16 *)(o + 8) & 8) {
                GXInitLightPos(o + 0x94, sp28[0], sp28[1], sp28[2]);
            }
            break;
        case 2:
            fn_80140F48(o, vec);
            break;
        case 3:
            fn_80141064(o, vec);
            break;
        }
        if (flags & 0x14) {
            sp24 = *(s32 *)(o + 0x10);
            GXInitLightColor(o + 0x50, p24);
            *(s32 *)(o + 0x14) = *(s32 *)(o + 0x10);
            *(u16 *)(o + 8) |= 0x80;
            switch (*(u16 *)(o + 8) & 3) {
            case 1:
                break;
            case 2:
            case 3:
                lbl_801FFEF4 |= *(s32 *)(o + 0x4C);
                break;
            default:
                fn_801615F4(&lbl_801FF0D0, 0x283, &lbl_801FF0D8);
                break;
            }
            if (*(u16 *)(o + 8) & 4) {
                lbl_801FFEEC |= *(s32 *)(o + 0x4C);
            }
            if (*(u16 *)(o + 8) & 0x10) {
                lbl_801FFEF8 |= *(s32 *)(o + 0x4C);
            }
        } else if (flags & 8) {
            fn_80140DBC(o, vec, *(s32 *)(o + 0x4C));
        }
    }
    idx = fn_80141D80(0x100);
    if (idx >= 0 && idx < 9) {
        o = tbl[idx];
    } else {
        o = NULL;
    }
    if (o == NULL) {
        for (; node != NULL; node = node->next) {
            o = node->data;
            if (o != NULL && !(*(u16 *)(o + 8) & 0x20) && (*(u16 *)(o + 8) & 3) == 0 && (*(u16 *)(o + 8) & 0x14)) {
                idx = 8;
                if (tbl[8] != NULL) break;
                tbl[idx] = o;
                *(s32 *)(o + 0x4C) = fn_80141E6C(idx);
                break;
            }
        }
    }
    n = lbl_801FFEE8;
    for (i = 0; cnt < 8 && i < n; i++) {
        if (i >= 0 && i < 8) {
            o = tbl[i];
        } else {
            o = NULL;
        }
        if (o != NULL && (*(u16 *)(o + 8) & 8) && (*(u16 *)(o + 8) & 0x14)) {
            fn_80140DBC(o, vec, fn_80141E6C(cnt++));
        }
    }
    for (i = 0; i < n; i++) {
        if (i >= 0 && i < 8) {
            o = tbl[i];
        } else {
            o = NULL;
        }
        if (o != NULL) {
            sp34 = *(s32 *)(o + 0x10);
            fn_80140B18(p34, *(f32 *)(o + 0x38));
        }
    }
}

void fn_8014167C(void *arg0) {
    extern LNode14167C *lbl_801FFEE4;
    extern u8 lbl_801A6074[], lbl_801A6080[];
    extern LNode14167C *fn_801579CC(LNode14167C *, void *);
    extern void fn_801417DC(void *);
    LNode14167C **pp;
    LNode14167C *n;
    if (arg0 != 0) {
        for (n = lbl_801FFEE4; n != 0; n = n->next) {
            if ((void *)n->data == arg0) {
                fn_801417DC(arg0);
                break;
            }
        }
        if (arg0 != 0) {
            ((Obj14167C *)arg0)->cnt++;
            if (((Obj14167C *)arg0)->cnt == 0xFFFF) {
                fn_801615F4(lbl_801A6074, 0x5D, lbl_801A6080);
            }
        }
        pp = &lbl_801FFEE4;
        while (*pp != 0) {
            u8 p = prio14167C(arg0);
            if (prio14167C((Obj14167C *)(*pp)->data) > p) {
                break;
            }
            pp = (LNode14167C **)*pp;
        }
        *pp = fn_801579CC(*pp, arg0);
    }
}

void fn_8014179C(void *arg0) {
    LNode14179C *p;
    for (p = arg0; p != 0; p = p->next) {
        fn_8014167C(p);
    }
}

void fn_801417DC(Obj141EDC *arg0) {
    extern LNode14167C *lbl_801FFEE4;
    extern LNode14167C *fn_80157B10(LNode14167C *);
    s32 *p;
    s32 i;
    s32 r;
    u16 v;
    LNode14167C **pp;
    if (arg0 != NULL) {
        for (pp = &lbl_801FFEE4; *pp != NULL; pp = (LNode14167C **)*pp) {
            if ((void *)(*pp)->data == (void *)arg0) {
                p = lbl_801F99D0;
                for (i = 0; i < 9; i++) {
                    if ((void *)arg0 == (void *)p[i]) {
                        p[i] = 0;
                    }
                }
                *pp = fn_80157B10(*pp);
                if (arg0 != NULL) {
                    v = *(u16 *)((u8 *)arg0 + 4);
                    r = ((u16)0xFFFF == v);
                    switch (r) {
                    case 0:
                        *(u16 *)((u8 *)arg0 + 4) = v - 1;
                        r = (v == 0);
                        break;
                    default:
                        break;
                    }
                    if (r != 0 && arg0 != NULL) {
                        (*(void (**)(void *))(*(u8 **)arg0 + 0x30))(arg0);
                        (*(void (**)(void *))(*(u8 **)arg0 + 0x34))(arg0);
                    }
                }
                break;
            }
        }
    }
}

void fn_8014195C(void *arg0) {
    extern LNode14167C *lbl_801FFEE4;
    extern LNode14167C *fn_80157B10(LNode14167C *);
    extern s32 lbl_801FFEE8;
    extern void fn_801417DC(void *);
    int i;
    s32 r;
    register u16 v;
    Obj14167C *obj;
    u16 *cp;
    LNode14179C *p;
    if ((p = arg0) != 0) {
        for (; p != 0; p = p->next) {
            fn_801417DC(p);
        }
    } else {
        for (i = 0; i < 9; i++) {
            lbl_801F99D0[i] = 0;
        }
        lbl_801FFEE8 = 0;
        while (lbl_801FFEE4) {
            if ((obj = (Obj14167C *)lbl_801FFEE4->data) != NULL) {
                cp = &obj->cnt;
                v = *cp;
                r = (v == 0xFFFF);
                switch (r) {
                case 0:
                    *cp = v - 1;
                    r = (v == 0);
                    break;
                default:
                    break;
                }
                if (r != 0) {
                    if (obj != NULL) {
                        (*(void (**)(void *))((u8 *)obj->vt + 0x30))(obj);
                        (*(void (**)(void *))((u8 *)obj->vt + 0x34))(obj);
                    }
                }
            }
            lbl_801FFEE4 = fn_80157B10(lbl_801FFEE4);
        }
    }
}

void fn_80141AB0(void *arg0) {
    extern LNode14167C *lbl_801FFEE4;
    extern LNode14167C *fn_80157B10(LNode14167C *);
    extern s32 lbl_801FFEE8;
    s32 pad[2];
    s32 r;
    register u16 v;
    Obj14167C *obj;
    u16 *cp;
    int i;
    for (i = 0; i < 9; i++) {
        lbl_801F99D0[i] = 0;
    }
    lbl_801FFEE8 = 0;
    while (lbl_801FFEE4) {
        if ((obj = (Obj14167C *)lbl_801FFEE4->data) != NULL) {
            cp = &obj->cnt;
            v = *cp;
            r = (v == 0xFFFF);
            switch (r) {
            case 0:
                *cp = v - 1;
                r = (v == 0);
                break;
            default:
                break;
            }
            if (r != 0) {
                if (obj != NULL) {
                    (*(void (**)(void *))((u8 *)obj->vt + 0x30))(obj);
                    (*(void (**)(void *))((u8 *)obj->vt + 0x34))(obj);
                }
            }
        }
        lbl_801FFEE4 = fn_80157B10(lbl_801FFEE4);
    }
    fn_8014167C(arg0);
}

void fn_80141BF4(void *arg0) {
    extern LNode14167C *lbl_801FFEE4;
    extern LNode14167C *fn_80157B10(LNode14167C *);
    extern s32 lbl_801FFEE8;
    LNode14179C *q;
    s32 pad[2];
    s32 r;
    register u16 v;
    Obj14167C *obj;
    u16 *cp;
    int i;
    for (i = 0; i < 9; i++) {
        lbl_801F99D0[i] = 0;
    }
    lbl_801FFEE8 = 0;
    while (lbl_801FFEE4) {
        if ((obj = (Obj14167C *)lbl_801FFEE4->data) != NULL) {
            cp = &obj->cnt;
            v = *cp;
            r = (v == 0xFFFF);
            switch (r) {
            case 0:
                *cp = v - 1;
                r = (v == 0);
                break;
            default:
                break;
            }
            if (r != 0) {
                if (obj != NULL) {
                    (*(void (**)(void *))((u8 *)obj->vt + 0x30))(obj);
                    (*(void (**)(void *))((u8 *)obj->vt + 0x34))(obj);
                }
            }
        }
        lbl_801FFEE4 = fn_80157B10(lbl_801FFEE4);
    }
    for (q = arg0; q != 0; q = q->next) {
        fn_8014167C(q);
    }
}

void *fn_80141D4C(u32 arg0) {
    extern LNode141D4C *lbl_801FFEE4;
    LNode141D4C *n = lbl_801FFEE4;
    u32 m = arg0 & 3;
    while (n != 0) {
        if (m == (n->data->flags & 3)) {
            return n->data;
        }
        n = n->next;
    }
    return 0;
}

s32 fn_80141D80(s32 arg0) {
    s32 r;
    switch (arg0) {
    case 0x1: r = 0; break;
    case 0x2: r = 1; break;
    case 0x4: r = 2; break;
    case 0x8: r = 3; break;
    case 0x10: r = 4; break;
    case 0x20: r = 5; break;
    case 0x40: r = 6; break;
    case 0x80: r = 7; break;
    case 0x100: r = 8; break;
    default:
        fn_801615F4(&lbl_801FF0D0, 0x487, &lbl_801FF0D8);
        break;
    }
    return r;
}

s32 fn_80141E6C(u32 arg0) {
    switch (arg0) {
    case 0: return 1;
    case 1: return 2;
    case 2: return 4;
    case 3: return 8;
    case 4: return 0x10;
    case 5: return 0x20;
    case 6: return 0x40;
    case 7: return 0x80;
    case 8: return 0x100;
    default: return 0;
    }
}

void fn_80141EDC(void **arg0) {
    void fn_801417DC(void *);
    u16 lim = 0xFFFF;
    void **next;
    void **p = arg0;
    while (p != NULL) {
        u16 *cp;
        u16 v;
        s32 r;
        next = (void **)p[3];
        fn_801417DC(p);
        if (p != NULL) {
            cp = (u16 *)((char *)p + 4);
            v = *cp;
            r = (lim == v);
            switch (r) {
            case 0:
                *cp = v - 1;
                r = (v == 0);
                break;
            default:
                break;
            }
            if (r != 0 && p != NULL) {
                void **vt = (void **)p[0];
                ((void (*)(void *, void *))vt[0x30 / 4])(p, vt);
                vt = (void **)p[0];
                ((void (*)(void *, void *))vt[0x34 / 4])(p, vt);
            }
        }
        p = next;
    }
}

void fn_80141FAC(void *arg0, s32 *arg1) {
    M2C_FIELD(arg0, s32 *, 0x10) = (s32) *arg1;
}

void fn_80141FB8(void *arg0, s32 arg1, f32 farg0) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, f32 *, 0x20) = farg0;
        M2C_FIELD(arg0, s32 *, 0x24) = arg1;
    }
}

void fn_80141FCC(void *arg0, s32 arg1, f32 farg0, f32 farg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, f32 *, 0x2C) = farg0;
        M2C_FIELD(arg0, f32 *, 0x28) = farg1;
        M2C_FIELD(arg0, s32 *, 0x30) = arg1;
    }
}

void fn_80141FE4(void *arg0, s32 arg1) {
    struct S { char pad[0x18]; void *unk18; } *p = arg0;
    extern void fn_80156480(void *, s32);
    extern void *fn_80156CE8();
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801A60CC[];
    extern M2C_UNK lbl_801FF0D0;
    extern M2C_UNK lbl_801FF0E4;
    if (p == NULL) {
        fn_801615F4(&lbl_801FF0D0, 0x54E, &lbl_801FF0E4);
    }
    if (p->unk18 == NULL) {
        p->unk18 = fn_80156CE8();
        if (p->unk18 == NULL) {
            fn_801615F4(&lbl_801FF0D0, 0x551, lbl_801A60CC);
        }
    }
    fn_80156480(p->unk18, arg1);
}

s32 fn_8014206C(void *arg0) {
    extern void fn_80156744();
    if (arg0 != NULL && *(void **)((char *)arg0 + 0x18) != NULL) {
        fn_80156744(*(void **)((char *)arg0 + 0x18));
        return 1;
    }
    return 0;
}

void fn_801420AC(void *arg0, s32 arg1) {
    struct S { char pad[0x1C]; void *unk1C; } *p = arg0;
    extern void fn_80156480(void *, s32);
    extern void *fn_80156CE8();
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801A60DC[];
    extern M2C_UNK lbl_801FF0D0;
    extern M2C_UNK lbl_801FF0E4;
    if (p == NULL) {
        fn_801615F4(&lbl_801FF0D0, 0x572, &lbl_801FF0E4);
    }
    if (p->unk1C == NULL) {
        p->unk1C = fn_80156CE8();
        if (p->unk1C == NULL) {
            fn_801615F4(&lbl_801FF0D0, 0x575, lbl_801A60DC);
        }
    }
    fn_80156480(p->unk1C, arg1);
}

extern void fn_80156744();
s32 fn_80142134(void *arg0) {
    if (arg0 != NULL && *(void **)((char *)arg0 + 0x1C) != NULL) {
        fn_80156744(*(void **)((char *)arg0 + 0x1C));
        return 1;
    }
    return 0;
}

void *fn_80142174(void) {
    extern void *fn_8015B08C();
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern char lbl_801A5FF8[];
    extern M2C_UNK lbl_801FF0D0;
    extern M2C_UNK lbl_801FF0EC;
    extern char *lbl_801FFEE0;
    void *var_r31;

    var_r31 = fn_8015B08C(lbl_801FFEE0 ? lbl_801FFEE0 : lbl_801A5FF8);
    if (var_r31 == NULL) {
        fn_801615F4(&lbl_801FF0D0, 0x5BB, &lbl_801FF0EC);
    }
    return var_r31;
}

s32 fn_801421D0(void *arg0) {
    if (arg0 != NULL) {
        return M2C_FIELD(arg0, s32 *, 0x18);
    }
    return 0;
}

s32 fn_801421E8(void *arg0) {
    if (arg0 != NULL) {
        return M2C_FIELD(arg0, s32 *, 0x1C);
    }
    return 0;
}

s32 fn_80142200(Dst142200 *self, Src142200 *src) {
    extern char lbl_801A6110[];
    extern M2C_UNK lbl_801FF0D0;
    extern M2C_UNK lbl_801FF0F0;
    extern void *fn_801563E8(s32);
    extern void fn_8016164C(void *, s32, void *);
    extern void OSReport(const char *, ...);
    register f32 *s;
    RcObj142200 *n;
    f32 a, b, c, d, e, f;
    s32 w;
    u16 fl, fm;
    self->i10 = src->i0C;
    fl = src->flags;
    if (self != NULL) {
        self->flags |= fl;
    }
    fm = src->flags;
    switch (fm & 3) {
    case 0:
        break;
    case 1:
        n = fn_801563E8(src->i10);
        REL_SET2(self, objA, n);
        break;
    case 2:
        n = fn_801563E8(src->i10);
        REL_SET2(self, objA, n);
        if (src->flagsA & 1) {
            if (self != NULL) {
                self->flags |= 0x40;
            }
            s = src->vals;
            f = s[5]; e = s[4]; d = s[3];
            if (self != NULL) {
                self->f2C = d;
                self->f30 = e;
                self->f34 = f;
            }
        } else {
            s = src->vals;
            w = ((s32 *)s)[2]; b = s[1]; a = s[0];
            if (self != NULL) {
                self->f28 = a;
                self->f2C = b;
                *(s32 *)&self->f30 = w;
            }
        }
        break;
    case 3:
        n = fn_801563E8(src->i10);
        REL_SET2(self, objA, n);
        n = fn_801563E8(src->i14);
        REL_SET2(self, objB, n);
        if (src->flagsA != 0) {
            if (self != NULL) {
                self->flags |= 0x40;
            }
            s = src->vals;
            f = s[5]; e = s[4]; d = s[3]; c = s[2]; b = s[1]; a = s[0];
            if (self != NULL) {
                self->f20 = a;
                self->f24 = b;
                self->f28 = c;
            }
            if (self != NULL) {
                self->f2C = d;
                self->f30 = e;
                self->f34 = f;
            }
        } else {
            s = src->vals;
            w = ((s32 *)s)[4]; a = s[2]; b = s[3];
            if (self != NULL) {
                self->f28 = a;
                self->f2C = b;
                *(s32 *)&self->f30 = w;
            }
            s = src->vals;
            w = ((s32 *)s)[1]; a = s[0];
            if (self != NULL) {
                self->f20 = a;
                *(s32 *)&self->f24 = w;
            }
        }
        break;
    default:
        OSReport(lbl_801A6110);
        fn_8016164C(&lbl_801FF0D0, 0x63F, &lbl_801FF0F0);
        break;
    }
    return 0;
}

void *fn_80142634(void **arg0) {
    extern u32 fn_8015B148();
    extern void **fn_8015B08C();
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern char lbl_801A5FF8[];
    extern char *lbl_801FFEE0;
    extern M2C_UNK lbl_801FF0D0;
    extern M2C_UNK lbl_801FF0EC;
    extern M2C_UNK lbl_801FF0F4;
    void *head;
    void **tail = &head;
    void **var_r31;
    s32 pad[2];

    while (arg0 != NULL) {
        if ((*arg0 == NULL) || (fn_8015B148(*arg0) == 0U)) {
            var_r31 = fn_8015B08C(lbl_801FFEE0 ? lbl_801FFEE0 : lbl_801A5FF8);
            if (var_r31 == NULL) {
                fn_801615F4(&lbl_801FF0D0, 0x5BB, &lbl_801FF0EC);
            }
            *tail = var_r31;
        } else {
            *tail = fn_8015B08C();
            if (*tail == NULL) {
                fn_801615F4(&lbl_801FF0D0, 0x661, &lbl_801FF0F4);
            }
        }
        ((void (*)(void *, void *))(*(void ***)*tail)[0x3C / 4])(*tail, arg0);
        arg0 = (void **)arg0[1];
        tail = (void **)((char *)*tail + 0xC);
    }
    *tail = NULL;
    return head;
}

void fn_80142730(char *a, char *b) {
    void *fn_8013F7BC(void *);
    void fn_8013F8EC();
    void fn_80156108(void *, void *);
    char *p;
    char *q;
    if (a == NULL) {
        return;
    }
    for (p = a, q = b; p != NULL; p = p ? *(char **)(p + 0xC) : NULL, q = q ? *(char **)q : NULL) {
        if (p != NULL && q != NULL) {
            if (*(void **)(p + 0x48) != NULL) {
                fn_8013F8EC(*(void **)(p + 0x48));
            }
            *(void **)(p + 0x48) = fn_8013F7BC(*(void **)(q + 4));
            fn_80156108(p != NULL ? *(void **)(p + 0x18) : NULL, *(void **)(q + 8));
            fn_80156108(p != NULL ? *(void **)(p + 0x1C) : NULL, *(void **)(q + 0xC));
        }
    }
}

void fn_8014280C(void *arg0) {
    extern M2C_UNK fn_8013F8EC(s32);
    extern char lbl_801A5FF8[];
    char *self = (char *)arg0;
    void **obj;
    s32 pad[2];
    fn_8013F8EC(*(s32 *)(self + 0x48));
    obj = self != NULL ? *(void ***)(self + 0x18) : NULL;
    if (obj != NULL) {
        int r;
        u16 v = *(u16 *)((u8 *)obj + 4);
        r = ((u16)0xFFFF == v);
        switch (r) {
        case 0:
            *(u16 *)((u8 *)obj + 4) = v - 1;
            r = (v == 0);
            break;
        default:
            break;
        }
        if (r != 0 && obj != NULL) {
            (*(void (**)(void *))((u8 *)obj[0] + 0x30))(obj);
            (*(void (**)(void *))((u8 *)obj[0] + 0x34))(obj);
        }
    }
    obj = self != NULL ? *(void ***)(self + 0x1C) : NULL;
    if (obj != NULL) {
        int r;
        u16 v = *(u16 *)((u8 *)obj + 4);
        r = ((u16)0xFFFF == v);
        switch (r) {
        case 0:
            *(u16 *)((u8 *)obj + 4) = v - 1;
            r = (v == 0);
            break;
        default:
            break;
        }
        if (r != 0 && obj != NULL) {
            (*(void (**)(void *))((u8 *)obj[0] + 0x30))(obj);
            (*(void (**)(void *))((u8 *)obj[0] + 0x34))(obj);
        }
    }
    (*(void (**)(void *))(*(char **)(lbl_801A5FF8 + 0x14) + 0x30))(self);
}

extern char lbl_801A5FF8[];
extern u32 lbl_801FFEE0;
extern u32 lbl_801FFEE4;
void fn_80142980(void *);
void fn_80142980(void *self) {
    if ((u32)self == lbl_801FFEE0) {
        lbl_801FFEE0 = 0;
    }
    if ((u32)self == (u32)lbl_801A5FF8) {
        lbl_801FFEE4 = 0;
    }
    (*(void (**)(void *))(*(char **)(lbl_801A5FF8 + 0x14) + 0x38))(self);
}

void fn_801429E0(void) {
    extern char lbl_801A5FF8[];
    extern char lbl_801A71B0[];
    void fn_8015A960(void *, void *, void *, void *, int, int);
    void fn_8014280C(void *);
    void fn_80142980(void *);
    void fn_80142200(void *);
    void fn_801407E0(void *);
    fn_8015A960(lbl_801A5FF8, lbl_801A71B0, lbl_801A5FF8 + 0x13C, lbl_801A5FF8 + 0x154, 0x44, 0xD4);
    *(void **)(lbl_801A5FF8 + 0x30) = fn_8014280C;
    *(void **)(lbl_801A5FF8 + 0x38) = fn_80142980;
    *(void **)(lbl_801A5FF8 + 0x3C) = fn_80142200;
    *(void **)(lbl_801A5FF8 + 0x40) = fn_801407E0;
}

void fn_80142A5C(void *obj, u32 cmd, f32 *val) {
    f32 v[3];
    void *o = obj;
    f32 *p = val;
    if (o != NULL) {
        switch (cmd) {
        case 1:
            fn_801437A8(o, (s32)v);
            v[0] = *p;
            fn_80143814(o, (s32)v);
            break;
        case 2:
            fn_801437A8(o, (s32)v);
            v[1] = *p;
            fn_80143814(o, (s32)v);
            break;
        case 3:
            fn_801437A8(o, (s32)v);
            v[2] = *p;
            fn_80143814(o, (s32)v);
            break;
        case 5:
            fn_801436D0(o, (s32)v);
            v[0] = *p;
            fn_8014373C(o, (s32)v);
            break;
        case 6:
            fn_801436D0(o, (s32)v);
            v[0] = *p;
            fn_8014373C(o, (s32)v);
            break;
        case 7:
            fn_801436D0(o, (s32)v);
            v[0] = *p;
            fn_8014373C(o, (s32)v);
            break;
        case 9:
            fn_80144888(o, *p);
            break;
        case 10:
            fn_80144C2C(o, *p);
            break;
        case 11:
            fn_80144EEC(o, *p);
            break;
        case 12:
            fn_80144F14(o, *p);
            break;
        }
    }
}
