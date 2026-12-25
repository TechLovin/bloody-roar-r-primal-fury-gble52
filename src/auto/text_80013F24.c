/* 0x80013F24-0x80016DE4. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern f32 PSVECMag(void *);
extern f32 PSVECMag(void *);
typedef struct ArSub { s32 w0; s32 w4; f32 f8; void *pC; f32 f10[4]; void *fn20; s32 n24; void *p28; s32 pad2C; } ArSub;
typedef struct ArEnt { u32 flags; u8 pad4[8]; void *pC; ArSub s[3]; } ArEnt;
typedef struct ArNode { u32 flags; s16 idx; u8 pad6[0x1A]; } ArNode;
typedef struct ArHdr { s16 pad0; s16 count; ArNode *nodes; } ArHdr;
typedef struct ArObj {
    u32 flags; ArEnt *ents; u8 *tbl; f32 time, timeStep, blendEnd, f18; ArHdr *hdr; s32 actNo;
    s16 *map24; s16 *map28; s32 count;
    f32 *mtx30; s32 *banks; s32 n38; u8 *model;
} ArObj;
extern void motLerpKey(f32 *, void *, s32, f32);
extern void fn_800160D0(void);

#define AN_ZERO(p) do { (p)->w0 = 0; (p)->w4 = 0; (p)->f8 = z; (p)->pC = 0; (p)->fn20 = 0; (p)->n24 = 0; } while (0)

#define AN_COPY(d, s) do { (d)->w0 = (s)->w0; (d)->f10[0] = (s)->f10[0]; (d)->f10[1] = (s)->f10[1]; (d)->f10[2] = (s)->f10[2]; (d)->f10[3] = (s)->f10[3]; } while (0)

extern void PSMTXConcat(void *, void *, void *);
extern f32 PSVECMag(void *);
typedef struct Fn14010Elem {
    s32 flags; void *joints; s32 unk8; f32 time; f32 timeStep; char pad14[8];
    s32 data; s32 actNo; s32 map; s32 mirrorMap; s32 jointCount;
    void *mtx; s32 *banks; s32 bankCount; void *model;
} Fn14010Elem;
typedef struct Fn14010Src { char pad0[0x24]; s16 *unk24; char pad28[0xC]; s32 unk34; s32 unk38; char pad3C[0x60]; s32 unk9C[1]; } Fn14010Src;
extern f32 lbl_802002A0;

static inline s32 secToIndex(f32 time) {
    s32 count;
    s32 frame;
    if (60.0f * time > 0.0f) {
        count = 60.0f * time + 0.5f;
    } else {
        count = 60.0f * time - 0.5f;
    }
    frame = count - 1;
    if (count - 1 < 0) {
        frame = 0;
    }
    return frame;
}

typedef struct Rnd1695C_Arr { s32 pad0; s16 b4; s16 b6; s32 pad8; s32 padC; f32 *v10; } Rnd1695C_Arr;
typedef struct Rnd1695C_In { s32 pad0; Rnd1695C_Arr *arr; f32 start; f32 end; } Rnd1695C_In;
typedef struct Rnd1695C { s32 flags; s32 pad4; s32 pad8; f32 time; f32 timeStep; s32 pad14; s32 pad18; Rnd1695C_In *data; s32 actNo; } Rnd1695C;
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

static inline void V4Copy_800160D4(V4_80015F44 *dst, V4_80015F44 *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = src->w;
}

static inline void V4Lerp_800160D4(V4_80015F44 *out, V4_80015F44 *a, V4_80015F44 *b, f32 r) {
    out->x = r * (b->x - a->x) + a->x;
    out->y = r * (b->y - a->y) + a->y;
    out->z = r * (b->z - a->z) + a->z;
    out->w = r * (b->w - a->w) + a->w;
}

static inline f32 GetDuration_800160D4(f32 start, f32 end) {
    return end - start;
}

typedef struct { u8 pad0[6]; s16 count; u8 pad8[8]; f32 *times; u16 *data; } Trk_800160D4;
typedef struct { u32 flags; s32 idx; f32 time; Trk_800160D4 *trk; V4_80015F44 cur; void (*cb)(V4_80015F44 *, Trk_800160D4 *, s32, f32); s32 stride; V4_80015F44 *out; } Anim_800160D4;
typedef struct { f32 x, y, z; } V3_8001295C;

static inline void V3Cross_80015538(V3_8001295C *a, V3_8001295C *b, V3_8001295C *out) {
    f32 x = a->y * b->z - a->z * b->y;
    f32 y = a->z * b->x - a->x * b->z;
    f32 z = a->x * b->y - a->y * b->x;
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void V3Normalize_80015538(V3_8001295C *v) {
    f32 len = PSVECMag(v);
    if (0.0f != len) {
        f32 s = 1.0f / len;
        v->x *= s;
        v->y *= s;
        v->z *= s;
    }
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
extern char mainHeap[];
extern int heapAlloc();
extern s32 dbgPrintf(const char *, ...);
extern void PSMTXIdentity(void *);
typedef struct Obj14 {
    u32 flags;
    u8 pad4[8];
    f32 time;
    u8 pad10[8];
    f32 unk18;
    u8 pad1C[0x18];
    s32 *banks;
    s32 bankCount;
    u8 pad3C[4];
} Obj14;
extern f32 lbl_802002A4;
s32 motBankCheck(Obj14 *, s32, s32);
s32 motBankStart(Obj14 *, s32, s32, f32);
void heapFree();
int heapAlloc();
s32 dbgPrintf(const char *fmt, ...);
extern void heapFree(void *, s32);
extern void jointInit();
f32 lbl_8017C1A8[3] = { 1.0f, 0.0f, 0.0f };
f32 lbl_8017C1B4[16] = {
    0.0f, 0.0f, 0.0f, 0.0f,
    1.0f, 1.0f, 1.0f, 0.0f,
    1.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f,
};
void PSMTXIdentity(void *);
void jointInit(Obj80013F24 *o) {
    *(u32 *)o = 0;
    *(u32 *)((char *)o + 0xA8) = 0;
    *(u32 *)((char *)o + 0xAC) = 0;
    *(u32 *)((char *)o + 0xB0) = 0;
    *(u32 *)((char *)o + 0xA4) = 0;
    o->flags |= 0x1C0;
    PSMTXIdentity((char *)o + 0x44);
    PSMTXIdentity((char *)o + 0x74);
    V4Copy_800160D4((V4_80015F44 *)&o->f[0], (V4_80015F44 *)&lbl_8017C1B4[0]);
    V4Copy_800160D4((V4_80015F44 *)&o->f[4], (V4_80015F44 *)&lbl_8017C1B4[4]);
    V4Copy_800160D4((V4_80015F44 *)&o->f[8], (V4_80015F44 *)&lbl_8017C1B4[8]);
    V4Copy_800160D4((V4_80015F44 *)&o->f[12], (V4_80015F44 *)&lbl_8017C1B4[12]);
}

Fn14010Elem *motCreate(Fn14010Src *arg0, s32 arg1, s32 arg2) {
    extern char mainHeap[];
    extern void *heapAlloc(void *, u32);
    extern void motClear(void *, s32);
    extern void motInitJointGroups(void *, s32);
    s32 size;
    Fn14010Elem *r;
    Fn14010Elem *p;
    void *q1;
    s32 *q2;
    s32 off2;
    s32 off1;
    s32 i;
    s16 v = *arg0->unk24;

    if (arg0->unk34 <= 0) return NULL;
    size = v * sizeof(ArEnt);
    off1 = arg1 * sizeof(Fn14010Elem);
    off2 = arg2 * sizeof(s32) + 0xF;
    off2 = (off1 + off2) & ~0xF;
    r = heapAlloc(mainHeap, size + off2);
    p = r;
    q1 = (char *)r + off2;
    q2 = (s32 *)((char *)r + off1);
    for (i = 0; i < arg1; i++, p++) {
        p->flags = 2;
        p->joints = q1;
        p->unk8 = arg0->unk38;
        p->time = 0.0f;
        p->timeStep = 1.0f / 60.0f;
        p->data = 0;
        p->actNo = 0;
        p->map = 0;
        p->mirrorMap = 0;
        p->jointCount = v;
        p->mtx = arg0->unk9C;
        p->banks = q2;
        p->bankCount = arg2;
        p->model = arg0;
    }
    for (i = 0; i < arg2; i++) {
        r->banks[i] = 0;
    }
    motClear(r, 0);
    motInitJointGroups(r, 0);
    return r;
}

void motFree(s32 arg0) {
    if (arg0 != 0) {
        heapFree(mainHeap, arg0);
    }
}

void motSetBank(Obj14 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 i;
    if (arg2 < arg0->bankCount) {
        for (i = 0; i < arg1; i++) {
            arg0[i].banks[arg2] = arg3;
        }
    }
}

s32 motFindBank(Obj14 *arg0, s32 arg1) {
    s32 i;
    for (i = 0; i < arg0->bankCount; i++) {
        if (motBankCheck(arg0, arg0->banks[i], arg1) != 0) {
            return i;
        }
    }
    return -1;
}

s32 motStart(Obj14 *arg0, s32 arg1, f32 farg0) {
    s32 i;
    f32 z = lbl_802002A4;
    arg0->time = z;
    arg0->unk18 = z;
    if (arg0->flags & 0x200) {
        arg0->flags &= ~0x200;
        arg0->flags ^= 4;
    }
    for (i = 0; i < arg0->bankCount; i++) {
        if (motBankStart(arg0, arg0->banks[i], arg1, farg0) != 0) {
            return i;
        }
    }
    return -1;
}

s32 motApplyFlip(s32 *arg0) {
    s32 temp_r4;

    temp_r4 = *arg0;
    if (temp_r4 & 0x200) {
        *arg0 = temp_r4 & 0xFFFFFDFF;
        *arg0 ^= 4;
        return 1;
    }
    return 0;
}

s32 motFindBankOf(Obj14 *arg0, Obj14 *arg1, s32 arg2) {
    s32 i;
    for (i = 0; i < arg1->bankCount; i++) {
        if (motBankCheck(arg0, arg1->banks[i], arg2) != 0) {
            return i;
        }
    }
    return -1;
}

s32 motStartFrom(Obj14 *arg0, Obj14 *arg1, s32 arg2, f32 farg0) {
    s32 i;
    f32 z = lbl_802002A4;
    arg0->time = z;
    arg0->unk18 = z;
    if (arg0->flags & 0x200) {
        arg0->flags &= ~0x200;
        arg0->flags ^= 4;
    }
    for (i = 0; i < arg1->bankCount; i++) {
        if (motBankStart(arg0, arg1->banks[i], arg2, farg0) != 0) {
            return i;
        }
    }
    return -1;
}

s32 motCopyOne(ArObj *a, ArObj *b, s32 n) {
    ArEnt *e, *se;
    ArNode *node;
    s32 i, j, k;
    s16 *map;
    ArSub *ds, *ss;
    u8 *t;
    u32 nf;
    int idx;
    a->flags = b->flags;
    a->time = b->time;
    a->f18 = b->f18;
    a->timeStep = b->timeStep;
    a->blendEnd = b->blendEnd;
    a->hdr = b->hdr;
    a->actNo = b->actNo;
    if (a->hdr == 0) {
        return 0;
    }
    for (i = 0; i < a->count; i++) {
        e = &a->ents[i];
        se = &b->ents[i];
        if ((a->flags & 0x100) && !(e->flags & (a->flags & 0xFF000000))) continue;
        if (e->pC == 0) continue;
        for (j = 0; j < 3; j++) {
            ds = &e->s[j];
            ss = &se->s[j];
            if (i < n) {
                AN_COPY(ds, ss);
            } else {
                ds->w0 |= 2;
            }
            ds->w0 = 0;
            ds->w4 = 0;
            ds->f8 = 0.0f;
            ds->pC = 0;
            ds->fn20 = 0;
            ds->n24 = 0;
        }
    }
    if (a->flags & 4) {
        map = a->map28;
    } else {
        map = a->map24;
    }
    node = a->hdr->nodes;
    for (k = 0; k < a->hdr->count; k++, node++) {
        s32 no = node->idx;
        idx = no;
        if (no < 0) continue;
        if (map != 0 && idx < map[0]) {
            idx = map[idx + 1];
            if (idx < 0) continue;
        }
        if (idx >= a->count) continue;
        e = &a->ents[idx];
        se = &b->ents[idx];
        if ((a->flags & 0x100) && !(e->flags & (a->flags & 0xFF000000))) continue;
        t = a->tbl + idx * 0xB4;
        if (*(void **)(t + 0xA8) == 0) continue;
        e->pC = t;
        nf = node->flags;
        if (nf & 0x02000000) {
            if (nf & 1) { ds = &e->s[0]; ss = &se->s[0]; ds->fn20 = (void *)motLerpKey; ds->n24 = 8; }
            if (nf & 2) { ds = &e->s[1]; ss = &se->s[1]; ds->fn20 = (void *)motLerpKey; ds->n24 = 8; }
            if (nf & 0x1C) { ds = &e->s[2]; ss = &se->s[2]; ds->fn20 = (void *)motLerpKey; ds->n24 = 8; }
        } else if (nf & 0x04000000) {
            if (nf & 1) { ds = &e->s[0]; ss = &se->s[0]; ds->fn20 = (void *)fn_800160D0; ds->n24 = 0x28; }
            if (nf & 2) { ds = &e->s[1]; ss = &se->s[1]; ds->fn20 = (void *)fn_800160D0; ds->n24 = 0x28; }
            if (nf & 0x1C) { ds = &e->s[2]; ss = &se->s[2]; ds->fn20 = (void *)fn_800160D0; ds->n24 = 0x28; }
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
    return 1;
}

extern void motLerpKey(f32 *, void *, s32, f32);
extern void fn_800160D0(void);
extern s32 motCopyOne(ArObj *, ArObj *, s32);
void motCopy(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 i;
    for (i = 0; i < arg2; i++) {
        motCopyOne((ArObj *)(arg0 + i * 0x40), (ArObj *)(arg1 + i * 0x40), arg4);
    }
}

u32 motBankGet(s32 *arg0, s32 arg1);
s32 motExists(s32 *arg0, s32 arg1) {
    s32 i;
    for (i = 0; i < arg0[0x38 / 4]; i++) {
        if (motBankGet(((s32 **)arg0[0x34 / 4])[i], arg1) != 0) {
            return 1;
        }
    }
    return 0;
}

void motInitJointGroups(Fn14BF0 *a) {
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

u32 motBankGet(s32 *arg0, s32 arg1);
u32 motBankGet(s32 *arg0, s32 arg1) {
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

s32 motBankCheck(Obj14 *arg0, s32 arg1, s32 arg2) {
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

s32 motBankStart(Obj14 *arg0, s32 arg1, s32 arg2, f32 farg0) {
    extern void motBeginBlend(void *, s32);
    extern s32 motBindTracks(void *);
    typedef struct {
        u32 flags;
        u8 pad4[0x10];
        f32 blendEnd;
        u8 pad18[4];
        u32 *data;
        s32 actNo;
    } O;
    O *o = (O *)arg0;
    s16 a;
    u32 *t;
    s16 *p = (s16 *)arg1;
    if (p == 0) {
        return 0;
    }
    o->data = 0;
    a = p[2];
    if (arg2 < a || arg2 >= a + p[3]) {
        return 0;
    }
    t = (u32 *)((u32 *)*(u32 *)(p + 4))[arg2 - a];
    if (t == 0) {
        return 0;
    }
    o->data = t;
    o->actNo = arg2;
    if (0.0f == farg0) {
        o->blendEnd = *(f32 *)((u8 *)o->data + 8);
    } else {
        o->blendEnd = farg0;
    }
    if (!(o->flags & 0x80)) {
        motBeginBlend(o, 0);
    }
    o->flags &= ~2;
    return motBindTracks(o);
}

static inline void setSubValue(ArSub *s, f32 *v) {
    s->f10[0] = v[0];
    s->f10[1] = v[1];
    s->f10[2] = v[2];
    s->f10[3] = v[3];
}

static inline void scaleAbout(ArSub *s, f32 *y, f32 *z, f32 *center, f32 scale) {
    s->f10[0] = scale * (s->f10[0] - center[0]) + center[0];
    *y = scale * (*y - center[1]) + center[1];
    *z = scale * (*z - center[2]) + center[2];
}

s32 motBindTracks(void *arg) {
    ArObj *a = (ArObj *)arg;
    f32 *c = lbl_8017C1A8;
    ArEnt *e;
    ArNode *node;
    s32 i, j, k;
    s16 *map;
    ArSub *ds;
    u8 *t;
    u32 nf;
    int idx;
    s32 v;
    ArHdr *hdr = a->hdr;
    if (hdr == 0) {
        return 0;
    }
    if (a->flags & 4) {
        map = a->map28;
    } else {
        map = a->map24;
    }
    node = hdr->nodes;
    for (k = 0; k < a->hdr->count; k++, node++) {
        s32 no = node->idx;
        idx = no;
        if (no < 0) continue;
        if (map != 0 && idx < map[0]) {
            idx = map[idx + 1];
            if (idx < 0) continue;
        }
        if (idx >= a->count) continue;
        e = &a->ents[idx];
        if ((a->flags & 0x100) && !(e->flags & (a->flags & 0xFF000000))) continue;
        t = a->tbl + idx * 0xB4;
        if (*(void **)(t + 0xA8) == 0) continue;
        e->pC = t;
        nf = node->flags;
        if (nf & 0x02000000) {
            if (nf & 1) { ds = &e->s[0]; ds->fn20 = (void *)motLerpKey; ds->n24 = 8; }
            if (nf & 2) { ds = &e->s[1]; ds->fn20 = (void *)motLerpKey; ds->n24 = 8; }
            if (nf & 0x1C) { ds = &e->s[2]; ds->fn20 = (void *)motLerpKey; ds->n24 = 8; }
        } else if (nf & 0x04000000) {
            if (nf & 1) { ds = &e->s[0]; ds->fn20 = (void *)fn_800160D0; ds->n24 = 0x28; }
            if (nf & 2) { ds = &e->s[1]; ds->fn20 = (void *)fn_800160D0; ds->n24 = 0x28; }
            if (nf & 0x1C) { ds = &e->s[2]; ds->fn20 = (void *)fn_800160D0; ds->n24 = 0x28; }
        }
        ds->pC = node;
        ds->w0 &= ~1;
        if (nf & 1) {
            ds->p28 = t + 4;
            if (ds->w0 & 2) {
                setSubValue(ds, ds->p28);
                if (a->flags & 4) {
                    if (e->flags & 0x100) {
                        ds->f10[0] = -ds->f10[0];
                    } else if (e->flags & 0x200) {
                        ds->f10[1] = -ds->f10[1];
                    } else if (e->flags & 0x400) {
                        ds->f10[2] = -ds->f10[2];
                    }
                }
                if (e->flags & 0x22000) {
                    if (ds->f10[2] > 0.0f) {
                        ds->f10[2] /= *(f32 *)&e->pad4[0];
                    }
                }
                if (e->flags & 0x180000) {
                    ds->f10[2] += *(f32 *)&e->pad4[4];
                }
                if (e->flags & 0x14000) {
                    ds->f10[1] /= *(f32 *)&e->pad4[4];
                }
                if (e->flags & 0x8000) {
                    ds->f10[0] /= *(f32 *)&e->pad4[4];
                }
            }
        }
        if (nf & 2) {
            ds->p28 = t + 0x14;
            if (ds->w0 & 2) {
                setSubValue(ds, ds->p28);
            }
        }
        if (nf & 0x1C) {
            ds->p28 = t + 0x24;
            if (ds->w0 & 2) {
                f32 *y = &ds->f10[1];
                f32 *z = &ds->f10[2];
                setSubValue(ds, ds->p28);
                if (a->flags & 4) {
                    if (e->flags & 0x10) {
                        ds->f10[0] = -ds->f10[0];
                    } else if (e->flags & 0x20) {
                        ds->f10[1] = -ds->f10[1];
                    } else if (e->flags & 0x40) {
                        ds->f10[2] = -ds->f10[2];
                    }
                    if (e->flags & 0x80) {
                        ds->f10[3] = -ds->f10[3];
                    }
                }
                if (e->flags & 0x1000) {
                    scaleAbout(ds, y, z, c, 1.0f / *(f32 *)&e->pad4[0]);
                    ds->f10[3] *= 1.0f / *(f32 *)&e->pad4[0];
                }
                v = 182.04445f * ds->f10[3];
                v = (v << 16) >> 16;
                ds->f10[3] = 0.0054931640625f * v;
            }
        }
    }
    for (i = 0; i < a->count; i++) {
        e = &a->ents[i];
        if (e->pC == 0) continue;
        if ((a->flags & 0x100) && !(e->flags & (a->flags & 0xFF000000))) continue;
        t = a->tbl + i * 0xB4;
        for (j = 0; j < 3; j++) {
            ArSub *sub = &e->s[j];
            if (sub->w0 & 1) {
                sub->w0 &= ~1;
                switch (j) {
                case 0:
                    sub->p28 = t + 4;
                    break;
                case 1:
                    sub->p28 = t + 0x14;
                    break;
                case 2:
                    sub->p28 = t + 0x24;
                    break;
                }
                setSubValue(sub, sub->p28);
                if (j == 2) {
                    v = 182.04445f * sub->f10[3];
                    v = (v << 16) >> 16;
                    sub->f10[3] = 0.0054931640625f * v;
                }
            }
        }
    }
    return 1;
}

void mtxOrthonormalize(f32 *m) {
    f32 x[3], y[3], z[3];

    x[0] = 1.0f;
    x[1] = 0.0f;
    x[2] = 0.0f;
    y[0] = m[1];
    y[1] = m[5];
    y[2] = m[9];
    z[0] = m[2];
    z[1] = m[6];
    z[2] = m[10];
    V3Normalize_80015538((V3_8001295C *)y);
    V3Cross_80015538((V3_8001295C *)x, (V3_8001295C *)y, (V3_8001295C *)z);
    V3Normalize_80015538((V3_8001295C *)z);
    m[0] = x[0];
    m[4] = x[1];
    m[8] = x[2];
    m[1] = y[0];
    m[5] = y[1];
    m[9] = y[2];
    m[2] = z[0];
    m[6] = z[1];
    m[10] = z[2];
}

typedef struct { u32 flags; V4_80015F44 trans; V4_80015F44 rot; V4_80015F44 scale; } Xf;

static inline void resetXf(Xf *c) {
    V4Copy_800160D4(&c->trans, (V4_80015F44 *)&lbl_8017C1B4[0]);
    V4Copy_800160D4(&c->rot, (V4_80015F44 *)&lbl_8017C1B4[4]);
    V4Copy_800160D4(&c->scale, (V4_80015F44 *)&lbl_8017C1B4[8]);
}

static inline void concatMtx(f32 *out, f32 *a, f32 *b) {
    PSMTXConcat(a, b, out);
}

void motBeginBlend(ArObj *o, s32 unused) {
    ArEnt *e;
    Xf *c;
    s32 i;
    s32 j;
    o->flags |= 0x80;
    for (i = 0; i < o->count; i++) {
        e = &o->ents[i];
        if ((c = e->pC) == NULL) continue;
        if ((o->flags & 0x100) && !(e->flags & (o->flags & 0xFF000000))) continue;
        for (j = 0; j < 3; j++) {
            ArSub *p = &e->s[j];
            s32 v;
            switch (j) {
            case 2:
                if (p->pC != NULL) {
                    v = 182.04445f * p->f10[3];
                } else {
                    v = 182.04445f * ((f32 *)p->p28)[3];
                }
                v = (v << 16) >> 16;
                p->f10[3] = 0.0054931640625f * v;
                break;
            case 0:
            case 1:
                break;
            }
            if (p->pC != NULL) {
                p->w0 |= 3;
            } else {
                p->w0 |= 2;
            }
            p->w4 = 0;
            p->f8 = 0.0f;
            p->pC = 0;
            p->fn20 = 0;
            p->n24 = 0;
        }
        if (!(c->flags & 1) && (o->flags & 0x20) && (e->flags & 1)) {
            e->s[0].w0 &= ~2;
            e->s[1].w0 &= ~2;
            e->s[2].w0 &= ~2;
            V4Copy_800160D4((V4_80015F44 *)e->s[0].f10, (V4_80015F44 *)&lbl_8017C1B4[0]);
            V4Copy_800160D4((V4_80015F44 *)e->s[1].f10, (V4_80015F44 *)&lbl_8017C1B4[4]);
            V4Copy_800160D4((V4_80015F44 *)e->s[2].f10, (V4_80015F44 *)&lbl_8017C1B4[8]);
            resetXf(c);
            concatMtx(o->mtx30, o->mtx30, (f32 *)(o->model + 0xcc));
            mtxOrthonormalize(o->mtx30);
            c->flags &= ~0x10;
        }
    }
}

extern u8 lbl_8017C1F4[];
void motClear(ArObj *a) {
    ArEnt *e;
    s32 i, j;
    u8 *t;
    for (i = 0; i < a->count; i++) {
        e = &a->ents[i];
        e->flags = 0x01000000;
        e->pC = 0;
        if (i < a->count) {
            t = a->tbl + i * 0xB4;
            if (*(void **)(t + 0xA8) == 0) continue;
            e->pC = t;
        }
        for (j = 0; j < 3; j++) {
            e->s[j].w0 = 0;
            e->s[j].w4 = 0;
            e->s[j].f8 = 0.0f;
            e->s[j].pC = 0;
            e->s[j].fn20 = 0;
            e->s[j].f10[0] = lbl_8017C1B4[j * 4];
            e->s[j].f10[1] = lbl_8017C1B4[j * 4 + 1];
            e->s[j].f10[2] = lbl_8017C1B4[j * 4 + 2];
            e->s[j].f10[3] = lbl_8017C1B4[j * 4 + 3];
            e->s[j].p28 = &lbl_8017C1F4[j * 0x10];
        }
    }
}

extern void motEvalTrack(void *, f32, f32, f32);
extern void motBlendToRest(BlendObj *, s32, f32, f32, f32);
static inline void scaleAboutV(f32 *v, f32 *y, f32 *z, f32 *center, f32 scale) {
    v[0] = scale * (v[0] - center[0]) + center[0];
    *y = scale * (*y - center[1]) + center[1];
    *z = scale * (*z - center[2]) + center[2];
}

s32 motUpdate(ArObj *o) {
    extern void motBeginBlend(void *, s32);
    typedef struct { u32 flags; f32 trans[4]; f32 rot[4]; f32 scale[4]; } Xf;
    f32 *s = lbl_8017C1A8;
    f32 limit = 0.0f;
    s32 fl;
    f32 *q1;
    f32 *q2;
    s32 j;
    s32 i;
    ArEnt *e;
    Xf *c;
    fl = o->flags;
    if (o->hdr == 0) {
        return 0;
    }
    if (fl & 1) {
        return 0;
    }
    o->time += o->timeStep;
    if (o->flags & 2) {
        o->flags &= ~2;
        if (fl & 8) {
            f32 t = o->time;
            f32 mx = *(f32 *)((u8 *)o->hdr + 0xC);
            if (t >= mx) {
                o->time = t - mx;
            } else if (t <= limit) {
                o->time = t + mx;
            }
            o->flags |= 0x40;
            motBeginBlend(o, 0);
            motBindTracks(o);
            fl = o->flags;
        }
    }
    if (fl & 0x40) {
        if (o->time >= o->blendEnd) {
            o->flags &= ~0x40;
        } else {
            limit = o->blendEnd;
        }
    }
    o->flags &= ~0x80;
    for (i = 0; i < o->count; i++) {
        e = &o->ents[i];
        if ((c = e->pC) == 0) continue;
        if (c->flags & 1) continue;
        if (e->flags & 0x800) continue;
        if ((fl & 0x100) && !(e->flags & (fl & 0xFF000000))) continue;
        for (j = 0; j < 3; j++) {
            if (e->s[j].pC != 0) {
                u32 tf = *(u32 *)e->s[j].pC;
                motEvalTrack(&e->s[j], o->time, limit, o->f18);
                if (fl & 4) {
                    if (tf & 1) {
                        if (e->flags & 0x100) {
                            c->trans[0] = -c->trans[0];
                        } else if (e->flags & 0x200) {
                            c->trans[1] = -c->trans[1];
                        } else if (e->flags & 0x400) {
                            c->trans[2] = -c->trans[2];
                        }
                    }
                    if (tf & 0x1C) {
                        if (e->flags & 0x10) {
                            c->scale[0] = -c->scale[0];
                        } else if (e->flags & 0x20) {
                            c->scale[1] = -c->scale[1];
                        } else if (e->flags & 0x40) {
                            c->scale[2] = -c->scale[2];
                        }
                        if (e->flags & 0x80) {
                            c->scale[3] = -c->scale[3];
                        }
                    }
                }
                if ((e->flags & 0x1000) && (tf & 0x1C)) {
                    q1 = &c->scale[1];
                    q2 = &c->scale[2];
                    scaleAboutV(c->scale, q1, q2, s, *(f32 *)&e->pad4[0]);
                    c->scale[3] *= *(f32 *)&e->pad4[0];
                }
                if ((e->flags & 0x22000) && (tf & 1)) {
                    if (c->trans[2] > 0.0f) {
                        c->trans[2] *= *(f32 *)&e->pad4[0];
                    }
                }
                if ((e->flags & 0x180000) && (tf & 1)) {
                    c->trans[2] -= *(f32 *)&e->pad4[4];
                }
                if ((e->flags & 0x14000) && (tf & 1)) {
                    c->trans[1] *= *(f32 *)&e->pad4[4];
                }
                if ((e->flags & 0x8000) && (tf & 1)) {
                    c->trans[0] *= *(f32 *)&e->pad4[4];
                }
                if ((e->flags & 1) && (tf & 0x1C)) {
                    c->scale[0] = 1.0f;
                    c->scale[1] = 0.0f;
                    c->scale[2] = 0.0f;
                }
                c->flags |= 0x1C0;
            } else if (e->s[j].w0 & 2) {
                motBlendToRest((BlendObj *)&e->s[j], j, o->time, limit, o->f18);
                c->flags |= 0x1C0;
            }
        }
    }
    if (o->time + o->timeStep >= *(f32 *)((u8 *)o->hdr + 0xC)) {
        o->flags |= 2;
    } else if (o->time + o->timeStep <= 0.0f) {
        o->flags |= 2;
    }
    return 1;
}
extern f32 lbl_802002C0;
void motLerpKey(f32 *out, void *arg1, s32 idx, f32 t) {
    f32 *times = *(f32 **)((u8 *)arg1 + 0x10);
    u16 *keys = (u16 *)(*(u8 **)((u8 *)arg1 + 0x14) + idx * 8);
    f32 t0 = times[idx];
    f32 dt = times[idx + 1] - t0;
    f32 a[4];
    f32 b[4];
    f32 k;
    if (dt <= 0.016766667f) {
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

void motEvalTrack(void *arg0, f32 t, f32 t1, f32 t0) {
    Anim_800160D4 *a = arg0;
    Trk_800160D4 *trk = a->trk;
    V4_80015F44 v;
    s32 i;

    if (a->flags & 2) {
        if (lbl_802002A0 == t1) {
            a->flags &= ~2;
            V4Copy_800160D4(&a->cur, a->out);
        } else {
            if (trk->times[trk->count - 1] <= t1) {
                ldp_80015F44(&v, (u16 *)((u8 *)trk->data + (trk->count - 1) * a->stride));
            } else if (trk->times[0] >= t1) {
                ldp_80015F44(&v, trk->data);
            } else {
                for (i = 0; i < trk->count - 1; i++) {
                    if (t1 == trk->times[i]) {
                        ldp_80015F44(&v, (u16 *)((u8 *)trk->data + i * a->stride));
                        break;
                    }
                    if (t1 == trk->times[i + 1]) {
                        ldp_80015F44(&v, (u16 *)((u8 *)trk->data + (i + 1) * a->stride));
                        break;
                    }
                    if (trk->times[i + 1] > t1) {
                        a->cb(&v, trk, i, t1);
                        break;
                    }
                }
            }
            V4Lerp_800160D4(a->out, &a->cur, &v, GetDuration_800160D4(t0, t) / GetDuration_800160D4(t0, t1));
            return;
        }
    }
    if (trk->times[trk->count - 1] <= t) {
        ldp_80015F44(a->out, (u16 *)((u8 *)trk->data + (trk->count - 1) * a->stride));
        V4Copy_800160D4(&a->cur, a->out);
        return;
    }
    if (trk->times[0] >= t) {
        ldp_80015F44(a->out, trk->data);
        V4Copy_800160D4(&a->cur, a->out);
        return;
    }
    if (trk->times[a->idx] <= t) {
        for (i = a->idx; i < trk->count - 1; i++) {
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
                a->cb(&a->cur, trk, i, t);
                break;
            }
        }
    } else {
        for (i = a->idx - 1; i >= 0; i--) {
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
                a->cb(&a->cur, trk, i, t);
                break;
            }
        }
    }
    a->time = t;
    V4Copy_800160D4(a->out, &a->cur);
}

void motBlendToRest(BlendObj *o, s32 idx, f32 a, f32 b, f32 c) {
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

s32 motTimeToKey(AnimObj *obj, s32 idx, f32 val) {
    AnimTbl *t = obj->inner->tbl;
    f32 *vals = t->vals;
    f32 *p;
    if (t->a < 0) {
        p = vals;
        val = 0.0001f + val;
        for (idx = 0; idx < t->count; idx++) {
            if (*p > val) {
                return idx - 1;
            }
            p++;
        }
    }
    return idx - 1;
}

f32 motKeyToTime(AnimObj *obj, s32 idx) {
    AnimTbl *t = obj->inner->tbl;
    f32 *vals = t->vals;
    if (t->a < 0 && idx < t->count) {
        return vals[idx];
    }
    return lbl_802002A0;
}

extern void motPrintFlags(u32 *p);
extern char lbl_8017C3A4[];
extern char lbl_8017C3CC[];
extern char lbl_801FD928;
extern char lbl_801FD92C;

#pragma push
#pragma opt_common_subs off
void motDebugPrint(void *arg0) {
    Rnd1695C_In *in;
    s32 i;
    f32 *v;
    Rnd1695C_Arr *r;
    f32 start, end;

    if (((Rnd1695C *)arg0)->data != NULL) {
        motPrintFlags((u32 *)arg0);
        dbgPrintf(lbl_8017C3A4, ((Rnd1695C *)arg0)->flags, ((Rnd1695C *)arg0)->actNo, ((Rnd1695C *)arg0)->time, ((Rnd1695C *)arg0)->timeStep);
        dbgPrintf(lbl_8017C3CC, secToIndex(((Rnd1695C *)arg0)->time),
                    secToIndex(start = (in = ((Rnd1695C *)arg0)->data)->start), start,
                    secToIndex(end = in->end), end);
        r = ((Rnd1695C *)arg0)->data->arr;
        v = r->v10;
        if (r->b4 < 0) {
            for (i = 0; i < r->b6; i++) {
                dbgPrintf(&lbl_801FD928, secToIndex(v[i]));
            }
            dbgPrintf(&lbl_801FD92C);
        }
    }
}
#pragma pop

void motPrintFlags(u32 *p) {
    u32 flags;
    u32 i;
    dbgPrintf((char *)&lbl_801FD9D4);
    flags = *p;
    for (i = 0; i < 32; i++) {
        if (flags & 1) {
            dbgPrintf((char *)&lbl_801FD9DC, lbl_8017C3EC[i]);
        }
        flags >>= 1;
    }
    dbgPrintf((char *)&lbl_801FD92C);
}

s32 motRelocate(u8 *arg0) {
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

void colListInit(Node24 *p, int n) {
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
