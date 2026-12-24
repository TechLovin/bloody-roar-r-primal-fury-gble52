/* 0x80013F24-0x80016DE4. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern f32 PSVECMag(void *);
extern f32 PSVECMag(void *);
typedef struct ArSub { s32 w0; s32 w4; f32 f8; void *pC; f32 f10[4]; void *fn20; s32 n24; void *p28; s32 pad2C; } ArSub;
typedef struct ArEnt { u32 flags; u8 pad4[8]; void *pC; ArSub s[3]; } ArEnt;
typedef struct ArNode { u32 flags; s16 idx; u8 pad6[0x1A]; } ArNode;
typedef struct ArHdr { s16 pad0; s16 count; ArNode *nodes; } ArHdr;
typedef struct ArObj {
    u32 flags; ArEnt *ents; u8 *tbl; f32 f0C, f10, f14, f18; ArHdr *hdr; s32 f20;
    s16 *map24; s16 *map28; s32 count;
} ArObj;
extern void fn_80015F44(f32 *, void *, s32, f32);
extern void fn_800160D0(void);

#define AN_ZERO(p) do { (p)->w0 = 0; (p)->w4 = 0; (p)->f8 = z; (p)->pC = 0; (p)->fn20 = 0; (p)->n24 = 0; } while (0)

#define AN_COPY(d, s) do { (d)->w0 = (s)->w0; (d)->f10[0] = (s)->f10[0]; (d)->f10[1] = (s)->f10[1]; (d)->f10[2] = (s)->f10[2]; (d)->f10[3] = (s)->f10[3]; } while (0)

extern void PSMTXConcat(void *, void *, void *);
extern f32 PSVECMag(void *);
typedef struct Fn14010Elem {
    s32 unk0; void *unk4; s32 unk8; f32 unkC; f32 unk10; char pad14[8];
    s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C;
    void *unk30; s32 *unk34; s32 unk38; void *unk3C;
} Fn14010Elem;
typedef struct Fn14010Src { char pad0[0x24]; s16 *unk24; char pad28[0xC]; s32 unk34; s32 unk38; } Fn14010Src;
extern f32 lbl_802002A0;

#define CLR_8001695C(dst, x) { \
    s32 rv_; \
    if ((x) * 60.0f > 0.0f) { \
        rv_ = (s32)(60.0f * (x) + 0.5f); \
    } else { \
        rv_ = (s32)(60.0f * (x) - 0.5f); \
    } \
    dst = rv_ - 1; \
    if (rv_ - 1 < 0) { \
        dst = 0; \
    } \
}

typedef struct Rnd1695C_Arr { s32 pad0; s16 b4; s16 b6; s32 pad8; f32 *v10; } Rnd1695C_Arr;
typedef struct Rnd1695C_In { s32 pad0; Rnd1695C_Arr *arr; f32 f8; f32 fC; } Rnd1695C_In;
typedef struct Rnd1695C { s32 f0; s32 pad4; s32 pad8; f32 fC; f32 f10; s32 pad14; s32 pad18; Rnd1695C_In *f1C; s32 f20; } Rnd1695C;
extern void PSMTXConcat(void *, void *, void *);
typedef struct { s32 pad0; char *buf; char pad8[0x1c]; void *p24; void *p28; s32 cnt; } Fn14BF0;

#define FN14BF0_W(o, v) (*(u32 *)(a->buf + (o)) = (v))

extern char lbl_8017C234[];
extern char lbl_8017C2EC[];
extern f32 lbl_802002A8;
typedef union { u32 i; f32 f; } U32F_80015F44;
typedef struct { f32 x, y, z, w; } V4_80015F44;

static inline void ldp_80015F44(V4_80015F44 *r, u16 *p) {
    U32F_80015F44 a, b, c, d;
    a.i = p[0] << 16;
    b.i = p[1] << 16;
    c.i = p[2] << 16;
    d.i = p[3] << 16;
    r->x = a.f;
    r->y = b.f;
    r->z = c.f;
    r->w = d.f;
}

typedef struct { u8 pad0[6]; s16 count; u8 pad8[8]; f32 *times; u16 *data; } Trk_800160D4;
typedef struct { u32 flags; s32 idx; f32 time; Trk_800160D4 *trk; V4_80015F44 cur; void (*cb)(V4_80015F44 *, f32); s32 stride; V4_80015F44 *out; } Anim_800160D4;
typedef struct { f32 x, y, z; } V3_8001295C;

static inline void V3Cross_80015538(V3_8001295C *a, V3_8001295C *b, V3_8001295C *out) {
    f32 x = a->y * b->z - a->z * b->y;
    f32 y = a->z * b->x - a->x * b->z;
    f32 z = a->x * b->y - a->y * b->x;
    out->x = x;
    out->y = y;
    out->z = z;
}

extern f32 PSVECMag(void *);
typedef struct Node24 { s32 a; struct Node24 *b; struct Node24 *c; s32 d; s32 e; s32 f; } Node24;
extern f32 lbl_802002A0;
typedef struct { s32 hdr; u8 *ents; u8 *srcs; u8 pad[0x20]; s32 n; } EntList;
extern f32 lbl_802002C4;
extern f32 lbl_8017C1B4[];
extern u32 lbl_8017C3EC[];
extern char lbl_801FD9D4, lbl_801FD9DC, lbl_801FD92C;
typedef struct { char pad0[4]; s16 a; s16 count; char pad8[8]; f32 *vals; } AnimTbl;
typedef struct { char pad0[4]; AnimTbl *tbl; } AnimInner;
typedef struct { char pad0[0x1c]; AnimInner *inner; } AnimObj;
typedef struct { u32 flags; char pad[0xc]; f32 v[4]; char pad2[8]; f32 *out; } BlendObj;
typedef struct Obj80013F24 { u32 flags; f32 f[16]; } Obj80013F24;
extern char lbl_801A8760[];
extern int fn_80007870();
extern s32 fn_80008924(const char *, ...);
extern void PSMTXIdentity(void *);
typedef struct Obj14 {
    u32 flags;
    u8 pad4[8];
    f32 unkC;
    u8 pad10[8];
    f32 unk18;
    u8 pad1C[0x18];
    s32 *unk34;
    s32 unk38;
    u8 pad3C[4];
} Obj14;
extern f32 lbl_802002A4;
s32 fn_80014E2C(Obj14 *, s32, s32);
s32 fn_80014E90(Obj14 *, s32, s32, f32);
void fn_800077F8();
int fn_80007870();
s32 fn_80008924(const char *fmt, ...);
extern void fn_800077F8(void *, s32);
extern void fn_80013F24();
extern f32 lbl_8017C1A8[];
void PSMTXIdentity(void *);
void fn_80013F24(Obj80013F24 *o) {
    f32 *s = lbl_8017C1A8;
    int i;
    *(u32 *)o = 0;
    *(u32 *)((char *)o + 0xA8) = 0;
    *(u32 *)((char *)o + 0xAC) = 0;
    *(u32 *)((char *)o + 0xB0) = 0;
    *(u32 *)((char *)o + 0xA4) = 0;
    o->flags |= 0x1C0;
    PSMTXIdentity((char *)o + 0x44);
    PSMTXIdentity((char *)o + 0x74);
    for (i = 0; i < 16; i++) o->f[i] = s[i + 3];
}

Fn14010Elem *fn_80014010(Fn14010Src *arg0, s32 arg1, s32 arg2) {
    extern char lbl_801A8760[];
    extern void *fn_80007870(void *, s32, s32);
    extern void fn_80015998(void *, s32);
    extern void fn_80014BF0(void *, s32);
    extern f32 lbl_802002A0, lbl_802002A4;
    Fn14010Elem *r;
    Fn14010Elem *p;
    s32 off2, off1;
    s32 i;
    void *q1, *q2, *q3;
    f32 z, k;
    s16 v;
    v = *arg0->unk24;
    if (arg0->unk34 <= 0) return NULL;
    off1 = arg1 << 6;
    off2 = (off1 + (arg2 * 4 + 0xF)) & ~0xF;
    r = fn_80007870(lbl_801A8760, off2 + v * 0xA0, v * 0xA0);
    k = lbl_802002A4;
    z = lbl_802002A0;
    p = r;
    q1 = (char *)r + off2;
    q2 = (char *)r + off1;
    q3 = (char *)arg0 + 0x9C;
    for (i = 0; i < arg1; i++) {
        p->unk0 = 2;
        p->unk4 = q1;
        p->unk8 = arg0->unk38;
        p->unkC = z;
        p->unk10 = k;
        p->unk1C = 0;
        p->unk20 = 0;
        p->unk24 = 0;
        p->unk28 = 0;
        p->unk2C = v;
        p->unk30 = q3;
        p->unk34 = q2;
        p->unk38 = arg2;
        p->unk3C = arg0;
        p++;
    }
    for (i = 0; i < arg2; i++) {
        r->unk34[i] = 0;
    }
    fn_80015998(r, 0);
    fn_80014BF0(r, 0);
    return r;
}

void fn_800142F4(s32 arg0) {
    if (arg0 != 0) {
        fn_800077F8(lbl_801A8760, arg0);
    }
}

void fn_80014324(Obj14 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 i;
    if (arg2 < arg0->unk38) {
        for (i = 0; i < arg1; i++) {
            arg0[i].unk34[arg2] = arg3;
        }
    }
}

s32 fn_800143EC(Obj14 *arg0, s32 arg1) {
    s32 i;
    for (i = 0; i < arg0->unk38; i++) {
        if (fn_80014E2C(arg0, arg0->unk34[i], arg1) != 0) {
            return i;
        }
    }
    return -1;
}

s32 fn_80014478(Obj14 *arg0, s32 arg1, f32 farg0) {
    s32 i;
    f32 z = lbl_802002A4;
    arg0->unkC = z;
    arg0->unk18 = z;
    if (arg0->flags & 0x200) {
        arg0->flags &= ~0x200;
        arg0->flags ^= 4;
    }
    for (i = 0; i < arg0->unk38; i++) {
        if (fn_80014E90(arg0, arg0->unk34[i], arg1, farg0) != 0) {
            return i;
        }
    }
    return -1;
}

s32 fn_80014540(s32 *arg0) {
    s32 temp_r4;

    temp_r4 = *arg0;
    if (temp_r4 & 0x200) {
        *arg0 = temp_r4 & 0xFFFFFDFF;
        *arg0 ^= 4;
        return 1;
    }
    return 0;
}

s32 fn_80014570(Obj14 *arg0, Obj14 *arg1, s32 arg2) {
    s32 i;
    for (i = 0; i < arg1->unk38; i++) {
        if (fn_80014E2C(arg0, arg1->unk34[i], arg2) != 0) {
            return i;
        }
    }
    return -1;
}

s32 fn_800145E8(Obj14 *arg0, Obj14 *arg1, s32 arg2, f32 farg0) {
    s32 i;
    f32 z = lbl_802002A4;
    arg0->unkC = z;
    arg0->unk18 = z;
    if (arg0->flags & 0x200) {
        arg0->flags &= ~0x200;
        arg0->flags ^= 4;
    }
    for (i = 0; i < arg1->unk38; i++) {
        if (fn_80014E90(arg0, arg1->unk34[i], arg2, farg0) != 0) {
            return i;
        }
    }
    return -1;
}

s32 fn_8001469C(ArObj *a, ArObj *b, s32 n) {
    s32 i, j;
    ArNode *node;
    s16 *map;
    ArSub *d, *s;
    f32 z;
    a->flags = b->flags;
    a->f0C = b->f0C;
    a->f18 = b->f18;
    a->f10 = b->f10;
    a->f14 = b->f14;
    a->hdr = b->hdr;
    a->f20 = b->f20;
    if (a->hdr == 0) {
        return 0;
    }
    z = lbl_802002A0;
    for (i = 0; i < a->count; i++) {
        ArEnt *e = &a->ents[i];
        ArEnt *se = &b->ents[i];
        if ((a->flags & 0x100) && !(e->flags & (a->flags & 0xFF000000))) continue;
        if (e->pC == 0) continue;
        d = e->s;
        s = se->s;
        if (i < n) {
            for (j = 0; j < 3; j++, d++, s++) { AN_COPY(d, s); AN_ZERO(d); }
        } else {
            for (j = 0; j < 3; j++, d++, s++) { d->w0 |= 2; AN_ZERO(d); }
        }
    }
    if (a->flags & 4) {
        map = a->map28;
    } else {
        map = a->map24;
    }
    node = a->hdr->nodes;
    for (i = 0; i < a->hdr->count; i++, node++) {
        s32 idx = node->idx;
        if (idx < 0) continue;
        if (map != 0 && idx < map[0]) {
            idx = map[idx + 1];
            if (idx < 0) continue;
        }
        if (idx >= a->count) continue;
        {
            u32 fl = a->flags;
            ArEnt *e = &a->ents[idx];
            ArEnt *se = &b->ents[idx];
            u8 *t;
            u32 nf;
            ArSub *ds, *ss;
            if ((fl & 0x100) && !(e->flags & (fl & 0xFF000000))) continue;
            t = a->tbl + idx * 0xB4;
            if (*(s32 *)(t + 0xA8) == 0) continue;
            e->pC = t;
            nf = node->flags;
            if (nf & 0x02000000) {
                if (nf & 1) { ds = &e->s[0]; e->s[0].fn20 = (void *)fn_80015F44; e->s[0].n24 = 8; ss = &se->s[0]; }
                if (nf & 2) { ds = &e->s[1]; e->s[1].fn20 = (void *)fn_80015F44; e->s[1].n24 = 8; ss = &se->s[1]; }
                if (nf & 0x1C) { ds = &e->s[2]; e->s[2].fn20 = (void *)fn_80015F44; e->s[2].n24 = 8; ss = &se->s[2]; }
            } else if (nf & 0x04000000) {
                if (nf & 1) { ds = &e->s[0]; e->s[0].fn20 = (void *)fn_800160D0; e->s[0].n24 = 0x28; ss = &se->s[0]; }
                if (nf & 2) { ds = &e->s[1]; e->s[1].fn20 = (void *)fn_800160D0; e->s[1].n24 = 0x28; ss = &se->s[1]; }
                if (nf & 0x1C) { ds = &e->s[2]; e->s[2].fn20 = (void *)fn_800160D0; e->s[2].n24 = 0x28; ss = &se->s[2]; }
            }
            ds->pC = node;
            ds->w0 = ss->w0;
            ds->w4 = ss->w4;
            ds->f8 = ss->f8;
            if (nf & 1) ds->p28 = t + 4;
            if (nf & 2) ds->p28 = t + 0x14;
            if (nf & 0x1C) ds->p28 = t + 0x24;
            ds->f10[0] = ss->f10[0];
            ds->f10[1] = ss->f10[1];
            ds->f10[2] = ss->f10[2];
            ds->f10[3] = ss->f10[3];
            e->flags &= ~0x2000;
            e->flags |= se->flags & 0x2000;
        }
    }
    return 1;
}

extern void fn_80015F44(f32 *, void *, s32, f32);
extern void fn_800160D0(void);
extern s32 fn_8001469C(ArObj *, ArObj *, s32);
void fn_80014B04(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 i;
    for (i = 0; i < arg2; i++) {
        fn_8001469C((ArObj *)(arg0 + i * 0x40), (ArObj *)(arg1 + i * 0x40), arg4);
    }
}

u32 fn_80014DE4(s32 *arg0, s32 arg1);
s32 fn_80014B68(s32 *arg0, s32 arg1) {
    s32 i;
    for (i = 0; i < arg0[0x38 / 4]; i++) {
        if (fn_80014DE4(((s32 **)arg0[0x34 / 4])[i], arg1) != 0) {
            return 1;
        }
    }
    return 0;
}

void fn_80014BF0(Fn14BF0 *a) {
    if (a->cnt >= 0x5A) {
        f32 z;
        a->p24 = lbl_8017C234;
        a->p28 = lbl_8017C2EC;
        FN14BF0_W(0, 0x010044C1);
        z = lbl_802002A8;
        *(f32 *)(a->buf + 8) = z;
        FN14BF0_W(0xA0, 0x01002140);
        *(f32 *)(a->buf + 0xA4) = z;
        FN14BF0_W(0x140, 0x010004C0); FN14BF0_W(0x1E0, 0x010004C0); FN14BF0_W(0x280, 0x010004C0); FN14BF0_W(0x320, 0x010004C0);
        FN14BF0_W(0x3C0, 0x010004C0); FN14BF0_W(0x460, 0x010004C0); FN14BF0_W(0x500, 0x010004C0); FN14BF0_W(0x5A0, 0x010004C0);
        FN14BF0_W(0x640, 0x010004C0); FN14BF0_W(0x6E0, 0x010004C0); FN14BF0_W(0x780, 0x010004C0); FN14BF0_W(0x820, 0x010004C0);
        FN14BF0_W(0x8C0, 0x010004C0); FN14BF0_W(0x960, 0x010004C0); FN14BF0_W(0xA00, 0x010004C0); FN14BF0_W(0xAA0, 0x010004C0);
        FN14BF0_W(0xB40, 0x010004C0); FN14BF0_W(0xBE0, 0x010004C0); FN14BF0_W(0xC80, 0x010004C0);
        FN14BF0_W(0x2580, 0x020004C0); FN14BF0_W(0x2620, 0x020004C0); FN14BF0_W(0x26C0, 0x020004C0); FN14BF0_W(0x2760, 0x020004C0);
        FN14BF0_W(0x2800, 0x020004C0); FN14BF0_W(0x28A0, 0x020004C0); FN14BF0_W(0x2940, 0x020004C0); FN14BF0_W(0x29E0, 0x020004C0);
        FN14BF0_W(0x2A80, 0x020004C0); FN14BF0_W(0x2B20, 0x020004C0); FN14BF0_W(0x2BC0, 0x020004C0); FN14BF0_W(0x2C60, 0x020004C0);
        FN14BF0_W(0x2D00, 0x020004C0); FN14BF0_W(0x2DA0, 0x020004C0); FN14BF0_W(0x2E40, 0x020004C0);
        FN14BF0_W(0x2EE0, 0x040004C0); FN14BF0_W(0x2F80, 0x040004C0); FN14BF0_W(0x3020, 0x040004C0); FN14BF0_W(0x30C0, 0x040004C0);
        FN14BF0_W(0x3160, 0x040004C0); FN14BF0_W(0x3200, 0x040004C0); FN14BF0_W(0x32A0, 0x040004C0); FN14BF0_W(0x3340, 0x040004C0);
        FN14BF0_W(0x33E0, 0x040004C0); FN14BF0_W(0x3480, 0x040004C0); FN14BF0_W(0x3520, 0x040004C0); FN14BF0_W(0x35C0, 0x040004C0);
        FN14BF0_W(0x3660, 0x040004C0); FN14BF0_W(0x3700, 0x040004C0); FN14BF0_W(0x37A0, 0x040004C0);
    }
}

u32 fn_80014DE4(s32 *arg0, s32 arg1);
u32 fn_80014DE4(s32 *arg0, s32 arg1) {
    s16 a;
    if (arg0 == 0) {
        return 0;
    }
    a = ((s16 *)arg0)[2];
    if (arg1 < a || arg1 >= a + ((s16 *)arg0)[3]) {
        return 0;
    }
    return ((u32 *)arg0[2])[arg1 - a];
}

s32 fn_80014E2C(Obj14 *arg0, s32 arg1, s32 arg2) {
    s16 a;
    s16 *p = (s16 *)arg1;
    if (p == 0) {
        return 0;
    }
    *(s32 *)((u8 *)arg0 + 0x1c) = 0;
    a = p[2];
    if (arg2 < a || arg2 >= a + p[3]) {
        return 0;
    }
    if (((u32 *)*(u32 *)(p + 4))[arg2 - a] == 0) {
        return 0;
    }
    return 1;
}

s32 fn_80014E90(Obj14 *arg0, s32 arg1, s32 arg2, f32 farg0) {
    extern void fn_800156A8(void *, s32);
    extern s32 fn_80014F68(void *);
    typedef struct {
        u32 flags;
        u8 pad4[0x10];
        f32 unk14;
        u8 pad18[4];
        u32 *unk1C;
        s32 unk20;
    } O;
    O *o = (O *)arg0;
    s16 a;
    u32 *t;
    s16 *p = (s16 *)arg1;
    if (p == 0) {
        return 0;
    }
    o->unk1C = 0;
    a = p[2];
    if (arg2 < a || arg2 >= a + p[3]) {
        return 0;
    }
    t = (u32 *)((u32 *)*(u32 *)(p + 4))[arg2 - a];
    if (t == 0) {
        return 0;
    }
    o->unk1C = t;
    o->unk20 = arg2;
    if (0.0f == farg0) {
        o->unk14 = *(f32 *)((u8 *)o->unk1C + 8);
    } else {
        o->unk14 = farg0;
    }
    if (!(o->flags & 0x80)) {
        fn_800156A8(o, 0);
    }
    o->flags &= ~2;
    return fn_80014F68(o);
}

s32 fn_80014F68(void *arg) {
    ArObj *a = (ArObj *)arg;
    extern f32 lbl_802002AC;
    extern f32 lbl_802002B0;
    s16 *map;
    f32 *c = lbl_8017C1A8;
    f32 one = lbl_802002A8;
    f32 zero = lbl_802002A0;
    f32 k1 = lbl_802002AC;
    f32 k2 = lbl_802002B0;
    ArHdr *hdr = a->hdr;
    s32 i;
    s32 j;
    ArNode *node;
    if (hdr == 0) {
        return 0;
    }
    if (a->flags & 4) {
        map = a->map28;
    } else {
        map = a->map24;
    }
    node = hdr->nodes;
    for (i = 0; i < a->hdr->count; i++, node++) {
        s32 idx = node->idx;
        if (idx < 0) continue;
        if (map != 0 && idx < map[0]) {
            idx = map[idx + 1];
            if (idx < 0) continue;
        }
        if (idx >= a->count) continue;
        {
            ArEnt *e = &a->ents[idx];
            u8 *t;
            u32 nf;
            ArSub *ds;
            if ((a->flags & 0x100) && !(e->flags & (a->flags & 0xFF000000))) continue;
            t = a->tbl + idx * 0xB4;
            if (*(s32 *)(t + 0xA8) == 0) continue;
            e->pC = t;
            nf = node->flags;
            if (nf & 0x02000000) {
                if (nf & 1) { ds = &e->s[0]; e->s[0].fn20 = (void *)fn_80015F44; e->s[0].n24 = 8; }
                if (nf & 2) { ds = &e->s[1]; e->s[1].fn20 = (void *)fn_80015F44; e->s[1].n24 = 8; }
                if (nf & 0x1C) { ds = &e->s[2]; e->s[2].fn20 = (void *)fn_80015F44; e->s[2].n24 = 8; }
            } else if (nf & 0x04000000) {
                if (nf & 1) { ds = &e->s[0]; e->s[0].fn20 = (void *)fn_800160D0; e->s[0].n24 = 0x28; }
                if (nf & 2) { ds = &e->s[1]; e->s[1].fn20 = (void *)fn_800160D0; e->s[1].n24 = 0x28; }
                if (nf & 0x1C) { ds = &e->s[2]; e->s[2].fn20 = (void *)fn_800160D0; e->s[2].n24 = 0x28; }
            }
            ds->pC = node;
            ds->w0 &= ~1;
            if (nf & 1) {
                ds->p28 = t + 4;
                if (ds->w0 & 2) {
                    f32 *p = ds->p28;
                    ds->f10[0] = p[0];
                    ds->f10[1] = p[1];
                    ds->f10[2] = p[2];
                    ds->f10[3] = p[3];
                    if (a->flags & 4) {
                        u32 ef = e->flags;
                        if (ef & 0x100) ds->f10[0] = -ds->f10[0];
                        else if (ef & 0x200) ds->f10[1] = -ds->f10[1];
                        else if (ef & 0x400) ds->f10[2] = -ds->f10[2];
                    }
                    if (e->flags & 0x22000) {
                        f32 v = ds->f10[2];
                        if (v > zero) ds->f10[2] = v / *(f32 *)((u8 *)e + 4);
                    }
                    if (e->flags & 0x180000) {
                        ds->f10[2] = ds->f10[2] + *(f32 *)((u8 *)e + 8);
                    }
                    if (e->flags & 0x14000) {
                        ds->f10[1] = ds->f10[1] / *(f32 *)((u8 *)e + 8);
                    }
                    if (e->flags & 0x8000) {
                        ds->f10[0] = ds->f10[0] / *(f32 *)((u8 *)e + 8);
                    }
                }
            }
            if (nf & 2) {
                ds->p28 = t + 0x14;
                if (ds->w0 & 2) {
                    f32 *p = ds->p28;
                    ds->f10[0] = p[0];
                    ds->f10[1] = p[1];
                    ds->f10[2] = p[2];
                    ds->f10[3] = p[3];
                }
            }
            if (nf & 0x1C) {
                ds->p28 = t + 0x24;
                if (ds->w0 & 2) {
                    f32 *p = ds->p28;
                    ds->f10[0] = p[0];
                    ds->f10[1] = p[1];
                    ds->f10[2] = p[2];
                    ds->f10[3] = p[3];
                    if (a->flags & 4) {
                        u32 ef = e->flags;
                        if (ef & 0x10) ds->f10[0] = -ds->f10[0];
                        else if (ef & 0x20) ds->f10[1] = -ds->f10[1];
                        else if (ef & 0x40) ds->f10[2] = -ds->f10[2];
                        if (e->flags & 0x80) ds->f10[3] = -ds->f10[3];
                    }
                    if (e->flags & 0x1000) {
                        f32 s = one / *(f32 *)((u8 *)e + 4);
                        ds->f10[0] = s * (ds->f10[0] - c[0]) + c[0];
                        ds->f10[1] = s * (ds->f10[1] - c[1]) + c[1];
                        ds->f10[2] = s * (ds->f10[2] - c[2]) + c[2];
                        ds->f10[3] = ds->f10[3] * (one / *(f32 *)((u8 *)e + 4));
                    }
                    ds->f10[3] = k2 * (f32)(s16)(k1 * ds->f10[3]);
                }
            }
        }
    }
    for (i = 0; i < a->count; i++) {
        ArEnt *e = &a->ents[i];
        if (e->pC == 0) continue;
        if ((a->flags & 0x100) && !(e->flags & (a->flags & 0xFF000000))) continue;
        for (j = 0; j < 3; j++) {
            ArSub *s = &e->s[j];
            if (s->w0 & 1) {
                u8 *t = a->tbl + i * 0xB4;
                f32 *p;
                s->w0 &= ~1;
                switch (j) {
                case 0: s->p28 = t + 4; break;
                case 1: s->p28 = t + 0x14; break;
                case 2: s->p28 = t + 0x24; break;
                }
                p = s->p28;
                s->f10[0] = p[0];
                s->f10[1] = p[1];
                s->f10[2] = p[2];
                s->f10[3] = p[3];
                if (j == 2) {
                    s->f10[3] = k2 * (f32)(s16)(k1 * s->f10[3]);
                }
            }
        }
    }
    return 1;
}

void fn_80015538(f32 *m) {
    extern f32 lbl_802002A0;
    extern f32 lbl_802002A8;
    extern f32 PSVECMag(void *);
    V3_8001295C v[3];
    f32 len;
    v[2].z = lbl_802002A0;
    v[2].y = lbl_802002A0;
    v[2].x = lbl_802002A8;
    v[1].x = m[1];
    v[1].y = m[5];
    v[1].z = m[9];
    v[0].x = m[2];
    v[0].y = m[6];
    v[0].z = m[10];
    len = PSVECMag(&v[1]);
    if (lbl_802002A0 != len) {
        f32 s = lbl_802002A8 / len;
        v[1].x *= s;
        v[1].y *= s;
        v[1].z *= s;
    }
    V3Cross_80015538(&v[2], &v[1], &v[0]);
    len = PSVECMag(&v[0]);
    if (lbl_802002A0 != len) {
        f32 s = lbl_802002A8 / len;
        v[0].x *= s;
        v[0].y *= s;
        v[0].z *= s;
    }
    m[0] = v[2].x;
    m[4] = v[2].y;
    m[8] = v[2].z;
    m[1] = v[1].x;
    m[5] = v[1].y;
    m[9] = v[1].z;
    m[2] = v[0].x;
    m[6] = v[0].y;
    m[10] = v[0].z;
}

void fn_800156A8(u8 *o) {
    f32 *s = lbl_8017C1A8;
    f32 *s4 = s + 4;
    f32 *s5 = s + 5;
    f32 *s6 = s + 6;
    f32 *b = s + 7;
    f32 *g = s + 11;
    f32 *b1 = b + 1;
    f32 *b2 = b + 2;
    f32 *b3 = b + 3;
    f32 *g1 = g + 1;
    f32 *g2 = g + 2;
    f32 *g3 = g + 3;
    s32 i;
    s32 j;
    u8 *e;
    u8 *c;
    *(u32 *)o |= 0x80;
    for (i = 0; i < *(s32 *)(o + 0x2c); i++) {
        e = *(u8 **)(o + 4) + i * 0xa0;
        c = *(u8 **)(e + 0xc);
        if (c == NULL) continue;
        if (!(*(u32 *)o & 0x100) || (*(u32 *)e & (*(u32 *)o & 0xFF000000))) {
            for (j = 0; j < 3; j++) {
                u8 *p = e + j * 0x30 + 0x10;
                switch (j) {
                case 2:
                    {
                        s32 v;
                        if (*(u32 *)(p + 0xc) != 0) {
                            v = 182.04445f * *(f32 *)(p + 0x1c);
                        } else {
                            v = 182.04445f * *(f32 *)(*(u8 **)(p + 0x28) + 0xc);
                        }
                        v = (v << 16) >> 16;
                        *(f32 *)(p + 0x1c) = 0.0054931640625f * v;
                    }
                    break;
                case 0:
                case 1:
                    break;
                }
                if (*(u32 *)(p + 0xc) != 0) {
                    *(u32 *)p |= 3;
                } else {
                    *(u32 *)p |= 2;
                }
                *(s32 *)(p + 4) = 0;
                *(f32 *)(p + 8) = 0.0f;
                *(u32 *)(p + 0xc) = 0;
                *(s32 *)(p + 0x20) = 0;
                *(s32 *)(p + 0x24) = 0;
            }
            if (!(*(u32 *)c & 1) && (*(u32 *)o & 0x20) && (*(u32 *)e & 1)) {
                f32 *d = (f32 *)c;
                *(u32 *)(e + 0x10) &= ~2;
                *(u32 *)(e + 0x40) &= ~2;
                *(u32 *)(e + 0x70) &= ~2;
                *(f32 *)(e + 0x20) = s[3];
                *(f32 *)(e + 0x24) = *s4;
                *(f32 *)(e + 0x28) = *s5;
                *(f32 *)(e + 0x2c) = *s6;
                *(f32 *)(e + 0x50) = *b;
                *(f32 *)(e + 0x54) = *b1;
                *(f32 *)(e + 0x58) = *b2;
                *(f32 *)(e + 0x5c) = *b3;
                *(f32 *)(e + 0x80) = *g;
                *(f32 *)(e + 0x84) = *g1;
                *(f32 *)(e + 0x88) = *g2;
                *(f32 *)(e + 0x8c) = *g3;
                d[1] = s[3];
                d[2] = *s4;
                d[3] = *s5;
                d[4] = *s6;
                d[5] = *b;
                d[6] = *b1;
                d[7] = *b2;
                d[8] = *b3;
                d[9] = *g;
                d[10] = *g1;
                d[11] = *g2;
                d[12] = *g3;
                PSMTXConcat(*(void **)(o + 0x30), (void *)(*(u8 **)(o + 0x3c) + 0xcc), *(void **)(o + 0x30));
                fn_80015538(*(f32 **)(o + 0x30));
                *(u32 *)c &= ~0x10;
            }
        }
    }
}

extern u8 lbl_8017C1F4[];
void fn_80015998(EntList *arg0) {
    f32 *f;
    u8 *p;
    s32 j;
    s32 o;
    u8 *e;
    u8 *q;
    s32 i;
    s32 k;
    f32 z = lbl_802002A0;
    for (i = 0, k = 0; i < arg0->n; i++) {
        e = arg0->ents + i * 0xa0;
        *(s32 *)e = 0x01000000;
        *(s32 *)(e + 0xc) = 0;
        if (i < arg0->n) {
            q = arg0->srcs + i * 0xb4;
            if (*(u32 *)(q + 0xa8) == 0) {
                continue;
            }
            *(u8 **)(e + 0xc) = q;
        }
        f = lbl_8017C1B4;
        p = lbl_8017C1F4;
        o = 0;
        for (j = 0; j < 3; j++) {
            *(s32 *)(e + o + 0x10) = 0;
            *(s32 *)(e + o + 0x14) = 0;
            *(f32 *)(e + o + 0x18) = z;
            *(s32 *)(e + o + 0x1c) = 0;
            *(s32 *)(e + o + 0x30) = 0;
            *(f32 *)(e + o + 0x20) = f[0];
            *(f32 *)(e + o + 0x24) = f[1];
            *(f32 *)(e + o + 0x28) = f[2];
            *(f32 *)(e + o + 0x2c) = f[3];
            *(u8 **)(e + o + 0x38) = p;
            o += 0x30;
            f += 4;
            p += 0x10;
        }
    }
}

extern void fn_800160D4(void *, f32, f32, f32);
extern void fn_800167D4(BlendObj *, s32, f32, f32, f32);
s32 fn_80015AD8(u8 *o) {
    extern void fn_800156A8(void *, s32);
    f32 *s;
    f32 f31;
    u32 fl;
    s32 i;
    s32 off;
    s32 chk;
    u32 hi;
    s32 ch2;
    f32 one, z;
    s = lbl_8017C1A8;
    f31 = lbl_802002A0;
    fl = *(u32 *)o;
    if (*(u32 *)(o + 0x1C) == 0) {
        return 0;
    }
    if (fl & 1) {
        return 0;
    }
    *(f32 *)(o + 0xC) = *(f32 *)(o + 0xC) + *(f32 *)(o + 0x10);
    if (*(u32 *)o & 2) {
        *(u32 *)o &= ~2;
        if (fl & 8) {
            f32 t = *(f32 *)(o + 0xC);
            f32 mx = *(f32 *)(*(u8 **)(o + 0x1C) + 0xC);
            if (t >= mx) {
                *(f32 *)(o + 0xC) = t - mx;
            } else if (t <= f31) {
                *(f32 *)(o + 0xC) = t + mx;
            }
            *(u32 *)o |= 0x40;
            fn_800156A8(o, 0);
            fn_80014F68(o);
        }
    }
    fl = *(u32 *)o;
    if (fl & 0x40) {
        if (*(f32 *)(o + 0xC) >= *(f32 *)(o + 0x14)) {
            *(u32 *)o &= ~0x40;
        } else {
            f31 = *(f32 *)(o + 0x14);
        }
    }
    *(u32 *)o &= ~0x80;
    chk = fl & 0x100;
    hi = fl & 0xFF000000;
    ch2 = fl & 4;
    z = lbl_802002A0;
    one = lbl_802002A8;
    off = 0;
    for (i = 0; i < *(s32 *)(o + 0x2C); i++, off += 0xA0) {
        u8 *e = *(u8 **)(o + 4) + off;
        u8 *c = *(u8 **)(e + 0xC);
        u8 *p;
        s32 j;
        if (c == 0) continue;
        if (*(u32 *)c & 1) continue;
        if (*(u32 *)e & 0x800) continue;
        if (chk != 0 && !(*(u32 *)e & hi)) continue;
        p = e;
        for (j = 0; j < 3; j++, p += 0x30) {
            u32 *t = *(u32 **)(p + 0x1C);
            f32 *q1 = (f32 *)(c + 0x28);
            f32 *q2 = (f32 *)(c + 0x2C);
            if (t != 0) {
                u32 tf = *t;
                fn_800160D4(p + 0x10, *(f32 *)(o + 0xC), f31, *(f32 *)(o + 0x18));
                if (ch2 != 0) {
                    if (tf & 1) {
                        if (*(u32 *)e & 0x100) {
                            *(f32 *)(c + 4) = -*(f32 *)(c + 4);
                        } else if (*(u32 *)e & 0x200) {
                            *(f32 *)(c + 8) = -*(f32 *)(c + 8);
                        } else if (*(u32 *)e & 0x400) {
                            *(f32 *)(c + 0xC) = -*(f32 *)(c + 0xC);
                        }
                    }
                    if (tf & 0x1C) {
                        if (*(u32 *)e & 0x10) {
                            *(f32 *)(c + 0x24) = -*(f32 *)(c + 0x24);
                        } else if (*(u32 *)e & 0x20) {
                            *q1 = -*q1;
                        } else if (*(u32 *)e & 0x40) {
                            *q2 = -*q2;
                        }
                        if (*(u32 *)e & 0x80) {
                            *(f32 *)(c + 0x30) = -*(f32 *)(c + 0x30);
                        }
                    }
                }
                if ((*(u32 *)e & 0x1000) && (tf & 0x1C)) {
                    f32 k = *(f32 *)(e + 4);
                    *(f32 *)(c + 0x24) = k * (*(f32 *)(c + 0x24) - s[0]) + s[0];
                    *q1 = k * (*q1 - s[1]) + s[1];
                    *q2 = k * (*q2 - s[2]) + s[2];
                    *(f32 *)(c + 0x30) = *(f32 *)(c + 0x30) * *(f32 *)(e + 4);
                }
                if ((*(u32 *)e & 0x22000) && (tf & 1)) {
                    f32 v = *(f32 *)(c + 0xC);
                    if (v > z) {
                        *(f32 *)(c + 0xC) = v * *(f32 *)(e + 4);
                    }
                }
                if ((*(u32 *)e & 0x180000) && (tf & 1)) {
                    *(f32 *)(c + 0xC) = *(f32 *)(c + 0xC) - *(f32 *)(e + 8);
                }
                if ((*(u32 *)e & 0x14000) && (tf & 1)) {
                    *(f32 *)(c + 8) = *(f32 *)(c + 8) * *(f32 *)(e + 8);
                }
                if ((*(u32 *)e & 0x8000) && (tf & 1)) {
                    *(f32 *)(c + 4) = *(f32 *)(c + 4) * *(f32 *)(e + 8);
                }
                if ((*(u32 *)e & 1) && (tf & 0x1C)) {
                    *(f32 *)(c + 0x24) = one;
                    *q1 = z;
                    *q2 = z;
                }
                *(u32 *)c |= 0x1C0;
            } else if (*(u32 *)(p + 0x10) & 2) {
                fn_800167D4((BlendObj *)(p + 0x10), j, *(f32 *)(o + 0xC), f31, *(f32 *)(o + 0x18));
                *(u32 *)c |= 0x1C0;
            }
        }
    }
    {
        f32 t = *(f32 *)(o + 0xC) + *(f32 *)(o + 0x10);
        f32 mx = *(f32 *)(*(u8 **)(o + 0x1C) + 0xC);
        if (t >= mx) {
            *(u32 *)o |= 2;
        } else if (t <= lbl_802002A0) {
            *(u32 *)o |= 2;
        }
    }
    return 1;
}

extern f32 lbl_802002C0;
void fn_80015F44(f32 *out, void *arg1, s32 idx, f32 t) {
    f32 *times = *(f32 **)((u8 *)arg1 + 0x10);
    u16 *keys = (u16 *)(*(u8 **)((u8 *)arg1 + 0x14) + idx * 8);
    f32 t0 = times[idx];
    f32 dt = times[idx + 1] - t0;
    f32 a[4];
    f32 b[4];
    f32 k;
    if (dt <= lbl_802002C0) {
        ldp_80015F44((V4_80015F44 *)out, keys + 4);
        return;
    }
    k = (t - t0) / dt;
    ldp_80015F44((V4_80015F44 *)a, keys);
    ldp_80015F44((V4_80015F44 *)b, keys + 4);
    out[0] = a[0] + k * (b[0] - a[0]);
    out[1] = a[1] + k * (b[1] - a[1]);
    out[2] = a[2] + k * (b[2] - a[2]);
    out[3] = a[3] + k * (b[3] - a[3]);
}

void fn_800160D0(void) {

}

void fn_800160D4(void *arg0, f32 t, f32 t1, f32 t0) {
    Anim_800160D4 *a = arg0;
    u32 fl;
    Trk_800160D4 *trk;
    s32 pad[2];
    fl = a->flags;
    trk = a->trk;
    if (fl & 2) {
        V4_80015F44 v;
        f32 r;
        if (lbl_802002A0 == t1) {
            V4_80015F44 *o = a->out;
            a->flags = fl & ~2;
            a->cur.x = o->x;
            a->cur.y = o->y;
            a->cur.z = o->z;
            a->cur.w = o->w;
        } else {
            s32 n = trk->count;
            if (trk->times[n - 1] <= t1) {
                ldp_80015F44(&v, (u16 *)((u8 *)trk->data + (n - 1) * a->stride));
            } else if (trk->times[0] >= t1) {
                ldp_80015F44(&v, trk->data);
            } else {
                s32 i;
                for (i = 0; i < n - 1; i++) {
                    if (t1 == trk->times[i]) {
                        ldp_80015F44(&v, (u16 *)((u8 *)trk->data + i * a->stride));
                        break;
                    }
                    if (t1 == trk->times[i + 1]) {
                        ldp_80015F44(&v, (u16 *)((u8 *)trk->data + (i + 1) * a->stride));
                        break;
                    }
                    if (trk->times[i + 1] > t1) {
                        a->cb(&v, t1);
                        break;
                    }
                }
            }
            r = (t - t0) / (t1 - t0);
            a->out->x = r * (v.x - a->cur.x) + a->cur.x;
            a->out->y = r * (v.y - a->cur.y) + a->cur.y;
            a->out->z = r * (v.z - a->cur.z) + a->cur.z;
            a->out->w = r * (v.w - a->cur.w) + a->cur.w;
            return;
        }
    }
    {
        s32 n = trk->count;
        if (trk->times[n - 1] <= t) {
            ldp_80015F44(a->out, (u16 *)((u8 *)trk->data + (n - 1) * a->stride));
            a->cur.x = a->out->x;
            a->cur.y = a->out->y;
            a->cur.z = a->out->z;
            a->cur.w = a->out->w;
            return;
        }
        if (trk->times[0] >= t) {
            ldp_80015F44(a->out, trk->data);
            a->cur.x = a->out->x;
            a->cur.y = a->out->y;
            a->cur.z = a->out->z;
            a->cur.w = a->out->w;
            return;
        }
        {
            s32 i = a->idx;
            if (trk->times[i] <= t) {
                for (; i < n - 1; i++) {
                    if (t == trk->times[i]) {
                        a->idx = i;
                        ldp_80015F44(&a->cur, (u16 *)((u8 *)trk->data + i * a->stride));
                        break;
                    }
                    if (t == trk->times[i + 1]) {
                        a->idx = i;
                        ldp_80015F44(&a->cur, (u16 *)((u8 *)trk->data + (i + 1) * a->stride));
                        break;
                    }
                    if (trk->times[i + 1] > t) {
                        a->idx = i;
                        a->cb(&a->cur, t);
                        break;
                    }
                }
            } else {
                i--;
                for (; i >= 0; i--) {
                    if (t == trk->times[i]) {
                        a->idx = i;
                        ldp_80015F44(&a->cur, (u16 *)((u8 *)trk->data + i * a->stride));
                        break;
                    }
                    if (t == trk->times[i + 1]) {
                        a->idx = i;
                        ldp_80015F44(&a->cur, (u16 *)((u8 *)trk->data + (i + 1) * a->stride));
                        break;
                    }
                    if (trk->times[i] < t) {
                        a->idx = i;
                        a->cb(&a->cur, t);
                        break;
                    }
                }
            }
        }
        a->time = t;
        a->out->x = a->cur.x;
        a->out->y = a->cur.y;
        a->out->z = a->cur.z;
        a->out->w = a->cur.w;
    }
}

void fn_800167D4(BlendObj *o, s32 idx, f32 a, f32 b, f32 c) {
    f32 *src;
    f32 *out;
    f32 t;
    if (lbl_802002A0 == b || a >= b) {
        out = o->out;
        src = lbl_8017C1B4 + idx * 4;
        out[0] = src[0];
        out[1] = src[1];
        out[2] = src[2];
        out[3] = src[3];
        o->v[0] = src[0];
        o->v[1] = src[1];
        o->v[2] = src[2];
        o->v[3] = src[3];
        o->flags &= ~2;
        return;
    }
    t = (a - c) / (b - c);
    src = lbl_8017C1B4 + idx * 4;
    out = o->out;
    out[0] = t * (src[0] - o->v[0]) + o->v[0];
    out[1] = t * (src[1] - o->v[1]) + o->v[1];
    out[2] = t * (src[2] - o->v[2]) + o->v[2];
    out[3] = t * (src[3] - o->v[3]) + o->v[3];
}

s32 fn_800168C4(AnimObj *obj, s32 idx, f32 val) {
    AnimTbl *t = obj->inner->tbl;
    f32 *vals = t->vals;
    f32 *p;
    if (t->a < 0) {
        p = vals;
        val = lbl_802002C4 + val;
        for (idx = 0; idx < t->count; idx++) {
            if (*p > val) {
                return idx - 1;
            }
            p++;
        }
    }
    return idx - 1;
}

f32 fn_80016924(AnimObj *obj, s32 idx) {
    AnimTbl *t = obj->inner->tbl;
    f32 *vals = t->vals;
    if (t->a < 0 && idx < t->count) {
        return vals[idx];
    }
    return lbl_802002A0;
}

extern void fn_80016B90(u32 *p);
extern char lbl_8017C3A4[];
extern char lbl_8017C3CC[];
extern char lbl_801FD928;
extern char lbl_801FD92C;

#pragma push
#pragma opt_common_subs off
void fn_8001695C(void *arg0) {
    Rnd1695C_Arr *r;
    f32 *v;
    s32 i;
    s32 a, b, c, d;
    if (((Rnd1695C *)arg0)->f1C != NULL) {
        fn_80016B90((u32 *)arg0);
        fn_80008924(lbl_8017C3A4, ((Rnd1695C *)arg0)->f0, ((Rnd1695C *)arg0)->f20, ((Rnd1695C *)arg0)->fC, ((Rnd1695C *)arg0)->f10);
        CLR_8001695C(a, ((Rnd1695C *)arg0)->fC);
        CLR_8001695C(b, ((Rnd1695C *)arg0)->f1C->f8);
        CLR_8001695C(c, ((Rnd1695C *)arg0)->f1C->fC);
        fn_80008924(lbl_8017C3CC, a, b, c);
        r = ((Rnd1695C *)arg0)->f1C->arr;
        if (r->b4 < 0) {
            v = r->v10;
            for (i = 0; i < r->b6; i++) {
                CLR_8001695C(d, *v);
                fn_80008924(&lbl_801FD928, d);
                v++;
            }
            fn_80008924(&lbl_801FD92C);
        }
    }
}
#pragma pop

void fn_80016B90(u32 *p) {
    u32 flags;
    u32 i;
    fn_80008924((char *)&lbl_801FD9D4);
    flags = *p;
    for (i = 0; i < 32; i++) {
        if (flags & 1) {
            fn_80008924((char *)&lbl_801FD9DC, lbl_8017C3EC[i]);
        }
        flags >>= 1;
    }
    fn_80008924((char *)&lbl_801FD92C);
}

s32 fn_80016C24(u8 *arg0) {
    u8 **pp;
    s32 i, j;
    if (*(u16 *)(arg0 + 2) != 0) {
        return 1;
    }
    *(u16 *)(arg0 + 2) = 1;
    *(u8 **)(arg0 + 8) += (u32)arg0;
    pp = *(u8 ***)(arg0 + 8);
    for (i = 0; i < *(s16 *)(arg0 + 6); pp++, i++) {
        if (*(u32 *)pp != 0) {
            u8 *q, *e;
            *(u32 *)pp += (u32)arg0;
            q = *pp;
            *(u32 *)(q + 4) += (u32)q;
            e = *(u8 **)(q + 4);
            for (j = 0; j < *(s16 *)(q + 2); j++, e += 0x20) {
                *(u32 *)(e + 0x10) += (u32)q;
                *(u32 *)(e + 0x14) += (u32)q;
            }
        }
    }
    return 0;
}

void fn_80016CD0(Node24 *p, int n) {
    int i;
    for (i = 0; i < n; i++, p++) {
        p->a = 1;
        p->b = p;
        p->c = p;
        p->d = 0;
        p->e = 0;
        p->f = 0;
    }
}
