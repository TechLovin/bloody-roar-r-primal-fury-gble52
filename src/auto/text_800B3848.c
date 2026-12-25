/* 0x800B3848-0x800BBB4C. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern f32 PSVECMag(void *);
extern u32 HSD_Rand();
typedef struct { u32 flags; s16 a; s16 b; f32 c; f32 d; } SrcEnt;
extern f32 PSVECMag(void *);
extern void PSMTXConcat(void *, void *, void *);
extern f32 PSVECMag(void *);
extern void PSMTXConcat(void *, void *, void *);
typedef struct B8288Ent { u8 pad0[0xA8]; s32 unkA8; u8 padAC[0xB4 - 0xAC]; } B8288Ent;
extern f32 PSVECMag(void *);
typedef struct B6F9C_Obj { u8 pad0[4]; u32 flags; } B6F9C_Obj;
typedef struct B6F9C_Node { u8 pad0[0xC]; struct B6F9C_Node *next; u8 pad10[0x70]; B6F9C_Obj *obj; } B6F9C_Node;
typedef struct B6F9C_Ent { u8 pad0[0xA8]; B6F9C_Node *node; u8 padAC[8]; } B6F9C_Ent;
typedef struct B6F9C_Ctx { u8 pad0[0x34]; s32 count; B6F9C_Ent *ents; } B6F9C_Ctx;
typedef struct G16 {
    struct G16 *self;
    struct G16 *owner;
    struct G16 *next;
    s32 unkC;
    f32 f10, f14, f18, f1C;
    s32 unk20;
    s32 pad24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 count;
    s32 pad38;
    u8 *ents;
} G16;
typedef struct O16 {
    s32 pad[2];
    G16 *head;
    s32 pad2[2];
    s32 cnt;
} O16;
void fn_800B7A10(f32 *out, f32 *in);

static inline f32 fabs_bits(f32 v) {
    *(u32 *)&v &= 0x7FFFFFFF;
    return v;
}

typedef struct LstHead { s32 pad0; s32 pad4; struct LstNode *list; struct LstEnt *res; s32 cnt; } LstHead;
typedef struct LstNode { struct LstEnt *ent; s32 pad4; struct LstNode *next; } LstNode;
typedef struct LstEnt { s32 pad0[3]; struct LstEnt *chain; s32 pad10[8]; s32 flags; } LstEnt;
typedef struct BoneSlot {
    u32 f0;
    u32 flags;
    s32 f8;
    s32 fC;
    u32 f10;
    f32 f14[4];
    f32 f24[4];
    f32 f34[4];
    f32 f44[3];
    s32 f50;
    f32 f54;
    s16 f58;
    s16 f5A;
    s16 h5C[8];
    f32 f6C[4];
    s32 w7C[1];
    u8 pad80[0x80 - 0x80];
} BoneSlot;
typedef struct Vec4F { f32 x, y, z, w; } Vec4F;
typedef struct HitEnt {
    u32 type;
    s32 mtx;
    s32 bone;
    s32 mtx2;
    Vec4F f10;
    Vec4F f20;
    Vec4F f30;
} HitEnt;
typedef struct BoneModel {
    u8 pad0[0x34];
    s32 count;
    B8288Ent *ents;
    u8 pad3C[0xC4];
    BoneSlot *slots;
    G16 *hits[2];
} BoneModel;

static inline void Vec4Set(Vec4F *v, f32 x, f32 y, f32 z, f32 w) {
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

typedef struct Vec3F { f32 x, y, z; } Vec3F;
static inline void Vec3Add(Vec3F *r, Vec3F *a, Vec3F *b) { r->x = a->x + b->x; r->y = a->y + b->y; r->z = a->z + b->z; }
static inline void Vec3Sub(Vec3F *r, Vec3F *a, Vec3F *b) { r->x = a->x - b->x; r->y = a->y - b->y; r->z = a->z - b->z; }
static inline void Vec3Scale(Vec3F *r, f32 k) { r->x *= k; r->y *= k; r->z *= k; }
static inline void Vec4Add(Vec4F *r, Vec4F *a, Vec4F *b) { r->x = a->x + b->x; r->y = a->y + b->y; r->z = a->z + b->z; r->w = a->w + b->w; }
static inline void Vec4Sub(Vec4F *r, Vec4F *a, Vec4F *b) { r->x = a->x - b->x; r->y = a->y - b->y; r->z = a->z - b->z; r->w = a->w - b->w; }
static inline void Vec4Scale(Vec4F *r, f32 k) { r->x *= k; r->y *= k; r->z *= k; r->w *= k; }
static inline void Vec4Copy(Vec4F *d, Vec4F *s) { d->x = s->x; d->y = s->y; d->z = s->z; d->w = s->w; }
static inline void copyVec3(f32 *d, f32 *s) { d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; }
static inline void copyVec4(f32 *d, f32 *s) { d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3]; }

/* one step of a bone's motion script */
typedef struct BoneCmd { u8 op; u8 flags; s16 idx; f32 x, y, z; } BoneCmd;
typedef struct BonePose { Vec4F pos; Vec4F rot; Vec4F scale; } BonePose;
typedef struct BoneEnt {
    u32 flags;
    f32 rot[4];
    f32 scale[4];
    f32 pos[4];
    u8 pad34[0x40];
    f32 mtx[12];
    u8 padA4[4];
    s32 jobj;
    u8 padAC[8];
} BoneEnt;

static inline f32 wrapAngle(f32 a) {
    if (a < -180.0f) {
        a += 360.0f;
    } else if (a > 180.0f) {
        a -= 360.0f;
    }
    return a;
}

static inline void wrapAngleP(f32 *a) {
    if (*a < -180.0f) {
        *a += 360.0f;
    } else if (*a > 180.0f) {
        *a -= 360.0f;
    }
}

static inline f32 absAngle(f32 a) {
    u32 *bits = (u32 *)&a;
    *bits &= 0x7FFFFFFF;
    return a;
}

static inline void clampAbs(f32 *v, f32 lim) {
    if (*v < -lim) {
        *v = -lim;
    } else if (*v > lim) {
        *v = lim;
    }
}

/* keep a rotation from going past the command's limit, whichever side of zero it is on */
static inline f32 limitCmdRot(f32 a, BoneCmd *cmd) {
    if (a <= 0.0f) {
        if (a <= 0.01 * cmd->y) {
            a = 0.01 * cmd->y;
        }
    } else {
        if (a >= 0.01 * cmd->y) {
            a = 0.01 * cmd->y;
        }
    }
    return a;
}

/* bring an angle that is at most one turn off back to -180..180 */
#define WRAP_ANGLE(a) wrapAngleP(&(a))

#define randRange(lo, hi) ((lo) + ((hi) - (lo)) * (f32)(s32)HSD_Rand() / 65536.0f)

#define randRangeInt(lo, hi) ((lo) + ((hi) - (lo)) * (u16)HSD_Rand() / 65536)

typedef struct Unk911F8 { struct Unk911F8 *prev; struct Unk911F8 *next; s32 a; u32 flags; s32 (*cb)(void); } Unk911F8;
extern char lbl_801AA480[];
void fn_800B7170(s32 *arg0);
typedef struct Chan80 { s32 a; s32 b; char pad[0x78]; } Chan80;
extern f32 *lbl_801FF46C;
extern char lbl_801A8760[];
extern int fn_80007870();
extern u8 lbl_801A8D78[];
extern void PSMTXIdentity(void *);
extern void __assert(void *, int, void *);
extern void PSMTXCopy(void *, void *);
typedef struct EVt { u8 pad[0x40]; void *f40; } EVt;
typedef struct EObj { EVt *vt; u8 pad4[0x10]; u32 f14; void *f18; u8 pad1C[0x68]; void *f84; } EObj;
s32 fn_80006854(f32 x, f32 y);
extern f32 *lbl_801FF46C;
extern f32 *lbl_801FF46C;
void fn_800077F8();
int fn_80007870();
extern void fn_800077F8(void *, s32);
extern void PSMTXCopy(void *dst, void *src);
void PSMTXIdentity(void *);

G16 *fn_80016DE4(s32 arg0, O16 *arg1);
void fn_80017030(u8 *arg0, u8 *arg1);
f32 fn_80017730(LstHead *arg0);
void *fn_80017C74(char *arg0, s32 arg1, s32 arg2, s32 arg3, LstHead *arg4);
extern f32 PSVECMag(void *);
extern u32 HSD_Rand();
extern u32 HSD_Rand();
f32 PSVECMag(void *);
extern s32 fn_800911F8(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
void fn_80094694(EObj *o);
extern void fn_800B0A8C(void *, void *);
extern s32 fn_800B10FC(s32);
extern void fn_800B7188(s32);
extern void fn_800B71A8(void *, s32, s32);
extern void fn_800B71C4(void *, s32, s32);
extern void fn_800B7DA8(void *, void *);
void fn_800B08DC(void *, u8, void *);
extern void fn_800B083C(f32 *);
void fn_800B083C(f32 *v);
void fn_800B0850(f32 *v);
void fn_800B0868(f32 *v);
void fn_800B08DC(void *arg0, u8 arg1, void *arg2);
void fn_800B0974(f32 *arg0, f32 *arg1, f32 lo, f32 hi);
void fn_800B0A8C(void *arg0, void *arg1);
void fn_800B0AA8(f32 *arg0);
void fn_800B0AD8(void *arg0, f32 farg0, f32 farg1, f32 farg2);
void fn_800B0BC8(f32 *out, void *a, f32 *v);
s32 fn_800B0D54(f32 *arg0, f32 *arg1, u8 arg2);
s32 fn_800B10FC(s32 arg0);
f32 fn_800B6EF8(void *arg0);
void fn_800B6F44(f32 *out, f32 x);
s32 fn_800B7768(f32 *a, f32 *b, f32 f);
void fn_800B77AC(f32 *a, f32 *b, f32 *c, f32 t);
void fn_800B783C(f32 *a, f32 *b, f32 *c, f32 t);
void fn_800B78F8(f32 *arg0, f32 *arg1);
void fn_800B7AA0(f32 *in, f32 *out);
void fn_800B7D38(void *arg0, void *arg1);
s32 fn_800B7E0C(f32 *a, f32 f1, f32 f2);
void fn_800B7E44(f32 *o, f32 *s, f32 t);
void fn_800B0884(f32 *v);
void fn_800B0ABC(void *arg0, void *arg1);
void fn_800B0C64(f32 *out, f32 *m, f32 *v);
void fn_800B0F20(f32 *arg0, f32 *arg1);
void fn_800B1038(f32 *out, f32 *in);
extern void *fn_80046868(s32);
extern void HSD_CObjGetEyePosition(void *, void *);
extern void PSMTXInverse(void *, void *);
extern f32 lbl_80197548[4];

/* vector from the bone to its target joint, or to the camera when it has none */
static inline void boneLookVec(BoneEnt *q, BoneSlot *p, f32 *v, f32 *w) {
    extern s32 lbl_801FF780;
    if (!(lbl_801FF780 & 1) && p->f10 != 0) {
        fn_800B0A8C((void *)fn_800B10FC(q->jobj), v);
        fn_800B0A8C((void *)fn_800B10FC(p->f10), w);
        Vec3Sub((Vec3F *)v, (Vec3F *)w, (Vec3F *)v);
    } else {
        fn_800B0A8C((void *)fn_800B10FC(q->jobj), v);
        HSD_CObjGetEyePosition(fn_80046868(0), w);
        Vec3Sub((Vec3F *)v, (Vec3F *)w, (Vec3F *)v);
    }
}

void fn_800B3848(BoneModel *model, BoneSlot *bones, BoneEnt *ents, s32 idx) {
    extern s32 lbl_801FF780;
    extern u8 *lbl_801FF778;
    extern f32 lbl_801FF77C;
    s16 *ids;
    f32 ang[4];
    f32 dir[4];
    f32 a;
    f32 b;
    f32 *g = lbl_80197548;
    BoneEnt *q = &ents[idx];
    BoneSlot *p = &bones[idx];
    BoneCmd *cmd = (BoneCmd *)p->f8;
    s32 done = 0;
    f32 *mtx0 = (f32 *)(lbl_801A8D78 + 0xC60);
    s32 last = -1;

    for (;; cmd++) {
        if (last != cmd->idx) {
            done = 0;
            last = cmd->idx;
        }
        if ((cmd->op & 0xC0) == 0x40 && !(done & 1)) {
            if (ents[cmd->idx].pos[0] < 0.0f) {
                if (ents[cmd->idx].pos[2] < 0.0f) {
                    a = -1.0f + (-1.0f - ents[cmd->idx].pos[2]);
                } else {
                    a = 1.0f + (1.0f - ents[cmd->idx].pos[2]);
                }
                if (ents[cmd->idx].pos[1] < 0.0f) {
                    b = -1.0f + (-1.0f - ents[cmd->idx].pos[1]);
                } else {
                    b = 1.0f + (1.0f - ents[cmd->idx].pos[1]);
                }
            } else {
                a = ents[cmd->idx].pos[2];
                b = ents[cmd->idx].pos[1];
            }
            done |= 1;
        } else if ((cmd->op & 0x80) && !(done & 2)) {
            fn_800B78F8(ang, ents[cmd->idx].pos);
            done |= 2;
        }
        if ((cmd->op & 0xC0) == 0xC0 && !(done & 4)) {
            Vec3Add((Vec3F *)dir, (Vec3F *)ents[cmd->idx].pos, (Vec3F *)&g[8]);
            Vec3Scale((Vec3F *)dir, 0.5f);
            fn_800B7AA0(dir, mtx0);
            Vec4Set((Vec4F *)dir, ang[0] * cmd->x, 0.0f, 0.0f, 0.0f);
            fn_800B0BC8(dir, mtx0, dir);
            done |= 4;
        }

        switch (cmd->op) {
        case 1:
            q->pos[3] = cmd->x * ents[cmd->idx].pos[3];
            if (cmd->y || cmd->z) {
                f32 v[4];
                fn_800B78F8(v, ents[cmd->idx].pos);
                v[0] *= 0.5f * (cmd->y + cmd->z);
                v[3] = q->pos[3];
                fn_800B7A10(q->pos, v);
            }
            break;
        case 2:
            copyVec4(q->pos, ents[cmd->idx].pos);
            break;
        case 3:
            if (q->flags & 1) {
                f32 v[4];
                f32 w[4];
                f32 m[12];
                void *mtx;
                f32 y;
                f32 k;
                if (!(lbl_801FF780 & 1) && p->f10 != 0) {
                    fn_800B0A8C((void *)fn_800B10FC(q->jobj), v);
                    fn_800B0A8C((void *)fn_800B10FC(p->f10), w);
                    Vec3Sub((Vec3F *)v, (Vec3F *)w, (Vec3F *)v);
                } else {
                    fn_800B0A8C((void *)fn_800B10FC(q->jobj), v);
                    HSD_CObjGetEyePosition(fn_80046868(0), w);
                    Vec3Sub((Vec3F *)v, (Vec3F *)w, (Vec3F *)v);
                }
                fn_800B0D54(v, v, 0x79);
                mtx = (void *)fn_800B10FC(ents[cmd->idx].jobj);
                PSMTXConcat(mtx, q->mtx, m);
                PSMTXInverse(m, m);
                fn_800B0AA8(m);
                fn_800B0884(w);
                fn_800B0BC8(w, m, w);
                w[3] = 0.75f * q->pos[3];
                fn_800B7AA0(w, m);
                PSMTXConcat(mtx, m, m);
                PSMTXInverse(m, m);
                fn_800B0AA8(m);
                fn_800B0BC8(v, m, v);
                fn_800B0F20(v, v);
                y = v[1];
                if (p->h5C[0] == 0 && __abs(*(s32 *)(lbl_801FF778 + 0x19C)) < 0x1000 && fabs_bits(y) > 110.0f) {
                    if (y < 0.0f) {
                        y = 0.25f * (-180.0f - y);
                    } else {
                        y = 0.25f * (180.0f - y);
                    }
                } else if (y > 85.0f) {
                    y = 85.0f;
                } else if (y < -85.0f) {
                    y = -85.0f;
                }
                if (fabs_bits(v[1]) > 85.0f) {
                    k = 85.0f / fabs_bits(v[1]);
                } else {
                    k = 1.0f;
                }
                v[0] *= 1.25f;
                v[1] = 0.0f;
                fn_800B1038(v, v);
                Vec3Scale((Vec3F *)v, k);
                Vec3Add((Vec3F *)v, (Vec3F *)v, (Vec3F *)w);
                fn_800B0D54(v, v, 0x78);
                v[3] = y;
                Vec4Add((Vec4F *)v, (Vec4F *)v, (Vec4F *)&g[4]);
                Vec4Scale((Vec4F *)v, 0.5f);
                if (*(u32 *)(lbl_801FF778 + 0x124) & 0x40000000) {
                    copyVec4(q->pos, v);
                } else {
                    Vec4Sub((Vec4F *)v, (Vec4F *)v, (Vec4F *)q->pos);
                    Vec4Scale((Vec4F *)v, 0.25f);
                    Vec4Add((Vec4F *)q->pos, (Vec4F *)q->pos, (Vec4F *)v);
                }
            }
            break;
        case 4: {
            f32 m[12];
            f32 m2[12];
            f32 v[4];
            f32 w[4];
            f32 h;
            PSMTXConcat((void *)fn_800B10FC(p->f50), q->mtx, m);
            PSMTXIdentity(m2);
            h = 0.1 * p->f6C[3];
            if (h < 0.1) {
                h = 1.3f;
            }
            fn_800B0AD8(m2, h, 0.0f, 0.0f);
            PSMTXConcat(m, m2, m2);
            if (m2[7] < lbl_801FF77C) {
                void *mtx = (void *)fn_800B10FC(q->jobj);
                PSMTXIdentity(m);
                fn_800B0AD8(m, h, 0.0f, 0.0f);
                PSMTXConcat(mtx, m, m);
                PSMTXConcat((void *)fn_800B10FC(p->f50), q->mtx, m2);
                PSMTXInverse(m2, m2);
                fn_800B0AA8(m2);
                fn_800B0A8C(mtx, v);
                fn_800B0A8C(m, w);
                v[1] = w[1] = (f32)(f64)lbl_801FF77C;
                Vec3Sub((Vec3F *)v, (Vec3F *)w, (Vec3F *)v);
                fn_800B0D54(v, v, 0x78);
                fn_800B0BC8(v, m2, v);
                v[2] = 0.0f;
                if (v[1] > 0.0f) {
                    v[1] = 0.0f;
                }
                copyVec3(q->pos, v);
                fn_800B78F8(v, q->pos);
                if (v[0] > 85.0f) {
                    v[0] = 85.0f;
                }
                v[3] = 0.0f;
                fn_800B7A10(q->pos, v);
            } else if (q->pos[1] || q->pos[2]) {
                Vec3Sub((Vec3F *)v, (Vec3F *)&g[4], (Vec3F *)q->pos);
                Vec3Scale((Vec3F *)v, 0.375f);
                Vec3Add((Vec3F *)q->pos, (Vec3F *)q->pos, (Vec3F *)v);
            }
            break;
        }
        case 5:
            if ((q->flags & 1) && !(p->flags & 0x10000) && !(bones[(s32)cmd->z].flags & 0x90000) && !(lbl_801FF780 & 2)) {
                if (p->f0 & 0x400) {
                    switch (p->f5A) {
                    case 0:
                        if (p->h5C[0] != 0) {
                            p->h5C[0]--;
                        } else {
                            p->f6C[0] += (p->f6C[1] - p->f6C[0]) / p->h5C[1];
                            if (--p->h5C[1] == 0) {
                                p->f6C[0] = p->f6C[1];
                                p->h5C[0] = p->h5C[2];
                                p->f5A++;
                            }
                        }
                        break;
                    case 1:
                        if (p->h5C[0] != 0) {
                            p->h5C[0]--;
                        } else {
                            p->h5C[0] = p->h5C[3];
                            p->f5A = 0;
                            p->f0 &= ~0x400;
                        }
                        break;
                    default:
                        p->f6C[0] = 0.0f;
                        break;
                    }
                    fn_800B6F44(q->pos, p->f6C[0]);
                } else {
                    BonePose *pose = (BonePose *)bones[1].f10;
                    if (pose != NULL) {
                        f32 v[4];
                        Vec4Sub((Vec4F *)v, &pose[3].pos, (Vec4F *)q->pos);
                        Vec4Scale((Vec4F *)v, cmd->y);
                        Vec4Add((Vec4F *)q->pos, (Vec4F *)q->pos, (Vec4F *)v);
                        p->f6C[0] = fn_800B6EF8(q->pos);
                    } else {
                        p->f6C[0] += -p->f6C[0] * cmd->y;
                        fn_800B6F44(q->pos, p->f6C[0]);
                    }
                }
            } else {
                if (p->f5A != 0) {
                    p->f5A = 0;
                }
                p->f6C[0] = fn_800B6EF8(q->pos);
            }
            break;
        case 6:
            if (!(p->flags & 0x20000) && !(lbl_801FF780 & 2)) {
                if (cmd->idx >= 0 || !(bones[__abs(cmd->idx)].flags & 0x20000)) {
                    if (p->f0 & 0x800) {
                        p->f6C[0] += 0.5f * (p->f6C[1] - p->f6C[0]);
                        fn_800B6F44(q->pos, p->f6C[0]);
                    } else {
                        if (p->h5C[0] == 0) {
                            if (cmd->idx < 0) {
                                p->h5C[0] = bones[__abs(cmd->idx)].h5C[0];
                            } else {
                                p->h5C[0] = cmd->idx + (s32)randRange(-cmd->z, cmd->z);
                            }
                            if (p->f5A == 0) {
                                p->f5A = 1;
                            }
                        } else {
                            p->h5C[0]--;
                        }
                        if (p->f5A != 0) {
                            p->f6C[0] += 0.5f * (cmd->x - p->f6C[0]);
                            if (fabs_bits(cmd->x - p->f6C[0]) < 1.0f) {
                                p->f5A = 0;
                            }
                            fn_800B6F44(q->pos, p->f6C[0]);
                        } else {
                            BonePose *pose = (BonePose *)bones[1].f10;
                            if (pose != NULL) {
                                f32 v[4];
                                s32 i;
                                for (i = 0; i < 13; i++) {
                                    if (idx == i + 0x5A) {
                                        break;
                                    }
                                }
                                Vec4Sub((Vec4F *)v, &pose[i].pos, (Vec4F *)q->pos);
                                Vec4Scale((Vec4F *)v, 0.5f);
                                Vec4Add((Vec4F *)q->pos, (Vec4F *)q->pos, (Vec4F *)v);
                                p->f6C[0] = fn_800B6EF8(q->pos);
                            } else {
                                p->f6C[0] += 0.5f * (cmd->y - p->f6C[0]);
                                fn_800B6F44(q->pos, p->f6C[0]);
                            }
                        }
                    }
                } else {
                    if (p->f5A != 0) {
                        p->f5A = 0;
                    }
                    p->f6C[0] = fn_800B6EF8(q->pos);
                }
            } else {
                if (p->f5A != 0) {
                    p->f5A = 0;
                }
                p->f6C[0] = fn_800B6EF8(q->pos);
            }
            break;
        case 7:
            if (q->flags & 1) {
                f32 v[4];
                f32 w[4];
                f32 m[12];
                if (p->flags & 0x4000000) {
                    Vec3Sub((Vec3F *)v, (Vec3F *)&g[4], (Vec3F *)q->pos);
                    Vec3Scale((Vec3F *)v, 0.75f);
                    Vec3Add((Vec3F *)q->pos, (Vec3F *)q->pos, (Vec3F *)v);
                } else {
                    if (!(lbl_801FF780 & 1) && p->f10 != 0) {
                        fn_800B0A8C((void *)fn_800B10FC(q->jobj), v);
                        fn_800B0A8C((void *)fn_800B10FC(p->f10), w);
                        Vec3Sub((Vec3F *)v, (Vec3F *)w, (Vec3F *)v);
                    } else {
                        fn_800B0A8C((void *)fn_800B10FC(q->jobj), v);
                        HSD_CObjGetEyePosition(fn_80046868(0), w);
                        Vec3Sub((Vec3F *)v, (Vec3F *)w, (Vec3F *)v);
                    }
                    fn_800B0D54(v, v, 0x78);
                    PSMTXConcat((void *)fn_800B10FC(p->f50), q->mtx, m);
                    PSMTXInverse(m, m);
                    fn_800B0AA8(m);
                    fn_800B0BC8(v, m, v);
                    Vec3Add((Vec3F *)v, (Vec3F *)&g[4], (Vec3F *)v);
                    Vec3Scale((Vec3F *)v, 0.5f);
                    fn_800B0D54(v, v, 0x78);
                    v[0] = fabs_bits(v[0]);
                    if (v[0] < 0.5f) {
                        v[0] = 0.5f;
                    }
                    clampAbs(&v[2], cmd->x);
                    clampAbs(&v[1], cmd->y);
                    fn_800B0D54(v, v, 0x78);
                    Vec3Sub((Vec3F *)v, (Vec3F *)v, (Vec3F *)q->pos);
                    Vec3Add((Vec3F *)q->pos, (Vec3F *)q->pos, (Vec3F *)v);
                }
            } else if (!(p->f0 & 0x80)) {
                f32 v[4];
                Vec3Sub((Vec3F *)v, (Vec3F *)p->f34, (Vec3F *)q->pos);
                Vec3Scale((Vec3F *)v, 0.5f);
                Vec3Add((Vec3F *)q->pos, (Vec3F *)q->pos, (Vec3F *)v);
            }
            break;
        case 8:
            if (!(p->flags & 0x40000)) {
                f32 v[4];
                s32 on = 0;
                f32 rate = 0.25f;
                s32 other;
                if (cmd->idx < 0) {
                    other = __abs(cmd->idx);
                    if (!(bones[other].flags & 0x40000)) {
                        on = 1;
                        if (bones[other].f0 & 0x1000) {
                            on = 2;
                        }
                        if (bones[other].f6C[0]) {
                            if (p->f5A != 0) {
                                rate = bones[other].f6C[0] + bones[other].f6C[1];
                            } else {
                                rate = bones[other].f6C[0] + bones[other].f6C[2];
                            }
                        }
                        if (bones[other].h5C[1] != 0) {
                            bones[other].h5C[1]--;
                            if (bones[other].h5C[1] == 0) {
                                bones[other].f0 &= ~0x1000;
                            }
                        }
                        q->scale[0] += 0.25f * (bones[other].f6C[3] - q->scale[0]);
                    }
                } else {
                    on = 1;
                    if (p->f6C[0]) {
                        rate = p->f6C[0];
                    }
                    q->scale[0] += 0.25f * (p->f6C[3] - q->scale[0]);
                }
                if (on != 0) {
                    if (p->f0 & 0x1000) {
                        on++;
                    }
                    if (p->h5C[1] != 0) {
                        p->h5C[1]--;
                        if (p->h5C[1] == 0) {
                            p->f0 &= ~0x1000;
                        }
                    }
                    if (on > 1) {
                        if (p->h5C[0] == 0) {
                            if (cmd->idx < 0) {
                                p->h5C[0] = (s16)(bones[other].h5C[0] + bones[other].h5C[2]);
                            } else {
                                p->h5C[0] = cmd->idx + (s32)randRange(-cmd->z, cmd->z);
                            }
                            p->f5A ^= 1;
                        } else {
                            p->h5C[0]--;
                        }
                        if (p->f5A != 0) {
                            v[0] = p->f24[0] - q->pos[0];
                            v[1] = p->f24[1] - q->pos[1];
                            v[2] = p->f24[2] - q->pos[2];
                        } else {
                            v[0] = p->f34[0] - q->pos[0];
                            v[1] = p->f34[1] - q->pos[1];
                            v[2] = p->f34[2] - q->pos[2];
                        }
                        Vec3Scale((Vec3F *)v, rate);
                        Vec3Add((Vec3F *)q->pos, (Vec3F *)q->pos, (Vec3F *)v);
                    } else {
                        if (p->f5A != 0) {
                            p->f5A = 0;
                        }
                        Vec4Set((Vec4F *)v, cmd->x, cmd->y, 0.0f, cmd->z);
                        fn_800B7A10(v, v);
                        Vec4Sub((Vec4F *)v, (Vec4F *)v, (Vec4F *)q->pos);
                        Vec4Scale((Vec4F *)v, 0.125f);
                        Vec4Add((Vec4F *)q->pos, (Vec4F *)q->pos, (Vec4F *)v);
                    }
                }
            }
            break;
        case 0xA:
            if (q->flags & 1) {
                f32 v[4];
                Vec3Sub((Vec3F *)v, (Vec3F *)&g[4], (Vec3F *)q->pos);
                Vec3Scale((Vec3F *)v, 0.25f);
                Vec3Add((Vec3F *)q->pos, (Vec3F *)q->pos, (Vec3F *)v);
                q->rot[0] += 0.25 * (0.1 * -cmd->x - q->rot[0]);
            }
            break;
        case 0xD: {
            f32 v[4];
            f32 w[4];
            f32 lim = fabs_bits(cmd->x);
            f32 d;
            fn_800B78F8(v, q->pos);
            fn_800B78F8(w, ents[cmd->idx].pos);
            if (cmd->x < 0.0f) {
                d = 180.0f + cmd->y;
                WRAP_ANGLE(d);
                d = w[1] - d;
            } else {
                d = w[1] - cmd->y;
            }
            WRAP_ANGLE(d);
            d = fabs_bits(d);
            if (d <= lim) {
                switch (cmd->flags & 3) {
                case 2:
                    w[0] *= 1.5f;
                    break;
                case 3:
                    w[0] *= 1.5f;
                case 1:
                    d *= d / lim;
                    break;
                }
                switch (cmd->flags & 0xC) {
                case 4:
                    w[0] *= 1.25f;
                    break;
                case 8:
                    w[0] *= 1.5f;
                    break;
                case 0xC:
                    w[0] *= 2.0f;
                    break;
                }
                d = w[0] * (1.0f - d / lim);
                if ((cmd->flags & 0x10) && d > 90.0f) {
                    d = 90.0f;
                }
                if (cmd->flags & 0x20) {
                    d *= 0.5f;
                }
                if (cmd->flags & 0x80) {
                    v[0] = d;
                } else {
                    v[0] += 0.5f * (d - v[0]);
                }
                if (cmd->x < 0.0f && (cmd->flags & 0x40)) {
                    d = 180.0f + cmd->z;
                    WRAP_ANGLE(d);
                } else {
                    d = cmd->z;
                }
                if (cmd->flags & 0x80) {
                    v[1] = d;
                    fn_800B7A10(q->pos, v);
                } else {
                    v[1] += 0.25f * (d - v[1]);
                    fn_800B7A10(q->pos, v);
                }
            } else if (cmd->flags & 0x80) {
                Vec3Sub((Vec3F *)v, (Vec3F *)&g[4], (Vec3F *)q->pos);
                Vec3Scale((Vec3F *)v, 0.5f);
                Vec3Add((Vec3F *)q->pos, (Vec3F *)q->pos, (Vec3F *)v);
            }
            break;
        }
        case 0x11:
            if (q->flags & 1) {
                if (q->flags & 0xC00) {
                    s32 up;
                    f32 v[4];
                    f32 lim;
                    f32 d;
                    fn_800B78F8(v, q->pos);
                    if (q->flags & 0x400) {
                        lim = cmd->x;
                        d = 180.0f + cmd->z;
                        if (d < -180.0f) {
                            d += 360.0f;
                        } else if (d > 180.0f) {
                            d -= 360.0f;
                        }
                        if (q->flags & 0x800) {
                            q->flags &= ~0x800;
                            p->flags &= ~0x800000;
                        }
                    } else {
                        lim = cmd->y;
                        d = cmd->z;
                    }
                    if (p->flags & 0x800000) {
                        up = 1;
                    } else if (d < 0.0f || 180.0f == d) {
                        if (v[1] < 0.0f) {
                            up = 1;
                        } else {
                            up = 0;
                        }
                    } else {
                        if (v[1] < 0.0f) {
                            up = 0;
                        } else {
                            up = 1;
                        }
                    }
                    if (up) {
                        p->f6C[0] += 30.0f;
                        if (p->f6C[0] >= lim) {
                            p->f6C[0] = lim;
                            q->flags &= ~0xC00;
                            p->flags &= ~0x800000;
                        }
                    } else {
                        p->f6C[0] -= 30.0f;
                        if (p->f6C[0] <= 0.0f) {
                            p->f6C[0] = -p->f6C[0];
                            p->flags |= 0x800000;
                        } else {
                            d = 180.0f + d;
                            if (d < -180.0f) {
                                d += 360.0f;
                            } else if (d > 180.0f) {
                                d -= 360.0f;
                            }
                        }
                    }
                    Vec4Set((Vec4F *)v, p->f6C[0], d, 0.0f, 0.0f);
                    fn_800B7A10(q->pos, v);
                }
            } else {
                f32 v[4];
                fn_800B78F8(v, q->pos);
                p->f6C[0] = v[0];
            }
            break;
        case 0x16:
            if (q->flags & 1) {
                f32 v[4];
                f32 w[4];
                f32 t;
                Vec4Set((Vec4F *)w, cmd->x, cmd->y, 0.0f, cmd->idx);
                if (cmd->flags & 8) {
                    fn_800B7A10(w, w);
                } else {
                    fn_800B78F8(v, q->pos);
                    if (cmd->flags & 1) {
                        v[1] = cmd->y;
                    }
                }
                if (cmd->flags & 4) {
                    if (cmd->flags & 8) {
                        fn_800B783C(q->pos, w, q->pos, cmd->z);
                    } else {
                        fn_800B783C(v, w, v, cmd->z);
                    }
                } else {
                    if (p->h5C[0] != 0) {
                        p->f6C[0] = cmd->z;
                        p->h5C[0] = 0;
                    }
                    if (p->f6C[0]) {
                        if (fn_800B7768(&p->f6C[0], &t, 1.0f)) {
                            Vec4Copy((Vec4F *)v, (Vec4F *)w);
                        } else if (cmd->flags & 8) {
                            fn_800B783C(q->pos, w, q->pos, t);
                        } else {
                            fn_800B783C(v, w, v, t);
                        }
                    }
                }
                if (!(cmd->flags & 8)) {
                    fn_800B7A10(q->pos, v);
                }
            } else if (cmd->flags & 2) {
                if (cmd->flags & 4) {
                    fn_800B783C(q->pos, &g[4], q->pos, cmd->z);
                } else {
                    fn_800B783C(q->pos, &g[4], q->pos, 0.25f);
                }
            }
            break;
        case 0x17: {
            f32 v[4];
            f32 t;
            if (!(cmd->flags & 0x10)) {
                if (q->flags & 1) {
                    Vec4Set((Vec4F *)v, cmd->x, cmd->y, cmd->z, 0.0f);
                    fn_800B77AC(q->scale, v, q->scale, 0.25f);
                } else if (cmd->flags & 1) {
                    Vec4Set((Vec4F *)v, 1.0f, 1.0f, 1.0f, 0.0f);
                    fn_800B77AC(q->scale, v, q->scale, 0.25f);
                }
            } else {
                if (q->flags & 1) {
                    if (p->f6C[0]) {
                        Vec4Set((Vec4F *)v, cmd->x, cmd->y, cmd->z, 0.0f);
                        if (fn_800B7768(&p->f6C[0], &t, 1.0f)) {
                            copyVec4(q->scale, v);
                        } else {
                            fn_800B77AC(q->scale, v, q->scale, t);
                        }
                    }
                } else {
                    if (p->f6C[0]) {
                        Vec4Set((Vec4F *)v, 1.0f, 1.0f, 1.0f, 0.0f);
                        if (fn_800B7768(&p->f6C[0], &t, 1.0f)) {
                            copyVec4(q->scale, v);
                        } else {
                            fn_800B77AC(q->scale, v, q->scale, t);
                        }
                    }
                }
            }
            break;
        }
        case 0x18:
            if (p->h5C[0] == 0) {
                p->h5C[0] = cmd->idx;
                p->f24[0] += cmd->x * randRange(-1.0f, 1.0f);
                p->f24[1] += cmd->y * randRange(-1.0f, 1.0f);
                p->f24[2] += cmd->z * randRange(-1.0f, 1.0f);
            } else {
                p->h5C[0]--;
            }
            break;
        case 0x19:
            switch (cmd->idx) {
            default:
                if (cmd->idx < 8) {
                    p->h5C[cmd->idx] = cmd->z + randRange(cmd->x, cmd->y);
                }
                break;
            case 8:
                p->f58 = cmd->z + randRange(cmd->x, cmd->y);
                break;
            case 9:
                p->f5A = cmd->z + randRange(cmd->x, cmd->y);
                break;
            }
            break;
        case 0x1A:
            if (cmd->idx != 4) {
                if (cmd->idx < 4) {
                    p->f6C[cmd->idx] = cmd->z + randRange(cmd->x, cmd->y);
                }
            } else {
                p->f54 = cmd->z + randRange(cmd->x, cmd->y);
            }
            break;
        case 0x1B:
            if (p->h5C[0] == 0) {
                f32 v[4];
                if ((HSD_Rand() & 7) == 0) {
                    p->h5C[0] = cmd->x;
                } else {
                    p->h5C[0] = randRange(cmd->x, cmd->y);
                }
                if (cmd->z < 0.0f) {
                    Vec4Set((Vec4F *)v, -cmd->z, 180.0f, 0.0f, 0.0f);
                } else {
                    Vec4Set((Vec4F *)v, cmd->z, 0.0f, 0.0f, 0.0f);
                }
                fn_800B7A10(q->pos, v);
            } else {
                p->h5C[0]--;
            }
            fn_800B77AC(q->pos, &g[4], q->pos, 0.25f);
            break;
        case 0x1C:
            if (p->h5C[0] == 0) {
                f32 v[4];
                s32 x;
                s32 y;
                s32 range;
                if ((HSD_Rand() & 7) == 0) {
                    p->h5C[0] = cmd->x;
                } else {
                    p->h5C[0] = randRange(cmd->x, cmd->y);
                }
                x = randRangeInt(0, cmd->flags);
                range = cmd->idx;
                y = randRangeInt(-range, range);
                Vec4Set((Vec4F *)v, x, y, 0.0f, 0.0f);
                fn_800B7A10(q->pos, v);
            } else {
                p->h5C[0]--;
            }
            fn_800B77AC(q->pos, &g[4], q->pos, 0.02f);
            break;
        case 0x20: {
            BonePose *pose = (BonePose *)p->f10;
            f32 *time = p->f34;
            f32 *end = &p->f34[1];
            f32 *step = &p->f34[2];
            if (pose != NULL && p->f34[0] >= 0.0f) {
                s32 i;
                s32 n;
                if (fn_800B7E0C(time, *end, *step)) {
                    ids = (s16 *)&g[0x130];
                    for (i = n = 0; i < 13; i++) {
                        if ((p->flags & 0x80000) && i + 0x5A == ids[n]) {
                            n++;
                        } else {
                            fn_800B7D38(&model->ents[i + 0x5A], &pose[i + p->h5C[5] * 13]);
                        }
                    }
                    *time = -1.0f;
                } else {
                    f32 dt = *end - *time;
                    ids = (s16 *)&g[0x130];
                    for (i = n = 0; i < 13; i++) {
                        if ((p->flags & 0x80000) && i + 0x5A == ids[n]) {
                            n++;
                        } else {
                            fn_800B7E44((f32 *)&model->ents[i + 0x5A], (f32 *)&pose[i + p->h5C[5] * 13], dt);
                        }
                    }
                }
            }
            break;
        }
        case 0x21: {
            BonePose *pose = (BonePose *)p->f10;
            Vec4F *track = (Vec4F *)p->w7C[0];
            f32 *t = p->f24;
            f32 *tEnd = &p->f24[1];
            f32 *tStep = &p->f24[2];
            f32 *frame = &p->f24[3];
            if (p->flags & 0x80000) {
                s32 i;
                s32 n;
                s32 k;
                if (p->flags & 0x400000) {
                    if (pose != NULL) {
                        k = p->h5C[2];
                        ids = (s16 *)&g[0x130];
                        for (i = n = 0; i < 13; i++) {
                            if (i + 0x5A == ids[n]) {
                                f32 v[4];
                                Vec4Sub((Vec4F *)v, &pose[k * 13 + i].pos, (Vec4F *)((BoneEnt *)model->ents)[i + 0x5A].pos);
                                Vec4Scale((Vec4F *)v, 0.25f);
                                Vec4Add((Vec4F *)((BoneEnt *)model->ents)[i + 0x5A].pos, (Vec4F *)((BoneEnt *)model->ents)[i + 0x5A].pos, (Vec4F *)v);
                                Vec3Sub((Vec3F *)v, (Vec3F *)&pose[k * 13 + i].scale, (Vec3F *)((BoneEnt *)model->ents)[i + 0x5A].scale);
                                Vec3Scale((Vec3F *)v, 0.25f);
                                Vec3Add((Vec3F *)((BoneEnt *)model->ents)[i + 0x5A].scale, (Vec3F *)((BoneEnt *)model->ents)[i + 0x5A].scale, (Vec3F *)v);
                                Vec3Sub((Vec3F *)v, (Vec3F *)&pose[k * 13 + i].rot, (Vec3F *)((BoneEnt *)model->ents)[i + 0x5A].rot);
                                Vec3Scale((Vec3F *)v, 0.25f);
                                Vec3Add((Vec3F *)((BoneEnt *)model->ents)[i + 0x5A].rot, (Vec3F *)((BoneEnt *)model->ents)[i + 0x5A].rot, (Vec3F *)v);
                                ((BoneEnt *)model->ents)[i + 0x5A].flags |= 0x1C0;
                                n++;
                            }
                        }
                    }
                } else if (pose != NULL && track != NULL && p->h5C[7] != 0 && p->h5C[1] < p->h5C[7] && p->f24[0] >= 0.0f) {
                    f32 dt = *tEnd - *t;
                    if (*frame < 0.0f) {
                        k = p->h5C[4];
                    } else {
                        k = *frame;
                        if ((p->flags & 0x1000000) && track[p->h5C[1]].x > 0.0f) {
                            k += p->h5C[3];
                        }
                        if (k >= 16) {
                            k -= 16;
                        }
                    }
                    if (fn_800B7E0C(t, *tEnd, *tStep)) {
                        ids = (s16 *)&g[0x130];
                        for (i = n = 0; i < 13; i++) {
                            if (i + 0x5A == ids[n]) {
                                fn_800B7D38(&model->ents[i + 0x5A], &pose[k * 13 + i]);
                                n++;
                            }
                        }
                        p->h5C[1]++;
                        p->h5C[4] = k;
                        if (p->h5C[1] < p->h5C[7]) {
                            p->h5C[3] = HSD_Rand() & 3;
                            Vec4Copy((Vec4F *)p->f24, &track[p->h5C[1]]);
                            *t = 0.0f;
                        } else {
                            p->h5C[7] = 0;
                            *t = -1.0f;
                            if (p->h5C[6] != 0) {
                                p->flags &= ~0x80000;
                            }
                        }
                    } else {
                        ids = (s16 *)&g[0x130];
                        for (i = n = 0; i < 13; i++) {
                            if (i + 0x5A == ids[n]) {
                                fn_800B7E44((f32 *)&model->ents[i + 0x5A], (f32 *)&pose[k * 13 + i], dt);
                                n++;
                            }
                        }
                    }
                }
            }
            break;
        }
        case 0x22: {
            BonePose *pose = (BonePose *)p->f10;
            f32 *t = p->f34;
            f32 *end = &p->f34[1];
            f32 *step = &p->f34[2];
            if (pose != NULL && p->f34[0] >= 0.0f) {
                s32 i;
                if (fn_800B7E0C(t, *end, *step)) {
                    for (i = 0; i < cmd->flags; i++) {
                        fn_800B7D38(&model->ents[cmd->idx + i], &pose[i + p->h5C[6] * 13]);
                    }
                    *t = -1.0f;
                } else {
                    f32 dt = *end - *t;
                    for (i = 0; i < cmd->flags; i++) {
                        fn_800B7E44((f32 *)&model->ents[cmd->idx + i], (f32 *)&pose[i + p->h5C[6] * 13], dt);
                    }
                }
            }
            break;
        }
        case 0x30: {
            f32 v[4];
            f32 m[12];
            f32 inv[12];
            PSMTXConcat((void *)fn_800B10FC(p->f50), q->mtx, m);
            fn_800B0AA8(m);
            PSMTXInverse(m, inv);
            fn_800B0BC8(v, m, &g[4]);
            Vec3Scale((Vec3F *)v, cmd->z);
            v[1] += cmd->y;
            fn_800B0BC8(v, inv, v);
            fn_800B0D54(v, v, 0x78);
            {
                f32 swing = -(0.575f * (v[1] - 1.0f));
                q->rot[1] += 0.1 * (0.125f * (cmd->x * swing - q->rot[1]));
            }
            break;
        }
        case 0x31: {
            f32 v[4];
            f32 m[12];
            f32 inv[12];
            f32 swing;
            PSMTXConcat((void *)fn_800B10FC(p->f50), q->mtx, m);
            fn_800B0AA8(m);
            PSMTXInverse(m, inv);
            fn_800B0BC8(v, m, &g[4]);
            Vec3Scale((Vec3F *)v, cmd->z);
            v[1] += cmd->y;
            fn_800B0BC8(v, inv, v);
            fn_800B0D54(v, v, 0x78);
            if (v[1] < 0.0f) {
                swing = -(1.15f * v[1]);
                q->rot[1] += 0.1 * (0.125f * (cmd->x * swing - q->rot[1]));
            } else {
                q->rot[1] += 0.1 * (0.125f * -q->rot[1]);
            }
            break;
        }
        case 0x40:
            q->rot[0] = 0.01 * (cmd->x * ents[cmd->idx].pos[3] + 90.0f * a * cmd->y + 90.0f * b * cmd->z);
            break;
        case 0x41:
            q->rot[1] = -(0.01 * (cmd->x * ents[cmd->idx].pos[3] + 90.0f * a * cmd->y + 90.0f * b * cmd->z));
            break;
        case 0x42:
            q->rot[2] = -(0.01 * (cmd->x * ents[cmd->idx].pos[3] + 90.0f * a * cmd->y + 90.0f * b * cmd->z));
            break;
        case 0x80:
            q->rot[0] = 0.01 * (ang[0] * cmd->x);
            break;
        case 0x81:
            q->rot[1] = -(0.01 * (ang[0] * cmd->x));
            break;
        case 0x82:
            q->rot[2] = -(0.01 * (ang[0] * cmd->x));
            break;
        case 0x83:
            q->rot[0] = limitCmdRot(0.01 * (ang[0] * cmd->x), cmd);
            break;
        case 0x84:
            q->rot[1] = -limitCmdRot(0.01 * (ang[0] * cmd->x), cmd);
            break;
        case 0x85:
            q->rot[2] = -limitCmdRot(0.01 * (ang[0] * cmd->x), cmd);
            break;
        case 0x90: {
            f32 v[4];
            f32 w[4];
            f32 m[12];
            f32 m2[12];
            f32 s;
            if ((cmd->flags & 0x80) && !(p->flags & 0x200000)) {
                fn_800B0C64(w, q->mtx, &g[4]);
                fn_800B78F8(w, w);
                p->f34[2] = w[0];
                p->f34[3] = w[1];
                p->flags |= 0x200000;
            }
            switch (cmd->flags & 0xC) {
            default:
                s = ang[0];
                break;
            case 4:
                s = 1.25f * ang[0];
                break;
            case 8:
                s = 1.5f * ang[0];
                break;
            case 0xC:
                s = 2.0f * ang[0];
                break;
            }
            fn_800B78F8(v, q->pos);
            switch (cmd->flags & 0x70) {
            case 0: {
                f32 t;
                if (ang[1] < 0.0f) {
                    if (ang[1] < -90.0f) {
                        t = 180.0f + ang[1];
                    } else {
                        t = -ang[1];
                    }
                    v[1] = -cmd->y;
                } else {
                    if (ang[1] > 90.0f) {
                        t = 180.0f - ang[1];
                    } else {
                        t = ang[1];
                    }
                    v[1] = cmd->y;
                }
                v[0] = t / 90.0f * (s * cmd->x);
                break;
            }
            case 0x10: {
                f32 t;
                f32 k;
                f32 d;
                t = fabs_bits(ents[cmd->idx].pos[3]);
                if (t > 90.0f) {
                    t = 180.0f - t;
                }
                k = 1.1f - t / 90.0f;
                d = fabs_bits(cmd->z);
                if (d > 180.0f) {
                    d = -360.0f + d;
                }
                t = fabs_bits(ang[1]);
                if (t > 90.0f) {
                    if (cmd->z >= 0.0f) {
                        d = 180.0f + d;
                        if (d > 180.0f) {
                            d -= 360.0f;
                        }
                    }
                    t = 180.0f - t;
                    v[1] = d;
                    v[0] = (1.0f - t / 90.0f) * (k * (s * cmd->y));
                } else {
                    v[1] = d;
                    v[0] = (1.0f - t / 90.0f) * (k * (s * cmd->x));
                }
                break;
            }
            case 0x20: {
                f32 t;
                f32 k;
                f32 d;
                t = fabs_bits(ents[cmd->idx].pos[3]);
                if (t > 90.0f) {
                    t = 180.0f - t;
                }
                k = 1.1f - t / 90.0f;
                d = fabs_bits(cmd->z);
                if (d > 180.0f) {
                    d = -360.0f + d;
                }
                t = fabs_bits(ang[1]);
                if (t > 90.0f) {
                    if (cmd->y < 0.0f) {
                        d = d - 90.0f;
                        if (d < -180.0f) {
                            d += 360.0f;
                        }
                    } else {
                        d = 90.0f + d;
                        if (d > 180.0f) {
                            d -= 360.0f;
                        }
                    }
                    t = 180.0f - t;
                    v[1] = d;
                    v[0] = (1.0f - t / 90.0f) * (k * (s * fabs_bits(cmd->y)));
                } else {
                    v[1] = d;
                    v[0] = (1.0f - t / 90.0f) * (k * (s * cmd->x));
                }
                break;
            }
            }
            if (cmd->flags & 0x80) {
                fn_800B7A10(v, v);
                fn_800B7AA0(v, m);
                Vec4Set((Vec4F *)w, p->f34[2], p->f34[3], 0.0f, 0.0f);
                fn_800B7A10(w, w);
                fn_800B7AA0(w, m2);
                fn_800B0A8C(q->mtx, v);
                PSMTXConcat(m2, m, q->mtx);
                fn_800B0ABC(v, q->mtx);
            } else {
                fn_800B7A10(q->pos, v);
            }
            break;
        }
        case 0xC0:
            q->rot[0] = -(0.01 * dir[0]);
            q->rot[1] = -(0.01 * dir[1]);
            break;
        case 0xC1:
            q->rot[1] = -(0.01 * dir[1]);
            q->rot[2] = -(0.01 * dir[2]);
            break;
        case 0xC2:
            q->rot[0] = -(0.01 * dir[0]);
            q->rot[2] = -(0.01 * dir[2]);
            break;
        case 0xC3:
            q->rot[0] = -(0.01 * dir[0]);
            q->rot[1] = -(0.01 * dir[1]);
            q->rot[2] = -(0.01 * dir[2]);
            break;
        case 9:
        case 0x23:
            break;
        default:
            return;
        }
    }
}

void fn_800B6CD4(char *arg0, s32 arg1, u32 arg2, f32 *arg3) {
    char *a = *(char **)(arg0 + 0x100);
    char *b = *(char **)(arg0 + 0x38);
    char *p, *q;
    if (a == NULL) return;
    p = a + (arg1 << 7);
    q = b + arg1 * 0xB4;
    switch (arg2) {
    case 0:
        *(f32 *)(p + 0x34) = arg3[0];
        *(f32 *)(p + 0x38) = arg3[1];
        *(f32 *)(p + 0x3C) = arg3[2];
        *(f32 *)(p + 0x40) = arg3[3];
        break;
    case 1:
        *(f32 *)(p + 0x24) = arg3[0];
        *(f32 *)(p + 0x28) = arg3[1];
        *(f32 *)(p + 0x2C) = arg3[2];
        *(f32 *)(p + 0x30) = arg3[3];
        break;
    case 2:
        fn_800B7A10((f32 *)(p + 0x34), arg3);
        *(f32 *)(p + 0x40) = arg3[3];
        break;
    case 3:
        fn_800B7A10((f32 *)(p + 0x24), arg3);
        *(f32 *)(p + 0x30) = arg3[3];
        break;
    case 8:
        *(f32 *)(q + 0x24) = arg3[0];
        *(f32 *)(q + 0x28) = arg3[1];
        *(f32 *)(q + 0x2C) = arg3[2];
        *(f32 *)(q + 0x30) = arg3[3];
        break;
    case 9:
        fn_800B7A10((f32 *)(q + 0x24), arg3);
        *(f32 *)(q + 0x30) = arg3[3];
        break;
    }
}

void fn_800B6DFC(u8 *obj, s32 i, s32 k, s32 v) {
    BoneSlot *p = *(BoneSlot **)(obj + 0x100);
    if (p != NULL) {
        p += i;
        switch (k) {
        default:
            if (k < 1) p->w7C[k] = v;
            break;
        case 1: p->f10 = v; break;
        case 2: p->f50 = v; break;
        case 3: p->f8 = v; break;
        case 4: p->fC = v; break;
        }
    }
}

u32 fn_800B76E4(s32, u8 *);
void fn_800B6E70(u8 *obj, s32 i, s32 k, f32 v) {
    BoneSlot *p = *(BoneSlot **)(obj + 0x100);
    if (p != NULL) {
        p += i;
        if (k != 4) {
            if (k < 4) {
                p->f6C[k] = v;
            }
        } else {
            p->f54 = v;
        }
    }
}

void fn_800B6EA8(u8 *obj, s32 i, s32 k, s16 v) {
    BoneSlot *p = *(BoneSlot **)(obj + 0x100);
    if (p != NULL) {
        p += i;
        switch (k) {
        default:
            if (k < 8) p->h5C[k] = v;
            break;
        case 8: p->f58 = v; break;
        case 9: p->f5A = v; break;
        }
    }
}

f32 fn_800B6EF8(void *arg0) {
    extern f32 lbl_80201288;
    return lbl_80201288 * (f32) fn_80006854(M2C_FIELD(arg0, f32 *, 4), M2C_FIELD(arg0, f32 *, 0));
}

void fn_800B6F44(f32 *out, f32 x) {
    extern f32 lbl_8020128C;
    extern f32 lbl_802011F8;
    s32 a;
    out[0] = lbl_801FF46C[((a = ((s32)(lbl_8020128C * x) + 2) >> 2) + 0x1000) & 0x3FFF];
    out[1] = lbl_801FF46C[a & 0x3FFF];
    out[2] = out[3] = lbl_802011F8;
}

s32 fn_800B6F9C(B6F9C_Ctx *arg0, s32 arg1, s32 arg2) {
    extern void fn_801544DC(void *);
    extern void HSD_RObjSetFlags(void *, u32);
    extern void fn_8015450C(void *, u32);
    extern void HSD_RObjRemoveAll(void *);
    extern void __assert(void *, int, void *);
    extern char lbl_801FED58;
    extern char lbl_801FED60;
    B6F9C_Obj *q;
    B6F9C_Node *p;
    s32 ok;
    s32 pad[2];

    if (arg1 >= arg0->count) {
        return 0;
    }
    p = arg0->ents[arg1].node;
    if (!(arg2 & 0x100)) {
        p = (p == NULL) ? NULL : p->next;
    }
    if (p != NULL) {
        if (p == NULL) {
            __assert(&lbl_801FED58, 0x193, &lbl_801FED60);
        }
        if ((q = p->obj) != NULL) {
            fn_801544DC(q);
            if (!(q->flags & 0x70000000)) {
                ok = 1;
            } else {
                ok = 0;
            }
            if (ok != 0) {
                if (arg2 & 0x10) {
                    if (arg2 & 1) {
                        HSD_RObjSetFlags(q, 0x80000000);
                    } else {
                        fn_8015450C(q, 0x80000000);
                    }
                } else {
                    HSD_RObjRemoveAll(q);
                    p->obj = NULL;
                }
                return 1;
            }
        }
    }
    return 0;
}

void fn_800B70B4(char *arg0, s32 arg1, s32 arg2, s32 arg3) {
    char *base = *(char **)(arg0 + 0x100);
    if (base != 0) {
        u32 *p = (u32 *)(base + (arg1 << 7));
        p[1] |= 9;
        p[2] = arg2;
        if (arg3 & 1) {
            fn_800B7170((s32 *)(*(char **)(arg0 + 0x38) + arg1 * 0xB4));
        }
        if (arg3 & 2) {
            p[1] |= 0x02000000;
        }
        if (arg3 & 4) {
            p[1] |= 0x4000;
        }
        if (arg3 & 8) {
            p[1] |= 0x8000;
        }
        if (arg3 & 0x10) {
            p[1] |= 0x20;
        }
    }
}

void fn_800B7170(s32 *arg0) {
    *arg0 |= 1;
}

void fn_800B7180(s32 arg0) {
    extern s32 lbl_801FF780;
    lbl_801FF780 = arg0;
}

void fn_800B7188(s32 arg0) {
    extern s32 lbl_801FF780;
    lbl_801FF780 |= arg0;
}

void fn_800B7198(s32 arg0) {
    extern s32 lbl_801FF780;
    lbl_801FF780 &= ~arg0;
}

void fn_800B71A8(void *arg0, s32 arg1, s32 arg2) {
    Chan80 *c = *(Chan80 **)((char *)arg0 + 0x100);
    c[arg1].b |= arg2;
}

void fn_800B71C4(void *arg0, s32 arg1, s32 arg2) {
    Chan80 *c = *(Chan80 **)((char *)arg0 + 0x100);
    Chan80 *e = &c[arg1];
    u32 v = e->b;
    e->b = v & ~arg2;
}

void fn_800B71E0(void *arg0, s32 arg1, s32 arg2) {
    s32 *p = (s32 *)(*(char **)((char *)arg0 + 0x100) + (arg1 << 7));
    p[0] |= arg2;
}

void fn_800B71F8(void *arg0, s32 arg1, s32 arg2) {
    u8 *base = *(u8 **)((u8 *)arg0 + 0x100);
    *(u32 *)(base + (arg1 << 7)) &= ~arg2;
}

extern f32 lbl_80197548[4];
extern Vec4F lbl_801B1D60[8];

void fn_800B7210(f32 x, f32 y, f32 z) {
    Vec4F *wind = lbl_801B1D60;
    int i;

    lbl_80197548[0] = x;
    lbl_80197548[1] = y;
    lbl_80197548[2] = z;
    for (i = 0; i < 8; i++) {
        Vec4F *d = &wind[i];
        d->x = lbl_80197548[0];
        d->y = lbl_80197548[1];
        d->z = lbl_80197548[2];
        d->w = lbl_80197548[3];
    }
}

#pragma push
#pragma inline_depth(0)
void fn_800B7340(char *p, s32 n, s32 unused) {
    extern f32 lbl_802011F8;
    f32 tmp[6];
    char *q = p;
    s32 i = 0;
    f32 z = lbl_802011F8;
    tmp[0] = z;
    for (; i < n; i++, q += 0x80) {
        *(s32 *)(q + 0x0) = 0;
        *(s32 *)(q + 0x4) = 0;
        *(s32 *)(q + 0x8) = 0;
        *(s32 *)(q + 0xC) = 0;
        *(s32 *)(q + 0x10) = 0;
        fn_800B0868((f32 *)(q + 0x14));
        fn_800B0850((f32 *)(q + 0x24));
        fn_800B0850((f32 *)(q + 0x34));
        fn_800B083C((f32 *)(q + 0x44));
        *(s32 *)(q + 0x50) = 0;
        *(f32 *)(q + 0x54) = z;
        *(s16 *)(q + 0x5A) = 0;
        *(s16 *)(q + 0x58) = 0;
        *(s16 *)(q + 0x5C) = 0;
        *(s16 *)(q + 0x5E) = 0;
        *(s16 *)(q + 0x60) = 0;
        *(s16 *)(q + 0x62) = -1;
        *(s16 *)(q + 0x64) = -1;
        *(s16 *)(q + 0x66) = -1;
        *(s16 *)(q + 0x68) = -1;
        *(s16 *)(q + 0x6A) = -1;
        *(f32 *)(q + 0x6C) = z;
        *(f32 *)(q + 0x70) = z;
        *(f32 *)(q + 0x74) = z;
        *(f32 *)(q + 0x78) = z;
        *(s32 *)(q + 0x7C) = 0;
    }
}
#pragma pop

extern f32 lbl_802011F8, lbl_80201218, lbl_80201248;
void fn_800B0868(f32 *);
void fn_800B083C(f32 *);
void fn_800B7AA0(f32 *, f32 *);
void fn_800B7428(char *arg0, char *arg1, s32 arg2, s32 arg3) {
    BoneModel *model = (BoneModel *)arg0;
    HitEnt *hit = (HitEnt *)arg1;
    BoneSlot *slot;
    f32 m[12];
    f32 v[4];
    f32 d;

    if (model->slots == NULL) return;
    slot = &model->slots[arg2];
    slot->flags |= 0x17;
    fn_800B0868(slot->f14);
    fn_800B0850(slot->f24);
    fn_800B083C(slot->f44);
    slot->f5A = 0;
    slot->f54 = 0.0f;
    if (arg3) {
        ((BoneEnt *)model->ents)[arg2].flags |= 1;
    }
    slot->fC = (s32)hit;
    if (hit->f10.x) {
        slot->f0 |= 1;
    }
    switch (hit->type & 0xF) {
    case 0:
        fn_800B0850(slot->f34);
        break;
    case 1:
        Vec4Set((Vec4F *)slot->f34, 0.0f, 0.0f, hit->f20.y, hit->f20.z);
        break;
    case 2:
        if (hit->f20.z) {
            if (hit->f20.z < 0.0f) {
                d = absAngle(hit->f20.z);
                if (d > 180.0f) {
                    d -= 360.0f;
                }
                Vec4Set((Vec4F *)v, hit->f20.y, d, 0.0f, 0.0f);
            } else {
                Vec4Set((Vec4F *)v, hit->f20.y, slot->f54, 0.0f, 0.0f);
            }
        } else {
            Vec4Set((Vec4F *)v, hit->f20.y, 0.0f, 0.0f, 0.0f);
            if (v[0] > 180.0f) {
                v[0] = 180.0f - (v[0] - 180.0f);
                v[1] += 180.0f;
            } else if (v[0] < 0.0f) {
                v[0] = -v[0];
                v[1] += 180.0f;
            }
        }
        fn_800B7A10(v, v);
        fn_800B7AA0(v, m);
        PSMTXConcat(((BoneEnt *)model->ents)[arg2].mtx, m, ((BoneEnt *)model->ents)[arg2].mtx);
        fn_800B0850(slot->f34);
        break;
    }
}

void fn_800B764C(u8 *obj) {
    u8 *p = *(u8 **)(obj + 0x100);
    u8 *q = *(u8 **)(obj + 0x38);
    s32 i;
    if (p != NULL) {
        for (i = 0; i < *(s32 *)(obj + 0x34); i++) {
            fn_800B76E4(*(s32 *)(q + i * 0xB4 + 0xA8), p + i * 0x80);
        }
        *(s32 *)(obj + 0x108) = 0;
        *(s32 *)(obj + 0x104) = 0;
    }
}

u32 fn_800B76E4(s32 a0, u8 *a1) {
    extern char lbl_801FED58, lbl_801FED60;
    s32 pad[4];
    u32 v;
    if (a0 != 0) {
        if (a0 == 0) {
            __assert(&lbl_801FED58, 0x476, &lbl_801FED60);
        }
        fn_80094694((struct EObj *)a0);
        if ((u32)a0 == 0) {
            v = 0;
        } else {
            v = *(u32 *)(a0 + 0xC);
        }
        if (v != 0) {
            *(u32 *)(a1 + 0x50) = v;
            return v;
        }
    }
    *(u32 *)(a1 + 0x50) = 0;
    return 0;
}

s32 fn_800B7768(f32 *a, f32 *b, f32 f) {
    extern f32 lbl_802011F8;
    extern f32 lbl_80201200;
    *a -= f;
    if (*a <= lbl_802011F8) {
        *a = *b = lbl_802011F8;
        return 1;
    }
    *b = lbl_80201200 / *a;
    return 0;
}

void fn_800B77AC(f32 *a, f32 *b, f32 *c, f32 t) {
    f32 d[4];
    Vec3Sub((Vec3F *)d, (Vec3F *)b, (Vec3F *)a);
    Vec3Scale((Vec3F *)d, t);
    Vec3Add((Vec3F *)c, (Vec3F *)a, (Vec3F *)d);
}

extern f32 lbl_80201200;
void fn_800B783C(f32 *a, f32 *b, f32 *c, f32 t) {
    f32 d[4];
    Vec4Sub((Vec4F *)d, (Vec4F *)b, (Vec4F *)a);
    Vec4Scale((Vec4F *)d, t);
    Vec4Add((Vec4F *)c, (Vec4F *)a, (Vec4F *)d);
}

static inline f32 sqrtf_800B7AA0(f32 x) {
    if (x > 0.0f) {
        volatile f32 y;
        f64 guess = __frsqrte((f64)x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        y = (f32)(x * guess);
        return y;
    }
    return x;
}

void fn_800B78F8(f32 *arg0, f32 *arg1) {
    extern s32 fn_80006854(f32, f32);
    f32 y = arg1[1];
    arg0[1] = 0.0054931640625f * (f32)fn_80006854(arg1[2], y);
    arg0[0] = 0.0054931640625f * (f32)fn_80006854(sqrtf_800B7AA0(y * y + arg1[2] * arg1[2]), arg1[0]);
    arg0[2] = 0.0f;
    arg0[3] = arg1[3];
}

extern f32 lbl_8020128C;
void fn_800B7A10(f32 *out, f32 *in) {
    f32 *tbl;
    s32 a;
    s32 b;
    f32 c, d, e, f;
    a = ((s32)(lbl_8020128C * in[0]) + 2) >> 2;
    b = ((s32)(lbl_8020128C * in[1]) + 2) >> 2;
    tbl = lbl_801FF46C;
    c = tbl[a & 0x3FFF];
    d = tbl[(a + 0x1000) & 0x3FFF];
    e = tbl[(b + 0x1000) & 0x3FFF];
    f = tbl[b & 0x3FFF];
    out[0] = d;
    out[1] = c * e;
    out[2] = c * f;
    out[3] = in[3];
}

extern f32 lbl_802011F8, lbl_80201200, lbl_8020128C;
extern f64 lbl_80201290, lbl_80201298;

void fn_800B7AA0(f32 *in, f32 *out) {
    f32 m[3][4];
    f32 inv, bb, cc, s, k, sn, cs;
    s32 a;

    inv = 1.0f / sqrtf_800B7AA0(in[0] * in[0] + in[1] * in[1] + in[2] * in[2]);
    out[0] = in[0] * inv;
    out[4] = in[1] * inv;
    out[8] = in[2] * inv;
    bb = out[4] * out[4];
    cc = out[8] * out[8];
    s = bb + cc;
    if (0.0f != s) {
        k = (1.0f - out[0]) / s;
        out[1] = -out[4];
        out[5] = cc * k + out[0];
        out[9] = k * (-out[8] * out[4]);
        out[2] = -out[8];
        out[6] = k * (-out[8] * out[4]);
        out[10] = bb * k + out[0];
        if (0.0f != in[3]) {
            a = ((s32)(182.04444885253906f * in[3]) + 2) >> 2;
            sn = lbl_801FF46C[a & 0x3FFF];
            cs = lbl_801FF46C[(a + 0x1000) & 0x3FFF];
            m[0][0] = 1.0f;
            m[0][1] = 0.0f;
            m[0][2] = 0.0f;
            m[1][0] = 0.0f;
            m[1][1] = cs;
            m[1][2] = -sn;
            m[2][0] = 0.0f;
            m[2][1] = sn;
            m[2][2] = cs;
            PSMTXConcat(out, m, out);
        }
    } else {
        a = ((s32)(182.04444885253906f * in[3]) + 2) >> 2;
        sn = lbl_801FF46C[a & 0x3FFF];
        cs = lbl_801FF46C[(a + 0x1000) & 0x3FFF];
        out[1] = 0.0f;
        out[2] = 0.0f;
        out[5] = cs;
        out[6] = -sn;
        out[9] = sn;
        out[10] = cs;
    }
    out[3] = 0.0f;
    out[7] = 0.0f;
    out[11] = 0.0f;
}

void fn_800B7CD4(void *arg0, void *arg1) {
    M2C_FIELD(arg0, f32 *, 0) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) M2C_FIELD(arg1, f32 *, 0xC);
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) M2C_FIELD(arg1, f32 *, 0x1C);
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) M2C_FIELD(arg1, f32 *, 0x20);
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) M2C_FIELD(arg1, f32 *, 0x24);
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) M2C_FIELD(arg1, f32 *, 0x28);
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) M2C_FIELD(arg1, f32 *, 0x2C);
}

void fn_800B7D38(void *arg0, void *arg1) {
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x30) = (f32) M2C_FIELD(arg1, f32 *, 0xC);
    M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) M2C_FIELD(arg1, f32 *, 0x1C);
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) M2C_FIELD(arg1, f32 *, 0x20);
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) M2C_FIELD(arg1, f32 *, 0x24);
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) M2C_FIELD(arg1, f32 *, 0x28);
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) M2C_FIELD(arg1, f32 *, 0x2C);
    M2C_FIELD(arg0, s32 *, 0) = (s32) (M2C_FIELD(arg0, s32 *, 0) | 0x1C0);
}

void fn_800B7DA8(void *arg0, void *arg1) {
    M2C_FIELD(arg0, f32 *, 0) = (f32) M2C_FIELD(arg1, f32 *, 0x24);
    M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(arg1, f32 *, 0x28);
    M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(arg1, f32 *, 0x2C);
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) M2C_FIELD(arg1, f32 *, 0x30);
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) M2C_FIELD(arg1, f32 *, 0xC);
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) M2C_FIELD(arg1, f32 *, 0x1C);
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) M2C_FIELD(arg1, f32 *, 0x20);
}

s32 fn_800B7E0C(f32 *a, f32 f1, f32 f2) {
    extern f32 lbl_802011F8;
    *a += f2;
    if (*a >= f1 || f2 == lbl_802011F8) {
        return 1;
    }
    return 0;
}

void fn_800B7E44(f32 *o, f32 *s, f32 t) {
    BoneEnt *ent = (BoneEnt *)o;
    BonePose *pose = (BonePose *)s;
    f32 pos[4];
    f32 rot[4];
    f32 scale[4];
    f32 inv = 1.0f / t;
    Vec4Sub((Vec4F *)pos, &pose->pos, (Vec4F *)ent->pos);
    Vec4Sub((Vec4F *)rot, &pose->rot, (Vec4F *)ent->rot);
    Vec4Sub((Vec4F *)scale, &pose->scale, (Vec4F *)ent->scale);
    Vec4Scale((Vec4F *)pos, inv);
    Vec4Scale((Vec4F *)rot, inv);
    Vec4Scale((Vec4F *)scale, inv);
    Vec4Add((Vec4F *)ent->pos, (Vec4F *)ent->pos, (Vec4F *)pos);
    Vec4Add((Vec4F *)ent->rot, (Vec4F *)ent->rot, (Vec4F *)rot);
    Vec4Add((Vec4F *)ent->scale, (Vec4F *)ent->scale, (Vec4F *)scale);
    ent->flags |= 0x1C0;
}

extern void PSMTXInverse(void *, void *);
extern f32 lbl_802012A0;
extern f64 lbl_802012A8;
void fn_800B80A0(u8 *arg0, u8 *arg1) {
    u8 *g;
    u8 *m1;
    u8 *m2;
    f32 *b;
    f32 *ax;
    f32 *ay;
    f32 *az;
    f32 f;
    f32 s;
    u8 *r31;
    s32 t;

    r31 = *(u8 **)(arg0 + 0xC);
    if (*(u32 *)(arg0 + 0x50) != 0) {
        PSMTXConcat((void *)fn_800B10FC(*(s32 *)(arg0 + 0x50)), arg1 + 0x74, lbl_801A8D78 + 0xC60);
    } else {
        PSMTXCopy(arg1 + 0x74, lbl_801A8D78 + 0xC60);
    }
    g = lbl_801A8D78;
    m1 = g + 0xC60;
    m2 = g + 0xC90;
    PSMTXInverse(m1, m2);
    PSMTXCopy(m1, g + 0xCC0);
    fn_800B0AA8((f32 *)m1);
    fn_800B0AA8((f32 *)m2);
    t = fn_800B10FC(*(s32 *)(arg1 + 0xA8));
    b = (f32 *)(g + 0x1060);
    fn_800B0A8C((void *)t, b);
    ax = (f32 *)(g + 0x1070);
    ay = ax + 1;
    az = ax + 2;
    *(f32 *)(g + 0x1070) = *(f32 *)(arg0 + 0x44) - b[0];
    *(f32 *)(g + 0x1074) = *(f32 *)(arg0 + 0x48) - b[1];
    *(f32 *)(g + 0x1078) = *(f32 *)(arg0 + 0x4C) - b[2];
    if (*(u32 *)r31 & 0x10) {
        *(f32 *)(g + 0xFE0) = *ax + *(f32 *)(arg0 + 0x24);
        *(f32 *)(g + 0xFE4) = *ay + *(f32 *)(arg0 + 0x28);
        *(f32 *)(g + 0xFE8) = *az + *(f32 *)(arg0 + 0x2C);
        *(f32 *)(g + 0xFF0) = *(f32 *)(arg0 + 0x24) + *(f32 *)(g + 0xFE0);
        *(f32 *)(g + 0xFF4) = *(f32 *)(arg0 + 0x28) + *(f32 *)(g + 0xFE4);
        *(f32 *)(g + 0xFF8) = *(f32 *)(arg0 + 0x2C) + *(f32 *)(g + 0xFE8);
        *(f32 *)(arg0 + 0x24) = *(f32 *)(g + 0xFF0) * (s = lbl_802012A0);
        *(f32 *)(arg0 + 0x28) = *(f32 *)(g + 0xFF4) * s;
        *(f32 *)(arg0 + 0x2C) = *(f32 *)(g + 0xFF8) * s;
    } else {
        *(f32 *)(g + 0xFE0) = *ax;
        *(f32 *)(g + 0xFE4) = *ay;
        *(f32 *)(g + 0xFE8) = *az;
        *(f32 *)(g + 0xFEC) = ax[3];
    }
    f = lbl_802012A8 * *(f32 *)(r31 + 8);
    {
        f32 *c = (f32 *)(lbl_801A8D78 + 0xFE0);
        c[0] = c[0] * f;
        c[1] = c[1] * f;
        c[2] = c[2] * f;
    }
}

extern f32 lbl_80201204;
extern f32 lbl_80201208;
void fn_800B8288(u8 *arg0, B8288Ent *arg1, s32 arg2, f32 *arg3) {
    f32 a[3];
    f32 b[3];
    u8 *p = *(u8 **)(arg0 + 0xC);

    if (*(u32 *)p & 0x200) {
        fn_800B0A8C((void *)fn_800B10FC(arg1[(u8)*(s16 *)(p + 0x22)].unkA8), a);
        fn_800B0A8C((void *)fn_800B10FC(arg1[(*(s16 *)(p + 0x22) >> 8) & 0xFF].unkA8), b);
        a[0] = a[0] + b[0];
        a[1] = a[1] + b[1];
        a[2] = a[2] + b[2];
        a[0] = a[0] * lbl_80201204;
        a[1] = a[1] * lbl_80201204;
        a[2] = a[2] * lbl_80201204;
        fn_800B0A8C((void *)fn_800B10FC(arg1[arg2].unkA8), b);
        a[0] = b[0] - a[0];
        a[1] = b[1] - a[1];
        a[2] = b[2] - a[2];
        a[0] = a[0] * lbl_80201208;
        a[1] = a[1] * lbl_80201208;
        a[2] = a[2] * lbl_80201208;
        arg3[0] = arg3[0] + a[0];
        arg3[1] = arg3[1] + a[1];
        arg3[2] = arg3[2] + a[2];
    }
    if (*(u32 *)p & 0x2000) {
        f32 s;
        switch (*(s16 *)(p + 0x22)) {
        case 0:
            fn_800B08DC((void *)fn_800B10FC(arg1->unkA8), 0x79, a);
            s = *(f32 *)(arg0 + 0x6C);
            a[0] = a[0] * s;
            a[1] = a[1] * s;
            a[2] = a[2] * s;
            arg3[0] = arg3[0] + a[0];
            arg3[1] = arg3[1] + a[1];
            arg3[2] = arg3[2] + a[2];
            break;
        }
    }
}

void fn_800B848C(u8 *arg0, B8288Ent *arg1, s32 arg2) {
    extern s32 fn_80006854(f32, f32);
    extern f32 lbl_802011F8;
    extern f32 lbl_80201218;
    extern f32 lbl_80201248;
    extern f64 lbl_80201290;
    extern f64 lbl_80201298;
    extern f32 lbl_80201288;
    f32 v[4];
    f32 w[4];
    f32 t;
    volatile f32 s;
    f32 pad[2];
    u8 *p = *(u8 **)(arg0 + 0xC);
    s16 i;
    if (*(u32 *)(arg0 + 4) & 0x10) {
        i = *(s16 *)(p + 0x20);
        if (i >= 0) {
            f32 d, y;
            fn_800B0A8C((void *)fn_800B10FC(arg1[i].unkA8), v);
            fn_800B0A8C((void *)fn_800B10FC(arg1[arg2].unkA8), w);
            v[0] -= w[0];
            v[1] -= w[1];
            v[2] -= w[2];
            fn_800B0D54(v, v, 0x78);
            fn_800B0BC8(v, lbl_801A8D78 + 0xC90, v);
            y = v[1];
            v[1] = lbl_80201288 * (f32) fn_80006854(v[2], y);
            d = y * y + v[2] * v[2];
            if (d > lbl_802011F8) {
                f64 r = __frsqrte(d);
                r = lbl_80201290 * r * -(((f64) d * (r * r)) - lbl_80201298);
                r = lbl_80201290 * r * -(((f64) d * (r * r)) - lbl_80201298);
                r = lbl_80201290 * r * -(((f64) d * (r * r)) - lbl_80201298);
                s = (f32) ((f64) d * r);
                d = s;
            }
            v[0] = lbl_80201288 * (f32) fn_80006854(d, v[0]);
            v[2] = lbl_802011F8;
            *(f32 *)(arg0 + 0x54) = v[1];
        } else {
            f32 a;
            t = (f32) i;
            *(u32 *)&t &= 0x7FFFFFFF;
            a = t;
            if (a > lbl_80201218) {
                a -= lbl_80201248;
            }
            *(f32 *)(arg0 + 0x54) = a;
        }
        *(u32 *)(arg0 + 4) &= ~0x10;
    }
}

static inline void angleToDir(f32 *out, s32 a, s32 b) {
    f32 sa = lbl_801FF46C[a & 0x3FFF];
    f32 ca = lbl_801FF46C[(a + 0x1000) & 0x3FFF];
    f32 cb = lbl_801FF46C[(b + 0x1000) & 0x3FFF];
    f32 sb = lbl_801FF46C[b & 0x3FFF];
    out[0] = ca;
    out[1] = sa * cb;
    out[2] = sa * sb;
}

static inline f32 sqrtf_800B86AC(f32 x) {
    extern f32 lbl_802011F8;
    extern f64 lbl_80201290;
    extern f64 lbl_80201298;
    if (x > lbl_802011F8) {
        f64 r = __frsqrte(x);
        volatile f32 y;
        r = lbl_80201290 * r * -(((f64)x * (r * r)) - lbl_80201298);
        r = lbl_80201290 * r * -(((f64)x * (r * r)) - lbl_80201298);
        r = lbl_80201290 * r * -(((f64)x * (r * r)) - lbl_80201298);
        y = (f32)((f64)x * r);
        return y;
    }
    return x;
}

static inline void dirToAngle(f32 *out, f32 *in) {
    extern f32 lbl_802011F8;
    extern f32 lbl_80201288;
    f32 y = in[1];
    out[1] = lbl_80201288 * (f32)fn_80006854(in[2], y);
    out[0] = lbl_80201288 * (f32)fn_80006854(sqrtf_800B86AC(y * y + in[2] * in[2]), in[0]);
    out[2] = lbl_802011F8;
}

void fn_800B86AC(char *arg0, char *arg1, s32 arg2, f32 *arg3) {
    extern void *fn_80017C74(char *, s32, s32, s32, LstHead *);
    extern f32 fn_80017730(LstHead *);
    extern void fn_800B0BC8(f32 *, void *, f32 *);
    extern f32 PSVECMag(void *);
    extern char lbl_801AA480[];
    extern u8 lbl_801A8D78[];
    extern char *lbl_801FF778;
    extern f32 lbl_802011F8;
    extern f32 lbl_80201200;
    extern f32 lbl_8020128C;
    extern f32 lbl_802012B4;
    s16 *p;
    char *q;
    char *m;
    s32 i;
    s32 found;
    s32 xi;
    s32 yi;
    f32 v[4];
    f32 w[4];
    f32 k;
    f32 len;
    u32 flags;
    s32 a;
    s32 b;

    if (*(u32 *)(arg0 + 0x104) != 0 && (*(u32 *)(arg1 + 4) & 0x40000000)) {
        flags = *(u32 *)(lbl_801FF778 + 0x120);
        if ((flags & 0x30000) == 0 || (flags & 0x08000000)) {
            q = lbl_801AA480 + 0xA8;
            p = (s16 *)(arg1 + 6);
            found = 0;
            for (i = 3; i < 8; i++, p++) {
                if (p[0x2E] < 0) {
                    break;
                }
                if (fn_80017C74(*(char **)(arg0 + 0x104), p[0x2E], 0x4000, 0, (LstHead *)q) != 0) {
                    f32 *g;
                    fn_80017730((LstHead *)q);
                    g = (f32 *)(lbl_801A8D78 + 0xF60);
                    m = (char *)lbl_801A8D78 + 0xC60;
                    w[0] = g[0] * lbl_80201200;
                    w[1] = g[1] * lbl_80201200;
                    w[2] = g[2] * lbl_80201200;
                    fn_800B0BC8(v, m, w);
                    len = PSVECMag(v);
                    if (lbl_802011F8 != len) {
                        len = lbl_80201200 / len;
                        v[0] *= len;
                        v[1] *= len;
                        v[2] *= len;
                    }
                    dirToAngle(v, v);
                    k = lbl_802012B4 * PSVECMag(w);
                    if (!(*(u32 *)(arg1 + 4) & 0x20000000)) {
                        v[1] = *(f32 *)(arg1 + 0x54);
                    }
                    xi = (s32)(lbl_8020128C * v[0]);
                    yi = (s32)(lbl_8020128C * v[1]);
                    a = (xi + 2) >> 2;
                    b = (yi + 2) >> 2;
                    angleToDir(w, a, b);
                    w[3] = v[3];
                    fn_800B0BC8(w, m, w);
                    w[0] *= k;
                    w[1] *= k;
                    w[2] *= k;
                    if (!(*(u32 *)(arg1 + 4) & 0x100)) {
                        *(u32 *)(arg1 + 4) |= 0x100;
                    }
                    found = 1;
                    arg3[0] = w[0];
                    arg3[1] = w[1];
                    arg3[2] = w[2];
                    arg3[3] = w[3];
                    break;
                }
            }
            if (found == 0) {
                if (*(u32 *)(arg1 + 4) & 0x100) {
                    *(u32 *)(arg1 + 4) &= ~0x100;
                }
            }
        }
    }
}

void fn_800B89FC(u8 *arg0, u8 *arg1, f32 *arg2) {
    extern f32 lbl_801FF77C;
    f32 thr;
    f32 d;
    f32 t;
    f32 m[12];
    f32 v[4];
    f32 w[4];
    f32 *p;
    s32 a;
    s32 b;

    if (**(u32 **)(arg0 + 0xC) & 0x40) {
        p = (f32 *)fn_800B10FC(*(s32 *)(arg1 + 0xA8));
        PSMTXIdentity(m);
        fn_800B0AD8(m, 1.5f, 0.0f, 0.0f);
        PSMTXConcat(p, m, m);
        thr = (*(u32 *)(arg0 + 4) & 0x40) ? (f32)(0.5 + lbl_801FF77C) : (f32)(f64)lbl_801FF77C;
        if (m[7] < thr || p[7] < thr) {
            d = thr;
            d -= m[7];
            v[0] = m[3] - p[3];
            v[1] = d;
            v[2] = m[11] - p[11];
            w[0] = m[3] - p[3];
            w[1] = m[7] - p[7];
            w[2] = m[11] - p[11];
            Vec3Add((Vec3F *)v, (Vec3F *)v, (Vec3F *)w);
            if (v[1] > 0.0f) {
                v[1] = 0.0f;
            }
            if (fabs_bits(v[0]) + fabs_bits(v[2]) < 0.01f) {
                t = 70.0f * fabs_bits(d / 1.5f) + 20.0f;
                if (t > 90.0f) {
                    t = 90.0f;
                }
                Vec4Set((Vec4F *)w, t, *(f32 *)(arg0 + 0x54), 0.0f, 0.0f);
                a = ((s32)(lbl_8020128C * w[0]) + 2) >> 2;
                b = ((s32)(lbl_8020128C * w[1]) + 2) >> 2;
                angleToDir(arg2, a, b);
                arg2[3] = w[3];
            } else {
                fn_800B0D54(v, v, 0x78);
                fn_800B0BC8(arg2, lbl_801A8D78 + 0xC90, v);
            }
            if (!(*(u32 *)(arg0 + 4) & 0x40)) {
                *(u32 *)(arg0 + 4) |= 0x40;
            }
        } else if (*(u32 *)(arg0 + 4) & 0x40) {
            *(u32 *)(arg0 + 4) &= ~0x40;
        }
    }
}

extern f32 lbl_8020123C;
extern f32 lbl_802012C4;
extern f32 lbl_802012C8;
extern f32 lbl_802012CC;
void fn_800B0974(f32 *arg0, f32 *arg1, f32 lo, f32 hi);
typedef struct B8CBC_Cfg {
    u32 flags;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 scale;
    s16 swing;
    s16 pitchMax;
    s16 yawMin;
    s16 yawMax;
    s16 parent;
    s16 refs; /* two bone indices, one per byte */
} B8CBC_Cfg;
typedef struct B8CBC_Bone {
    u32 flags;
    u32 state;
    s32 unk8;
    B8CBC_Cfg *cfg;
    u8 pad10[4];
    f32 pos[4];
    f32 vel[4];
    f32 rot[4];
    f32 unk44[4];
    f32 unk54;
    s16 wind;
    s16 mode;
    u8 pad5C[4];
    s16 target;
    u8 pad62[0x1E];
} B8CBC_Bone;
typedef struct B8CBC_Ent { u32 flags; f32 rot[3]; u8 pad10[0x14]; f32 pos[4]; u8 pad34[0x74]; s32 unkA8; u8 padAC[8]; } B8CBC_Ent;
static inline void angleToDir_B8CBC(f32 *out, s32 a, s32 b) {
    f32 *tbl = lbl_801FF46C;
    f32 sa = tbl[a & 0x3FFF];
    f32 ca = tbl[(a + 0x1000) & 0x3FFF];
    f32 cb = tbl[(b + 0x1000) & 0x3FFF];
    f32 sb = tbl[b & 0x3FFF];
    out[0] = ca;
    out[1] = sa * cb;
    out[2] = sa * sb;
}
typedef struct { f32 x, y, z; } V3_B8CBC;
static inline void V3_B8CBC_add(V3_B8CBC *r, V3_B8CBC *a, V3_B8CBC *b) { r->x = a->x + b->x; r->y = a->y + b->y; r->z = a->z + b->z; }
static inline void V3_B8CBC_sub(V3_B8CBC *r, V3_B8CBC *a, V3_B8CBC *b) { r->x = a->x - b->x; r->y = a->y - b->y; r->z = a->z - b->z; }
static inline void V3_B8CBC_scale(V3_B8CBC *r, f32 k) { r->x *= k; r->y *= k; r->z *= k; }
static inline void V3_B8CBC_scaleTo(V3_B8CBC *r, V3_B8CBC *a, f32 k) { r->x = a->x * k; r->y = a->y * k; r->z = a->z * k; }
void fn_800B8CBC(B8CBC_Bone *bones, B8CBC_Ent *ents, s32 idx, f32 *in) {
    B8CBC_Bone *p = &bones[idx];
    B8CBC_Ent *q = &ents[idx];
    f32 *out = in + 4;
    B8CBC_Cfg *cfg = p->cfg;
    f32 d[4];

    p->state |= 0x80000000;
    if ((cfg->flags & 0xF) == 1) {
        s32 a = ((s32)(lbl_8020128C * p->rot[0]) + 2) >> 2;
        s32 b = ((s32)(lbl_8020128C * p->rot[1]) + 2) >> 2;
        angleToDir_B8CBC(p->pos, a, b);
        p->pos[3] = p->rot[3];
        p->pos[3] = 0.0f;
    }
    V3_B8CBC_add((V3_B8CBC *)out, (V3_B8CBC *)in, (V3_B8CBC *)p->pos);
    V3_B8CBC_scale((V3_B8CBC *)out, 0.5f);
    V3_B8CBC_sub((V3_B8CBC *)out, (V3_B8CBC *)out, (V3_B8CBC *)p->pos);
    if (cfg->flags & 0x20) {
        V3_B8CBC_scale((V3_B8CBC *)out, cfg->scale);
        if (p->flags & 0x20) {
            fn_800B0974(out, out, -0.0625f, 0.0625f);
        }
        V3_B8CBC_add((V3_B8CBC *)p->vel, (V3_B8CBC *)p->vel, (V3_B8CBC *)out);
        V3_B8CBC_scale((V3_B8CBC *)p->vel, 0.9f);
        V3_B8CBC_add((V3_B8CBC *)p->pos, (V3_B8CBC *)p->pos, (V3_B8CBC *)p->vel);
    } else {
        V3_B8CBC_scale((V3_B8CBC *)out, 0.125f);
        if (p->flags & 0x20) {
            fn_800B0974(out, out, -0.0625f, 0.0625f);
        }
        V3_B8CBC_add((V3_B8CBC *)p->pos, (V3_B8CBC *)p->pos, (V3_B8CBC *)out);
        if (p->flags & 0x10) {
            V3_B8CBC_sub((V3_B8CBC *)d, (V3_B8CBC *)q->pos, (V3_B8CBC *)bones[p->target].pos);
            V3_B8CBC_scale((V3_B8CBC *)d, 0.0625f);
            V3_B8CBC_add((V3_B8CBC *)bones[p->target].pos, (V3_B8CBC *)bones[p->target].pos, (V3_B8CBC *)d);
        }
    }
}

extern float lbl_80201288;

/* direction vector -> pitch, yaw (degrees), keeping the twist */
static inline void dirToAngle4(f32 *out, f32 *in) {
    f32 y = in[1];
    out[1] = lbl_80201288 * (f32)fn_80006854(in[2], y);
    out[0] = lbl_80201288 * (f32)fn_80006854(sqrtf_800B7AA0(y * y + in[2] * in[2]), in[0]);
    out[2] = 0.0f;
    out[3] = in[3];
}

/* bring an angle back into -180..180 */
#undef WRAP_ANGLE
#define WRAP_ANGLE(a)          \
    if ((a) < -180.0f) {       \
        (a) += 360.0f;         \
    } else if ((a) > 180.0f) { \
        (a) -= 360.0f;         \
    }

/* keep a bone's direction (in[4..7]: pitch, yaw) inside its limits */
void fn_800B9048(B8CBC_Bone *p, void *bones, s32 idx, void *dirs) {
    B8CBC_Cfg *cfg;
    f32 *in = dirs;
    B8CBC_Ent *q = &((B8CBC_Ent *)bones)[idx];
    f32 *out = in + 4;
    s32 n;
    f32 a;
    f32 b;
    f32 t;
    s32 pitch;
    s32 yaw;
    f32 w[4];
    f32 v[4];
    f32 ang[4];

    cfg = p->cfg;
    dirToAngle4(out, p->pos);
    if (cfg->flags & 0x20000) {
        dirToAngle4(ang, ((B8CBC_Ent *)bones)[cfg->refs].pos);
        if (out[0] > (f32)cfg->pitchMax) {
            out[0] = (f32)cfg->pitchMax;
        }
        a = ang[1] - p->unk54;
        WRAP_ANGLE(a);
        if (fabs_bits(a) <= 90.0f) {
            out[1] = p->unk54;
            if (out[0] < ang[0]) {
                out[0] = ang[0];
            }
        } else {
            a = out[1] - p->unk54;
            WRAP_ANGLE(a);
            if (fabs_bits(a) > 90.0f) {
                a = 180.0f + p->unk54;
                WRAP_ANGLE(a);
                out[1] = a;
                if (out[0] > ang[0]) {
                    out[0] = ang[0];
                }
            } else {
                out[1] = p->unk54;
            }
        }
        pitch = ((s32)(lbl_8020128C * out[0]) + 2) >> 2;
        yaw = ((s32)(lbl_8020128C * out[1]) + 2) >> 2;
        angleToDir(p->pos, pitch, yaw);
        p->pos[3] = out[3];
        p->state |= 0x80000000;
    } else {
        if (p->flags & 0x40) {
            n = 0;
            if (p->mode & 0x30) {
                if (p->mode & 0x400) {
                    dirToAngle4(v, ((B8CBC_Ent *)bones)[(u8)cfg->refs].pos);
                    dirToAngle4(w, ((B8CBC_Ent *)bones)[(cfg->refs >> 8) & 0xFF].pos);
                    if (p->mode & 0x20) {
                        t = 180.0f + p->unk54;
                        WRAP_ANGLE(t);
                        b = w[1] - t;
                        a = v[1] - t;
                    } else {
                        b = w[1] - p->unk54;
                        a = v[1] - p->unk54;
                    }
                    WRAP_ANGLE(a);
                    a = fabs_bits(a);
                    if (a <= 90.0f) {
                        switch (p->mode & 3) {
                        case 1:
                            a *= a / 90.0f;
                            break;
                        }
                        a = 1.0f - a / 90.0f;
                        switch (p->mode & 0xC) {
                        case 4:
                            v[0] *= 1.25f;
                            break;
                        case 8:
                            v[0] *= 1.5f;
                            break;
                        case 0xC:
                            v[0] *= 2.0f;
                            break;
                        }
                        a = v[0] * a;
                        n = 1;
                    }
                    WRAP_ANGLE(b);
                    b = fabs_bits(b);
                    if (b <= 90.0f) {
                        switch (p->mode & 3) {
                        case 1:
                            b *= b / 90.0f;
                            break;
                        }
                        b = 1.0f - b / 90.0f;
                        switch (p->mode & 0xC) {
                        case 4:
                            w[0] *= 1.25f;
                            break;
                        case 8:
                            w[0] *= 1.5f;
                            break;
                        case 0xC:
                            w[0] *= 2.0f;
                            break;
                        }
                        b = w[0] * b;
                        n += 2;
                    }
                } else {
                    if (p->mode & 0x200) {
                        Vec3Add((Vec3F *)v, (Vec3F *)((B8CBC_Ent *)bones)[(u8)cfg->refs].pos,
                                (Vec3F *)((B8CBC_Ent *)bones)[(cfg->refs >> 8) & 0xFF].pos);
                        Vec3Scale((Vec3F *)v, 0.5f);
                        fn_800B0D54(v, v, 0x78);
                        dirToAngle(v, v);
                    } else {
                        dirToAngle4(v, ((B8CBC_Ent *)bones)[(u8)cfg->refs].pos);
                    }
                    if (p->mode & 0x20) {
                        t = 180.0f + p->unk54;
                        WRAP_ANGLE(t);
                        a = v[1] - t;
                    } else {
                        a = v[1] - p->unk54;
                    }
                    WRAP_ANGLE(a);
                    a = fabs_bits(a);
                    if (a <= 90.0f) {
                        switch (p->mode & 3) {
                        case 1:
                            a *= a / 90.0f;
                            break;
                        }
                        a = 1.0f - a / 90.0f;
                        switch (p->mode & 0xC) {
                        case 4:
                            v[0] *= 1.25f;
                            break;
                        case 8:
                            v[0] *= 1.5f;
                            break;
                        case 0xC:
                            v[0] *= 2.0f;
                            break;
                        }
                        a = v[0] * a;
                        n = 1;
                    }
                }
                if (n != 0) {
                    if (n == 2) {
                        a = b;
                    } else if (n == 3) {
                        if (a < b) {
                            a = b;
                        }
                    }
                    out[0] += 0.5f * (a - out[0]);
                    if (out[0] > 180.0f) {
                        out[0] = 180.0f;
                    } else if (out[0] < 0.0f) {
                        out[0] = 0.0f;
                    }
                    if (p->mode & 0x1800) {
                        if (p->mode & 0x800) {
                            a = p->unk54;
                        } else {
                            a = 180.0f + p->unk54;
                            WRAP_ANGLE(a);
                        }
                        out[1] += 0.1f * (a - out[1]);
                        goto swing;
                    }
                }
            }
        } else {
            n = 0;
        }
        a = out[1] - p->unk54;
        WRAP_ANGLE(a);
        if (a > (f32)cfg->yawMax) {
            if (p->state & 0x200) {
                a = (f32)cfg->yawMin + p->unk54;
            } else {
                a = (f32)cfg->yawMax + p->unk54;
                p->state |= 0x400;
            }
            n += 10;
        } else if (a < (f32)cfg->yawMin) {
            if (p->state & 0x400) {
                a = (f32)cfg->yawMax + p->unk54;
            } else {
                a = (f32)cfg->yawMin + p->unk54;
                p->state |= 0x200;
            }
            n += 10;
        } else {
            p->state &= ~0x600;
        }
        if (n >= 10) {
            if (p->flags & 4) {
                if (a < 0.0f) {
                    a = -180.0f - a;
                } else {
                    a = 180.0f - a;
                }
            }
            out[1] = a;
        }
    swing:
        if (cfg->flags & 0xC000000) {
            if (cfg->flags & 0x4000000) {
                t = 0.575f * (in[0] - 1.0f);
            } else {
                t = in[0] < 0.0f ? 1.15f * in[0] : 0.0f;
            }
            if (t) {
                if (t > 1.0f) {
                    t = 1.0f;
                }
                q->rot[0] += 0.125 * (0.1 * ((f32)cfg->swing * -t) - q->rot[0]);
            } else {
                q->rot[0] += 0.125f * -q->rot[0];
            }
        }
        if (out[0] > (f32)cfg->pitchMax) {
            out[0] = (f32)cfg->pitchMax;
            n++;
        }
        if (n != 0) {
            if (cfg->flags & 0x20) {
                v[0] = p->pos[0];
                v[1] = p->pos[1];
                v[2] = p->pos[2];
                v[3] = p->pos[3];
                pitch = ((s32)(lbl_8020128C * out[0]) + 2) >> 2;
                yaw = ((s32)(lbl_8020128C * out[1]) + 2) >> 2;
                angleToDir(p->pos, pitch, yaw);
                p->pos[3] = out[3];
                v[0] = p->pos[0] - v[0];
                v[1] = p->pos[1] - v[1];
                v[2] = p->pos[2] - v[2];
                p->vel[0] += v[0];
                p->vel[1] += v[1];
                p->vel[2] += v[2];
            } else {
                pitch = ((s32)(lbl_8020128C * out[0]) + 2) >> 2;
                yaw = ((s32)(lbl_8020128C * out[1]) + 2) >> 2;
                angleToDir(p->pos, pitch, yaw);
                p->pos[3] = out[3];
                p->state |= 0x80000000;
            }
        }
    }
}

extern f32 lbl_80197558[4];
extern f32 lbl_802012E0, lbl_802012E4;
void fn_800B09D8(f32 *arg0, f32 *arg1, f32 lo, f32 hi);
void fn_800B0A1C(void *arg0, s32 arg1, void *arg2);
void fn_800B7AA0(f32 *, f32 *);

/* the current bone's direction in the work area */
#define BONE_DIR ((f32 *)(lbl_801A8D78 + 0xFE0))

/* push the bone along its wind vector, less when it already points that way */
static inline void addWind(B8CBC_Bone *p, B8CBC_Ent *q) {
    B8CBC_Cfg *cfg = p->cfg;
    f32 w[3];
    f32 dir[3];
    if (p->flags & 1) {
        if ((u32)fn_800B0D54(w, &((Vec4F *)lbl_801B1D60)[p->wind].x, 0x78) != 0) {
            f32 s;
            f32 power;
            f32 push;
            fn_800B0BC8(dir, lbl_801A8D78 + 0xC60, q->pos);
            s = w[0] * dir[0] + w[1] * dir[1] + w[2] * dir[2];
            power = 0.5f * (cfg->unk4 + cfg->unkC);
            s = 1.0f + -0.5f * (s - 1.0f);
            power = cfg->unk10 * power;
            push = s * power;
            V3_B8CBC_scaleTo((V3_B8CBC *)w, (V3_B8CBC *)&((Vec4F *)lbl_801B1D60)[p->wind], push);
            V3_B8CBC_add((V3_B8CBC *)BONE_DIR, (V3_B8CBC *)BONE_DIR, (V3_B8CBC *)w);
        }
    }
}

/* build the bone's matrix from its direction */
static inline void buildBoneMtx(B8CBC_Ent *q, f32 *dir) {
    f32 m[12];
    void *mtx = (void *)fn_800B10FC(q->unkA8);
    fn_800B7AA0(dir, m);
    PSMTXConcat(lbl_801A8D78 + 0xCC0, m, mtx);
}

void fn_800BA0AC(u8 *arg0, B8CBC_Bone *bones, B8CBC_Ent *ents, s32 idx) {
    B8CBC_Cfg *cfg;
    s32 near;
    B8CBC_Bone *p = &bones[idx];
    B8CBC_Ent *q = &ents[idx];
    f32 v[4];
    f32 m[12];
    f32 t;
    s32 pitch;
    s32 yaw;

    cfg = p->cfg;
    q->flags |= 0x1C0;
    if (cfg->flags & 0x3000000) {
        fn_800B80A0((u8 *)p, (u8 *)&ents[cfg->parent]);
        fn_800B0BC8(v, lbl_801A8D78 + 0xC60, lbl_80197558);
        V3_B8CBC_scale((V3_B8CBC *)v, cfg->unkC);
        V3_B8CBC_add((V3_B8CBC *)BONE_DIR, (V3_B8CBC *)BONE_DIR, (V3_B8CBC *)v);
        fn_800B0BC8(BONE_DIR, lbl_801A8D78 + 0xC90, BONE_DIR);
        fn_800B0D54(BONE_DIR, BONE_DIR, 0x78);
        fn_800B0A1C(BONE_DIR, 2, BONE_DIR);
        V3_B8CBC_scale((V3_B8CBC *)q->rot, 0.75f);
        V3_B8CBC_sub((V3_B8CBC *)BONE_DIR, (V3_B8CBC *)BONE_DIR, (V3_B8CBC *)p->rot);
        V3_B8CBC_scale((V3_B8CBC *)BONE_DIR, cfg->scale);
        V3_B8CBC_add((V3_B8CBC *)p->vel, (V3_B8CBC *)p->vel, (V3_B8CBC *)BONE_DIR);
        if ((cfg->flags & 0x1000000) && cfg->unk10) {
            fn_800B09D8(p->vel, p->vel, -cfg->unk10, cfg->unk10);
        }
        V3_B8CBC_scale((V3_B8CBC *)p->vel, 0.9f);
        V3_B8CBC_add((V3_B8CBC *)p->rot, (V3_B8CBC *)p->rot, (V3_B8CBC *)p->vel);
        if (cfg->flags & 0x2000000) {
            if (fabs_bits(p->rot[1]) + fabs_bits(p->rot[2]) < cfg->unk10) {
                near = 1;
            } else {
                near = 0;
            }
        }
        p->vel[0] = 0.0f;
        p->rot[0] = 1.0f;
        if (cfg->flags & 0x2000000) {
            if (near) {
                q->rot[1] += 0.1 * p->rot[1];
                q->rot[2] += 0.1 * p->rot[2];
                fn_800B09D8(q->rot, q->rot, -0.030000001f, 0.030000001f);
            } else {
                V3_B8CBC_scale((V3_B8CBC *)p->vel, 0.75f);
            }
        } else {
            q->rot[1] += 0.1 * p->rot[1];
            q->rot[2] += 0.1 * p->rot[2];
            fn_800B09D8(q->rot, q->rot, -0.030000001f, 0.030000001f);
        }
    } else {
        fn_800B80A0((u8 *)p, (u8 *)q);
        addWind(p, q);
        if (p->flags & 2) {
            *(f32 *)(lbl_801A8D78 + 0xFE4) += cfg->unk4;
        } else {
            *(f32 *)(lbl_801A8D78 + 0xFE4) -= cfg->unk4;
        }
        fn_800B8288((u8 *)p, (B8288Ent *)ents, idx, BONE_DIR);
        fn_800B848C((u8 *)p, (B8288Ent *)ents, idx);
        fn_800B86AC((char *)arg0, (char *)p, (s32)ents, BONE_DIR);
        fn_800B0BC8(v, lbl_801A8D78 + 0xC60, lbl_80197558);
        if (p->state & 0x100) {
            V3_B8CBC_scale((V3_B8CBC *)v, 0.5f * cfg->unkC);
        } else {
            V3_B8CBC_scale((V3_B8CBC *)v, cfg->unkC);
        }
        V3_B8CBC_add((V3_B8CBC *)BONE_DIR, (V3_B8CBC *)BONE_DIR, (V3_B8CBC *)v);
        fn_800B0BC8(BONE_DIR, lbl_801A8D78 + 0xC90, BONE_DIR);
        fn_800B0D54(BONE_DIR, BONE_DIR, 0x78);
        fn_800B8CBC(bones, ents, idx, BONE_DIR);
        fn_800B9048(p, (char *)ents, idx, (char *)BONE_DIR);
        if (cfg->flags & 1) {
            fn_800B78F8(v, p->pos);
            p->rot[0] = v[0];
            p->rot[1] = v[1];
            if (p->rot[3]) {
                if (p->rot[3] < 0.0f) {
                    t = absAngle(p->rot[3]);
                    if (t > 180.0f) {
                        t -= 360.0f;
                    }
                    Vec4Set((Vec4F *)v, p->rot[2], t, 0.0f, 0.0f);
                } else {
                    Vec4Set((Vec4F *)v, p->rot[2], p->unk54, 0.0f, 0.0f);
                }
                v[2] = 0.0f;
                pitch = ((s32)(lbl_8020128C * v[0]) + 2) >> 2;
                yaw = ((s32)(lbl_8020128C * v[1]) + 2) >> 2;
                angleToDir(v, pitch, yaw);
                fn_800B7AA0(p->pos, m);
                fn_800B0BC8(v, m, v);
                V3_B8CBC_add((V3_B8CBC *)p->pos, (V3_B8CBC *)p->pos, (V3_B8CBC *)v);
                fn_800B0D54(p->pos, p->pos, 0x78);
                p->state |= 0x80000000;
            } else {
                v[0] += p->rot[2];
                if (v[0] > 180.0f) {
                    v[0] = 180.0f - (v[0] - 180.0f);
                    v[1] += 180.0f;
                } else if (v[0] < 0.0f) {
                    v[0] = -v[0];
                    v[1] += 180.0f;
                }
                pitch = ((s32)(lbl_8020128C * v[0]) + 2) >> 2;
                yaw = ((s32)(lbl_8020128C * v[1]) + 2) >> 2;
                angleToDir(p->pos, pitch, yaw);
                p->pos[3] = v[3];
                p->state |= 0x80000000;
            }
        }
        PSMTXCopy((void *)fn_800B10FC(q->unkA8), lbl_801A8D78 + 0xD20);
        buildBoneMtx(q, p->pos);
        fn_800B89FC((u8 *)p, (u8 *)q, BONE_DIR);
        if (p->state & 0x40) {
            V3_B8CBC_sub((V3_B8CBC *)v, (V3_B8CBC *)BONE_DIR, (V3_B8CBC *)q->pos);
            V3_B8CBC_scale((V3_B8CBC *)v, 0.5f);
            V3_B8CBC_add((V3_B8CBC *)q->pos, (V3_B8CBC *)q->pos, (V3_B8CBC *)v);
        } else if (p->state & 0x80000000) {
            V3_B8CBC_sub((V3_B8CBC *)v, (V3_B8CBC *)p->pos, (V3_B8CBC *)q->pos);
            V3_B8CBC_scale((V3_B8CBC *)v, 0.5f);
            V3_B8CBC_add((V3_B8CBC *)q->pos, (V3_B8CBC *)q->pos, (V3_B8CBC *)v);
        }
        PSMTXCopy(lbl_801A8D78 + 0xD20, (void *)fn_800B10FC(q->unkA8));
    }
    fn_800B0A8C((void *)fn_800B10FC(q->unkA8), p->unk44);
}

void fn_800BABCC(BoneModel *model, BoneSlot *bones, BoneEnt *ents, s32 idx) {
    f32 *g = lbl_80197548;
    BoneSlot *p;
    B8CBC_Cfg *cfg;
    BoneEnt *q;
    s32 moved;

    if (bones != NULL) {
        p = &bones[idx];
        q = &ents[idx];
        cfg = (B8CBC_Cfg *)p->fC;
        if (p->flags & 0x2000) {
            fn_800B0868(p->f14);
            fn_800B0868(q->pos);
            if (p->flags & 0x8000) {
                q->scale[0] = 1.0f;
                q->scale[1] = 1.0f;
                q->scale[2] = 1.0f;
                q->scale[3] = 0.0f;
            }
            fn_800B0A8C((void *)fn_800B10FC(q->jobj), p->f44);
            if (p->flags & 0x2000000) {
                BoneCmd *cmd = (BoneCmd *)p->f8;
                if (cmd != NULL) {
                    q->rot[1] = 0.1 * cmd->x;
                }
            }
            p->flags &= ~0x2000;
        }
        moved = 0;
        if (p->flags & 8) {
            if (!(p->flags & 4)) {
                if ((q->flags & 1) && (p->flags & 0x1000)) {
                    f32 v[4];
                    Vec3Sub((Vec3F *)v, (Vec3F *)&g[4], (Vec3F *)p->f14);
                    Vec3Scale((Vec3F *)v, 0.25f);
                    Vec3Add((Vec3F *)p->f14, (Vec3F *)p->f14, (Vec3F *)v);
                    Vec3Sub((Vec3F *)v, (Vec3F *)&g[4], (Vec3F *)q->pos);
                    Vec3Scale((Vec3F *)v, 0.25f);
                    Vec3Add((Vec3F *)q->pos, (Vec3F *)q->pos, (Vec3F *)v);
                    if (fabs_bits(q->pos[1]) + fabs_bits(q->pos[2]) < 0.1f) {
                        if (p->h5C[7] != 0) {
                            if (!(bones[p->h5C[7]].flags & 0x1000)) {
                                p->flags &= ~0x1000;
                            }
                        } else {
                            p->flags &= ~0x1000;
                        }
                    }
                } else {
                    fn_800B3848(model, bones, ents, idx);
                }
            } else {
                fn_800B3848(model, bones, ents, idx);
            }
            moved = 1;
            q->flags |= 0x1C0;
        }
        if ((q->flags & 1) && (p->flags & 4)) {
            if (moved && (p->flags & 0x20)) {
                copyVec3(p->f14, q->pos);
            }
            if (p->flags & 0x1000) {
                f32 v[4];
                Vec3Sub((Vec3F *)v, (Vec3F *)&g[4], (Vec3F *)p->f14);
                Vec3Scale((Vec3F *)v, 0.25f);
                Vec3Add((Vec3F *)p->f14, (Vec3F *)p->f14, (Vec3F *)v);
                Vec3Sub((Vec3F *)v, (Vec3F *)&g[4], (Vec3F *)q->pos);
                Vec3Scale((Vec3F *)v, 0.25f);
                Vec3Add((Vec3F *)q->pos, (Vec3F *)q->pos, (Vec3F *)v);
                if (fabs_bits(q->pos[1]) + fabs_bits(q->pos[2]) < 0.1f) {
                    p->flags &= ~0x1000;
                }
            } else {
                if (p->flags & 0x802) {
                    if (p->flags & 2) {
                        if (cfg->flags & 0x3000000) {
                            fn_800B0868(p->f34);
                        }
                        fn_800B0850(p->f24);
                        if (cfg->flags & 0x100) {
                            ((EObj *)q->jobj)->f14 |= 0x3800000;
                        }
                    }
                    fn_800B0A8C((void *)fn_800B10FC(q->jobj), p->f44);
                    p->flags &= ~0x802;
                }
                if (!(cfg->flags & 0x100)) {
                    fn_800BA0AC((void *)model, (B8CBC_Bone *)bones, (B8CBC_Ent *)ents, idx);
                }
            }
        }
    }
}

void fn_800BB0CC(char *arg0, s32 arg1) {
    char *p;
    u32 *q;
    s32 i;
    if (arg0 == NULL) return;
    p = *(char **)(arg0 + 0x104);
    if (p != NULL) {
        q = *(u32 **)(p + 0x3C);
        i = 0;
        if (arg1 != 0) {
            while (i < *(s32 *)(p + 0x34)) {
                i++;
                *q &= ~3;
                q += 0x10;
            }
        } else {
            while (i < *(s32 *)(p + 0x34)) {
                i++;
                *q |= 3;
                q += 0x10;
            }
        }
    }
    p = *(char **)(arg0 + 0x108);
    if (p != NULL) {
        q = *(u32 **)(p + 0x3C);
        i = 0;
        if (arg1 != 0) {
            while (i < *(s32 *)(p + 0x34)) {
                i++;
                *q &= ~3;
                q += 0x10;
            }
        } else {
            while (i < *(s32 *)(p + 0x34)) {
                i++;
                *q |= 3;
                q += 0x10;
            }
        }
    }
}

void fn_800BB1A8(char *arg0, char *arg1) {
    extern s32 HSD_Rand();
    extern void fn_800BABCC(void *, void *, s32, s32);
    extern void *lbl_801FF778;
    extern f32 lbl_801FF77C;
    f32 *src = lbl_80197548;
    f32 *p1;
    f32 *p2;
    s32 s = *(s32 *)(arg0 + 0x38);
    char *chan = *(char **)(arg0 + 0x100);
    s32 i;
    s32 r;
    char *c;
    s32 n;
    f32 v;
    if (arg1 != NULL && chan != NULL) {
        lbl_801FF778 = arg1;
        if (arg1 != NULL) {
            lbl_801FF77C = *(f32 *)(arg1 + 0x154);
        } else {
            lbl_801FF77C = 0.0f;
        }
        r = ((s32)(u16)HSD_Rand() * 16) / 65536;
        if (r < 8) {
            p1 = src + 1;
            p2 = src + 2;
            for (i = *(s32 *)(arg1 + 4) * 4; i < (*(s32 *)(arg1 + 4) + 1) * 4; i++) {
                v = src[0];
                if (v > 0.0f) {
                    ((Vec4F *)lbl_801B1D60)[i].x = (src[0] * (f32)HSD_Rand()) / 65536.0f;
                } else if (v < 0.0f) {
                    ((Vec4F *)lbl_801B1D60)[i].x = v + ((-v * (f32)HSD_Rand()) / 65536.0f);
                } else {
                    ((Vec4F *)lbl_801B1D60)[i].x = 0.0f;
                }
                v = *p1;
                if (v > 0.0f) {
                    ((Vec4F *)lbl_801B1D60)[i].y = (*p1 * (f32)HSD_Rand()) / 65536.0f;
                } else if (v < 0.0f) {
                    ((Vec4F *)lbl_801B1D60)[i].y = v + ((-v * (f32)HSD_Rand()) / 65536.0f);
                } else {
                    ((Vec4F *)lbl_801B1D60)[i].y = 0.0f;
                }
                v = *p2;
                if (v > 0.0f) {
                    ((Vec4F *)lbl_801B1D60)[i].z = (*p2 * (f32)HSD_Rand()) / 65536.0f;
                } else if (v < 0.0f) {
                    ((Vec4F *)lbl_801B1D60)[i].z = v + ((-v * (f32)HSD_Rand()) / 65536.0f);
                } else {
                    ((Vec4F *)lbl_801B1D60)[i].z = 0.0f;
                }
            }
        }
        fn_800BB0CC(arg0, 1);
        c = chan;
        for (n = 0; n < *(s32 *)(arg0 + 0x34); n++) {
            if (*(u32 *)(c + 4) & 1) {
                if (r < 8 && (*(u32 *)c & 1)) {
                    s32 wind = (s16)(*(s32 *)(arg1 + 4) * 4 + ((s32)((u16)HSD_Rand() * 4) / 65536));
                    *(s16 *)(c + 0x58) = wind;
                }
                fn_800BABCC(arg0, chan, s, n);
            }
            c += 0x80;
        }
        fn_800BB0CC(arg0, 0);
    }
}

s32 fn_800BB47C(BoneModel *model, G16 **out, SrcEnt *src, u32 flags) {
    BoneSlot *slots = model->slots;
    s32 i;
    B8288Ent *ents = model->ents;
    BoneSlot *slot;
    s32 count;
    HitEnt *hits;
    G16 *set;
    s32 j;
    s32 mtx;

    if (slots != NULL && *out == NULL) {
        count = 0;
        i = 0;
        for (;;) {
            if (src[i].a < 0) break;
            switch (src[i].flags & 0xFF) {
            case 0x12: i += 1; break;
            case 0x22: i += 2; break;
            }
            i++;
            count++;
        }
        if (count != 0) {
            set = fn_80016DE4(count, (O16 *)(lbl_801AA480 + 0xA8));
            if (flags & 0x10000) {
                set->unk2C |= 0x40000000;
            }
            set->unk30 |= flags & 0xFFFF;
            *out = set;
            hits = (HitEnt *)set->ents;
            for (i = 0; i < count; i++) {
                slot = &slots[src->a];
                if (src->flags & 0x10000) {
                    slot->flags |= 0x20000000;
                }
                if (!(flags & 0x80000)) {
                    slot->flags |= 0x40000000;
                }
                slot->f6C[3] = 0.1 * src->d;
                for (j = 3; j < 8; j++) {
                    if (slot->h5C[j] == -1) {
                        slot->h5C[j] = i;
                        break;
                    }
                }
                if (j == 8) {
                    *(u32 *)1 = 0;
                }
                hits[i].bone = src->a;
                mtx = fn_800B10FC(ents[src->a].unkA8);
                hits[i].mtx = mtx;
                switch (src->flags & 0xFF) {
                default:
                    hits[i].type = 0x10008;
                    Vec4Set(&hits[i].f20, 0.0f, 0.0f, 0.0f, 0.01 * src->c);
                    if (src->flags & 0x200) {
                        hits[i].type |= 0x10000000;
                        fn_800B0A8C((void *)mtx, &hits[i].f30);
                        hits[i].f30.w = 1.0f;
                    } else if (src->flags & 0x100) {
                        hits[i].mtx2 = fn_800B10FC(ents[src->b].unkA8);
                        Vec4Set(&hits[i].f30, 0.0f, 0.0f, 0.0f, 1.0f);
                    } else {
                        hits[i].mtx2 = hits[i].mtx;
                        Vec4Set(&hits[i].f30, 0.1 * slot->f6C[3], 0.0f, 0.0f, 1.0f);
                        hits[i].f30.w = 1.0f;
                    }
                    break;
                case 1:
                    hits[i].type = 0x10008;
                    Vec4Set(&hits[i].f20, 0.1 * slot->f6C[3], 0.0f, 0.0f, 0.01 * src->c);
                    if (src->flags & 0x200) {
                        hits[i].type |= 0x10000000;
                        fn_800B0A8C((void *)mtx, &hits[i].f30);
                        hits[i].f30.w = 1.0f;
                    } else if (src->flags & 0x100) {
                        hits[i].mtx2 = fn_800B10FC(ents[src->b].unkA8);
                        Vec4Set(&hits[i].f30, 0.1 * slots[src->b].f6C[3], 0.0f, 0.0f, 1.0f);
                        hits[i].f30.w = 1.0f;
                    } else {
                        hits[i].mtx2 = hits[i].mtx;
                        Vec4Set(&hits[i].f30, 0.0f, 0.0f, 0.0f, 1.0f);
                    }
                    break;
                case 0x10:
                    hits[i].type = 0x10004;
                    Vec4Set(&hits[i].f20, 0.0f, 0.0f, 0.0f, 0.01 * src->c);
                    break;
                case 0x11:
                    hits[i].type = 0x10004;
                    Vec4Set(&hits[i].f20, 0.1 * slot->f6C[3], 0.0f, 0.0f, 0.01 * src->c);
                    break;
                case 0x12: {
                    Vec4F *v = (Vec4F *)(src + 1);
                    hits[i].type = 0x10004;
                    Vec4Set(&hits[i].f20, 0.1 * v->x, 0.1 * v->y, 0.1 * v->z, 0.01 * src->c);
                    src++;
                    break;
                }
                case 0x21:
                    hits[i].type = 0x3F0010;
                    Vec4Set(&hits[i].f20, -(0.01 * src->c), -(0.01 * src->c), -(0.01 * src->c), 0.0f);
                    Vec4Set(&hits[i].f30, 0.01 * src->c, 0.01 * src->c, 0.01 * src->c, 0.0f);
                    break;
                case 0x22: {
                    Vec4F *v = (Vec4F *)(src + 1);
                    hits[i].type = 0x3F0010;
                    src += 2;
                    Vec4Set(&hits[i].f20, 0.1 * v[0].x, 0.1 * v[0].y, 0.1 * v[0].z, 0.1 * v[0].w);
                    Vec4Set(&hits[i].f30, 0.1 * v[1].x, 0.1 * v[1].y, 0.1 * v[1].z, 0.1 * v[1].w);
                    break;
                }
                }
                src++;
            }
            return count;
        }
    }
    return 0;
}

void fn_800BB9A0(char *arg0) {
    if (*(u32 *)(arg0 + 0x100) == 0) {
        if (*(s32 *)(arg0 + 0x34) != 0) {
            *(void **)(arg0 + 0x100) = (void *)fn_80007870(lbl_801A8760, *(s32 *)(arg0 + 0x34) << 7);
            fn_800B7340(*(char **)(arg0 + 0x100), *(s32 *)(arg0 + 0x34), 0);
        } else {
            *(u32 *)(arg0 + 0x100) = 0;
        }
    }
    *(u32 *)(arg0 + 0x108) = 0;
    *(u32 *)(arg0 + 0x104) = 0;
}

void fn_800BBA1C(u8 *arg0) {
    extern void fn_800077F8(void *, void *);
    extern void fn_80017030(void *, void *);
    extern char lbl_801A8760[];
    extern char lbl_801AA480[];
    if (*(void **)(arg0 + 0x100) != NULL) {
        if (*(void **)(arg0 + 0x104) != NULL) {
            fn_80017030(*(void **)(arg0 + 0x104), lbl_801AA480 + 0xA8);
            *(void **)(arg0 + 0x104) = NULL;
        }
        if (*(void **)(arg0 + 0x108) != NULL) {
            fn_80017030(*(void **)(arg0 + 0x108), lbl_801AA480 + 0xA8);
            *(void **)(arg0 + 0x108) = NULL;
        }
        fn_800077F8(lbl_801A8760, *(void **)(arg0 + 0x100));
        *(void **)(arg0 + 0x100) = NULL;
    }
}

void fn_800BBAB0(u8 *arg0) {
    s32 i;
    u32 (*e)[0x20] = *(u32 (**)[0x20])(arg0 + 0x100);
    if (e != NULL) {
        for (i = 0; i < *(s32 *)(arg0 + 0x34); i++) {
            if ((e[i][1] & 1) && (e[i][1] & 4)) {
                e[i][1] |= 2;
            }
        }
    }
}

void fn_800BBAFC(u8 *arg0) {
    s32 i;
    u32 (*e)[0x20] = *(u32 (**)[0x20])(arg0 + 0x100);
    if (e != NULL) {
        for (i = 0; i < *(s32 *)(arg0 + 0x34); i++) {
            if ((e[i][1] & 1) && (e[i][1] & 0x4004)) {
                e[i][1] |= 0x2000;
            }
        }
    }
}

void fn_800BBB48(void) {

}
