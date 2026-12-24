/* 0x8004A0F4-0x8004A6F8. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern u8 lbl_8020000A;
extern void fn_800135B4(void *, u32);
extern s32 GObj_Create(s32, s32, s32);
extern void fn_801631CC(s32, s32, s32);
extern void GObj_SetupGXLink(s32, void *, s32, s32);
s32 *fn_80007F88(s32, void *, s32);
extern s16 lbl_801AA1F8[];
s32 *fn_80007F88(s32 arg0, void *arg1, s32 arg2);
void fn_800085D0();
void fn_800135B4(void *arg0, u32 arg1);
void HSD_LObjSetPosition(void *, s32 *);
extern void *fn_8004A0F4(u8 *, s32);
extern s32 fn_80046868();
extern void *HSD_CObjGetInvViewingMtxPtr();
s32 fn_80046868();
extern void fn_8004A41C(s32, s32);
void *fn_8004A0F4(u8 *arg0, s32 arg1) {
    extern void fn_8004A178();
    extern void fn_8004A230();
    s32 *p = fn_80007F88(0xF, fn_8004A178, 0xC);
    if (p == NULL) {
        return NULL;
    }
    p[0] = 0;
    p[1] = arg1;
    p[2] = (s32)arg0;
    fn_8004A230(arg0, arg1);
    return p;
}

s32 fn_8004A178(s32 *arg0, u32 arg1) {
    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0[0] = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (arg0[0]) {
    case 0:
        arg0[0]++;
    case 1:
        if (lbl_801AA1F8[0] == 0) {
            fn_8004A41C(arg0[2], arg0[1]);
        }
        break;
    case 0xF0:
        arg0[0] = 0xF1;
    case 0xF1:
        fn_800085D0(arg0);
        break;
    }
    return 0;
}

void fn_8004A230(u8 *p) {
    extern f32 lbl_80200998;
    f32 z = lbl_80200998;
    s32 i;
    for (i = 0; i < 4; i++) {
        u8 *q = p + i * 0x3C;
        *(s32 *)(q + 0x58) = 0;
        *(s16 *)(q + 0x5C) = 0;
        *(s16 *)(q + 0x5E) = 0;
        *(f32 *)(q + 0x60) = z;
        *(f32 *)(q + 0x64) = z;
        *(s32 *)(q + 0x8C) = 0;
        *(s32 *)(q + 0x90) = 0;
        *(f32 *)(q + 0x68) = z;
        *(f32 *)(q + 0x6C) = z;
        *(f32 *)(q + 0x70) = z;
    }
}

s32 fn_8004A2DC(arg0, arg1) void *arg0; void *arg1; {
    extern f32 lbl_80200998;
    extern f32 lbl_8020099C;
    extern void HSD_GObjFree(s32);
    s32 *flags = (s32 *)arg1;
    f32 *p = (f32 *)arg1;
    f32 z;
    f32 v;
    if (!(*flags & 1)) {
        return 0;
    }
    v = p[3];
    z = lbl_80200998;
    if (v < z) {
        p[2] = p[2] + v;
        if (p[2] <= z) {
            p[2] = z;
            if (*flags & 2) {
                p[3] = -p[3];
            } else if (*flags & 4) {
                p[2] = lbl_8020099C;
            } else {
                p[3] = z;
                *flags |= 0x20;
                *flags &= ~1;
                HSD_GObjFree(*(s32 *)((char *)arg1 + 0x34));
                return -1;
            }
        }
    } else if (z < v) {
        p[2] = p[2] + v;
        if (p[2] >= lbl_8020099C) {
            p[2] = lbl_8020099C;
            if (*flags & 2) {
                p[3] = -p[3];
            } else if (*flags & 4) {
                p[2] = z;
            } else {
                p[3] = z;
                *flags |= 0x20;
                *flags &= ~1;
                HSD_GObjFree(*(s32 *)((char *)arg1 + 0x34));
                return -1;
            }
        }
    }
    return 1;
}

extern void *HSD_CObjGetInvViewingMtxPtr(s32);
extern f32 lbl_802009A0;
extern f64 lbl_802009A8;
void fn_8004A41C(s32 arg0, s32 arg1) {
    extern f32 lbl_80200998;
    extern void PSMTXMultVec(void *, f32 *, f32 *);
    u8 b[4];
    f32 t[3];
    s32 col;
    f32 v[3];
    s32 *cp;
    u8 *p;
    s32 i;
    s32 h;
    f32 k, z;
    f64 d;
    h = fn_80046868(0);
    z = lbl_80200998;
    k = lbl_802009A0;
    p = (u8 *)arg0;
    d = lbl_802009A8;
    cp = &col;
    for (i = 0; i < 4; i++, p += 0x3C) {
        u32 fl = *(u32 *)(p + 0x58);
        if (fl & 1) {
            if (fl & 0x40) {
                void *r = HSD_CObjGetInvViewingMtxPtr(h);
                v[0] = d * *(f32 *)(p + 0x68);
                v[1] = d * *(f32 *)(p + 0x6C);
                v[2] = d * *(f32 *)(p + 0x70);
                PSMTXMultVec(r, v, v);
                HSD_LObjSetPosition(*(void **)(p + 0x90), (s32 *)v);
            }
            fn_8004A2DC(arg0, p + 0x58, arg1);
            if (!(*(u32 *)(p + 0x58) & 0x20)) {
                if (z != *(f32 *)(p + 0x64)) {
                    f32 a = *(f32 *)(p + 0x60);
                    f32 *s = (f32 *)(p + 0x80);
                    f32 *e = (f32 *)(p + 0x74);
                    t[0] = s[0] + a * (e[0] - s[0]);
                    t[1] = s[1] + a * (e[1] - s[1]);
                    t[2] = s[2] + a * (e[2] - s[2]);
                    b[0] = k * t[0];
                    b[1] = k * t[1];
                    b[2] = k * t[2];
                    b[3] = 0;
                } else {
                    b[0] = k * *(f32 *)(p + 0x74);
                    b[1] = k * *(f32 *)(p + 0x78);
                    b[2] = k * *(f32 *)(p + 0x7C);
                    b[3] = 0;
                }
                col = *(s32 *)b;
                HSD_LObjSetColor(*(void **)(p + 0x90), cp);
            }
        }
    }
}

void *fn_8004A618(s32 arg0, u32 arg1, s32 arg2) {
    extern s32 GObj_Create(s32, s32, s32);
    extern void HSD_GObjFree(s32);
    extern void GObj_SetupGXLink(s32, void *, s32, s32);
    extern void fn_801631CC(u8, u32);
    extern void fn_800135B4(void);
    extern u8 lbl_8020000A;
    extern f32 lbl_80200998;
    s32 temp_r29;
    s32 temp_r31;
    u8 *temp_r30;
    u8 *temp_r4;
    u8 *temp_r3;

    temp_r31 = arg2 * 0x3C;
    temp_r30 = (u8 *)(arg0 + temp_r31);
    if (*(u32 *)(temp_r30 + 0x58) & 1) {
        HSD_GObjFree(*(s32 *)((u8 *)(arg0 + temp_r31) + 0x8C));
    }
    if (arg1 == 0) {
        *(s32 *)(temp_r30 + 0x58) = 0;
        return 0;
    }
    temp_r29 = GObj_Create(0x6000, 0xA, 0x80);
    fn_801631CC(lbl_8020000A, arg1);
    GObj_SetupGXLink(temp_r29, fn_800135B4, 0, 0x80);
    *(s32 *)(temp_r30 + 0x58) = 0;
    temp_r4 = (u8 *)(arg0 + temp_r31);
    *(s16 *)(temp_r4 + 0x5C) = 0;
    temp_r3 = (u8 *)(arg0 + (temp_r31 + 0x58));
    *(s16 *)(temp_r4 + 0x5E) = 0;
    *(f32 *)(temp_r4 + 0x60) = lbl_80200998;
    *(f32 *)(temp_r4 + 0x64) = lbl_80200998;
    *(s32 *)(temp_r4 + 0x8C) = 0;
    *(s32 *)(temp_r4 + 0x90) = 0;
    *(f32 *)(temp_r3 + 0x10) = lbl_80200998;
    *(f32 *)(temp_r3 + 0x14) = lbl_80200998;
    *(f32 *)(temp_r3 + 0x18) = lbl_80200998;
    *(u32 *)(temp_r4 + 0x90) = arg1;
    *(s32 *)(temp_r4 + 0x8C) = temp_r29;
    return temp_r3;
}
