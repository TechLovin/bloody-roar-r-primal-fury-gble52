/* 0x800315DC-0x80036294. Original file name unknown; boundaries from constant pools. */
#include "common.h"

static inline s32 chk_800325B0(u8 *p) {
    s32 ret = 1;
    u32 f = *(u32 *)(p + 0x120);
    if (!(f & 0x40000)) {
        s32 a = 0;
        s32 b = 0;
        if ((f & 0x30000) && !(f & 0x08000000)) {
            a = ret;
        }
        if (a != 0) {
            u32 h = *(u32 *)(p + 0x124);
            s32 c = 1;
            if ((h & 0x80) && !(h & 0x80000000)) {
                c = 0;
            }
            if (c != 0) {
                b = 1;
            }
        }
        if (b == 0) {
            ret = 0;
        }
    }
    return ret;
}

extern f32 PSVECMag(void *);
extern f32 PSVECMag(void *);
extern void PSMTXConcat(void *, void *, void *);
extern f32 PSVECMag(void *);
typedef struct BtlObj { u8 pad0[0x38]; struct BtlObj *other; u8 pad3C[0xE4]; u32 flags120; u32 flags124; u8 pad128[4]; u32 flags12C; s32 unk130; u8 pad134[0x10]; s16 unk144; s16 unk146; u8 pad148[0x134]; s32 unk27C; } BtlObj;
extern void fn_80032848(void *, void *, s32, u32, f32 *);
extern f64 lbl_802005A0;
extern f32 lbl_802005D4;
extern f32 lbl_802005D8;
extern void fn_80045DDC(s32, s32);
extern void *fn_8009E05C(s32, f32 *, f32 *, f32, f32, f32);

static inline s32 fn_80031EFC_idx(s16 *p, s32 i) {
    s32 r;
    if (p == NULL) {
        r = -1;
    } else if (*p <= 0) {
        r = -1;
    } else if (i >= *p) {
        r = -1;
    } else {
        r = i;
    }
    return r;
}

extern void PSMTXConcat(void *, void *, void *);
extern f32 PSVECMag(void *);
extern s32 fn_80017E34(void *, s32, s32 *);
typedef struct LstHead { s32 pad0; s32 pad4; struct LstNode *list; struct LstEnt *res; s32 cnt; } LstHead;
typedef struct LstNode { struct LstEnt *ent; s32 pad4; struct LstNode *next; } LstNode;
typedef struct LstEnt { s32 pad0[3]; struct LstEnt *chain; s32 pad10[8]; s32 flags; } LstEnt;
void fn_80034170(void *);
typedef struct F7Ent { u32 flags; void *ptr; s32 id; s32 unkC; char pad[0x30]; } F7Ent;
typedef struct F7Set { char pad[0x34]; s32 count; char *tbl; F7Ent *ents; } F7Set;
typedef struct { char pad[0x12C]; u32 f12C; } Unk31AF4A;
typedef struct { char pad0[0x120]; u32 f120; u32 f124; char pad1[0x8]; u32 f130; char pad2[0x138]; s32 f26C; s32 f270; } Unk31AF4B;
s32 fn_800083E8(s32 n);
s32 fn_8008F5E8(s32, s32, s32, s32);
extern char lbl_801AA480[];
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
extern f32 *lbl_801FF46C;
extern s32 fn_80008924(const char *, ...);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
void fn_80006BA0(void *arg0);
extern f32 *lbl_801FF46C;
extern f32 *lbl_801FF46C;
extern s16 lbl_801AA188[];
s32 fn_800083E8(s32 arg0);
s32 fn_80008924(const char *fmt, ...);
void fn_800125D4(u8 *arg0, f32 *arg1);
void fn_80012B20(char *arg0);
void fn_8001708C(s32 a0, s32 arg1);
void fn_80017210(F7Set *a, s32 mode, s32 mask);
void fn_80017324(LstEnt *p0, s32 arg1);
void fn_8001762C(s32 arg0, s32 arg1, s32 arg2, LstHead *arg3);
f32 fn_800176BC(LstHead *arg0, void *arg1);
f32 fn_80017730(LstHead *arg0);
void *fn_80017C74(char *arg0, s32 arg1, s32 arg2, s32 arg3, LstHead *arg4);
s32 fn_80017E34(void *list_, s32 arg1, s32 *a2);
void fn_8001B7A0(void *arg0, int arg1, int arg2);
extern s32 fn_800321F8();
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA188[];
extern s32 fn_800083E8(s32);
void fn_800315DC(u8 *arg0, u8 *arg1) {
    extern f32 lbl_80200530;
    extern f32 lbl_80200534;
    extern f32 lbl_80200538;
    extern f64 lbl_80200540;
    extern f64 lbl_80200548;
    extern f32 lbl_80200550;
    extern f32 lbl_80200554;
    extern f32 lbl_80200558;
    s32 t;
    s32 b = *(s16 *)(arg0 + 0x144);
    s32 a = *(s32 *)(arg0 + 0x280);
    s32 s = a >> 31;
    f32 c;
    *(f32 *)(arg1 + 0x1D8) = lbl_80200530;
    t = (u16)((s ^ a) - s) * 6 / 8 + 0x2000;
    *(f32 *)(arg1 + 0x1D4) = lbl_80200534;
    t = (t * (0x41 - b)) / 64;
    t = (t + 2) >> 2;
    *(f32 *)(arg1 + 0x1C0) = lbl_80200538;
    *(f32 *)(arg1 + 0x1BC) = lbl_80200540 * -lbl_801FF46C[(t + 0x1000) & 0x3FFF];
    *(f32 *)(arg1 + 0x1C8) = lbl_80200548 * -lbl_801FF46C[t & 0x3FFF];
    if ((*(u32 *)(arg0 + 0x20) & 0xF0) && (*(u32 *)(arg0 + 0x12C) & 0x480000)) {
        *(f32 *)(arg1 + 0x1BC) = lbl_80200550 * *(f32 *)(arg1 + 0x1BC) * lbl_80200554;
    }
    c = lbl_80200558;
    *(f32 *)(arg1 + 0x1BC) = (c * *(f32 *)(arg1 + 0x1BC)) / (f32)(*(s32 *)(arg1 + 0x81C) + 0xFA0);
    *(f32 *)(arg1 + 0x1C8) = (c * *(f32 *)(arg1 + 0x1C8)) / (f32)(*(s32 *)(arg1 + 0x81C) + 0xFA0);
}

void fn_80031718(u8 *arg0, u8 *arg1) {
    extern f32 lbl_80200530;
    extern f32 lbl_80200534;
    extern f32 lbl_80200538;
    extern f32 lbl_80200558;
    extern f64 lbl_80200568;
    s32 a = *(s32 *)(arg0 + 0x280);
    s32 b = *(s16 *)(arg0 + 0x144);
    s32 s = a >> 31;
    s32 idx;
    f32 one;
    s32 m;
    *(f32 *)(arg1 + 0x1D8) = lbl_80200530;
    m = (u16)((s ^ a) - s);
    one = lbl_80200534;
    *(f32 *)(arg1 + 0x1D4) = one;
    idx = ((m / 2 + 0x4000) * (0x41 - b)) / 64;
    idx = (idx + 2) >> 2;
    *(f32 *)(arg1 + 0x1C0) = lbl_80200538;
    *(f32 *)(arg1 + 0x1BC) = lbl_80200568 * -lbl_801FF46C[(idx + 0x1000) & 0x3FFF];
    *(f32 *)(arg1 + 0x1BC) = (lbl_80200558 * *(f32 *)(arg1 + 0x1BC)) / (f32)(*(s32 *)(arg1 + 0x81C) + 0xFA0);
    *(f32 *)(arg1 + 0x1C8) = one;
}

void fn_800317D8(u8 *arg0, u8 *arg1) {
    extern f32 lbl_80200530;
    extern f32 lbl_80200534;
    extern f32 lbl_80200538;
    extern f32 lbl_80200558;
    extern f64 lbl_80200570;
    extern f64 lbl_80200578;
    f64 k;
    f32 c;
    s32 idx;
    s32 a;
    a = *(s32 *)(arg0 + 0x280);
    *(f32 *)(arg1 + 0x1D8) = lbl_80200530;
    idx = (((u16)((a ^ (a >> 31)) - (a >> 31))) / 4 + 0x3002) >> 2;
    *(f32 *)(arg1 + 0x1D4) = lbl_80200534;
    *(f32 *)(arg1 + 0x1C0) = lbl_80200538;
    *(f32 *)(arg1 + 0x1BC) = lbl_80200570 * -lbl_801FF46C[(idx + 0x1000) & 0x3FFF];
    k = lbl_80200578;
    *(f32 *)(arg1 + 0x1C8) = k * -lbl_801FF46C[(idx << 18) >> 18 & 0x3FFF];
    if (*(u32 *)(arg0 + 0x20) & 0xF0) {
        *(f32 *)(arg1 + 0x1C8) = *(f32 *)(arg1 + 0x1C8) - k;
    }
    c = lbl_80200558;
    *(f32 *)(arg1 + 0x1BC) = (c * *(f32 *)(arg1 + 0x1BC)) / (f32)(*(s32 *)(arg1 + 0x81C) + 0xFA0);
    *(f32 *)(arg1 + 0x1C8) = (c * *(f32 *)(arg1 + 0x1C8)) / (f32)(*(s32 *)(arg1 + 0x81C) + 0xFA0);
}

void fn_800318E4(u8 *arg0, u8 *arg1) {
    extern f32 lbl_80200530;
    extern f32 lbl_80200534;
    extern f32 lbl_80200538;
    extern f32 lbl_80200558;
    extern f64 lbl_80200570;
    s32 idx;
    f32 c;
    f64 k;
    s32 t;
    s32 a;
    a = *(s32 *)(arg0 + 0x280);
    *(f32 *)(arg1 + 0x1D8) = lbl_80200530;
    t = a >> 31;
    idx = (((u16)((a ^ t) - t)) / 4 + 2) >> 2;
    *(f32 *)(arg1 + 0x1D4) = lbl_80200534;
    *(f32 *)(arg1 + 0x1C0) = lbl_80200538;
    k = lbl_80200570;
    *(f32 *)(arg1 + 0x1BC) = k * -lbl_801FF46C[(idx + 0x1000) & 0x3FFF];
    *(f32 *)(arg1 + 0x1C8) = k * -lbl_801FF46C[idx & 0x3FFF];
    c = lbl_80200558;
    *(f32 *)(arg1 + 0x1BC) = (c * *(f32 *)(arg1 + 0x1BC)) / (f32)(*(s32 *)(arg1 + 0x81C) + 0xFA0);
    *(f32 *)(arg1 + 0x1C8) = (c * *(f32 *)(arg1 + 0x1C8)) / (f32)(*(s32 *)(arg1 + 0x81C) + 0xFA0);
}

s32 fn_800319D0(void *arg0, void *arg1) {
    s32 flags = *(s32 *)((u8 *)arg1 + 0x130) & 0xB0000000;
    s32 cond = *(s32 *)((u8 *)arg0 + 0x280);
    s32 target = *(s32 *)((u8 *)arg1 + 0x190);
    s32 sum;
    s32 d;
    s32 base;
    s32 b;

    if (cond == 0) {
        sum = *(s32 *)((u8 *)arg0 + 0x190) + *(s32 *)((u8 *)arg0 + 0x19C);
    } else {
        base = *(s32 *)((u8 *)arg0 + 0x190);
        sum = base + *(s32 *)((u8 *)arg0 + 0x278);
        if (*(s32 *)((u8 *)arg1 + 0x124) & 0x400000) {
            d = ((target - sum - 0x8000) << 16) >> 16;
            if (__abs(d) < 0x4000) {
                b = *(s32 *)((u8 *)arg0 + 0x19C);
                if (__abs(b) > 0x4000) {
                    sum = base + b;
                    flags |= 0x800000;
                }
            }
        } else {
            d = ((target - sum - 0x8000) << 16) >> 16;
            if (__abs(d) > 0x4000) {
                b = *(s32 *)((u8 *)arg0 + 0x19C);
                if (__abs(b) > 0x4000) {
                    sum = base + b;
                }
            }
        }
    }
    d = ((target - sum - 0x8000) << 16) >> 16;
    if (d < 0) {
        flags |= 4;
    } else {
        flags |= 8;
    }
    if (__abs(d) < 0x1555) {
        flags |= 1;
    } else if (__abs(d) > 0x4E38) {
        flags |= 2;
    }
    return flags;
}

s32 fn_80031AF4(Unk31AF4A *arg0, Unk31AF4B *arg1) {
    u32 temp_r5 = arg1->f130;
    s32 var_r6 = 0x80;
    u32 temp_r3;
    u32 temp_r7 = arg0->f12C;
    if ((temp_r5 & 0x20000000) || (!(arg1->f124 & 0x20000000) && (temp_r5 & 0x10000000))) {
        var_r6 = 0x99;
        arg1->f130 |= 0x08000000;
    }
    if (arg1->f120 & 0x80000000) {
        if (arg1->f270 != 0) {
            var_r6 = (var_r6 * 0x99) / 128;
            arg1->f130 |= 0x08000000;
        } else if (arg1->f26C != 0) {
            var_r6 = (var_r6 * 0x99) / 128;
            arg1->f130 |= 0x08000000;
        } else {
            var_r6 = (var_r6 << 7) / 128;
        }
    }
    temp_r3 = arg1->f120;
    if ((temp_r3 & 0x20) && (temp_r7 & 0x40) && !(temp_r3 & 0x10)) {
        return (var_r6 << 8) / 128;
    }
    if (arg1->f130 & 2) {
        return (var_r6 * 0x99) / 128;
    }
    if (temp_r3 & 8) {
        return (var_r6 * 0x99) / 128;
    }
    if (temp_r3 == 0x402) {
        return (var_r6 * 0x99) / 128;
    }
    return var_r6;
}

s32 fn_80031C14(u8 *arg0, u8 *arg1) {
    u32 a;
    u32 b;
    if (*(s32 *)(arg0 + 0x284) == 0) {
        return 0;
    }
    if (*(s32 *)(arg0 + 0x13C) == -1) {
        return 0;
    }
    if (*(u32 *)(arg0 + 0x818) & 0x800000) {
        if (*(u32 *)(arg0 + 0x7D8) & 0x8000) {
            return 0;
        }
        if ((*(u32 *)(arg1 + 0x120) & 0x10008000) && *(s32 *)(arg1 + 0x238) <= *(s32 *)(arg1 + 0x218)) {
            return 0;
        }
    }
    if (*(s32 *)(arg1 + 0x140) == -1) {
        return 0;
    }
    if (*(u32 *)(arg1 + 0x128) & 4) {
        return 0;
    }
    a = *(u32 *)(arg0 + 0x12C);
    b = *(u32 *)(arg1 + 0x120);
    if ((a & 0x2000000) && (*(u32 *)(arg1 + 0x124) & 0x80000000)) {
        return 0;
    }
    if (a & 0x80) {
        if ((b & 0x20) && !(b & 0x10)) {
            return 0;
        }
    } else if (a & 0x40) {
        if (b & 0x4000) {
            return 0;
        }
    } else if (a & 0x100) {
        if (b & 0x10) {
            return 0;
        }
        if (b & 0x20) {
            return 0;
        }
    }
    return 1;
}

s32 fn_80031D3C(char *arg0, s32 arg1, s32 arg2, f32 *arg3) {
    void PSMTXMultVec(char *, f32 *, f32 *);
    extern f32 lbl_80200580;
    f32 k = lbl_80200580;
    s32 i;
    s32 off = 0;
    s32 ret = -1;
    for (i = 0; i < 0x14; i++, off += 0x40) {
        char *e = *(char **)(arg0 + 0x148);
        u32 *slot;
        char *a;
        char *b;
        char *ent;
        s32 v;
        s32 idx;
        s16 *p;
        f32 *q;
        f32 sp18[3];
        slot = (u32 *)(*(char **)((char *)e + 0x3C) + off);
        if (!(*slot & 3)) continue;
        a = *(char **)(arg0 + 0x10C);
        b = *(char **)(arg0 + 0x108);
        if (*(u32 *)a & 4) {
            arg3[2] = arg3[2] * k;
            p = *(s16 **)(*(char **)(arg0 + 0x10C) + 0x28);
        } else {
            p = *(s16 **)(a + 0x24);
        }
        if (arg2 < *p) {
            v = p[1 + arg2];
        } else {
            v = arg2;
        }
        p = *(s16 **)(b + 0x24);
        if (p == 0) {
            idx = -1;
        } else if (*p <= 0) {
            idx = -1;
        } else if (v >= *p) {
            idx = -1;
        } else {
            idx = v;
        }
        if (idx < 0) continue;
        if (arg1 != 0) {
            *slot = 0x1004;
        } else {
            *slot = 8;
        }
        *(void **)((char *)slot + 4) = lbl_801A8D78;
        q = (f32 *)((char *)slot + 0x30);
        *(s32 *)((char *)slot + 0xC) = 0;
        ((f32 *)slot)[4] = arg3[0];
        ((f32 *)slot)[5] = arg3[1];
        ((f32 *)slot)[6] = arg3[2];
        sp18[0] = arg3[0];
        sp18[1] = arg3[1];
        sp18[2] = arg3[2];
        ent = *(char **)(b + 0x38) + idx * 0xB4;
        PSMTXMultVec(*(char **)(ent + 0xA8) + 0x44, sp18, q);
        ret = arg2;
        ((f32 *)slot)[8] = q[0];
        ((f32 *)slot)[9] = q[1];
        ((f32 *)slot)[10] = q[2];
        ((f32 *)slot)[11] = arg3[3];
        ((s32 *)slot)[2] = arg2;
        break;
    }
    return ret;
}

s32 fn_80031EFC(char *arg0, s32 arg1, s32 arg2, f32 *arg3, s32 arg4, f32 farg0) {
    extern f32 lbl_80200580;
    extern void PSMTXMultVec(void *, f32 *, f32 *);
    f32 sp38[3];
    f32 sp28[3];
    s32 ret = -1;
    s32 off;
    f32 k = lbl_80200580;
    for (off = 0; off < 20 * 0x40; off += 0x40) {
        char *e = *(char**)(*(char**)(arg0 + 0x148) + 0x3c) + off;
        if ((*(u32*)e & 3) != 0) {
            char *a = *(char**)(arg0 + 0x10c);
            char *b = *(char**)(arg0 + 0x108);
            s16 *t;
            s32 r12, r26;
            s16 n;
            if (*(u32*)a & 4) {
                arg3[2] = arg3[2] * k;
                t = *(s16**)(*(char**)(arg0 + 0x10c) + 0x28);
            } else {
                t = *(s16**)(a + 0x24);
            }
            n = t[0];
            r12 = (arg2 < n) ? t[1 + arg2] : arg2;
            r26 = (arg4 < n) ? t[1 + arg4] : arg4;
            r12 = fn_80031EFC_idx(*(s16**)(b + 0x24), r12);
            if (r12 < 0) continue;
            r26 = fn_80031EFC_idx(*(s16**)(b + 0x24), r26);
            if (r26 < 0) continue;
            if (arg1 != 0) {
                f32 *d = (f32*)(e + 0x30);
                *(u32*)e = 0x1004;
                *(void**)(e + 4) = lbl_801A8D78;
                *(s32*)(e + 0xc) = 0;
                *(f32*)(e + 0x10) = arg3[0];
                *(f32*)(e + 0x14) = arg3[1];
                *(f32*)(e + 0x18) = arg3[2];
                sp38[0] = arg3[0];
                sp38[1] = arg3[1];
                sp38[2] = arg3[2];
                PSMTXMultVec(*(char**)(*(char**)(b + 0x38) + r12 * 0xb4 + 0xa8) + 0x44, sp38, d);
                ret = arg2;
                *(f32*)(e + 0x20) = d[0];
                *(f32*)(e + 0x24) = d[1];
                *(f32*)(e + 0x28) = d[2];
                *(f32*)(e + 0x2c) = arg3[3];
                *(s32*)(e + 8) = arg2;
                break;
            } else {
                *(u32*)e = 0x20000008;
                *(void**)(e + 4) = lbl_801A8D78;
                *(s32*)(e + 0xc) = r26;
                *(f32*)(e + 0x10) = arg3[0];
                *(f32*)(e + 0x14) = arg3[1];
                *(f32*)(e + 0x18) = arg3[2];
                sp38[0] = arg3[0];
                sp38[1] = arg3[1];
                sp38[2] = arg3[2];
                PSMTXMultVec(*(char**)(*(char**)(b + 0x38) + r26 * 0xb4 + 0xa8) + 0x44, sp38, sp28);
                PSMTXMultVec(*(char**)(*(char**)(b + 0x38) + r12 * 0xb4 + 0xa8) + 0x44, sp38, sp38);
                ret = arg2;
                *(f32*)(e + 0x30) = farg0 * (sp38[0] - sp28[0]) + sp28[0];
                *(f32*)(e + 0x34) = farg0 * (sp38[1] - sp28[1]) + sp28[1];
                *(f32*)(e + 0x38) = farg0 * (sp38[2] - sp28[2]) + sp28[2];
                *(f32*)(e + 0x20) = *(f32*)(e + 0x30);
                *(f32*)(e + 0x24) = *(f32*)(e + 0x34);
                *(f32*)(e + 0x28) = *(f32*)(e + 0x38);
                *(f32*)(e + 0x3c) = farg0;
                *(f32*)(e + 0x2c) = arg3[3];
                *(s32*)(e + 8) = arg2;
                break;
            }
        }
    }
    return ret;
}

s32 fn_800321F8(u8 *obj, s32 id) {
    s32 off;
    s32 i;
    i = 0;
    off = 0;
    for (; i < 20; i++) {
        u8 *e = *(u8 **)(*(u8 **)(obj + 0x148) + 0x3c) + off;
        if ((*(u32 *)e & 3) == 0 && *(s32 *)(e + 8) == id) {
            return 1;
        }
        off += 0x40;
    }
    return 0;
}

void fn_80032314(u8 *arg0, s32 arg1) {
    extern void PSMTXMultVec(void *, f32 *, f32 *);
    f32 t;
    u8 *e;
    f32 *py;
    f32 *pz;
    s32 i;
    u8 *obj;
    s16 *tbl;
    s32 idx;
    f32 sp30[3];
    f32 sp24[3];
    f32 sp18[3];
    f32 sp0c[2];
    s32 v;
    s16 *p;
    s16 n;

    obj = *(u8 **)(arg0 + 0x108);
    if (**(u32 **)(arg0 + 0x10C) & 4) {
        tbl = *(s16 **)(*(u8 **)(arg0 + 0x10C) + 0x28);
    } else {
        tbl = *(s16 **)(*(u8 **)(arg0 + 0x10C) + 0x24);
    }
    for (i = 0; i < 20; i++) {
        e = *(u8 **)(*(u8 **)(arg0 + 0x148) + 0x3C) + i * 0x40;
        if ((*(u32 *)e & 3) == 0) {
            s32 k = *(s32 *)(e + 8);
            if (k < tbl[0]) {
                v = tbl[k + 1];
            } else {
                v = k;
            }
            p = *(s16 **)(obj + 0x24);
            if (p == NULL) {
                idx = -1;
            } else {
                n = *p;
                if (n <= 0) {
                    idx = -1;
                } else if (v >= n) {
                    idx = -1;
                } else {
                    idx = v;
                }
            }
            if (idx >= 0) {
                py = (f32 *)(e + 0x34);
                pz = (f32 *)(e + 0x38);
                *(f32 *)(e + 0x20) = *(f32 *)(e + 0x30);
                *(f32 *)(e + 0x24) = *py;
                *(f32 *)(e + 0x28) = *pz;
                sp30[0] = *(f32 *)(e + 0x10);
                sp30[1] = *(f32 *)(e + 0x14);
                sp30[2] = *(f32 *)(e + 0x18);
                if (*(u32 *)e & 0x20000000) {
                    PSMTXMultVec((void *)(*(u32 *)(*(u8 **)(obj + 0x38) + *(s32 *)(e + 0xC) * 0xB4 + 0xA8) + 0x44), sp30, sp24);
                    PSMTXMultVec((void *)(*(u32 *)(*(u8 **)(obj + 0x38) + idx * 0xB4 + 0xA8) + 0x44), sp30, sp30);
                    t = *(f32 *)(e + 0x3C);
                    *(f32 *)(e + 0x30) = sp24[0] + (sp30[0] - sp24[0]) * t;
                    *py = sp24[1] + (sp30[1] - sp24[1]) * t;
                    *pz = sp24[2] + (sp30[2] - sp24[2]) * t;
                } else {
                    PSMTXMultVec((void *)(*(u32 *)(*(u8 **)(obj + 0x38) + idx * 0xB4 + 0xA8) + 0x44), sp30, (f32 *)(e + 0x30));
                }
            }
        }
    }
}

void fn_800324E0(u8 *arg0, f32 *arg1) {
    extern f32 lbl_80200534;
    extern f32 lbl_80200584;
    f32 *z = arg1 + 2;
    f32 *y = arg1 + 1;
    f32 inv;
    f32 one;
    f32 zero;
    f32 cnt = lbl_80200534;
    s32 i;
    u8 *p;
    zero = cnt;
    arg1[0] = cnt;
    arg1[1] = cnt;
    arg1[2] = cnt;
    one = lbl_80200584;
    i = 0;
    p = 0;
    for (; i < *(s32 *)(arg0 + 0x34); i++, p += 0x40) {
        u8 *e = *(u8 **)(arg0 + 0x3C) + (s32)p;
        if ((*(u32 *)e & 3) == 0 && *(f32 *)(e + 0x1C) > zero) {
            cnt += one;
            arg1[0] = arg1[0] + *(f32 *)(*(u8 **)(e + 4) + 0xC);
            arg1[1] = arg1[1] + *(f32 *)(*(u8 **)(e + 4) + 0x1C);
            arg1[2] = arg1[2] + *(f32 *)(*(u8 **)(e + 4) + 0x2C);
        }
    }
    inv = lbl_80200584 / cnt;
    arg1[0] = arg1[0] * inv;
    *y = *y * inv;
    *z = *z * inv;
}

s32 fn_800325B0(u8 *arg0, u8 *arg1, f32 *arg2) {
    extern f32 lbl_80200534;
    extern f32 lbl_80200584;
    extern f32 lbl_80200588;
    extern char lbl_801AA480[];
    u32 ret;
    u32 m;
    f32 zero;
    u8 *g;
    s32 off;
    LstHead *lst;
    s32 *cnt;
    s32 i;
    f32 tmp[3];
    ret = chk_800325B0(arg1);
    m = *(u32 *)(arg0 + 0x12C) & 0x1000;
    arg2[3] = lbl_80200534;
    if (ret != 0 && m == 0) {
        return 0;
    }
    zero = lbl_80200534;
    lst = (LstHead *)(lbl_801AA480 + 0x18);
    g = lbl_801A8D78;
    cnt = (s32 *)(g + 0x64);
    off = 0;
    for (i = 0; i < *(s32 *)(*(u8 **)(arg0 + 0x148) + 0x34); i++, off += 0x40) {
        u8 *e = *(u8 **)(*(u8 **)(arg0 + 0x148) + 0x3C) + off;
        u32 fl = *(u32 *)e;
        if (fl & 3) {
            continue;
        }
        if (fl & 0x1000) {
            if (fn_80017C74(*(char **)(arg0 + 0x148), i, 0x1000, 0, lst)) {
                *(s32 *)(g + 0x60) = 1;
                *cnt = *(s32 *)(arg0 + 0x81C) / 20;
                *(s32 *)(g + 0x68) = 1;
                if (*cnt != 0) {
                    fn_800083E8(0x200);
                }
            }
            continue;
        }
        {
            f32 v = *(f32 *)(e + 0x2C);
            if (v < zero) {
                if (*(u32 *)(arg1 + 0x124) & 0x40080) {
                    continue;
                }
                if (*(f32 *)(arg0 + 0x1A4) < -v) {
                    arg2[0] = *(f32 *)(arg1 + 0x17C);
                    arg2[1] = *(f32 *)(arg1 + 0x180);
                    arg2[2] = *(f32 *)(arg1 + 0x184);
                    return 4;
                }
                continue;
            }
        }
        if (fn_80017E34(*(void **)(arg1 + 0x14C), (s32)*(u8 **)(arg0 + 0x148), (s32 *)e)) {
            f32 *p = (f32 *)e;
            arg2[0] = lbl_80200588 * (p[8] - p[12]) + p[12];
            arg2[1] = lbl_80200588 * (p[9] - p[13]) + p[13];
            arg2[2] = lbl_80200588 * (p[10] - p[14]) + p[14];
            fn_800324E0(*(u8 **)(arg1 + 0x14C), tmp);
            arg2[0] = lbl_80200588 * (arg2[0] - tmp[0]) + tmp[0];
            arg2[1] = lbl_80200588 * (arg2[1] - tmp[1]) + tmp[1];
            arg2[2] = lbl_80200588 * (arg2[2] - tmp[2]) + tmp[2];
            arg2[3] = lbl_80200584;
            return 1;
        }
    }
    return 0;
}

void fn_80032848(void *a, void *b, s32 c, u32 d, f32 *e) {
}

s32 fn_80034010(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3, f32 *arg4) {
    extern f32 lbl_80200534;
    extern f64 lbl_802005A0;
    extern f32 lbl_802005A8;
    extern f32 lbl_802005AC;
    extern f32 lbl_802005C0;
    extern f32 lbl_802005C4;
    extern f64 lbl_802005C8;
    extern f32 lbl_802005D0;
    s32 temp;
    f32 f;

    temp = *(s32 *)(arg0 + 0x284) * arg2 / 128;
    *(s32 *)(arg1 + 0x1D0) = ((*(s32 *)(arg0 + 0x190) + *(s32 *)(arg0 + 0x19C)) << 16) >> 16;
    if (*(s32 *)(arg0 + 0x280) == 0) {
        *(s32 *)(arg0 + 0x280) = 0x4000;
    }
    *(s32 *)(arg0 + 0x130) |= 0x40000000;
    *(s32 *)(arg0 + 0x13C) = -1;
    fn_8001B7A0(arg0, 0, 0x1E);
    f = (f32)((temp << 7) + 0x500);
    *(f32 *)(arg1 + 0x1D4) = lbl_802005A0 * (lbl_802005A8 * (f / lbl_802005AC));
    if (lbl_80200534 != *(f32 *)(arg1 + 0x1D4)) {
        *(f32 *)(arg1 + 0x1D8) = lbl_802005C0;
    }
    if (lbl_80200534 != *(f32 *)(arg1 + 0x1D4)) {
        if (*(f32 *)(arg1 + 0x1D4) < lbl_80200534) {
            *(f32 *)(arg1 + 0x1D4) = lbl_80200534;
        }
        *(f32 *)(arg1 + 0x1D4) = (lbl_802005C4 * *(f32 *)(arg1 + 0x1D4)) / (f32)*(s32 *)(arg1 + 0x81C);
        if (*(f32 *)(arg1 + 0x1D4) > lbl_802005C8) {
            *(f32 *)(arg1 + 0x1D4) = lbl_802005D0;
        }
    }
    return arg3;
}

void fn_80034170(void *arg0) {
    M2C_UNK fn_8001708C(s32, M2C_UNK);
    fn_8001708C(M2C_FIELD(arg0, s32 *, 0x148), 2);
}

extern s32 fn_80034B90(void *, f32 *);
extern s32 fn_8003534C(void *);

#define F32_(p, o) (*(f32 *)((u8 *)(p) + (o)))

#define U32_(p, o) (*(u32 *)((u8 *)(p) + (o)))

typedef struct BtlObjC {
    u32 flags0;
    u8 pad4[0x34];
    struct BtlObjC *other;
    u8 pad3C[0xCC];
    u8 *unk108;
    u8 pad10C[0x14];
    u32 flags120;
    u32 flags124;
    u8 pad128[0xC];
    u32 flags134;
    u8 pad138[0x6C];
    f32 unk1A4;
  } BtlObjC;

static inline s32 fn_isPaired(BtlObjC *x, BtlObjC *y) {
    return ((x->flags120 & 0x40000000) && (y->flags120 & 0x100000))
        || ((y->flags120 & 0x40000000) && (x->flags120 & 0x100000));
}

static inline s32 fn_pairTest(BtlObjC *x, BtlObjC *y) {
    s32 r = 0;
    if ((x->flags120 & 0x40000000) && (y->flags120 & 0x100000)) {
        r = 1;
    }
    return r;
}

typedef struct BtlObjD {
    u8 pad0[0x38];
    struct BtlObjD *other;
    u8 pad3C[0xCC];
    u8 *unk108;
    u8 pad10C[0x14];
    u32 flags120;
    u32 flags124;
    u32 flags128;
    u8 pad12C[0x24];
    u8 *unk150;
    u8 pad154[0x28];
    f32 pos[3];
    u8 pad188[0x694];
    s32 unk81C;
} BtlObjD;
void fn_80034198(void *arg0) {
    f32 fn_80047458(M2C_UNK);
    M2C_FIELD(arg0, s32 *, 0x13C) = -1;
    M2C_FIELD(arg0, s32 *, 0x140) = 0;
    M2C_FIELD(arg0, s16 *, 0x144) = 0;
    M2C_FIELD(arg0, s16 *, 0x146) = 0;
    if (!(M2C_FIELD(arg0, s32 *, 0) & 4)) {
        M2C_FIELD(arg0, s32 *, 0x14C) = 0;
        M2C_FIELD(arg0, s32 *, 0x150) = 0;
    }
    M2C_FIELD(arg0, f32 *, 0x154) = fn_80047458(0);
    fn_8001708C(M2C_FIELD(arg0, s32 *, 0x148), 2);
}

void fn_80034204(void *arg0) {

}

#pragma push
#pragma dont_inline on
s32 fn_80034208(void *arg0_, s32 arg1) {
    f32 sp20[4];
    f32 sp10[4];
    s32 var_r31;
    s32 var_r30;
    s32 var_r29;
    s32 var_r28;
    u32 var_r27;
    u32 var_r26;
    BtlObj *other;
    BtlObj *arg0 = arg0_;

    other = arg0->other;
    if (arg0->flags120 & 0x10000000) {
        arg0->flags124 |= 0x40000000;
    }
    if (other->flags120 & 0x10000000) {
        other->flags124 |= 0x40000000;
    }
    if (arg0->flags120 & 0x800000) {
        arg0->flags124 |= 0x2002;
    }
    if (other->flags120 & 0x800000) {
        other->flags124 |= 0x2002;
    }
    fn_80032314((u8 *)arg0, 0);
    fn_80032314((u8 *)other, 0);
    var_r27 = fn_80031C14((u8 *)arg0, (u8 *)other);
    var_r26 = fn_80031C14((u8 *)other, (u8 *)arg0);
    if (var_r27 != 0) {
        other->unk130 = fn_800319D0(arg0, other);
        var_r29 = fn_80031AF4((void *)arg0, (void *)other);
        var_r31 = (arg0->unk27C * var_r29) / 128;
        var_r27 = fn_800325B0((u8 *)arg0, (u8 *)other, sp20);
    }
    if (var_r26 != 0) {
        arg0->unk130 = fn_800319D0(other, arg0);
        var_r28 = fn_80031AF4((void *)other, (void *)arg0);
        var_r30 = (other->unk27C * var_r28) / 128;
        var_r26 = fn_800325B0((u8 *)other, (u8 *)arg0, sp10);
    }
    if (var_r27 != 0 && var_r26 != 0) {
        if (arg0->flags12C & 0x20000) {
            if (other->flags12C & 0x20000) {
                var_r26 = 0;
                var_r27 = 0;
            } else {
                var_r26 = 0;
            }
        } else if (other->flags12C & 0x20000) {
            var_r27 = 0;
        } else {
            var_r26 = 0;
            var_r27 = 0;
        }
        if (var_r27 == 0 && var_r26 == 0) {
            var_r31 = ((var_r31 + var_r30) * 3) / 4;
            if (var_r31 < 0x19) {
                var_r31 = 0x19;
            }
            fn_80045DDC(var_r31, 4);
            fn_8009E05C(0x1000, sp20, sp10, lbl_802005A0 * (f32)(var_r31 * 2), lbl_802005D4, lbl_802005D4);
            fn_8009E05C(0x413, sp20, sp10, lbl_802005A0 * (f32)(var_r31 >> 1), lbl_802005D8, lbl_802005D8);
            fn_8009E05C(0x181, sp20, sp10, lbl_802005A0 * (f32)var_r31, lbl_802005D8, lbl_802005D8);
            fn_80034010((u8 *)arg0, (u8 *)other, var_r29, var_r27, sp20);
            fn_80034010((u8 *)other, (u8 *)arg0, var_r28, var_r26, sp10);
        }
    }
    if (var_r27 != 0) {
        fn_80032848(arg0, other, var_r29, var_r27, sp20);
    }
    if (var_r26 != 0) {
        fn_80032848(other, arg0, var_r28, var_r26, sp10);
    }
    if (!(arg0->flags120 & 0x48000)) {
        if (!(arg0->flags124 & 0x04000000)) {
            arg0->flags124 &= 0xDFFFFFFF;
        }
    }
    if (!(arg0->flags120 & 0x10000000)) {
        if (!(arg0->flags124 & 0x02000000)) {
            arg0->flags124 &= 0xBFFFDFFF;
        }
    }
    if (!(other->flags120 & 0x48000)) {
        if (!(other->flags124 & 0x04000000)) {
            other->flags124 &= 0xDFFFFFFF;
        }
    }
    if (!(other->flags120 & 0x10000000)) {
        if (!(other->flags124 & 0x02000000)) {
            other->flags124 &= 0xBFFFDFFF;
        }
    }
    if (!(arg0->flags124 & 0x60000000)) {
        other->unk144 = 0;
        other->unk146 = 0;
    }
    if (!(other->flags124 & 0x60000000)) {
        arg0->unk144 = 0;
        arg0->unk146 = 0;
    }
    return 1;
}
#pragma pop

extern f32 lbl_80200530;
extern f32 lbl_80200538;
extern f32 lbl_80200558;
extern f32 lbl_80200584;
void fn_800345F8(u8 *arg0, s32 arg1) {
    fn_8001708C(*(s32 *)(arg0 + 0x150), 1);
    *(u32 *)(*(u8 **)(*(u8 **)(arg0 + 0x150) + 0x3C) + 0x0) |= 1;
    *(u32 *)(*(u8 **)(*(u8 **)(arg0 + 0x150) + 0x3C) + 0x40) |= 1;
    *(u32 *)(*(u8 **)(*(u8 **)(arg0 + 0x150) + 0x3C) + 0x80) |= 1;
    *(u32 *)(*(u8 **)(*(u8 **)(arg0 + 0x150) + 0x3C) + 0xC0) |= 1;
    *(u32 *)(*(u8 **)(*(u8 **)(arg0 + 0x150) + 0x3C) + 0x100) |= 1;
}

f32 fn_80034690(char *arg0) {
    extern u32 fn_80017C74(s32, s32, s32, void *);
    extern char lbl_801AA480[];
    extern f32 lbl_80200534;
    s32 i;
    s32 flags = 0;
    f32 max = lbl_80200534;
    s32 type = *(s32 *)(arg0 + 4);
    if (type == 0) {
        flags = 0x200;
    }
    if (type == 1) {
        flags = 0x400;
    }
    for (i = 0; i < *(s32 *)(*(char **)(arg0 + 0x150) + 0x34); i++) {
        if (fn_80017C74(i, 0x40, flags, lbl_801AA480) != 0) {
            f32 d;
            char *other;
            *(u32 *)(arg0 + 0x124) |= 0x800000;
            other = *(char **)(arg0 + 0x38);
            *(u32 *)(other + 0x124) |= 0x800000;
            d = fn_800176BC((LstHead *)lbl_801AA480, other);
            if (max < d) {
                max = d;
            }
        }
    }
    return max;
}

void fn_80034770(void *a_, s32 arg1) {
    extern f32 fn_80034690(void *, s32);
    extern f32 PSVECMag(void *);
    extern void fn_800125D4(void *, f32 *);
    extern void fn_80012B20(char *);
    extern f32 lbl_80200534;
    extern f32 lbl_80200580;
    extern f32 lbl_80200584;
    BtlObjD *a = a_;
    BtlObjD *o;
    f32 f31, f30, f29, f28;
    f32 v[3];
    f32 u[3];
    f32 w[3];
    f32 pad[12];
    s32 i;

    o = a->other;
    if (o != 0) {
        a->flags124 &= 0xFF7FFFFF;
        o->flags124 &= 0xFF7FFFFF;
        if (!(a->flags128 & 0x200000) && !(o->flags128 & 0x200000) && !(a->flags128 & 2) && !(o->flags128 & 2)) {
                if (((a->flags120 & 0x30000) && !(a->flags120 & 0x8000000))
                    || ((o->flags120 & 0x30000) && !(o->flags120 & 0x8000000))) {
                    for (i = 6; i < *(s32 *)(a->unk150 + 0x34); i++) {
                        U32_(*(u8 **)(a->unk150 + 0x3C), i * 0x40) &= ~1;
                    }
                    for (i = 6; i < *(s32 *)(o->unk150 + 0x34); i++) {
                        U32_(*(u8 **)(o->unk150 + 0x3C), i * 0x40) &= ~1;
                    }
                } else {
                    U32_(*(u8 **)(a->unk150 + 0x3C), 0x140) |= 1;
                    U32_(*(u8 **)(o->unk150 + 0x3C), 0x140) |= 1;
                }
                f28 = lbl_80200534;
                f29 = f28;
                if ((a->flags124 & 0x8000) || (o->flags124 & 0x8000)) {
                    if (a->flags124 & 0x8000) {
                        f28 = lbl_80200584;
                    }
                    if (o->flags124 & 0x8000) {
                        f29 = lbl_80200584;
                    }
                } else {
                    f28 = (f32)a->unk81C;
                    f29 = (f32)o->unk81C;
                }
                f30 = f29 + f28;
                f31 = fn_80034690(a, 0);
                if (f31 > lbl_80200534) {
                    f32 t;
                    v[0] = a->pos[0] - o->pos[0];
                    v[1] = a->pos[1] - o->pos[1];
                    v[2] = a->pos[2] - o->pos[2];
                    if (((a->flags120 & 0x80000) || (o->flags120 & 0x80000))
                        && (lbl_80200534 != v[0] || lbl_80200534 != v[2])) {
                        f32 s, c;
                        v[1] = lbl_80200534;
                        t = PSVECMag(v);
                        if (lbl_80200534 != t) {
                            t = lbl_80200584 / t;
                            v[0] *= t;
                            v[1] *= t;
                            v[2] *= t;
                        }
                        s = (f32)((f64)f31 * (f64)(f29 / f30));
                        c = (f32)(-(f64)f31 * (f64)(f28 / f30));
                        u[0] = v[0] * s;
                        u[1] = v[1] * s;
                        u[2] = v[2] * s;
                        w[0] = v[0] * c;
                        w[1] = v[1] * c;
                        w[2] = v[2] * c;
                    } else {
                        v[0] = F32_(*(u8 **)(*(u8 **)(a->unk108 + 0x38) + 0xA8), 0x6C);
                        v[1] = lbl_80200534;
                        v[2] = -F32_(*(u8 **)(*(u8 **)(a->unk108 + 0x38) + 0xA8), 0x4C);
                        if (a->flags124 & 0x400000) {
                            f29 *= lbl_80200580;
                        }
                        t = (f32)((f64)f31 * (f64)(f29 / f30));
                        u[0] = v[0] * t;
                        u[1] = v[1] * t;
                        u[2] = v[2] * t;
                        v[0] = F32_(*(u8 **)(*(u8 **)(o->unk108 + 0x38) + 0xA8), 0x6C);
                        v[1] = lbl_80200534;
                        v[2] = -F32_(*(u8 **)(*(u8 **)(o->unk108 + 0x38) + 0xA8), 0x4C);
                        if (o->flags124 & 0x400000) {
                            f28 *= lbl_80200580;
                        }
                        t = (f32)((f64)f31 * (f64)(f28 / f30));
                        w[0] = v[0] * t;
                        w[1] = v[1] * t;
                        w[2] = v[2] * t;
                    }
                    fn_800125D4(a->unk108, u);
                    fn_800125D4(o->unk108, w);
                    fn_80012B20((char *)a->unk108);
                    fn_80012B20((char *)o->unk108);
                }
        }
    }
}

s32 fn_80034B90(void *arg, f32 *v) {
    extern f32 lbl_80200534, lbl_80200584, lbl_802005E8, lbl_802005EC, lbl_802005F0;
    extern f64 lbl_802005E0;
    extern u32 fn_80017C74(void *, s32, s32, s32, void *);
    extern void fn_80017730(void *);
    extern void fn_80017210(void *, s32, s32);
    extern s32 fn_80006BA0(f32 *);
    extern f32 PSVECMag(void *);
    extern s32 fn_800083E8(s32);
    extern u8 lbl_801A8D78[];
    extern char lbl_801AA480[];
    s32 pad[22];
    f32 a[6];
    f32 best;
    f32 zero;
    f64 d;
    f32 *dir;
    u8 *g;
    s32 r30 = 0;
    s32 r29 = 0;
    u8 *p = arg;
    void *buf;
    s32 i, end;

    if (p == NULL) {
        return 0;
    }
    if (!(*(u32 *)(p + 0x120) & 0x100000) && !(*(u32 *)(*(u8 **)(p + 0x38) + 0x120) & 0x40000000)) {
        if (*(u32 *)(p + 0x120) & 0x4000000) {
            r30 = 1;
        }
        if ((*(u32 *)(p + 0x120) & 0x8000) && (*(u32 *)(p + 0x120) & 0x800)) {
            r30 = 1;
        }
    } else if (!(*(u32 *)(p + 0x128) & 0x10000000)) {
        r30 = 1;
    }
    if (*(u32 *)(p + 0x128) & 0x100000) {
        return 0;
    }
    if (*(u32 *)p & 0x8000) {
        u8 **q = (u8 **)((u8 *)&lbl_801AAFF8 + 0x664);
        fn_80017210(*(u8 **)(*(u8 **)(*q + 0x2C) + 0x48), 3, 0x4000);
        fn_80017210(*(u8 **)(*(u8 **)(*q + 0x2C) + 0x48), 2, 0x8000);
        fn_80017210(*(u8 **)(*(u8 **)(*q + 0x2C) + 0x4C), 3, 0x4000);
        fn_80017210(*(u8 **)(*(u8 **)(*q + 0x2C) + 0x4C), 2, 0x8000);
    }
    if (*(u32 *)p & 0x10000) {
        u8 **q = (u8 **)((u8 *)&lbl_801AAFF8 + 0x664);
        fn_80017210(*(u8 **)(*(u8 **)(*q + 0x2C) + 0x48), 2, 0x4000);
        fn_80017210(*(u8 **)(*(u8 **)(*q + 0x2C) + 0x48), 3, 0x8000);
        fn_80017210(*(u8 **)(*(u8 **)(*q + 0x2C) + 0x4C), 2, 0x4000);
        fn_80017210(*(u8 **)(*(u8 **)(*q + 0x2C) + 0x4C), 3, 0x8000);
    }
    buf = lbl_801AA480 + 0x18;
    g = lbl_801A8D78;
    *(u32 *)(*(u8 **)(*(u8 **)(p + 0x150) + 0x3C) + 0x100) &= ~1;
    if (fn_80017C74(*(void **)(p + 0x150), 4, 2, 0, buf) != 0) {
        fn_80017730(buf);
        if (!(__fabs(*(f32 *)(g + 0xF60)) < lbl_802005E0) || !(__fabs(*(f32 *)(g + 0xF68)) < lbl_802005E0)) {
            *(u32 *)(p + 0x134) |= 2;
        }
    }
    if (*(u32 *)(p + 0x120) & 0x11) {
        i = 0;
        end = 1;
    } else {
        i = 1;
        end = 4;
    }
    for (; i < end; i++) {
        *(u32 *)(*(u8 **)(*(u8 **)(p + 0x150) + 0x3C) + (i << 6)) &= ~1;
        if (fn_80017C74(*(void **)(p + 0x150), i, 0x1000, 0, buf) != 0) {
            r29 = 1;
            break;
        }
    }
    if (r29 != 0) {
        if (*(u32 *)(p + 0x120) & 0x80008000) {
            if (*(u32 *)(p + 0x120) & 0x4000000) {
                if ((*(u32 *)p & 0x10) && (*(u32 *)p & 0x4000)) {
                    *(u32 *)(g + 0x60) = 1;
                    *(s32 *)(g + 0x64) = 0x3E8;
                    *(u32 *)(g + 0x68) = 3;
                    fn_800083E8(0x200);
                } else {
                    *(u32 *)(g + 0x60) = 1;
                    *(s32 *)(g + 0x64) = *(s32 *)(p + 0x81C) / 20;
                    *(u32 *)(g + 0x68) = 2;
                    if (*(s32 *)(g + 0x64) < 5) {
                        *(s32 *)(g + 0x64) = 5;
                    }
                    fn_800083E8(0x200);
                }
            } else if (*(u32 *)(p + 0x120) & 0x800) {
                f32 l = PSVECMag(p + 0x1FC);
                *(u32 *)(g + 0x60) = 1;
                *(s32 *)(g + 0x64) = (s32)(lbl_802005E8 * ((f32)*(s32 *)(p + 0x81C) * l));
                *(u32 *)(g + 0x68) = 1;
                if (*(s32 *)(g + 0x64) != 0) {
                    fn_800083E8(0x200);
                }
            } else {
                f32 l = PSVECMag(p + 0x1FC);
                *(u32 *)(g + 0x60) = 1;
                *(s32 *)(g + 0x64) = (s32)(lbl_802005E8 * ((f32)*(s32 *)(p + 0x81C) * l));
                *(u32 *)(g + 0x68) = 0;
                if (*(s32 *)(g + 0x64) != 0) {
                    fn_800083E8(0x200);
                }
            }
        }
    } else {
        *(u32 *)(p + 0x134) |= 4;
    }
    best = lbl_80200534;
    a[0] = best;
    a[1] = best;
    a[2] = best;
    if (*(u32 *)(p + 0x120) & 0x11) {
        i = 0;
        end = 1;
    } else {
        i = 1;
        end = 4;
    }
    zero = lbl_80200534;
    d = lbl_802005E0;
    dir = (f32 *)(g + 0xF60);
    for (; i < end; i++) {
        *(u32 *)(*(u8 **)(*(u8 **)(p + 0x150) + 0x3C) + (i << 6)) &= ~1;
        if (fn_80017C74(*(void **)(p + 0x150), i, 2, 0, buf) != 0) {
            fn_80017730(buf);
            dir[1] = zero;
            if (!(__fabs(dir[0]) < d) || !(__fabs(*(f32 *)(g + 0xF68)) < d)) {
                f32 l = PSVECMag(dir);
                if (best < l) {
                    best = l;
                    a[0] = dir[0];
                    a[1] = dir[1];
                    a[2] = dir[2];
                }
            }
        }
    }
    if (lbl_80200534 != best) {
        f32 l;
        if ((*(u32 *)(p + 0x134) & 4) && r30 != 0) {
            return 0;
        }
        *(u32 *)(p + 0x134) |= 1;
        v[0] += a[0];
        v[1] += a[1];
        v[2] += a[2];
        l = PSVECMag(v);
        if (lbl_80200534 != l) {
            l = lbl_80200584 / l;
            *(f32 *)(p + 0x168) = v[0] * l;
            *(f32 *)(p + 0x16C) = v[1] * l;
            *(f32 *)(p + 0x170) = v[2] * l;
        }
        *(f32 *)(p + 0x158) = v[0];
        *(f32 *)(p + 0x15C) = v[1];
        *(f32 *)(p + 0x160) = v[2];
        a[0] = *(f32 *)(p + 0x168) * lbl_802005EC;
        a[1] = *(f32 *)(p + 0x16C) * lbl_802005EC;
        a[2] = *(f32 *)(p + 0x170) * lbl_802005EC;
        *(f32 *)(p + 0x158) += a[0];
        *(f32 *)(p + 0x15C) += a[1];
        *(f32 *)(p + 0x160) += a[2];
        *(f32 *)(p + 0x158) += *(f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(p + 0x108) + 0x38) + 0x2C4) + 0x50);
        *(f32 *)(p + 0x15C) += *(f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(p + 0x108) + 0x38) + 0x2C4) + 0x60);
        *(f32 *)(p + 0x160) += *(f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(p + 0x108) + 0x38) + 0x2C4) + 0x70);
        if (!(__fabs(*(f32 *)(p + 0x1FC)) < lbl_802005E0) || !(__fabs(*(f32 *)(p + 0x204)) < lbl_802005E0)) {
            a[3] = *(f32 *)(p + 0x1FC);
            a[4] = lbl_80200534;
            a[5] = *(f32 *)(p + 0x204);
            l = PSVECMag(a + 3);
            if (lbl_80200534 != l) {
                l = lbl_80200584 / l;
                a[3] *= l;
                a[4] *= l;
                a[5] *= l;
            }
            if (a[3] * *(f32 *)(p + 0x168) + a[4] * *(f32 *)(p + 0x16C) + a[5] * *(f32 *)(p + 0x170) < lbl_802005F0) {
                *(u32 *)(p + 0x124) |= 0x1000000;
            }
            *(s32 *)(p + 0x178) = (s16)(fn_80006BA0((f32 *)(p + 0x168)) + 0x8000 - fn_80006BA0(a + 3));
        }
        return 1;
    }
    *(u32 *)(p + 0x134) &= ~4;
    return 0;
}

s32 fn_8003534C(void *arg) {
    extern f32 lbl_80200530, lbl_80200534, lbl_80200538, lbl_80200550, lbl_80200554, lbl_80200558, lbl_80200584, lbl_802005EC, lbl_802005F0;
    extern f64 lbl_80200540, lbl_80200548, lbl_802005E0;
    extern u32 fn_80017C74(void *, s32, s32, s32, void *);
    extern void fn_80017730(void *);
    extern s32 fn_80006BA0(f32 *);
    extern void fn_800125D4(void *, f32 *);
    extern void fn_80012B20(void *);
    extern f32 PSVECMag(void *);
    extern s32 fn_8008F5E8(s32, s32, s32, s32);
    extern u8 lbl_801A8D78[];
    extern char lbl_801AA480[];
    extern f32 *lbl_801FF46C;
    u8 *p = arg;
    f32 a[9];
    f32 len;
    f32 *dir;
    u8 *g;
    void *buf;
    u8 *q;
    s32 idx;
    f32 c22, c23, c26, c27, c28;
    f64 c24, c25, c30;
    s32 pad[8];

    if (p == NULL) {
        return 0;
    }
    g = lbl_801A8D78;
    len = lbl_80200534;
    a[6] = len;
    a[7] = len;
    buf = lbl_801AA480 + 0x18;
    dir = (f32 *)(g + 0xF60);
    a[8] = len;
    a[0] = len;
    a[1] = len;
    a[2] = len;
    c22 = lbl_80200530;
    c23 = lbl_80200538;
    c24 = lbl_80200540;
    c25 = lbl_80200548;
    c26 = lbl_80200550;
    c27 = lbl_80200554;
    c28 = lbl_80200558;
    c30 = lbl_802005E0;
    *(u32 *)(*(u8 **)(*(u8 **)(p + 0x150) + 0x3C)) &= ~1;
    if (fn_80017C74(*(void **)(p + 0x150), 0, 4, 0, buf) != 0) {
        fn_80017730(buf);
        if (!(*(u32 *)p & 0x400000)) {
            if (**(u32 **)(g + 0x864) & 4) {
                *(u32 *)p |= 0x400000;
                *(u32 *)p |= 0x800;
                switch (*(u32 *)(p + 0x130) & 0xC) {
                case 8:
                    *(s32 *)(p + 0x228) = 0x59;
                    break;
                case 4:
                    *(s32 *)(p + 0x228) = 0x58;
                    break;
                }
                q = *(u8 **)(p + 0x38);
                *(f32 *)(p + 0x1D8) = c22;
                *(f32 *)(p + 0x1D4) = len;
                *(f32 *)(p + 0x1C0) = c23;
                idx = (((0x41 - *(s16 *)(q + 0x144)) * 0x7400) / 64 + 2) >> 2;
                *(f32 *)(p + 0x1BC) = c24 * -*(f32 *)((char *)lbl_801FF46C + (((idx + 0x1000) * 4) & 0xFFFC));
                *(f32 *)(p + 0x1C8) = c25 * -*(f32 *)((char *)lbl_801FF46C + ((idx * 4) & 0xFFFC));
                if ((*(u32 *)(q + 0x20) & 0xF0) && (*(u32 *)(q + 0x12C) & 0x480000)) {
                    *(f32 *)(p + 0x1BC) = c26 * *(f32 *)(p + 0x1BC) * c27;
                }
                *(f32 *)(p + 0x1BC) = (c28 * *(f32 *)(p + 0x1BC)) / (f32)(*(s32 *)(p + 0x81C) + 0xFA0);
                *(f32 *)(p + 0x1C8) = (c28 * *(f32 *)(p + 0x1C8)) / (f32)(*(s32 *)(p + 0x81C) + 0xFA0);
                fn_8008F5E8(0x300, 0x11B, 0x7F00, 5);
                fn_8008F5E8(0x300, 0x40B, 0x7F00, 1);
                fn_8008F5E8(0x303, 0x40B, 0x7F00, 0x3C);
            }
        } else if (!(*(u32 *)(p + 0x124) & 0x40000)) {
            *(u32 *)p &= ~0x400000;
        }
        if (!(__fabs(dir[0]) < c30) || !(__fabs(dir[2]) < c30)) {
            dir[1] = len;
            {
                f32 l = PSVECMag(dir);
                if (len < l) {
                    len = l;
                    a[0] = dir[0];
                    a[1] = dir[1];
                    a[2] = dir[2];
                }
            }
        }
    }
    if (lbl_80200534 != len) {
        *(u32 *)(p + 0x134) |= 1;
        a[6] += a[0];
        a[7] += a[1];
        a[8] += a[2];
        {
            f32 l = PSVECMag(a + 6);
            if (lbl_80200534 != l) {
                l = lbl_80200584 / l;
                *(f32 *)(p + 0x168) = a[6] * l;
                *(f32 *)(p + 0x16C) = a[7] * l;
                *(f32 *)(p + 0x170) = a[8] * l;
            }
        }
        *(f32 *)(p + 0x158) = a[6];
        *(f32 *)(p + 0x15C) = a[7];
        *(f32 *)(p + 0x160) = a[8];
        a[0] = *(f32 *)(p + 0x168) * lbl_802005EC;
        a[1] = *(f32 *)(p + 0x16C) * lbl_802005EC;
        a[2] = *(f32 *)(p + 0x170) * lbl_802005EC;
        *(f32 *)(p + 0x158) += a[0];
        *(f32 *)(p + 0x15C) += a[1];
        *(f32 *)(p + 0x160) += a[2];
        *(f32 *)(p + 0x158) += *(f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(p + 0x108) + 0x38) + 0x2C4) + 0x50);
        *(f32 *)(p + 0x15C) += *(f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(p + 0x108) + 0x38) + 0x2C4) + 0x60);
        *(f32 *)(p + 0x160) += *(f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(p + 0x108) + 0x38) + 0x2C4) + 0x70);
        if (!(__fabs(*(f32 *)(p + 0x1FC)) < lbl_802005E0) || !(__fabs(*(f32 *)(p + 0x204)) < lbl_802005E0)) {
            f32 l;
            a[3] = *(f32 *)(p + 0x1FC);
            a[4] = lbl_80200534;
            a[5] = *(f32 *)(p + 0x204);
            l = PSVECMag(a + 3);
            if (lbl_80200534 != l) {
                l = lbl_80200584 / l;
                a[3] *= l;
                a[4] *= l;
                a[5] *= l;
            }
            if (a[3] * *(f32 *)(p + 0x168) + a[4] * *(f32 *)(p + 0x16C) + a[5] * *(f32 *)(p + 0x170) < lbl_802005F0) {
                *(u32 *)(p + 0x124) |= 0x1000000;
            }
            *(s32 *)(p + 0x178) = (s16)(fn_80006BA0((f32 *)(p + 0x168)) + 0x8000 - fn_80006BA0(a + 3));
        }
        fn_800125D4(*(void **)(p + 0x108), a + 6);
        fn_80012B20(*(void **)(p + 0x108));
        return 1;
    }
    return 0;
}

void fn_800358AC(void *a_, s32 arg1) {
    f32 tmp[3];
    f32 v1[3];
    f32 v2[3];
    s32 r3;
    s32 r31;
    s32 r30;
    BtlObjC *b;
    BtlObjC *a = a_;

    b = a->other;
    a->flags124 &= ~0x1000000;
    a->flags134 &= ~7;
    b->flags124 &= ~0x1000000;
    b->flags134 &= ~7;
    if (*(u32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x2C) != 0) {
        r31 = 0;
        r30 = 0;
        v1[0] = 0.0f;
        v1[1] = 0.0f;
        v1[2] = 0.0f;
        v2[0] = 0.0f;
        v2[1] = 0.0f;
        v2[2] = 0.0f;
        if (a->flags124 & 0x80000) {
            fn_8003534C(a);
        } else {
            r31 = fn_80034B90(a, v1);
        }
        if (b->flags124 & 0x80000) {
            fn_8003534C(b);
        } else {
            r30 = fn_80034B90(b, v2);
        }
        if (r31 != 0 || r30 != 0) {
            r3 = 1;
            if (!fn_pairTest(a, b)) {
                if (!fn_pairTest(b, a)) {
                    r3 = 0;
                }
            }
            if (r3 != 0) {
                v1[0] += v2[0];
                v1[1] += v2[1];
                v1[2] += v2[2];
                fn_800125D4(a->unk108, v1);
                fn_80012B20((char *)a->unk108);
                fn_800125D4(b->unk108, v1);
                fn_80012B20((char *)b->unk108);
                return;
            }
            r3 = 0;
            if (a->unk1A4 < 0.0) {
                if (r31 != 0) {
                    r3 = 1;
                    if (!(a->flags120 & 0x8000) && !(a->flags124 & 0x800000)) {
                        r3 = 0;
                    }
                    if (r3 != 0 && (a->flags0 & 0x8000) && (b->flags0 & 0x10000)) {
                        r3 = 0;
                    }
                }
                if (r30 != 0) {
                    r3 = 1;
                    if (!(b->flags120 & 0x8000) && !(b->flags124 & 0x800000)) {
                        r3 = 0;
                    }
                    if (r3 != 0 && (b->flags0 & 0x8000) && (a->flags0 & 0x10000)) {
                        r3 = 0;
                    }
                }
            }
            if (r3 != 0) {
                if (r31 == 0) {
                    v1[0] = 0.0f;
                    v1[1] = 0.0f;
                    v1[2] = 0.0f;
                }
                if (r30 == 0) {
                    v2[0] = 0.0f;
                    v2[1] = 0.0f;
                    v2[2] = 0.0f;
                }
                if (a->flags120 & 0x8000) {
                    fn_800125D4(a->unk108, v1);
                    fn_80012B20((char *)a->unk108);
                } else {
                    tmp[0] = 0.5f * v2[0];
                    tmp[1] = 0.5f * v2[1];
                    tmp[2] = 0.5f * v2[2];
                    tmp[0] += v1[0];
                    tmp[1] += v1[1];
                    tmp[2] += v1[2];
                    fn_800125D4(a->unk108, tmp);
                    fn_80012B20((char *)a->unk108);
                }
                if (b->flags120 & 0x8000) {
                    fn_800125D4(b->unk108, v2);
                    fn_80012B20((char *)b->unk108);
                } else {
                    tmp[0] = 0.5f * v1[0];
                    tmp[1] = 0.5f * v1[1];
                    tmp[2] = 0.5f * v1[2];
                    tmp[0] += v2[0];
                    tmp[1] += v2[1];
                    tmp[2] += v2[2];
                    fn_800125D4(b->unk108, tmp);
                    fn_80012B20((char *)b->unk108);
                }
            } else {
                if (r31 != 0) {
                    fn_800125D4(a->unk108, v1);
                    fn_80012B20((char *)a->unk108);
                }
                if (r30 != 0) {
                    fn_800125D4(b->unk108, v2);
                    fn_80012B20((char *)b->unk108);
                }
            }
        }
    }
}

extern char lbl_8017E4D8[];
void fn_80035CB0(char *arg0, s32 unused) {
    fn_80008924(lbl_8017E4D8, *(s32 *)(arg0 + 0x13C), *(s32 *)(arg0 + 0x140), *(s16 *)(arg0 + 0x144), *(s16 *)(arg0 + 0x146));
}

void fn_80035CF0(u8 *arg0) {
    extern void PSMTXRotRad(void *, s32, f32);
    extern void PSMTXConcat(void *, void *, void *);
    extern void fn_800AF6D4(s32, void *, void *, f32, f32);
    extern void fn_800AF7A8(s32, void *, void *, f32, f32);
    extern void fn_800AF878(s32, void *, s32, s32, f32);
    extern void fn_800B0AE8(void *, void *);
    extern void fn_800B0B04(void *, void *);
    extern f32 fn_800B0B30(u32, f32);
    extern f32 lbl_80200584;
    extern f32 lbl_80200588;
    extern f32 lbl_802005E8;
    extern f32 lbl_80200604;
    extern f32 lbl_80200608;
    extern f32 lbl_8020060C;
    extern f32 lbl_80200610;
    extern f32 lbl_80200620;
    u8 sp70[0x30];
    u8 sp40[0x30];
    u8 sp10[0x30];
    s32 pad[1];
    s32 var_r31 = 0;
    s32 mode = *(s32 *)(arg0 + 4);

    if (mode == 0) var_r31 = lbl_801AA188[0xE];
    if (mode == 1) var_r31 = lbl_801AA188[0xF];
    if (mode == 2) var_r31 = lbl_801AA188[0x10];
    if (mode == 3) var_r31 = lbl_801AA188[0x11];
    if (mode == 0) {
        if (lbl_801AA188[0x18] & 1) {
            fn_8001762C(2, 0, 0x408080C8, (LstHead *)(lbl_801AA480 + 0x18));
        }
        if (lbl_801AA188[0x18] & 2) {
            fn_8001762C(0x1000, 0, 0x808040C8, (LstHead *)(lbl_801AA480 + 0x18));
        }
        if (lbl_801AA188[0x18] & 4) {
            fn_8001762C(4, 0, 0x808080C8, (LstHead *)(lbl_801AA480 + 0x18));
        }
    }
    if (var_r31 != 0) {
        if (var_r31 & 1) {
            f32 a;
            if (fn_80031C14(arg0, *(u8 **)(arg0 + 0x38)) != 0) {
                fn_80017324(*(LstEnt **)(arg0 + 0x148), 0xFF4040C8);
            }
            fn_800B0B04(*(u8 **)(*(u8 **)(*(u8 **)(arg0 + 0x108) + 0x38) + 0xA8) + 0x44, sp70);
            fn_800AF7A8(0, sp70, (void *)0xFF0000C8, lbl_80200604, lbl_80200584);
            a = (f32)(*(s32 *)(arg0 + 0x190) + *(s32 *)(arg0 + 0x278));
            a /= lbl_80200608;
            PSMTXRotRad(sp40, 0x79, lbl_8020060C * fn_800B0B30(2, -a));
            PSMTXRotRad(sp10, 0x78, lbl_8020060C * fn_800B0B30(2, (f32)(0x4000 - *(s32 *)(arg0 + 0x280)) / lbl_80200608));
            PSMTXConcat(sp40, sp10, sp10);
            fn_800B0AE8(sp70, sp40);
            fn_800B0AE8(sp70, sp10);
            fn_800AF6D4(0, sp40, (void *)0xFF00C8, lbl_80200610, lbl_802005E8);
            {
                f32 x = (f32)(0.1 * (f32)*(s32 *)(arg0 + 0x27C) + 5.0);
                f32 y = (f32)(0.1 * (f32)*(s32 *)(arg0 + 0x284) + 5.0);
                fn_800AF7A8(0, sp10, (void *)0xFF00C8, x, lbl_80200584);
                fn_800AF7A8(0, sp10, (void *)0xFFC8, y, lbl_80200588);
            }
            fn_800AF878(0, sp70, 0x404040C8, 0x808080C8, lbl_80200620);
        }
        if (var_r31 & 2) {
            fn_80017324(*(LstEnt **)(arg0 + 0x14C), 0x4040FFC8);
        }
        if (var_r31 & 4) {
            fn_80017324(*(LstEnt **)(arg0 + 0x150), 0x40FF40C8);
        }
    }
}

void fn_80036034(u8 *p, s32 mode) {
    s32 mul;
    u8 *a;
    u8 *b;
    u8 *c;
    s16 v;
    u32 t;
    *(s32 *)(p + 0x248) = 10;
    mul = *(s32 *)(p + 0x28);
    switch (mode) {
    case 0:
        *(s32 *)(p + 0x260) = 0x1E00;
        if (*(s32 *)((u8 *)&lbl_801AAFF8 + 0x10) == 4) {
            *(s32 *)(p + 0x260) = 0x3BFF;
        }
    case 1:
    case 2:
        *(s32 *)(p + 0x240) = 0;
        *(s32 *)(p + 0x23C) = 0;
        *(s32 *)(p + 0x244) = 0;
        a = (u8 *)&lbl_801AAFF8 + 0xD2;
        v = *(s16 *)(a + *(s32 *)(p + 4) * 0x170);
        if (v != 0) {
            *(s32 *)(p + 0x240) = v;
            *(s32 *)(p + 0x23C) = v;
            *(s32 *)(p + 0x244) = v;
            *(s16 *)(a + *(s32 *)(p + 4) * 0x170) = 0;
        }
        if (*(s32 *)((u8 *)&lbl_801AAFF8 + 0x10) == 8 || *(s32 *)((u8 *)&lbl_801AAFF8 + 0x10) == 9) {
            b = (u8 *)&lbl_801AAFF8 + 0xD4;
            c = (u8 *)&lbl_801AAFF8 + 0xD6;
            *(s32 *)(p + 0x20) = *(s16 *)(b + *(s32 *)(p + 4) * 0x170);
            *(s32 *)(p + 0x260) = *(s16 *)(c + *(s32 *)(p + 4) * 0x170);
            *(s16 *)(b + *(s32 *)(p + 4) * 0x170) = 0;
            *(s16 *)(c + *(s32 *)(p + 4) * 0x170) = 0x1E00;
        }
        *(s32 *)(p + 0x250) = *(s32 *)(p + 0x250) * mul / 100;
        if (*(s32 *)(p + 0x260) == -1) {
            *(s32 *)(p + 0x260) = 0;
        }
        break;
    case 3:
        *(s32 *)(p + 0x250) = *(s32 *)(p + 0x250) * mul / 100;
        t = *(u32 *)(p + 0x250);
        *(u32 *)(p + 0x240) = t;
        *(u32 *)(p + 0x23C) = t;
        *(u32 *)(p + 0x244) = t;
        if (*(s32 *)(p + 0x260) != -2) {
            *(s32 *)(p + 0x260) = 0x1E00;
        }
        *(u32 *)(p + 0x124) |= 0x200000;
        break;
    }
    if (*(s32 *)((u8 *)&lbl_801AAFF8 + 0x68C) != 0 && (*(u32 *)((u8 *)lbl_801AA12C + 0x54) & 0x800)) {
        *(s32 *)(p + 0x260) = -2;
    }
    if (*(s32 *)((u8 *)&lbl_801AAFF8 + 0x68C) != 0 && (*(u32 *)((u8 *)lbl_801AA12C + 0x54) & 0x3000)) {
        *(s32 *)(p + 0x260) = 0x3BFF;
    }
}

void fn_80036224(void *arg0) {
    M2C_UNK fn_80036034();
    M2C_FIELD(arg0, s32 *, 0x24C) = 0;
    M2C_FIELD(arg0, s32 *, 0x254) = 0;
    M2C_FIELD(arg0, s32 *, 0x258) = 0;
    M2C_FIELD(arg0, s32 *, 0x25C) = 0;
    M2C_FIELD(arg0, s32 *, 0x264) = 0;
    fn_80036034();
}

s32 fn_8003625C(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x260) >= 0x1E00;
}

s32 fn_80036278(void *arg0) {
    if ((s32) M2C_FIELD(arg0, s32 *, 0x260) < 0) {
        return 0;
    }
    return 1;
}
