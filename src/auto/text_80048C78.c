/* 0x80048C78-0x8004A0F4. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern u8 lbl_80200009;

#define F48C78(p, o) (*(f32 *)((u8 *)(p) + (o)))

#define W48C78(p, o) (*(s32 *)((u8 *)(p) + (o)))

#define P48C78(p, o) (*(u8 **)((u8 *)(p) + (o)))

extern f32 PSVECMag(void *);
extern u32 HSD_Rand();
extern f32 PSVECMag(void *);
extern s32 fn_80048C78(void *, void *, s32);
extern f32 PSVECMag(void *);
extern f32 PSVECMag(void *);
typedef struct LstHead { s32 pad0; s32 pad4; struct LstNode *list; struct LstEnt *res; s32 cnt; } LstHead;
typedef struct LstNode { struct LstEnt *ent; s32 pad4; struct LstNode *next; } LstNode;
typedef struct LstEnt { s32 pad0[3]; struct LstEnt *chain; s32 pad10[8]; s32 flags; } LstEnt;
typedef struct F7NodeA { s32 unk0; struct F7NodeA *prev; struct F7NodeA *next; s32 unkC; f32 f10, f14, f18, f1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; } F7NodeA;
typedef struct F7ListA { s32 unk0; s32 unk4; F7NodeA *tail; s32 unkC; s32 unk10; s32 count; } F7ListA;
s32 fn_800083E8(s32 n);
s32 fn_8008F5E8(s32, s32, s32, s32);
extern char lbl_801AA480[];
extern s32 GObj_Create(s32, s32, s32);
extern void fn_801631CC(s32, s32, s32);
extern void GObj_SetupGXLink(s32, void *, s32, s32);
s32 *fn_80007F88(s32, void *, s32);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA1F8[];
extern f32 lbl_802008A0;
typedef struct { s32 pad[3]; s32 n; s32 pad2[3]; struct { u8 pad[0x38]; char *objs; } *g; } St49834;
extern void HSD_JObjSetFlags(void *, int);
extern void HSD_JObjClearFlags(void *, int);
extern void PSMTXCopy(void *, void *);
typedef struct EVt { u8 pad[0x40]; void *f40; } EVt;
typedef struct EObj { EVt *vt; u8 pad4[0x10]; u32 f14; void *f18; u8 pad1C[0x68]; void *f84; } EObj;
typedef struct ESlot { u32 flags; u8 pad4[0xA4]; EObj *obj; void *link; } ESlot;
typedef struct EOwner { u32 flags; u8 pad4[0x2C]; void *f30; s32 count; ESlot *slots; } EOwner;
void fn_80006D40(f32 *v, f32 *w, f32 k);
s32 *fn_80007F88(s32 arg0, void *arg1, s32 arg2);
s32 fn_800083E8(s32 arg0);
s32 fn_80008544(s32 arg0, s32 arg1, s32 arg2);
void fn_800085D0();
void *fn_80008628(u32 arg0);

struct EOwner;
s32 *fn_80010700(s32 *arg0, s32 arg1);
void fn_80011750(EOwner *p);
extern void PSMTXCopy(void *dst, void *src);
void fn_80012E54(void *arg0, u32 arg1);
void fn_80012F8C(void *arg0, void *arg1);
void fn_8001708C(s32 a0, s32 arg1);
void fn_8001729C(F7NodeA *a, F7ListA *b);
void fn_800172F4(F7NodeA *a, F7ListA *b);
f32 fn_80017730(LstHead *arg0);
void *fn_80017C74(char *arg0, s32 arg1, s32 arg2, s32 arg3, LstHead *arg4);
extern s32 fn_800083E8(s32);
extern f32 PSVECMag(void *);
extern u32 HSD_Rand();
extern u32 HSD_Rand();
f32 PSVECMag(void *);
void fn_80047078(s32 arg0);
void fn_80047678(void *arg0, s32 arg1);
extern s32 fn_800492D4(char *, u32);
extern s32 fn_800492D4(char*,u32);
s32 fn_80048C78(void *a0, void *a1, s32 arg2) {
    u8 *arg0 = a0;
    u8 *arg1 = a1;
    u8 *o;
    u8 *h;
    u8 *owner;
    u8 *obj;
    u8 *e;
    u8 *t;
    s32 i;
    s32 idx;
    f32 len;
    f32 v[3];
    f32 b[3];
    u8 *tmp;
    u8 *p28;
    u8 *p26;
    u8 *sl;
    s32 off;

    tmp = P48C78(arg0, 0x28 + *(s16 *)(arg1 + 0x16) * 4);
    if (tmp == NULL) {
        return 0;
    }
    o = (u8 *)fn_80010700((s32 *)tmp, -1);
    if (o == NULL) {
        return 0;
    }
    W48C78(arg0, 0x60) = W48C78(arg0, 0x60) + 1;
    h = (u8 *)fn_80007F88(6, fn_800492D4, 0xD68);
    if (h == NULL) {
        return 0;
    }
    W48C78(o, 0) |= 0x20000;
    W48C78(o, 0) |= 0x20;
    if (W48C78(o, 0x2C) == 0) {
        W48C78(o, 0x2C) = GObj_Create(0x8000, 0x1E, 0x80);
        fn_801631CC(W48C78(o, 0x2C), lbl_80200009, W48C78(o, 0x30));
        GObj_SetupGXLink(W48C78(o, 0x2C), (void *)fn_80012E54, 0x14, 0x80);
        fn_80012F8C((void *)W48C78(o, 0x2C), o);
    }
    W48C78(h, 0) = 0;
    W48C78(h, 4) = 0;
    W48C78(h, 0x14) = 0;
    W48C78(h, 0x10) = 0x258;
    P48C78(h, 0x18) = arg0;
    P48C78(h, 0x1c) = o;
    W48C78(h, 8) = W48C78(arg1, 0);
    P48C78(h, 0x20) = arg1;
    owner = P48C78(arg0, 0x18);
    if (W48C78(arg1, 0) & 0x10) {
        owner = P48C78(arg0, 0x20);
    }
    idx = *(s16 *)(arg1 + 0xC);
    HSD_JObjClearFlagsAll(P48C78(P48C78(h, 0x1c), 0x30), 0x10);
    W48C78(h, 0xC) = W48C78(P48C78(h, 0x1c), 0x34);
    fn_8001729C((void *)(h + 0x24), (void *)(lbl_801AA480 + 0x18));
    fn_800172F4((void *)(h + 0x24), (void *)(lbl_801AA480 + 0x18));
    W48C78(h, 0x54) = 0x2004;
    W48C78(h, 0x58) = 0x20;
    P48C78(h, 0x60) = h + 0x64;
    fn_8001708C((s32)(h + 0x24), 2);
    t = P48C78(P48C78(owner, 0x38) + idx * 0xB4, 0xA8) + 0x44;
    b[0] = F48C78(t, 0xC);
    b[1] = F48C78(t, 0x1C);
    b[2] = F48C78(t, 0x2C);
    PSMTXCopy(P48C78(P48C78(owner, 0x38) + idx * 0xB4, 0xA8) + 0x44, P48C78(P48C78(h, 0x1c), 0x38) + 0x74);
    W48C78(P48C78(P48C78(h, 0x1c), 0x38), 0) |= 0x1e0;
    fn_80011750((void *)P48C78(h, 0x1c));
    p28 = h;
    p26 = h;
    sl = P48C78(h, 0x60);
    off = 0xB4;
    for (i = 1; i < W48C78(h, 0xC); i++, p26 += 0xC, p28 += 4, sl += 0x40, off += 0xB4) {
        e = P48C78(P48C78(h, 0x1c), 0x38) + off;
        obj = P48C78(e, 0xA8);
        if (obj != NULL) {
            HSD_JObjClearFlags(obj, 0x10);
            W48C78(e, 0) |= 4;
            F48C78(e, 4) = 0.0f;
            F48C78(e, 8) = 0.0f;
            F48C78(e, 0xC) = 0.0f;
            F48C78(e, 0x34) = 0.0f;
            F48C78(e, 0x38) = 0.0f;
            F48C78(e, 0x3C) = 0.0f;
            W48C78(p28, 0x868) = 0;
            W48C78(sl, 0) = 4;
            W48C78(sl, 0) |= 0x800;
            if (obj + 0x44 != NULL) {
                P48C78(sl, 4) = obj + 0x44;
                F48C78(sl, 0x20) = 0.0f;
                F48C78(sl, 0x24) = 0.0f;
                F48C78(sl, 0x28) = 0.0f;
                F48C78(sl, 0x2C) = 1.0f;
            }
            v[0] = F48C78(obj, 0x50) - b[0];
            v[1] = F48C78(obj, 0x60) - b[1];
            v[2] = F48C78(obj, 0x70) - b[2];
            len = PSVECMag(v);
            F48C78(p26, 0xbe8) = 0.0f;
            F48C78(p26, 0xbec) = 0.0f;
            F48C78(p26, 0xbf0) = 0.0f;
            if (len > 1.0) {
                len = 1.0f;
            }
            if (arg2 == 3) {
                F48C78(p26, 0xbe8) = -(f32)(0.1 + (s32)HSD_Rand() / 32767.0);
                F48C78(p26, 0xbec) = -(0.2 * len + (f32)(0.3 + (0.4 * (s32)HSD_Rand()) / 32767.0));
                F48C78(p26, 0xbf0) = -(0.5 * len + (f32)(0.6 + (0.7 * (s32)HSD_Rand()) / 32767.0));
            } else if (arg2 < 3 && arg2 >= 0) {
                F48C78(p26, 0xbe8) = -(f32)(0.8 + (0.9 * (s32)HSD_Rand()) / 32767.0);
                F48C78(p26, 0xbec) = -(1.1 * len + (f32)(1.2 + (1.3 * (s32)HSD_Rand()) / 32767.0));
                F48C78(p26, 0xbf0) = -(1.4 * len + (f32)(1.5 + (1.6 * (s32)HSD_Rand()) / 32767.0));
            }
            F48C78(p28, 0x8e8) = -(1.7 * (1.8 - len) + 1.9);
            F48C78(p28, 0x968) = 0.5f + (0.25f * (s32)HSD_Rand()) / 32767.0f;
            F48C78(p28, 0x9e8) = 0.5f + (0.25f * (s32)HSD_Rand()) / 32767.0f;
            if (HSD_Rand() & 1) {
                F48C78(p28, 0x968) = -F48C78(p28, 0x968);
            }
            if (HSD_Rand() & 1) {
                F48C78(p28, 0x9e8) = -F48C78(p28, 0x9e8);
            }
            W48C78(e, 0) |= 0x1c0;
        }
    }
    fn_80011750((void *)P48C78(h, 0x1c));
    return 0;
}

static inline u32 isLandingHit(u32 flags) {
    return !(flags & 0x4000) && (flags & 0x8000);
}

static inline void normalizeVec(f32 *dst, f32 *src) {
    f32 len = PSVECMag(src);
    if (0.0f != len) {
        f32 scale = 1.0f / len;
        dst[0] = src[0] * scale;
        dst[1] = src[1] * scale;
        dst[2] = src[2] * scale;
    }
}

s32 fn_800492D4(char *arg0, u32 arg1) {
    extern f32 lbl_80200950, lbl_80200954, lbl_80200958, lbl_8020095C, lbl_80200960, lbl_80200964, lbl_80200968;
    extern u32 lbl_8019A858[];
    extern void HSD_JObjClearFlags(void *, s32);
    extern void HSD_JObjSetFlags(void *, s32);
    extern void HSD_JObjSetFlagsAll(void *, s32);
    extern void *fn_80017C74(char *, s32, s32, s32, LstHead *);
    extern f32 fn_80017730(LstHead *);
    extern void PSMTXInverse(void *, void *);
    extern void PSMTXMultVecSR(void *, f32 *, f32 *);
    extern f32 PSVECMag(void *);
    extern void fn_80006D40(f32 *, f32 *, f32);
    extern void fn_80047678(s32, s32);
    extern void fn_80047078(s32);
    extern void *fn_8016BC70(s32, s32, s32);
    extern void psSetUserFunc(s32, u32);
    extern void fn_80008544(s32, s32, s32);
    extern void fn_800085D0(void *);
    extern void fn_80011750(void *);
    char *lst;
    char *vec;
    s32 sp28[12];
    f32 v[3];
    f32 w[3];
    s32 pad[2];
    char *ent;
    char *first;
    s32 i;
    s32 j;
    char *obj;
    s32 flags;
    s32 *rec;
    s32 n;
    s32 state;
    if (arg1 != 0) {
        if (arg1 & 1) {
            *(s32 *)arg0 = 0xF0;
            return 1;
        }
        if ((arg1 & 0x800) && *(s32 *)(lbl_801A8D78 + 0x58) == 0x3E9) {
            *(s32 *)arg0 = 0xF0;
            return 1;
        }
        return 0;
    }
    state = *(s32 *)arg0;
    switch (state) {
    case 0:
        *(s32 *)arg0 = state + 1;
    case 1:
        if (lbl_801AA1F8[0] == 0) {
            *(s32 *)(arg0 + 0x10) -= 1;
            if (*(s32 *)(arg0 + 0x10) <= 0) {
                *(s32 *)arg0 = 0xF0;
            }
            j = 0;
            first = *(char **)(*(char **)(arg0 + 0x1C) + 0x38);
            first = *(char **)(first + 0xA8);
            if (first != NULL) {
                f32 f31 = lbl_80200964;
                f32 f64 = lbl_80200960;
                f32 f9 = lbl_8020095C;
                f32 f58 = lbl_80200958;
                f32 f0 = lbl_80200950;
                f32 fz = lbl_802008A0;
                f32 f68 = lbl_80200968;
                char *base = (char *)lbl_801AA480;
                char *g = (char *)lbl_801A8D78;
                u32 *tbl = lbl_8019A858;
                lst = base + 0x18;
                vec = g + 0xF60;
                for (i = 1; i < *(s32 *)(arg0 + 0xC); i++) {
                    flags = 0;
                    ent = *(char **)(arg0 + 0x1C);
                    ent = *(char **)(ent + 0x38) + i * 0xB4;
                    obj = *(char **)(ent + 0xA8);
                    if (obj != NULL) {
                        HSD_JObjClearFlags(obj, 0x10);
                        if (*(s32 *)(arg0 + 0x14) > 2 && fn_80017C74(arg0 + 0x24, j, 4, 0, (LstHead *)lst) != NULL) {
                            char *p;
                            for (p = *(char **)(base + 0x24); p != NULL; p = *(char **)(p + 0xC)) {
                                n = *(s32 *)(p + 0x34);
                                rec = *(s32 **)(p + 0x3C);
                                while (n > 0) {
                                    if ((rec[0] & 3) == 0 && fz != *(f32 *)((char *)rec + 0x1C)) {
                                        flags |= rec[0] & 0xF000;
                                    }
                                    rec += 0x10;
                                    n--;
                                }
                            }
                            if (!(flags & 0x4000) && (flags & 0x8000)) {
                                if (*(s32 *)(arg0 + j * 4 + 0x868) != 0x3E8) {
                                    char *e;
                                    *(s32 *)(arg0 + j * 4 + 0x868) = 0x3E8;
                                    e = fn_8016BC70(0, 0, 0xE);
                                    *(f32 *)(e + 0x24) = *(f32 *)(obj + 0x50);
                                    *(f32 *)(e + 0x28) = *(f32 *)(obj + 0x60);
                                    *(f32 *)(e + 0x2C) = *(f32 *)(obj + 0x70);
                                    *(f32 *)(e + 8) = f9;
                                    psSetUserFunc((s32)e, tbl[1]);
                                    *(s32 *)(g + 0x54) = 0;
                                    *(s32 *)(g + 0x58) = 0x16;
                                    *(char **)(g + 0x864) = obj + 0x44;
                                    *(s32 *)(g + 0x64) = 3;
                                    *(f32 *)(g + 0x468) = f64;
                                    fn_80008544(0x10, 0x800, 1);
                                    if (j == 1 || j == 4) {
                                        fn_80047078(5);
                                    }
                                }
                            } else {
                                fn_80017730((LstHead *)lst);
                                PSMTXInverse(first + 0x44, sp28);
                                {
                                    f32 len = PSVECMag(vec);
                                    if (fz != len) {
                                        f32 r = f0 / len;
                                        v[0] = *(f32 *)(vec) * r;
                                        v[1] = *(f32 *)(vec + 4) * r;
                                        v[2] = *(f32 *)(vec + 8) * r;
                                    }
                                }
                                PSMTXMultVecSR(sp28, (f32 *)vec, w);
                                PSMTXMultVecSR(sp28, v, v);
                                fn_80006D40((f32 *)(arg0 + j * 12 + 0xBE8), v, lbl_80200954);
                                *(f32 *)(ent + 4) += w[0];
                                *(f32 *)(ent + 8) += w[1];
                                *(f32 *)(ent + 0xC) += w[2];
                                if (v[1] > f58) {
                                    if ((j == 1 || j == 4) && *(s32 *)(arg0 + j * 4 + 0x868) < 4) {
                                        fn_80047678(*(s32 *)(arg0 + 0x20), 3);
                                    }
                                    *(s32 *)(arg0 + j * 4 + 0x868) += 1;
                                }
                                *(f32 *)(arg0 + j * 4 + 0x968) = -*(f32 *)(arg0 + j * 4 + 0x968);
                                *(f32 *)(arg0 + j * 4 + 0x9E8) = -*(f32 *)(arg0 + j * 4 + 0x9E8);
                            }
                        }
                        n = *(s32 *)(arg0 + j * 4 + 0x868);
                        if (n > 4) {
                            if (n >= 8) {
                                HSD_JObjSetFlags(obj, 0x10);
                                if (*(s32 *)(arg0 + 0x10) > 0x3C) {
                                    *(s32 *)(arg0 + 0x10) = 0x3C;
                                }
                            } else if (*(s32 *)(arg0 + 0x14) & 1) {
                                HSD_JObjSetFlags(obj, 0x10);
                            }
                        }
                        if (*(s32 *)(arg0 + j * 4 + 0x868) < 0x3E8) {
                            f32 *vel = (f32 *)(arg0 + j * 12 + 0xBE8);
                            *(f32 *)(ent + 0x34) = f31 * *(f32 *)(arg0 + j * 4 + 0x968) + *(f32 *)(ent + 0x34);
                            *(f32 *)(ent + 0x3C) = f31 * *(f32 *)(arg0 + j * 4 + 0x9E8) + *(f32 *)(ent + 0x3C);
                            vel[1] += *(f32 *)(arg0 + j * 4 + 0x8E8);
                            *(f32 *)(ent + 4) += vel[0];
                            *(f32 *)(ent + 8) += vel[1];
                            *(f32 *)(ent + 0xC) += vel[2];
                            vel[0] *= f68;
                            vel[1] *= f68;
                            vel[2] *= f68;
                            *(u32 *)ent |= 0x1C0;
                        }
                        j++;
                    }
                }
                *(s32 *)(arg0 + 0x14) += 1;
            }
        }
        fn_80011750(*(void **)(arg0 + 0x1C));
        break;
    case 0xF0:
        if (*(char **)(arg0 + 0x1C) != NULL) {
            HSD_JObjSetFlagsAll(*(void **)(*(char **)(arg0 + 0x1C) + 0x30), 0x10);
            *(u32 *)*(char **)(arg0 + 0x1C) &= 0xFFFDFFFF;
        }
        *(s32 *)(arg0) = 0xF1;
    case 0xF1:
        *(s32 *)(*(char **)(arg0 + 0x18) + 0x60) -= 1;
        fn_800085D0(arg0);
        break;
    }
    return 0;
}

extern f32 lbl_802008A0;
s32 fn_80049834(St49834 *arg0, s32 arg1) {
    s32 i;
    f32 z = lbl_802008A0;
    for (i = 1; i < arg0->n; i++) {
        char *p = arg0->g->objs + i * 0xB4;
        void *q = *(void **)(p + 0xA8);
        if (q != NULL) {
            if (arg1 != 0) {
                HSD_JObjSetFlags(q, 0x10);
            } else {
                HSD_JObjClearFlags(q, 0x10);
            }
            *(f32 *)(p + 4) = z;
            *(f32 *)(p + 8) = z;
            *(f32 *)(p + 0xC) = z;
            *(f32 *)(p + 0x34) = z;
            *(f32 *)(p + 0x38) = z;
            *(f32 *)(p + 0x3C) = z;
            *(u32 *)p |= 0x1C0;
        }
    }
    return 0;
}

typedef struct {
    f32 x, y, z;
} Vec498EC;
typedef struct {
    u32 flags;
    u8 *mtx;
    u8 pad8[0x18];
    f32 x, y, z, w;
    u8 pad30[0x10];
} Entry498EC;
typedef struct {
    u32 flags;
    Vec498EC pos;
    u8 pad10[0x24];
    Vec498EC rot;
    u8 pad40[0x68];
    u8 *bone;
    u8 padAC[8];
} Part498EC;
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 num;
    s32 unk10;
    s32 unk14;
    char *unk18;
    s32 *model;
    s32 unk20;
    u8 node[0x30];
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    Entry498EC *entries;
    Entry498EC entryBuf[32];
    s32 unk864;
    s32 unk868[32];
    f32 unk8E8[32];
    f32 unk968[32];
    f32 unk9E8[32];
    Vec498EC unkA68[32];
    Vec498EC unkBE8[32];
} Fx498EC;
extern s32 fn_80049C80(u8 *arg0, u32 arg1);
s32 fn_800498EC(char *arg0, s32 *arg1, f32 *arg2) {
    Fx498EC *work;
    s32 i;
    s32 n;
    void *t = fn_80008628((u32)fn_80049C80);

    if (t != NULL) {
        **(s32 **)((char *)t + 0x18) &= ~0x100;
        *(s32 *)((char *)t + 0x10) = 0x1E0;
        return -1;
    }
    work = (Fx498EC *)fn_80007F88(6, (void *)fn_80049C80, 0xD68);
    if (work == NULL) {
        return 0;
    }
    n = 0;
    work->unk0 = 0;
    work->unk4 = 1;
    work->unk14 = 0;
    work->unk10 = 0x1E0;
    work->unk18 = arg0;
    work->model = arg1;
    *arg1 |= 0x20;
    work->num = *(s32 *)((char *)work->model + 0x34);
    fn_8001729C((F7NodeA *)work->node, (F7ListA *)(lbl_801AA480 + 0x18));
    fn_800172F4((F7NodeA *)work->node, (F7ListA *)(lbl_801AA480 + 0x18));
    work->unk54 = 0x2004;
    work->unk58 = 0x20;
    work->entries = work->entryBuf;
    fn_8001708C((s32)work->node, 2);
    fn_80049834((void *)work, 0);
    fn_80011750((void *)work->model);
    for (i = 1; i < work->num; i++) {
        Part498EC *part = (Part498EC *)(*(char **)((char *)work->model + 0x38) + i * 0xB4);
        u8 *bone = part->bone;
        if (bone != NULL) {
            Entry498EC *entry;
            Vec498EC v;
            f32 len;

            part->flags |= 4;
            work->unk868[n] = 0;
            entry = &work->entries[n];
            entry->flags = 4;
            entry->flags |= 0x800;
            if (bone + 0x44 != 0) {
                entry->mtx = bone + 0x44;
            }
            entry->x = 0.0f;
            entry->y = 0.0f;
            entry->z = 0.0f;
            entry->w = 2.0f;
            v.x = *(f32 *)(bone + 0x50);
            v.y = *(f32 *)(bone + 0x60);
            v.z = *(f32 *)(bone + 0x70);
            v.x -= arg2[0];
            v.y -= arg2[1];
            v.z -= arg2[2];
            v.y = 0.0f;
            len = PSVECMag((f32 *)&v);
            v.x *= 0.01f;
            v.y *= 0.01f;
            v.z *= 0.01f;
            work->unkBE8[n].x = v.x;
            work->unkBE8[n].y = v.y;
            work->unkBE8[n].z = v.z;
            if (len > 40.0) {
                len = 40.0f;
            }
            work->unkBE8[n].y = 0.0125 * len;
            work->unk8E8[n] = -0.1f;
            part->pos.x = 0.0f;
            part->pos.y = 0.0f;
            part->pos.z = 0.0f;
            part->rot.x = 0.0f;
            part->rot.y = 0.0f;
            part->rot.z = 0.0f;
            work->unk968[n] = 0.1f + (1.9f * (f32)(s32)HSD_Rand()) / 65536.0f;
            work->unk9E8[n] = 0.1f + (1.9f * (f32)(s32)HSD_Rand()) / 65536.0f;
            if (HSD_Rand() & 1) {
                work->unk968[n] = -work->unk968[n];
            }
            if (HSD_Rand() & 1) {
                work->unk9E8[n] = -work->unk9E8[n];
            }
            part->flags |= 0x1C0;
            n++;
        }
    }
    fn_80011750((void *)work->model);
    return 0;
}

extern f32 lbl_80200950;
extern f32 lbl_80200964;
extern f32 lbl_8020098C;
extern f32 lbl_80200990;
extern f32 lbl_80200994;
s32 fn_80049C80(u8 *arg0, u32 arg1) {
    f32 c0, c1, c2;
    u8 *p, *q;
    u8 *ent;
    u8 *lst;
    u8 *pos;
    s32 i, any, idx;
    if (arg1 != 0) {
        if (arg1 & 1) {
            *(s32 *)arg0 = 0xF0;
            return 1;
        }
        if ((arg1 & 0x800) && *(s32 *)(lbl_801A8D78 + 0x58) == 0x3E9) {
            fn_80049834((void *)arg0, 0);
            fn_80011750(*(void **)(arg0 + 0x1C));
            *(s32 *)arg0 = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (*(s32 *)arg0) {
    case 0:
        *(s32 *)arg0 = *(s32 *)arg0 + 1;
        *(s32 *)(arg0 + 0x14) = 0;
    case 1:
        if (lbl_801AA1F8[0] == 0) {
            *(s32 *)(arg0 + 0x10) = *(s32 *)(arg0 + 0x10) - 1;
            if (*(s32 *)(arg0 + 0x10) <= 0) {
                fn_80049834((void *)arg0, 1);
                fn_80011750(*(void **)(arg0 + 0x1C));
                **(u32 **)(arg0 + 0x18) |= 0x100;
                *(s32 *)arg0 = 0xF0;
                break;
            }
            if (**(u32 **)(arg0 + 0x18) & 0x10) {
                *(s32 *)(lbl_801A8D78 + 0x60) = 9;
                *(f32 *)(lbl_801A8D78 + 0x460) = lbl_8020098C;
                fn_800083E8(0x400);
            }
            c0 = lbl_80200964;
            c1 = lbl_80200994;
            c2 = lbl_80200990;
            p = arg0;
            q = arg0;
            lst = (u8 *)lbl_801AA480 + 0x18;
            pos = lbl_801A8D78 + 0xF60;
            any = 0;
            idx = 0;
            for (i = 1; i < *(s32 *)(arg0 + 0xC); i++) {
                u32 h;
                ent = *(u8 **)(*(u8 **)(arg0 + 0x1C) + 0x38) + i * 0xB4;
                h = *(u32 *)(ent + 0xA8);
                if (h != 0) {
                    HSD_JObjClearFlags((void *)h, 0x10);
                    if (**(u32 **)(arg0 + 0x18) & 0x10) {
                        if (*(s32 *)(arg0 + 0x14) > 0x1E) {
                            if (fn_80017C74((char *)arg0 + 0x24, idx, 4, 0, (void *)lst) != 0) {
                                if (idx == 0) {
                                    fn_8008F5E8(0x300, 0x403, 0x7F00, 0);
                                }
                                *(s32 *)(p + 0x868) = *(s32 *)(p + 0x868) + 1;
                                if (*(s32 *)(p + 0x868) < 3) {
                                    any = 1;
                                }
                                fn_80017730((void *)lst);
                                *(f32 *)(ent + 4) = *(f32 *)(ent + 4) + *(f32 *)(pos + 0);
                                *(f32 *)(ent + 8) = *(f32 *)(ent + 8) + *(f32 *)(pos + 4);
                                *(f32 *)(ent + 0xC) = *(f32 *)(ent + 0xC) + *(f32 *)(pos + 8);
                                *(f32 *)(q + 0xBEC) = c2 * -*(f32 *)(q + 0xBEC);
                                *(f32 *)(p + 0x968) = -*(f32 *)(p + 0x968);
                                *(f32 *)(p + 0x9E8) = -*(f32 *)(p + 0x9E8);
                                if (*(s32 *)(arg0 + 0x10) > 0x3C) {
                                    *(s32 *)(arg0 + 0x10) = 0x3C;
                                }
                            } else {
                                any = 1;
                            }
                        } else {
                            any = 1;
                        }
                        if (*(s32 *)(p + 0x868) != 0 && (*(s32 *)(arg0 + 0x14) & 1)) {
                            HSD_JObjSetFlags((void *)h, 0x10);
                        }
                        *(f32 *)(ent + 0x34) = c0 * *(f32 *)(p + 0x968) + *(f32 *)(ent + 0x34);
                        *(f32 *)(ent + 0x3C) = c0 * *(f32 *)(p + 0x9E8) + *(f32 *)(ent + 0x3C);
                        *(f32 *)(q + 0xBEC) = *(f32 *)(q + 0xBEC) + *(f32 *)(p + 0x8E8);
                        *(f32 *)(ent + 4) = *(f32 *)(ent + 4) + *(f32 *)(q + 0xBE8);
                        *(f32 *)(ent + 8) = *(f32 *)(ent + 8) + *(f32 *)(q + 0xBEC);
                        *(f32 *)(ent + 0xC) = *(f32 *)(ent + 0xC) + *(f32 *)(q + 0xBF0);
                    } else {
                        any = 1;
                        *(f32 *)(ent + 0x34) = c0 * (*(f32 *)(p + 0x968) * c1) + *(f32 *)(ent + 0x34);
                        *(f32 *)(ent + 0x3C) = c0 * (*(f32 *)(p + 0x9E8) * c1) + *(f32 *)(ent + 0x3C);
                        if (__fabs(*(f32 *)(ent + 0x34)) > c0) {
                            *(f32 *)(p + 0x968) = -*(f32 *)(p + 0x968);
                        }
                        if (__fabs(*(f32 *)(ent + 0x3C)) > c0) {
                            *(f32 *)(p + 0x9E8) = -*(f32 *)(p + 0x9E8);
                        }
                    }
                    idx++;
                    p += 4;
                    *(u32 *)ent |= 0x1C0;
                    q += 0xC;
                }
            }
            if (any == 0) {
                **(u32 **)(arg0 + 0x18) |= 0x100;
                fn_80049834((void *)arg0, 1);
                *(s32 *)arg0 = 0xF0;
            }
            if (**(u32 **)(arg0 + 0x18) & 0x10) {
                *(s32 *)(arg0 + 0x14) = *(s32 *)(arg0 + 0x14) + 1;
            }
        }
        fn_80011750(*(void **)(arg0 + 0x1C));
        break;
    case 0xF0:
        *(s32 *)(lbl_801A8D78 + 0x60) = 9;
        *(f32 *)(lbl_801A8D78 + 0x460) = lbl_80200950;
        fn_800083E8(0x400);
        *(s32 *)arg0 = 0xF1;
    case 0xF1:
        fn_800085D0(arg0);
        break;
    }
    return 0;
}
