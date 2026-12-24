/* 0x80169FBC-0x8016C470. File name from an assert. */
#include "common.h"
#include <math.h>

extern f32 atan2(f32, f32);
extern void HSD_JObjSetupMatrixSub(void *);
extern char lbl_801FF42C;
extern char lbl_801FF434;
typedef struct { f32 x, y, z; } A2FC_V;
typedef struct { u8 p0[4]; void *owner; f32 f8, fC, f10; } A2FC_P;
typedef struct { u8 p0[0x14]; u32 flags; u8 p18[0x2C]; f32 f44, f48, f4C, f50, f54, f58, f5C, f60, f64, f68, f6C, f70; } A2FC_B;
typedef struct { u8 p0[0x10]; A2FC_B *f10; u8 p14[2]; u16 f16; u8 p18[0xC]; f32 f24, f28, f2C, f30, f34, f38; u8 p3C[0x18]; A2FC_P *f54; u8 p58[8]; f32 f60, f64, f68; } A2FC_O;
extern void __assert(void *, int, void *);

static inline s32 flg2FC(A2FC_B *o) {
    s32 r;
    if (o == 0) {
        __assert(&lbl_801FF42C, 0x232, &lbl_801FF434);
    }
    r = 0;
    if (!(o->flags & 0x800000) && (o->flags & 0x40)) {
        r = 1;
    }
    return r;
}

extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern s32 HSD_MemAlloc(s32);
typedef struct RefObj { u8 pad[4]; u16 refs; } RefObj;
void __assert(void *, int, void *);
extern s16 lbl_80200056;
extern u16 lbl_8020005C;
extern s32 lbl_80200068;
extern s32 lbl_8020006C;
extern RefObj *lbl_80200070;
extern s32 lbl_80200074;
extern void *lbl_80200078;
extern void *lbl_8020007C;
extern void *lbl_80200080;
typedef struct PoolObj {
    struct PoolObj *next;
    s32 unk4;
    f32 unk8, unkC, unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C;
    u8 unk30;
    u8 unk31;
    s16 unk32;
    u8 pad34[0x68];
    s32 unk9C;
    s16 unkA0;
    u8 unkA2;
} PoolObj;
typedef struct RcObj RcObj;

struct RcObj {
    RcObj *next;
    RcObj *unk4;
    u8 pad8[0x2A];
    u16 refs;
    u8 pad34[0x20];
    RcObj *unk54;
    u8 pad58[0x34];
    RcObj *unk8C;
    u8 pad90[0xC];
    void (*dtor)(RcObj *);
};
typedef struct VT58 { s32 pad0; void (*cb)(void *); } VT58;
typedef struct Own { u8 pad0[0x50]; s32 cnt; u8 pad54[4]; VT58 *vt; } Own;
typedef struct E2 { struct E2 *next; u32 flags; u8 pad8[0x11]; u8 id; u8 pad1a[2]; u16 x1c; u16 x1e; u8 pad20[0x68]; Own *own; void *x8c; } E2;
void HSD_Free(void *);
typedef struct PoolNode {
    char pad0[4];
    struct PoolNode *unk4;
    int unk8;
    int unkC;
} PoolNode;
void HSD_Free(void *);
void HSD_JObjUnref(void *arg0);
void HSD_JObjSetupMatrixSub(void *arg0);
extern void HSD_JObjSetupMatrixSub(void *);
extern void HSD_JObjSetupMatrixSub(void *);
int HSD_SListAllocAndAppend(void *arg0, int arg1);
s32 HSD_SListRemove(s32 *arg0);
void HSD_Free(void *arg0);
s32 HSD_MemAlloc(s32 arg0);
f32 HSD_Randf(void);
void __assert(void *a, int b, void *c);

struct PoolNode *next;

u8 pad[0x19];
void fn_80165D98(void);
void fn_80166074(E2 *arg0);
void HSD_JObjSetupMatrixSub(void *);
extern f32 atan2(f32, f32);
u16 psGetNewIDNum(void) {
    extern u16 lbl_801FF428;
    lbl_801FF428 += 1;
    if ((u16) lbl_801FF428 < 0x100U) {
        lbl_801FF428 = 0x100;
    }
    return lbl_801FF428;
}

void fn_80169FE4(s32 n) {
    s32 i;
    void **p;
    i = n - 1;
    lbl_8020007C = NULL;
    lbl_80200080 = NULL;
    while (i >= 0) {
        p = (void **)HSD_MemAlloc(0x94);
        memset(p, 0, 0x94);
        if (p == NULL) {
            return;
        }
        i--;
        *p = lbl_80200080;
        lbl_80200080 = p;
    }
    lbl_8020005C = 0;
    lbl_80200056 = 0;
    lbl_80200074 = 0;
    lbl_80200070 = 0;
    lbl_80200068 = 0;
    lbl_8020006C = 0;
    lbl_80200078 = 0;
}

extern void HSD_Free(void *);
extern void fn_80165D98(void);
extern void fn_8016A2A4(void);
extern void fn_8016C370(int);
extern void *fn_8016A0D4(void *, void *);
void fn_8016A07C(void) {
    PoolObj *p;
    fn_80165D98();
    fn_8016A2A4();
    p = lbl_80200080;
    while (p != NULL) {
        PoolObj *next = p->next;
        HSD_Free(p);
        p = next;
    }
    lbl_80200080 = NULL;
    fn_8016C370(0);
}

s32 psRemoveGeneratorSRT(struct RcObj *);
void *fn_8016A0D4(void *self, void *prev) {
    extern f32 lbl_80201F48;
    char *p = self;
    u32 f;
    void *t;
    if (*(u16 *)(p + 0x16) & 0x80) {
        fn_80166074(self);
    }
    if (*(u32 *)(p + 0x50) != 0) {
        *(f32 *)(p + 8) = lbl_80201F48;
        *(u16 *)(p + 0x14) = 1;
        return p;
    }
    f = *(u16 *)(p + 0x16);
    if ((f & 0x200) && *(u32 *)(p + 0x10) != 0 && (f & 0x100)) {
        t = *(void **)(p + 0x54);
        if (t != 0 && *(void **)((char *)t + 4) == p && *(u16 *)((char *)t + 0x32) != 1) {
            *(f32 *)(p + 8) = lbl_80201F48;
            *(u16 *)(p + 0x14) = 1;
            return p;
        }
    }
    if (prev == 0) {
        lbl_8020007C = *(void **)p;
    } else {
        *(void **)prev = *(void **)p;
    }
    if (*(u32 *)(p + 0x54) != 0) {
        psRemoveGeneratorSRT(self);
    }
    *(void **)p = lbl_80200080;
    lbl_80200080 = p;
    lbl_8020005C -= 1;
    if (*(u32 *)(p + 0x10) != 0) {
        HSD_JObjUnref(*(void **)(p + 0x10));
        *(u32 *)(p + 0x10) = 0;
    }
    return prev;
}

void fn_8016A200(void *arg0) {
    void **p = lbl_8020007C;
    lbl_80200078 = NULL;
    while (p != NULL) {
        if ((void *)p == arg0) {
            lbl_80200078 = fn_8016A0D4(arg0, lbl_80200078);
            if (lbl_80200078 != NULL) {
                while (*(void **)lbl_80200078 != NULL) {
                    lbl_80200078 = *(void **)lbl_80200078;
                }
                return;
            }
            if (lbl_8020007C != NULL) {
                lbl_80200078 = lbl_8020007C;
                while (*(void **)lbl_80200078 != NULL) {
                    lbl_80200078 = *(void **)lbl_80200078;
                }
            }
            return;
        }
        lbl_80200078 = p;
        p = *p;
    }
}

void fn_8016A2A4(void) {
    void **p = (void **)lbl_8020007C;
    while (p != NULL) {
        void **next = (void **)*p;
        fn_8016A200(p);
        p = next;
    }
    while ((u32)lbl_80200074 != 0) {
        lbl_80200074 = HSD_SListRemove((s32 *)lbl_80200074);
    }
}

void fn_8016A2FC(A2FC_O *o) {
    f32 pad1[12];
    A2FC_V v;
    f32 pad0[3];
    A2FC_B *b;
    f32 a0, a1, a2, b0, b1, b2, c0, c1, c2;
    f32 x, y, z;
    s32 r;
    u32 fl;
    if (o->f16 & 0x200) {
        if ((b = o->f10) != 0) {
            if (b != 0) {
                if (b == 0) {
                    __assert(&lbl_801FF42C, 0x232, &lbl_801FF434);
                }
                fl = b->flags;
                r = 0;
                if (!(fl & 0x800000)) {
                    if (fl & 0x40) {
                        r = 1;
                    }
                }
                if (r != 0) {
                    HSD_JObjSetupMatrixSub(b);
                }
            }
            if ((o->f16 & 0x100) && o->f54 != 0) {
                if (o->f54->owner == o) {
                    o->f54->f8 = b->f50;
                    o->f54->fC = b->f60;
                    o->f54->f10 = b->f70;
                }
            } else {
                o->f24 = b->f50;
                o->f28 = b->f60;
                o->f2C = b->f70;
            }
            v.x = b->f44; v.y = b->f54; v.z = b->f64;
            PSVECNormalize(&v, &v);
            a0 = v.x; a1 = v.y; a2 = v.z;
            v.x = b->f48; v.y = b->f58; v.z = b->f68;
            PSVECNormalize(&v, &v);
            b0 = v.x; b1 = v.y; b2 = v.z;
            v.x = b->f4C; v.y = b->f5C; v.z = b->f6C;
            PSVECNormalize(&v, &v);
            c0 = v.x; c1 = v.y; c2 = v.z;
            x = o->f30; y = o->f34; z = o->f38;
            o->f30 = a0 * x + b0 * y + c0 * z;
            o->f34 = a1 * x + b1 * y + c1 * z;
            o->f38 = a2 * x + b2 * y + c2 * z;
            if ((o->f16 & 0xF) == 1) {
                x = o->f60; y = o->f64; z = o->f68;
                o->f60 = b->f44 * x + b->f48 * y + b->f4C * z;
                o->f64 = b->f54 * x + b->f58 * y + b->f5C * z;
                o->f68 = b->f64 * x + b->f68 * y + b->f6C * z;
            }
        }
    }
}

void *fn_8016A554(void) {
    extern void *HSD_MemAlloc(int);
    extern u16 lbl_801FF428;
    void **n;
    void **q;
    if (lbl_80200080 == NULL) {
        lbl_80200080 = HSD_MemAlloc(0x94);
        memset(lbl_80200080, 0, 0x94);
    }
    n = (void **)lbl_80200080;
    if (lbl_80200080 == NULL) {
        return NULL;
    }
    lbl_8020005C += 1;
    if (lbl_8020005C > (u16)lbl_80200056) {
        lbl_80200056 = lbl_8020005C;
    }
    lbl_80200080 = *n;
    if (lbl_80200078 == NULL || (q = *(void ***)lbl_80200078) == NULL) {
        if (lbl_8020007C == NULL) {
            *n = NULL;
            lbl_8020007C = n;
        } else {
            *n = *(void **)lbl_8020007C;
            *(void ***)lbl_8020007C = n;
        }
    } else {
        *n = *q;
        **(void ****)lbl_80200078 = n;
    }
    lbl_801FF428 += 1;
    if (lbl_801FF428 < 0x100) {
        lbl_801FF428 = 0x100;
    }
    *(u16 *)((u8 *)n + 0x1c) = lbl_801FF428;
    *(u32 *)((u8 *)n + 0x54) = 0;
    *(u32 *)((u8 *)n + 0x58) = 0;
    return n;
}

f32 fn_8016A668(void *arg)
{
    char *p = arg;
    if (*(f32 *)(p + 0xc) < 0.0f) {
        return 0.0f;
    }
    return 0.0f;
}

extern f32 HSD_Randf();
extern f32 fn_8016A668(void *);
extern f32 HSD_Randf(void);
void fn_8016B984(u32 mask) {
    extern f32 lbl_80201F48;
    extern f32 lbl_80201F4C;
    char *cur;
    f32 lim, zero;
    while ((u32)lbl_80200074 != 0) {
        char *o = *(char **)(lbl_80200074 + 4);
        fn_8016A2FC((A2FC_O *)o);
        lbl_80200074 = HSD_SListRemove((s32 *)lbl_80200074);
        if (*(void **)(o + 0x10) != NULL) {
            HSD_JObjUnref(*(void **)(o + 0x10));
            *(void **)(o + 0x10) = NULL;
        }
    }
    cur = lbl_8020007C;
    lbl_80200078 = NULL;
    zero = lbl_80201F48;
    lim = lbl_80201F4C;
    while (cur != NULL) {
        if (mask & (1 << (*(u8 *)(cur + 0x19) + 0x10))) {
            lbl_80200078 = cur;
            cur = *(char **)cur;
        } else if (*(u32 *)(cur + 4) & 0x800) {
            lbl_80200078 = cur;
            cur = *(char **)cur;
        } else {
            if (*(u16 *)(cur + 0x16) & 0x200) {
                char *p;
                if ((p = *(char **)(cur + 0x10)) != NULL) {
                    if (p != NULL) {
                        if (flg2FC((A2FC_B *)p) != 0) {
                            HSD_JObjSetupMatrixSub(p);
                        }
                    }
                    if ((*(u16 *)(cur + 0x16) & 0x100) && *(char **)(cur + 0x54) != NULL) {
                        char *t = *(char **)(cur + 0x54);
                        if (*(char **)(t + 4) == cur) {
                            *(f32 *)(t + 8) = *(f32 *)(*(char **)(cur + 0x10) + 0x50);
                            *(f32 *)(*(char **)(cur + 0x54) + 0xC) = *(f32 *)(*(char **)(cur + 0x10) + 0x60);
                            *(f32 *)(*(char **)(cur + 0x54) + 0x10) = *(f32 *)(*(char **)(cur + 0x10) + 0x70);
                        }
                    } else {
                        *(f32 *)(cur + 0x24) = *(f32 *)(*(char **)(cur + 0x10) + 0x50);
                        *(f32 *)(cur + 0x28) = *(f32 *)(*(char **)(cur + 0x10) + 0x60);
                        *(f32 *)(cur + 0x2C) = *(f32 *)(*(char **)(cur + 0x10) + 0x70);
                    }
                }
            }
            {
                f32 s = *(f32 *)(cur + 8);
                if (s < zero) {
                    *(f32 *)(cur + 0xC) = *(f32 *)(cur + 0xC) - s;
                } else {
                    *(f32 *)(cur + 0xC) = *(f32 *)(cur + 8) * HSD_Randf() + *(f32 *)(cur + 0xC);
                }
            }
            if (*(f32 *)(cur + 0xC) >= lim) {
                *(f32 *)(cur + 0xC) = fn_8016A668(cur);
            }
            {
                u16 c = *(u16 *)(cur + 0x14);
                if (c != 0 && (*(u16 *)(cur + 0x14) = c - 1, (u16)(c - 1) == 0)) {
                    lbl_80200078 = fn_8016A0D4(cur, lbl_80200078);
                    if (lbl_80200078 != NULL) {
                        cur = *(char **)lbl_80200078;
                    } else {
                        cur = lbl_8020007C;
                    }
                } else {
                    lbl_80200078 = cur;
                    cur = *(char **)cur;
                }
            }
        }
    }
}

extern void *fn_8016BC70();
extern void __assert(void *, int, void *);
void *fn_8016BBD8(s32 a, s32 b, s32 c, RefObj *obj) {
    extern char lbl_801A83FC[];
    extern char lbl_801A8408[];
    u8 *r = (u8 *)fn_8016BC70();
    if (r == NULL) {
        return NULL;
    }
    if (r != NULL) {
        *(RefObj **)(r + 0x10) = obj;
        if (obj != NULL) {
            if (obj != NULL) {
                obj->refs++;
                if (obj->refs == 0xFFFF) {
                    __assert(lbl_801A83FC, 0x5D, lbl_801A8408);
                }
            }
        }
    }
    *(u16 *)(r + 0x16) |= 0x200;
    return r;
}

typedef struct HSD_psTexGroup {
    u32 num;
    s32 fmt;
    s32 tlutfmt;
    u32 width;
    u32 height;
    u32 palnum;
    void *texTable[1];
} HSD_psTexGroup;

typedef struct HSD_psAppSRT {
    struct HSD_psAppSRT *next;
    struct HSD_Generator *gp;
    u8 pad8[0x9A];
    u8 billboard;
} HSD_psAppSRT;

/* A generator as stored in a particle bank. */
typedef struct HSD_psCmdList {
    u16 type;
    u16 texGroup;
    u16 genLife;
    u16 life;
    u32 kind;
    f32 grav;
    f32 fric;
    f32 vx, vy, vz;
    f32 radius;
    f32 angle;
    f32 random;
    f32 size;
    f32 param1;
    f32 param2;
    f32 param3;
    u8 cmdList[1];
} HSD_psCmdList;

typedef struct HSD_Generator {
    struct HSD_Generator *next;
    u32 kind;
    f32 random;
    f32 count;
    void *jobj;
    u16 genLife;
    u16 type;
    u8 bank;
    u8 linkNo;
    u8 texGroup;
    u8 pad1B;
    u16 idnum;
    u16 life;
    u8 *cmdList;
    f32 x, y, z;
    f32 vx, vy, vz;
    f32 grav;
    f32 fric;
    f32 size;
    f32 radius;
    f32 angle;
    s32 numChild;
    HSD_psAppSRT *appsrt;
    void *userfunc;
    u8 pad5C[4];
    union {
        struct {
            f32 minAngle;
            f32 maxAngle;
            f32 height;
        } cone;
        struct {
            f32 x2, y2, z2;
        } line;
        struct {
            f32 x, y, z;
            f32 mtx[3][3];
            u16 flag;
        } rect;
        struct {
            f32 speed;
            f32 latMid;
            f32 latRange;
            f32 lonMid;
            f32 lonRange;
        } sphere;
    } aux;
} HSD_Generator;

static inline f32 gen_fabsf(f32 v) {
    *(u32 *)&v &= 0x7FFFFFFF;
    return v;
}

void *fn_8016BC70(s32 a, s32 b, s32 c) {
    extern s32 lbl_801FCA78[];
    extern u8 **lbl_801FCB78[];
    extern u8 **lbl_801FC878[];
    extern f32 lbl_80201F48;
    extern f32 lbl_80201F4C;
    extern f64 lbl_80201F50;
    extern f64 lbl_80201F58;
    extern f32 lbl_80201F60;
    extern f32 lbl_80201F64;
    extern f32 lbl_80201F68;
    extern f32 lbl_80201F6C;
    extern f32 lbl_80201FA0;
    extern f32 lbl_80201FA4;
    extern f32 atan2(f32, f32);
    extern f32 HSD_Randf(void);
    extern void psAddGeneratorAppSRT_begin(void *, s32);
    s32 pad[4];
    u8 *o;
    u8 ***pp;
    f32 sp;
    f32 z;
    if (b >= 0x40) return 0;
    if (a >= 8) return 0;
    if (c >= lbl_801FCA78[b]) return 0;
    pp = &lbl_801FCB78[b];
    if (pp[0][c] == 0) return 0;
    o = fn_8016A554();
    if (o != 0) {
        *(u16 *)(o + 0x16) = *(u16 *)pp[0][c];
        o[0x18] = b;
        o[0x19] = a;
        *(u32 *)(o + 4) = *(u32 *)(pp[0][c] + 8);
        o[0x1a] = *(u16 *)(pp[0][c] + 2);
        *(u16 *)(o + 0x1e) = *(u16 *)(pp[0][c] + 6);
        *(u16 *)(o + 0x14) = *(u16 *)(pp[0][c] + 4);
        z = lbl_80201F48;
        *(f32 *)(o + 0x2c) = z;
        *(f32 *)(o + 0x28) = z;
        *(f32 *)(o + 0x24) = z;
        *(f32 *)(o + 0x30) = *(f32 *)(pp[0][c] + 0x14);
        *(f32 *)(o + 0x34) = *(f32 *)(pp[0][c] + 0x18);
        *(f32 *)(o + 0x38) = *(f32 *)(pp[0][c] + 0x1c);
        *(f32 *)(o + 0x3c) = *(f32 *)(pp[0][c] + 0xc);
        *(f32 *)(o + 0x40) = *(f32 *)(pp[0][c] + 0x10);
        *(f32 *)(o + 0x44) = *(f32 *)(pp[0][c] + 0x2c);
        *(u8 **)(o + 0x20) = pp[0][c] + 0x3c;
        *(f32 *)(o + 0x48) = *(f32 *)(pp[0][c] + 0x20);
        *(f32 *)(o + 0x4c) = *(f32 *)(pp[0][c] + 0x24);
        *(f32 *)(o + 8) = *(f32 *)(pp[0][c] + 0x28);
        if (*(u32 *)(o + 4) & 0x100) {
            if (*(f32 *)(o + 8) < z) {
                f32 t = lbl_80201F4C;
                if (t + *(f32 *)(o + 8) > lbl_80201F60) {
                } else {
                    t = z;
                }
                *(f32 *)(o + 0xc) = t;
            } else {
                *(f32 *)(o + 0xc) = lbl_80201FA0;
            }
        } else {
            if (*(f32 *)(o + 8) < z) {
                *(f32 *)(o + 0xc) = z;
            } else {
                *(f32 *)(o + 0xc) = HSD_Randf();
            }
        }
        {
            u8 *p = lbl_801FC878[b][o[0x1a]];
            if (p != 0 && *(u16 *)(p + 0x16) != 0) {
                *(u32 *)(o + 4) |= 0x10;
            }
        }
        *(u32 *)(o + 0x10) = 0;
        *(u32 *)(o + 0x50) = 0;
        switch (*(u16 *)(o + 0x16) & 0xF) {
        case 0:
        case 3:
        case 4: {
            u8 *t = pp[0][c];
            if (lbl_80201F48 == *(f32 *)(t + 0x30) && lbl_80201F48 == *(f32 *)(t + 0x34)) {
                *(f32 *)(o + 0x60) = lbl_80201F48;
                *(f32 *)(o + 0x64) = lbl_80201FA4;
            } else {
                *(f32 *)(o + 0x60) = *(f32 *)(t + 0x30);
                *(f32 *)(o + 0x64) = *(f32 *)(pp[0][c] + 0x34);
            }
            break;
        }
        case 1:
            *(f32 *)(o + 0x60) = *(f32 *)(pp[0][c] + 0x30);
            *(f32 *)(o + 0x64) = *(f32 *)(pp[0][c] + 0x34);
            *(f32 *)(o + 0x68) = *(f32 *)(pp[0][c] + 0x38);
            break;
        case 6:
        case 7: {
            u8 *t = pp[0][c];
            if (lbl_80201F48 == *(f32 *)(t + 0x30) && lbl_80201F48 == *(f32 *)(t + 0x34)) {
                *(f32 *)(o + 0x60) = lbl_80201F48;
                *(f32 *)(o + 0x64) = lbl_80201FA4;
            } else {
                *(f32 *)(o + 0x60) = *(f32 *)(t + 0x30);
                *(f32 *)(o + 0x64) = *(f32 *)(pp[0][c] + 0x34);
            }
            *(f32 *)(o + 0x68) = *(f32 *)(pp[0][c] + 0x38);
            break;
        }
        case 5:
            *(f32 *)(o + 0x60) = *(f32 *)(o + 0x6c) = *(f32 *)(pp[0][c] + 0x30);
            *(f32 *)(o + 0x64) = *(f32 *)(o + 0x7c) = *(f32 *)(pp[0][c] + 0x34);
            *(f32 *)(o + 0x68) = *(f32 *)(o + 0x8c) = *(f32 *)(pp[0][c] + 0x38);
            *(f32 *)(o + 0x88) = lbl_80201F48;
            *(f32 *)(o + 0x84) = lbl_80201F48;
            *(f32 *)(o + 0x80) = lbl_80201F48;
            *(f32 *)(o + 0x78) = lbl_80201F48;
            *(f32 *)(o + 0x74) = lbl_80201F48;
            *(f32 *)(o + 0x70) = lbl_80201F48;
            *(u16 *)(o + 0x90) = 0;
            if (*(f32 *)(pp[0][c] + 0x30) < lbl_80201F48) *(u16 *)(o + 0x90) |= 1;
            if (*(f32 *)(pp[0][c] + 0x34) < lbl_80201F48) *(u16 *)(o + 0x90) |= 2;
            if (*(f32 *)(pp[0][c] + 0x38) < lbl_80201F48) *(u16 *)(o + 0x90) |= 4;
            break;
        case 8: {
            f32 len;
            f32 x = *(f32 *)(o + 0x30) * *(f32 *)(o + 0x30) + *(f32 *)(o + 0x34) * *(f32 *)(o + 0x34) + *(f32 *)(o + 0x38) * *(f32 *)(o + 0x38);
            if (x > lbl_80201F48) {
                f64 r0 = __frsqrte(x);
                r0 = lbl_80201F50 * r0 * (lbl_80201F58 - ((f64) x * (r0 * r0)));
                r0 = lbl_80201F50 * r0 * (lbl_80201F58 - ((f64) x * (r0 * r0)));
                r0 = lbl_80201F50 * r0 * (lbl_80201F58 - ((f64) x * (r0 * r0)));
                sp = (f32) ((f64) x * r0);
                x = sp;
            }
            *(f32 *)(o + 0x60) = x;
            len = *(f32 *)(o + 0x30) * *(f32 *)(o + 0x30) + *(f32 *)(o + 0x38) * *(f32 *)(o + 0x38);
            if (len > lbl_80201F48) {
                f64 r0 = __frsqrte(len);
                r0 = lbl_80201F50 * r0 * (lbl_80201F58 - ((f64) len * (r0 * r0)));
                r0 = lbl_80201F50 * r0 * (lbl_80201F58 - ((f64) len * (r0 * r0)));
                r0 = lbl_80201F50 * r0 * (lbl_80201F58 - ((f64) len * (r0 * r0)));
                sp = (f32) ((f64) len * r0);
                len = sp;
            }
            if (len < lbl_80201F64) {
                if (*(f32 *)(o + 0x34) >= lbl_80201F48) {
                    *(f32 *)(o + 0x64) = lbl_80201F68;
                } else {
                    *(f32 *)(o + 0x64) = lbl_80201F6C;
                }
            } else {
                *(f32 *)(o + 0x64) = atan2(*(f32 *)(o + 0x34), len);
            }
            sp = *(f32 *)(o + 0x30);
            *(u32 *)&sp &= 0x7FFFFFFF;
            if (sp < lbl_80201F64) {
                if (*(f32 *)(o + 0x38) >= lbl_80201F48) {
                    *(f32 *)(o + 0x6c) = lbl_80201F68;
                } else {
                    *(f32 *)(o + 0x6c) = lbl_80201F6C;
                }
            } else {
                *(f32 *)(o + 0x6c) = atan2(*(f32 *)(o + 0x38), *(f32 *)(o + 0x30));
            }
            *(f32 *)(o + 0x68) = *(f32 *)(pp[0][c] + 0x30);
            if (*(f32 *)(o + 0x68) < lbl_80201F48) {
                *(f32 *)(o + 0x68) = -*(f32 *)(o + 0x68);
                *(f32 *)(o + 0x60) = -*(f32 *)(o + 0x60);
            }
            *(f32 *)(o + 0x70) = *(f32 *)(pp[0][c] + 0x34);
            break;
        }
        default: {
            extern s32 lbl_8020006C;
            void (*cb)(void *) = (void (*)(void *))lbl_8020006C;
            if (cb != 0) cb(o);
            break;
        }
        }
        if (*(u32 *)(o + 4) & 0x20000) {
            *(u16 *)(o + 0x16) |= 0x100;
            psAddGeneratorAppSRT_begin(o, 0);
            if (*(u8 **)(o + 0x54) != 0) {
                (*(u8 **)(o + 0x54))[0xa2] = 1;
                *(u8 **)((*(u8 **)(o + 0x54)) + 4) = o;
            }
        }
    }
    return o;
}

extern void *fn_8016BC70();
extern void __assert(void *, int, void *);
void *fn_8016C2C8(s32 a, s32 b, s32 c, RefObj *obj) {
    extern char lbl_801A83FC[];
    extern char lbl_801A8408[];
    u8 *r = (u8 *)fn_8016BC70();
    if (r == NULL) {
        return NULL;
    }
    if (r != NULL) {
        *(RefObj **)(r + 0x10) = obj;
        if (obj != NULL) {
            if (obj != NULL) {
                obj->refs++;
                if (obj->refs == 0xFFFF) {
                    __assert(lbl_801A83FC, 0x5D, lbl_801A8408);
                }
            }
        }
    }
    *(u16 *)(r + 0x16) |= 0x200;
    lbl_80200074 = HSD_SListAllocAndAppend((void *)lbl_80200074, (int)r);
    return r;
}

void fn_8016C370(int argi) {
    extern char lbl_801A83FC[];
    extern char lbl_801A8408[];
    RefObj *arg = (RefObj *)argi;
    RefObj *old;
    u16 *c;
    u16 cur;
    s32 z;
    if ((old = lbl_80200070) != NULL) {
        if (old != NULL) {
            c = &old->refs;
            cur = *c;
            z = cur == 0xFFFF;
            switch (z) {
            case 0:
                *c = cur - 1;
                z = cur == 0;
                break;
            default:
                break;
            }
            if (z != 0 && old != NULL) {
                void **o = (void **)old;
                ((void (*)(void *))(*(void ***)o)[0x30 / 4])(o);
                ((void (*)(void *))(*(void ***)o)[0x34 / 4])(o);
            }
        }
    }
    if (arg != NULL && lbl_80200070 != NULL) {
        u16 *r = &lbl_80200070->refs;
        (*r)++;
        if (*r == 0xFFFF) {
            __assert(lbl_801A83FC, 0x5D, lbl_801A8408);
        }
    }
    lbl_80200070 = arg;
}
