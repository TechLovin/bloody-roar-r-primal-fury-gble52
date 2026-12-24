/* 0x800D8D78-0x800DB7BC. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern u32 HSD_Rand();
typedef struct E59AC_Node { struct E59AC_Node *unk0; struct E59AC_Node *unk4; void *unk8; void *unkC; } E59AC_Node;
typedef struct E59AC {
    s32 unk0; s32 unk4; s32 unk8; E59AC_Node *unkC; E59AC_Node *unk10; s32 unk14; s32 *unk18; s32 unk1C;
    s32 pad20; s32 unk24; u8 pad28[0x1C]; s16 unk44; s16 unk46; s16 unk48; s16 unk4A; u8 pad4C[0x1C]; s32 unk68; u8 pad6C[4];
} E59AC;
typedef struct E4388 {
    s32 unk0;
    s32 unk4;
    void *unk8;
    void *unkC;
    s32 unk10;
    u8 pad14[0xC];
    s32 unk20;
    s32 *unk24;
    s16 unk28;
    u8 pad2A[0x16];
    s32 unk40;
    s32 unk44;
    u8 pad48[0x30];
    s32 unk78;
    s32 unk7C;
    f32 unk80;
    u8 pad84[8];
    s16 unk8C;
    u8 pad8E[2];
} E4388;
typedef struct { u8 pad[0xA8]; u8 *p; u8 pad2[8]; } E_DAA08;
typedef struct { u8 pad[0x38]; E_DAA08 *e; } B_DAA08;
typedef struct F7Rec { char pad[0xA8]; char *p; char pad2[0xB4 - 0xAC]; } F7Rec;
typedef struct F7Src { char pad[0x38]; F7Rec *recs; } F7Src;
typedef struct Unk911F8 { struct Unk911F8 *prev; struct Unk911F8 *next; s32 a; u32 flags; s32 (*cb)(void); } Unk911F8;
extern s32 fn_8001A3C4(s32, s32);
extern f32 *lbl_801FF46C;
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
extern f32 *lbl_801FF46C;
extern f32 *lbl_801FF46C;
extern s16 lbl_801AA188[];
s32 fn_80008544(s32 arg0, s32 arg1, s32 arg2);
s32 fn_8001A3C4(s32 arg0, s32 arg1);
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA188[];
extern u32 HSD_Rand();
extern u32 HSD_Rand();
extern s32 fn_8001A3C4(s32, s32);
extern s32 fn_800911F8(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
void fn_800C540C(f32 *out, s32 x, s32 y);
void fn_800C546C(f32 *out, s32 x, s32 y);
s32 fn_800C5B7C(void *arg0, F7Src *arg1, s32 arg2);
extern void (*lbl_8019AF10[])(s32, s32, s32);
u8 *fn_800D8D78(u8 *unused, u8 *a, u8 *b) {
    extern u8 lbl_801A8D78[];
    extern s16 lbl_801AA12C[];
    extern s16 lbl_801AA188[];
    extern u8 *fn_8016BC70(s32, s32, s32);
    extern f32 lbl_80201438, lbl_8020143C, lbl_80201440, lbl_80201444, lbl_80201448;
    u8 *t;
    f32 *p, *p1, *p2, *q, *r;
    u8 *o;
    s32 ang;
    if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 8)) {
        return b + 0xC;
    }
    t = (u8 *)fn_800C5B7C(*(void **)(a + 0x10C), *(void **)(a + 0x108), *(s32 *)b);
    p = (f32 *)(lbl_801A8D78 + 0xF60);
    p1 = p + 1;
    p2 = p + 2;
    q = (f32 *)(lbl_801A8D78 + 0xF70);
    *p = *(f32 *)(t + 0xC);
    *(f32 *)(lbl_801A8D78 + 0xF64) = *(f32 *)(t + 0x1C);
    *(f32 *)(lbl_801A8D78 + 0xF68) = *(f32 *)(t + 0x2C);
    ang = (((*(s32 *)(a + 0x278) + *(s32 *)(a + 0x19C) + *(s32 *)(a + 0x190)) << 16) >> 16) - 0x4000;
    fn_800C540C(q, -(*(s32 *)(a + 0x280) + 0x8000), -ang);
    *(s32 *)(lbl_801A8D78 + 0x60) = *(s32 *)(b + 4);
    *(s32 *)(lbl_801A8D78 + 0x64) = *(s32 *)(b + 8);
    r = (f32 *)(lbl_801A8D78 + 0x460);
    *r = -(lbl_8020143C * (f32)*(u32 *)(b + 4) + lbl_80201438);
    fn_80008544(0x10, 0x800, 1);
    if (*(u32 *)((u8 *)lbl_801AA188 + 4) & 0x10) {
        s32 st;
        if (lbl_801AA12C[0x1E] != 0 && ((st = *(s32 *)(a + 0x7F4)) == 0xC || st == 2)) {
            o = fn_8016BC70(0, 0, 2);
            *(f32 *)(o + 8) = *r * lbl_80201440;
            *(f32 *)(o + 8) = *(f32 *)(o + 8) * lbl_80201444;
            *(f32 *)(o + 0x24) = *p;
            *(f32 *)(o + 0x28) = *p1;
            *(f32 *)(o + 0x2C) = *p2;
            *(f32 *)(o + 0x30) = q[0];
            *(f32 *)(o + 0x34) = q[1];
            *(f32 *)(o + 0x38) = q[2];
            o = fn_8016BC70(0, 0, 3);
            *(f32 *)(o + 8) = *r;
            *(f32 *)(o + 8) = *(f32 *)(o + 8) * lbl_80201448;
            *(f32 *)(o + 0x24) = *p;
            *(f32 *)(o + 0x28) = *p1;
            *(f32 *)(o + 0x2C) = *p2;
            *(f32 *)(o + 0x30) = q[0];
            *(f32 *)(o + 0x34) = q[1];
            *(f32 *)(o + 0x38) = q[2];
        } else {
            o = fn_8016BC70(0, 5, 0);
            *(f32 *)(o + 8) = *r;
            *(f32 *)(o + 0x24) = *p;
            *(f32 *)(o + 0x28) = *p1;
            *(f32 *)(o + 0x2C) = *p2;
            *(f32 *)(o + 0x30) = q[0];
            *(f32 *)(o + 0x34) = q[1];
            *(f32 *)(o + 0x38) = q[2];
        }
    }
    return b + 0xC;
}

s32 *fn_800D8FD4(s32 a, u8 *arg1, s32 *arg2) {
    *(s32 *)(lbl_801A8D78 + 0x60) = arg2[0];
    *(s32 *)(lbl_801A8D78 + 0x64) = arg2[1];
    *(s32 *)(lbl_801A8D78 + 0x68) = arg2[2];
    *(f32 *)(lbl_801A8D78 + 0x460) = *(f32 *)&arg2[0];
    *(f32 *)(lbl_801A8D78 + 0x464) = *(f32 *)&arg2[1];
    *(f32 *)(lbl_801A8D78 + 0x468) = *(f32 *)&arg2[2];
    fn_80008544(0x10, 0x800, 1);
    return arg2 + 3;
}

s32 *fn_800D9048(s32 a, u8 *arg1, s32 *arg2) {
    extern s32 fn_800C5B7C(void *, void *, s32);
    *(s32 *)(lbl_801A8D78 + 0x864) = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    *(s32 *)(lbl_801A8D78 + 0x60) = arg2[0];
    *(s32 *)(lbl_801A8D78 + 0x64) = arg2[1];
    *(s32 *)(lbl_801A8D78 + 0x68) = arg2[2];
    *(f32 *)(lbl_801A8D78 + 0x460) = *(f32 *)&arg2[1];
    *(f32 *)(lbl_801A8D78 + 0x464) = *(f32 *)&arg2[2];
    fn_80008544(0x10, 0x800, 1);
    return arg2 + 3;
}

s32 *fn_800D90C8(s32 a, u8 *arg1, s32 *arg2) {
    extern s32 fn_800C5B7C(void *, void *, s32);
    *(s32 *)(lbl_801A8D78 + 0x864) = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    *(s32 *)(lbl_801A8D78 + 0x60) = arg2[0];
    *(s32 *)(lbl_801A8D78 + 0x64) = arg2[1];
    *(f32 *)(lbl_801A8D78 + 0x464) = *(f32 *)&arg2[1];
    *(f32 *)(lbl_801A8D78 + 0xF60) = *(f32 *)&arg2[2];
    *(f32 *)(lbl_801A8D78 + 0xF64) = *(f32 *)&arg2[3];
    *(f32 *)(lbl_801A8D78 + 0xF68) = *(f32 *)&arg2[4];
    fn_80008544(0x10, 0x800, 1);
    return arg2 + 5;
}

s32 *fn_800D9150(s32 a, u8 *arg1, s32 *arg2) {
    extern s32 fn_800C5B7C(void *, void *, s32);
    *(s32 *)(lbl_801A8D78 + 0x864) = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    *(s32 *)(lbl_801A8D78 + 0x60) = arg2[1];
    *(f32 *)(lbl_801A8D78 + 0x460) = *(f32 *)&arg2[2];
    fn_80008544(0x10, 0x800, 1);
    return arg2 + 3;
}

extern void fn_800C546C(f32 *, s32, s32);
u8 *fn_800D91B8(void *arg0, u8 *arg1, u8 *arg2) {
    u8 *g;
    s32 t;
    f32 sp[2];
    *(s32 *)(lbl_801A8D78 + 0x864) = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), *(s32 *)arg2);
    g = lbl_801A8D78;
    *(s32 *)(g + 0x60) = *(s32 *)(arg2 + 4);
    *(s32 *)(g + 0x64) = *(s32 *)(arg2 + 8);
    *(s32 *)(g + 0x68) = *(s32 *)(arg2 + 0xC);
    *(s32 *)(g + 0x6C) = *(s32 *)(arg2 + 0x10);
    *(f32 *)(g + 0x460) = (f32)(u8)*(s32 *)(arg2 + 4) / 255.0f;
    *(f32 *)(g + 0x464) = *(f32 *)(arg2 + 0x14);
    t = *(s32 *)(arg2 + 8);
    switch (t) {
    case 0:
    case 1:
    case 2:
    case 3:
        arg2 += 0x18;
        break;
    case 4: {
        s32 r = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), *(s32 *)(arg2 + 0x18));
        fn_800C546C(sp, -(*(s32 *)(arg2 + 0x1C) * 16 - 0x8000), *(s32 *)(arg2 + 0x20) * 16 + 0x4000);
        PSMTXMultVecSR(r, sp, g + 0xF60);
        arg2 += 0x24;
        break;
    }
    }
    fn_80008544(0x10, 0x800, 1);
    return arg2;
}

extern s16 *lbl_8019B474[];
extern E59AC *fn_800E59AC(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
u8 *fn_800D92E8(s32 unused, s32 *arg0, s32 *arg1) {
    s32 kind = arg1[0];
    u8 *tb = (u8 *)lbl_8019AF10;
    s32 h;
    s16 *s;
    u8 *p;
    u8 *r;
    if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 8)) {
        u8 *q = (u8 *)(arg1 + 1);
        switch (kind) {
        case 0: q += 0x28; break;
        case 1: q += 0x28; break;
        case 2: q += 0x34; break;
        case 3: q += 0x28; break;
        }
        return q;
    }
    p = (u8 *)(arg1 + 1);
    h = fn_8001A3C4((s32)(tb + 0xD4), 0);
    {
        s32 idx = *(s32 *)p;
        if (idx >= 100) {
            idx -= 100;
        }
        s = lbl_8019B474[idx];
    }
    for (;;) {
        r = (u8 *)fn_800E59AC(arg0, h, *s, *(s32 *)(p + 8), *(s32 *)(p + 0xC));
        if (r == 0) {
            break;
        }
        *(s16 **)(r + 0x4C) = s;
        if ((u32)*(s32 *)p >= 100) {
            *(u32 *)r |= 0x40000;
        }
        {
            u8 *t = tb + *(s32 *)(p + 4) * 4;
            *(s32 *)(r + 0x28) = (s32)*(f32 *)(t + 0x74);
            *(f32 *)(r + 0x2C) = *(f32 *)(t + 0x94);
            *(f32 *)(r + 0x30) = *(f32 *)(t + 0xB4);
        }
        *(s32 **)(r + 0x18) = arg0;
        *(s16 *)(r + 0x4A) = *(s32 *)(p + 0x10);
        *(f32 *)(r + 0x50) = *(f32 *)(p + 0x14);
        *(f32 *)(r + 0x54) = *(f32 *)(p + 0x18);
        *(f32 *)(r + 0x58) = *(f32 *)(p + 0x1C);
        *(f32 *)(r + 0x5C) = *(f32 *)(p + 0x20);
        *(f32 *)(r + 0x60) = *(f32 *)(p + 0x24);
        switch (kind) {
        case 0: break;
        case 1: *(u32 *)r |= 4; break;
        case 2:
            *(u32 *)r |= 0x10000;
            *(s16 *)(r + 0x64) = *(s32 *)(p + 0x28);
            *(s32 *)(r + 0x68) = *(s32 *)(p + 0x2C);
            *(s32 *)(r + 0x6C) = *(s32 *)(p + 0x30);
            break;
        case 3: *(u32 *)r |= 0x20004; break;
        }
        s++;
        while (*s > 0) {
            s++;
        }
        if (*s < 0) {
            break;
        }
        s++;
    }
    switch (kind) {
    case 0: p += 0x28; break;
    case 1: p += 0x28; break;
    case 2: p += 0x34; break;
    case 3: p += 0x28; break;
    }
    return p;
}

void *fn_800D9540(void *unused, u8 *arg0, u8 *arg1) {
    extern s16 lbl_801AA188[];
    s32 fn_800C5B7C(void *, void *, s32);
    u8 *fn_800DB7BC(u8 *, s32, s32, s32, s32);
    u8 *r;
    if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 8)) {
        return arg1 + 0x38;
    }
    r = fn_800DB7BC(arg0, fn_800C5B7C(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), *(s32 *)arg1), *(s32 *)(arg1 + 4), *(s32 *)(arg1 + 8), *(s32 *)(arg1 + 0xC));
    if (r != NULL) {
        u32 v;
        *(f32 *)(r + 0x38) = *(f32 *)(arg1 + 0x10);
        *(f32 *)(r + 0x3C) = *(f32 *)(arg1 + 0x14);
        *(f32 *)(r + 0x40) = *(f32 *)(arg1 + 0x18);
        v = *(u32 *)(arg1 + 0x1C);
        r[0x4C] = v >> 24;
        r[0x4D] = (v >> 16) & 0xFF;
        r[0x4E] = (v >> 8) & 0xFF;
        r[0x4F] = v & 0xFF;
        v = *(u32 *)(arg1 + 0x20);
        r[0x50] = v >> 24;
        r[0x51] = (v >> 16) & 0xFF;
        r[0x52] = (v >> 8) & 0xFF;
        r[0x53] = v & 0xFF;
        *(f32 *)(r + 0x68) = *(f32 *)(arg1 + 0x24);
        *(f32 *)(r + 0x6C) = *(f32 *)(arg1 + 0x28);
        *(s16 *)(r + 0x5C) = *(s32 *)(arg1 + 0x2C);
        *(s16 *)(r + 0x5E) = *(s32 *)(arg1 + 0x30);
        *(s32 *)(r + 0x74) = *(s32 *)(arg1 + 0x34);
    }
    return arg1 + 0x38;
}

extern void *fn_800E2AB0();
void *fn_800D964C(void *arg0, s32 arg1, void *arg2) {
    s32 *p = (s32 *)(*(s32 *)((u8 *)*(void **)((u8 *)arg0 + 0x10) + 0x5c) + *(s32 *)arg2);
    u8 *o;
    s16 *a;
    f32 *c;
    s32 *d;
    u8 *ent;
    void **n;
    s32 r;
    s32 pad[2];
    if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 8)) {
        return (u8 *)arg2 + 0x10;
    }
    r = fn_8001A3C4((s32)p, 0);
    while (1) {
        s32 v = *p;
        if (!(v & 0xFF000000) || !(v & 0xFF0000) || !(v & 0xFF00) || !(v & 0xFF)) {
            break;
        }
        p++;
    }
    o = fn_800E2AB0(r, p[1], p[2]);
    if (o != 0) {
        a = (s16 *)(p + 4);
        c = (f32 *)a;
        d = p;
        *(f32 *)(o + 0x24) = ((f32 *)arg2)[1];
        *(f32 *)(o + 0x28) = ((f32 *)arg2)[2];
        *(f32 *)(o + 0x2c) = ((f32 *)arg2)[3];
        *(f32 *)(o + 0x3c) = ((f32 *)p)[3];
        n = *(void ***)(o + 0x10);
        while ((ent = (u8 *)*n) != (u8 *)1) {
            *(s16 *)(ent + 0x30) = *a;
            *(s16 *)(ent + 0x32) = a[*(s32 *)(o + 0x20)];
            a++;
            *(f32 *)(ent + 0x34) = c[*(s32 *)(o + 0x20)];
            c++;
            *(s32 *)(ent + 0x38) = d[*(s32 *)(o + 0x20) * 2 + 4];
            d++;
            n = (void **)n[2];
        }
    }
    return (u8 *)arg2 + 0x10;
}

extern void *fn_800DD4D4(void *, s32, s32, s32, s32, s32);
typedef struct {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
} D9784Entry;
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    f32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    D9784Entry entries[1];
} D9784Def;
typedef struct {
    u8 unk0[4];
    s32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    u8 unk14[0x1C];
    u8 unk30;
    u8 unk31;
    u8 unk32;
    u8 unk33;
} D9784Elem;
typedef struct {
    u8 unk0[0x14];
    D9784Elem *unk14;
    s16 unk18;
    u8 unk1A[0xA];
    s16 unk24;
    s16 unk26;
    s32 unk28;
    f32 unk2C;
    u8 unk30[4];
    s32 unk34;
} D9784Obj;

#pragma inline_depth(8)
u8 *fn_800D9784(u8 *arg0, u8 *arg1, s32 *arg2) {
    s32 pad[14];
    D9784Def *q;
    D9784Elem *e;
    int i;
    D9784Entry *s;
    D9784Obj *r;

    if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 8)) {
        switch (arg2[0]) {
        case 0:
            arg2 += 2;
            break;
        case 1:
            arg2 += 3;
            break;
        }
        return (u8 *)arg2;
    }
    switch (arg2++[0]) {
    case 0:
        q = (D9784Def *)(*(u8 **)(*(u8 **)(arg0 + 0x10) + 0x5C) + arg2[0]);
        r = (D9784Obj *)fn_800DD4D4(arg1, q->unk0, q->unk4, q->unk8, q->unkC, q->unk10);
        if (r != 0) {
            r->unk2C = q->unk14;
            s = q->entries;
            r->unk24 = q->unk18;
            r->unk26 = q->unk1C;
            r->unk34 = q->unk20;
            r->unk28 = q->unk24;
            for (i = 0; i < r->unk18; i++, s++) {
                e = &r->unk14[i];
                e->unk4 = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), q->entries[i].unk0);
                e->unk8 = s->unk4;
                e->unkC = s->unk8;
                e->unk10 = s->unkC;
                e->unk30 = s->unk10;
                e->unk31 = s->unk11;
                e->unk32 = s->unk12;
                e->unk33 = s->unk13;
            }
        }
        arg2 += 1;
        break;
    case 1:
        if (**(u32 **)(arg1 + 0x10C) & 4) {
            q = (D9784Def *)(*(u8 **)(*(u8 **)(arg0 + 0x10) + 0x5C) + arg2[1]);
        } else {
            q = (D9784Def *)(*(u8 **)(*(u8 **)(arg0 + 0x10) + 0x5C) + arg2[0]);
        }
        r = (D9784Obj *)fn_800DD4D4(arg1, q->unk0, q->unk4, q->unk8, q->unkC, q->unk10);
        if (r != 0) {
            r->unk2C = q->unk14;
            s = q->entries;
            r->unk24 = q->unk18;
            r->unk26 = q->unk1C;
            r->unk34 = q->unk20;
            r->unk28 = q->unk24;
            for (i = 0; i < r->unk18; i++, s++) {
                e = &r->unk14[i];
                e->unk4 = *(s32 *)(*(u8 **)(*(u8 **)(arg1 + 0x108) + 0x38) + s->unk0 * 0xB4 + 0xA8) + 0x44;
                e->unk8 = s->unk4;
                e->unkC = s->unk8;
                e->unk10 = s->unkC;
                e->unk30 = s->unk10;
                e->unk31 = s->unk11;
                e->unk32 = s->unk12;
                e->unk33 = s->unk13;
            }
        }
        arg2 += 2;
        break;
    case 2: {
        D9784Entry *s2;
        int j;
        D9784Obj *r2;

        q = (D9784Def *)(*(u8 **)(*(u8 **)(arg0 + 0x10) + 0x5C) + arg2[0]);
        r2 = (D9784Obj *)fn_800DD4D4(arg1, q->unk0, q->unk4, q->unk8, q->unkC, q->unk10);
        if (r2 != 0) {
            r2->unk2C = q->unk14;
            r2->unk24 = arg2[1];
            r2->unk26 = arg2[2];
            r2->unk34 = arg2[3];
            r2->unk28 = q->unk24;
            for (j = 0, s2 = q->entries; j < r2->unk18; j++, s2++) {
                e = &r2->unk14[j];
                e->unk4 = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), q->entries[j].unk0);
                e->unk8 = s2->unk4;
                e->unkC = s2->unk8;
                e->unk10 = s2->unkC;
                e->unk30 = s2->unk10;
                e->unk31 = s2->unk11;
                e->unk32 = s2->unk12;
                e->unk33 = s2->unk13;
            }
        }
        arg2 += 4;
        break;
    }
    }
    return (u8 *)arg2;
}
extern E4388 *fn_800E4388(s32, s32 *, s32, u32, u32);
s32 *fn_800D9B20(s32 unused, u8 *arg0, s32 *arg1) {
    s32 r;
    u8 *tbl = (u8 *)lbl_8019AF10;
    s32 kind = arg1[0];
    s32 a;
    s32 b;
    s32 *p = arg1 + 1;
    s32 d;
    if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 8)) {
        switch (kind) {
        case 0: p = (s32 *)((u8 *)p + 0x44); break;
        case 1: p = (s32 *)((u8 *)p + 0x48); break;
        }
        return p;
    }
    a = fn_8001A3C4((s32)(tbl + 0xD4), 0);
    b = fn_800C5B7C(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), p[0]);
    {
        s32 c = fn_800C5B7C(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), p[1]);
        if (**(u32 **)(arg0 + 0x10C) & 4) {
            d = p[3] * 16;
            d = d + (0x8000 - d) * 2;
        } else {
            d = p[3] * 16;
        }
        switch (kind) {
        case 0:
        case 1:
            r = 0x120001;
            break;
        }
        r = (s32)fn_800E4388(r, (s32 *)arg0, a, b, c);
    }
    if (r != 0) {
        u8 *e = (u8 *)r;
        u8 *q;
        switch (kind) {
        case 1:
            *(s16 *)(e + 0x2A) = p[0x11];
        case 0:
            fn_800C546C((f32 *)(e + 0x54), -(p[2] * 16 - 0x8000), d + 0x4000);
            *(s32 *)(e + 0x78) = 182.04445f * *(f32 *)&p[4];
            *(s32 *)(e + 0x7C) = 182.04445f * *(f32 *)&p[5];
            p += 6;
            break;
        }
        q = tbl + p[0] * 4;
        *(s32 *)(e + 0x14) = *(f32 *)(q + 0x74);
        *(f32 *)(e + 0x18) = *(f32 *)(q + 0x94);
        *(f32 *)(e + 0x1C) = *(f32 *)(q + 0xB4);
        *(s16 *)(e + 0x84) = p[1];
        *(s16 *)(e + 0x8C) = p[2];
        *(s16 *)(e + 0x2C) = p[3];
        *(s32 *)(e + 0x30) = p[4];
        *(s16 *)(e + 0x86) = p[5];
        *(s16 *)(e + 0x8A) = p[6];
        *(f32 *)(e + 0x34) = *(f32 *)&p[7];
        *(f32 *)(e + 0x38) = *(f32 *)&p[8];
        *(f32 *)(e + 0x80) = *(f32 *)&p[9];
        *(f32 *)(e + 0x3C) = *(f32 *)&p[10];
    }
    switch (kind) {
    case 0: p = (s32 *)((u8 *)p + 0x2C); break;
    case 1: p = (s32 *)((u8 *)p + 0x30); break;
    }
    return p;
}

extern f32 lbl_8020145C;
extern f32 lbl_80201460;
s32 *fn_800D9D7C(s32 unused, u8 *arg0, s32 *arg1) {
    u8 *e;
    s32 *q;
    u8 *b;
    s32 ang;
    u32 n;
    s32 kind;
    s32 r;
    s32 a;
    s32 step;
    u32 i;
    s32 *p;
    u8 *tbl = (u8 *)lbl_8019AF10;
    kind = arg1[0];
    p = arg1 + 1;
    if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 8)) {
        switch (kind) {
        case 0: p = (s32 *)((u8 *)p + 0x44); break;
        case 1: p = (s32 *)((u8 *)p + 0x44); break;
        }
        return p;
    }
    a = fn_8001A3C4((s32)(tbl + 0xD4), 0);
    b = (u8 *)fn_800C5B7C(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), p[0]);
    switch (kind) {
    case 0:
    case 1:
        r = 0x480001;
        break;
    }
    n = p[1];
    step = 0x10000 / n;
    ang = 0;
    for (i = 0; i < n; i++) {
        e = (u8 *)fn_800E4388(r, (s32 *)arg0, a, 0, 0);
        if (e == 0) break;
        q = p;
        switch (kind) {
        case 0:
        case 1: {
            f32 v[3];
            f32 base, t, s;
            v[0] = *(f32 *)(b + 0xC);
            v[1] = *(f32 *)(b + 0x1C);
            v[2] = *(f32 *)(b + 0x2C);
            base = *(f32 *)&p[3];
            t = (f32)HSD_Rand();
            s = base + ((*(f32 *)&p[4] - base) * t) / lbl_80201460;
            v[0] = s * lbl_801FF46C[((ang + 2) >> 2) + 0x1000 & 0x3FFF] + v[0];
            v[1] = *(f32 *)(arg0 + 0x154);
            v[2] = s * lbl_801FF46C[((ang + 2) >> 2) & 0x3FFF] + v[2];
            *(f32 *)(e + 0x60) = v[0];
            *(f32 *)(e + 0x64) = v[1];
            *(f32 *)(e + 0x68) = v[2];
            fn_800C540C((f32 *)(e + 0x6C), (s32)(lbl_8020145C * *(f32 *)&q[2]), 0x18000 - ang);
            q += 7;
            *(s32 *)(e + 0x78) = (s32)(lbl_8020145C * *(f32 *)&p[5]);
            *(s32 *)(e + 0x7C) = (s32)(lbl_8020145C * *(f32 *)&p[6]);
            break;
        }
        }
        ang += step;
        p = q;
        {
            u8 *t2 = tbl + p[0] * 4;
            *(s32 *)(e + 0x14) = *(f32 *)(t2 + 0x74);
            *(f32 *)(e + 0x18) = *(f32 *)(t2 + 0x94);
            *(f32 *)(e + 0x1C) = *(f32 *)(t2 + 0xB4);
        }
        *(s16 *)(e + 0x84) = p[1];
        *(s16 *)(e + 0x8C) = p[2];
        *(s16 *)(e + 0x2C) = p[3];
        *(s32 *)(e + 0x30) = p[4];
        *(s16 *)(e + 0x86) = p[5];
        *(s16 *)(e + 0x8A) = p[6];
        *(f32 *)(e + 0x34) = *(f32 *)&p[7];
        *(f32 *)(e + 0x38) = *(f32 *)&p[8];
        *(f32 *)(e + 0x80) = *(f32 *)&p[9];
        *(f32 *)(e + 0x3C) = *(f32 *)&p[10];
    }
    switch (kind) {
    case 0: p = (s32 *)((u8 *)p + 0x48); break;
    case 1: p = (s32 *)((u8 *)p + 0x48); break;
    }
    return p;
}

extern u8 *fn_800E0F10(s32, s32, u8 *, s32, s32, s32);

#pragma push
#pragma inline_depth(0)
u8 *fn_800DA080(u8 *arg0, u8 *arg1, s32 *arg2) {
    u8 *n;
    u8 *e;
    u8 *r;
    u8 *tbl = (u8 *)lbl_8019AF10;
    s32 i;
    s32 j;
    s32 id;
    s32 pad[2];

    if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 8)) {
        switch (*arg2) {
        case 0:
            arg2 += 0x10;
            break;
        case 1:
            arg2 += 2;
            break;
        }
        return (u8 *)arg2;
    }
    switch (*arg2) {
    case 0:
        e = (u8 *)arg2 + 4;
        arg2 += 0x10;
        break;
    case 1:
        e = *(u8 **)(*(u8 **)(arg0 + 0x10) + 0x5C) + arg2[1];
        arg2 += 2;
        break;
    }
    id = fn_8001A3C4((s32)(tbl + 0xD4), 0);
    r = fn_800E0F10(*(s32 *)e, id, arg1, *(s32 *)(e + 4), *(s32 *)(e + 8), *(s32 *)(e + 0xC));
    if (r != NULL) {
        u8 *t = tbl + *(s32 *)(e + 0x10) * 4;
        u8 *base = e;
        u8 *q = e + 0x2C;
        *(s32 *)(r + 0x18) = (s32)*(f32 *)(t + 0x74);
        *(f32 *)(r + 0x1C) = *(f32 *)(t + 0x94);
        *(f32 *)(r + 0x20) = *(f32 *)(t + 0xB4);
        *(s16 *)(r + 0x3C) = *(s32 *)(e + 0x14);
        *(s16 *)(r + 0x3E) = *(s32 *)(e + 0x18);
        *(s32 *)(r + 0x44) = *(s32 *)(e + 0x1C);
        *(f32 *)(r + 0x4C) = *(f32 *)(e + 0x20);
        *(f32 *)(r + 0x50) = *(f32 *)(e + 0x24);
        *(f32 *)(r + 0x54) = *(f32 *)(e + 0x28);
        n = *(u8 **)(r + 0x10);
        for (i = 0, j = 0; (e = *(u8 **)n) != (u8 *)1; i++, j++, n = *(u8 **)(n + 8)) {
            *(s32 *)(e + 0x10) = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), *(s32 *)(base + i * 16 + 0x2C));
            *(f32 *)(e + 0x14) = *(f32 *)(q + j * 16 + 4);
            *(f32 *)(e + 0x18) = *(f32 *)(q + j * 16 + 8);
            *(f32 *)(e + 0x1C) = *(f32 *)(q + j * 16 + 0xC);
        }
    }
    return (u8 *)arg2;
}
#pragma pop

u8 *fn_800DA230(s32 a, s32 b, u8 *arg2) {
    extern u8 lbl_801A8D78[];
    extern s16 lbl_801AA12C[];
    extern s16 lbl_801AA188[];
    extern u8 *fn_8016BC70(s32, s32, s32);
    extern u8 *fn_8016BBD8(s32, s32, s32, s32);
    extern f32 lbl_80201438, lbl_8020143C, lbl_80201444, lbl_80201470;
    s32 t = *(s32 *)arg2;
    u8 *c28 = *(u8 **)(lbl_801A8D78 + 0x868);
    u8 *c31 = *(u8 **)(lbl_801A8D78 + 0x86C);
    u8 *c29 = *(u8 **)(lbl_801A8D78 + 0x870);
    u8 *p = arg2 + 4;
    u8 *o;
    u8 *s;
    f32 sp20[3];
    f32 sp14[3];
    if ((*(u32 *)((u8 *)lbl_801AA188 + 4) & 0x18) != 0x18) {
        switch (t) {
        case 0: p += 4; break;
        case 1: p += 0x10; break;
        case 2: p += 0x14; break;
        }
        return p;
    }
    if (lbl_801AA12C[0x1E] == 0) {
        switch (t) {
        case 0: p += 4; break;
        case 1: p += 0x10; break;
        case 2: p += 0x14; break;
        }
        return p;
    }
    switch (t) {
    case 0:
        o = fn_8016BC70(0, 0, 2);
        s = (u8 *)fn_800C5B7C(*(void **)(c28 + 0x10C), *(void **)(c28 + 0x108), *(s32 *)p);
        *(f32 *)(o + 0x24) = *(f32 *)(s + 0xC);
        *(f32 *)(o + 0x28) = *(f32 *)(s + 0x1C);
        *(f32 *)(o + 0x2C) = *(f32 *)(s + 0x2C);
        fn_800C540C((f32 *)(o + 0x30), -(*(s32 *)(c31 + 0x280) + 0x8000), -((((*(s32 *)(c31 + 0x278) + (*(s32 *)(c31 + 0x190) + *(s32 *)(c31 + 0x19C))) << 16) >> 16) - 0x4000));
        p += 4;
        *(f32 *)(o + 8) = -(lbl_8020143C * (f32)*(s32 *)(c31 + 0x27C) + lbl_80201438);
        *(f32 *)(o + 8) = *(f32 *)(o + 8) * lbl_80201444;
        break;
    case 1:
        o = fn_8016BC70(0, 0, 2);
        s = (u8 *)fn_800C5B7C(*(void **)(c28 + 0x10C), *(void **)(c28 + 0x108), *(s32 *)p);
        *(f32 *)(o + 0x24) = *(f32 *)(s + 0xC);
        *(f32 *)(o + 0x28) = *(f32 *)(s + 0x1C);
        *(f32 *)(o + 0x2C) = *(f32 *)(s + 0x2C);
        c29 = *(u8 **)(*(u8 **)(*(u8 **)(c29 + 0x108) + 0x38) + 0xA8) + 0x44;
        fn_800C546C(sp20, -(*(s32 *)(p + 4) * 16 - 0x8000), *(s32 *)(p + 8) * 16 + 0x4000);
        PSMTXMultVecSR(c29, sp20, o + 0x30);
        *(f32 *)(o + 8) = -(f32)*(u32 *)(p + 0xC);
        p += 0x10;
        *(f32 *)(o + 8) = *(f32 *)(o + 8) * lbl_80201444;
        break;
    case 2: {
        s16 *tbl;
        s32 idx = *(s32 *)p;
        s32 v;
        u8 *e;
        f32 z;
        u8 *x = *(u8 **)(c29 + 0x10C);
        if (*(u32 *)x & 4) {
            tbl = *(s16 **)(x + 0x28);
        } else {
            tbl = *(s16 **)(x + 0x24);
        }
        if (idx < tbl[0]) {
            v = tbl[idx + 1];
        } else {
            v = idx;
        }
        e = *(u8 **)(*(u8 **)(c29 + 0x108) + 0x38) + v * 0xB4;
        o = fn_8016BBD8(0, 0, 2, *(s32 *)(e + 0xA8));
        z = lbl_80201470;
        *(f32 *)(o + 0x2C) = z;
        *(f32 *)(o + 0x28) = z;
        *(f32 *)(o + 0x24) = z;
        fn_800C546C((f32 *)(o + 0x30), -(*(s32 *)(p + 4) * 16 - 0x8000), *(s32 *)(p + 8) * 16 + 0x4000);
        *(f32 *)(o + 8) = -*(f32 *)(p + 0xC);
        *(f32 *)(o + 8) = *(f32 *)(o + 8) * lbl_80201444;
        *(u16 *)(o + 0x14) = (u16)*(u32 *)(p + 0x10);
        p += 0x14;
        break;
    }
    }
    return p;
}

extern f32 lbl_80201438;
extern f32 lbl_8020143C;
extern f32 lbl_80201444;
extern f32 lbl_80201448;
extern f32 lbl_80201474;
u8 *fn_800DA59C(s32 d0, s32 d1, s32 *arg0) {
    f32 sp[4];
    f32 pad[6];
    s32 t;
    u8 *a;
    u8 *b;
    s32 v;
    s32 flag;
    u8 *p;
    u8 *m;
    s32 r;
    u8 *q;
    p = (u8 *)(arg0 + 1);
    flag = 0;
    t = arg0[0];
    a = *(u8 **)(lbl_801A8D78 + 0x868);
    b = *(u8 **)(lbl_801A8D78 + 0x86C);
    if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 8)) {
        switch (t) {
        case 0: p += 0xC; break;
        case 1:
        case 2: p += 0x1C; break;
        }
        return p;
    }
    m = (u8 *)fn_800C5B7C(*(void **)(a + 0x10C), *(void **)(a + 0x108), *(s32 *)p);
    ((f32 *)(lbl_801A8D78 + 0xF60))[0] = *(f32 *)(m + 0xC);
    ((f32 *)(lbl_801A8D78 + 0xF60))[1] = *(f32 *)(m + 0x1C);
    ((f32 *)(lbl_801A8D78 + 0xF60))[2] = *(f32 *)(m + 0x2C);
    if (**(u32 **)(a + 0x10C) & 4) {
        s32 k = *(s32 *)(p + 0x10) * 16;
        r = k + ((0x8000 - k) * 2);
    } else {
        r = *(s32 *)(p + 0x10) * 16;
    }
    switch (t) {
    case 0:
        fn_800C540C((f32 *)(lbl_801A8D78 + 0xF70), -(*(s32 *)(b + 0x280) + 0x8000),
                    -((((*(s32 *)(b + 0x190) + *(s32 *)(b + 0x19C)) + *(s32 *)(b + 0x278)) << 16 >> 16) - 0x4000));
        v = *(s32 *)(b + 0x27C);
        if (lbl_801AA12C[0x1E] != 0) {
            s32 w = *(s32 *)(b + 0x7F4);
            if (w == 0xC || w == 2) flag = 1;
        }
        break;
    case 1: {
        void *mat = *(u8 **)(*(u8 **)(*(u8 **)(b + 0x108) + 0x38) + 0xA8) + 0x44;
        fn_800C546C(sp, -(*(s32 *)(p + 0xC) * 16 - 0x8000), r + 0x4000);
        PSMTXMultVecSR(mat, sp, (f32 *)(lbl_801A8D78 + 0xF70));
        v = *(s32 *)(p + 0x14);
        if (lbl_801AA12C[0x1E] != 0 && *(u32 *)(p + 0x18) == 1) flag = 1;
        break;
    }
    case 2: {
        void *mat = *(u8 **)(*(u8 **)(*(u8 **)(a + 0x108) + 0x38) + 0xA8) + 0x44;
        fn_800C546C(sp, -(*(s32 *)(p + 0xC) * 16 - 0x8000), r + 0x4000);
        PSMTXMultVecSR(mat, sp, (f32 *)(lbl_801A8D78 + 0xF70));
        v = *(s32 *)(p + 0x14);
        if (lbl_801AA12C[0x1E] != 0 && *(u32 *)(p + 0x18) == 1) flag = 1;
        break;
    }
    }
    *(s32 *)(lbl_801A8D78 + 0x54) = 0;
    *(u8 **)(lbl_801A8D78 + 0x860) = a;
    *(s32 *)(lbl_801A8D78 + 0x60) = v;
    if (*(u32 *)(p + 4) == 0) {
        *(s32 *)(lbl_801A8D78 + 0x58) = 0;
    } else {
        *(s32 *)(lbl_801A8D78 + 0x58) = 0xE;
        *(s32 *)(lbl_801A8D78 + 0x64) = *(s32 *)(p + 8);
    }
    fn_80008544(0x10, 0x800, 1);
    if (*(u32 *)((u8 *)lbl_801AA188 + 4) & 0x10) {
        if (flag == 0) {
            q = (u8 *)fn_8016BC70(0, 5, 0);
            *(f32 *)(q + 8) = -(lbl_8020143C * (f32)v + lbl_80201438);
            *(f32 *)(q + 0x24) = ((f32 *)(lbl_801A8D78 + 0xF60))[0];
            *(f32 *)(q + 0x28) = ((f32 *)(lbl_801A8D78 + 0xF60))[1];
            *(f32 *)(q + 0x2C) = ((f32 *)(lbl_801A8D78 + 0xF60))[2];
            *(f32 *)(q + 0x30) = ((f32 *)(lbl_801A8D78 + 0xF70))[0];
            *(f32 *)(q + 0x34) = ((f32 *)(lbl_801A8D78 + 0xF70))[1];
            *(f32 *)(q + 0x38) = ((f32 *)(lbl_801A8D78 + 0xF70))[2];
        } else {
            q = (u8 *)fn_8016BC70(0, 0, 2);
            *(f32 *)(q + 8) = -(lbl_80201474 + (f32)v);
            *(f32 *)(q + 8) = *(f32 *)(q + 8) * lbl_80201444;
            *(f32 *)(q + 0x24) = ((f32 *)(lbl_801A8D78 + 0xF60))[0];
            *(f32 *)(q + 0x28) = ((f32 *)(lbl_801A8D78 + 0xF60))[1];
            *(f32 *)(q + 0x2C) = ((f32 *)(lbl_801A8D78 + 0xF60))[2];
            *(f32 *)(q + 0x30) = ((f32 *)(lbl_801A8D78 + 0xF70))[0];
            *(f32 *)(q + 0x34) = ((f32 *)(lbl_801A8D78 + 0xF70))[1];
            *(f32 *)(q + 0x38) = ((f32 *)(lbl_801A8D78 + 0xF70))[2];
            q = (u8 *)fn_8016BC70(0, 0, 3);
            *(f32 *)(q + 8) = -(lbl_8020143C * (f32)v + lbl_80201438);
            *(f32 *)(q + 8) = *(f32 *)(q + 8) * lbl_80201448;
            *(f32 *)(q + 0x24) = ((f32 *)(lbl_801A8D78 + 0xF60))[0];
            *(f32 *)(q + 0x28) = ((f32 *)(lbl_801A8D78 + 0xF60))[1];
            *(f32 *)(q + 0x2C) = ((f32 *)(lbl_801A8D78 + 0xF60))[2];
            *(f32 *)(q + 0x30) = ((f32 *)(lbl_801A8D78 + 0xF70))[0];
            *(f32 *)(q + 0x34) = ((f32 *)(lbl_801A8D78 + 0xF70))[1];
            *(f32 *)(q + 0x38) = ((f32 *)(lbl_801A8D78 + 0xF70))[2];
        }
    }
    switch (t) {
    case 0: p += 0xC; break;
    case 1:
    case 2: p += 0x1C; break;
    }
    return p;
}

void *fn_800DAA08(void *unused, void *unused2, u8 *arg1) {
    extern s16 lbl_801AA188[];
    extern u8 lbl_801A8D78[];
    u8 *fn_800DB7BC(u8 *, u8 *, s32, s32, s32);
    u8 *r;
    u32 v;
    u32 w;
    s32 pad[2];
    B_DAA08 *base = *(B_DAA08 **)(lbl_801A8D78 + 0x868);
    if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 8)) {
        return arg1 + 0x38;
    }
    r = fn_800DB7BC((u8 *)0, base->e[*(s32 *)arg1].p + 0x44, *(s32 *)(arg1 + 4), *(s32 *)(arg1 + 8), *(s32 *)(arg1 + 0xC));
    if (r != NULL) {
        *(f32 *)(r + 0x38) = *(f32 *)(arg1 + 0x10);
        *(f32 *)(r + 0x3C) = *(f32 *)(arg1 + 0x14);
        *(f32 *)(r + 0x40) = *(f32 *)(arg1 + 0x18);
        v = *(u32 *)(arg1 + 0x1C);
        r[0x4C] = v >> 24;
        r[0x4D] = (v >> 16) & 0xFF;
        r[0x4E] = (v >> 8) & 0xFF;
        r[0x4F] = v & 0xFF;
        w = *(u32 *)(arg1 + 0x20);
        r[0x50] = w >> 24;
        r[0x51] = (w >> 16) & 0xFF;
        r[0x52] = (w >> 8) & 0xFF;
        r[0x53] = w & 0xFF;
        *(f32 *)(r + 0x68) = *(f32 *)(arg1 + 0x24);
        *(f32 *)(r + 0x6C) = *(f32 *)(arg1 + 0x28);
        *(s16 *)(r + 0x5C) = *(s32 *)(arg1 + 0x2C);
        *(s16 *)(r + 0x5E) = *(s32 *)(arg1 + 0x30);
        *(s32 *)(r + 0x74) = *(s32 *)(arg1 + 0x34);
    }
    return arg1 + 0x38;
}

s32 *fn_800DAB18(s32 a, u8 *arg1, s32 *arg2) {
    extern s32 fn_800C5B7C(void *, void *, s32);
    u8 *p = *(u8 **)(arg1 + 0x38);
    *(s32 *)(lbl_801A8D78 + 0x864) = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    *(s32 *)(lbl_801A8D78 + 0x868) = fn_800C5B7C(*(void **)(p + 0x10C), *(void **)(p + 0x108), arg2[1]);
    *(s32 *)(lbl_801A8D78 + 0x60) = arg2[0];
    *(s32 *)(lbl_801A8D78 + 0x64) = arg2[1];
    fn_80008544(0x10, 0x800, 1);
    return arg2 + 2;
}

/* Moves p past the arguments of an effect generator command. */
#define SKIP_GENERATOR_ARGS(p, type) \
    switch (type) { \
    case 0: \
    case 2: \
    case 3: \
    case 5: \
    case 6: \
    case 8: \
        p += 7; \
        break; \
    case 1: \
    case 4: \
    case 7: \
        p += 10; \
        break; \
    case 9: \
        p += 8; \
        break; \
    case 10: \
        p += 11; \
        break; \
    case 11: \
        p += 8; \
        break; \
    case 12: \
        p += 8; \
        break; \
    case 13: \
        p += 11; \
        break; \
    case 14: \
        p += 8; \
        break; \
    }

/* Skips the arguments of an effect generator command. */
static inline u32 *skipGeneratorArgs(u32 *p, s32 type) {
    switch (type) {
    case 0:
    case 2:
    case 3:
    case 5:
    case 6:
    case 8:
        p += 7;
        break;
    case 1:
    case 4:
    case 7:
        p += 10;
        break;
    case 9:
        p += 8;
        break;
    case 10:
        p += 11;
        break;
    case 11:
        p += 8;
        break;
    case 12:
        p += 8;
        break;
    case 13:
        p += 11;
        break;
    case 14:
        p += 8;
        break;
    }
    return p;
}

u32 *fn_800DABA8(int unused, u8 *obj, u32 *args) {
    extern s32 fn_800C5BC4(void *, void *, s32);
    extern u8 *fn_8016BC70(s32, s32, s32);
    extern u8 *fn_8016BBD8(s32, s32, s32, s32);
    extern u8 *psAddGeneratorAppSRT_begin(u8 *, s32);
    extern void psSetUserFunc(u8 *, u32);
    extern void PSMTXMultVecSR(u8 *, f32 *, f32 *);
    extern u32 lbl_8019A858[];
    u8 *mtx;
    s32 n;
    u8 *appGen;
    s32 type = args[0];
    s32 sub = args[2];
    u8 *gen;
    u8 *srt;
    u32 *p = args + 1;
    s32 event;
    if ((*(u32 *)((u8 *)lbl_801AA188 + 4) & 0x18) != 0x18) {
        SKIP_GENERATOR_ARGS(p, type);
        return p;
    }
    mtx = (u8 *)fn_800C5B7C(*(void **)(obj + 0x10C), *(void **)(obj + 0x108), p[0]);
    switch (type) {
    case 0:
    case 1:
    case 3:
    case 4:
    case 6:
    case 7:
    case 9:
    case 10:
    case 12:
    case 13:
        if (sub == 1) {
            gen = fn_8016BBD8(0, p[2], p[3], fn_800C5BC4(*(void **)(obj + 0x10C), *(void **)(obj + 0x108), p[0]));
        } else {
            gen = fn_8016BC70(0, p[2], p[3]);
            *(f32 *)(gen + 0x24) = *(f32 *)(mtx + 0xC);
            *(f32 *)(gen + 0x28) = *(f32 *)(mtx + 0x1C);
            *(f32 *)(gen + 0x2C) = *(f32 *)(mtx + 0x2C);
        }
        if (sub == 3) {
            *(f32 *)(gen + 0x28) = *(f32 *)(obj + 0x154);
        }
        if (p[4] != 0) {
            *(u16 *)(gen + 0x14) = p[4];
        }
        if (0.0f != *(f32 *)&p[5]) {
            *(f32 *)(gen + 8) = *(f32 *)&p[5];
        }
        if (0.0f != *(f32 *)&p[6]) {
            *(f32 *)(gen + 0x44) = *(f32 *)&p[6];
        }
        if (type % 3 == 1) {
            f32 dir[3];
            u8 *m = (u8 *)fn_800C5B7C(*(void **)(obj + 0x10C), *(void **)(obj + 0x108), p[7]);
            fn_800C546C(dir, -((s32)p[8] * 16 - 0x8000), (s32)p[9] * 16 + 0x4000);
            PSMTXMultVecSR(m, dir, (f32 *)(gen + 0x30));
        }
        if (type >= 9) {
            if (type < 12) {
                u8 *cmd;
                switch (type) {
                case 9:
                    n = 7;
                    break;
                case 10:
                    n = 10;
                    break;
                case 11:
                    n = 7;
                    break;
                }
                cmd = *(u8 **)(gen + 0x20);
                cmd[0] = 0xE1;
                cmd[1] = p[n];
            } else {
                switch (type) {
                case 12:
                    n = 7;
                    break;
                case 13:
                    n = 10;
                    break;
                case 14:
                    n = 7;
                    break;
                }
                psSetUserFunc(gen, lbl_8019A858[p[n]]);
            }
        }
        n = 0;
        switch (type) {
        case 0:
        case 1:
        case 9:
        case 10:
        case 12:
        case 13:
            if (sub == 2) {
                *(u8 **)(lbl_801A8D78 + 0x864) = gen;
                *(s32 *)(lbl_801A8D78 + 0x60) = p[0];
                *(s32 *)(lbl_801A8D78 + 0x64) = sub;
                fn_80008544(0x10, 0x800, 1);
            }
            break;
        case 6:
        case 7:
            n = 4;
        case 3:
        case 4:
            event = n;
            event += sub;
            *(u16 *)(gen + 0x14) = 0;
            *(u8 **)(lbl_801A8D78 + 0x864) = gen;
            *(s32 *)(lbl_801A8D78 + 0x60) = p[0];
            *(s32 *)(lbl_801A8D78 + 0x64) = event + 4;
            *(s32 *)(lbl_801A8D78 + 0x68) = p[4];
            fn_80008544(0x10, 0x800, 1);
            break;
        }
        break;
    case 2:
    case 5:
    case 8:
    case 11:
    case 14:
        appGen = fn_8016BC70(0, p[2], p[3]);
        switch (sub) {
        case 0:
            srt = psAddGeneratorAppSRT_begin(appGen, 1);
            break;
        case 1:
            srt = psAddGeneratorAppSRT_begin(appGen, 0);
            break;
        case 2:
            srt = psAddGeneratorAppSRT_begin(appGen, 0);
            break;
        case 3:
            srt = psAddGeneratorAppSRT_begin(appGen, 1);
            break;
        }
        *(f32 *)(srt + 8) = *(f32 *)(mtx + 0xC);
        *(f32 *)(srt + 0xC) = *(f32 *)(mtx + 0x1C);
        *(f32 *)(srt + 0x10) = *(f32 *)(mtx + 0x2C);
        if (sub == 3) {
            *(f32 *)(srt + 0xC) = *(f32 *)(obj + 0x154);
        }
        if (p[4] != 0) {
            *(u16 *)(appGen + 0x14) = p[4];
        }
        if (0.0f != *(f32 *)&p[5]) {
            *(f32 *)(appGen + 8) = *(f32 *)&p[5];
        }
        if (0.0f != *(f32 *)&p[6]) {
            f32 scale = *(f32 *)&p[6];
            *(f32 *)(srt + 0x24) *= scale;
            *(f32 *)(srt + 0x28) *= scale;
            *(f32 *)(srt + 0x2C) *= scale;
        }
        n = 0;
        switch (type) {
        case 2:
        case 11:
        case 14:
            if (sub == 1 || sub == 2) {
                *(u8 **)(lbl_801A8D78 + 0x864) = appGen;
                *(u8 **)(lbl_801A8D78 + 0x868) = srt;
                *(u8 **)(lbl_801A8D78 + 0x86C) = mtx;
                *(s32 *)(lbl_801A8D78 + 0x60) = p[0];
                *(s32 *)(lbl_801A8D78 + 0x64) = sub;
                fn_80008544(0x10, 0x800, 1);
            }
            break;
        case 8:
            n = 4;
        case 5:
            event = n;
            event += sub;
            *(u16 *)(appGen + 0x14) = 0;
            *(u8 **)(lbl_801A8D78 + 0x864) = appGen;
            *(u8 **)(lbl_801A8D78 + 0x868) = srt;
            *(u8 **)(lbl_801A8D78 + 0x86C) = mtx;
            *(s32 *)(lbl_801A8D78 + 0x60) = p[0];
            *(s32 *)(lbl_801A8D78 + 0x64) = event + 4;
            *(s32 *)(lbl_801A8D78 + 0x68) = p[4];
            fn_80008544(0x10, 0x800, 1);
            break;
        }
        break;
    }
    SKIP_GENERATOR_ARGS(p, type);
    return p;
}

s32 *fn_800DB118(s32 a, u8 *arg1, s32 *arg2) {
    extern s32 fn_800C5B7C(void *, void *, s32);
    extern void PSMTXMultVecSR(s32, f32 *, void *);
    s32 y;
    s32 r31;
    f32 sp[3];
    r31 = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[1]);
    if (**(u32 **)(arg1 + 0x10C) & 4) {
        s32 t = arg2[3] * 16;
        y = t + (0x8000 - t) * 2;
    } else {
        y = arg2[3] * 16;
    }
    fn_800C546C(sp, -(arg2[2] * 16 - 0x8000), y + 0x4000);
    PSMTXMultVecSR(r31, sp, lbl_801A8D78 + 0xF60);
    *(s32 *)(lbl_801A8D78 + 0x864) = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    *(s32 *)(lbl_801A8D78 + 0x60) = arg2[0];
    *(f32 *)(lbl_801A8D78 + 0x460) = *(f32 *)&arg2[4];
    fn_80008544(0x10, 0x800, 1);
    return arg2 + 5;
}

s32 *fn_800DB214(s32 a, u8 *arg1, s32 *arg2) {
    extern s32 fn_800C5B7C(void *, void *, s32);
    *(s32 *)(lbl_801A8D78 + 0x864) = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    *(s32 *)(lbl_801A8D78 + 0x60) = arg2[0];
    *(s32 *)(lbl_801A8D78 + 0x64) = arg2[1];
    *(s32 *)(lbl_801A8D78 + 0x68) = arg2[2];
    *(s32 *)(lbl_801A8D78 + 0x6C) = arg2[3];
    *(s32 *)(lbl_801A8D78 + 0x70) = arg2[4];
    *(f32 *)(lbl_801A8D78 + 0x464) = *(f32 *)&arg2[1];
    *(f32 *)(lbl_801A8D78 + 0x468) = *(f32 *)&arg2[2];
    *(f32 *)(lbl_801A8D78 + 0x46C) = *(f32 *)&arg2[3];
    *(f32 *)(lbl_801A8D78 + 0x470) = *(f32 *)&arg2[4];
    fn_80008544(0x10, 0x800, 1);
    return arg2 + 5;
}

void *fn_800E2374(char *, s32, s32, s32);
void *fn_800DB2B4(void *unused, char *arg0, s32 *arg1) {
    s32 kind = arg1[0];
    s32 *p = arg1 + 1;
    u8 *r;

    if ((*(u32 *)((u8 *)lbl_801AA188 + 4) & 0x18) != 0x18) {
        switch (kind) {
        case 0: p = (s32 *)((u8 *)p + 0x20); break;
        case 1: p = (s32 *)((u8 *)p + 0x2C); break;
        }
        return p;
    }
    r = fn_800E2374(arg0, 0, p[2], p[3]);
    if (r != NULL) {
        *(s32 *)(r + 0x14) = fn_800C5B7C(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), p[0]);
        switch (p[1]) {
        case 0: *(s32 *)r = 0x10008; break;
        case 1: *(s32 *)r = 0x20008; break;
        }
        *(s32 *)(r + 0x48) = 5;
        *(s16 *)(r + 0x56) = p[4];
        *(s16 *)(r + 0x58) = p[5];
        *(s16 *)(r + 0x5A) = p[6];
        *(f32 *)(r + 0x4C) = *(f32 *)&p[7];
        if ((u32)kind == 1) {
            *(f32 *)(r + 0x18) = *(f32 *)&p[8];
            *(f32 *)(r + 0x1C) = *(f32 *)&p[9];
            *(f32 *)(r + 0x20) = *(f32 *)&p[10];
        }
    }
    switch (kind) {
    case 0: p = (s32 *)((u8 *)p + 0x20); break;
    case 1: p = (s32 *)((u8 *)p + 0x2C); break;
    }
    return p;
}

s32 *fn_800DB424(s32 a, u8 *arg1, s32 *arg2) {
    extern s32 fn_800C5B7C(void *, void *, s32);
    *(s32 *)(lbl_801A8D78 + 0x864) = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    *(s32 *)(lbl_801A8D78 + 0x60) = arg2[0];
    *(s32 *)(lbl_801A8D78 + 0x64) = arg2[1];
    *(s32 *)(lbl_801A8D78 + 0x68) = arg2[2];
    *(s32 *)(lbl_801A8D78 + 0x6C) = arg2[3];
    *(f32 *)(lbl_801A8D78 + 0x464) = *(f32 *)&arg2[1];
    *(f32 *)(lbl_801A8D78 + 0x468) = *(f32 *)&arg2[2];
    *(f32 *)(lbl_801A8D78 + 0x46C) = *(f32 *)&arg2[3];
    *(f32 *)(lbl_801A8D78 + 0xF60) = *(f32 *)&arg2[4];
    *(f32 *)(lbl_801A8D78 + 0xF64) = *(f32 *)&arg2[5];
    *(f32 *)(lbl_801A8D78 + 0xF68) = *(f32 *)&arg2[6];
    fn_80008544(0x10, 0x800, 1);
    return arg2 + 7;
}

s32 *fn_800DB4CC(s32 a, u8 *arg1, s32 *arg2) {
    extern s32 fn_800C5B7C(void *, void *, s32);
    extern void PSMTXMultVecSR(s32, f32 *, void *);
    s32 y;
    s32 r31;
    f32 sp[3];
    r31 = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[1]);
    if (**(u32 **)(arg1 + 0x10C) & 4) {
        s32 t = arg2[3] * 16;
        y = t + (0x8000 - t) * 2;
    } else {
        y = arg2[3] * 16;
    }
    fn_800C546C(sp, -(arg2[2] * 16 - 0x8000), y + 0x4000);
    PSMTXMultVecSR(r31, sp, lbl_801A8D78 + 0xF60);
    *(s32 *)(lbl_801A8D78 + 0x864) = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    *(s32 *)(lbl_801A8D78 + 0x60) = arg2[0];
    *(s32 *)(lbl_801A8D78 + 0x64) = arg2[4];
    *(s32 *)(lbl_801A8D78 + 0x68) = arg2[5];
    *(s32 *)(lbl_801A8D78 + 0x6C) = arg2[6];
    *(f32 *)(lbl_801A8D78 + 0x464) = *(f32 *)&arg2[4];
    *(f32 *)(lbl_801A8D78 + 0x468) = *(f32 *)&arg2[5];
    *(f32 *)(lbl_801A8D78 + 0x46C) = *(f32 *)&arg2[6];
    fn_80008544(0x10, 0x800, 1);
    return arg2 + 7;
}

char *fn_800DB5F0(s32 a0, s32 a1, s32 *arg2) {
    typedef struct { char pad[0xA8]; char *f; char pad2[0x8]; } Ent;
    s32 pad[2];
    s32 *start = arg2;
    char *p = (char *)lbl_801A8D78;
    char *g = *(char **)(p + 0x870);
    char *r6 = *(char **)(p + 0x868);
    char *r7 = *(char **)(p + 0x86C);
    Ent *arr = *(Ent **)(g + 0x38);
    char *t = arr[arg2[0]].f + 0x44;
    *(char **)(p + 0x864) = t;
    *(s32 *)(p + 0x60) = arg2[0];
    *(s32 *)(p + 0x64) = arg2[1];
    *(s32 *)(p + 0x68) = arg2[2];
    *(f32 *)(p + 0x464) = ((f32 *)arg2)[1];
    *(f32 *)(p + 0x468) = ((f32 *)arg2)[2];
    *(f32 *)(p + 0xF60) = *(f32 *)(t + 0xC);
    *(f32 *)(p + 0xF64) = *(f32 *)(t + 0x1C);
    *(f32 *)(p + 0xF68) = *(f32 *)(t + 0x2C);
    if (r6 == 0) {
        *(s32 *)(p + 0x54) = 0;
    } else {
        *(s32 *)(p + 0x54) = *(s32 *)(r6 + 0x14) + 1;
    }
    *(u32 *)((char *)lbl_801A8D78 + 0x58) = (u32)start[-1] >> 16;
    *(char **)((char *)lbl_801A8D78 + 0x860) = r7;
    fn_80008544(0x10, 0x800, 1);
    return (char *)(start + 3);
}

char *fn_800DB6D4(s32 a0, s32 a1, char *arg2) {
    extern char *fn_800C5B7C(void *, void *, s32);
    char *p;
    char *r30;
    char *r29;
    s32 r28;
    char *t;
    p = (char *)lbl_801A8D78;
    r29 = *(char **)(p + 0x86C);
    r28 = *(s32 *)(p + 0x870);
    r30 = *(char **)(p + 0x868);
    t = fn_800C5B7C(*(void **)(r29 + 0x10C), *(void **)(r29 + 0x108), r28);
    *(char **)(p + 0x864) = t;
    *(s32 *)(p + 0x60) = r28;
    *(s32 *)(p + 0x64) = *(s32 *)(arg2 + 0);
    *(s32 *)(p + 0x68) = *(s32 *)(arg2 + 4);
    *(s32 *)(p + 0x6C) = *(s32 *)(arg2 + 8);
    *(f32 *)(p + 0x464) = *(f32 *)(arg2 + 0);
    *(f32 *)(p + 0x468) = *(f32 *)(arg2 + 4);
    *(f32 *)(p + 0x46C) = *(f32 *)(arg2 + 8);
    *(f32 *)(p + 0xF60) = *(f32 *)(t + 0xC);
    *(f32 *)(p + 0xF64) = *(f32 *)(t + 0x1C);
    *(f32 *)(p + 0xF68) = *(f32 *)(t + 0x2C);
    if (r30 == 0) {
        *(s32 *)(p + 0x54) = 0;
    } else {
        *(s32 *)(p + 0x54) = *(s32 *)(r30 + 0x14) + 1;
    }
    *(u32 *)((char *)lbl_801A8D78 + 0x58) = *(u32 *)(arg2 - 4) >> 16;
    *(char **)((char *)lbl_801A8D78 + 0x860) = r29;
    fn_80008544(0x10, 0x800, 1);
    return arg2 + 0xC;
}
