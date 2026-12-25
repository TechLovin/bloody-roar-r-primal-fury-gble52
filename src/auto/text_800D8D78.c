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
extern s32 txgLoad(s32, s32);
extern f32 *lbl_801FF46C;
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
extern f32 *lbl_801FF46C;
extern f32 *lbl_801FF46C;
extern s16 lbl_801AA188[];
s32 taskSendList(s32 arg0, s32 arg1, s32 arg2);
s32 txgLoad(s32 arg0, s32 arg1);
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA188[];
extern u32 HSD_Rand();
extern u32 HSD_Rand();
extern s32 txgLoad(s32, s32);
extern s32 DTKQueueTrack(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
void vecFromPolar(f32 *out, s32 x, s32 y);
void vecFromPolarX(f32 *out, s32 x, s32 y);
s32 modelGetMappedJointMtx(void *arg0, F7Src *arg1, s32 arg2);
extern void (*lbl_8019AF10[])(s32, s32, s32);

typedef struct EffVec {
    f32 x, y, z, w;
} EffVec;

/* effect parameters at lbl_801A8D78, read by taskSendList's generators */
typedef struct EffParams {
    u8 pad0[0x60];
    s32 i[256];
    f32 f[256];
    void *p[448];
    EffVec v[2];
} EffParams;

typedef struct EffFlags {
    s32 unk0;
    u32 flags;
} EffFlags;

static inline f32 *getJointMtx(F7Src *src, s32 joint) {
    return (f32 *)(src->recs[joint].p + 0x44);
}

/* the arguments' opcode word is in front of them */
static inline void startEffect(s32 *args, void *obj) {
    *(u32 *)(lbl_801A8D78 + 0x58) = (u32)args[-1] >> 16;
    *(void **)(lbl_801A8D78 + 0x860) = obj;
    taskSendList(0x10, 0x800, 1);
}

static inline void setVector(f32 *dst, f32 *x, f32 *y, f32 *z) {
    dst[0] = *x;
    dst[1] = *y;
    dst[2] = *z;
}

u8 *fxSendPosDir(u8 *unused, u8 *a, u8 *b) {
    extern u8 *psStartGenerator(s32, s32, s32);
    f32 *y;
    f32 *z;
    f32 *dir;
    f32 *dirY;
    f32 *dirZ;
    f32 *pos;
    f32 *t;
    u8 *o;
    if (!(((EffFlags *)lbl_801AA188)->flags & 8)) {
        return b + 0xC;
    }
    t = (f32 *)modelGetMappedJointMtx(*(void **)(a + 0x10C), *(void **)(a + 0x108), *(s32 *)b);
    ((EffParams *)lbl_801A8D78)->v[0].x = t[3];
    pos = &((EffParams *)lbl_801A8D78)->v[0].x;
    *(y = &pos[1]) = t[7];
    *(z = &pos[2]) = t[11];
    dir = &((EffParams *)lbl_801A8D78)->v[1].x;
    vecFromPolar(dir, -(*(s32 *)(a + 0x280) + 0x8000),
                -((((*(s32 *)(a + 0x190) + *(s32 *)(a + 0x19C) + *(s32 *)(a + 0x278)) << 16) >> 16) - 0x4000));
    ((EffParams *)lbl_801A8D78)->i[0] = *(s32 *)(b + 4);
    ((EffParams *)lbl_801A8D78)->i[1] = *(s32 *)(b + 8);
    ((EffParams *)lbl_801A8D78)->f[0] = -(1.5f * (f32)*(u32 *)(b + 4) + 10.0f);
    taskSendList(0x10, 0x800, 1);
    if (((EffFlags *)lbl_801AA188)->flags & 0x10) {
        s32 st;
        if (lbl_801AA12C[0x1E] != 0 && ((st = *(s32 *)(a + 0x7F4)) == 0xC || st == 2)) {
            o = psStartGenerator(0, 0, 2);
            dirY = &dir[1];
            dirZ = &dir[2];
            *(f32 *)(o + 8) = ((EffParams *)lbl_801A8D78)->f[0] / 2.0f;
            *(f32 *)(o + 8) *= 1.8f;
            setVector((f32 *)(o + 0x24), pos, y, z);
            setVector((f32 *)(o + 0x30), dir, dirY, dirZ);
            o = psStartGenerator(0, 0, 3);
            *(f32 *)(o + 8) = ((EffParams *)lbl_801A8D78)->f[0];
            *(f32 *)(o + 8) *= 1.2f;
            setVector((f32 *)(o + 0x24), pos, y, z);
            setVector((f32 *)(o + 0x30), dir, dirY, dirZ);
        } else {
            o = psStartGenerator(0, 5, 0);
            *(f32 *)(o + 8) = ((EffParams *)lbl_801A8D78)->f[0];
            setVector((f32 *)(o + 0x24), pos, y, z);
            setVector((f32 *)(o + 0x30), dir, &dir[1], &dir[2]);
        }
    }
    return b + 0xC;
}

s32 *fxSendValues(s32 a, u8 *arg1, s32 *arg2) {
    *(s32 *)(lbl_801A8D78 + 0x60) = arg2[0];
    *(s32 *)(lbl_801A8D78 + 0x64) = arg2[1];
    *(s32 *)(lbl_801A8D78 + 0x68) = arg2[2];
    *(f32 *)(lbl_801A8D78 + 0x460) = *(f32 *)&arg2[0];
    *(f32 *)(lbl_801A8D78 + 0x464) = *(f32 *)&arg2[1];
    *(f32 *)(lbl_801A8D78 + 0x468) = *(f32 *)&arg2[2];
    taskSendList(0x10, 0x800, 1);
    return arg2 + 3;
}

s32 *fxSendJointValues(s32 a, u8 *arg1, s32 *arg2) {
    extern s32 modelGetMappedJointMtx(void *, void *, s32);
    *(s32 *)(lbl_801A8D78 + 0x864) = modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    *(s32 *)(lbl_801A8D78 + 0x60) = arg2[0];
    *(s32 *)(lbl_801A8D78 + 0x64) = arg2[1];
    *(s32 *)(lbl_801A8D78 + 0x68) = arg2[2];
    *(f32 *)(lbl_801A8D78 + 0x460) = *(f32 *)&arg2[1];
    *(f32 *)(lbl_801A8D78 + 0x464) = *(f32 *)&arg2[2];
    taskSendList(0x10, 0x800, 1);
    return arg2 + 3;
}

s32 *fxSendJointVec(s32 a, u8 *arg1, s32 *arg2) {
    extern s32 modelGetMappedJointMtx(void *, void *, s32);
    *(s32 *)(lbl_801A8D78 + 0x864) = modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    *(s32 *)(lbl_801A8D78 + 0x60) = arg2[0];
    *(s32 *)(lbl_801A8D78 + 0x64) = arg2[1];
    *(f32 *)(lbl_801A8D78 + 0x464) = *(f32 *)&arg2[1];
    *(f32 *)(lbl_801A8D78 + 0xF60) = *(f32 *)&arg2[2];
    *(f32 *)(lbl_801A8D78 + 0xF64) = *(f32 *)&arg2[3];
    *(f32 *)(lbl_801A8D78 + 0xF68) = *(f32 *)&arg2[4];
    taskSendList(0x10, 0x800, 1);
    return arg2 + 5;
}

s32 *fxSendJointNumber(s32 a, u8 *arg1, s32 *arg2) {
    extern s32 modelGetMappedJointMtx(void *, void *, s32);
    *(s32 *)(lbl_801A8D78 + 0x864) = modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    *(s32 *)(lbl_801A8D78 + 0x60) = arg2[1];
    *(f32 *)(lbl_801A8D78 + 0x460) = *(f32 *)&arg2[2];
    taskSendList(0x10, 0x800, 1);
    return arg2 + 3;
}

extern void vecFromPolarX(f32 *, s32, s32);
u8 *fxSendJointAlpha(void *arg0, u8 *arg1, u8 *arg2) {
    u8 *g;
    s32 t;
    f32 sp[2];
    *(s32 *)(lbl_801A8D78 + 0x864) = modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), *(s32 *)arg2);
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
        s32 r = modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), *(s32 *)(arg2 + 0x18));
        vecFromPolarX(sp, -(*(s32 *)(arg2 + 0x1C) * 16 - 0x8000), *(s32 *)(arg2 + 0x20) * 16 + 0x4000);
        PSMTXMultVecSR(r, sp, g + 0xF60);
        arg2 += 0x24;
        break;
    }
    }
    taskSendList(0x10, 0x800, 1);
    return arg2;
}

extern s16 *lbl_8019B474[];
extern E59AC *fxSparkCreate(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
u8 *fxStartSpark(s32 unused, s32 *arg0, s32 *arg1) {
    s32 kind = arg1[0];
    u8 *tb = (u8 *)lbl_8019AF10;
    s32 h;
    s16 *s;
    u8 *p = (u8 *)arg1;
    u8 *r;
    if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 8)) {
        p += 4;
        switch (kind) {
        case 0: p += 0x28; break;
        case 1: p += 0x28; break;
        case 2: p += 0x34; break;
        case 3: p += 0x28; break;
        }
        return p;
    }
    p += 4;
    h = txgLoad((s32)(tb + 0xD4), 0);
    {
        s32 idx = *(s32 *)p;
        if (idx >= 100) {
            idx -= 100;
        }
        s = lbl_8019B474[idx];
    }
    for (;;) {
        r = (u8 *)fxSparkCreate(arg0, h, *s, *(s32 *)(p + 8), *(s32 *)(p + 0xC));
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

void *fxStartTrail(void *unused, u8 *arg0, u8 *arg1) {
    extern s16 lbl_801AA188[];
    s32 modelGetMappedJointMtx(void *, void *, s32);
    u8 *fxTrailCreate(u8 *, s32, s32, s32, s32);
    u8 *r;
    if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 8)) {
        return arg1 + 0x38;
    }
    r = fxTrailCreate(arg0, modelGetMappedJointMtx(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), *(s32 *)arg1), *(s32 *)(arg1 + 4), *(s32 *)(arg1 + 8), *(s32 *)(arg1 + 0xC));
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

extern void *fxFlareCreate();
void *fxStartFlare(void *arg0, s32 arg1, void *arg2) {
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
    r = txgLoad((s32)p, 0);
    while (1) {
        s32 v = *p;
        if (!(v & 0xFF000000) || !(v & 0xFF0000) || !(v & 0xFF00) || !(v & 0xFF)) {
            break;
        }
        p++;
    }
    o = fxFlareCreate(r, p[1], p[2]);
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

extern void *fxTrailMultiCreate(void *, s32, s32, s32, s32, s32);
/* effect made of several parts (created by fxTrailMultiCreate) and its description in the data */
typedef struct EffPartDef {
    s32 joint;
    f32 pos[3];
    u8 color[4];
} EffPartDef;
typedef struct EffPartsDef {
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
    EffPartDef parts[1];
} EffPartsDef;
typedef struct EffPart {
    u8 unk0[4];
    s32 mtx;
    f32 pos[3];
    u8 unk14[0x1C];
    u8 color[4];
} EffPart;
typedef struct EffParts {
    u8 unk0[0x14];
    EffPart *parts;
    s16 count;
    u8 unk1A[0xA];
    s16 unk24;
    s16 unk26;
    s32 unk28;
    f32 unk2C;
    u8 unk30[4];
    s32 unk34;
} EffParts;

static inline void initEffPart(EffPart *part, EffPartDef *def) {
    int j;
    for (j = 0; j < 3; j++) {
        part->pos[j] = def->pos[j];
    }
    for (j = 0; j < 4; j++) {
        part->color[j] = def->color[j];
    }
}

u8 *fxStartTrailMulti(u8 *arg0, u8 *arg1, s32 *arg2) {
    EffPartsDef *q;
    EffPart *e;
    EffPartDef *s;
    EffParts *r;
    int i;

    if (!(((EffFlags *)lbl_801AA188)->flags & 8)) {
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
    switch (*arg2++) {
    case 0:
        q = (EffPartsDef *)(*(u8 **)(*(u8 **)(arg0 + 0x10) + 0x5C) + arg2[0]);
        r = fxTrailMultiCreate(arg1, q->unk0, q->unk4, q->unk8, q->unkC, q->unk10);
        if (r != NULL) {
            r->unk2C = q->unk14;
            r->unk24 = q->unk18;
            r->unk26 = q->unk1C;
            r->unk34 = q->unk20;
            r->unk28 = q->unk24;
            for (i = 0, s = q->parts; i < r->count; i++) {
                e = &r->parts[i];
                e->mtx = modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), q->parts[i].joint);
                initEffPart(e, &s[i]);
            }
        }
        arg2++;
        break;
    case 1:
        if (**(u32 **)(arg1 + 0x10C) & 4) {
            q = (EffPartsDef *)(*(u8 **)(*(u8 **)(arg0 + 0x10) + 0x5C) + arg2[1]);
        } else {
            q = (EffPartsDef *)(*(u8 **)(*(u8 **)(arg0 + 0x10) + 0x5C) + arg2[0]);
        }
        r = fxTrailMultiCreate(arg1, q->unk0, q->unk4, q->unk8, q->unkC, q->unk10);
        if (r != NULL) {
            r->unk2C = q->unk14;
            r->unk24 = q->unk18;
            r->unk26 = q->unk1C;
            r->unk34 = q->unk20;
            r->unk28 = q->unk24;
            for (i = 0, s = q->parts; i < r->count; i++) {
                e = &r->parts[i];
                e->mtx = *(s32 *)(*(u8 **)(*(u8 **)(arg1 + 0x108) + 0x38) + s[i].joint * 0xB4 + 0xA8) + 0x44;
                initEffPart(e, &s[i]);
            }
        }
        arg2 += 2;
        break;
    case 2:
        q = (EffPartsDef *)(*(u8 **)(*(u8 **)(arg0 + 0x10) + 0x5C) + arg2[0]);
        r = fxTrailMultiCreate(arg1, q->unk0, q->unk4, q->unk8, q->unkC, q->unk10);
        if (r != NULL) {
            r->unk2C = q->unk14;
            r->unk24 = arg2[1];
            r->unk26 = arg2[2];
            r->unk34 = arg2[3];
            r->unk28 = q->unk24;
            for (i = 0, s = q->parts; i < r->count; i++) {
                e = &r->parts[i];
                e->mtx = modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), q->parts[i].joint);
                initEffPart(e, &s[i]);
            }
        }
        arg2 += 4;
        break;
    }
    return (u8 *)arg2;
}
extern E4388 *fxBoltCreate(s32, s32 *, s32, u32, u32);
/* effect object as set up by fxStartBolts */
typedef struct EffObj {
    u8 pad0[0x14];
    s32 unk14;
    f32 unk18;
    f32 unk1C;
    u8 pad20[0xC];
    s16 unk2C;
    s32 unk30;
    f32 unk34;
    f32 unk38;
    f32 unk3C;
    u8 pad40[0x20];
    f32 pos[3];
    f32 dir[3];
    s32 unk78;
    s32 unk7C;
    f32 unk80;
    s16 unk84;
    s16 unk86;
    s16 unk88;
    s16 unk8A;
    s16 unk8C;
} EffObj;

/* Translation column of a 3x4 matrix. */
static inline void mtxGetPos(f32 *m, EffVec *out) {
    out->x = m[3];
    out->y = m[7];
    out->z = m[11];
}

/* Sine table index of a 16-bit angle, rounded to the nearest entry. */
static inline s32 angleToIndex(s32 angle) {
    return (angle + 2) >> 2;
}

static inline void vecCopy(EffVec *in, EffVec *out) {
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

s32 *fxStartBolt(s32 unused, u8 *arg0, s32 *arg1) {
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
    a = txgLoad((s32)(tbl + 0xD4), 0);
    b = modelGetMappedJointMtx(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), p[0]);
    {
        s32 c = modelGetMappedJointMtx(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), p[1]);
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
        r = (s32)fxBoltCreate(r, (s32 *)arg0, a, b, c);
    }
    if (r != 0) {
        u8 *e = (u8 *)r;
        u8 *q;
        switch (kind) {
        case 1:
            *(s16 *)(e + 0x2A) = p[0x11];
        case 0:
            vecFromPolarX((f32 *)(e + 0x54), -(p[2] * 16 - 0x8000), d + 0x4000);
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

s32 *fxStartBolts(s32 unused, u8 *arg0, s32 *arg1) {
    EffObj *e;
    f32 *b;
    u8 *tbl = (u8 *)lbl_8019AF10;
    u32 n;
    s32 *q;
    s32 kind = arg1[0];
    s32 r;
    s32 a;
    s32 step;
    u32 i;
    s32 *p = arg1 + 1;
    if (!(((EffFlags *)lbl_801AA188)->flags & 8)) {
        switch (kind) {
        case 0: p += 0x11; break;
        case 1: p += 0x11; break;
        }
        return p;
    }
    a = txgLoad((s32)(tbl + 0xD4), 0);
    b = (f32 *)modelGetMappedJointMtx(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), p[0]);
    switch (kind) {
    case 0:
    case 1:
        r = 0x480001;
        break;
    }
    n = p[1];
    step = 0x10000 / n;
    for (i = 0; i < n; i++) {
        e = (EffObj *)fxBoltCreate(r, (s32 *)arg0, a, 0, 0);
        if (e == NULL) break;
        q = p;
        switch (kind) {
        case 0:
        case 1: {
            f32 v[3];
            f32 s;
            s32 ang = i * step;
            s32 idx;
            mtxGetPos(b, (EffVec *)v);
            s = ((f32 *)p)[3] + (((f32 *)p)[4] - ((f32 *)p)[3]) * (f32)(s32)HSD_Rand() / 65536.0f;
            idx = angleToIndex(ang);
            v[0] += s * lbl_801FF46C[(idx + 0x1000) & 0x3FFF];
            v[1] = *(f32 *)(arg0 + 0x154);
            v[2] += s * lbl_801FF46C[idx & 0x3FFF];
            vecCopy((EffVec *)v, (EffVec *)e->pos);
            vecFromPolar(e->dir, 182.04445f * ((f32 *)q)[2], 0x18000 - ang);
            e->unk78 = 182.04445f * ((f32 *)p)[5];
            e->unk7C = 182.04445f * ((f32 *)p)[6];
            q += 7;
            break;
        }
        }
        {
            u8 *t = tbl + q[0] * 4;
            e->unk14 = *(f32 *)(t + 0x74);
            e->unk18 = *(f32 *)(t + 0x94);
            e->unk1C = *(f32 *)(t + 0xB4);
        }
        e->unk84 = q[1];
        e->unk8C = q[2];
        e->unk2C = q[3];
        e->unk30 = q[4];
        e->unk86 = q[5];
        e->unk8A = q[6];
        e->unk34 = ((f32 *)q)[7];
        e->unk38 = ((f32 *)q)[8];
        e->unk80 = ((f32 *)q)[9];
        e->unk3C = ((f32 *)q)[10];
    }
    switch (kind) {
    case 0: p += 0x12; break;
    case 1: p += 0x12; break;
    }
    return p;
}

extern u8 *fxTrailBoltCreate(s32, s32, u8 *, s32, s32, s32);

#pragma push
#pragma inline_depth(0)
u8 *fxStartTrailBolt(u8 *arg0, u8 *arg1, s32 *arg2) {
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
    id = txgLoad((s32)(tbl + 0xD4), 0);
    r = fxTrailBoltCreate(*(s32 *)e, id, arg1, *(s32 *)(e + 4), *(s32 *)(e + 8), *(s32 *)(e + 0xC));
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
            *(s32 *)(e + 0x10) = modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), *(s32 *)(base + i * 16 + 0x2C));
            *(f32 *)(e + 0x14) = *(f32 *)(q + j * 16 + 4);
            *(f32 *)(e + 0x18) = *(f32 *)(q + j * 16 + 8);
            *(f32 *)(e + 0x1C) = *(f32 *)(q + j * 16 + 0xC);
        }
    }
    return (u8 *)arg2;
}
#pragma pop

u8 *fxStartGeneratorAt(s32 a, s32 b, u8 *arg2) {
    extern u8 lbl_801A8D78[];
    extern s16 lbl_801AA12C[];
    extern s16 lbl_801AA188[];
    extern u8 *psStartGenerator(s32, s32, s32);
    extern u8 *psStartGeneratorJObj(s32, s32, s32, s32);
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
        o = psStartGenerator(0, 0, 2);
        s = (u8 *)modelGetMappedJointMtx(*(void **)(c28 + 0x10C), *(void **)(c28 + 0x108), *(s32 *)p);
        *(f32 *)(o + 0x24) = *(f32 *)(s + 0xC);
        *(f32 *)(o + 0x28) = *(f32 *)(s + 0x1C);
        *(f32 *)(o + 0x2C) = *(f32 *)(s + 0x2C);
        vecFromPolar((f32 *)(o + 0x30), -(*(s32 *)(c31 + 0x280) + 0x8000), -((((*(s32 *)(c31 + 0x278) + (*(s32 *)(c31 + 0x190) + *(s32 *)(c31 + 0x19C))) << 16) >> 16) - 0x4000));
        p += 4;
        *(f32 *)(o + 8) = -(1.5f * (f32)*(s32 *)(c31 + 0x27C) + 10.0f);
        *(f32 *)(o + 8) *= 1.8f;
        break;
    case 1:
        o = psStartGenerator(0, 0, 2);
        s = (u8 *)modelGetMappedJointMtx(*(void **)(c28 + 0x10C), *(void **)(c28 + 0x108), *(s32 *)p);
        *(f32 *)(o + 0x24) = *(f32 *)(s + 0xC);
        *(f32 *)(o + 0x28) = *(f32 *)(s + 0x1C);
        *(f32 *)(o + 0x2C) = *(f32 *)(s + 0x2C);
        c29 = *(u8 **)(*(u8 **)(*(u8 **)(c29 + 0x108) + 0x38) + 0xA8) + 0x44;
        vecFromPolarX(sp20, -(*(s32 *)(p + 4) * 16 - 0x8000), *(s32 *)(p + 8) * 16 + 0x4000);
        PSMTXMultVecSR(c29, sp20, o + 0x30);
        *(f32 *)(o + 8) = -(f32)*(u32 *)(p + 0xC);
        p += 0x10;
        *(f32 *)(o + 8) *= 1.8f;
        break;
    case 2: {
        s16 *tbl;
        s32 idx = *(s32 *)p;
        s32 v;
        u8 *e;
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
        o = psStartGeneratorJObj(0, 0, 2, *(s32 *)(e + 0xA8));
        *(f32 *)(o + 0x24) = *(f32 *)(o + 0x28) = *(f32 *)(o + 0x2C) = 0.0f;
        vecFromPolarX((f32 *)(o + 0x30), -(*(s32 *)(p + 4) * 16 - 0x8000), *(s32 *)(p + 8) * 16 + 0x4000);
        *(f32 *)(o + 8) = -*(f32 *)(p + 0xC);
        *(f32 *)(o + 8) *= 1.8f;
        *(u16 *)(o + 0x14) = (u16)*(u32 *)(p + 0x10);
        p += 0x14;
        break;
    }
    }
    return p;
}

u8 *fxSendPosDirAt(s32 d0, s32 d1, s32 *arg0) {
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
    m = (u8 *)modelGetMappedJointMtx(*(void **)(a + 0x10C), *(void **)(a + 0x108), *(s32 *)p);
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
        vecFromPolar((f32 *)(lbl_801A8D78 + 0xF70), -(*(s32 *)(b + 0x280) + 0x8000),
                    -((((*(s32 *)(b + 0x190) + *(s32 *)(b + 0x19C)) + *(s32 *)(b + 0x278)) << 16 >> 16) - 0x4000));
        v = *(s32 *)(b + 0x27C);
        if (lbl_801AA12C[0x1E] != 0) {
            s32 w = *(s32 *)(b + 0x7F4);
            if (w == 0xC || w == 2) flag = 1;
        }
        break;
    case 1: {
        void *mat = *(u8 **)(*(u8 **)(*(u8 **)(b + 0x108) + 0x38) + 0xA8) + 0x44;
        vecFromPolarX(sp, -(*(s32 *)(p + 0xC) * 16 - 0x8000), r + 0x4000);
        PSMTXMultVecSR(mat, sp, (f32 *)(lbl_801A8D78 + 0xF70));
        v = *(s32 *)(p + 0x14);
        if (lbl_801AA12C[0x1E] != 0 && *(u32 *)(p + 0x18) == 1) flag = 1;
        break;
    }
    case 2: {
        void *mat = *(u8 **)(*(u8 **)(*(u8 **)(a + 0x108) + 0x38) + 0xA8) + 0x44;
        vecFromPolarX(sp, -(*(s32 *)(p + 0xC) * 16 - 0x8000), r + 0x4000);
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
    taskSendList(0x10, 0x800, 1);
    if (*(u32 *)((u8 *)lbl_801AA188 + 4) & 0x10) {
        if (flag == 0) {
            q = (u8 *)psStartGenerator(0, 5, 0);
            *(f32 *)(q + 8) = -(1.5f * (f32)v + 10.0f);
            *(f32 *)(q + 0x24) = ((f32 *)(lbl_801A8D78 + 0xF60))[0];
            *(f32 *)(q + 0x28) = ((f32 *)(lbl_801A8D78 + 0xF60))[1];
            *(f32 *)(q + 0x2C) = ((f32 *)(lbl_801A8D78 + 0xF60))[2];
            *(f32 *)(q + 0x30) = ((f32 *)(lbl_801A8D78 + 0xF70))[0];
            *(f32 *)(q + 0x34) = ((f32 *)(lbl_801A8D78 + 0xF70))[1];
            *(f32 *)(q + 0x38) = ((f32 *)(lbl_801A8D78 + 0xF70))[2];
        } else {
            q = (u8 *)psStartGenerator(0, 0, 2);
            *(f32 *)(q + 8) = -(8.0f + (f32)v);
            *(f32 *)(q + 8) *= 1.8f;
            *(f32 *)(q + 0x24) = ((f32 *)(lbl_801A8D78 + 0xF60))[0];
            *(f32 *)(q + 0x28) = ((f32 *)(lbl_801A8D78 + 0xF60))[1];
            *(f32 *)(q + 0x2C) = ((f32 *)(lbl_801A8D78 + 0xF60))[2];
            *(f32 *)(q + 0x30) = ((f32 *)(lbl_801A8D78 + 0xF70))[0];
            *(f32 *)(q + 0x34) = ((f32 *)(lbl_801A8D78 + 0xF70))[1];
            *(f32 *)(q + 0x38) = ((f32 *)(lbl_801A8D78 + 0xF70))[2];
            q = (u8 *)psStartGenerator(0, 0, 3);
            *(f32 *)(q + 8) = -(1.5f * (f32)v + 10.0f);
            *(f32 *)(q + 8) *= 1.2f;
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

void *fxStartTrailPart(void *unused, void *unused2, u8 *arg1) {
    extern s16 lbl_801AA188[];
    extern u8 lbl_801A8D78[];
    u8 *fxTrailCreate(u8 *, u8 *, s32, s32, s32);
    u8 *r;
    u32 v;
    u32 w;
    s32 pad[2];
    B_DAA08 *base = *(B_DAA08 **)(lbl_801A8D78 + 0x868);
    if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 8)) {
        return arg1 + 0x38;
    }
    r = fxTrailCreate((u8 *)0, base->e[*(s32 *)arg1].p + 0x44, *(s32 *)(arg1 + 4), *(s32 *)(arg1 + 8), *(s32 *)(arg1 + 0xC));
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

s32 *fxSendEnemyJoint(s32 a, u8 *arg1, s32 *arg2) {
    extern s32 modelGetMappedJointMtx(void *, void *, s32);
    u8 *p = *(u8 **)(arg1 + 0x38);
    *(s32 *)(lbl_801A8D78 + 0x864) = modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    *(s32 *)(lbl_801A8D78 + 0x868) = modelGetMappedJointMtx(*(void **)(p + 0x10C), *(void **)(p + 0x108), arg2[1]);
    *(s32 *)(lbl_801A8D78 + 0x60) = arg2[0];
    *(s32 *)(lbl_801A8D78 + 0x64) = arg2[1];
    taskSendList(0x10, 0x800, 1);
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

u32 *fxStartGenerator(int unused, u8 *obj, u32 *args) {
    extern s32 modelGetMappedPart(void *, void *, s32);
    extern u8 *psStartGenerator(s32, s32, s32);
    extern u8 *psStartGeneratorJObj(s32, s32, s32, s32);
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
    mtx = (u8 *)modelGetMappedJointMtx(*(void **)(obj + 0x10C), *(void **)(obj + 0x108), p[0]);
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
            gen = psStartGeneratorJObj(0, p[2], p[3], modelGetMappedPart(*(void **)(obj + 0x10C), *(void **)(obj + 0x108), p[0]));
        } else {
            gen = psStartGenerator(0, p[2], p[3]);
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
            u8 *m = (u8 *)modelGetMappedJointMtx(*(void **)(obj + 0x10C), *(void **)(obj + 0x108), p[7]);
            vecFromPolarX(dir, -((s32)p[8] * 16 - 0x8000), (s32)p[9] * 16 + 0x4000);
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
                taskSendList(0x10, 0x800, 1);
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
            taskSendList(0x10, 0x800, 1);
            break;
        }
        break;
    case 2:
    case 5:
    case 8:
    case 11:
    case 14:
        appGen = psStartGenerator(0, p[2], p[3]);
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
                taskSendList(0x10, 0x800, 1);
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
            taskSendList(0x10, 0x800, 1);
            break;
        }
        break;
    }
    SKIP_GENERATOR_ARGS(p, type);
    return p;
}

s32 *fxSendJointDir(s32 a, u8 *arg1, s32 *arg2) {
    extern s32 modelGetMappedJointMtx(void *, void *, s32);
    extern void PSMTXMultVecSR(s32, f32 *, void *);
    s32 y;
    s32 r31;
    f32 sp[3];
    r31 = modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[1]);
    if (**(u32 **)(arg1 + 0x10C) & 4) {
        s32 t = arg2[3] * 16;
        y = t + (0x8000 - t) * 2;
    } else {
        y = arg2[3] * 16;
    }
    vecFromPolarX(sp, -(arg2[2] * 16 - 0x8000), y + 0x4000);
    PSMTXMultVecSR(r31, sp, lbl_801A8D78 + 0xF60);
    *(s32 *)(lbl_801A8D78 + 0x864) = modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    *(s32 *)(lbl_801A8D78 + 0x60) = arg2[0];
    *(f32 *)(lbl_801A8D78 + 0x460) = *(f32 *)&arg2[4];
    taskSendList(0x10, 0x800, 1);
    return arg2 + 5;
}

s32 *fxSendJointFour(s32 a, u8 *arg1, s32 *arg2) {
    extern s32 modelGetMappedJointMtx(void *, void *, s32);
    *(s32 *)(lbl_801A8D78 + 0x864) = modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    *(s32 *)(lbl_801A8D78 + 0x60) = arg2[0];
    *(s32 *)(lbl_801A8D78 + 0x64) = arg2[1];
    *(s32 *)(lbl_801A8D78 + 0x68) = arg2[2];
    *(s32 *)(lbl_801A8D78 + 0x6C) = arg2[3];
    *(s32 *)(lbl_801A8D78 + 0x70) = arg2[4];
    *(f32 *)(lbl_801A8D78 + 0x464) = *(f32 *)&arg2[1];
    *(f32 *)(lbl_801A8D78 + 0x468) = *(f32 *)&arg2[2];
    *(f32 *)(lbl_801A8D78 + 0x46C) = *(f32 *)&arg2[3];
    *(f32 *)(lbl_801A8D78 + 0x470) = *(f32 *)&arg2[4];
    taskSendList(0x10, 0x800, 1);
    return arg2 + 5;
}

void *fxTrailParticleCreate(char *, s32, s32, s32);
void *fxStartTrailParticle(void *unused, char *arg0, s32 *arg1) {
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
    r = fxTrailParticleCreate(arg0, 0, p[2], p[3]);
    if (r != NULL) {
        *(s32 *)(r + 0x14) = modelGetMappedJointMtx(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), p[0]);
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

s32 *fxSendJointThreeVec(s32 a, u8 *arg1, s32 *arg2) {
    extern s32 modelGetMappedJointMtx(void *, void *, s32);
    *(s32 *)(lbl_801A8D78 + 0x864) = modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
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
    taskSendList(0x10, 0x800, 1);
    return arg2 + 7;
}

s32 *fxSendJointDirThree(s32 a, u8 *arg1, s32 *arg2) {
    extern s32 modelGetMappedJointMtx(void *, void *, s32);
    extern void PSMTXMultVecSR(s32, f32 *, void *);
    s32 y;
    s32 r31;
    f32 sp[3];
    r31 = modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[1]);
    if (**(u32 **)(arg1 + 0x10C) & 4) {
        s32 t = arg2[3] * 16;
        y = t + (0x8000 - t) * 2;
    } else {
        y = arg2[3] * 16;
    }
    vecFromPolarX(sp, -(arg2[2] * 16 - 0x8000), y + 0x4000);
    PSMTXMultVecSR(r31, sp, lbl_801A8D78 + 0xF60);
    *(s32 *)(lbl_801A8D78 + 0x864) = modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    *(s32 *)(lbl_801A8D78 + 0x60) = arg2[0];
    *(s32 *)(lbl_801A8D78 + 0x64) = arg2[4];
    *(s32 *)(lbl_801A8D78 + 0x68) = arg2[5];
    *(s32 *)(lbl_801A8D78 + 0x6C) = arg2[6];
    *(f32 *)(lbl_801A8D78 + 0x464) = *(f32 *)&arg2[4];
    *(f32 *)(lbl_801A8D78 + 0x468) = *(f32 *)&arg2[5];
    *(f32 *)(lbl_801A8D78 + 0x46C) = *(f32 *)&arg2[6];
    taskSendList(0x10, 0x800, 1);
    return arg2 + 7;
}

s32 *fxSendChildJoint(s32 a, s32 b, s32 *args) {
    EffParams *params = (EffParams *)lbl_801A8D78;
    f32 *arg = (f32 *)&args[1];
    F7Src *src = params->p[4];
    s32 *node = params->p[2];
    void *obj = params->p[3];
    f32 *mtx = getJointMtx(src, args[0]);

    params->p[1] = mtx;
    params->i[0] = args[0];
    params->i[1] = args[1];
    params->i[2] = args[2];
    params->f[1] = *arg;
    params->f[2] = *++arg;
    setVector(&params->v[0].x, &mtx[3], &mtx[7], &mtx[11]);
    if (node == NULL) {
        *(s32 *)(params->pad0 + 0x54) = 0;
    } else {
        *(s32 *)(params->pad0 + 0x54) = node[5] + 1;
    }
    startEffect(args, obj);
    return args + 3;
}

char *fxSendChildValues(s32 a0, s32 a1, char *arg2) {
    extern char *modelGetMappedJointMtx(void *, void *, s32);
    char *p;
    char *r30;
    char *r29;
    s32 r28;
    char *t;
    p = (char *)lbl_801A8D78;
    r29 = *(char **)(p + 0x86C);
    r28 = *(s32 *)(p + 0x870);
    r30 = *(char **)(p + 0x868);
    t = modelGetMappedJointMtx(*(void **)(r29 + 0x10C), *(void **)(r29 + 0x108), r28);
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
    taskSendList(0x10, 0x800, 1);
    return arg2 + 0xC;
}
