/* 0x80166074-0x80169FBC. File name from an assert. */
#include "common.h"

extern f32 atan2(f32, f32);
extern void HSD_JObjSetupMatrixSub(void *);
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern f32 lbl_80201EF0;
extern f32 lbl_80201EF4;
extern f32 lbl_80201EF8;
extern f32 lbl_80201EFC;
extern f64 lbl_80201F00;
extern f64 lbl_80201F08;
extern f64 lbl_80201F10;
extern f64 lbl_80201F18;
extern void __assert(void *, int, void *);
typedef struct RefObj { u8 pad[4]; u16 refs; } RefObj;
extern RefObj *lbl_801FCC78[8];
void __assert(void *, int, void *);
extern char lbl_801A838C[];
extern char lbl_801FF420;
s32 fn_80170C50(s32 arg0);
typedef struct VT58 { s32 pad0; void (*cb)(void *); } VT58;
typedef struct Own { u8 pad0[0x50]; s32 cnt; u8 pad54[4]; VT58 *vt; } Own;
typedef struct E2 { struct E2 *next; u32 flags; u8 pad8[0x11]; u8 id; u8 pad1a[2]; u16 x1c; u16 x1e; u8 pad20[0x68]; Own *own; void *x8c; } E2;
typedef struct PoolNode {
    char pad0[4];
    struct PoolNode *unk4;
    int unk8;
    int unkC;
} PoolNode;
void HSD_JObjUnref(void *arg0);
void HSD_JObjSetupMatrixSub(void *arg0);
extern void HSD_JObjSetupMatrixSub(void *);
f32 cos(f32);
f32 sin(f32);
extern void HSD_JObjSetupMatrixSub(void *);
f32 HSD_Randf(void);
void __assert(void *a, int b, void *c);

struct PoolNode *next;

u8 pad[0x19];
void fn_80166074(E2 *arg0) {
    extern E2 *fn_80170C50(u8);
    extern void HSD_JObjUnref(void *);
    extern void psRemoveParticleAppSRT(void *);
    extern void fn_80170B7C(void *, void *);
    E2 *prev = NULL;
    E2 *cur;
    u16 key;
    u8 id = arg0->id;
    key = arg0->x1c;
    cur = fn_80170C50(id);
    while (cur != NULL) {
        E2 *next = cur->next;
        if (cur->x1e == key && cur->own != NULL && cur->own == (Own *)arg0) {
            if (cur->own != NULL) {
                cur->own->cnt--;
            }
            if (cur->x8c != NULL) {
                psRemoveParticleAppSRT(cur);
            }
            if (cur->flags & 0x8000) {
                void **slot = (void **)((u8 *)lbl_801FCC78 + ((cur->flags >> 10) & 0x1C));
                if (*slot != NULL) {
                    HSD_JObjUnref(*slot);
                    *slot = NULL;
                }
            }
            fn_80170B7C(cur, prev);
            if (cur->own != NULL && cur->own->vt != NULL && cur->own->vt->cb != NULL) {
                cur->own->vt->cb(cur);
            }
        } else {
            prev = cur;
        }
        cur = next;
    }
}

void fn_80166184(s32 arg0) {
    extern s32 lbl_80200050;
    lbl_80200050 = arg0;
}

void psSetUserFunc(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x58) = arg1;
}

extern char lbl_801FF410[8];
extern char lbl_801FF418[8];
void HSD_JObjSetupMatrixSub(void *);
void fn_80166194(void *arg0) {
    char *p = arg0;
    char *o;
    if (p != NULL && !(*(u32 *)(p + 4) & 0x800) && (*(u16 *)(p + 0x16) & 0x200) && (o = *(char **)(p + 0x10)) != NULL) {
        if (o != NULL) {
            u32 fl;
            s32 r;
            if (o == NULL) {
                __assert(lbl_801FF410, 0x232, lbl_801FF418);
            }
            fl = *(u32 *)(o + 0x14);
            r = (!(fl & 0x800000) && (fl & 0x40));
            if (r != 0) {
                HSD_JObjSetupMatrixSub(o);
            }
        }
        if ((*(u16 *)(p + 0x16) & 0x100) && *(char **)(p + 0x54) != NULL) {
            if (*(char **)(*(char **)(p + 0x54) + 4) == p) {
                *(f32 *)(*(char **)(p + 0x54) + 8) = *(f32 *)(*(char **)(p + 0x10) + 0x50);
                *(f32 *)(*(char **)(p + 0x54) + 0xc) = *(f32 *)(*(char **)(p + 0x10) + 0x60);
                *(f32 *)(*(char **)(p + 0x54) + 0x10) = *(f32 *)(*(char **)(p + 0x10) + 0x70);
            }
        } else {
            *(f32 *)(p + 0x24) = *(f32 *)(*(char **)(p + 0x10) + 0x50);
            *(f32 *)(p + 0x28) = *(f32 *)(*(char **)(p + 0x10) + 0x60);
            *(f32 *)(p + 0x2c) = *(f32 *)(*(char **)(p + 0x10) + 0x70);
        }
    }
}

extern f32 atan2(f32, f32);
void fn_801662A8(void *arg0, f32 farg0) {
    f32 *v = arg0;
    f32 sp28, sp24;
    volatile f32 sp20;
    f32 pad[4];
    f32 x = v[0xB];
    f32 z = v[0xC];
    f32 y = v[0xD];
    f32 s1, c1, s2, c2, t, a, b, q, w;
    f32 ang;

    sp28 = y;
    *(u32 *)&sp28 &= 0x7FFFFFFF;
    if (sp28 < lbl_80201EF0) {
        if (z >= lbl_80201EF4) {
            ang = lbl_80201EF8;
        } else {
            ang = lbl_80201EFC;
        }
    } else {
        ang = atan2(z, y);
    }
    s1 = sin(ang);
    c1 = cos(ang);
    t = z * s1 + y * c1;
    sp24 = t;
    *(u32 *)&sp24 &= 0x7FFFFFFF;
    if (sp24 < lbl_80201EF0) {
        if (x >= lbl_80201EF4) {
            ang = lbl_80201EF8;
        } else {
            ang = lbl_80201EFC;
        }
    } else {
        ang = atan2(x, t);
    }
    s2 = sin(ang);
    c2 = cos(ang);
    x = y * y + (x * x + z * z);
    if (x > lbl_80201EF4) {
        f64 r0 = __frsqrte(x);
        r0 = lbl_80201F00 * r0 * (lbl_80201F08 - ((f64) x * (r0 * r0)));
        r0 = lbl_80201F00 * r0 * (lbl_80201F08 - ((f64) x * (r0 * r0)));
        r0 = lbl_80201F00 * r0 * (lbl_80201F08 - ((f64) x * (r0 * r0)));
        sp20 = (f32) ((f64) x * r0);
        x = sp20;
    }
    {
        f64 d2 = lbl_80201F18 * HSD_Randf();
        f32 ang2;
        f32 g;
        w = farg0;
        ang2 = (f32) (lbl_80201F10 * d2);
        g = x * sin(w);
        b = g * sin(ang2);
        a = g * cos(ang2);
        q = x * cos(w);
        v[0xB] = a * c2 + q * s2;
        v[0xC] = c2 * (q * s1) + (s2 * (-a * s1) + b * c1);
        v[0xD] = c2 * (q * c1) + (s2 * (-a * c1) - b * s1);
    }
}

extern f32 lbl_80201EF4;
s32 applyForceJObj(void *arg0, void *arg1, f32 farg0, f32 farg1) {
    f32 dx, dy, dz, d, t;
    s32 flags;
    s32 r;
    if (arg1 == NULL || farg1 < lbl_80201EF4) {
        return 0;
    }
    if (arg1 != NULL) {
        if (arg1 == NULL) {
            __assert(lbl_801FF410, 0x232, lbl_801FF418);
        }
        flags = *(s32 *)((char *)arg1 + 0x14);
        r = (!(flags & 0x800000) && (flags & 0x40));
        if (r != 0) {
            HSD_JObjSetupMatrixSub(arg1);
        }
    }
    dx = *(f32 *)((char *)arg1 + 0x50) - *(f32 *)((char *)arg0 + 0x40);
    dy = *(f32 *)((char *)arg1 + 0x60) - *(f32 *)((char *)arg0 + 0x44);
    dz = *(f32 *)((char *)arg1 + 0x70) - *(f32 *)((char *)arg0 + 0x48);
    d = dz * dz + (dx * dx + dy * dy);
    if (d <= farg1 * farg1) {
        return 1;
    }
    if (lbl_80201EF4 == d) {
        return 0;
    }
    t = farg0 / d;
    *(f32 *)((char *)arg0 + 0x2C) += t * dx;
    *(f32 *)((char *)arg0 + 0x30) += t * dy;
    *(f32 *)((char *)arg0 + 0x34) += t * dz;
    return 0;
}

void fn_80169EEC(u32 arg0) {
    void **next;
    void **cur;
    void **prev;
    s32 i;
    s32 pad[4];
    for (i = 0; i < 16; i++, arg0 >>= 1) {
        if (!(arg0 & 0x10000)) {
            prev = NULL;
            cur = (void **)fn_80170C50(i);
            while (cur != NULL) {
                void **r;
                next = *cur;
                r = (void **)fn_80166628(cur, prev);
                if (next != NULL) {
                    if (*cur == next) {
                        prev = cur;
                    } else if (r != next) {
                        prev = r;
                        while (*prev != next) {
                            if (prev == NULL) {
                                __assert(lbl_801A838C, 0x5A4, &lbl_801FF420);
                            }
                            prev = *prev;
                        }
                    }
                }
                cur = next;
            }
        }
    }
}
