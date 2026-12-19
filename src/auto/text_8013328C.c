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
extern f32 lbl_802019E0;
extern f32 lbl_802019F0;
extern f64 lbl_802019F8;
extern f32 lbl_80201A04;
extern f64 lbl_80201A08;
extern f32 lbl_80201A10;
void fn_801343A4(f32 *m, f32 *v, f32 *out);
void fn_80134450(f32 *v);

#define RSQ(res, d) do { \
    f64 r = __frsqrte(d); \
    r = lbl_802019F8 * r * (lbl_80201A08 - ((f64)(d) * (r * r))); \
    r = lbl_802019F8 * r * (lbl_80201A08 - ((f64)(d) * (r * r))); \
    r = lbl_802019F8 * r * (lbl_80201A08 - ((f64)(d) * (r * r))); \
    res = (f32)((f64)(d) * r); \
} while (0)

void fn_8013328C(u8 *o, f32 *a1, f32 *a2, f32 *a3, f32 *a4, f32 *a5) {
    f32 sp48[3];
    f32 sumA = lbl_802019E0, sumB = lbl_802019E0, sumC = lbl_802019E0;
    u32 n = 0;
    NodeB *p;
    *a1 = lbl_802019E0;
    *a2 = lbl_80201A04;
    for (p = lbl_801FFDD8; p != 0; p = p->next, n++) {
        f32 dx = *(f32 *)(o + 0x14) - p->pos[0];
        f32 dy = *(f32 *)(o + 0x18) - p->pos[1];
        f32 dz = *(f32 *)(o + 0x1C) - p->pos[2];
        f32 d = dx * dx + dy * dy + dz * dz;
        f32 dist = d;
        f32 rad;
        if (d > lbl_802019E0) {
            f32 y;
            RSQ(y, d);
            dist = y;
        }
        rad = *(f32 *)(o + 0x2C);
        if (rad >= dist) {
            f32 t = dist / rad;
            f32 k = *(f32 *)(o + 0x38);
            f32 b = *(f32 *)(o + 0x34);
            f32 a = *(f32 *)(o + 0x30);
            if (k >= lbl_802019E0) {
                *a1 += p->m8C * (b + ((a - b) * (lbl_80201A04 - (((lbl_80201A04 - k) * t) + (t * (k * t))))));
            } else {
                f32 u = lbl_80201A04 - t;
                *a1 += p->m8C * (b + ((a - b) * (lbl_80201A04 - (((lbl_80201A04 + k) * t) - (k * (lbl_80201A04 - (u * u)))))));
            }
            if (!(*(u32 *)(o + 0x10) & 0x80000)) {
                if ((*(u32 *)(o + 0x10) & 8) || (p->flags & 1)) {
                    f32 vx = p->vel[0] - *(f32 *)(o + 0x20);
                    f32 vy = p->vel[1] - *(f32 *)(o + 0x24);
                    f32 vz = p->vel[2] - *(f32 *)(o + 0x28);
                    f32 vd = vx * vx + vy * vy + vz * vz;
                    f32 vl = vd;
                    if (vd > lbl_802019E0) {
                        f32 y;
                        RSQ(y, vd);
                        vl = y;
                    }
                    if (vl > lbl_802019E0) {
                        f32 ex = (*(f32 *)(o + 0x14) + *(f32 *)(o + 0x20) * lbl_80201A10) - (p->pos[0] + p->vel[0] * lbl_80201A10);
                        f32 ey = (*(f32 *)(o + 0x18) + *(f32 *)(o + 0x24) * lbl_80201A10) - (p->pos[1] + p->vel[1] * lbl_80201A10);
                        f32 ez = (*(f32 *)(o + 0x1C) + *(f32 *)(o + 0x28) * lbl_80201A10) - (p->pos[2] + p->vel[2] * lbl_80201A10);
                        f32 ed = ex * ex + ey * ey + ez * ez;
                        f32 el = ed;
                        if (ed > lbl_802019E0) {
                            f32 y;
                            RSQ(y, ed);
                            el = y;
                        }
                        if (el < dist) {
                            *a2 = p->m88 / (p->m88 - vl);
                        } else {
                            *a2 = p->m88 / (p->m88 + vl);
                        }
                    }
                }
                if (lbl_802019E0 != dist) {
                    fn_801343A4(p->mtx, (f32 *)(o + 0x14), sp48);
                    if (sp48[2] <= lbl_802019E0) {
                        sumC += (-p->m80 < sp48[2]) ? -sp48[2] / p->m80 : lbl_80201A04;
                    } else {
                        sumC += (p->m84 > sp48[2]) ? -sp48[2] / p->m84 : lbl_802019F0;
                    }
                    if (lbl_802019E0 != sp48[0] || lbl_802019E0 != sp48[1] || lbl_802019E0 != sp48[2]) {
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
