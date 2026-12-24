/* 0x80165028-0x80166074. File name from an assert. */
#include "common.h"

extern s32 *tbl;
typedef struct RelocEnt {
    u32 count;
    u32 type;
    u8 pad[0xC];
    u16 unk14;
    u16 unk16;
    u32 slots[1];
} RelocEnt;
typedef struct Obj801657 {
    u8 pad0[4];
    u32 u4;
    u8 u8_;
    u8 u9;
    u8 uA;
    u8 uB;
    s16 uC;
    s16 uE;
    s16 u10;
    u8 u12, u13, u14, u15, u16, u17, u18, u19;
    u16 u1A;
    u8 pad1C;
    u8 u1D;
    u16 u1E;
    u32 u20;
    s16 u24;
    s16 u26;
    s16 pad28;
    s16 u2A;
    f32 u2C, u30, u34, u38, u3C, u40, u44, u48, u4C, u50;
    s16 u54;
    u8 u56, u57, u58, u59;
    s16 u5A, u5C, u5E;
    u8 pad60[4];
    f32 u64;
    s16 u68, u6A;
    u8 pad6C[8];
    s16 u74, u76, u78;
    u8 pad7A[2];
    u8 u7C, u7D, u7E, u7F;
    f32 u80x;
    f32 u84;
    void *u88;
    s32 u8C;
    s32 u90;
    s32 u94;
} Obj801657;
typedef struct Par801657 {
    u8 pad[0x1C];
    u16 u1C;
    u8 pad1E[0x32];
    s32 u50;
    void *u54;
    void (**u58)(void *);
} Par801657;
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
typedef struct { s32 a[64]; s32 b[64]; void *c[64]; void *d[64]; s32 e[64]; void *f[64]; } Tbl80165028;
typedef struct RefObj { u8 pad[4]; u16 refs; } RefObj;
extern RefObj *lbl_801FCC78[8];
extern char lbl_801A8120[];
extern char lbl_801A812C[];
void __assert(void *, int, void *);
extern u16 lbl_80200058;
extern u16 lbl_8020005E;
s32 fn_80170C50(s32 arg0);
typedef struct N80165 {
    u8 pad0[2];
    u16 h2;
    u16 pad4;
    u16 h6;
    s32 w8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    u8 pad20[0xC];
    f32 f2C;
    u8 pad30[0xC];
    u8 data3C[1];
} N80165;
typedef struct VT58 { s32 pad0; void (*cb)(void *); } VT58;
typedef struct Own { u8 pad0[0x50]; s32 cnt; u8 pad54[4]; VT58 *vt; } Own;
typedef struct Emitter { struct Emitter *next; u8 pad4[0x19]; u8 id; u8 pad1e[0x6A]; Own *own; void *x8c; } Emitter;
typedef struct RO { u8 pad0[2]; u16 idx; u16 u4; u16 u6; s32 u8; f32 uC; f32 u10; f32 u14; f32 u18; f32 u1C; u8 pad20[0xC]; f32 u2C; u8 pad30[0xC]; u8 u3C[1]; } RO;
extern u8 lbl_801FC678[];
extern f32 lbl_80201EE8;
typedef struct N80165B { u8 pad0[0x16]; u16 h16; } N80165B;
typedef struct PoolNode {
    char pad0[4];
    struct PoolNode *unk4;
    int unk8;
    int unkC;
} PoolNode;
void HSD_JObjUnref(void *arg0);
void __assert(void *a, int b, void *c);
extern char lbl_801A80C0[];
extern void OSPanic(void *, int, void *, ...);
void psInitDataBankLoad(s32 arg0, u16 *arg1, s32 *arg2, s32 arg3, s32 *arg4) {
    extern u8 lbl_801FC678[];
    char *str = lbl_801A80C0;
    Tbl80165028 *t = (Tbl80165028 *)lbl_801FC678;
    if (arg4 != NULL && *arg4 != *arg2) {
        OSPanic(str, 0x56, str + 0xC);
    }
    t->a[arg0] = arg3;
    t->b[arg0] = *arg2;
    t->c[arg0] = arg2 + 1;
    if (arg4 != NULL) {
        t->d[arg0] = arg4 + 1;
    } else {
        t->d[arg0] = NULL;
    }
    switch (*arg1) {
    case 0:
        t->e[arg0] = ((s32 *)arg1)[1];
        t->f[arg0] = (u8 *)arg1 + 8;
        break;
    case 0x40: case 0x41: case 0x42: case 0x43: {
        s32 a = ((s32 *)arg1)[1];
        t->e[arg0] = ((s32 *)arg1)[2] + a;
        t->f[arg0] = (u8 *)arg1 + 0xC - a * 4;
        break;
    }
    default:
        OSPanic(str, 0x74, str + 0x3C);
        break;
    }
}

void psInitDataBankLocate(u8 *arg0, s32 *arg1, s32 *arg2) {
    s32 start;
    u32 *tbl;
    u32 *e;
    s32 n;
    s32 i;
    u32 j;
    u32 *p;
    s32 end;

    switch (*(u16 *)arg0) {
    case 0:
        tbl = (u32 *)(arg0 + 8);
        end = *(s32 *)(arg0 + 4);
        start = 0;
        relocWords80165148(arg0, end);
        break;
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
        start = *(s32 *)(arg0 + 4);
        end = *(s32 *)(arg0 + 8) + start;
        tbl = (u32 *)(arg0 + 0xC) - start;
        for (i = 0; i < *(s32 *)(arg0 + 8); i++) {
            s32 *q = (s32 *)arg0 + i;
            if (q[3] != 0) {
                q[3] += (s32)arg0;
            }
        }
        break;
    }
    for (i = start; i < end; i++) {
        if (tbl[i] != 0) {
            *(u32 *)(tbl[i] + 8) &= 0xF1FFFFFF;
            *(u32 *)(tbl[i] + 8) |= 0x08000000;
        }
    }
    n = arg1[0];
    for (i = 0; i < n; i++) {
        if (arg1[i + 1] != 0) {
            arg1[i + 1] += (s32)arg1;
        }
    }
    for (i = 0; i < n; i++) {
        if (arg1[i + 1] != 0) {
            for (j = 0; j < ((RelocEnt *)arg1[i + 1])->count; j++) {
                e = &((RelocEnt *)arg1[i + 1])->slots[j];
                if (*e != 0) {
                    *e += (u32)arg1;
                }
            }
            p = (u32 *)arg1[i + 1];
            if (p[1] == 8 || p[1] - 9 <= 1) {
                if (((RelocEnt *)p)->unk16 & 1) {
                    e = &((RelocEnt *)p)->slots[p[0]];
                    if (*e != 0) {
                        *e += (u32)arg1;
                    }
                } else if (((RelocEnt *)p)->unk14 != 0) {
                    for (j = p[0]; j < ((RelocEnt *)arg1[i + 1])->count + ((RelocEnt *)arg1[i + 1])->unk14; j++) {
                        e = &((RelocEnt *)arg1[i + 1])->slots[j];
                        if (*e != 0) {
                            *e += (u32)arg1;
                        }
                    }
                } else {
                    for (j = p[0]; j < ((RelocEnt *)arg1[i + 1])->count * 2; j++) {
                        e = &((RelocEnt *)arg1[i + 1])->slots[j];
                        if (*e != 0) {
                            *e += (u32)arg1;
                        }
                    }
                }
            }
        }
    }
    if (arg2 != 0) {
        for (i = 0; i < n; i++) {
            if (arg2[i + 1] != 0) {
                arg2[i + 1] += (s32)arg2;
                p = (u32 *)arg2[i + 1];
                for (j = 0; j < p[0]; j++) {
                    if (p[j + 1] != 0) {
                        p[j + 1] += (u32)arg2;
                    }
                }
            }
        }
    }
}

void psInitDataBank(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    M2C_UNK psInitDataBankLoad(s32, s32, s32, s32, s32);
    M2C_UNK psInitDataBankLocate(s32, s32, s32);
    if (arg0 < 0x40) {
        psInitDataBankLocate(arg1, arg2, arg4);
        psInitDataBankLoad(arg0, arg1, arg2, arg3, arg4);
    }
}

void fn_8016553C(void) {
    extern void fn_801708F0(void);
    extern u8 lbl_801FC678[];
    extern s32 lbl_80200050;
    Tbl80165028 *t = (Tbl80165028 *)lbl_801FC678;
    s32 i;
    s32 *e, *b, *f, *c, *d, *a;
    s32 pad[6];
    fn_801708F0();
    lbl_8020005E = 0;
    lbl_80200058 = 0;
    e = t->e; b = t->b; f = (s32 *)t->f; c = (s32 *)t->c; d = (s32 *)t->d; a = t->a;
    for (i = 8; i != 0; i--) {
        e[0] = 0; b[0] = 0; f[0] = 0; c[0] = 0; d[0] = 0; a[0] = 0;
        e[1] = 0; b[1] = 0; f[1] = 0; c[1] = 0; d[1] = 0; a[1] = 0;
        e[2] = 0; b[2] = 0; f[2] = 0; c[2] = 0; d[2] = 0; a[2] = 0;
        e[3] = 0; b[3] = 0; f[3] = 0; c[3] = 0; d[3] = 0; a[3] = 0;
        e[4] = 0; b[4] = 0; f[4] = 0; c[4] = 0; d[4] = 0; a[4] = 0;
        e[5] = 0; b[5] = 0; f[5] = 0; c[5] = 0; d[5] = 0; a[5] = 0;
        e[6] = 0; b[6] = 0; f[6] = 0; c[6] = 0; d[6] = 0; a[6] = 0;
        e[7] = 0; b[7] = 0; f[7] = 0; c[7] = 0; d[7] = 0; a[7] = 0;
        e += 8; b += 8; f += 8; c += 8; d += 8; a += 8;
    }
    lbl_80200050 = 0;
    ((s32 *)t)[0x180] = 0;
    ((s32 *)t)[0x181] = 0;
    ((s32 *)t)[0x182] = 0;
    ((s32 *)t)[0x183] = 0;
    ((s32 *)t)[0x184] = 0;
    ((s32 *)t)[0x185] = 0;
    ((s32 *)t)[0x186] = 0;
    ((s32 *)t)[0x187] = 0;
}

void fn_8016569C(void) {
    extern void fn_80165D98(void);
    extern void fn_8016A2A4(void);
    extern void fn_801709F8(void);
    extern void fn_80165FB4(void);
    extern u8 lbl_801FC678[];
    s32 pad[2];
    s32 i;
    s32 *e, *b, *f, *c, *d, *a;
    a = (s32 *)lbl_801FC678;
    fn_80165D98();
    fn_8016A2A4();
    fn_801709F8();
    e = (s32 *)lbl_801FC678 + 0x100; b = (s32 *)lbl_801FC678 + 0x40; f = (s32 *)lbl_801FC678 + 0x140; c = (s32 *)lbl_801FC678 + 0x80; d = (s32 *)lbl_801FC678 + 0xC0;
    for (i = 0; i < 8; i++) {
        e[0] = 0; b[0] = 0; f[0] = 0; c[0] = 0; d[0] = 0; a[0] = 0;
        e[1] = 0; b[1] = 0; f[1] = 0; c[1] = 0; d[1] = 0; a[1] = 0;
        e[2] = 0; b[2] = 0; f[2] = 0; c[2] = 0; d[2] = 0; a[2] = 0;
        e[3] = 0; b[3] = 0; f[3] = 0; c[3] = 0; d[3] = 0; a[3] = 0;
        e[4] = 0; b[4] = 0; f[4] = 0; c[4] = 0; d[4] = 0; a[4] = 0;
        e[5] = 0; b[5] = 0; f[5] = 0; c[5] = 0; d[5] = 0; a[5] = 0;
        e[6] = 0; b[6] = 0; f[6] = 0; c[6] = 0; d[6] = 0; a[6] = 0;
        e[7] = 0; b[7] = 0; f[7] = 0; c[7] = 0; d[7] = 0; a[7] = 0;
        e += 8; b += 8; f += 8; c += 8; d += 8; a += 8;
    }
    fn_80165FB4();
}

Obj801657 *psGenerateParticle0(s32 arg0, u8 a1, u32 a2, s32 a3, s32 a4, u32 a5, s32 a6, s32 a7, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8, Par801657 *par, s32 flag) {
    extern void *fn_80170A94();
    extern u16 psGetNewIDNum(void);
    extern void psAttachParticleAppSRT(void *, void *);
    extern void fn_80166628(void *, s32);
    extern f32 lbl_80201EE8;
    extern f32 lbl_80201EEC;
    Obj801657 *o = fn_80170A94();
    if (o == NULL) {
        return NULL;
    }
    if (par != NULL) {
        o->u1E = par->u1C;
    } else {
        o->u1E = psGetNewIDNum();
    }
    o->u8C = 0;
    if (par != NULL && par->u54 != NULL) {
        psAttachParticleAppSRT(o, par->u54);
    }
    o->u8_ = a2;
    o->u1D = a1;
    o->u4 = a3;
    o->u9 = a4;
    o->u40 = f0;
    o->u44 = f1;
    o->u48 = f2;
    o->u2C = f3;
    o->u30 = f4;
    o->u34 = f5;
    o->u4C = f6;
    o->u38 = f7;
    o->u3C = f8;
    o->u2A = a6 + 1;
    o->u20 = a5;
    o->u26 = 0;
    o->u24 = 0;
    if (a7 != 0) {
        o->u4 |= 0x10;
    }
    o->u1A = (a5 != 0) ? 1 : 0;
    o->uA = 0;
    o->uB = 0xFF;
    o->u15 = 0xFF;
    o->u14 = 0xFF;
    o->u13 = 0xFF;
    o->u12 = 0xFF;
    o->u19 = 0;
    o->u18 = 0;
    o->u17 = 0;
    o->u16 = 0;
    o->u10 = 0;
    o->uE = 0;
    o->uC = 0;
    o->u6A = 0;
    o->u68 = 0;
    o->u56 = 0x33;
    o->u57 = 1;
    o->u58 = 0xFF;
    o->u78 = 0;
    o->u54 = 0;
    o->u5E = 0;
    o->u50 = o->u64 = lbl_80201EE8;
    o->u88 = par;
    if (par != NULL) {
        par->u50 = par->u50 + 1;
    }
    o->u59 = 0;
    o->u74 = 0;
    o->u5A = 0;
    o->u7C = 0xFF;
    o->u7D = 0xFF;
    o->u76 = 0;
    o->u5C = 0;
    o->u7E = 0xFF;
    o->u7F = 0xFF;
    o->u84 = lbl_80201EEC;
    o->u90 = 0;
    if (par != NULL && par->u58 != NULL && *par->u58 != NULL) {
        (*par->u58)(o);
    }
    o->u94 = 0;
    if (flag != 0) {
        fn_80166628(o, 0);
    }
    return o;
}

extern u8 lbl_801FC678[];
extern f32 lbl_80201EE8;
s32 fn_80165A60(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern s32 psGenerateParticle0(s32, s32, s32, s32, u16, void *, u16, u16, f32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
    extern u8 lbl_801FC678[];
    u8 *base = lbl_801FC678;
    u8 *tbl;
    N80165 *p;
    N80165B *q;
    u16 idx;
    u16 var;
    if (arg1 >= 8) {
        return 0;
    }
    if (arg2 >= 0x40) {
        return 0;
    }
    tbl = base + arg2 * 4;
    if (arg3 >= *(s32 *)(tbl + 0x400)) {
        return 0;
    }
    p = *(N80165 **)(*(u8 **)(tbl + 0x500) + arg3 * 4);
    if (p == NULL) {
        return 0;
    }
    idx = p->h2;
    q = *(N80165B **)(*(u8 **)(tbl + 0x200) + idx * 4);
    if (q != NULL) {
        var = q->h16;
    } else {
        var = 0;
    }
    return psGenerateParticle0(arg0, arg1, arg2, p->w8, idx, p->data3C, p->h6, var,
                       lbl_80201EE8, lbl_80201EE8, lbl_80201EE8, p->f14, p->f18, p->f1C, p->f2C, p->fC,
                       p->f10, 0, arg4);
}

void fn_80165B48(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8, f32 f) {
    extern void psGenerateParticle0(s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
    psGenerateParticle0(0, a0, a1, a2, a3, a4, a5, a6, f1, f2, f3, f4, f5, f6, f7, f8, f, a7, 1);
}

s32 fn_80165BC8(s32 a, s32 b, s32 c) {
    extern s32 psGenerateParticle0(s32, s32, s32, s32, u16, void *, u16, u16, f32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
    u8 *tbl = lbl_801FC678;
    u8 *base;
    RO *o;
    u16 v;
    s32 *t;
    f32 z = lbl_80201EE8;
    if (a >= 8) return 0;
    if (b >= 0x40) return 0;
    base = tbl + b * 4;
    if (c >= *(s32 *)(base + 0x400)) return 0;
    o = ((RO **)*(s32 *)(base + 0x500))[c];
    if (o == NULL) return 0;
    t = ((s32 **)*(s32 *)(base + 0x200))[o->idx];
    if (t != NULL) v = *(u16 *)((u8 *)t + 0x16); else v = 0;
    return psGenerateParticle0(0, a, b, o->u8, o->idx, o->u3C, o->u6, v, z, z, z, o->u14, o->u18, o->u1C, o->u2C, o->uC, o->u10, 0, 1);
}

void fn_80165CC0(Emitter *arg0) {
    extern Emitter *fn_80170C50(u8);
    extern void psClearPointJObj(void *);
    extern void psRemoveParticleAppSRT(void *);
    extern void fn_80170B7C(void *, void *);
    Emitter *prev = NULL;
    Emitter *cur;
    for (cur = fn_80170C50(arg0->id); cur != NULL; prev = cur, cur = cur->next) {
        if (cur == arg0) {
            if (arg0->own != NULL) {
                arg0->own->cnt--;
            }
            if (arg0->x8c != NULL) {
                psRemoveParticleAppSRT(arg0);
            }
            psClearPointJObj(cur);
            fn_80170B7C(cur, prev);
            if (arg0->own != NULL && arg0->own->vt != NULL && arg0->own->vt->cb != NULL) {
                arg0->own->vt->cb(arg0);
            }
            return;
        }
    }
}

struct PoolNode *next;

u8 idx;
void fn_80165D98(void) {
    void **next;
    void **p;
    int i;
    int tmp[2];
    for (i = 0; i < 16; i++) {
        p = (void **)fn_80170C50(i);
        while (p != NULL) {
            next = (void **)*p;
            fn_80165CC0((Emitter *)p);
            p = next;
        }
    }
}

void psSetPointJObj(s32 idx, RefObj *obj) {
    RefObj **slot;
    s32 i;
    if (idx < 0 || idx > 8) {
        return;
    }
    if (idx != 0) {
        slot = (RefObj **)((u8 *)lbl_801FCC78 + ((u32)idx << 2));
        if (*--slot != obj) {
            if (*slot != NULL) {
                HSD_JObjUnref(obj);
            }
            *slot = obj;
            if (obj != NULL) {
                obj->refs++;
                if (obj->refs == 0xFFFF) {
                    __assert(lbl_801A8120, 0x5D, lbl_801A812C);
                }
            }
        }
    } else {
        slot = lbl_801FCC78;
        for (i = 0; i < 8; i++) {
            if (*slot == obj) {
                HSD_JObjUnref(*slot);
                *slot = NULL;
            }
            slot++;
        }
    }
}

void fn_80165EF0(RefObj *obj, s32 idx) {
    s32 i;
    if (idx < 0 || idx > 8) {
        return;
    }
    for (i = 0; i < 8; i++) {
        if (lbl_801FCC78[i] == obj) {
            HSD_JObjUnref(lbl_801FCC78[i]);
            lbl_801FCC78[i] = NULL;
        }
    }
    if (idx != 0) {
        lbl_801FCC78[idx - 1] = obj;
        if (obj != NULL) {
            obj->refs++;
            if (obj->refs == 0xFFFF) {
                __assert(lbl_801A8120, 0x5D, lbl_801A812C);
            }
        }
    }
}

void fn_80165FB4(void) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (lbl_801FCC78[i] != NULL) {
            HSD_JObjUnref(lbl_801FCC78[i]);
            lbl_801FCC78[i] = NULL;
        }
    }
}

void psClearPointJObj(u8 *arg0) {
    u32 flags = *(u32 *)(arg0 + 4);
    if (flags & 0x8000) {
        RefObj **slot = (RefObj **)((u8 *)lbl_801FCC78 + ((flags >> 10) & 0x1C));
        if (*slot != NULL) {
            HSD_JObjUnref(*slot);
            *slot = NULL;
        }
    }
}
