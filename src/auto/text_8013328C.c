// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma fp_contract off
typedef struct NodeB {
    struct NodeB *next;
    u8 pad4[8];
    u32 flags;
    f32 pos[3];
    u8 pad1C[4];
    f32 vel[3];
    u8 pad2C[0x24];
    f32 mtx[12];
    f32 m80, m84, m88, m8C;
} NodeB;
extern NodeB *lbl_801FFDD8;
extern const f32 lbl_802019E0;
extern const f32 lbl_802019F0;
extern const f64 lbl_802019F8;
extern const f32 lbl_80201A04;
extern const f64 lbl_80201A08;
extern const f32 lbl_80201A10;
void fn_801343A4(f32 *m, f32 *v, f32 *out);
void fn_80134450(f32 *v);

static inline f32 my_sqrtf(f32 x) {
    volatile f32 y;
    f64 r;
    if (!(x > lbl_802019E0)) {
        return x;
    }
    r = __frsqrte(x);
    r = lbl_802019F8 * r * (lbl_80201A08 - ((f64)x * (r * r)));
    r = lbl_802019F8 * r * (lbl_80201A08 - ((f64)x * (r * r)));
    r = lbl_802019F8 * r * (lbl_80201A08 - ((f64)x * (r * r)));
    y = (f32)((f64)x * r);
    return y;
}
#define RSQ(res, d) do { \
    volatile f32 yv; \
    f64 r = __frsqrte(d); \
    r = C1 * r * (C2 - ((f64)(d) * (r * r))); \
    r = C1 * r * (C2 - ((f64)(d) * (r * r))); \
    r = C1 * r * (C2 - ((f64)(d) * (r * r))); \
    yv = (f32)((f64)(d) * r); \
    res = yv; \
} while (0)

void fn_8013328C(u8 *o, f32 *a1, f32 *a2, f32 *a3, f32 *a4, f32 *a5) {
    f32 sp48[3];
    s32 pad[14];
    f32 sumA, sumB, sumC;
    f32 Z, One, H;
    f64 C1, C2;
    u32 n = 0;
    NodeB *p;
    Z = lbl_802019E0;
    sumC = Z; sumB = sumC; sumA = sumB;
    *a1 = Z;
    One = lbl_80201A04;
    *a2 = One;
    p = lbl_801FFDD8;
    H = lbl_80201A10;
    C1 = lbl_802019F8;
    C2 = lbl_80201A08;
    for (; p != 0; p = p->next, n++) {
        f32 dx = *(f32 *)(o + 0x14) - p->pos[0];
        f32 dy = *(f32 *)(o + 0x18) - p->pos[1];
        f32 dz = *(f32 *)(o + 0x1C) - p->pos[2];
        f32 dist = dx * dx + dy * dy + dz * dz;
        f32 rad;
        if (dist > Z) {
            RSQ(dist, dist);
        }
        rad = *(f32 *)(o + 0x2C);
        if (rad >= dist) {
            f32 t = dist / rad;
            f32 k = *(f32 *)(o + 0x38);
            f32 b = *(f32 *)(o + 0x34);
            f32 a = *(f32 *)(o + 0x30);
            if (k >= Z) {
                *a1 += p->m8C * (b + ((a - b) * (One - (((One - k) * t) + (t * (k * t))))));
            } else {
                f32 u = One - t;
                *a1 += p->m8C * (b + ((a - b) * (One - (((One + k) * t) - (k * (One - (u * u)))))));
            }
            if (!(*(u32 *)(o + 0x10) & 0x80000)) {
                if ((*(u32 *)(o + 0x10) & 8) || (p->flags & 1)) {
                    f32 vx = p->vel[0] - *(f32 *)(o + 0x20);
                    f32 vy = p->vel[1] - *(f32 *)(o + 0x24);
                    f32 vz = p->vel[2] - *(f32 *)(o + 0x28);
                    f32 vl = vx * vx + vy * vy + vz * vz;
                    if (vl > Z) {
                        RSQ(vl, vl);
                    }
                    if (vl > Z) {
                        f32 ex = (*(f32 *)(o + 0x14) + *(f32 *)(o + 0x20) * H) - (p->pos[0] + p->vel[0] * H);
                        f32 ey = (*(f32 *)(o + 0x18) + *(f32 *)(o + 0x24) * H) - (p->pos[1] + p->vel[1] * H);
                        f32 ez = (*(f32 *)(o + 0x1C) + *(f32 *)(o + 0x28) * H) - (p->pos[2] + p->vel[2] * H);
                        f32 el = ex * ex + ey * ey + ez * ez;
                        if (el > Z) {
                            RSQ(el, el);
                        }
                        if (el < dist) {
                            *a2 = p->m88 / (p->m88 - vl);
                        } else {
                            *a2 = p->m88 / (p->m88 + vl);
                        }
                    }
                }
                if (Z != dist) {
                    fn_801343A4(p->mtx, (f32 *)(o + 0x14), sp48);
                    if (sp48[2] <= Z) {
                        sumC += (-p->m80 < sp48[2]) ? -sp48[2] / p->m80 : One;
                    } else {
                        sumC += (p->m84 > sp48[2]) ? -sp48[2] / p->m84 : lbl_802019F0;
                    }
                    if (Z != sp48[0] || Z != sp48[1] || Z != sp48[2]) {
                        fn_80134450(sp48);
                    }
                    sumA += sp48[0];
                    sumB -= sp48[1];
                }
            }
        }
    }
    if (n != 0) {
        *a3 = sumA / (f32)n;
        *a4 = sumB / (f32)n;
        *a5 = sumC / (f32)n;
    }
}
