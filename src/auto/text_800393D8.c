/* 0x800393D8-0x8003AA6C. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern f32 PSVECMag(void *);
extern f32 PSVECMag(void *);
extern f32 PSVECMag(void *);
typedef struct Fn3999CTgt { char pad0[0x120]; s32 f120; char pad124[0x4]; s32 f128; } Fn3999CTgt;
typedef struct Fn3999CInfo { char pad0[0x30]; f32 f30; } Fn3999CInfo;
typedef struct Fn3999CMid { char pad0[0x38]; Fn3999CInfo *f38; } Fn3999CMid;
typedef struct Fn3999C {
    char pad0[0x38]; Fn3999CTgt *f38; char pad3C[0xCC];
    Fn3999CMid *f108; char pad10C[0x18]; s32 f124; s32 f128; char pad12C[0x70];
    s32 f19C; char pad1A0[0xC]; s32 f1AC; char pad1B0[0x2C]; s32 f1DC; char pad1E0[8];
    s32 f1E8; char pad1EC[0x20]; s32 f20C; char pad210[8]; s32 f218;
} Fn3999C;
extern f32 PSVECMag(void *);
extern f32 lbl_80200660;
extern f64 lbl_80200668;
extern f64 lbl_80200670;

static inline f32 fsqrt_80200660(f32 d) {
    if (d > lbl_80200660) {
        volatile f32 s;
        f64 r = __frsqrte(d);
        r = lbl_80200668 * r * -(((f64) d * (r * r)) - lbl_80200670);
        r = lbl_80200668 * r * -(((f64) d * (r * r)) - lbl_80200670);
        r = lbl_80200668 * r * -(((f64) d * (r * r)) - lbl_80200670);
        s = (f32) ((f64) d * r);
        d = s;
    }
    return d;
}

extern f32 lbl_80200684;
extern f32 PSVECDistance(f32 *, f32 *);
extern u16 fn_8003A930(void *, s32);
extern f32 *lbl_801FF46C;
extern s32 fn_80008924(const char *, ...);
s32 fn_80006854(f32 x, f32 y);
extern f32 *lbl_801FF46C;
extern f32 *lbl_801FF46C;
extern s16 lbl_801AA188[];
s32 fn_80008924(const char *fmt, ...);
void fn_80011F5C(s32 arg0, s32 arg1);
extern void fn_80012874(void *, f32 *);
void fn_800123B8(u8 *o, f32 *arg1);
void fn_800125D4(u8 *arg0, f32 *arg1);
s32 fn_800127A4(void *arg0);
void fn_80012874(void *arg0, f32 *arg1);
void fn_80012B20(char *arg0);
extern void fn_8003AA44(void *);
extern u8 lbl_801AA6A0[];
extern u8 lbl_801AA6A0[];
extern s16 lbl_801AA188[];
void fn_800393D8(u8 *arg0) {
    extern f32 lbl_80200660;
    f32 z;
    *(s32 *)(arg0 + 0x1AC) = 0;
    *(s32 *)(arg0 + 0x1B0) = 0;
    z = lbl_80200660;
    *(f32 *)(arg0 + 0x1B4) = z;
    *(f32 *)(arg0 + 0x1B8) = z;
    *(f32 *)(arg0 + 0x1BC) = z;
    *(f32 *)(arg0 + 0x1C0) = z;
    *(s32 *)(arg0 + 0x1C4) = 0;
    *(f32 *)(arg0 + 0x1C8) = z;
    *(f32 *)(arg0 + 0x1CC) = z;
    *(s32 *)(arg0 + 0x1D0) = 0;
    *(f32 *)(arg0 + 0x1D4) = z;
    *(f32 *)(arg0 + 0x1D8) = z;
    *(s32 *)(arg0 + 0x1DC) = 0;
    *(f32 *)(arg0 + 0x1E0) = z;
    *(f32 *)(arg0 + 0x1E4) = z;
    *(s32 *)(arg0 + 0x1E8) = 0;
    *(f32 *)(arg0 + 0x1EC) = z;
    *(f32 *)(arg0 + 0x1F0) = z;
    *(f32 *)(arg0 + 0x1F4) = z;
    *(f32 *)(arg0 + 0x1F8) = z;
    *(f32 *)(arg0 + 0x1FC) = z;
    *(f32 *)(arg0 + 0x200) = z;
    *(f32 *)(arg0 + 0x204) = z;
    *(f32 *)(arg0 + 0x208) = z;
    *(s32 *)(arg0 + 0x20C) = 0;
}

typedef struct F3A254Tbl {
    char pad[0xC]; f32 c; char pad2[0x1C]; f32 x2c;
} F3A254Tbl;
typedef struct F3A254Sub { char pad[0x2C4]; char *unk2C4; } F3A254Sub;
typedef struct F3A254Obj {
    char pad0[0x38]; F3A254Sub *unk38; char pad3C[0x6C]; f32 a8; char padAC[0xC]; f32 b8; char padBC[0xC]; f32 c8;
} F3A254Obj;
typedef struct F3A254Peer { char pad[0x108]; F3A254Obj *unk108; } F3A254Peer;
typedef struct F3A254 {
    char pad0[0x38]; F3A254Peer *unk38; char pad3C[0xCC]; F3A254Obj *unk108; char pad10C[0x28]; s32 unk134;
} F3A254;
void fn_80039448(s32 arg0) {
    fn_800125D4(*(void **)(arg0 + 0x108), (f32 *)(arg0 + 0x1EC));
    fn_80011F5C(*(s32 *)(arg0 + 0x108), *(s32 *)(arg0 + 0x20C));
}

void fn_80039488(void *arg0) {
    f32 v[3];
    f32 a;
    fn_80012874(*(void **)((char *)arg0 + 0x108), v);
    *(f32 *)((char *)arg0 + 0x1FC) = v[0] - *(f32 *)((char *)arg0 + 0x17C);
    *(f32 *)((char *)arg0 + 0x200) = v[1] - *(f32 *)((char *)arg0 + 0x180);
    *(f32 *)((char *)arg0 + 0x204) = v[2] - *(f32 *)((char *)arg0 + 0x184);
}

extern s32 fn_80039624(void *, s32);
extern void *fn_80047480(void);
extern f32 PSVECMag(void *);
extern f64 lbl_80200678;
extern f32 fn_80047458(s32);
extern void *fn_80047480();
typedef struct { f32 x, y, z; } V3_394;
void fn_800394EC(char *arg0, s32 arg1) {
    V3_394 v;
    V3_394 d;
    char *p;
    f32 t;
    v.x = *(f32 *)((char *)fn_80047480(0) + 0xC);
    v.y = fn_80047458(0);
    v.z = *(f32 *)((char *)fn_80047480(0) + 0x2C);
    fn_80012874(*(void **)(arg0 + 0x108), (f32 *)(arg0 + 0x17C));
    *(s32 *)(arg0 + 0x190) = fn_800127A4(*(void **)(arg0 + 0x108));
    *(s32 *)(arg0 + 0x18C) = fn_80039624(arg0, *(s32 *)(arg0 + 0x190));
    d.x = *(f32 *)(arg0 + 0x17C) - v.x;
    d.y = *(f32 *)(arg0 + 0x180) - v.y;
    d.z = *(f32 *)(arg0 + 0x184) - v.z;
    *(s32 *)(arg0 + 0x194) = ((fn_80006854(d.x, -d.z) - *(s32 *)(arg0 + 0x190)) << 16) >> 16;
    *(f32 *)(arg0 + 0x198) = PSVECMag(&d);
    p = *(char **)(*(char **)(arg0 + 0x108) + 0x38);
    t = *(f32 *)(arg0 + 0x154);
    *(u32 *)(arg0 + 0x124) &= 0xFFFBFFFF;
    if (*(f32 *)(*(char **)(p + 0x2C4) + 0x60) > lbl_80200678 + t
        && *(f32 *)(*(char **)(p + 0xEB8) + 0x60) > lbl_80200678 + t
        && *(f32 *)(*(char **)(p + 0xC9C) + 0x60) > lbl_80200678 + t) {
        *(u32 *)(arg0 + 0x124) |= 0x40000;
    }
}

extern f32 lbl_80200680;
s32 fn_80039624(void *arg0, s32 arg1) {
    return ((arg1 + (s32) (lbl_80200680 * *(f32 *)((char *)*(void **)((char *)*(void **)((char *)arg0 + 0x108) + 0x38) + 0x30))) << 16) >> 16;
}

s32 fn_8003965C(void *arg0, s32 arg1) {
    return ((arg1 - (s32) (lbl_80200680 * *(f32 *)((char *)*(void **)((char *)*(void **)((char *)arg0 + 0x108) + 0x38) + 0x30))) << 16) >> 16;
}

extern f32 lbl_80200684;
void fn_80039694(void *self, int unused) {
    u8 *arg0 = self;
    f32 pos[3];
    f32 mid0[3];
    f32 tgt0[3];
    f32 mid1[3];
    f32 d[3];
    f32 a[3];
    f32 b[3];
    u8 *p;
    f32 *m;
    f32 *pa = a;
    f32 *pb = b;
    p = *(u8 **)(arg0 + 0x38);
    if (p != NULL && *(u32 *)(p + 0x108) == 0) {
        p = NULL;
    }
    *(u32 *)(arg0 + 0x1AC) &= ~3;
    *(u32 *)(arg0 + 0x20C) = 0;
    *(f32 *)(arg0 + 0x1EC) = lbl_80200660;
    *(f32 *)(arg0 + 0x1F0) = lbl_80200660;
    *(f32 *)(arg0 + 0x1F4) = lbl_80200660;
    pos[0] = *(f32 *)((u8 *)fn_80047480(0) + 0xC);
    pos[1] = fn_80047458(0);
    pos[2] = *(f32 *)((u8 *)fn_80047480(0) + 0x2C);
    if (p != NULL) {
        m = (f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(p + 0x108) + 0x38) + 0x4E0) + 0x44);
        pa[0] = m[3];
        pa[1] = m[7];
        pa[2] = m[11];
        m = (f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(p + 0x108) + 0x38) + 0x2C4) + 0x44);
        pb[0] = m[3];
        pb[1] = m[7];
        pb[2] = m[11];
        mid0[0] = lbl_80200684 * (pa[0] - pb[0]) + pb[0];
        mid0[1] = lbl_80200684 * (pa[1] - pb[1]) + pb[1];
        mid0[2] = lbl_80200684 * (pa[2] - pb[2]) + pb[2];
        tgt0[0] = *(f32 *)(p + 0x17C);
        tgt0[1] = *(f32 *)(p + 0x180);
        tgt0[2] = *(f32 *)(p + 0x184);
    } else {
        mid0[0] = pos[0];
        mid0[1] = pos[1];
        mid0[2] = pos[2];
        tgt0[0] = pos[0];
        tgt0[1] = pos[1];
        tgt0[2] = pos[2];
    }
    m = (f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(arg0 + 0x108) + 0x38) + 0x4E0) + 0x44);
    pa[0] = m[3];
    pa[1] = m[7];
    pa[2] = m[11];
    m = (f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(arg0 + 0x108) + 0x38) + 0x2C4) + 0x44);
    pb[0] = m[3];
    pb[1] = m[7];
    pb[2] = m[11];
    mid1[0] = lbl_80200684 * (pa[0] - pb[0]) + pb[0];
    mid1[1] = lbl_80200684 * (pa[1] - pb[1]) + pb[1];
    mid1[2] = lbl_80200684 * (pa[2] - pb[2]) + pb[2];
    d[0] = *(f32 *)(arg0 + 0x17C) - tgt0[0];
    d[1] = *(f32 *)(arg0 + 0x180) - tgt0[1];
    d[2] = *(f32 *)(arg0 + 0x184) - tgt0[2];
    *(s32 *)(arg0 + 0x19C) = (s16)(fn_80006854(d[0], -d[2]) - *(s32 *)(arg0 + 0x190));
    *(s32 *)(arg0 + 0x1A0) = fn_80006854(d[1], fsqrt_80200660(d[0] * d[0] + d[2] * d[2]));
    *(f32 *)(arg0 + 0x1A8) = *(f32 *)(arg0 + 0x180) - tgt0[1];
    mid0[1] = lbl_80200660;
    mid1[1] = lbl_80200660;
    *(f32 *)(arg0 + 0x1A4) = PSVECDistance(mid1, mid0);
}

void fn_8003999C(void *arg0, s32 arg1) {
    Fn3999C *p = arg0;
    extern f32 lbl_80200680;
    s32 ang;
    s32 out;
    s32 lim;
    s32 a, s, s2;
    Fn3999CTgt *obj;
    s32 flags;

    a = p->f19C;
    s = a >> 31;
    p->f124 = p->f124 & 0xFFAFFBFF;
    out = 0;
    if (((s ^ a) - s) > 0x4000) {
        p->f124 = p->f124 | 0x400000;
    }
    ang = ((p->f19C - (s32) (lbl_80200680 * p->f108->f38->f30)) << 16) >> 16;
    s = ang >> 31;
    if (((s ^ ang) - s) > 0x3555) {
        p->f124 = p->f124 | 0x400;
    }
    s2 = ang >> 31;
    if (((s2 ^ ang) - s2) > 0x5555) {
        p->f124 = p->f124 | 0x100000;
    }
    obj = p->f38;
    if (obj != NULL) {
        if (!(obj->f128 & 0x04000000)) {
            if (p->f124 & 0x20000) {
                lim = (p->f218 * 0xB60) / 256;
                if (p->f124 & 0x08000000) {
                    s = ang >> 31;
                    if (((s ^ ang) - s) > p->f1DC || (p->f1AC & 4)) {
                        ang = ((ang - 0x8000) << 16) >> 16;
                        out = -lim;
                        if (ang >= out) {
                            if (ang > lim) ang = lim;
                            out = ang;
                        }
                    }
                } else {
                    s = ang >> 31;
                    if (((s ^ ang) - s) < p->f1DC || (p->f1AC & 4)) {
                        out = -lim;
                        if (ang >= out) {
                            if (ang > lim) ang = lim;
                            out = ang;
                        }
                    }
                }
            } else {
                flags = p->f128;
                if (flags & 0x02000000) {
                    lim = (p->f218 * 0x222) / 256;
                    s = ang >> 31;
                    if (((s ^ ang) - s) <= 0x2AAA) {
                        out = -lim;
                        if (ang >= out) {
                            if (ang <= lim) lim = ang;
                            out = lim;
                        }
                    } else {
                        s = ang >> 31;
                        if (((s ^ ang) - s) >= 0x5555) {
                            ang = ((ang - 0x8000) << 16) >> 16;
                            out = -lim;
                            if (ang >= out) {
                                if (ang <= lim) lim = ang;
                                out = lim;
                            }
                        }
                    }
                } else if ((flags & 0x08000000) && (obj->f120 & 0x02000000)) {
                    lim = (p->f218 * 0x5B0) / 256;
                    s = ang >> 31;
                    if (((s ^ ang) - s) <= 0x2AAA) {
                        out = -lim;
                        if (ang >= out) {
                            if (ang <= lim) lim = ang;
                            out = lim;
                        }
                    } else {
                        s = ang >> 31;
                        if (((s ^ ang) - s) >= 0x5555) {
                            ang = ((ang - 0x8000) << 16) >> 16;
                            out = -lim;
                            if (ang >= out) {
                                if (ang <= lim) lim = ang;
                                out = lim;
                            }
                        }
                    }
                }
            }
        }
        if (p->f1E8 != 0) {
            p->f1E8 = p->f1E8 - p->f218;
            if (p->f1E8 <= 0) {
                p->f1E8 = 0;
                p->f124 = p->f124 & 0xFFFDFFFF;
            }
        }
        if (out != 0) {
            p->f20C = out;
            p->f1AC = p->f1AC | 2;
        }
    }
}

void fn_80039CC0(void *arg0) {
    extern f32 *lbl_801FF46C;
    extern f32 lbl_80200660;
    extern f64 lbl_80200688;
    extern f64 lbl_80200690;
    extern f64 lbl_80200698;
    extern f64 lbl_802006A0;
    extern f32 lbl_802006A8;
    extern f32 lbl_802006AC;
    f32 *p = (f32 *)arg0;
    s32 *q = (s32 *)arg0;
    f32 r = lbl_80200660;
    f32 d = p[0x60] - p[0x55];
    f32 a = p[0x6F];
    f32 b = p[0x70];
    f32 t, v;
    if (!(d < lbl_80200688) || !(d > lbl_80200690) || (r != b) || (r != a)) {
        if (!(q[0x4A] & 0x2000) && ((lbl_80200660 != a) || (lbl_80200660 != b))) {
            s32 k = (q[0x63] + (q[0x83] + q[0x71] + 2)) >> 2;
            p[0x7B] = p[0x72] * -*(f32 *)((char *)lbl_801FF46C + ((k * 4) & 0xFFFC)) + p[0x7B];
            p[0x7D] = p[0x72] * *(f32 *)((char *)lbl_801FF46C + (((k + 0x1000) * 4) & 0xFFFC)) + p[0x7D];
            q[0x6B] |= 1;
            t = p[0x72];
            if (t > lbl_80200660) {
                p[0x72] = t + p[0x73];
                v = p[0x72];
                p[0x72] = (v < lbl_80200698) ? lbl_80200698 : (v > lbl_802006A0) ? lbl_802006A0 : v;
                v = p[0x72];
                if (v < lbl_80200660) {
                    p[0x73] = lbl_80200660;
                    p[0x72] = lbl_80200660;
                }
            } else if (t < lbl_80200660) {
                p[0x72] = t + p[0x73];
                v = p[0x72];
                p[0x72] = (v < lbl_80200698) ? lbl_80200698 : (v > lbl_802006A0) ? lbl_802006A0 : v;
                v = p[0x72];
                if (v > lbl_80200660) {
                    p[0x73] = lbl_80200660;
                    p[0x72] = lbl_80200660;
                }
            }
        }
        if (!(q[0x4A] & 0x800) && a <= lbl_80200660) {
            r = a;
            p[0x6F] = b * (f32)q[0x86] * lbl_802006A8 + a;
        } else if (!(q[0x4A] & 0x1000) && a > lbl_80200660) {
            r = a;
            v = b * (f32)q[0x86] * lbl_802006A8 + a;
            if (v > lbl_802006A0) {
                v = lbl_802006AC;
            }
            p[0x6F] = v;
        }
        if (lbl_80200660 != r) {
            p[0x7C] = p[0x7C] + r;
            q[0x6B] |= 1;
        }
    }
}

void fn_80039F24(u8 *arg0, s32 arg1) {
    extern void fn_800123B8(void *, f32 *);
    extern f32 lbl_80200660;
    extern f64 lbl_80200688;
    extern f64 lbl_80200690;
    extern f32 lbl_802006B8;
    union { f64 d[2]; f32 f[4]; } sp;
    f32 f2, f3, f4, f31;

    f2 = *(f32 *)(arg0 + 0x180);
    f31 = *(f32 *)(arg0 + 0x154);
    f3 = *(f32 *)(arg0 + 0x1BC);
    f4 = *(f32 *)(arg0 + 0x1C0);
    *(s32 *)(arg0 + 0x124) &= 0xFFFFFE7F;
    if (!((f2 - f31) < lbl_80200688) || !((f2 - f31) > lbl_80200690) || (lbl_80200660 != f4) || (lbl_80200660 != f3)) {
        *(s32 *)(arg0 + 0x124) |= 0x80;
        if (((f2 + f3) - lbl_802006B8 < f31) && !(*(s32 *)(arg0 + 0x120) & 0x01000000)) {
            *(s32 *)(arg0 + 0x124) &= 0xFFFFFF7F;
            *(s32 *)(arg0 + 0x134) |= 0x80000;
            *(f32 *)(arg0 + 0x1BC) = *(f32 *)(arg0 + 0x1C0) = lbl_80200660;
            fn_80012874(*(void **)(arg0 + 0x108), sp.f);
            sp.f[1] = f31;
            fn_800123B8(*(void **)(arg0 + 0x108), sp.f);
            fn_80012B20(*(char **)(arg0 + 0x108));
            return;
        }
        if (f3 < lbl_80200660) {
            *(s32 *)(arg0 + 0x124) |= 0x100;
        }
    }
}

void fn_8003A030(void *arg0) {
    extern f32 *lbl_801FF46C;
    extern f32 lbl_80200660;
    extern f64 lbl_80200698;
    extern f64 lbl_802006A0;
    f32 *p = (f32 *)arg0;
    s32 *q = (s32 *)arg0;
    f32 t = p[0x6D];
    f32 v;
    s32 idx = q[0x63] + q[0x6C];
    if (t > lbl_80200660) {
        s32 k = (idx + 2) >> 2;
        p[0x7B] = t * -lbl_801FF46C[k & 0x3FFF] + p[0x7B];
        p[0x7D] = p[0x6D] * lbl_801FF46C[(k + 0x1000) & 0x3FFF] + p[0x7D];
        q[0x6B] |= 1;
        p[0x6D] = p[0x6D] + p[0x6E];
        v = p[0x6D];
        p[0x6D] = (v < lbl_80200698) ? lbl_80200698 : (v > lbl_802006A0) ? lbl_802006A0 : v;
        v = p[0x6D];
        if (v < lbl_80200660) {
            p[0x6E] = lbl_80200660;
            p[0x6D] = lbl_80200660;
        }
    } else if (t < lbl_80200660) {
        s32 k = (idx + 2) >> 2;
        p[0x7B] = t * -lbl_801FF46C[k & 0x3FFF] + p[0x7B];
        p[0x7D] = p[0x6D] * lbl_801FF46C[(k + 0x1000) & 0x3FFF] + p[0x7D];
        q[0x6B] |= 1;
        p[0x6D] = p[0x6D] + p[0x6E];
        v = p[0x6D];
        p[0x6D] = (v < lbl_80200698) ? lbl_80200698 : (v > lbl_802006A0) ? lbl_802006A0 : v;
        v = p[0x6D];
        if (v > lbl_80200660) {
            p[0x6E] = lbl_80200660;
            p[0x6D] = lbl_80200660;
        }
    }
    t = p[0x75];
    if (t > lbl_80200660) {
        p[0x7B] = t * -*(f32 *)((char *)lbl_801FF46C + ((q[0x74] + 2) & 0xFFFC)) + p[0x7B];
        p[0x7D] = p[0x75] * lbl_801FF46C[(((q[0x74] + 2) >> 2) + 0x1000) & 0x3FFF] + p[0x7D];
        q[0x6B] |= 1;
        p[0x75] = p[0x75] * p[0x76];
        v = p[0x75];
        p[0x75] = (v < lbl_80200698) ? lbl_80200698 : (v > lbl_802006A0) ? lbl_802006A0 : v;
    }
}

void fn_8003A254(F3A254 *arg0) {
    extern void fn_800125D4(void *, f32 *);
    extern f32 lbl_80200660;
    f32 v[3];
    f32 w[4];
    f32 t[3];
    F3A254Tbl *p;
    s32 f;
    if (arg0->unk134 & 0x60000) {
        arg0->unk134 &= 0xFFFDFFFF;
        v[0] = arg0->unk38->unk108->c8 - arg0->unk108->c8;
        v[1] = arg0->unk38->unk108->a8 - arg0->unk108->a8;
        v[2] = arg0->unk38->unk108->b8 - arg0->unk108->b8;
        fn_800125D4(arg0->unk108, v);
        fn_80012B20((char *)arg0->unk108);
    }
    f = arg0->unk134;
    if (f & 0x80) {
        p = (F3A254Tbl *)(arg0->unk38->unk108->unk38->unk2C4 + 0x44);
        arg0->unk134 = f & 0xFFFFFF7F;
        w[0] = p->c - arg0->unk108->c8;
        w[2] = p->x2c - arg0->unk108->b8;
        w[1] = lbl_80200660;
        fn_800125D4(arg0->unk108, w);
        fn_80012B20((char *)arg0->unk108);
    }
}

extern char lbl_8017EBA8[];
extern f32 lbl_802006BC;
void fn_8003A364(void *arg0, s32 unused) {
    fn_80008924(lbl_8017EBA8, *(f32 *)((char *)arg0 + 0x17C), *(f32 *)((char *)arg0 + 0x180), *(f32 *)((char *)arg0 + 0x184), lbl_802006BC * *(s32 *)((char *)arg0 + 0x18C), lbl_802006BC * *(s32 *)((char *)arg0 + 0x190));
    fn_80008924(lbl_8017EBA8 + 0x2C, *(f32 *)((char *)arg0 + 0x154), fn_80047458(0));
    fn_80008924(lbl_8017EBA8 + 0x4C, lbl_802006BC * *(s32 *)((char *)arg0 + 0x19C), lbl_802006BC * *(s32 *)((char *)arg0 + 0x1A0), *(f32 *)((char *)arg0 + 0x1A4), *(f32 *)((char *)arg0 + 0x1A8));
    fn_80008924(lbl_8017EBA8 + 0x70, lbl_802006BC * *(s32 *)((char *)arg0 + 0x194), *(f32 *)((char *)arg0 + 0x198));
}

extern char lbl_801FE0D8;
void fn_8003A4A4(void *arg0, s32 unused) {
    char *a = (char *)arg0;
    char *s = lbl_8017EBA8;
    fn_80008924(&lbl_801FE0D8, *(s32 *)(a + 0x1AC));
    fn_80008924(s + 0x88, lbl_802006BC * *(s32 *)(a + 0x1B0), *(f32 *)(a + 0x1B4), *(f32 *)(a + 0x1B8));
    fn_80008924(s + 0xA8, lbl_802006BC * *(s32 *)(a + 0x1D0), *(f32 *)(a + 0x1D4), *(f32 *)(a + 0x1D8));
    fn_80008924(s + 0xC8, lbl_802006BC * *(s32 *)(a + 0x1C4), *(f32 *)(a + 0x1C8), *(f32 *)(a + 0x1CC));
    fn_80008924(s + 0xE8, *(f32 *)(a + 0x1BC), *(f32 *)(a + 0x1C0));
    fn_80008924(s + 0x100, lbl_802006BC * *(s32 *)(a + 0x1DC), lbl_802006BC * *(f32 *)(a + 0x1E0), *(s32 *)(a + 0x1E8));
    fn_80008924(s + 0x11C, lbl_802006BC * *(s32 *)(a + 0x20C), *(f32 *)(a + 0x1EC), *(f32 *)(a + 0x1F0), *(f32 *)(a + 0x1F4));
}

void fn_8003A62C(u8 *arg0, s32 unused) {
    extern char lbl_8017EBA8[];
    extern char lbl_801FE0E0, lbl_801FE0E4, lbl_801FE0EC, lbl_801FE0F4;
    char *s = lbl_8017EBA8;
    f32 *p;
    f32 tmp[6];
    fn_80008924(&lbl_801FE0E0);
    p = (f32 *)(*(u8 **)(arg0 + 0x108) + 0x9C);
    fn_80008924(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    fn_80008924(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    fn_80008924(s + 0x140, p[0], p[1], p[2], p[3]);
    fn_80008924(&lbl_801FE0E4);
    p = (f32 *)(*(u8 **)(arg0 + 0x108) + 0xCC);
    fn_80008924(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    fn_80008924(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    fn_80008924(s + 0x140, p[0], p[1], p[2], p[3]);
    fn_80008924(&lbl_801FE0EC);
    p = (f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(arg0 + 0x108) + 0x38) + 0xA8) + 0x44);
    fn_80008924(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    fn_80008924(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    fn_80008924(s + 0x140, p[0], p[1], p[2], p[3]);
    fn_80008924(&lbl_801FE0F4);
    p = (f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(arg0 + 0x108) + 0x38) + 0x2C4) + 0x44);
    fn_80008924(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    fn_80008924(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    fn_80008924(s + 0x140, p[0], p[1], p[2], p[3]);
}

extern u16 lbl_8017ED08[8];
void fn_8003A81C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u16 *s = lbl_8017ED08;
    u16 *d = (u16 *)lbl_801AA6A0;
    int j;
    for (j = 0; j < 8; j++) d[0x48A + j] = s[j];
    for (j = 0; j < 8; j++) d[0x492 + j] = s[j];
    for (j = 0; j < 8; j++) d[0x49A + j] = s[j];
    for (j = 0; j < 8; j++) d[0x4A2 + j] = s[j];
}

u16 fn_8003A930(void *p, s32 arg1) {
    u16 *arg0 = p;
    u16 var_r0 = 0;
    if (lbl_801AA188[0] != 0) {
        if (arg1 & 0x80000) var_r0 |= 1;
        if (arg1 & 0x40000) var_r0 |= 2;
        if (arg1 & 0x10000) var_r0 |= 4;
        if (arg1 & 0x20000) var_r0 |= 8;
    } else {
        if (arg1 & 0x80002) var_r0 |= 1;
        if (arg1 & 0x40001) var_r0 |= 2;
        if (arg1 & 0x10008) var_r0 |= 4;
        if (arg1 & 0x20004) var_r0 |= 8;
        if (arg1 & 0x10) var_r0 |= arg0[6];
    }
    if (arg1 & 0x200) var_r0 |= arg0[0];
    if (arg1 & 0x100) var_r0 |= arg0[1];
    if (arg1 & 0x400) var_r0 |= arg0[2];
    if (arg1 & 0x800) var_r0 |= arg0[3];
    if (arg1 & 0x40) var_r0 |= arg0[4];
    if (arg1 & 0x20) var_r0 |= arg0[5];
    return var_r0;
}

void fn_8003AA44(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x36C) = 0;
    M2C_FIELD(arg0, s16 *, 0x36E) = 0;
    M2C_FIELD(arg0, s16 *, 0x370) = 0;
    M2C_FIELD(arg0, s16 *, 0x372) = 0;
    M2C_FIELD(arg0, s16 *, 0x374) = 0;
    M2C_FIELD(arg0, s16 *, 0x376) = 0;
    M2C_FIELD(arg0, s16 *, 0x378) = 0;
    M2C_FIELD(arg0, s16 *, 0x37A) = 0;
}
