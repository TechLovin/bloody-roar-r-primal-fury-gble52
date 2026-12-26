/* 0x80017E34-0x8001A544. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_8000EBC4.h"
#include "auto/text_80017E34.h"
#include "auto/text_800B083C.h"
#include "dolphin/mtx.h"

static inline void V3_98_sub(Vec *r, Vec *a, Vec *b) { r->x = a->x - b->x; r->y = a->y - b->y; r->z = a->z - b->z; }

static inline void V3_98_scale_to(Vec *r, Vec *a, f32 k) { r->x = a->x * k; r->y = a->y * k; r->z = a->z * k; }

static inline void V3_98_add(Vec *r, Vec *a) { r->x += a->x; r->y += a->y; r->z += a->z; }

static inline void V3_98_copy(Vec *r, Vec *a) { r->x = a->x; r->y = a->y; r->z = a->z; }


static inline void V3_98_transform(Vec *r, void *mtx, Vec *a) { PSMTXMultVec(mtx, (Vec *) a, (Vec *) r); }

static inline void Vec3_set(f32 *v, f32 x, f32 y, f32 z) { v[0] = x; v[1] = y; v[2] = z; }

static inline void Vec4_set(f32 *v, f32 x, f32 y, f32 z, f32 w) { v[0] = x; v[1] = y; v[2] = z; v[3] = w; }

s32 colTestSet(ColSet *set, ColSet *unused, ColShape *shape) {
    s32 count = 0;
    ColShape *p = set->shapes;
    s32 n = set->count;
    s32 i;
    u32 fl;
    if (n == 0 || (n & 0x80000000)) {
        return 0;
    }
    if (shape->flags & 4) {
        for (i = 0; i < set->count; i++, p++) {
            fl = p->flags;
            if (shape != p && !(fl & 3)) {
                if (fl & 4) {
                    p->depth = 0.0f;
                    if (colSphereSphere(shape, p, p->pos) != 0) count++;
                } else if (fl & 8) {
                    if (colCapsuleSphere(p, shape, p->pos) != 0) count++;
                    p->pos[0] *= -1.0f;
                    p->pos[1] *= -1.0f;
                    p->pos[2] *= -1.0f;
                } else if (fl & 0x10) {
                    p->depth = 0.0f;
                    if (colSphereBox(shape, p, p->pos) != 0) count++;
                } else if (fl & 0x20) {
                    p->depth = 0.0f;
                    if (colSphereBox2(shape, p, p->pos) != 0) count++;
                }
            }
        }
    } else if (shape->flags & 8) {
        for (i = 0; i < set->count; i++, p++) {
            fl = p->flags;
            if (shape != p && !(fl & 3)) {
                if (fl & 4) {
                    p->depth = 0.0f;
                    if (colCapsuleSphere(shape, p, p->pos) != 0) count++;
                } else if (fl & 8) {
                    p->depth = 0.0f;
                    if (colCapsuleSphere(shape, p, p->pos) != 0) count++;
                } else if (fl & 0x10) {
                    p->depth = 0.0f;
                    if (colCapsuleBox(shape, p, p->pos) != 0) count++;
                } else if (fl & 0x20) {
                    p->depth = 0.0f;
                    if (colCapsuleBox2(shape, p, p->pos) != 0) count++;
                }
            }
        }
    } else if (shape->flags & 0x10) {
        for (i = 0; i < set->count; i++, p++) {
            fl = p->flags;
            if (shape != p && !(fl & 3) && (fl & 4)) {
                p->depth = 0.0f;
                if (colSphereBox(shape, p, p->pos) != 0) {
                    count++;
                    p->pos[0] = -p->pos[0];
                    p->pos[1] = -p->pos[1];
                    p->pos[2] = -p->pos[2];
                }
            }
        }
    }
    return count;
}

/* The radius of a sphere whose matrix scales it. GUESS: an inline; every use has 4 bytes of frame for its result. */
static inline f32 colScaledRadius(ColShape *shape) {
    Vec v;
    v.x = shape->radius;
    v.y = 0.0f;
    v.z = 0.0f;
    mtxMultVecSR(&v, shape->mtx, &v);
    return PSVECMag(&v);
}

s32 colSphereSphere(ColShape *a, ColShape *b, f32 *out) {
    f32 va[4];
    f32 vb[4];
    f32 ra, rb;
    if (a->flags & 0x800) {
        MtxPtr mtx = a->mtx;
        va[0] = mtx[0][3];
        va[1] = mtx[1][3];
        va[2] = mtx[2][3];
    } else {
        va[0] = a->start[0];
        va[1] = a->start[1];
        va[2] = a->start[2];
        PSMTXMultVec(a->mtx, (Vec *) va, (Vec *) va);
    }
    if (b->flags & 0x800) {
        MtxPtr mtx = b->mtx;
        vb[0] = mtx[0][3];
        vb[1] = mtx[1][3];
        vb[2] = mtx[2][3];
    } else {
        vb[0] = b->start[0];
        vb[1] = b->start[1];
        vb[2] = b->start[2];
        PSMTXMultVec(b->mtx, (Vec *) vb, (Vec *) vb);
    }
    if (!(a->flags & 0x10000)) {
        ra = a->radius;
    } else {
        ra = colScaledRadius(a);
    }
    if (!(b->flags & 0x10000)) {
        ra += b->radius;
    } else {
        ra += colScaledRadius(b);
    }
    out[0] = va[0] - vb[0];
    out[1] = va[1] - vb[1];
    out[2] = va[2] - vb[2];
    rb = PSVECMag((Vec *) out);
    if (rb > ra) return 0;
    out[3] = ra - rb;
    return 1;
}

/* The radius of a sphere whose matrix scales it. GUESS: an inline; as colScaledRadius, but the vector has four elements. */
static inline f32 colScaledRadius4(ColShape *shape) {
    f32 v[4];
    v[0] = shape->radius;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 0.0f;
    mtxMultVecSR((Vec *) v, shape->mtx, (Vec *) v);
    return PSVECMag((Vec *) v);
}

s32 colSphereBox(ColShape *a, ColShape *b, f32 *out) {
    f32 p[4];
    f32 e[4];
    f32 c[4];
    f32 d[4];
    f32 n[4];
    f32 m[12];
    f32 r31, r30, r29, f;
    u32 flags;
    s32 sel;
    u32 cnt;

    sel = 0;
    if (!(a->flags & 0x10000)) {
        r29 = a->radius;
    } else {
        r29 = colScaledRadius4(a);
    }
    flags = b->flags;
    if (a->flags & 0x800) {
        MtxPtr mtx = a->mtx;
        p[0] = mtx[0][3];
        p[1] = mtx[1][3];
        p[2] = mtx[2][3];
    } else {
        p[0] = a->start[0];
        p[1] = a->start[1];
        p[2] = a->start[2];
        PSMTXMultVec(a->mtx, (Vec *) p, (Vec *) p);
    }
    if (b->mtx != NULL) {
        p[0] -= b->mtx[0][3];
        p[1] -= b->mtx[1][3];
        p[2] -= b->mtx[2][3];
        PSMTXInverse(b->mtx, (f32 (*)[4]) m);
        PSMTXMultVecSR((f32 (*)[4]) m, (Vec *) p, (Vec *) p);
    }
    if (a->flags & 0x400) {
        if ((flags & 0x100000) && p[1] < b->start[1]) return 0;
        if ((flags & 0x200000) && p[1] > b->end[1]) return 0;
        if ((flags & 0x10000) && p[2] < b->start[2]) return 0;
        if ((flags & 0x40000) && p[2] > b->end[2]) return 0;
        if ((flags & 0x20000) && p[0] < b->start[0]) return 0;
        if ((flags & 0x80000) && p[0] > b->end[0]) return 0;
        cnt = 3;
        goto have;
    }
    cnt = 0;
    V3_98_copy((Vec *)c, (Vec *)p);
    if (flags & 0x20000) {
        if (p[0] <= b->start[0] - r29) return 0;
        if (p[0] < b->start[0]) {
            e[0] = b->start[0];
            if (b->start[1] != b->end[1] && b->start[2] != b->end[2]) sel |= 0x800000;
            goto xdone;
        }
    }
    if (flags & 0x80000) {
        if (p[0] >= b->end[0] + r29) return 0;
        if (p[0] > b->end[0]) {
            e[0] = b->end[0];
            if (b->start[1] != b->end[1] && b->start[2] != b->end[2]) sel |= 0x2000000;
            goto xdone;
        }
    }
    cnt = 1;
    e[0] = 0.0f;
    c[0] = 0.0f;
xdone:
    if (flags & 0x100000) {
        if (p[1] <= b->start[1] - r29) return 0;
        if (p[1] < b->start[1]) {
            e[1] = b->start[1];
            if (b->start[0] != b->end[0] && b->start[2] != b->end[2]) sel |= 0x4000000;
            goto ydone;
        }
    }
    if (flags & 0x200000) {
        if (p[1] >= b->end[1] + r29) return 0;
        if (p[1] > b->end[1]) {
            e[1] = b->end[1];
            if (b->start[0] != b->end[0] && b->start[2] != b->end[2]) sel |= 0x8000000;
            goto ydone;
        }
    }
    cnt += 1;
    e[1] = 0.0f;
    c[1] = 0.0f;
ydone:
    if (flags & 0x10000) {
        if (p[2] < b->start[2]) {
            e[2] = b->start[2];
            if (b->start[0] != b->end[0] && b->start[1] != b->end[1]) sel |= 0x400000;
            goto zdone;
        }
    }
    if (flags & 0x40000) {
        if (p[2] >= b->end[2] + r29) return 0;
        if (p[2] > b->end[2]) {
            e[2] = b->end[2];
            if (b->start[0] != b->end[0] && b->start[1] != b->end[1]) sel |= 0x1000000;
            goto zdone;
        }
    }
    cnt += 1;
    e[2] = 0.0f;
    c[2] = 0.0f;
zdone:
    V3_98_sub((Vec *)e, (Vec *)c, (Vec *)e);
    f = PSVECMag((Vec *) e);
    r30 = f;
    if (f >= r29) return 0;
have:
    r31 = 3.4028235e38f;
    if (cnt < 3) {
        f32 len, k;
        sel ^= (flags << 6) & 0x0FC00000;
        len = PSVECMag((Vec *) e);
        if (0.0f != len) {
            k = 1.0f / len;
            p[0] = e[0] * k;
            p[1] = e[1] * k;
            p[2] = e[2] * k;
        }
        r31 = r30;
    } else {
        V3_98_sub((Vec *)d, (Vec *)b->start, (Vec *)p);
        V3_98_sub((Vec *)n, (Vec *)p, (Vec *)b->end);
        if (b->start[0] != b->end[0] && b->start[2] != b->end[2]) {
            if (flags & 0x100000) {
                r31 = d[1];
                sel = 0x4000000;
            }
            if (flags & 0x200000) {
                r30 = n[1];
                if (n[1] < r31) {
                    r31 = r30;
                    sel = 0x8000000;
                }
            }
        }
        if (b->start[0] != b->end[0] && b->start[1] != b->end[1]) {
            if ((flags & 0x10000) && d[2] < r31) {
                r31 = d[2];
                sel = 0x400000;
            }
            if ((flags & 0x40000) && n[2] < r31) {
                r31 = n[2];
                sel = 0x1000000;
            }
        }
        if (b->start[1] != b->end[1] && b->start[2] != b->end[2]) {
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
            p[0] = -1.0f;
            p[2] = p[1] = 0.0f;
            break;
        case 0x2000000:
            p[0] = 1.0f;
            p[2] = p[1] = 0.0f;
            break;
        case 0x4000000:
            p[0] = 0.0f;
            p[1] = -1.0f;
            p[2] = 0.0f;
            break;
        case 0x8000000:
            p[0] = 0.0f;
            p[1] = 1.0f;
            p[2] = 0.0f;
            break;
        case 0x400000:
            ((Vec *)p)->y = ((Vec *)p)->x = 0.0f;
            ((Vec *)p)->z = -1.0f;
            break;
        case 0x1000000: {
            Vec *v = (Vec *)p;
            v->y = v->x = 0.0f;
            v->z = 1.0f;
            break;
        }
        }
    }
    b->flags &= 0xF03FFFFF;
    b->flags |= sel;
    if (b->mtx != NULL) {
        PSMTXMultVecSR(b->mtx, (Vec *) p, (Vec *) out);
    } else {
        out[0] = p[0];
        out[1] = p[1];
        out[2] = p[2];
    }
    out[3] = r29 - r31;
    return 1;
}

s32 colSphereBox2(ColShape *a, ColShape *b, f32 *out) {
    Vec p;
    f32 m[12];
    f32 r31, r30, f;
    u32 flags;
    s32 sel;

    if (!(a->flags & 0x10000)) {
        r30 = a->radius;
    } else {
        r30 = colScaledRadius4(a);
    }
    flags = b->flags;
    if (a->flags & 0x800) {
        MtxPtr mtx = a->mtx;
        p.x = mtx[0][3];
        p.y = mtx[1][3];
        p.z = mtx[2][3];
    } else {
        p.x = a->start[0];
        p.y = a->start[1];
        p.z = a->start[2];
        PSMTXMultVec(a->mtx, &p, &p);
    }
    if (b->mtx != NULL) {
        p.x -= b->mtx[0][3];
        p.y -= b->mtx[1][3];
        p.z -= b->mtx[2][3];
        PSMTXInverse(b->mtx, (f32 (*)[4]) m);
        PSMTXMultVecSR((f32 (*)[4]) m, &p, &p);
    }
    r31 = 3.4028235e38f;
    sel = 0;
    if (flags & 0x100000) {
        sel = 0x4000000;
        r31 = p.y - b->start[1];
    }
    if (flags & 0x200000) {
        f = b->end[1] - p.y;
        if (f < r31) {
            r31 = f;
            sel = 0x8000000;
        }
    }
    if (flags & 0x10000) {
        f = p.z - b->start[2];
        if (f < r31) {
            r31 = f;
            sel = 0x400000;
        }
    }
    if (flags & 0x40000) {
        f = b->end[2] - p.z;
        if (f < r31) {
            r31 = f;
            sel = 0x1000000;
        }
    }
    if (flags & 0x20000) {
        f = p.x - b->start[0];
        if (f < r31) {
            r31 = f;
            sel = 0x800000;
        }
    }
    if (flags & 0x80000) {
        f = b->end[0] - p.x;
        if (f < r31) {
            r31 = f;
            sel = 0x2000000;
        }
    }
    if (r31 >= r30) {
        return 0;
    }
    b->flags &= 0xF03FFFFF;
    b->flags |= sel;
    switch (sel) {
    case 0x800000:
        p.x = 1.0f;
        p.z = p.y = 0.0f;
        break;
    case 0x2000000:
        p.x = -1.0f;
        p.z = p.y = 0.0f;
        break;
    case 0x4000000:
        p.x = 0.0f;
        p.y = 1.0f;
        p.z = 0.0f;
        break;
    case 0x8000000:
        p.x = 0.0f;
        p.y = -1.0f;
        p.z = 0.0f;
        break;
    case 0x400000:
        p.x = 0.0f;
        p.y = 0.0f;
        p.z = 1.0f;
        break;
    case 0x1000000:
        p.x = 0.0f;
        p.y = 0.0f;
        p.z = -1.0f;
        break;
    }
    if (b->mtx != NULL) {
        PSMTXMultVecSR(b->mtx, &p, (Vec *) out);
    } else {
        out[0] = p.x;
        out[1] = p.y;
        out[2] = p.z;
    }
    out[3] = r30 - r31;
    return 1;
}

s32 colCapsuleSphere(ColShape *a, ColShape *b, f32 *out) {
    f32 pa[4];
    f32 pb[4];
    f32 e[4];
    f32 d[4];
    f32 hit[4];
    f32 t[4];
    f32 u[4];
    Vec *dir;
    f32 r, dot, len;

    if (!(a->flags & 0x10000)) {
        r = a->radius;
    } else {
        Vec4_set(t, a->radius, 0.0f, 0.0f, 0.0f);
        mtxMultVecSR((Vec *) t, a->mtx, (Vec *) t);
        r = PSVECMag((Vec *) t);
    }
    if (!(b->flags & 0x10000)) {
        r += b->radius;
    } else {
        Vec4_set(u, b->radius, 0.0f, 0.0f, 0.0f);
        mtxMultVecSR((Vec *) u, b->mtx, (Vec *) u);
        r += PSVECMag((Vec *) u);
    }
    V3_98_copy((Vec *)pa, (Vec *)&a->start);
    V3_98_copy((Vec *)d, (Vec *)&a->end);
    V3_98_transform((Vec *)pa, a->mtx, (Vec *)pa);
    if (a->flags & 0x10000000) {
        V3_98_copy((Vec *)&a->end, (Vec *)pa);
    } else if (a->mtx2 != NULL && !(a->flags & 0x20000000)) {
        V3_98_transform((Vec *)d, a->mtx2, (Vec *)d);
    } else {
        V3_98_transform((Vec *)d, a->mtx, (Vec *)d);
    }
    if (b->flags & 0x800) {
        MtxPtr mtx = b->mtx;
        pb[0] = mtx[0][3];
        pb[1] = mtx[1][3];
        pb[2] = mtx[2][3];
    } else {
        V3_98_copy((Vec *)pb, (Vec *)&b->start);
        V3_98_transform((Vec *)pb, b->mtx, (Vec *)pb);
    }
    V3_98_sub((Vec *)e, (Vec *)pb, (Vec *)d);
    len = PSVECMag((Vec *) e);
    if (len <= r) {
        V3_98_scale_to((Vec *)out, (Vec *)e, -1.0f);
    } else {
        V3_98_sub((Vec *)d, (Vec *)d, (Vec *)pa);
        V3_98_sub((Vec *)e, (Vec *)pb, (Vec *)pa);
        len = PSVECMag((Vec *) e);
        if (len <= r) {
            V3_98_scale_to((Vec *)out, (Vec *)e, -1.0f);
        } else {
            if (!d[0] && !d[1] && !d[2]) {
                return 0;
            }
            dir = (Vec *)d;
            dot = e[0] * dir->x + e[1] * dir->y + e[2] * dir->z;
            len = PSVECSquareMag((Vec *) d);
            if (!(0.0f < dot) || !(dot < len)) {
                return 0;
            }
            V3_98_scale_to((Vec *)hit, dir, dot / len);
            V3_98_add((Vec *)hit, (Vec *)pa);
            V3_98_sub((Vec *)out, (Vec *)hit, (Vec *)pb);
            len = PSVECMag((Vec *) out);
            if (len > r) {
                return 0;
            }
        }
    }
    out[3] = r - len;
    return 1;
}

s32 colCapsuleBox(ColShape *a, ColShape *b, f32 *out) {
    f32 P[4];
    f32 Q[4];
    f32 m[12];
    s32 cnt[6] = { 0, 0, 0, 0, 0, 0 };
    u32 flags;
    s32 hit = 0;
    s32 miss = 0;
    f32 x, y, z;

    V3_98_copy((Vec *)P, (Vec *)&a->start);
    V3_98_copy((Vec *)Q, (Vec *)&a->end);
    V3_98_transform((Vec *)P, a->mtx, (Vec *)P);
    if (a->flags & 0x10000000) {
        V3_98_copy((Vec *)&a->end, (Vec *)P);
    } else if (a->mtx2 != NULL && !(a->flags & 0x20000000)) {
        V3_98_transform((Vec *)Q, a->mtx2, (Vec *)Q);
    } else {
        V3_98_transform((Vec *)Q, a->mtx, (Vec *)Q);
    }
    if (b->mtx != NULL) {
        P[0] -= b->mtx[0][3];
        P[1] -= b->mtx[1][3];
        P[2] -= b->mtx[2][3];
        Q[0] -= b->mtx[0][3];
        Q[1] -= b->mtx[1][3];
        Q[2] -= b->mtx[2][3];
        PSMTXInverse(b->mtx, (f32 (*)[4]) m);
        PSMTXMultVecSR((f32 (*)[4]) m, (Vec *) P, (Vec *) P);
        PSMTXMultVecSR((f32 (*)[4]) m, (Vec *) Q, (Vec *) Q);
    }
    if (a->radius) {
        if (P[0] <= b->start[0]) cnt[0]++;
        if (Q[0] <= b->start[0]) cnt[0]++;
        if (cnt[0] == 2) return 0;
        if (P[0] >= b->end[0]) cnt[1]++;
        if (Q[0] >= b->end[0]) cnt[1]++;
        if (cnt[1] == 2) return 0;
        if (P[1] <= b->start[1]) cnt[2]++;
        if (Q[1] <= b->start[1]) cnt[2]++;
        if (cnt[2] == 2) return 0;
        if (P[1] >= b->end[1]) cnt[3]++;
        if (Q[1] >= b->end[1]) cnt[3]++;
        if (cnt[3] == 2) return 0;
        /* the original tests P's x, not z, against the z planes */
        if (P[0] <= b->start[2]) cnt[4]++;
        if (Q[2] <= b->start[2]) cnt[4]++;
        if (cnt[4] == 2) return 0;
        if (P[0] >= b->end[2]) cnt[5]++;
        if (Q[2] >= b->end[2]) cnt[5]++;
        if (cnt[5] == 2) return 0;
    }
    flags = b->flags;
    if (flags & 0x100000) {
        x = P[0] + (Q[0] - P[0]) * ((b->start[1] - P[1]) / (Q[1] - P[1]));
        z = P[2] + (Q[2] - P[2]) * ((b->start[1] - P[1]) / (Q[1] - P[1]));
        if (x >= b->start[0] && x <= b->end[0] && z >= b->start[2] && z <= b->end[2]) {
            if (a->radius && cnt[2] == 0) {
                miss = 1;
            } else {
                out[0] = x;
                out[1] = b->start[1];
                out[2] = z;
                hit |= 0x4000000;
            }
        }
    }
    if (flags & 0x200000) {
        x = P[0] + (Q[0] - P[0]) * ((b->end[1] - P[1]) / (Q[1] - P[1]));
        z = P[2] + (Q[2] - P[2]) * ((b->end[1] - P[1]) / (Q[1] - P[1]));
        if (x >= b->start[0] && x <= b->end[0] && z >= b->start[2] && z <= b->end[2]) {
            if (a->radius && cnt[3] == 0) {
                miss = 1;
            } else {
                out[0] = x;
                out[1] = b->end[1];
                out[2] = z;
                hit |= 0x8000000;
            }
        }
    }
    if (flags & 0x10000) {
        x = P[0] + (Q[0] - P[0]) * ((b->start[2] - P[2]) / (Q[2] - P[2]));
        y = P[1] + (Q[1] - P[1]) * ((b->start[2] - P[2]) / (Q[2] - P[2]));
        if (x >= b->start[0] && x <= b->end[0] && y >= b->start[1] && y <= b->end[1]) {
            if (a->radius && cnt[4] == 0) {
                miss = 1;
            } else {
                out[0] = x;
                out[1] = y;
                out[2] = b->start[2];
                hit |= 0x400000;
            }
        }
    }
    if (flags & 0x40000) {
        x = P[0] + (Q[0] - P[0]) * ((b->end[2] - P[2]) / (Q[2] - P[2]));
        y = P[1] + (Q[1] - P[1]) * ((b->end[2] - P[2]) / (Q[2] - P[2]));
        if (x >= b->start[0] && x <= b->end[0] && y >= b->start[1] && y <= b->end[1]) {
            if (a->radius && cnt[5] == 0) {
                miss = 1;
            } else {
                out[0] = x;
                out[1] = y;
                out[2] = b->end[2];
                hit |= 0x1000000;
            }
        }
    }
    if (flags & 0x20000) {
        y = P[1] + (Q[1] - P[1]) * ((b->start[0] - P[0]) / (Q[0] - P[0]));
        z = P[2] + (Q[2] - P[2]) * ((b->start[0] - P[0]) / (Q[0] - P[0]));
        if (y >= b->start[1] && y <= b->end[1] && z >= b->start[2] && z <= b->end[2]) {
            if (a->radius && cnt[0] == 0) {
                miss = 1;
            } else {
                out[0] = b->start[0];
                out[1] = y;
                out[2] = z;
                hit |= 0x800000;
            }
        }
    }
    if (flags & 0x80000) {
        y = P[1] + (Q[1] - P[1]) * ((b->end[0] - P[0]) / (Q[0] - P[0]));
        z = P[2] + (Q[2] - P[2]) * ((b->end[0] - P[0]) / (Q[0] - P[0]));
        if (y >= b->start[1] && y <= b->end[1] && z >= b->start[2] && z <= b->end[2]) {
            if (a->radius && cnt[1] == 0) {
                miss = 1;
            } else {
                out[0] = b->end[0];
                out[1] = y;
                out[2] = z;
                hit |= 0x2000000;
            }
        }
    }
    if (a->radius) {
        if (hit == 0 && miss == 0) return 0;
    } else if (hit == 0) {
        return 0;
    }
    if (b->mtx != NULL) {
        PSMTXMultVecSR(b->mtx, (Vec *) out, (Vec *) out);
        out[0] += b->mtx[0][3];
        out[1] += b->mtx[1][3];
        out[2] += b->mtx[2][3];
    }
    b->flags &= 0xF03FFFFF;
    b->flags |= hit;
    out[3] = 1.0f;
    return 1;
}

s32 colCapsuleBox2(ColShape *a, ColShape *b, f32 *out) {
    f32 P[4];
    f32 Q[4];
    f32 m[12];
    u32 flags;
    s32 hit = 0;
    s32 miss = 0;
    s32 n;
    f32 x, y, z;

    V3_98_copy((Vec *)P, (Vec *)&a->start);
    V3_98_copy((Vec *)Q, (Vec *)&a->end);
    V3_98_transform((Vec *)P, a->mtx, (Vec *)P);
    if (a->flags & 0x10000000) {
        V3_98_copy((Vec *)&a->end, (Vec *)P);
    } else if (a->mtx2 != NULL && !(a->flags & 0x20000000)) {
        V3_98_transform((Vec *)Q, a->mtx2, (Vec *)Q);
    } else {
        V3_98_transform((Vec *)Q, a->mtx, (Vec *)Q);
    }
    if (b->mtx != NULL) {
        P[0] -= b->mtx[0][3];
        P[1] -= b->mtx[1][3];
        P[2] -= b->mtx[2][3];
        Q[0] -= b->mtx[0][3];
        Q[1] -= b->mtx[1][3];
        Q[2] -= b->mtx[2][3];
        PSMTXInverse(b->mtx, (f32 (*)[4]) m);
        PSMTXMultVecSR((f32 (*)[4]) m, (Vec *) P, (Vec *) P);
        PSMTXMultVecSR((f32 (*)[4]) m, (Vec *) Q, (Vec *) Q);
    }
    flags = b->flags;
    if (flags & 0x100000) {
        if (a->radius) {
            n = 0;
            if (P[1] >= b->start[1]) n = 1;
            if (Q[1] >= b->start[1]) n++;
            if (n == 0) {
                miss = 1;
                goto face2;
            }
            if (n == 2) goto face2;
        }
        x = P[0] + (Q[0] - P[0]) * ((b->start[1] - P[1]) / (Q[1] - P[1]));
        z = P[2] + (Q[2] - P[2]) * ((b->start[1] - P[1]) / (Q[1] - P[1]));
        if (x >= b->start[0] && x <= b->end[0] && z >= b->start[2] && z <= b->end[2]) {
            out[0] = x;
            out[1] = b->start[1];
            out[2] = z;
            hit |= 0x4000000;
        }
    }
face2:
    if (flags & 0x200000) {
        if (a->radius) {
            n = 0;
            if (P[1] <= b->end[1]) n = 1;
            if (Q[1] <= b->end[1]) n++;
            if (n == 0) {
                miss = 1;
                goto face3;
            }
            if (n == 2) goto face3;
        }
        x = P[0] + (Q[0] - P[0]) * ((b->end[1] - P[1]) / (Q[1] - P[1]));
        z = P[2] + (Q[2] - P[2]) * ((b->end[1] - P[1]) / (Q[1] - P[1]));
        if (x >= b->start[0] && x <= b->end[0] && z >= b->start[2] && z <= b->end[2]) {
            out[0] = x;
            out[1] = b->end[1];
            out[2] = z;
            hit |= 0x8000000;
        }
    }
face3:
    if (flags & 0x10000) {
        if (a->radius) {
            n = 0;
            if (P[2] >= b->start[2]) n = 1;
            if (Q[2] >= b->start[2]) n++;
            if (n == 0) {
                miss = 1;
                goto face4;
            }
            if (n == 2) goto face4;
        }
        x = P[0] + (Q[0] - P[0]) * ((b->start[2] - P[2]) / (Q[2] - P[2]));
        y = P[1] + (Q[1] - P[1]) * ((b->start[2] - P[2]) / (Q[2] - P[2]));
        if (x >= b->start[0] && x <= b->end[0] && y >= b->start[1] && y <= b->end[1]) {
            out[0] = x;
            out[1] = y;
            out[2] = b->start[2];
            hit |= 0x400000;
        }
    }
face4:
    if (flags & 0x40000) {
        if (a->radius) {
            n = 0;
            if (P[2] <= b->end[2]) n = 1;
            if (Q[2] <= b->end[2]) n++;
            if (n == 0) {
                miss = 1;
                goto face5;
            }
            if (n == 2) goto face5;
        }
        x = P[0] + (Q[0] - P[0]) * ((b->end[2] - P[2]) / (Q[2] - P[2]));
        y = P[1] + (Q[1] - P[1]) * ((b->end[2] - P[2]) / (Q[2] - P[2]));
        if (x >= b->start[0] && x <= b->end[0] && y >= b->start[1] && y <= b->end[1]) {
            out[0] = x;
            out[1] = y;
            out[2] = b->end[2];
            hit |= 0x1000000;
        }
    }
face5:
    if (flags & 0x20000) {
        if (a->radius) {
            n = 0;
            if (P[0] >= b->start[0]) n = 1;
            if (Q[0] >= b->start[0]) n++;
            if (n == 0) {
                miss = 1;
                goto face6;
            }
            if (n == 2) goto face6;
        }
        y = P[1] + (Q[1] - P[1]) * ((b->start[0] - P[0]) / (Q[0] - P[0]));
        z = P[2] + (Q[2] - P[2]) * ((b->start[0] - P[0]) / (Q[0] - P[0]));
        if (y >= b->start[1] && y <= b->end[1] && z >= b->start[2] && z <= b->end[2]) {
            out[0] = b->start[0];
            out[1] = y;
            out[2] = z;
            hit |= 0x800000;
        }
    }
face6:
    if (flags & 0x80000) {
        if (a->radius) {
            n = 0;
            if (P[0] <= b->end[0]) n = 1;
            if (Q[0] <= b->end[0]) n++;
            if (n == 0) {
                miss = 1;
                goto done;
            }
            if (n == 2) goto done;
        }
        y = P[1] + (Q[1] - P[1]) * ((b->end[0] - P[0]) / (Q[0] - P[0]));
        z = P[2] + (Q[2] - P[2]) * ((b->end[0] - P[0]) / (Q[0] - P[0]));
        if (y >= b->start[1] && y <= b->end[1] && z >= b->start[2] && z <= b->end[2]) {
            out[0] = b->end[0];
            out[1] = y;
            out[2] = z;
            hit |= 0x2000000;
        }
    }
done:
    if (a->radius && hit == 0 && miss == 0) {
        return 0;
    }
    if (b->mtx != NULL) {
        PSMTXMultVecSR(b->mtx, (Vec *) out, (Vec *) out);
        out[0] += b->mtx[0][3];
        out[1] += b->mtx[1][3];
        out[2] += b->mtx[2][3];
    }
    b->flags &= 0xF03FFFFF;
    b->flags |= hit;
    out[3] = 1.0f;
    return 1;
}

void colProjectPointSide(ColShape *obj, Vec *point, f32 *dst) {
    switch (obj->flags) {
    case 0x800000:
        Vec3_set(dst, obj->start[0], point->y, point->z);
        break;
    case 0x2000000:
        Vec3_set(dst, obj->end[0], point->y, point->z);
        break;
    case 0x4000000:
        Vec3_set(dst, point->x, obj->start[1], point->z);
        break;
    case 0x8000000:
        Vec3_set(dst, point->x, obj->end[1], point->z);
        break;
    case 0x400000:
        Vec3_set(dst, point->x, point->y, obj->start[2]);
        break;
    case 0x1000000:
        Vec3_set(dst, point->x, point->y, obj->end[2]);
        break;
    }
    if (obj->mtx != 0) {
        PSMTXMultVec(obj->mtx, (Vec *) dst, (Vec *) dst);
    }
}

void fn_8001A3A4(ColShape *shape, Vec *point, Vec *dst) {
    colProjectPointSide(shape, point, &dst->x);
}

Txg *txgLoad(char *path, s32 flags) {
    Asset *r = assetLoad(path, flags | 8);
    if (r == NULL) {
        return NULL;
    }
    return r->textures;
}

void txgRelocate(Txg *tbl, s32 unused1) {
    u32 i, j;
    TxgEntry *e;
    for (i = 1; i <= tbl->count; i++) {
        tbl->entries[i - 1] = (TxgEntry *)((u32)tbl->entries[i - 1] + (u32)tbl);
    }
    for (i = 0; i < tbl->count; i++) {
        for (j = 0; j < tbl->entries[i]->count; j++) {
            tbl->entries[i]->data[j] += (u32)tbl;
        }
        e = tbl->entries[i];
        if (e->type == GX_TF_C4 || e->type - GX_TF_C8 <= 1) { /* GX_TF_C4, C8 and C14X2; as three comparisons it does not match */
            if (e->flags & 1) {
                e->data[e->count] += (u32)tbl;
            } else if (e->paletteCount != 0) {
                for (j = e->count; j < tbl->entries[i]->count + tbl->entries[i]->paletteCount; j++) {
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
