/* 0x8001BE98-0x8001E430. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern u32 HSD_Rand();

#define F5A4(t, o) (*(t *)(a + (o)))

void fn_800415A8(void *);
void fn_80022688(s16 *);
void fn_80041500(u8 *);
extern f32 lbl_80200380;
extern f32 lbl_80200384;
extern f32 lbl_80200390;
typedef struct Own8001C { u8 pad0[0x120]; u32 f120; u8 pad124[0x10]; u32 f134; } Own8001C;
typedef struct Chr8001C { u8 pad0[4]; s32 f4; u8 pad8[0x30]; Own8001C *f38; u8 pad3C[4]; struct { u8 pad[0x18]; u32 f18; u32 f1C; } *f40; u8 pad44[0xC8]; u32 *f10C; u8 pad110[0x24]; u32 f134; u8 pad138[4]; s32 f13C; u8 pad140[0x12C]; s32 f26C; s32 f270; s32 f274; s32 f278; u8 pad27C[4]; s32 f280; u8 pad284[0x590]; s32 f814; } Chr8001C;
void fn_8002B078();
void fn_80034170(void *);
typedef struct Ent8001BF44 {
    u32 f0; u8 pad4[0x1C]; s32 f20; u8 pad24[0xFC]; u32 f120; u32 f124; u32 f128; u8 pad12C[8]; u32 f134; u8 pad138[4]; s32 f13C; s32 f140; u8 pad144[0x70]; f32 f1B4; f32 f1B8; u8 pad1BC[0x60]; s32 f21C; s32 f220; u8 pad224[4]; s32 f228; u8 pad22C[4]; s32 f230; u8 pad234[4]; s32 f238; u8 pad23C[0x2C]; s32 f268; s32 f26C; s32 f270; s32 f274; u8 pad278[0x14]; s32 f28C; s32 f290;
} Ent8001BF44;
typedef struct Slot8001C1B8 { char pad[0x34]; s32 a, b, c, d; } Slot8001C1B8;
typedef struct Glob8001C1B8 { char pad[0x664]; Slot8001C1B8 *slot; } Glob8001C1B8;
s32 fn_800083E8(s32 n);
s32 fn_8008F5E8(s32, s32, s32, s32);
typedef struct Obj8001C104 { char pad[0x110]; f32 a, b, c; char pad2[8]; u32 flags; } Obj8001C104;
void fn_80036B58(char *, int);
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
extern s32 fn_80008924(const char *, ...);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA1F8[];
extern s16 lbl_801AA188[];
s32 fn_800083E8(s32 arg0);
s32 fn_80008924(const char *fmt, ...);
void fn_8001B7A0(void *arg0, int arg1, int arg2);
void fn_8001C1B8(void *, s32, s32);
void fn_8001BE98(void *arg0) {
    struct S { u8 pad[0x124]; u32 flags; u8 pad2[0x21C - 0x128]; s32 val; };
    s32 fn_800211F4(void *, s32);
    s32 fn_8003ABBC(void *, s32);
    void fn_8003AC58(void *);
    extern s32 lbl_801FF510;
    struct S *s = arg0;
    s32 temp_r31;
    s32 temp_r3;

    lbl_801FF510 = 0;
    temp_r31 = fn_800211F4(arg0, 0);
    if (lbl_801FF510 == 0 && fn_8003ABBC(arg0, 0) != 0) {
        fn_8003AC58(arg0);
    }
    temp_r3 = temp_r31 & 0x3FFF;
    if (temp_r31 >= 0 && s->val != temp_r3) {
        s->val = temp_r3;
        if (temp_r31 & 0x8000) {
            s->flags |= 0x40;
        } else {
            s->flags &= ~0x40;
        }
    }
}

void fn_8001C0F0();
s32 fn_8001BF44(Ent8001BF44 *o) {
    f32 z;
    if (o->f20 / 16 != 3 || !(o->f120 & 0x1000000)) {
        if (o->f0 & 0x800) {
            o->f0 &= ~0x800;
            o->f21C = o->f228;
        }
        if ((o->f0 & 0x1000) && (o->f124 & 0x10000000)) {
            o->f0 &= ~0x1000;
            o->f21C = o->f228;
        }
    }
    if (o->f21C < 0) {
        return 0;
    }
    if (o->f21C != o->f220) {
        if (o->f21C >= 0x90) {
            o->f124 &= 0xEFFFBFFC;
            o->f230 = (o->f21C - 0x90) & 0xFFF;
        }
        o->f124 &= 0xFFFC7FC7;
        o->f128 &= 0x91CFFE2E;
        o->f134 &= ~0x2010;
        if (o->f21C >= 0x2000) {
            o->f128 |= 0x100;
            o->f21C -= 0x2000;
        } else if (o->f21C >= 0x1000) {
            o->f128 |= 0x10000000;
        }
        fn_8001C0F0(o, 0);
        z = lbl_80200380;
        o->f1B4 = z;
        o->f1B8 = z;
        o->f13C = -1;
        o->f274 = -1;
        fn_80034170(o);
        o->f140 = 0;
        o->f270 = 0;
        o->f26C = 0;
        o->f268 = 0;
        o->f238 = 0;
        o->f28C = 0;
        o->f290 = -1;
        return 1;
    }
    return 0;
}

extern f32 lbl_80200380;
extern f32 lbl_80200384;
void fn_8001C0F0(void *arg0) {
    f32 z = lbl_80200380;
    *(f32 *)((char *)arg0 + 0x110) = z;
    *(f32 *)((char *)arg0 + 0x114) = z;
    *(f32 *)((char *)arg0 + 0x118) = z;
}

void fn_8001C104(Obj8001C104 *o, s32 arg1, f32 farg0, f32 farg1) {
    if (!(o->flags & 0x10)) {
        o->a = farg0;
        o->b = farg1;
        o->c = (o->b - o->a) / ((f32)arg1 / lbl_80200384);
    }
}

void fn_8001C15C(Obj8001C104 *o, s32 arg1, f32 farg0, f32 farg1) {
    if (!(o->flags & 0x10)) {
        o->a = farg0;
        o->b = farg1;
        o->c = (o->b - o->a) / ((f32)arg1 / lbl_80200384 + (o->b - o->a));
    }
}

void fn_8001C1B8(void *arg0, s32 arg1, s32 arg2) {
    Slot8001C1B8 **p = &((Glob8001C1B8 *)&lbl_801AAFF8)->slot;
    (*p)->a = 0x14;
    (*p)->b = *(s32 *)((char *)arg0 + 4);
    (*p)->c = arg1;
    (*p)->d = arg2;
    fn_800083E8(0x100);
}

s32 fn_8001C210(Chr8001C *o) {
    Slot8001C1B8 **p = &((Glob8001C1B8 *)&lbl_801AAFF8)->slot;
    (*p)->a = 0x15;
    (*p)->b = o->f4;
    fn_800083E8(0x100);
    return (*p)->a;
}

void fn_8001C268(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x28C) = (s32) (arg1 << 8);
}

void fn_8001C274(void *arg0, s32 arg1) {
    if (arg1 < 0) {
        M2C_FIELD(arg0, s32 *, 0x290) = -1;
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x290) = (s32) (arg1 << 8);
}

extern f32 lbl_80200390;
extern f32 lbl_80200380;
extern f32 lbl_80200384;
extern f32 lbl_80200390;

#pragma push
#pragma opt_common_subs off
void fn_8001C294(void *arg0, s32 arg1) {
    extern f32 lbl_80200380;
    extern f32 lbl_80200384;
    extern f32 lbl_80200390;
    s32 pad[2];
    f32 temp_f3;
    f32 temp_f3_2;
    s32 temp_r0;
    s32 var_r0;
    s32 var_r5;
    s32 var_r5_2;
    s32 var_r6;
    s32 var_r6_2;
    void *temp_r5;
    void *temp_r7;
    void *temp_r8;
    void *temp_r9;

    temp_r5 = M2C_FIELD(arg0, void **, 0x38);
    temp_r8 = M2C_FIELD(arg0, void **, 0x10C);
    temp_r9 = M2C_FIELD(temp_r5, void **, 0x10C);
    if ((s32) M2C_FIELD(temp_r5, s32 *, 0x290) >= 0) {
        M2C_FIELD(arg0, s32 *, 0x124) = (s32) (M2C_FIELD(arg0, s32 *, 0x124) | 0x10);
        temp_r7 = M2C_FIELD(arg0, void **, 0x38);
        temp_r0 = M2C_FIELD(temp_r7, s32 *, 0x290);
        var_r6 = temp_r0;
        if (temp_r0 == 0) {
            temp_f3 = M2C_FIELD(M2C_FIELD(temp_r9, void **, 0x1C), f32 *, 0xC);
            if ((lbl_80200384 * temp_f3) > lbl_80200380) {
                var_r5 = (s32) ((lbl_80200384 * temp_f3) + lbl_80200390);
            } else {
                var_r5 = (s32) ((lbl_80200384 * temp_f3) - lbl_80200390);
            }
            var_r5_2 = var_r5 - 1;
            if ((var_r5 - 1) < 0) {
                var_r5_2 = 0;
            }
            temp_f3_2 = M2C_FIELD(temp_r9, f32 *, 0xC);
            if ((lbl_80200384 * temp_f3_2) > lbl_80200380) {
                var_r6_2 = (s32) ((lbl_80200384 * temp_f3_2) + lbl_80200390);
            } else {
                var_r6_2 = (s32) ((lbl_80200384 * temp_f3_2) - lbl_80200390);
            }
            var_r0 = var_r6_2 - 1;
            if ((var_r6_2 - 1) < 0) {
                var_r0 = 0;
            }
            var_r6 = (var_r5_2 - var_r0) + 1;
        }
        M2C_FIELD(arg0, f32 *, 0x110) = (f32) M2C_FIELD(temp_r8, f32 *, 0xC);
        M2C_FIELD(arg0, f32 *, 0x114) = (f32) M2C_FIELD(M2C_FIELD(temp_r8, void **, 0x1C), f32 *, 0xC);
        M2C_FIELD(arg0, f32 *, 0x118) = (f32) ((M2C_FIELD(arg0, f32 *, 0x114) - M2C_FIELD(arg0, f32 *, 0x110)) / ((f32) (M2C_FIELD(temp_r7, s32 *, 0x28C) + (arg1 + var_r6)) / lbl_80200384));
    }
}
#pragma pop

void fn_8001C3E4(void *arg0, s32 arg1) {
    s32 temp_r5;
    s32 var_r6;

    temp_r5 = M2C_FIELD(arg0, s32 *, 0x120);
    var_r6 = 0x100;
    if ((temp_r5 & 0x80000000) && !(temp_r5 & 0x40000000) && ((s32) M2C_FIELD(arg0, s32 *, 0x21C) != 0xBE)) {
        var_r6 = M2C_FIELD(arg0, s32 *, 0x820);
    }
    if (arg1 != 0) {
        var_r6 = arg1;
    }
    M2C_FIELD(arg0, s32 *, 0x218) = var_r6;
    M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), void **, 0x18), s32 *, 0x2C) = var_r6;
}

void fn_8001C42C(u8 *p) {
    s32 *w = (s32 *)p;
    f32 *f = (f32 *)p;
    u8 *q;
    s32 t;
    ((f32 *)w[0x43])[4] = 0.0166666666 * (f32)w[0x86] / 256.0;
    if (f[0x46] != 0.0f) {
        f32 *r = (f32 *)w[0x43];
        if (r[3] >= f[0x44] - 0.0001f && r[3] <= f[0x45]) {
            r[4] = r[4] * f[0x46];
        }
    }
    w[0x8E] = w[0x8E] + w[0x86];
    w[0x9A] = w[0x9A] + w[0x86];
    if (w[0x9C] > 0) {
        w[0x9C] = w[0x9C] - w[0x86];
        if (w[0x9C] < w[0x86]) {
            s32 *o;
            w[0x9C] = 0;
            o = (s32 *)w[0xE];
            if (!(o[0x48] & 0x400000) || !(o[0x48] & 0x10000000) || !(o[0x4D] & 0x20)) {
                w[0x4F] = 0;
            }
            if (w[8] / 16 == 3 && (w[0x48] & 0x1000000)) {
                w[0x4F] = -1;
            } else {
                w[0x4D] |= 0x800;
            }
        }
    }
    if (w[0x9B] > 0) {
        w[0x9B] = w[0x9B] - w[0x86];
        if (w[0x9B] <= 0) {
            w[0x9B] = 0;
            w[0x4F] = -1;
        }
    }
    if (w[0x9C] == 0 && w[0x9B] == 0) {
        if (w[0x9D] >= 0) {
            w[0x9D] = w[0x9D] + w[0x86];
        }
    }
    if (w[0xAA] > 0) {
        w[0x50] = -1;
        if ((w[0xAA] = w[0xAA] - w[0x86]) <= 0 || w[0x87] != 1) {
            w[0xAA] = 0;
            w[0x50] = 0;
        }
    }
    q = (u8 *)w[0xE];
    if (q != 0 && (*(s32 *)(q + 0x120) & 0x10400000) == 0x10400000 && *(s32 *)(q + 0x2B8) == 0 && w[0x4F] >= 0) {
        w[0x4F] = -1;
    }
    if ((w[0x4B] & 0x80000000) && w[0x9B] < 0xC00 && w[0x9D] <= w[0x86]) {
        w[0x4D] |= 0x4000;
    } else {
        w[0x4D] &= ~0x4000;
    }
    if (w[0xAB] > 0) {
        if (*(u16 *)(p + 0x370) & 0x27F) {
            w[0xAB] = w[0xAB] - w[0x86] * 2;
        }
        if ((w[0xAB] = w[0xAB] - w[0x86]) <= 0) {
            w[0xAB] = 0;
        }
        fn_80041500(p);
        fn_800415A8(p);
    }
    if (w[0x205] > 0) {
        if ((w[0x205] = w[0x205] - w[0x86]) <= 0) {
            w[0x205] = 0;
            t = w[0x204];
            if (t >= 0 && (w[0x48] & 0x80000000)) {
                if ((t & 0xF00) == 0x200) {
                    fn_8008F5E8(0x300, t + (w[1] << 8), 0x7F00, 0);
                } else {
                    fn_8008F5E8(0x300, t, 0x7F00, 0);
                }
            }
        }
    }
    if (w[0x202] > 0) {
        if ((w[0x202] = w[0x202] - w[0x86]) <= 0) {
            w[0x202] = 0;
            t = w[0x201];
            if (t >= 0) {
                if ((t & 0xF00) == 0x200) {
                    fn_8008F5E8(0x300, t + (w[1] << 8), 0x7F00, 0);
                } else {
                    fn_8008F5E8(0x300, t, 0x7F00, 0);
                }
            }
        }
    }
}

void fn_8001C7F0(u8 *p, s32 mode, s32 a, s32 b) {
    switch (mode) {
    case 0:
        *(s32 *)(p + 0x27C) = a;
        *(s32 *)(p + 0x284) = b;
        break;
    case 1:
    case 2:
        *(s32 *)(p + 0x27C) = *(s32 *)(p + 0x27C) + a;
        *(s32 *)(p + 0x284) = *(s32 *)(p + 0x284) + b;
        break;
    case 3:
        if (*(s32 *)(p + 0x134) & 0x100) {
            a = (a * (*(s32 *)(p + 0x260) * 2 + 0x12BFB)) / 153590;
        } else {
            a = (a * (*(s32 *)(p + 0x260) * 4 + 0x1A3F9)) / 153590;
        }
        *(s32 *)(p + 0x27C) = a;
        *(s32 *)(p + 0x284) = b;
        break;
    }
    *(s16 *)(p + 0x790) = *(s16 *)(p + 0x790) + a;
    if (*(s32 *)(p + 0x12C) & 0x10000000) {
        *(s32 *)(*(u8 **)(p + 0x38) + 0x80C) = 0x10B;
    } else {
        *(s32 *)(*(u8 **)(p + 0x38) + 0x80C) = 0x100;
    }
    switch (*(s32 *)(p + 0x12C) & 0x38) {
    case 8:
        *(s32 *)(p + 0x810) = 0x110;
        return;
    case 16:
        *(s32 *)(p + 0x810) = 0x111;
        return;
    case 32:
        *(s32 *)(p + 0x810) = 0x112;
        return;
    case 0:
        *(s32 *)(p + 0x810) = 0x112;
        return;
    default:
        if (*(s32 *)(p + 0x27C) > 0x19) {
            *(s32 *)(p + 0x810) = 0x112;
            return;
        }
        if (*(s32 *)(p + 0x27C) > 0x14) {
            *(s32 *)(p + 0x810) = 0x111;
            return;
        }
        *(s32 *)(p + 0x810) = 0x110;
        return;
    }
}

void fn_8001C980(Chr8001C *o, s32 a, s32 b) {
    o->f280 = a;
    if (*o->f10C & 4) {
        o->f278 = (-b << 16) >> 16;
    } else {
        o->f278 = (b << 16) >> 16;
    }
}

void fn_8001C9B8(Chr8001C *o, s32 a, s32 b, s32 c) {
    Own8001C *p;
    o->f13C = -1;
    fn_80034170(o);
    if (a == 0) {
        o->f274 = 0;
    } else {
        o->f274 = -1;
    }
    if (b < 0) {
        fn_8002B078(o);
        o->f270 = -1;
    } else {
        o->f270 = b << 8;
        if (o->f270 == 0) {
            o->f134 |= 0x800;
            p = o->f38;
            if (!(p->f120 & 0x400000) || !(p->f120 & 0x10000000) || !(p->f134 & 0x20)) {
                o->f13C = 0;
            }
        }
    }
    if (c < 0) {
        o->f26C = -1;
    } else {
        o->f26C = c << 8;
    }
    o->f814 = o->f270;
}

void fn_8001CA9C(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x7F4) = -1;
    M2C_FIELD(arg0, s32 *, 0x7F8) = -1;
    M2C_FIELD(arg0, s32 *, 0x7FC) = -1;
    M2C_FIELD(arg0, s32 *, 0x800) = -1;
}

extern u32 lbl_801FF4FC;
extern void *lbl_801FF4F8;
extern void fn_8002B07C();
extern void fn_8002B2E4();
extern void fn_8002B50C();
extern void fn_8002B688();
extern void fn_8002B90C();
extern void fn_8002B7C0();
extern s32 fn_800321F8();
extern void fn_8002AFE4();
static inline void spawnEffectByType(u8 *a, s32 b, s32 x, s32 y, s32 z, s32 c) {
    switch (F5A4(s32, 0x7F4)) {
    case -1:
        return;
    case 6:
        switch (b) {
        case 10: fn_8002B07C(a, 10, x, y, z, c); break;
        case 14: fn_8002B07C(a, 14, x, y, z, c); break;
        case 17: fn_8002B07C(a, 17, x, y, z, c); break;
        case 20: fn_8002B07C(a, 20, x, y, z, c); break;
        }
        break;
    case 2:
    case 3:
        switch (b) {
        case 10: fn_8002B2E4(a, 10, x, y, z, c); break;
        case 14: fn_8002B2E4(a, 14, x, y, z, c); break;
        case 17: fn_8002B2E4(a, 45, x, y, z, c); break;
        case 20: fn_8002B2E4(a, 51, x, y, z, c); break;
        }
        break;
    case 4:
        switch (b) {
        case 10: fn_8002B50C(a, 10, x, y, z, c); break;
        case 14: fn_8002B50C(a, 14, x, y, z, c); break;
        case 17: fn_8002B50C(a, 45, x, y, z, c); break;
        case 20: fn_8002B50C(a, 51, x, y, z, c); break;
        }
        break;
    case 1:
        switch (b) {
        case 10: fn_8002B688(a, 10, x, y, z, c); break;
        case 14: fn_8002B688(a, 14, x, y, z, c); break;
        case 17: fn_8002B688(a, 45, x, y, z, c); break;
        case 20: fn_8002B688(a, 51, x, y, z, c); break;
        }
        break;
    case 7:
        switch (b) {
        case 10: fn_8002B90C(a, 10, x, y, z, c); break;
        case 14: fn_8002B90C(a, 14, x, y, z, c); break;
        case 17: fn_8002B90C(a, 45, x, y, z, c); break;
        case 20: fn_8002B90C(a, 51, x, y, z, c); break;
        }
        break;
    case 5:
        switch (b) {
        case 10: fn_8002B7C0(a, 10, x, y, z, c); break;
        case 14: fn_8002B7C0(a, 14, x, y, z, c); break;
        case 17: fn_8002B7C0(a, 45, x, y, z, c); break;
        case 20: fn_8002B7C0(a, 51, x, y, z, c); break;
        }
        break;
    }
}

void fn_8001CAB4(u8 *a, s32 b, s32 c) {
    s32 x, y, z;
    if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 8)) return;
    if (F5A4(s32, 0x7F8) < 0) x = F5A4(s32, 0x270) / F5A4(s32, 0x218) - 4;
    else x = (F5A4(s32, 0x7F8) << 8) / F5A4(s32, 0x218);
    if (F5A4(s32, 0x7FC) < 0) y = F5A4(s32, 0x26C) / F5A4(s32, 0x218);
    else y = (F5A4(s32, 0x7FC) << 8) / F5A4(s32, 0x218);
    if (F5A4(s32, 0x800) < 0) z = 4;
    else z = (F5A4(s32, 0x800) << 8) / F5A4(s32, 0x218);
    switch (F5A4(s32, 0x7F4)) {
    case -1:
        switch (b) {
        default:
            break;
        }
        break;
    case 6:
        switch (b) {
        case 10: fn_8002B07C(a, 10, x, y, z, c); break;
        case 14: fn_8002B07C(a, 14, x, y, z, c); break;
        case 17: fn_8002B07C(a, 17, x, y, z, c); break;
        case 20: fn_8002B07C(a, 20, x, y, z, c); break;
        }
        break;
    case 2:
    case 3:
        switch (b) {
        case 10: fn_8002B2E4(a, 10, x, y, z, c); break;
        case 14: fn_8002B2E4(a, 14, x, y, z, c); break;
        case 17: fn_8002B2E4(a, 45, x, y, z, c); break;
        case 20: fn_8002B2E4(a, 51, x, y, z, c); break;
        }
        break;
    case 4:
        switch (b) {
        case 10: fn_8002B50C(a, 10, x, y, z, c); break;
        case 14: fn_8002B50C(a, 14, x, y, z, c); break;
        case 17: fn_8002B50C(a, 45, x, y, z, c); break;
        case 20: fn_8002B50C(a, 51, x, y, z, c); break;
        }
        break;
    case 1:
        switch (b) {
        case 10: fn_8002B688(a, 10, x, y, z, c); break;
        case 14: fn_8002B688(a, 14, x, y, z, c); break;
        case 17: fn_8002B688(a, 45, x, y, z, c); break;
        case 20: fn_8002B688(a, 51, x, y, z, c); break;
        }
        break;
    case 7:
        switch (b) {
        case 10: fn_8002B90C(a, 10, x, y, z, c); break;
        case 14: fn_8002B90C(a, 14, x, y, z, c); break;
        case 17: fn_8002B90C(a, 45, x, y, z, c); break;
        case 20: fn_8002B90C(a, 51, x, y, z, c); break;
        }
        break;
    case 5:
        switch (b) {
        case 10: fn_8002B7C0(a, 10, x, y, z, c); break;
        case 14: fn_8002B7C0(a, 14, x, y, z, c); break;
        case 17: fn_8002B7C0(a, 45, x, y, z, c); break;
        case 20: fn_8002B7C0(a, 51, x, y, z, c); break;
        }
        break;
    }
    if (F5A4(u32, 0x818) & 0x40000) F5A4(u32, 0x12C) |= 0x20000;
    if (F5A4(u32, 0x818) & 0x400000) {
        if (fn_800321F8(a, 16) || fn_800321F8(a, 17) || fn_800321F8(a, 19) || fn_800321F8(a, 20))
            F5A4(u32, 0x12C) |= 0x20000;
    }
    if ((F5A4(u32, 0x12C) & 0x20000) && F5A4(s32, 0x21C) != 0x11F && !(F5A4(u32, 0x128) & 0x80)) {
        u32 t;
        fn_8002AFE4(a, b, 0, 0, 0);
        t = *(u32 *)(lbl_801A8D78 + 0x34);
        if (t == lbl_801FF4FC && a == lbl_801FF4F8) return;
        lbl_801FF4FC = t;
        lbl_801FF4F8 = a;
        fn_8008F5E8(0x300, 0x124, 0x7F00, 0);
    }
}

void fn_8001CEF0(void *arg0, s32 arg1, s32 arg2) {
    char *p = arg0;
    s32 v;
    s32 t;
    if (arg2 != 0) {
        if (!(*(u32 *)(p + 0x20) & 0xF)) {
            v = *(s32 *)(*(char **)(p + 0x40) + 0x8);
        } else {
            v = *(s32 *)(*(char **)(p + 0x40) + 0x14);
        }
        if (v >= 0) {
            if ((v & 0xF00) == 0x200) {
                fn_8008F5E8(0x300, v + (*(s32 *)(p + 4) << 8), 0x7F00, 5);
                return;
            }
            fn_8008F5E8(0x300, v, 0x7F00, 5);
        }
    } else {
        t = *(s32 *)(p + 0x130);
        if ((t & 0x08000000) && (arg1 & 0x04000000)) {
            if (!(*(u32 *)(p + 0x20) & 0xF)) {
                if (!(t & 0x80)) {
                    v = *(s32 *)(*(char **)(p + 0x40) + 0);
                    fn_8008F5E8(0x300, 0x11A, 0x7F00, 0);
                } else {
                    v = *(s32 *)(*(char **)(p + 0x40) + 4);
                    fn_8008F5E8(0x300, 0x11B, 0x7F00, 0);
                }
            } else {
                if (!(t & 0x80)) {
                    fn_8008F5E8(0x300, 0x11A, 0x7F00, 0);
                } else {
                    fn_8008F5E8(0x300, 0x11B, 0x7F00, 0);
                }
                v = *(s32 *)(*(char **)(p + 0x40) + 0xC);
            }
            if (v >= 0) {
                if ((v & 0xF00) == 0x200) {
                    fn_8008F5E8(0x300, v + (*(s32 *)(p + 4) << 8), 0x7F00, 5);
                    return;
                }
                fn_8008F5E8(0x300, v, 0x7F00, 5);
            }
        }
    }
}

s32 fn_8001D07C(void *arg0) {
    s32 temp_r4;

    temp_r4 = M2C_FIELD(arg0, s32 *, 0x20);
    if (!(temp_r4 & 0xF)) {
        return M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), s32 *, 0x20);
    }
    if ((s32) (temp_r4 / 16) == 3) {
        return M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), s32 *, 0x28);
    }
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), s32 *, 0x24);
}

s32 fn_8001D0BC(void *arg0) {
    s32 temp_r4;

    temp_r4 = M2C_FIELD(arg0, s32 *, 0x20);
    if (!(temp_r4 & 0xF)) {
        return M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), s32 *, 0x20);
    }
    if ((s32) (temp_r4 / 16) == 3) {
        return M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), s32 *, 0x28);
    }
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), s32 *, 0x24);
}

void fn_8001D0FC(Chr8001C *o) {
    s32 v;
    v = o->f40->f18;
    if ((v & 0xF00) == 0x200) {
        fn_8008F5E8(0x308, v + (o->f4 << 8), 0x7F00, 0);
    } else {
        fn_8008F5E8(0x308, o->f40->f18, 0x7F00, 0);
    }
    v = o->f40->f1C;
    if ((v & 0xF00) == 0x200) {
        fn_8008F5E8(0x308, v + (o->f4 << 8), 0x7F00, 0x14);
    } else {
        fn_8008F5E8(0x308, o->f40->f1C, 0x7F00, 0x14);
    }
}

s32 fn_8001D1AC(u8 *p, s32 arg1) {
    extern u32 HSD_Rand();

    if (!(*(s32 *)(p + 0x20) & 0xF)) {
        switch (arg1) {
        case 0x21F:
            arg1 = **(s32 **)(p + 0x40);
            break;
        case 0x21E:
            arg1 = (*(s32 **)(p + 0x40))[1];
            break;
        case 0x21D:
            arg1 = (*(s32 **)(p + 0x40))[2];
            break;
        case 0x21C:
            arg1 = (*(s32 **)(p + 0x40))[4];
            break;
        case 0x21A:
        case 0x21B:
            if ((HSD_Rand() >> 8) & 1) {
                arg1 = (*(s32 **)(p + 0x40))[0x2C / 4];
            } else {
                arg1 = (*(s32 **)(p + 0x40))[0x30 / 4];
            }
            break;
        }
    } else {
        switch (arg1) {
        case 0x21C:
        case 0x21D:
        case 0x21E:
        case 0x21F:
            arg1 = (*(s32 **)(p + 0x40))[3];
            break;
        }
    }
    return arg1;
}

extern s32 lbl_8017CD0C[];
extern char lbl_8017C95C[];
extern char lbl_8017C98C[];
extern char lbl_8017C8C4[];
extern char jumptable_8017C798[];
void fn_8001D284(char *arg0, s32 unused) {
    fn_80008924(lbl_8017C8C4, *(s32 *)(arg0 + 0x218), *(s32 *)(arg0 + 0x21C), *(s32 *)(arg0 + 0x220), *(s32 *)(arg0 + 0x224), *(s32 *)(arg0 + 0x22C));
}

void fn_8001D2C8(char *arg0, s32 unused) {
    fn_80008924(jumptable_8017C798 + 0x154, *(s32 *)(arg0 + 0x230), *(s32 *)(arg0 + 0x234), *(s32 *)(arg0 + 0x13C));
    fn_80008924(jumptable_8017C798 + 0x16C, *(s32 *)(arg0 + 0x268), *(s32 *)(arg0 + 0x26C), *(s32 *)(arg0 + 0x270), *(s32 *)(arg0 + 0x274));
    fn_80008924(jumptable_8017C798 + 0x190, *(s32 *)(arg0 + 0x278), *(s32 *)(arg0 + 0x27C), *(s32 *)(arg0 + 0x280), *(s32 *)(arg0 + 0x284));
    fn_80008924(jumptable_8017C798 + 0x1B4, *(s32 *)(arg0 + 0x28C), *(s32 *)(arg0 + 0x290));
}

void fn_8001D364(char *arg0, s32 unused) {
    extern char lbl_8017C95C[];
    extern char lbl_8017C98C[];
    fn_80008924(lbl_8017C95C, *(s32 *)(arg0 + 0x294), *(s32 *)(arg0 + 0x298), *(s32 *)(arg0 + 0x29C), *(s32 *)(arg0 + 0x2A0), *(s32 *)(arg0 + 0x2A4));
    fn_80008924(lbl_8017C98C, *(s32 *)(arg0 + 0x2A8), *(s32 *)(arg0 + 0x2AC), *(s32 *)(arg0 + 0x2B0), *(s32 *)(arg0 + 0x2B4), *(s32 *)(arg0 + 0x238));
}

s32 fn_8001D3D4(s32 arg0) {
    return lbl_8017CD0C[arg0];
}

void fn_8001D3EC(u8 *arg0, s32 arg1) {
    extern char jumptable_8017C798[];
    extern void fn_80008924(const char *, ...);
    char *base = jumptable_8017C798;
    s32 i;
    u32 bits;
    switch (arg1) {
    case 0:
        fn_80008924("AF");
        bits = *(u32 *)(arg0 + 0x120);
        for (i = 0; i < 0x20; i++) {
            if (bits & 1) fn_80008924(" %s", ((char **)(base + 0x220))[i]);
            bits >>= 1;
        }
        fn_80008924("\n");
        break;
    case 1:
        fn_80008924("PF");
        bits = *(u32 *)(arg0 + 0x124);
        for (i = 0; i < 0x20; i++) {
            if (bits & 1) fn_80008924(" %s", ((char **)(base + 0x35C))[i]);
            bits >>= 1;
        }
        fn_80008924("\n");
        break;
    case 2:
        fn_80008924("NF");
        bits = *(u32 *)(arg0 + 0x128);
        for (i = 0; i < 0x20; i++) {
            if (bits & 1) fn_80008924(" %s", ((char **)(base + 0x474))[i]);
            bits >>= 1;
        }
        fn_80008924("\n");
        break;
    case 3:
        fn_80008924("KF");
        bits = *(u32 *)(arg0 + 0x12C);
        for (i = 0; i < 0x20; i++) {
            if (bits & 1) fn_80008924(" %s", ((char **)(base + 0x574))[i]);
            bits >>= 1;
        }
        fn_80008924("\n");
        break;
    case 4:
        fn_80008924("DF");
        bits = *(u32 *)(arg0 + 0x130);
        for (i = 0; i < 0x20; i++) {
            if (bits & 1) fn_80008924(" %s", ((char **)(base + 0x680))[i]);
            bits >>= 1;
        }
        fn_80008924("\n");
        break;
    case 5:
        fn_80008924("EF");
        bits = *(u32 *)(arg0 + 0x134);
        for (i = 0; i < 0x20; i++) {
            if (bits & 1) fn_80008924(" %s", ((char **)(base + 0x798))[i]);
            bits >>= 1;
        }
        fn_80008924("\n");
        break;
    }
}

void fn_8001D684(void *arg0) {
    extern char jumptable_8017C798[];
    extern char lbl_801A8C74[];
    extern char lbl_801AA540[];
    extern char lbl_801FDCEC, lbl_801FDCF4, lbl_801FDDF8, lbl_801FDE10, lbl_801FDE18, lbl_801FDE1C, lbl_801FDE20;
    extern char lbl_801FDE24, lbl_801FDE28, lbl_801FDE2C, lbl_801FDE30, lbl_801FDE34, lbl_801FDE38, lbl_801FDE3C;
    extern char lbl_801FDE40, lbl_801FDE44, lbl_801FDE48, lbl_801FDE4C, lbl_801FDE50, lbl_801FDE54, lbl_801FDE58, lbl_801FDE5C;
    extern s16 lbl_801FF500;
    extern s16 lbl_801FF504;
    extern s16 lbl_801FF508;
#define lbl_801FF500 (&lbl_801FF500)
#define lbl_801FF504 (&lbl_801FF504)
#define lbl_801FF508 (&lbl_801FF508)
    extern f32 lbl_80200380;
    extern f32 lbl_80200384;
    extern f32 lbl_80200390;
    s16 *temp_r21;
    s16 *temp_r26;
    s16 var_r19_2;
    s16 var_r20;
    s16 var_r22;
    s32 *var_r27;
    s32 temp_r20;
    s32 temp_r20_2;
    s32 var_r19;
    s32 var_r23;
    s32 var_r24;
    char *var_r28;

    temp_r20 = M2C_FIELD(arg0, s32 *, 4);
    if (M2C_FIELD(arg0, u32 *, 0x108) != 0 && M2C_FIELD(arg0, void **, 0x10C) != NULL && M2C_FIELD(M2C_FIELD(arg0, void **, 0x10C), void **, 0x1C) != NULL) {
        if (lbl_801AA1F8[0] != 0 && (M2C_FIELD(lbl_801A8C74 + (temp_r20 << 6), u32 *, 0x28) & 0x800)) {
            lbl_801FF500[temp_r20] = lbl_801FF500[temp_r20] + 1;
        }
        if (lbl_801AA1F8[0] == 0) {
            lbl_801FF508[temp_r20 * 2 + 1] = lbl_801FF508[temp_r20 * 2 + 1] + 1;
        }
        temp_r21 = &lbl_801FF504[temp_r20];
        if (*temp_r21 >= 0 && ((M2C_FIELD(arg0, s32 *, 0x274) == -1 && (M2C_FIELD(arg0, s32 *, 0x270) != 0 || M2C_FIELD(arg0, s32 *, 0x26C) != 0)) || M2C_FIELD(arg0, s32 *, 0x274) == 0)) {
            s16 temp_r7 = *temp_r21;
            s16 var_r5;
            s16 temp_r0;
            s16 temp_r7_2;
            s32 temp_r4_3;
            s32 temp_r3_4;
            if (temp_r7 == 0) {
                lbl_801FF508[temp_r20 * 2] = 0;
                var_r5 = 0;
            } else {
                var_r5 = lbl_801FF508[temp_r20 * 2];
                if (var_r5 < 0xA) {
                    var_r5 = var_r5 + 1;
                    lbl_801FF508[temp_r20 * 2] = var_r5;
                }
            }
            temp_r4_3 = temp_r20 * 0x84;
            temp_r3_4 = var_r5 * 0xC;
            temp_r0 = (s16)(M2C_FIELD(arg0, s32 *, 0x270) / 256);
            M2C_FIELD(lbl_801AA540, s16 *, temp_r4_3 + temp_r3_4) = temp_r0;
            temp_r7_2 = (M2C_FIELD(arg0, s32 *, 0x26C) / 256) - temp_r0;
            M2C_FIELD(lbl_801AA540 + temp_r4_3 + temp_r3_4, s16 *, 2) = temp_r7_2;
            if (temp_r7 == 2) {
                void *temp_r9 = M2C_FIELD(arg0, void **, 0x10C);
                f32 temp_f3 = M2C_FIELD(M2C_FIELD(temp_r9, void **, 0x1C), f32 *, 0xC);
                s32 var_r8, var_r9, var_r8_2, var_r9_2;
                f32 temp_f3_2;
                s16 temp_r8, temp_r0_3;
                if ((lbl_80200384 * temp_f3) > lbl_80200380) {
                    var_r8 = (s32) ((lbl_80200384 * temp_f3) + lbl_80200390);
                } else {
                    var_r8 = (s32) ((lbl_80200384 * temp_f3) - lbl_80200390);
                }
                var_r8_2 = var_r8 - 1;
                if (var_r8_2 < 0) {
                    var_r8_2 = 0;
                }
                temp_f3_2 = M2C_FIELD(temp_r9, f32 *, 0xC);
                if ((lbl_80200384 * temp_f3_2) > lbl_80200380) {
                    var_r9 = (s32) ((lbl_80200384 * temp_f3_2) + lbl_80200390);
                } else {
                    var_r9 = (s32) ((lbl_80200384 * temp_f3_2) - lbl_80200390);
                }
                var_r9_2 = var_r9 - 1;
                if (var_r9_2 < 0) {
                    var_r9_2 = 0;
                }
                temp_r8 = ((var_r8_2 - var_r9_2) - temp_r0) - temp_r7_2;
                M2C_FIELD(lbl_801AA540 + temp_r4_3 + temp_r3_4, s16 *, 4) = temp_r8;
                M2C_FIELD(lbl_801AA540 + temp_r4_3 + temp_r3_4, s16 *, 8) = temp_r8;
                temp_r0_3 = M2C_FIELD(lbl_801AA540 + temp_r4_3 + temp_r3_4, s16 *, -8) - (temp_r0 + (M2C_FIELD(lbl_801AA540 + temp_r4_3 + temp_r3_4, s16 *, 4) + temp_r7_2));
                M2C_FIELD(lbl_801AA540 + temp_r4_3 + temp_r3_4, s16 *, -8) = temp_r0_3;
                M2C_FIELD(lbl_801AA540 + temp_r4_3 + temp_r3_4, s16 *, -4) = temp_r0_3;
            } else {
                f32 temp_f3_3 = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x10C), void **, 0x1C), f32 *, 0xC);
                s32 var_r8_3, var_r7;
                s16 temp_r8;
                if ((lbl_80200384 * temp_f3_3) > lbl_80200380) {
                    var_r8_3 = (s32) ((lbl_80200384 * temp_f3_3) + lbl_80200390);
                } else {
                    var_r8_3 = (s32) ((lbl_80200384 * temp_f3_3) - lbl_80200390);
                }
                var_r7 = var_r8_3 - 1;
                if (var_r7 < 0) {
                    var_r7 = 0;
                }
                temp_r8 = (var_r7 - temp_r0) - temp_r7_2;
                M2C_FIELD(lbl_801AA540 + temp_r4_3 + temp_r3_4, s16 *, 4) = temp_r8;
                M2C_FIELD(lbl_801AA540 + temp_r4_3 + temp_r3_4, s16 *, 8) = temp_r8;
                if (var_r5 != 0) {
                    M2C_FIELD(lbl_801AA540 + temp_r4_3 + temp_r3_4, s16 *, -4) = (s16) ((lbl_801FF508[temp_r20 * 2 + 1] - M2C_FIELD(lbl_801AA540 + temp_r4_3 + temp_r3_4, s16 *, -0xC)) - M2C_FIELD(lbl_801AA540 + temp_r4_3 + temp_r3_4, s16 *, -0xA));
                }
            }
            lbl_801FF508[temp_r20 * 2 + 1] = 0;
            M2C_FIELD(lbl_801AA540 + temp_r4_3 + temp_r3_4, s16 *, 0xA) = (s16) M2C_FIELD(arg0, s32 *, 0x27C);
            M2C_FIELD(lbl_801AA540 + temp_r4_3 + temp_r3_4, s16 *, 6) = (s16) M2C_FIELD(arg0, s32 *, 0x284);
            M2C_FIELD(lbl_801AA540 + temp_r20 * 0x2C + var_r5 * 4, s32 *, 0x108) = M2C_FIELD(arg0, s32 *, 0x12C);
        }
        fn_80008924(jumptable_8017C798 + 0x898);
        var_r28 = lbl_801AA540 + temp_r20 * 0x84;
        temp_r26 = &lbl_801FF500[temp_r20];
        var_r22 = 0;
        var_r19 = 0;
        var_r23 = 0;
        var_r24 = 0;
        var_r27 = (s32 *)(lbl_801AA540 + temp_r20 * 0x2C + 0x108);
        while (var_r24 <= lbl_801FF508[temp_r20 * 2]) {
            if (!(*temp_r26 & 1)) {
                var_r19_2 = M2C_FIELD(var_r28, s16 *, 0xA);
                var_r20 = M2C_FIELD(var_r28, s16 *, 6);
                var_r19 = var_r19_2;
                if (var_r20 == var_r19_2) {
                    fn_80008924(jumptable_8017C798 + 0x8B8, M2C_FIELD(var_r28, s16 *, 0), M2C_FIELD(var_r28, s16 *, 2), M2C_FIELD(var_r28, s16 *, 4), var_r20);
                } else {
                    fn_80008924(jumptable_8017C798 + 0x8DC, M2C_FIELD(var_r28, s16 *, 0), M2C_FIELD(var_r28, s16 *, 2), M2C_FIELD(var_r28, s16 *, 4), var_r19_2, var_r20);
                }
            } else {
                fn_80008924(jumptable_8017C798 + 0x900, M2C_FIELD(var_r28, s16 *, 0), M2C_FIELD(var_r28, s16 *, 2), M2C_FIELD(var_r28, s16 *, 8));
                if (var_r24 != 0 && (M2C_FIELD(var_r28, s16 *, -0xA) + M2C_FIELD(var_r28, s16 *, -4) + M2C_FIELD(var_r28, s16 *, 0)) - 1 < var_r19) {
                    s16 t = M2C_FIELD(var_r28, s16 *, 6);
                    var_r23 += 1;
                    if (t != 0) {
                        var_r20 = (s16) ((t * (0xA - (var_r23 >= 9 ? 9 : var_r23))) / 10);
                        if (var_r20 == 0) {
                            var_r20 = 1;
                        }
                        var_r19_2 = (s16) ((M2C_FIELD(var_r28, s16 *, 0xA) * (0xA - (var_r23 >= 9 ? 9 : var_r23))) / 10);
                        if (var_r19_2 == 0) {
                            var_r19_2 = 1;
                        }
                    } else {
                        var_r19_2 = 0;
                        var_r20 = 0;
                    }
                    if (var_r20 == var_r19_2) {
                        fn_80008924(jumptable_8017C798 + 0x918, var_r20);
                    } else {
                        fn_80008924(jumptable_8017C798 + 0x924, var_r19_2, var_r20);
                    }
                } else if (var_r24 != 0 && M2C_FIELD(var_r28, s16 *, -0xA) > 1 && (M2C_FIELD(var_r28, s16 *, -4) + M2C_FIELD(var_r28, s16 *, 0)) < var_r19) {
                    var_r23 += 1;
                    var_r20 = (s16) ((M2C_FIELD(var_r28, s16 *, 6) * (0xA - (var_r23 >= 9 ? 9 : var_r23))) / 10);
                    if (var_r20 == 0) {
                        var_r20 = 1;
                    }
                    var_r19_2 = (s16) ((M2C_FIELD(var_r28, s16 *, 0xA) * (0xA - (var_r23 >= 9 ? 9 : var_r23))) / 10);
                    if (var_r19_2 == 0) {
                        var_r19_2 = 1;
                    }
                    if (var_r20 == var_r19_2) {
                        fn_80008924(jumptable_8017C798 + 0x934, var_r20);
                    } else {
                        fn_80008924(jumptable_8017C798 + 0x940, var_r19_2, var_r20);
                    }
                } else {
                    var_r19_2 = M2C_FIELD(var_r28, s16 *, 0xA);
                    var_r23 = 0;
                    var_r20 = M2C_FIELD(var_r28, s16 *, 6);
                    if (var_r20 == var_r19_2) {
                        fn_80008924(jumptable_8017C798 + 0x950, var_r20);
                    } else {
                        fn_80008924(jumptable_8017C798 + 0x95C, var_r19_2, var_r20);
                    }
                }
            }
            {
                s16 v4, v5, v43;
                s32 v42;
                var_r22 += var_r19_2;
                v4 = (M2C_FIELD(var_r28, s16 *, 6) / 2) + 5;
                v5 = ((M2C_FIELD(var_r28, s16 *, 6) * 4) / 4) + 9;
                if (v4 < 0xA) {
                    v4 = 0xA;
                }
                if (v4 > 0x18) {
                    v4 = 0x18;
                }
                if (v5 < 0xD) {
                    v5 = 0xD;
                }
                if (v5 > 0x78) {
                    v5 = 0x78;
                }
                fn_80008924(jumptable_8017C798 + 0x96C, v4, v5);
                if (!(*temp_r26 & 1)) {
                    var_r20 = M2C_FIELD(var_r28, s16 *, 6);
                }
                v42 = ((var_r20 << 7) / 128) + 6;
                if (v42 < 0x10) {
                    v42 = 0x10;
                }
                var_r19 = v42;
                fn_80008924(&lbl_801FDE10, v42);
                v43 = ((var_r20 * 0x99) / 128) + 6;
                if (v43 < 0x10) {
                    v43 = 0x10;
                }
                fn_80008924(&lbl_801FDE10, v43);
            }
            fn_80008924(&lbl_801FDE18);
            temp_r20_2 = *var_r27;
            if (temp_r20_2 & 0x40) {
                fn_80008924(&lbl_801FDCEC);
            }
            if (temp_r20_2 & 0x80) {
                fn_80008924(&lbl_801FDCF4);
            }
            if (temp_r20_2 & 0x100) {
                fn_80008924(&lbl_801FDE1C);
            }
            if (temp_r20_2 & 0x20000) {
                fn_80008924(&lbl_801FDE20);
            }
            if (temp_r20_2 & 0x10000) {
                if (temp_r20_2 & 0x80000) {
                    fn_80008924(&lbl_801FDE24);
                }
                if (temp_r20_2 & 0x100000) {
                    fn_80008924(&lbl_801FDE28);
                }
                if (temp_r20_2 & 0x200000) {
                    fn_80008924(&lbl_801FDE2C);
                }
                if (temp_r20_2 & 0x400000) {
                    fn_80008924(&lbl_801FDE30);
                }
                if (temp_r20_2 & 0x800000) {
                    fn_80008924(&lbl_801FDE34);
                }
                if (temp_r20_2 & 0x01000000) {
                    fn_80008924(&lbl_801FDE38);
                }
                if (temp_r20_2 & 0x04000000) {
                    fn_80008924(&lbl_801FDE3C);
                }
            } else {
                if (temp_r20_2 & 0x80000) {
                    fn_80008924(&lbl_801FDE40);
                }
                if (temp_r20_2 & 0x100000) {
                    fn_80008924(&lbl_801FDE44);
                }
                if (temp_r20_2 & 0x200000) {
                    fn_80008924(&lbl_801FDE48);
                }
                if (temp_r20_2 & 0x400000) {
                    fn_80008924(&lbl_801FDE4C);
                }
                if (temp_r20_2 & 0x800000) {
                    fn_80008924(&lbl_801FDE50);
                }
                if (temp_r20_2 & 0x01000000) {
                    fn_80008924(&lbl_801FDE54);
                }
                if (temp_r20_2 & 0x04000000) {
                    fn_80008924(&lbl_801FDE58);
                }
            }
            if (temp_r20_2 & 0x80000000) {
                fn_80008924(&lbl_801FDE5C);
            }
            fn_80008924(&lbl_801FDDF8);
            var_r28 = var_r28 + 0xC;
            var_r27 += 1;
            var_r24 += 1;
        }
        fn_80008924(jumptable_8017C798 + 0x978, var_r22);
        if (!(M2C_FIELD(arg0, u32 *, 0x120) & 0x80000000)) {
            *temp_r21 = 0;
            return;
        }
        if (M2C_FIELD(arg0, s32 *, 0x270) == 0 && M2C_FIELD(arg0, s32 *, 0x26C) == 0) {
            if (M2C_FIELD(arg0, s32 *, 0x274) == -1) {
                *temp_r21 = 2;
                return;
            }
            *temp_r21 = 1;
            return;
        }
        *temp_r21 = -1;
    }
}

void fn_8001DFAC(void *arg0) {
    u8 *p = arg0;
    u8 *q;
    s32 v = 0;

    q = *(u8 **)(p + 0x38);
    if (q != 0) {
        q = *(u8 **)(q + 0x108);
        if (q != 0) {
            v = *(s32 *)(*(u8 **)(q + 0x38) + 0x4E0);
        }
    }
    *(s32 *)(*(u8 **)(*(u8 **)(p + 0x108) + 0x100) + 0x3090) = v;
    *(s32 *)(*(u8 **)(*(u8 **)(p + 0x108) + 0x100) + 0x3210) = v;
    if (*(u32 *)(p + 0x124) & 0x10000) {
        u8 *r = *(u8 **)(*(u8 **)(p + 0x108) + 0x38);
        *(u32 *)(r + 0x438) |= 1;
        *(s32 *)(*(u8 **)(*(u8 **)(p + 0x108) + 0x100) + 0x310) = v;
        return;
    }
    {
        u8 *r = *(u8 **)(*(u8 **)(p + 0x108) + 0x38);
        *(u32 *)(r + 0x438) &= ~1;
    }
}

s32 fn_8001E030(u8 *p) {
    extern void fn_80022688(void *);
    extern void fn_80041500(void *);
    s16 t;
    if (*(u32 *)(p + 0x500) & 0x100000) {
        *(u32 *)(p + 0x134) |= 0x100;
    }
    if ((*(u32 *)(p + 0x124) & 0x800) && (*(u32 *)(p + 0x500) & 0x10)) {
        t = *(s16 *)(p + 0x504); *(s16 *)(p + 0x504) = -1; fn_80041500(p); fn_80022688(p); return t + 0x90;
    }
    if (*(u32 *)(p + 0x120) & 0x800) {
        if (*(u32 *)(p + 0x500) & 4) {
            t = *(s16 *)(p + 0x504); *(s16 *)(p + 0x504) = -1; fn_80041500(p); fn_80022688(p); return t + 0x90;
        }
        if (*(u32 *)(p + 0x500) & 8) {
            t = *(s16 *)(p + 0x504); *(s16 *)(p + 0x504) = -1; fn_80041500(p); fn_80022688(p); return t + 0x90;
        }
    } else if (*(u32 *)(p + 0x120) & 0x10) {
        if (*(u32 *)(p + 0x500) & 2) {
            t = *(s16 *)(p + 0x504); *(s16 *)(p + 0x504) = -1; fn_80041500(p); fn_80022688(p); return t + 0x90;
        }
    } else if (*(u32 *)(p + 0x500) & 1) {
        t = *(s16 *)(p + 0x504); *(s16 *)(p + 0x504) = -1; fn_80041500(p); fn_80022688(p); return t + 0x90;
    }
    *(u32 *)(p + 0x134) &= ~0x100;
    return -1;
}

#pragma push
#pragma inline_depth(0)
s32 fn_8001E194(void *arg0, int arg1) {
    u8 *p = (u8 *)arg0;
    u8 *q;
    if (*(s32 *)p & 0x10) {
        return 0;
    }
    if (*(s32 *)((u8 *)&lbl_801AAFF8 + 0x68C) != 0 && (*(s32 *)((u8 *)lbl_801AA12C + 0x54) & 0x800)) {
        return 0;
    }
    if (*(s32 *)((u8 *)&lbl_801AAFF8 + 0x68C) != 0 && (*(s32 *)((u8 *)lbl_801AA12C + 0x54) & 0x1000)) {
        return 0;
    }
    q = *(u8 **)(p + 0x38);
    if (*(s32 *)(q + 0x128) & 0x100) {
        return 0;
    }
    if (*(s32 *)(q + 0x128) & 0x810001) {
        return 0;
    }
    if (*(s32 *)(q + 0x7D8) & 0x8000) {
        return 0;
    }
    if (*(s32 *)(p + 0x134) & 0x800000) {
        return 0;
    }
    if (*(s32 *)(p + 0x128) & 0x10000) {
        return 0;
    }
    if (arg1 == 0) {
        if (!(*(u16 *)(p + 0x376) & 0x2000)) {
            if (!(*(u16 *)(p + 0x36E) & 0x200) || !(*(u16 *)(p + 0x376) & 0x40) || !(*(u16 *)(p + 0x36E) & 0x30)) {
                return 0;
            }
        }
        if (*(s32 *)(p + 0x818) & 8) {
            return 0;
        }
    }
    fn_8001B7A0(arg0, 0, 0x3C);
    fn_80036B58((char *)arg0, 0);
    *(s32 *)(p + 0x818) = 8;
    fn_8001D0FC((Chr8001C *)arg0);
    return 1;
}
#pragma pop

s32 fn_8001E194(void *, int);
void fn_8001E30C(char *self, int arg) {
    u16 h;
    u32 f;
    switch (arg) {
    case -1:
        if (*(s32 *)(self + 0x260) == 0x3BFF) {
            fn_8001E194(self, 1);
        } else {
            *(s32 *)(self + 0x818) = 4;
        }
        break;
    case 0:
        *(s32 *)(self + 0x818) = 4;
        break;
    case 1:
        *(s32 *)(self + 0x818) = 2;
        break;
    case 2:
        *(s32 *)(self + 0x818) = 4;
        break;
    case 3:
        *(s32 *)(self + 0x818) = 8;
        break;
    case 4:
        fn_8001B7A0(self, 0, 0x3C);
        h = *(u16 *)(self + 0x36E);
        if ((h & 0x200) && (h & 0x30) && !(*(u32 *)(self + 0x818) & 8)) {
            fn_8001E194(self, 1);
        } else {
            *(s32 *)(self + 0x818) = 4;
        }
        break;
    case 5:
        if (!(f = *(u32 *)(self + 0x818) & 8)) {
            h = *(u16 *)(self + 0x376);
            if ((h & 0x200) && (h & 0x30) && !f) {
                fn_8001E194(self, 1);
            }
        }
        break;
    }
}
