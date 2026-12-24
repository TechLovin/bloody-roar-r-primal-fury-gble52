/* 0x80017E34-0x8001A544. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern f32 PSVECMag(void *);
typedef struct Ctx2FE4 { s32 state; s32 unk4; s16 sel; s16 pad; } Ctx2FE4;

#define C ((Ctx2FE4 *)ctx)

typedef struct { f32 x, y, z; } V3_98;

static inline void V3_98_sub(V3_98 *r, V3_98 *a, V3_98 *b) { r->x = a->x - b->x; r->y = a->y - b->y; r->z = a->z - b->z; }

static inline void V3_98_scale_to(V3_98 *r, V3_98 *a, f32 k) { r->x = a->x * k; r->y = a->y * k; r->z = a->z * k; }

static inline void V3_98_add(V3_98 *r, V3_98 *a) { r->x += a->x; r->y += a->y; r->z += a->z; }

static inline void V3_98_copy(V3_98 *r, V3_98 *a) { r->x = a->x; r->y = a->y; r->z = a->z; }


extern void PSMTXMultVec(void *, f32 *, f32 *);
static inline void V3_98_transform(V3_98 *r, void *mtx, V3_98 *a) { PSMTXMultVec(mtx, (f32 *)a, (f32 *)r); }

static inline void Vec4_set(f32 *v, f32 x, f32 y, f32 z, f32 w) { v[0] = x; v[1] = y; v[2] = z; v[3] = w; }

extern f32 PSVECSquareMag(f32 *);

#define SEG_FACE(flag, bit, A, B, C, plo, blo, bhi, clo, chi, CMP, OA, OB, OC) \
    if (flags & (flag)) { \
        do { \
            if (*(f32 *)(a + 0x2C) != lbl_802002F8) { \
                s32 n = 0; \
                if (P[A] CMP *(f32 *)(b + (plo))) n = 1; \
                if (Q[A] CMP *(f32 *)(b + (plo))) n++; \
                if (n == 0) { r30 = 1; break; } \
                if (n == 2) break; \
            } \
            { \
                f32 pl = *(f32 *)(b + (plo)); \
                f32 t = (pl - P[A]) / (Q[A] - P[A]); \
                f32 u = (Q[B] - P[B]) * t + P[B]; \
                f32 v = (Q[C] - P[C]) * t + P[C]; \
                if (!(u >= *(f32 *)(b + (blo)))) break; \
                if (!(u <= *(f32 *)(b + (bhi)))) break; \
                if (!(v >= *(f32 *)(b + (clo)))) break; \
                if (!(v <= *(f32 *)(b + (chi)))) break; \
                out[OA] = pl; out[OB] = u; out[OC] = v; \
                r31 |= (bit); \
            } \
        } while (0); \
    }

extern f32 PSVECMag(void *);
extern f32 PSVECMag(void *);
typedef struct ColObj {
    u32 flags;
    void *mtx;
    u8 pad8[4];
    void *endMtx;
    f32 vec[3];
    f32 w;
    f32 pos[3];
    f32 radius;
    f32 end[3];
    u8 pad3C[4];
} ColObj;
extern f32 lbl_802002F8;
extern f32 lbl_802002FC;
typedef struct ColList { u8 pad0[0x34]; s32 count; u8 pad38[4]; ColObj *objs; } ColList;
s32 fn_80018120(u8 *, u8 *, f32 *);
s32 fn_800182F0(u8 *, u8 *, f32 *);
s32 fn_80018AB0(u8 *, u8 *, f32 *);
s32 fn_80018E34(u8 *, u8 *, f32 *);
s32 fn_80019234(u8 *, u8 *, f32 *);
s32 fn_80019AC0(u8 *, u8 *, f32 *);
extern f32 PSVECMag(void *);
typedef struct RelocEntry {
    u32 count;
    u32 type;
    u8 pad_08[0xC];
    u16 extra;
    u16 flags;
    u32 data[1];
} RelocEntry;
typedef struct RelocTable {
    u32 count;
    RelocEntry *entries[1];
} RelocTable;
extern s32 fn_80017E34(void *, s32, s32 *);
typedef struct V3 { f32 x, y, z; } V3;
extern s32 fn_8001A3C4(s32, s32);
extern void *fn_8000F478(s32, s32);
void *fn_8000F478(s32 arg0, s32 flags);
extern void fn_8001A26C();
extern void fn_8001A3A4();
s32 fn_80017E34(void *list_, s32 arg1, s32 *a2) {
    ColList *arg0 = (ColList *)list_;
    s32 count = 0;
    ColObj *p = arg0->objs;
    s32 n = arg0->count;
    s32 i;
    f32 a, b;
    u32 fl;
    if (n == 0 || (n & 0x80000000)) {
        return 0;
    }
    if (((ColObj *)a2)->flags & 4) {
        a = lbl_802002F8;
        b = lbl_802002FC;
        for (i = 0; i < arg0->count; i++, p++) {
            fl = p->flags;
            if ((ColObj *)a2 != p && !(fl & 3)) {
                if (fl & 4) {
                    p->w = a;
                    if (fn_80018120((u8 *)a2, (u8 *)p, p->vec) != 0) count++;
                } else if (fl & 8) {
                    if (fn_80018E34((u8 *)p, (u8 *)a2, p->vec) != 0) count++;
                    p->vec[0] *= b;
                    p->vec[1] *= b;
                    p->vec[2] *= b;
                } else if (fl & 0x10) {
                    p->w = a;
                    if (fn_800182F0((u8 *)a2, (u8 *)p, p->vec) != 0) count++;
                } else if (fl & 0x20) {
                    p->w = a;
                    if (fn_80018AB0((u8 *)a2, (u8 *)p, p->vec) != 0) count++;
                }
            }
        }
    } else if (((ColObj *)a2)->flags & 8) {
        a = lbl_802002F8;
        for (i = 0; i < arg0->count; i++, p++) {
            fl = p->flags;
            if ((ColObj *)a2 != p && !(fl & 3)) {
                if (fl & 4) {
                    p->w = a;
                    if (fn_80018E34((u8 *)a2, (u8 *)p, p->vec) != 0) count++;
                } else if (fl & 8) {
                    p->w = a;
                    if (fn_80018E34((u8 *)a2, (u8 *)p, p->vec) != 0) count++;
                } else if (fl & 0x10) {
                    p->w = a;
                    if (fn_80019234((u8 *)a2, (u8 *)p, p->vec) != 0) count++;
                } else if (fl & 0x20) {
                    p->w = a;
                    if (fn_80019AC0((u8 *)a2, (u8 *)p, p->vec) != 0) count++;
                }
            }
        }
    } else if (((ColObj *)a2)->flags & 0x10) {
        a = lbl_802002F8;
        for (i = 0; i < arg0->count; i++, p++) {
            fl = p->flags;
            if ((ColObj *)a2 != p && !(fl & 3) && (fl & 4)) {
                p->w = a;
                if (fn_800182F0((u8 *)a2, (u8 *)p, p->vec) != 0) {
                    count++;
                    p->vec[0] = -p->vec[0];
                    p->vec[1] = -p->vec[1];
                    p->vec[2] = -p->vec[2];
                }
            }
        }
    }
    return count;
}

s32 fn_80018120(u8 *a, u8 *b, f32 *out) {
    extern f32 lbl_802002F8;
    extern void PSMTXMultVec(void *, f32 *, f32 *);
    extern f32 PSVECMag(void *);
    extern void fn_800B0C64(f32 *, void *, f32 *, f32);
    f32 va[4];
    f32 vb[4];
    f32 ra, rb;
    f32 t[3], u[3];
    f32 pad[2];
    if (*(u32 *)a & 0x800) {
        u8 *p = *(u8 **)(a + 4);
        va[0] = *(f32 *)(p + 0xC);
        va[1] = *(f32 *)(p + 0x1C);
        va[2] = *(f32 *)(p + 0x2C);
    } else {
        va[0] = *(f32 *)(a + 0x20);
        va[1] = *(f32 *)(a + 0x24);
        va[2] = *(f32 *)(a + 0x28);
        PSMTXMultVec(*(void **)(a + 4), va, va);
    }
    if (*(u32 *)b & 0x800) {
        u8 *p = *(u8 **)(b + 4);
        vb[0] = *(f32 *)(p + 0xC);
        vb[1] = *(f32 *)(p + 0x1C);
        vb[2] = *(f32 *)(p + 0x2C);
    } else {
        vb[0] = *(f32 *)(b + 0x20);
        vb[1] = *(f32 *)(b + 0x24);
        vb[2] = *(f32 *)(b + 0x28);
        PSMTXMultVec(*(void **)(b + 4), vb, vb);
    }
    if (!(*(u32 *)a & 0x10000)) {
        ra = *(f32 *)(a + 0x2C);
    } else {
        f32 x = *(f32 *)(a + 0x2C);
        t[0] = x;
        t[1] = lbl_802002F8;
        t[2] = lbl_802002F8;
        fn_800B0C64(t, *(void **)(a + 4), t, x);
        ra = PSVECMag(t);
    }
    if (!(*(u32 *)b & 0x10000)) {
        ra = ra + *(f32 *)(b + 0x2C);
    } else {
        f32 x = *(f32 *)(b + 0x2C);
        u[0] = x;
        u[1] = lbl_802002F8;
        u[2] = lbl_802002F8;
        fn_800B0C64(u, *(void **)(b + 4), u, x);
        ra = ra + PSVECMag(u);
    }
    out[0] = va[0] - vb[0];
    out[1] = va[1] - vb[1];
    out[2] = va[2] - vb[2];
    rb = PSVECMag(out);
    if (rb > ra) return 0;
    out[3] = ra - rb;
    return 1;
}

s32 fn_800182F0(u8 *a, u8 *b, f32 *out) {
    extern f32 lbl_802002F8;
    extern f32 lbl_802002FC;
    extern f32 lbl_80200300;
    extern f32 lbl_80200304;
    extern void fn_800B0C64(f32 *, void *, f32 *, f32);
    extern void PSMTXInverse(void *, f32 *);
    extern void PSMTXMultVec(void *, f32 *, f32 *);
    extern void PSMTXMultVecSR(void *, f32 *, f32 *);
    extern f32 PSVECMag(void *);
    f32 p[4];
    f32 e[4];
    f32 c[4];
    f32 d[4];
    f32 n[4];
    f32 m[12];
    f32 w[4];
    f32 r31, r30, r29;
    u32 flags;
    s32 sel;
    u32 cnt;
    s32 pad;

    sel = 0;
    if (!(*(u32 *)a & 0x10000)) {
        r29 = *(f32 *)(a + 0x2C);
    } else {
        f32 x = *(f32 *)(a + 0x2C);
        w[0] = x;
        w[1] = lbl_802002F8;
        w[2] = lbl_802002F8;
        w[3] = lbl_802002F8;
        fn_800B0C64(w, *(void **)(a + 4), w, x);
        r29 = PSVECMag(w);
    }
    flags = *(u32 *)b;
    if (*(u32 *)a & 0x800) {
        u8 *t = *(u8 **)(a + 4);
        p[0] = *(f32 *)(t + 0xC);
        p[1] = *(f32 *)(t + 0x1C);
        p[2] = *(f32 *)(t + 0x2C);
    } else {
        p[0] = *(f32 *)(a + 0x20);
        p[1] = *(f32 *)(a + 0x24);
        p[2] = *(f32 *)(a + 0x28);
        PSMTXMultVec(*(void **)(a + 4), p, p);
    }
    if (*(u8 **)(b + 4) != NULL) {
        p[0] -= *(f32 *)(*(u8 **)(b + 4) + 0xC);
        p[1] -= *(f32 *)(*(u8 **)(b + 4) + 0x1C);
        p[2] -= *(f32 *)(*(u8 **)(b + 4) + 0x2C);
        PSMTXInverse(*(void **)(b + 4), m);
        PSMTXMultVecSR(m, p, p);
    }
    if (*(u32 *)a & 0x400) {
        if ((flags & 0x100000) && p[1] < *(f32 *)(b + 0x24)) return 0;
        if ((flags & 0x200000) && p[1] > *(f32 *)(b + 0x34)) return 0;
        if ((flags & 0x10000) && p[2] < *(f32 *)(b + 0x28)) return 0;
        if ((flags & 0x40000) && p[2] > *(f32 *)(b + 0x38)) return 0;
        if ((flags & 0x20000) && p[0] < *(f32 *)(b + 0x20)) return 0;
        if ((flags & 0x80000) && p[0] > *(f32 *)(b + 0x30)) return 0;
        cnt = 3;
        goto have;
    }
    cnt = 0;
    V3_98_copy((V3_98 *)c, (V3_98 *)p);
    if (flags & 0x20000) {
        if (p[0] <= *(f32 *)(b + 0x20) - r29) return 0;
        if (p[0] < *(f32 *)(b + 0x20)) {
            e[0] = *(f32 *)(b + 0x20);
            if (*(f32 *)(b + 0x24) != *(f32 *)(b + 0x34) && *(f32 *)(b + 0x28) != *(f32 *)(b + 0x38)) sel |= 0x800000;
            goto xdone;
        }
    }
    if (flags & 0x80000) {
        if (p[0] >= *(f32 *)(b + 0x30) + r29) return 0;
        if (p[0] > *(f32 *)(b + 0x30)) {
            e[0] = *(f32 *)(b + 0x30);
            if (*(f32 *)(b + 0x24) != *(f32 *)(b + 0x34) && *(f32 *)(b + 0x28) != *(f32 *)(b + 0x38)) sel |= 0x2000000;
            goto xdone;
        }
    }
    cnt = 1;
    e[0] = lbl_802002F8;
    c[0] = lbl_802002F8;
xdone:
    if (flags & 0x100000) {
        if (p[1] <= *(f32 *)(b + 0x24) - r29) return 0;
        if (p[1] < *(f32 *)(b + 0x24)) {
            e[1] = *(f32 *)(b + 0x24);
            if (*(f32 *)(b + 0x20) != *(f32 *)(b + 0x30) && *(f32 *)(b + 0x28) != *(f32 *)(b + 0x38)) sel |= 0x4000000;
            goto ydone;
        }
    }
    if (flags & 0x200000) {
        if (p[1] >= *(f32 *)(b + 0x34) + r29) return 0;
        if (p[1] > *(f32 *)(b + 0x34)) {
            e[1] = *(f32 *)(b + 0x34);
            if (*(f32 *)(b + 0x20) != *(f32 *)(b + 0x30) && *(f32 *)(b + 0x28) != *(f32 *)(b + 0x38)) sel |= 0x8000000;
            goto ydone;
        }
    }
    cnt += 1;
    e[1] = lbl_802002F8;
    c[1] = lbl_802002F8;
ydone:
    if (flags & 0x10000) {
        if (p[2] < *(f32 *)(b + 0x28)) {
            e[2] = *(f32 *)(b + 0x28);
            if (*(f32 *)(b + 0x20) != *(f32 *)(b + 0x30) && *(f32 *)(b + 0x24) != *(f32 *)(b + 0x34)) sel |= 0x400000;
            goto zdone;
        }
    }
    if (flags & 0x40000) {
        if (p[2] >= *(f32 *)(b + 0x38) + r29) return 0;
        if (p[2] > *(f32 *)(b + 0x38)) {
            e[2] = *(f32 *)(b + 0x38);
            if (*(f32 *)(b + 0x20) != *(f32 *)(b + 0x30) && *(f32 *)(b + 0x24) != *(f32 *)(b + 0x34)) sel |= 0x1000000;
            goto zdone;
        }
    }
    cnt += 1;
    e[2] = lbl_802002F8;
    c[2] = lbl_802002F8;
zdone:
    V3_98_sub((V3_98 *)e, (V3_98 *)c, (V3_98 *)e);
    if ((r30 = PSVECMag(e)) >= r29) return 0;
have:
    r31 = lbl_80200300;
    if (cnt < 3) {
        f32 len, k;
        sel ^= (flags << 6) & 0x0FC00000;
        len = PSVECMag(e);
        if (lbl_802002F8 != len) {
            k = lbl_80200304 / len;
            p[0] = e[0] * k;
            p[1] = e[1] * k;
            p[2] = e[2] * k;
        }
        r31 = r30;
    } else {
        V3_98_sub((V3_98 *)d, (V3_98 *)(b + 0x20), (V3_98 *)p);
        V3_98_sub((V3_98 *)n, (V3_98 *)p, (V3_98 *)(b + 0x30));
        if (*(f32 *)(b + 0x20) != *(f32 *)(b + 0x30) && *(f32 *)(b + 0x28) != *(f32 *)(b + 0x38)) {
            if (flags & 0x100000) {
                r31 = d[1];
                sel = 0x4000000;
            }
            if ((flags & 0x200000) && (r30 = n[1]) < r31) {
                r31 = r30;
                sel = 0x8000000;
            }
        }
        if (*(f32 *)(b + 0x20) != *(f32 *)(b + 0x30) && *(f32 *)(b + 0x24) != *(f32 *)(b + 0x34)) {
            if ((flags & 0x10000) && d[2] < r31) {
                r31 = d[2];
                sel = 0x400000;
            }
            if ((flags & 0x40000) && n[2] < r31) {
                r31 = n[2];
                sel = 0x1000000;
            }
        }
        if (*(f32 *)(b + 0x24) != *(f32 *)(b + 0x34) && *(f32 *)(b + 0x28) != *(f32 *)(b + 0x38)) {
            if ((flags & 0x20000) && d[0] < r31) {
                r31 = d[0];
                sel = 0x800000;
            }
            if ((flags & 0x80000) && n[0] < r31) {
                r31 = n[0];
                sel = 0x2000000;
            }
        }
        switch (sel) {
        case 0x800000:
            p[0] = lbl_802002FC;
            p[1] = lbl_802002F8;
            p[2] = lbl_802002F8;
            break;
        case 0x2000000:
            p[0] = lbl_80200304;
            p[1] = lbl_802002F8;
            p[2] = lbl_802002F8;
            break;
        case 0x4000000:
            p[0] = lbl_802002F8;
            p[1] = lbl_802002FC;
            p[2] = lbl_802002F8;
            break;
        case 0x8000000:
            p[0] = lbl_802002F8;
            p[1] = lbl_80200304;
            p[2] = lbl_802002F8;
            break;
        case 0x400000:
            p[0] = lbl_802002F8;
            p[1] = lbl_802002F8;
            p[2] = lbl_802002FC;
            break;
        case 0x1000000:
            p[0] = lbl_802002F8;
            p[1] = lbl_802002F8;
            p[2] = lbl_80200304;
            break;
        }
    }
    *(u32 *)b = *(u32 *)b & 0xF03FFFFF;
    *(u32 *)b = *(u32 *)b | sel;
    if (*(u8 **)(b + 4) != NULL) {
        PSMTXMultVecSR(*(void **)(b + 4), p, out);
    } else {
        out[0] = p[0];
        out[1] = p[1];
        out[2] = p[2];
    }
    out[3] = r29 - r31;
    return 1;
}

s32 fn_80018AB0(u8 *a, u8 *b, f32 *out) {
    extern f32 lbl_802002F8;
    extern f32 lbl_802002FC;
    extern f32 lbl_80200300;
    extern f32 lbl_80200304;
    extern void fn_800B0C64(f32 *, void *, f32 *, f32);
    extern void PSMTXInverse(void *, f32 *);
    extern void PSMTXMultVec(void *, f32 *, f32 *);
    extern void PSMTXMultVecSR(void *, f32 *, f32 *);
    extern f32 PSVECMag(void *);
    f32 p[3];
    f32 m[12];
    f32 w[4];
    f32 r31, r30, f;
    u32 flags;
    s32 sel;
    s32 pad;

    if (!(*(u32 *)a & 0x10000)) {
        r30 = *(f32 *)(a + 0x2C);
    } else {
        f32 x = *(f32 *)(a + 0x2C);
        w[0] = x;
        w[1] = lbl_802002F8;
        w[2] = lbl_802002F8;
        w[3] = lbl_802002F8;
        fn_800B0C64(w, *(void **)(a + 4), w, x);
        r30 = PSVECMag(w);
    }
    flags = *(u32 *)b;
    if (*(u32 *)a & 0x800) {
        u8 *t = *(u8 **)(a + 4);
        p[0] = *(f32 *)(t + 0xC);
        p[1] = *(f32 *)(t + 0x1C);
        p[2] = *(f32 *)(t + 0x2C);
    } else {
        p[0] = *(f32 *)(a + 0x20);
        p[1] = *(f32 *)(a + 0x24);
        p[2] = *(f32 *)(a + 0x28);
        PSMTXMultVec(*(void **)(a + 4), p, p);
    }
    if (*(u8 **)(b + 4) != NULL) {
        p[0] -= *(f32 *)(*(u8 **)(b + 4) + 0xC);
        p[1] -= *(f32 *)(*(u8 **)(b + 4) + 0x1C);
        p[2] -= *(f32 *)(*(u8 **)(b + 4) + 0x2C);
        PSMTXInverse(*(void **)(b + 4), m);
        PSMTXMultVecSR(m, p, p);
    }
    r31 = lbl_80200300;
    sel = 0;
    if (flags & 0x100000) {
        sel = 0x4000000;
        r31 = p[1] - *(f32 *)(b + 0x24);
    }
    if (flags & 0x200000) {
        f = *(f32 *)(b + 0x34) - p[1];
        if (f < r31) {
            r31 = f;
            sel = 0x8000000;
        }
    }
    if (flags & 0x10000) {
        f = p[2] - *(f32 *)(b + 0x28);
        if (f < r31) {
            r31 = f;
            sel = 0x400000;
        }
    }
    if (flags & 0x40000) {
        f = *(f32 *)(b + 0x38) - p[2];
        if (f < r31) {
            r31 = f;
            sel = 0x1000000;
        }
    }
    if (flags & 0x20000) {
        f = p[0] - *(f32 *)(b + 0x20);
        if (f < r31) {
            r31 = f;
            sel = 0x800000;
        }
    }
    if (flags & 0x80000) {
        f = *(f32 *)(b + 0x30) - p[0];
        if (f < r31) {
            r31 = f;
            sel = 0x2000000;
        }
    }
    if (r31 >= r30) {
        return 0;
    }
    *(u32 *)b = *(u32 *)b & 0xF03FFFFF;
    *(u32 *)b = *(u32 *)b | sel;
    switch (sel) {
    case 0x800000:
        p[0] = lbl_80200304;
        p[2] = p[1] = lbl_802002F8;
        break;
    case 0x2000000:
        p[0] = lbl_802002FC;
        p[2] = p[1] = lbl_802002F8;
        break;
    case 0x4000000:
        p[0] = lbl_802002F8;
        p[1] = lbl_80200304;
        p[2] = lbl_802002F8;
        break;
    case 0x8000000:
        p[0] = lbl_802002F8;
        p[1] = lbl_802002FC;
        p[2] = lbl_802002F8;
        break;
    case 0x400000:
        p[0] = lbl_802002F8;
        p[1] = lbl_802002F8;
        p[2] = lbl_80200304;
        break;
    case 0x1000000:
        p[0] = lbl_802002F8;
        p[1] = lbl_802002F8;
        p[2] = lbl_802002FC;
        break;
    }
    if (*(u8 **)(b + 4) != NULL) {
        PSMTXMultVecSR(*(void **)(b + 4), p, out);
    } else {
        out[0] = p[0];
        out[1] = p[1];
        out[2] = p[2];
    }
    out[3] = r30 - r31;
    return 1;
}

s32 fn_80018E34(u8 *a, u8 *b, f32 *out) {
    extern void fn_800B0C64(f32 *, void *, f32 *);
    extern f32 PSVECMag(void *);
    ColObj *ca = (ColObj *)a;
    ColObj *cb = (ColObj *)b;
    f32 pa[4];
    f32 pb[4];
    f32 e[4];
    f32 d[4];
    f32 hit[4];
    f32 t[4];
    f32 u[4];
    V3_98 *dir;
    f32 r, dot, len;

    if (!(ca->flags & 0x10000)) {
        r = ca->radius;
    } else {
        Vec4_set(t, ca->radius, 0.0f, 0.0f, 0.0f);
        fn_800B0C64(t, ca->mtx, t);
        r = PSVECMag(t);
    }
    if (!(cb->flags & 0x10000)) {
        r += cb->radius;
    } else {
        Vec4_set(u, cb->radius, 0.0f, 0.0f, 0.0f);
        fn_800B0C64(u, cb->mtx, u);
        r += PSVECMag(u);
    }
    V3_98_copy((V3_98 *)pa, (V3_98 *)&ca->pos);
    V3_98_copy((V3_98 *)d, (V3_98 *)&ca->end);
    V3_98_transform((V3_98 *)pa, ca->mtx, (V3_98 *)pa);
    if (ca->flags & 0x10000000) {
        V3_98_copy((V3_98 *)&ca->end, (V3_98 *)pa);
    } else if (ca->endMtx != NULL && !(ca->flags & 0x20000000)) {
        V3_98_transform((V3_98 *)d, ca->endMtx, (V3_98 *)d);
    } else {
        V3_98_transform((V3_98 *)d, ca->mtx, (V3_98 *)d);
    }
    if (cb->flags & 0x800) {
        u8 *p = cb->mtx;
        pb[0] = *(f32 *)(p + 0xC);
        pb[1] = *(f32 *)(p + 0x1C);
        pb[2] = *(f32 *)(p + 0x2C);
    } else {
        V3_98_copy((V3_98 *)pb, (V3_98 *)&cb->pos);
        V3_98_transform((V3_98 *)pb, cb->mtx, (V3_98 *)pb);
    }
    V3_98_sub((V3_98 *)e, (V3_98 *)pb, (V3_98 *)d);
    len = PSVECMag(e);
    if (len <= r) {
        V3_98_scale_to((V3_98 *)out, (V3_98 *)e, -1.0f);
    } else {
        V3_98_sub((V3_98 *)d, (V3_98 *)d, (V3_98 *)pa);
        V3_98_sub((V3_98 *)e, (V3_98 *)pb, (V3_98 *)pa);
        len = PSVECMag(e);
        if (len <= r) {
            V3_98_scale_to((V3_98 *)out, (V3_98 *)e, -1.0f);
        } else {
            if (!d[0] && !d[1] && !d[2]) {
                return 0;
            }
            dir = (V3_98 *)d;
            dot = e[0] * dir->x + e[1] * dir->y + e[2] * dir->z;
            len = PSVECSquareMag(d);
            if (!(0.0f < dot) || !(dot < len)) {
                return 0;
            }
            V3_98_scale_to((V3_98 *)hit, dir, dot / len);
            V3_98_add((V3_98 *)hit, (V3_98 *)pa);
            V3_98_sub((V3_98 *)out, (V3_98 *)hit, (V3_98 *)pb);
            len = PSVECMag(out);
            if (len > r) {
                return 0;
            }
        }
    }
    out[3] = r - len;
    return 1;
}

s32 fn_80019234(u8 *a, u8 *b, f32 *out) {
    extern void PSMTXMultVec(void *, f32 *, f32 *);
    extern void PSMTXMultVecSR(f32 *, f32 *, f32 *);
    extern void PSMTXInverse(void *, f32 *);
    extern f32 lbl_802002F8;
    extern f32 lbl_80200304;
    f32 p0[4];
    f32 p1[4];
    f32 mtx[12];
    int cnt[6] = { 0, 0, 0, 0, 0, 0 };
    int r31 = 0;
    int r30 = 0;
    f32 t, x, y, z, c;
    int flags;
    f32 *pa = (f32 *)(a + 0x34);
    f32 *pb = (f32 *)(a + 0x38);
    p0[0] = *(f32 *)(a + 0x20);
    p0[1] = *(f32 *)(a + 0x24);
    p0[2] = *(f32 *)(a + 0x28);
    p1[0] = *(f32 *)(a + 0x30);
    p1[1] = *(f32 *)(a + 0x34);
    p1[2] = *(f32 *)(a + 0x38);
    PSMTXMultVec(*(void **)(a + 4), p0, p0);
    if (*(u32 *)a & 0x10000000) {
        *(f32 *)(a + 0x30) = p0[0];
        *pa = p0[1];
        *pb = p0[2];
    } else if (*(void **)(a + 0xC) != 0 && !(*(u32 *)a & 0x20000000)) {
        PSMTXMultVec(*(void **)(a + 0xC), p1, p1);
    } else {
        PSMTXMultVec(*(void **)(a + 4), p1, p1);
    }
    if (*(u8 **)(b + 4) != 0) {
        p0[0] -= *(f32 *)(*(u8 **)(b + 4) + 0xC);
        p0[1] -= *(f32 *)(*(u8 **)(b + 4) + 0x1C);
        p0[2] -= *(f32 *)(*(u8 **)(b + 4) + 0x2C);
        p1[0] -= *(f32 *)(*(u8 **)(b + 4) + 0xC);
        p1[1] -= *(f32 *)(*(u8 **)(b + 4) + 0x1C);
        p1[2] -= *(f32 *)(*(u8 **)(b + 4) + 0x2C);
        PSMTXInverse(*(void **)(b + 4), mtx);
        PSMTXMultVecSR(mtx, p0, p0);
        PSMTXMultVecSR(mtx, p1, p1);
    }
    if (*(f32 *)(a + 0x2C) != lbl_802002F8) {
        if (p0[0] <= *(f32 *)(b + 0x20)) cnt[0]++;
        if (p1[0] <= *(f32 *)(b + 0x20)) cnt[0]++;
        if (cnt[0] == 2) return 0;
        if (p0[0] >= *(f32 *)(b + 0x30)) cnt[1]++;
        if (p1[0] >= *(f32 *)(b + 0x30)) cnt[1]++;
        if (cnt[1] == 2) return 0;
        if (p0[1] <= *(f32 *)(b + 0x24)) cnt[2]++;
        if (p1[1] <= *(f32 *)(b + 0x24)) cnt[2]++;
        if (cnt[2] == 2) return 0;
        if (p0[1] >= *(f32 *)(b + 0x34)) cnt[3]++;
        if (p1[1] >= *(f32 *)(b + 0x34)) cnt[3]++;
        if (cnt[3] == 2) return 0;
        if (p0[0] <= *(f32 *)(b + 0x28)) cnt[4]++;
        if (p1[2] <= *(f32 *)(b + 0x28)) cnt[4]++;
        if (cnt[4] == 2) return 0;
        if (p0[0] >= *(f32 *)(b + 0x38)) cnt[5]++;
        if (p1[2] >= *(f32 *)(b + 0x38)) cnt[5]++;
        if (cnt[5] == 2) return 0;
    }
    flags = *(u32 *)b;
    if (flags & 0x100000) {
        t = (*(f32 *)(b + 0x24) - p0[1]) / (p1[1] - p0[1]);
        x = t * (p1[0] - p0[0]) + p0[0];
        z = t * (p1[2] - p0[2]) + p0[2];
        if (x >= *(f32 *)(b + 0x20) && x <= *(f32 *)(b + 0x30) && z >= *(f32 *)(b + 0x28) && z <= *(f32 *)(b + 0x38)) {
            if (*(f32 *)(a + 0x2C) != lbl_802002F8 && cnt[2] == 0) {
                r30 = 1;
            } else {
                out[0] = x;
                r31 |= 0x4000000;
                out[1] = *(f32 *)(b + 0x24);
                out[2] = z;
            }
        }
    }
    if (flags & 0x200000) {
        t = (*(f32 *)(b + 0x34) - p0[1]) / (p1[1] - p0[1]);
        x = t * (p1[0] - p0[0]) + p0[0];
        z = t * (p1[2] - p0[2]) + p0[2];
        if (x >= *(f32 *)(b + 0x20) && x <= *(f32 *)(b + 0x30) && z >= *(f32 *)(b + 0x28) && z <= *(f32 *)(b + 0x38)) {
            if (*(f32 *)(a + 0x2C) != lbl_802002F8 && cnt[3] == 0) {
                r30 = 1;
            } else {
                out[0] = x;
                r31 |= 0x8000000;
                out[1] = *(f32 *)(b + 0x34);
                out[2] = z;
            }
        }
    }
    if (flags & 0x10000) {
        t = (*(f32 *)(b + 0x28) - p0[2]) / (p1[2] - p0[2]);
        x = t * (p1[0] - p0[0]) + p0[0];
        y = t * (p1[1] - p0[1]) + p0[1];
        if (x >= *(f32 *)(b + 0x20) && x <= *(f32 *)(b + 0x30) && y >= *(f32 *)(b + 0x24) && y <= *(f32 *)(b + 0x34)) {
            if (*(f32 *)(a + 0x2C) != lbl_802002F8 && cnt[4] == 0) {
                r30 = 1;
            } else {
                out[0] = x;
                r31 |= 0x400000;
                out[1] = y;
                out[2] = *(f32 *)(b + 0x28);
            }
        }
    }
    if (flags & 0x40000) {
        t = (*(f32 *)(b + 0x38) - p0[2]) / (p1[2] - p0[2]);
        x = t * (p1[0] - p0[0]) + p0[0];
        y = t * (p1[1] - p0[1]) + p0[1];
        if (x >= *(f32 *)(b + 0x20) && x <= *(f32 *)(b + 0x30) && y >= *(f32 *)(b + 0x24) && y <= *(f32 *)(b + 0x34)) {
            if (*(f32 *)(a + 0x2C) != lbl_802002F8 && cnt[5] == 0) {
                r30 = 1;
            } else {
                out[0] = x;
                r31 |= 0x1000000;
                out[1] = y;
                out[2] = *(f32 *)(b + 0x38);
            }
        }
    }
    if (flags & 0x20000) {
        c = *(f32 *)(b + 0x20);
        t = (c - p0[0]) / (p1[0] - p0[0]);
        y = t * (p1[1] - p0[1]) + p0[1];
        z = t * (p1[2] - p0[2]) + p0[2];
        if (y >= *(f32 *)(b + 0x24) && y <= *(f32 *)(b + 0x34) && z >= *(f32 *)(b + 0x28) && z <= *(f32 *)(b + 0x38)) {
            if (*(f32 *)(a + 0x2C) != lbl_802002F8 && cnt[0] == 0) {
                r30 = 1;
            } else {
                out[0] = c;
                r31 |= 0x800000;
                out[1] = y;
                out[2] = z;
            }
        }
    }
    if (flags & 0x80000) {
        c = *(f32 *)(b + 0x30);
        t = (c - p0[0]) / (p1[0] - p0[0]);
        y = t * (p1[1] - p0[1]) + p0[1];
        z = t * (p1[2] - p0[2]) + p0[2];
        if (y >= *(f32 *)(b + 0x24) && y <= *(f32 *)(b + 0x34) && z >= *(f32 *)(b + 0x28) && z <= *(f32 *)(b + 0x38)) {
            if (*(f32 *)(a + 0x2C) != lbl_802002F8 && cnt[1] == 0) {
                r30 = 1;
            } else {
                out[0] = c;
                r31 |= 0x2000000;
                out[1] = y;
                out[2] = z;
            }
        }
    }
    if (*(f32 *)(a + 0x2C) != lbl_802002F8) {
        if (r31 == 0 && r30 == 0) return 0;
    } else if (r31 == 0) {
        return 0;
    }
    if (*(u8 **)(b + 4) != 0) {
        PSMTXMultVecSR(mtx, out, out);
        out[0] += *(f32 *)(*(u8 **)(b + 4) + 0xC);
        out[1] += *(f32 *)(*(u8 **)(b + 4) + 0x1C);
        out[2] += *(f32 *)(*(u8 **)(b + 4) + 0x2C);
    }
    *(u32 *)b &= 0xF03FFFFF;
    *(u32 *)b |= r31;
    out[3] = lbl_80200304;
    return 1;
}

s32 fn_80019AC0(u8 *a, u8 *b, f32 *out) {
    extern void PSMTXInverse(void *, f32 *);
    extern void PSMTXMultVecSR(void *, f32 *, f32 *);
    ColObj *ca = (ColObj *)a;
    ColObj *cb = (ColObj *)b;
    f32 P[4];
    f32 Q[4];
    f32 m[12];
    u32 flags;
    s32 hit = 0;
    s32 miss = 0;
    s32 n;
    f32 x, y, z;

    V3_98_copy((V3_98 *)P, (V3_98 *)&ca->pos);
    V3_98_copy((V3_98 *)Q, (V3_98 *)&ca->end);
    V3_98_transform((V3_98 *)P, ca->mtx, (V3_98 *)P);
    if (ca->flags & 0x10000000) {
        V3_98_copy((V3_98 *)&ca->end, (V3_98 *)P);
    } else if (ca->endMtx != NULL && !(ca->flags & 0x20000000)) {
        V3_98_transform((V3_98 *)Q, ca->endMtx, (V3_98 *)Q);
    } else {
        V3_98_transform((V3_98 *)Q, ca->mtx, (V3_98 *)Q);
    }
    if (cb->mtx != NULL) {
        P[0] -= ((f32 *)cb->mtx)[3];
        P[1] -= ((f32 *)cb->mtx)[7];
        P[2] -= ((f32 *)cb->mtx)[11];
        Q[0] -= ((f32 *)cb->mtx)[3];
        Q[1] -= ((f32 *)cb->mtx)[7];
        Q[2] -= ((f32 *)cb->mtx)[11];
        PSMTXInverse(cb->mtx, m);
        PSMTXMultVecSR(m, P, P);
        PSMTXMultVecSR(m, Q, Q);
    }
    flags = cb->flags;
    if (flags & 0x100000) {
        if (ca->radius) {
            n = 0;
            if (P[1] >= cb->pos[1]) n = 1;
            if (Q[1] >= cb->pos[1]) n++;
            if (n == 0) {
                miss = 1;
                goto face2;
            }
            if (n == 2) goto face2;
        }
        x = P[0] + (Q[0] - P[0]) * ((cb->pos[1] - P[1]) / (Q[1] - P[1]));
        z = P[2] + (Q[2] - P[2]) * ((cb->pos[1] - P[1]) / (Q[1] - P[1]));
        if (x >= cb->pos[0] && x <= cb->end[0] && z >= cb->pos[2] && z <= cb->end[2]) {
            out[0] = x;
            out[1] = cb->pos[1];
            out[2] = z;
            hit |= 0x4000000;
        }
    }
face2:
    if (flags & 0x200000) {
        if (ca->radius) {
            n = 0;
            if (P[1] <= cb->end[1]) n = 1;
            if (Q[1] <= cb->end[1]) n++;
            if (n == 0) {
                miss = 1;
                goto face3;
            }
            if (n == 2) goto face3;
        }
        x = P[0] + (Q[0] - P[0]) * ((cb->end[1] - P[1]) / (Q[1] - P[1]));
        z = P[2] + (Q[2] - P[2]) * ((cb->end[1] - P[1]) / (Q[1] - P[1]));
        if (x >= cb->pos[0] && x <= cb->end[0] && z >= cb->pos[2] && z <= cb->end[2]) {
            out[0] = x;
            out[1] = cb->end[1];
            out[2] = z;
            hit |= 0x8000000;
        }
    }
face3:
    if (flags & 0x10000) {
        if (ca->radius) {
            n = 0;
            if (P[2] >= cb->pos[2]) n = 1;
            if (Q[2] >= cb->pos[2]) n++;
            if (n == 0) {
                miss = 1;
                goto face4;
            }
            if (n == 2) goto face4;
        }
        x = P[0] + (Q[0] - P[0]) * ((cb->pos[2] - P[2]) / (Q[2] - P[2]));
        y = P[1] + (Q[1] - P[1]) * ((cb->pos[2] - P[2]) / (Q[2] - P[2]));
        if (x >= cb->pos[0] && x <= cb->end[0] && y >= cb->pos[1] && y <= cb->end[1]) {
            out[0] = x;
            out[1] = y;
            out[2] = cb->pos[2];
            hit |= 0x400000;
        }
    }
face4:
    if (flags & 0x40000) {
        if (ca->radius) {
            n = 0;
            if (P[2] <= cb->end[2]) n = 1;
            if (Q[2] <= cb->end[2]) n++;
            if (n == 0) {
                miss = 1;
                goto face5;
            }
            if (n == 2) goto face5;
        }
        x = P[0] + (Q[0] - P[0]) * ((cb->end[2] - P[2]) / (Q[2] - P[2]));
        y = P[1] + (Q[1] - P[1]) * ((cb->end[2] - P[2]) / (Q[2] - P[2]));
        if (x >= cb->pos[0] && x <= cb->end[0] && y >= cb->pos[1] && y <= cb->end[1]) {
            out[0] = x;
            out[1] = y;
            out[2] = cb->end[2];
            hit |= 0x1000000;
        }
    }
face5:
    if (flags & 0x20000) {
        if (ca->radius) {
            n = 0;
            if (P[0] >= cb->pos[0]) n = 1;
            if (Q[0] >= cb->pos[0]) n++;
            if (n == 0) {
                miss = 1;
                goto face6;
            }
            if (n == 2) goto face6;
        }
        y = P[1] + (Q[1] - P[1]) * ((cb->pos[0] - P[0]) / (Q[0] - P[0]));
        z = P[2] + (Q[2] - P[2]) * ((cb->pos[0] - P[0]) / (Q[0] - P[0]));
        if (y >= cb->pos[1] && y <= cb->end[1] && z >= cb->pos[2] && z <= cb->end[2]) {
            out[0] = cb->pos[0];
            out[1] = y;
            out[2] = z;
            hit |= 0x800000;
        }
    }
face6:
    if (flags & 0x80000) {
        if (ca->radius) {
            n = 0;
            if (P[0] <= cb->end[0]) n = 1;
            if (Q[0] <= cb->end[0]) n++;
            if (n == 0) {
                miss = 1;
                goto done;
            }
            if (n == 2) goto done;
        }
        y = P[1] + (Q[1] - P[1]) * ((cb->end[0] - P[0]) / (Q[0] - P[0]));
        z = P[2] + (Q[2] - P[2]) * ((cb->end[0] - P[0]) / (Q[0] - P[0]));
        if (y >= cb->pos[1] && y <= cb->end[1] && z >= cb->pos[2] && z <= cb->end[2]) {
            out[0] = cb->end[0];
            out[1] = y;
            out[2] = z;
            hit |= 0x2000000;
        }
    }
done:
    if (ca->radius && hit == 0 && miss == 0) {
        return 0;
    }
    if (cb->mtx != NULL) {
        PSMTXMultVecSR(cb->mtx, out, out);
        out[0] += ((f32 *)cb->mtx)[3];
        out[1] += ((f32 *)cb->mtx)[7];
        out[2] += ((f32 *)cb->mtx)[11];
    }
    cb->flags &= 0xF03FFFFF;
    cb->flags |= hit;
    out[3] = 1.0f;
    return 1;
}

void fn_8001A26C(void *arg0, f32 *arg1, f32 *arg2) {
    extern void PSMTXMultVec(void *, f32 *, f32 *);
    f32 x, y, z;
    switch (*(s32 *)arg0) {
    case 0x800000:
        y = arg1[1]; z = arg1[2]; x = *(f32 *)((u8 *)arg0 + 0x20);
        arg2[0] = x; arg2[1] = y; arg2[2] = z;
        break;
    case 0x2000000:
        y = arg1[1]; z = arg1[2]; x = *(f32 *)((u8 *)arg0 + 0x30);
        arg2[0] = x; arg2[1] = y; arg2[2] = z;
        break;
    case 0x4000000:
        x = arg1[0]; z = arg1[2]; y = *(f32 *)((u8 *)arg0 + 0x24);
        arg2[0] = x; arg2[1] = y; arg2[2] = z;
        break;
    case 0x8000000:
        x = arg1[0]; z = arg1[2]; y = *(f32 *)((u8 *)arg0 + 0x34);
        arg2[0] = x; arg2[1] = y; arg2[2] = z;
        break;
    case 0x400000:
        x = arg1[0]; y = arg1[1]; z = *(f32 *)((u8 *)arg0 + 0x28);
        arg2[0] = x; arg2[1] = y; arg2[2] = z;
        break;
    case 0x1000000:
        x = arg1[0]; y = arg1[1]; z = *(f32 *)((u8 *)arg0 + 0x38);
        arg2[0] = x; arg2[1] = y; arg2[2] = z;
        break;
    }
    if (*(void **)((u8 *)arg0 + 4) != 0) {
        PSMTXMultVec(*(void **)((u8 *)arg0 + 4), arg2, arg2);
    }
}

void fn_8001A3A4(void) {
    M2C_UNK fn_8001A26C();
    fn_8001A26C();
}

s32 fn_8001A3C4(s32 arg0, s32 arg1) {
    u8 *r = (u8 *)fn_8000F478(arg0, arg1 | 8);
    if (r == NULL) {
        return 0;
    }
    return *(s32 *)(r + 0x38);
}

void fn_8001A3FC(RelocTable *tbl) {
    u32 i, j;
    RelocEntry *e;
    for (i = 1; i <= tbl->count; i++) {
        tbl->entries[i - 1] = (RelocEntry *)((u32)tbl->entries[i - 1] + (u32)tbl);
    }
    for (i = 0; i < tbl->count; i++) {
        for (j = 0; j < tbl->entries[i]->count; j++) {
            tbl->entries[i]->data[j] += (u32)tbl;
        }
        e = tbl->entries[i];
        if (e->type == 8 || e->type - 9 <= 1) {
            if (e->flags & 1) {
                e->data[e->count] += (u32)tbl;
            } else if (e->extra != 0) {
                for (j = e->count; j < tbl->entries[i]->count + tbl->entries[i]->extra; j++) {
                    tbl->entries[i]->data[j] += (u32)tbl;
                }
            } else {
                for (j = e->count; j < tbl->entries[i]->count * 2; j++) {
                    tbl->entries[i]->data[j] += (u32)tbl;
                }
            }
        }
    }
}
