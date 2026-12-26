/* 0x800B3848-0x800BBB4C. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80006718.h"
#include "auto/text_80007778.h"
#include "auto/text_8000A300.h"
#include "auto/text_80010120.h"
#include "auto/text_80016DE4.h"
#include "auto/text_8003CC08.h"
#include "auto/text_80042844.h"
#include "auto/text_800B083C.h"
#include "auto/text_800B3848.h"
#include "game/ochi_put.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/random.h"
#include "sysdolphin/baselib/robj.h"
#include "dolphin/dtk.h"
#include "dolphin/mtx.h"

static Chr *boneChr;
static f32 boneGroundY;
static s32 boneOptions;
static f32 boneWindForce[4] = { 0.0f, 0.0f, 0.0f, 0.0f };


static inline f32 fabs_bits(f32 v) {
    *(u32 *)&v &= 0x7FFFFFFF;
    return v;
}

typedef struct Vec4F { f32 x, y, z, w; } Vec4F;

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

static Vec4F boneWind[8];

static f32 boneAxisX[4] = { 1.0f, 0.0f, 0.0f, 0.0f };
static f32 boneAxisNegX[4] = { -1.0f, 0.0f, 0.0f, 0.0f };

/* Commands for single joints and the list of them; nothing uses the list. */
static BoneCmd boneCmds4[2] = {
    { 0x02, 0, 5, 0.0f, 0.0f, 0.0f },
    { 0 },
};
static BoneCmd boneCmds6[2] = {
    { 0x03, 0, 5, 0.0f, 0.0f, 0.0f },
    { 0 },
};
static BoneCmd boneCmds21[2] = {
    { 0x02, 0, 6, 0.0f, 0.0f, 0.0f },
    { 0 },
};
static BoneCmd boneCmds30[4] = {
    { 0x01, 0, 8, 0.25f, 0.5f, 0.5f },
    { 0x80, 0, 8, -0.2f, 0.0f, 0.0f },
    { 0xC1, 0, 8, -0.2f, 0.0f, 0.0f },
    { 0 },
};
static BoneCmd boneCmds31[2] = {
    { 0x01, 0, 8, -0.33333f, 0.0f, 0.0f },
    { 0 },
};
static BoneCmd boneCmds32[3] = {
    { 0x01, 0, 9, 0.0f, 0.5f, 0.5f },
    { 0xC0, 0, 9, -0.1f, 0.0f, 0.0f },
    { 0 },
};
static BoneCmd boneCmds33[2] = {
    { 0x01, 0, 10, 0.16667f, 0.0f, 0.0f },
    { 0 },
};
static BoneCmd boneCmds34[2] = {
    { 0x01, 0, 10, 0.66667f, 0.5f, 0.5f },
    { 0 },
};
static BoneCmd boneCmds35[4] = {
    { 0x01, 0, 12, 0.25f, 0.5f, 0.5f },
    { 0x80, 0, 12, -0.2f, 0.0f, 0.0f },
    { 0xC1, 0, 12, -0.2f, 0.0f, 0.0f },
    { 0 },
};
static BoneCmd boneCmds36[2] = {
    { 0x01, 0, 12, -0.33333f, 0.0f, 0.0f },
    { 0 },
};
static BoneCmd boneCmds37[3] = {
    { 0x01, 0, 13, 0.0f, 0.5f, 0.5f },
    { 0xC0, 0, 13, -0.1f, 0.0f, 0.0f },
    { 0 },
};
static BoneCmd boneCmds38[2] = {
    { 0x01, 0, 14, 0.16667f, 0.0f, 0.0f },
    { 0 },
};
static BoneCmd boneCmds39[2] = {
    { 0x01, 0, 14, 0.66667f, 0.5f, 0.5f },
    { 0 },
};
static BoneCmd boneCmds40[3] = {
    { 0x01, 0, 15, 0.25f, 0.5f, 0.5f },
    { 0x83, 0, 15, -1.0f, -40.0f, 0.0f },
    { 0 },
};
static BoneCmd boneCmds41[2] = {
    { 0x01, 0, 15, -0.5f, 0.0f, 0.0f },
    { 0 },
};
static BoneCmd boneCmds42[3] = {
    { 0x01, 0, 16, 0.0f, 0.5f, 0.5f },
    { 0x40, 0, 16, 0.0f, 0.0f, 0.125f },
    { 0 },
};
static BoneCmd boneCmds43[2] = {
    { 0x01, 0, 16, -0.5f, 0.0f, 0.0f },
    { 0 },
};
static BoneCmd boneCmds44[2] = {
    { 0x01, 0, 17, 0.5f, 0.76923f, 0.76923f },
    { 0 },
};
static BoneCmd boneCmds45[2] = {
    { 0x04, 0, 0, 0.0f, 0.0f, 0.0f },
    { 0 },
};
static BoneCmd boneCmds46[3] = {
    { 0x01, 0, 18, 0.25f, 0.5f, 0.5f },
    { 0x83, 0, 18, -1.0f, -40.0f, 0.0f },
    { 0 },
};
static BoneCmd boneCmds47[2] = {
    { 0x01, 0, 18, -0.5f, 0.0f, 0.0f },
    { 0 },
};
static BoneCmd boneCmds48[3] = {
    { 0x01, 0, 19, 0.0f, 0.5f, 0.5f },
    { 0x40, 0, 19, 0.0f, 0.0f, 0.125f },
    { 0 },
};
static BoneCmd boneCmds49[2] = {
    { 0x01, 0, 19, -0.5f, 0.0f, 0.0f },
    { 0 },
};
static BoneCmd boneCmds50[2] = {
    { 0x01, 0, 20, 0.5f, 0.76923f, 0.76923f },
    { 0 },
};
static BoneCmd boneCmds51[2] = {
    { 0x04, 0, 0, 0.0f, 0.0f, 0.0f },
    { 0 },
};

/* GUESS: name */
static struct BoneCmdEntry {
    s32 joint;
    BoneCmd *cmds;
} boneCmdList[] = {
    { 4, boneCmds4 },
    { 6, boneCmds6 },
    { 21, boneCmds21 },
    { 30, boneCmds30 },
    { 31, boneCmds31 },
    { 32, boneCmds32 },
    { 33, boneCmds33 },
    { 34, boneCmds34 },
    { 35, boneCmds35 },
    { 36, boneCmds36 },
    { 37, boneCmds37 },
    { 38, boneCmds38 },
    { 39, boneCmds39 },
    { 40, boneCmds40 },
    { 41, boneCmds41 },
    { 42, boneCmds42 },
    { 43, boneCmds43 },
    { 44, boneCmds44 },
    { 45, boneCmds45 },
    { 46, boneCmds46 },
    { 47, boneCmds47 },
    { 48, boneCmds48 },
    { 49, boneCmds49 },
    { 50, boneCmds50 },
    { 51, boneCmds51 },
    { -1, NULL },
};
static s16 boneUnusedJoints[6] = { 92, 93, 94, 95, 102, 0 };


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


void boneRunCommands(Model *model, BoneSlot *bones, ModelJoint *ents, s32 idx) {
    s16 *ids;
    f32 ang[4];
    f32 dir[4];
    f32 a;
    f32 b;
    f32 *g = boneWindForce;
    ModelJoint *q = &ents[idx];
    BoneSlot *p = &bones[idx];
    BoneCmd *cmd = (BoneCmd *)p->commands;
    s32 done = 0;
    f32 *mtx0 = (f32 *) sysWork.workMtx[0];
    s32 last = -1;

    for (;; cmd++) {
        if (last != cmd->idx) {
            done = 0;
            last = cmd->idx;
        }
        if ((cmd->op & 0xC0) == 0x40 && !(done & 1)) {
            if (ents[cmd->idx].quat.x < 0.0f) {
                if (ents[cmd->idx].quat.z < 0.0f) {
                    a = -1.0f + (-1.0f - ents[cmd->idx].quat.z);
                } else {
                    a = 1.0f + (1.0f - ents[cmd->idx].quat.z);
                }
                if (ents[cmd->idx].quat.y < 0.0f) {
                    b = -1.0f + (-1.0f - ents[cmd->idx].quat.y);
                } else {
                    b = 1.0f + (1.0f - ents[cmd->idx].quat.y);
                }
            } else {
                a = ents[cmd->idx].quat.z;
                b = ents[cmd->idx].quat.y;
            }
            done |= 1;
        } else if ((cmd->op & 0x80) && !(done & 2)) {
            axisToRot(ang, &ents[cmd->idx].quat.x);
            done |= 2;
        }
        if ((cmd->op & 0xC0) == 0xC0 && !(done & 4)) {
            Vec3Add((Vec3F *)dir, (Vec3F *)&ents[cmd->idx].quat, (Vec3F *)&g[8]);
            Vec3Scale((Vec3F *)dir, 0.5f);
            axisToMtx(dir, mtx0);
            Vec4Set((Vec4F *)dir, ang[0] * cmd->x, 0.0f, 0.0f, 0.0f);
            mtxMultVec(dir, mtx0, dir);
            done |= 4;
        }

        switch (cmd->op) {
        case 1:
            q->quat.w = cmd->x * ents[cmd->idx].quat.w;
            if (cmd->y || cmd->z) {
                f32 v[4];
                axisToRot(v, &ents[cmd->idx].quat.x);
                v[0] *= 0.5f * (cmd->y + cmd->z);
                v[3] = q->quat.w;
                rotToAxis(&q->quat.x, v);
            }
            break;
        case 2:
            copyVec4(&q->quat.x, &ents[cmd->idx].quat.x);
            break;
        case 3:
            if (q->flags & 1) {
                f32 v[4];
                f32 w[4];
                f32 m[12];
                void *mtx;
                f32 y;
                f32 k;
                if (!(boneOptions & 1) && p->target != NULL) {
                    mtxGetTrans(jobjGetMtx(q->jobj), v);
                    mtxGetTrans(jobjGetMtx(p->target), w);
                    Vec3Sub((Vec3F *)v, (Vec3F *)w, (Vec3F *)v);
                } else {
                    mtxGetTrans(jobjGetMtx(q->jobj), v);
                    HSD_CObjGetEyePosition(camGetCObj(0), (Vec *) w);
                    Vec3Sub((Vec3F *)v, (Vec3F *)w, (Vec3F *)v);
                }
                vecNormalize(v, v, 0x79);
                mtx = jobjGetMtx(ents[cmd->idx].jobj);
                PSMTXConcat(mtx, q->mtx, (f32 (*)[4]) m);
                PSMTXInverse((f32 (*)[4]) m, (f32 (*)[4]) m);
                mtxClearTrans(m);
                vec4SetUnitY(w);
                mtxMultVec(w, m, w);
                w[3] = 0.75f * q->quat.w;
                axisToMtx(w, m);
                PSMTXConcat(mtx, (f32 (*)[4]) m, (f32 (*)[4]) m);
                PSMTXInverse((f32 (*)[4]) m, (f32 (*)[4]) m);
                mtxClearTrans(m);
                mtxMultVec(v, m, v);
                vecDirToAngleDeg(v, v);
                y = v[1];
                if (p->h5C[0] == 0 && __abs(boneChr->angleDiff) < 0x1000 && fabs_bits(y) > 110.0f) {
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
                vecAngleToDirDeg(v, v);
                Vec3Scale((Vec3F *)v, k);
                Vec3Add((Vec3F *)v, (Vec3F *)v, (Vec3F *)w);
                vecNormalize(v, v, 0x78);
                v[3] = y;
                Vec4Add((Vec4F *)v, (Vec4F *)v, (Vec4F *)&g[4]);
                Vec4Scale((Vec4F *)v, 0.5f);
                if (boneChr->stateFlags & 0x40000000) {
                    copyVec4(&q->quat.x, v);
                } else {
                    Vec4Sub((Vec4F *)v, (Vec4F *)v, (Vec4F *)&q->quat);
                    Vec4Scale((Vec4F *)v, 0.25f);
                    Vec4Add((Vec4F *)&q->quat, (Vec4F *)&q->quat, (Vec4F *)v);
                }
            }
            break;
        case 4: {
            f32 m[12];
            f32 m2[12];
            f32 v[4];
            f32 w[4];
            f32 h;
            PSMTXConcat(jobjGetMtx(p->parent), q->mtx, (f32 (*)[4]) m);
            PSMTXIdentity((f32 (*)[4]) m2);
            h = 0.1 * p->f6C[3];
            if (h < 0.1) {
                h = 1.3f;
            }
            mtxSetTrans(m2, h, 0.0f, 0.0f);
            PSMTXConcat((f32 (*)[4]) m, (f32 (*)[4]) m2, (f32 (*)[4]) m2);
            if (m2[7] < boneGroundY) {
                void *mtx = jobjGetMtx(q->jobj);
                PSMTXIdentity((f32 (*)[4]) m);
                mtxSetTrans(m, h, 0.0f, 0.0f);
                PSMTXConcat(mtx, (f32 (*)[4]) m, (f32 (*)[4]) m);
                PSMTXConcat(jobjGetMtx(p->parent), q->mtx, (f32 (*)[4]) m2);
                PSMTXInverse((f32 (*)[4]) m2, (f32 (*)[4]) m2);
                mtxClearTrans(m2);
                mtxGetTrans(mtx, v);
                mtxGetTrans(m, w);
                v[1] = w[1] = (f32)(f64)boneGroundY;
                Vec3Sub((Vec3F *)v, (Vec3F *)w, (Vec3F *)v);
                vecNormalize(v, v, 0x78);
                mtxMultVec(v, m2, v);
                v[2] = 0.0f;
                if (v[1] > 0.0f) {
                    v[1] = 0.0f;
                }
                copyVec3(&q->quat.x, v);
                axisToRot(v, &q->quat.x);
                if (v[0] > 85.0f) {
                    v[0] = 85.0f;
                }
                v[3] = 0.0f;
                rotToAxis(&q->quat.x, v);
            } else if (q->quat.y || q->quat.z) {
                Vec3Sub((Vec3F *)v, (Vec3F *)&g[4], (Vec3F *)&q->quat);
                Vec3Scale((Vec3F *)v, 0.375f);
                Vec3Add((Vec3F *)&q->quat, (Vec3F *)&q->quat, (Vec3F *)v);
            }
            break;
        }
        case 5:
            if ((q->flags & 1) && !(p->flags & 0x10000) && !(bones[(s32)cmd->z].flags & 0x90000) && !(boneOptions & 2)) {
                if (p->mode & 0x400) {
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
                            p->mode &= ~0x400;
                        }
                        break;
                    default:
                        p->f6C[0] = 0.0f;
                        break;
                    }
                    vecFromRollDeg(&q->quat.x, p->f6C[0]);
                } else {
                    BonePose *pose = (BonePose *)bones[1].target;
                    if (pose != NULL) {
                        f32 v[4];
                        Vec4Sub((Vec4F *)v, &pose[3].pos, (Vec4F *)&q->quat);
                        Vec4Scale((Vec4F *)v, cmd->y);
                        Vec4Add((Vec4F *)&q->quat, (Vec4F *)&q->quat, (Vec4F *)v);
                        p->f6C[0] = vecGetRollDeg(&q->quat.x);
                    } else {
                        p->f6C[0] += -p->f6C[0] * cmd->y;
                        vecFromRollDeg(&q->quat.x, p->f6C[0]);
                    }
                }
            } else {
                if (p->f5A != 0) {
                    p->f5A = 0;
                }
                p->f6C[0] = vecGetRollDeg(&q->quat.x);
            }
            break;
        case 6:
            if (!(p->flags & 0x20000) && !(boneOptions & 2)) {
                if (cmd->idx >= 0 || !(bones[__abs(cmd->idx)].flags & 0x20000)) {
                    if (p->mode & 0x800) {
                        p->f6C[0] += 0.5f * (p->f6C[1] - p->f6C[0]);
                        vecFromRollDeg(&q->quat.x, p->f6C[0]);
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
                            vecFromRollDeg(&q->quat.x, p->f6C[0]);
                        } else {
                            BonePose *pose = (BonePose *)bones[1].target;
                            if (pose != NULL) {
                                f32 v[4];
                                s32 i;
                                for (i = 0; i < 13; i++) {
                                    if (idx == i + 0x5A) {
                                        break;
                                    }
                                }
                                Vec4Sub((Vec4F *)v, &pose[i].pos, (Vec4F *)&q->quat);
                                Vec4Scale((Vec4F *)v, 0.5f);
                                Vec4Add((Vec4F *)&q->quat, (Vec4F *)&q->quat, (Vec4F *)v);
                                p->f6C[0] = vecGetRollDeg(&q->quat.x);
                            } else {
                                p->f6C[0] += 0.5f * (cmd->y - p->f6C[0]);
                                vecFromRollDeg(&q->quat.x, p->f6C[0]);
                            }
                        }
                    }
                } else {
                    if (p->f5A != 0) {
                        p->f5A = 0;
                    }
                    p->f6C[0] = vecGetRollDeg(&q->quat.x);
                }
            } else {
                if (p->f5A != 0) {
                    p->f5A = 0;
                }
                p->f6C[0] = vecGetRollDeg(&q->quat.x);
            }
            break;
        case 7:
            if (q->flags & 1) {
                f32 v[4];
                f32 w[4];
                f32 m[12];
                if (p->flags & 0x4000000) {
                    Vec3Sub((Vec3F *)v, (Vec3F *)&g[4], (Vec3F *)&q->quat);
                    Vec3Scale((Vec3F *)v, 0.75f);
                    Vec3Add((Vec3F *)&q->quat, (Vec3F *)&q->quat, (Vec3F *)v);
                } else {
                    if (!(boneOptions & 1) && p->target != NULL) {
                        mtxGetTrans(jobjGetMtx(q->jobj), v);
                        mtxGetTrans(jobjGetMtx(p->target), w);
                        Vec3Sub((Vec3F *)v, (Vec3F *)w, (Vec3F *)v);
                    } else {
                        mtxGetTrans(jobjGetMtx(q->jobj), v);
                        HSD_CObjGetEyePosition(camGetCObj(0), (Vec *) w);
                        Vec3Sub((Vec3F *)v, (Vec3F *)w, (Vec3F *)v);
                    }
                    vecNormalize(v, v, 0x78);
                    PSMTXConcat(jobjGetMtx(p->parent), q->mtx, (f32 (*)[4]) m);
                    PSMTXInverse((f32 (*)[4]) m, (f32 (*)[4]) m);
                    mtxClearTrans(m);
                    mtxMultVec(v, m, v);
                    Vec3Add((Vec3F *)v, (Vec3F *)&g[4], (Vec3F *)v);
                    Vec3Scale((Vec3F *)v, 0.5f);
                    vecNormalize(v, v, 0x78);
                    v[0] = fabs_bits(v[0]);
                    if (v[0] < 0.5f) {
                        v[0] = 0.5f;
                    }
                    clampAbs(&v[2], cmd->x);
                    clampAbs(&v[1], cmd->y);
                    vecNormalize(v, v, 0x78);
                    Vec3Sub((Vec3F *)v, (Vec3F *)v, (Vec3F *)&q->quat);
                    Vec3Add((Vec3F *)&q->quat, (Vec3F *)&q->quat, (Vec3F *)v);
                }
            } else if (!(p->mode & 0x80)) {
                f32 v[4];
                Vec3Sub((Vec3F *)v, (Vec3F *)p->rot, (Vec3F *)&q->quat);
                Vec3Scale((Vec3F *)v, 0.5f);
                Vec3Add((Vec3F *)&q->quat, (Vec3F *)&q->quat, (Vec3F *)v);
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
                        if (bones[other].mode & 0x1000) {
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
                                bones[other].mode &= ~0x1000;
                            }
                        }
                        q->scale.x += 0.25f * (bones[other].f6C[3] - q->scale.x);
                    }
                } else {
                    on = 1;
                    if (p->f6C[0]) {
                        rate = p->f6C[0];
                    }
                    q->scale.x += 0.25f * (p->f6C[3] - q->scale.x);
                }
                if (on != 0) {
                    if (p->mode & 0x1000) {
                        on++;
                    }
                    if (p->h5C[1] != 0) {
                        p->h5C[1]--;
                        if (p->h5C[1] == 0) {
                            p->mode &= ~0x1000;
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
                            v[0] = p->vel[0] - q->quat.x;
                            v[1] = p->vel[1] - q->quat.y;
                            v[2] = p->vel[2] - q->quat.z;
                        } else {
                            v[0] = p->rot[0] - q->quat.x;
                            v[1] = p->rot[1] - q->quat.y;
                            v[2] = p->rot[2] - q->quat.z;
                        }
                        Vec3Scale((Vec3F *)v, rate);
                        Vec3Add((Vec3F *)&q->quat, (Vec3F *)&q->quat, (Vec3F *)v);
                    } else {
                        if (p->f5A != 0) {
                            p->f5A = 0;
                        }
                        Vec4Set((Vec4F *)v, cmd->x, cmd->y, 0.0f, cmd->z);
                        rotToAxis(v, v);
                        Vec4Sub((Vec4F *)v, (Vec4F *)v, (Vec4F *)&q->quat);
                        Vec4Scale((Vec4F *)v, 0.125f);
                        Vec4Add((Vec4F *)&q->quat, (Vec4F *)&q->quat, (Vec4F *)v);
                    }
                }
            }
            break;
        case 0xA:
            if (q->flags & 1) {
                f32 v[4];
                Vec3Sub((Vec3F *)v, (Vec3F *)&g[4], (Vec3F *)&q->quat);
                Vec3Scale((Vec3F *)v, 0.25f);
                Vec3Add((Vec3F *)&q->quat, (Vec3F *)&q->quat, (Vec3F *)v);
                q->translate.x += 0.25 * (0.1 * -cmd->x - q->translate.x);
            }
            break;
        case 0xD: {
            f32 v[4];
            f32 w[4];
            f32 lim = fabs_bits(cmd->x);
            f32 d;
            axisToRot(v, &q->quat.x);
            axisToRot(w, &ents[cmd->idx].quat.x);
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
                    rotToAxis(&q->quat.x, v);
                } else {
                    v[1] += 0.25f * (d - v[1]);
                    rotToAxis(&q->quat.x, v);
                }
            } else if (cmd->flags & 0x80) {
                Vec3Sub((Vec3F *)v, (Vec3F *)&g[4], (Vec3F *)&q->quat);
                Vec3Scale((Vec3F *)v, 0.5f);
                Vec3Add((Vec3F *)&q->quat, (Vec3F *)&q->quat, (Vec3F *)v);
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
                    axisToRot(v, &q->quat.x);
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
                    rotToAxis(&q->quat.x, v);
                }
            } else {
                f32 v[4];
                axisToRot(v, &q->quat.x);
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
                    rotToAxis(w, w);
                } else {
                    axisToRot(v, &q->quat.x);
                    if (cmd->flags & 1) {
                        v[1] = cmd->y;
                    }
                }
                if (cmd->flags & 4) {
                    if (cmd->flags & 8) {
                        vec4Lerp(&q->quat.x, w, &q->quat.x, cmd->z);
                    } else {
                        vec4Lerp(v, w, v, cmd->z);
                    }
                } else {
                    if (p->h5C[0] != 0) {
                        p->f6C[0] = cmd->z;
                        p->h5C[0] = 0;
                    }
                    if (p->f6C[0]) {
                        if (boneCountDown(&p->f6C[0], &t, 1.0f)) {
                            Vec4Copy((Vec4F *)v, (Vec4F *)w);
                        } else if (cmd->flags & 8) {
                            vec4Lerp(&q->quat.x, w, &q->quat.x, t);
                        } else {
                            vec4Lerp(v, w, v, t);
                        }
                    }
                }
                if (!(cmd->flags & 8)) {
                    rotToAxis(&q->quat.x, v);
                }
            } else if (cmd->flags & 2) {
                if (cmd->flags & 4) {
                    vec4Lerp(&q->quat.x, &g[4], &q->quat.x, cmd->z);
                } else {
                    vec4Lerp(&q->quat.x, &g[4], &q->quat.x, 0.25f);
                }
            }
            break;
        case 0x17: {
            f32 v[4];
            f32 t;
            if (!(cmd->flags & 0x10)) {
                if (q->flags & 1) {
                    Vec4Set((Vec4F *)v, cmd->x, cmd->y, cmd->z, 0.0f);
                    vecLerp(&q->scale.x, v, &q->scale.x, 0.25f);
                } else if (cmd->flags & 1) {
                    Vec4Set((Vec4F *)v, 1.0f, 1.0f, 1.0f, 0.0f);
                    vecLerp(&q->scale.x, v, &q->scale.x, 0.25f);
                }
            } else {
                if (q->flags & 1) {
                    if (p->f6C[0]) {
                        Vec4Set((Vec4F *)v, cmd->x, cmd->y, cmd->z, 0.0f);
                        if (boneCountDown(&p->f6C[0], &t, 1.0f)) {
                            copyVec4(&q->scale.x, v);
                        } else {
                            vecLerp(&q->scale.x, v, &q->scale.x, t);
                        }
                    }
                } else {
                    if (p->f6C[0]) {
                        Vec4Set((Vec4F *)v, 1.0f, 1.0f, 1.0f, 0.0f);
                        if (boneCountDown(&p->f6C[0], &t, 1.0f)) {
                            copyVec4(&q->scale.x, v);
                        } else {
                            vecLerp(&q->scale.x, v, &q->scale.x, t);
                        }
                    }
                }
            }
            break;
        }
        case 0x18:
            if (p->h5C[0] == 0) {
                p->h5C[0] = cmd->idx;
                p->vel[0] += cmd->x * randRange(-1.0f, 1.0f);
                p->vel[1] += cmd->y * randRange(-1.0f, 1.0f);
                p->vel[2] += cmd->z * randRange(-1.0f, 1.0f);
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
                p->wind = cmd->z + randRange(cmd->x, cmd->y);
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
                rotToAxis(&q->quat.x, v);
            } else {
                p->h5C[0]--;
            }
            vecLerp(&q->quat.x, &g[4], &q->quat.x, 0.25f);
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
                rotToAxis(&q->quat.x, v);
            } else {
                p->h5C[0]--;
            }
            vecLerp(&q->quat.x, &g[4], &q->quat.x, 0.02f);
            break;
        case 0x20: {
            BonePose *pose = (BonePose *)p->target;
            f32 *time = p->rot;
            f32 *end = &p->rot[1];
            f32 *step = &p->rot[2];
            if (pose != NULL && p->rot[0] >= 0.0f) {
                s32 i;
                s32 n;
                if (boneCountUp(time, *end, *step)) {
                    ids = (s16 *)&g[0x130];
                    for (i = n = 0; i < 13; i++) {
                        if ((p->flags & 0x80000) && i + 0x5A == ids[n]) {
                            n++;
                        } else {
                            poseToJoint(&model->joints[i + 0x5A], &pose[i + p->h5C[5] * 13]);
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
                            poseBlendJoint((f32 *)&model->joints[i + 0x5A], (f32 *)&pose[i + p->h5C[5] * 13], dt);
                        }
                    }
                }
            }
            break;
        }
        case 0x21: {
            BonePose *pose = (BonePose *)p->target;
            Vec4F *track = (Vec4F *)p->w7C[0];
            f32 *t = p->vel;
            f32 *tEnd = &p->vel[1];
            f32 *tStep = &p->vel[2];
            f32 *frame = &p->vel[3];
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
                                Vec4Sub((Vec4F *)v, &pose[k * 13 + i].pos, (Vec4F *)&model->joints[i + 0x5A].quat);
                                Vec4Scale((Vec4F *)v, 0.25f);
                                Vec4Add((Vec4F *)&model->joints[i + 0x5A].quat, (Vec4F *)&model->joints[i + 0x5A].quat, (Vec4F *)v);
                                Vec3Sub((Vec3F *)v, (Vec3F *)&pose[k * 13 + i].scale, (Vec3F *)&model->joints[i + 0x5A].scale);
                                Vec3Scale((Vec3F *)v, 0.25f);
                                Vec3Add((Vec3F *)&model->joints[i + 0x5A].scale, (Vec3F *)&model->joints[i + 0x5A].scale, (Vec3F *)v);
                                Vec3Sub((Vec3F *)v, (Vec3F *)&pose[k * 13 + i].rot, (Vec3F *)&model->joints[i + 0x5A].translate);
                                Vec3Scale((Vec3F *)v, 0.25f);
                                Vec3Add((Vec3F *)&model->joints[i + 0x5A].translate, (Vec3F *)&model->joints[i + 0x5A].translate, (Vec3F *)v);
                                model->joints[i + 0x5A].flags |= 0x1C0;
                                n++;
                            }
                        }
                    }
                } else if (pose != NULL && track != NULL && p->h5C[7] != 0 && p->h5C[1] < p->h5C[7] && p->vel[0] >= 0.0f) {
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
                    if (boneCountUp(t, *tEnd, *tStep)) {
                        ids = (s16 *)&g[0x130];
                        for (i = n = 0; i < 13; i++) {
                            if (i + 0x5A == ids[n]) {
                                poseToJoint(&model->joints[i + 0x5A], &pose[k * 13 + i]);
                                n++;
                            }
                        }
                        p->h5C[1]++;
                        p->h5C[4] = k;
                        if (p->h5C[1] < p->h5C[7]) {
                            p->h5C[3] = HSD_Rand() & 3;
                            Vec4Copy((Vec4F *)p->vel, &track[p->h5C[1]]);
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
                                poseBlendJoint((f32 *)&model->joints[i + 0x5A], (f32 *)&pose[k * 13 + i], dt);
                                n++;
                            }
                        }
                    }
                }
            }
            break;
        }
        case 0x22: {
            BonePose *pose = (BonePose *)p->target;
            f32 *t = p->rot;
            f32 *end = &p->rot[1];
            f32 *step = &p->rot[2];
            if (pose != NULL && p->rot[0] >= 0.0f) {
                s32 i;
                if (boneCountUp(t, *end, *step)) {
                    for (i = 0; i < cmd->flags; i++) {
                        poseToJoint(&model->joints[cmd->idx + i], &pose[i + p->h5C[6] * 13]);
                    }
                    *t = -1.0f;
                } else {
                    f32 dt = *end - *t;
                    for (i = 0; i < cmd->flags; i++) {
                        poseBlendJoint((f32 *)&model->joints[cmd->idx + i], (f32 *)&pose[i + p->h5C[6] * 13], dt);
                    }
                }
            }
            break;
        }
        case 0x30: {
            f32 v[4];
            f32 m[12];
            f32 inv[12];
            PSMTXConcat(jobjGetMtx(p->parent), q->mtx, (f32 (*)[4]) m);
            mtxClearTrans(m);
            PSMTXInverse((f32 (*)[4]) m, (f32 (*)[4]) inv);
            mtxMultVec(v, m, &g[4]);
            Vec3Scale((Vec3F *)v, cmd->z);
            v[1] += cmd->y;
            mtxMultVec(v, inv, v);
            vecNormalize(v, v, 0x78);
            {
                f32 swing = -(0.575f * (v[1] - 1.0f));
                q->translate.y += 0.1 * (0.125f * (cmd->x * swing - q->translate.y));
            }
            break;
        }
        case 0x31: {
            f32 v[4];
            f32 m[12];
            f32 inv[12];
            f32 swing;
            PSMTXConcat(jobjGetMtx(p->parent), q->mtx, (f32 (*)[4]) m);
            mtxClearTrans(m);
            PSMTXInverse((f32 (*)[4]) m, (f32 (*)[4]) inv);
            mtxMultVec(v, m, &g[4]);
            Vec3Scale((Vec3F *)v, cmd->z);
            v[1] += cmd->y;
            mtxMultVec(v, inv, v);
            vecNormalize(v, v, 0x78);
            if (v[1] < 0.0f) {
                swing = -(1.15f * v[1]);
                q->translate.y += 0.1 * (0.125f * (cmd->x * swing - q->translate.y));
            } else {
                q->translate.y += 0.1 * (0.125f * -q->translate.y);
            }
            break;
        }
        case 0x40:
            q->translate.x = 0.01 * (cmd->x * ents[cmd->idx].quat.w + 90.0f * a * cmd->y + 90.0f * b * cmd->z);
            break;
        case 0x41:
            q->translate.y = -(0.01 * (cmd->x * ents[cmd->idx].quat.w + 90.0f * a * cmd->y + 90.0f * b * cmd->z));
            break;
        case 0x42:
            q->translate.z = -(0.01 * (cmd->x * ents[cmd->idx].quat.w + 90.0f * a * cmd->y + 90.0f * b * cmd->z));
            break;
        case 0x80:
            q->translate.x = 0.01 * (ang[0] * cmd->x);
            break;
        case 0x81:
            q->translate.y = -(0.01 * (ang[0] * cmd->x));
            break;
        case 0x82:
            q->translate.z = -(0.01 * (ang[0] * cmd->x));
            break;
        case 0x83:
            q->translate.x = limitCmdRot(0.01 * (ang[0] * cmd->x), cmd);
            break;
        case 0x84:
            q->translate.y = -limitCmdRot(0.01 * (ang[0] * cmd->x), cmd);
            break;
        case 0x85:
            q->translate.z = -limitCmdRot(0.01 * (ang[0] * cmd->x), cmd);
            break;
        case 0x90: {
            f32 v[4];
            f32 w[4];
            f32 m[12];
            f32 m2[12];
            f32 s;
            if ((cmd->flags & 0x80) && !(p->flags & 0x200000)) {
                mtxMultVecSR(w, q->mtx[0], &g[4]);
                axisToRot(w, w);
                p->rot[2] = w[0];
                p->rot[3] = w[1];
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
            axisToRot(v, &q->quat.x);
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
                t = fabs_bits(ents[cmd->idx].quat.w);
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
                t = fabs_bits(ents[cmd->idx].quat.w);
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
                rotToAxis(v, v);
                axisToMtx(v, m);
                Vec4Set((Vec4F *)w, p->rot[2], p->rot[3], 0.0f, 0.0f);
                rotToAxis(w, w);
                axisToMtx(w, m2);
                mtxGetTrans(q->mtx, v);
                PSMTXConcat((f32 (*)[4]) m2, (f32 (*)[4]) m, q->mtx);
                mtxSetTransVec(v, q->mtx);
            } else {
                rotToAxis(&q->quat.x, v);
            }
            break;
        }
        case 0xC0:
            q->translate.x = -(0.01 * dir[0]);
            q->translate.y = -(0.01 * dir[1]);
            break;
        case 0xC1:
            q->translate.y = -(0.01 * dir[1]);
            q->translate.z = -(0.01 * dir[2]);
            break;
        case 0xC2:
            q->translate.x = -(0.01 * dir[0]);
            q->translate.z = -(0.01 * dir[2]);
            break;
        case 0xC3:
            q->translate.x = -(0.01 * dir[0]);
            q->translate.y = -(0.01 * dir[1]);
            q->translate.z = -(0.01 * dir[2]);
            break;
        case 9:
        case 0x23:
            break;
        default:
            return;
        }
    }
}

void boneSetVec(Model *model, s32 arg1, u32 arg2, f32 *arg3) {
    BoneSlot *bones = model->bones;
    ModelJoint *joints = model->joints;
    BoneSlot *p;
    ModelJoint *q;
    if (bones == NULL) return;
    p = &bones[arg1];
    q = &joints[arg1];
    switch (arg2) {
    case 0:
        p->rot[0] = arg3[0];
        p->rot[1] = arg3[1];
        p->rot[2] = arg3[2];
        p->rot[3] = arg3[3];
        break;
    case 1:
        p->vel[0] = arg3[0];
        p->vel[1] = arg3[1];
        p->vel[2] = arg3[2];
        p->vel[3] = arg3[3];
        break;
    case 2:
        rotToAxis(p->rot, arg3);
        p->rot[3] = arg3[3];
        break;
    case 3:
        rotToAxis(p->vel, arg3);
        p->vel[3] = arg3[3];
        break;
    case 8:
        q->quat.x = arg3[0];
        q->quat.y = arg3[1];
        q->quat.z = arg3[2];
        q->quat.w = arg3[3];
        break;
    case 9:
        rotToAxis(&q->quat.x, arg3);
        q->quat.w = arg3[3];
        break;
    }
}

void boneSetInt(Model *model, s32 i, s32 k, s32 v) {
    BoneSlot *p = model->bones;
    if (p != NULL) {
        p += i;
        switch (k) {
        default:
            if (k < 1) p->w7C[k] = v;
            break;
        case 1: p->target = (void *) v; break;
        case 2: p->parent = (HSD_JObj *) v; break;
        case 3: p->commands = v; break;
        case 4: p->swing = (BoneSwing *) v; break;
        }
    }
}

void boneSetFloat(Model *model, s32 i, s32 k, f32 v) {
    BoneSlot *p = model->bones;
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

void boneSetShort(Model *model, s32 i, s32 k, s16 v) {
    BoneSlot *p = model->bones;
    if (p != NULL) {
        p += i;
        switch (k) {
        default:
            if (k < 8) p->h5C[k] = v;
            break;
        case 8: p->wind = v; break;
        case 9: p->f5A = v; break;
        }
    }
}

f32 vecGetRollDeg(void *arg0) {
    return 0.005493164f * (f32) mathAtan2(M2C_FIELD(arg0, f32 *, 4), M2C_FIELD(arg0, f32 *, 0));
}

void vecFromRollDeg(f32 *out, f32 x) {
    s32 a;
    out[0] = sinTable[((a = ((s32)(182.04445f * x) + 2) >> 2) + 0x1000) & 0x3FFF];
    out[1] = sinTable[a & 0x3FFF];
    out[2] = out[3] = 0.0f;
}

s32 boneClearRObj(Model *model, s32 arg1, s32 arg2) {
    HSD_RObj *q;
    HSD_JObj *p;
    s32 ok;
    s32 pad[2];

    if (arg1 >= model->count) {
        return 0;
    }
    p = model->joints[arg1].jobj;
    if (!(arg2 & 0x100)) {
        p = (p == NULL) ? NULL : p->parent;
    }
    if (p != NULL) {
        if (p == NULL) {
            __assert("jobj.h", 0x193, "jobj");
        }
        if ((q = p->robj) != NULL) {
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
                    p->robj = NULL;
                }
                return 1;
            }
        }
    }
    return 0;
}

void boneSetCommands(Model *model, s32 arg1, s32 arg2, s32 arg3) {
    BoneSlot *bones = model->bones;
    if (bones != NULL) {
        BoneSlot *p = &bones[arg1];
        p->flags |= 9;
        p->commands = arg2;
        if (arg3 & 1) {
            bonePartEnable(&model->joints[arg1]);
        }
        if (arg3 & 2) {
            p->flags |= 0x02000000;
        }
        if (arg3 & 4) {
            p->flags |= 0x4000;
        }
        if (arg3 & 8) {
            p->flags |= 0x8000;
        }
        if (arg3 & 0x10) {
            p->flags |= 0x20;
        }
    }
}

void bonePartEnable(ModelJoint *joint) {
    joint->flags |= 1;
}

void boneSetOptions(s32 arg0) {
    boneOptions = arg0;
}

void boneOptionsOr(s32 arg0) {
    boneOptions |= arg0;
}

void boneOptionsClear(s32 arg0) {
    boneOptions &= ~arg0;
}

void boneFlagsOr(Model *model, s32 arg1, s32 arg2) {
    BoneSlot *c = model->bones;
    c[arg1].flags |= arg2;
}

void boneFlagsClear(Model *model, s32 arg1, s32 arg2) {
    BoneSlot *c = model->bones;
    BoneSlot *e = &c[arg1];
    u32 v = e->flags;
    e->flags = v & ~arg2;
}

void boneModeOr(Model *model, s32 arg1, s32 arg2) {
    BoneSlot *p = &model->bones[arg1];
    p->mode |= arg2;
}

void boneModeClear(Model *model, s32 arg1, s32 arg2) {
    BoneSlot *bones = model->bones;
    bones[arg1].mode &= ~arg2;
}


void boneSetWind(f32 x, f32 y, f32 z) {
    int i;

    boneWindForce[0] = x;
    boneWindForce[1] = y;
    boneWindForce[2] = z;
    for (i = 0; i < 8; i++) {
        Vec4F *d = &boneWind[i];
        d->x = boneWindForce[0];
        d->y = boneWindForce[1];
        d->z = boneWindForce[2];
        d->w = boneWindForce[3];
    }
}

#pragma push
#pragma inline_depth(0)
void boneInitSlots(char *p, s32 n, s32 unused) {
    f32 tmp[6];
    char *q = p;
    s32 i = 0;
    f32 z = 0.0f;
    tmp[0] = z;
    for (; i < n; i++, q += 0x80) {
        *(s32 *)(q + 0x0) = 0;
        *(s32 *)(q + 0x4) = 0;
        *(s32 *)(q + 0x8) = 0;
        *(s32 *)(q + 0xC) = 0;
        *(s32 *)(q + 0x10) = 0;
        vec4SetUnitX((f32 *)(q + 0x14));
        vec4Zero((f32 *)(q + 0x24));
        vec4Zero((f32 *)(q + 0x34));
        vecZero((f32 *)(q + 0x44));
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

void boneStartSwing(Model *model, BoneSwing *swing, s32 arg2, s32 arg3) {
    BoneSlot *slot;
    f32 m[12];
    f32 v[4];
    f32 d;

    if (model->bones == NULL) return;
    slot = &model->bones[arg2];
    slot->flags |= 0x17;
    vec4SetUnitX(slot->pos);
    vec4Zero(slot->vel);
    vecZero(slot->prevPos);
    slot->f5A = 0;
    slot->f54 = 0.0f;
    if (arg3) {
        model->joints[arg2].flags |= 1;
    }
    slot->swing = swing;
    if (swing->unk10) {
        slot->mode |= 1;
    }
    switch (swing->flags & 0xF) {
    case 0:
        vec4Zero(slot->rot);
        break;
    case 1:
        Vec4Set((Vec4F *)slot->rot, 0.0f, 0.0f, swing->rotPitch, swing->rotYaw);
        break;
    case 2:
        if (swing->rotYaw) {
            if (swing->rotYaw < 0.0f) {
                d = absAngle(swing->rotYaw);
                if (d > 180.0f) {
                    d -= 360.0f;
                }
                Vec4Set((Vec4F *)v, swing->rotPitch, d, 0.0f, 0.0f);
            } else {
                Vec4Set((Vec4F *)v, swing->rotPitch, slot->f54, 0.0f, 0.0f);
            }
        } else {
            Vec4Set((Vec4F *)v, swing->rotPitch, 0.0f, 0.0f, 0.0f);
            if (v[0] > 180.0f) {
                v[0] = 180.0f - (v[0] - 180.0f);
                v[1] += 180.0f;
            } else if (v[0] < 0.0f) {
                v[0] = -v[0];
                v[1] += 180.0f;
            }
        }
        rotToAxis(v, v);
        axisToMtx(v, m);
        PSMTXConcat(model->joints[arg2].mtx, (f32 (*)[4]) m, model->joints[arg2].mtx);
        vec4Zero(slot->rot);
        break;
    }
}

void boneFindParents(Model *model) {
    BoneSlot *p = model->bones;
    ModelJoint *q = model->joints;
    s32 i;
    if (p != NULL) {
        for (i = 0; i < model->count; i++) {
            boneFindParent((s32) q[i].jobj, (u8 *) &p[i]);
        }
        model->boneHits[1] = NULL;
        model->boneHits[0] = NULL;
    }
}

u32 boneFindParent(s32 a0, u8 *a1) {
    s32 pad[4];
    u32 v;
    if (a0 != 0) {
        if (a0 == 0) {
            __assert("jobj.h", 0x476, "jobj");
        }
        jobjSetupDirtyMtx((HSD_JObj *) a0);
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

s32 boneCountDown(f32 *a, f32 *b, f32 f) {
    *a -= f;
    if (*a <= 0.0f) {
        *a = *b = 0.0f;
        return 1;
    }
    *b = 1.0f / *a;
    return 0;
}

void vecLerp(f32 *a, f32 *b, f32 *c, f32 t) {
    f32 d[4];
    Vec3Sub((Vec3F *)d, (Vec3F *)b, (Vec3F *)a);
    Vec3Scale((Vec3F *)d, t);
    Vec3Add((Vec3F *)c, (Vec3F *)a, (Vec3F *)d);
}

void vec4Lerp(f32 *a, f32 *b, f32 *c, f32 t) {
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

void axisToRot(f32 *arg0, f32 *arg1) {
    f32 y = arg1[1];
    arg0[1] = 0.0054931640625f * (f32)mathAtan2(arg1[2], y);
    arg0[0] = 0.0054931640625f * (f32)mathAtan2(sqrtf_800B7AA0(y * y + arg1[2] * arg1[2]), arg1[0]);
    arg0[2] = 0.0f;
    arg0[3] = arg1[3];
}

void rotToAxis(f32 *out, f32 *in) {
    f32 *tbl;
    s32 a;
    s32 b;
    f32 c, d, e, f;
    a = ((s32)(182.04445f * in[0]) + 2) >> 2;
    b = ((s32)(182.04445f * in[1]) + 2) >> 2;
    tbl = sinTable;
    c = tbl[a & 0x3FFF];
    d = tbl[(a + 0x1000) & 0x3FFF];
    e = tbl[(b + 0x1000) & 0x3FFF];
    f = tbl[b & 0x3FFF];
    out[0] = d;
    out[1] = c * e;
    out[2] = c * f;
    out[3] = in[3];
}


void axisToMtx(f32 *in, f32 *out) {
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
            sn = sinTable[a & 0x3FFF];
            cs = sinTable[(a + 0x1000) & 0x3FFF];
            m[0][0] = 1.0f;
            m[0][1] = 0.0f;
            m[0][2] = 0.0f;
            m[1][0] = 0.0f;
            m[1][1] = cs;
            m[1][2] = -sn;
            m[2][0] = 0.0f;
            m[2][1] = sn;
            m[2][2] = cs;
            PSMTXConcat((f32 (*)[4]) out, m, (f32 (*)[4]) out);
        }
    } else {
        a = ((s32)(182.04444885253906f * in[3]) + 2) >> 2;
        sn = sinTable[a & 0x3FFF];
        cs = sinTable[(a + 0x1000) & 0x3FFF];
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

void poseCopy(void *arg0, void *arg1) {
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

void poseToJoint(void *arg0, void *arg1) {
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

void poseFromJoint(void *arg0, void *arg1) {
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

s32 boneCountUp(f32 *a, f32 f1, f32 f2) {
    *a += f2;
    if (*a >= f1 || !f2) {
        return 1;
    }
    return 0;
}

void poseBlendJoint(f32 *o, f32 *s, f32 t) {
    ModelJoint *ent = (ModelJoint *)o;
    BonePose *pose = (BonePose *)s;
    f32 pos[4];
    f32 rot[4];
    f32 scale[4];
    f32 inv = 1.0f / t;
    Vec4Sub((Vec4F *)pos, &pose->pos, (Vec4F *)&ent->quat);
    Vec4Sub((Vec4F *)rot, &pose->rot, (Vec4F *)&ent->translate);
    Vec4Sub((Vec4F *)scale, &pose->scale, (Vec4F *)&ent->scale);
    Vec4Scale((Vec4F *)pos, inv);
    Vec4Scale((Vec4F *)rot, inv);
    Vec4Scale((Vec4F *)scale, inv);
    Vec4Add((Vec4F *)&ent->quat, (Vec4F *)&ent->quat, (Vec4F *)pos);
    Vec4Add((Vec4F *)&ent->translate, (Vec4F *)&ent->translate, (Vec4F *)rot);
    Vec4Add((Vec4F *)&ent->scale, (Vec4F *)&ent->scale, (Vec4F *)scale);
    ent->flags |= 0x1C0;
}

void boneSetupParentMtx(BoneSlot *p, ModelJoint *joint) {
    SysWork *g;
    MtxPtr m1;
    MtxPtr m2;
    f32 *b;
    f32 *ax;
    f32 *ay;
    f32 *az;
    f32 f;
    f32 s;
    BoneSwing *swing;
    MtxPtr t;

    swing = p->swing;
    if (p->parent != NULL) {
        PSMTXConcat(jobjGetMtx(p->parent), joint->mtx, sysWork.workMtx[0]);
    } else {
        PSMTXCopy(joint->mtx, sysWork.workMtx[0]);
    }
    g = &sysWork;
    m1 = g->workMtx[0];
    m2 = g->workMtx[1];
    PSMTXInverse(m1, m2);
    PSMTXCopy(m1, g->workMtx[2]);
    mtxClearTrans(m1[0]);
    mtxClearTrans(m2[0]);
    t = jobjGetMtx(joint->jobj);
    b = &g->workVec[16].x;
    mtxGetTrans(t, b);
    ax = &g->workVec[17].x;
    ay = ax + 1;
    az = ax + 2;
    g->workVec[17].x = p->prevPos[0] - b[0];
    g->workVec[17].y = p->prevPos[1] - b[1];
    g->workVec[17].z = p->prevPos[2] - b[2];
    if (swing->flags & 0x10) {
        g->workVec[8].x = *ax + p->vel[0];
        g->workVec[8].y = *ay + p->vel[1];
        g->workVec[8].z = *az + p->vel[2];
        g->workVec[9].x = p->vel[0] + g->workVec[8].x;
        g->workVec[9].y = p->vel[1] + g->workVec[8].y;
        g->workVec[9].z = p->vel[2] + g->workVec[8].z;
        p->vel[0] = g->workVec[9].x * (s = 0.4f);
        p->vel[1] = g->workVec[9].y * s;
        p->vel[2] = g->workVec[9].z * s;
    } else {
        g->workVec[8].x = *ax;
        g->workVec[8].y = *ay;
        g->workVec[8].z = *az;
        g->workVec[8].w = ax[3];
    }
    f = 10.0 * swing->unk8;
    {
        f32 *c = &sysWork.workVec[8].x;
        c[0] = c[0] * f;
        c[1] = c[1] * f;
        c[2] = c[2] * f;
    }
}

void boneAddSpread(BoneSlot *slot, ModelJoint *joints, s32 arg2, f32 *arg3) {
    f32 a[3];
    f32 b[3];
    BoneSwing *swing = slot->swing;

    if (swing->flags & 0x200) {
        mtxGetTrans(jobjGetMtx(joints[(u8)swing->refs].jobj), a);
        mtxGetTrans(jobjGetMtx(joints[(swing->refs >> 8) & 0xFF].jobj), b);
        a[0] = a[0] + b[0];
        a[1] = a[1] + b[1];
        a[2] = a[2] + b[2];
        a[0] *= 0.5f;
        a[1] *= 0.5f;
        a[2] *= 0.5f;
        mtxGetTrans(jobjGetMtx(joints[arg2].jobj), b);
        a[0] = b[0] - a[0];
        a[1] = b[1] - a[1];
        a[2] = b[2] - a[2];
        a[0] *= 0.75f;
        a[1] *= 0.75f;
        a[2] *= 0.75f;
        arg3[0] = arg3[0] + a[0];
        arg3[1] = arg3[1] + a[1];
        arg3[2] = arg3[2] + a[2];
    }
    if (swing->flags & 0x2000) {
        f32 s;
        switch (swing->refs) {
        case 0:
            mtxGetAxis(jobjGetMtx(joints->jobj), 0x79, a);
            s = slot->f6C[0];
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

void boneLimitToJoint(BoneSlot *slot, ModelJoint *joints, s32 arg2) {
    f32 v[4];
    f32 w[4];
    f32 t;
    volatile f32 s;
    f32 pad[2];
    BoneSwing *swing = slot->swing;
    s16 i;
    if (slot->flags & 0x10) {
        i = swing->parent;
        if (i >= 0) {
            f32 d, y;
            mtxGetTrans(jobjGetMtx(joints[i].jobj), v);
            mtxGetTrans(jobjGetMtx(joints[arg2].jobj), w);
            v[0] -= w[0];
            v[1] -= w[1];
            v[2] -= w[2];
            vecNormalize(v, v, 0x78);
            mtxMultVec(v, sysWork.workMtx[1], v);
            y = v[1];
            v[1] = 0.005493164f * (f32) mathAtan2(v[2], y);
            d = y * y + v[2] * v[2];
            if (d > 0.0f) {
                f64 r = __frsqrte(d);
                r = 0.5 * r * -(((f64) d * (r * r)) - 3.0);
                r = 0.5 * r * -(((f64) d * (r * r)) - 3.0);
                r = 0.5 * r * -(((f64) d * (r * r)) - 3.0);
                s = (f32) ((f64) d * r);
                d = s;
            }
            v[0] = 0.005493164f * (f32) mathAtan2(d, v[0]);
            v[2] = 0.0f;
            slot->f54 = v[1];
        } else {
            f32 a;
            t = (f32) i;
            *(u32 *)&t &= 0x7FFFFFFF;
            a = t;
            if (a > 180.0f) {
                a -= 360.0f;
            }
            slot->f54 = a;
        }
        slot->flags &= ~0x10;
    }
}

static inline void angleToDir(f32 *out, s32 a, s32 b) {
    f32 sa = sinTable[a & 0x3FFF];
    f32 ca = sinTable[(a + 0x1000) & 0x3FFF];
    f32 cb = sinTable[(b + 0x1000) & 0x3FFF];
    f32 sb = sinTable[b & 0x3FFF];
    out[0] = ca;
    out[1] = sa * cb;
    out[2] = sa * sb;
}

static inline f32 sqrtf_800B86AC(f32 x) {
    if (x > 0.0f) {
        f64 r = __frsqrte(x);
        volatile f32 y;
        r = 0.5 * r * -(((f64)x * (r * r)) - 3.0);
        r = 0.5 * r * -(((f64)x * (r * r)) - 3.0);
        r = 0.5 * r * -(((f64)x * (r * r)) - 3.0);
        y = (f32)((f64)x * r);
        return y;
    }
    return x;
}

static inline void dirToAngle(f32 *out, f32 *in) {
    f32 y = in[1];
    out[1] = 0.005493164f * (f32)mathAtan2(in[2], y);
    out[0] = 0.005493164f * (f32)mathAtan2(sqrtf_800B86AC(y * y + in[2] * in[2]), in[0]);
    out[2] = 0.0f;
}

/* not in the game, but its constant is; GUESS: name and code */
f32 boneNegHalf(f32 x) {
    return -0.5f * x;
}

static inline void boneVecScale(f32 *out, f32 *in, f32 scale) {
    out[0] = in[0] * scale;
    out[1] = in[1] * scale;
    out[2] = in[2] * scale;
}

void bonePushOut(char *arg0, char *arg1, s32 arg2, f32 *arg3) {
    s16 *p;
    ColList *q;
    MtxPtr m;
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
        flags = boneChr->actionFlags;
        if ((flags & 0x30000) == 0 || (flags & 0x08000000)) {
            q = &btlHitWork[7];
            p = (s16 *)(arg1 + 6);
            found = 0;
            for (i = 3; i < 8; i++, p++) {
                if (p[0x2E] < 0) {
                    break;
                }
                if (colTestShape(*(ColSet **)(arg0 + 0x104), p[0x2E], 0x4000, 0, q) != 0) {
                    f32 *g;
                    colSumPush(q);
                    g = &sysWork.workVec[0].x;
                    m = sysWork.workMtx[0];
                    boneVecScale(w, g, 1.0f);
                    mtxMultVec(v, m, w);
                    len = PSVECMag((Vec *) v);
                    if (0.0f != len) {
                        len = 1.0f / len;
                        v[0] *= len;
                        v[1] *= len;
                        v[2] *= len;
                    }
                    dirToAngle(v, v);
                    k = 10.0f * PSVECMag((Vec *) w);
                    if (!(*(u32 *)(arg1 + 4) & 0x20000000)) {
                        v[1] = *(f32 *)(arg1 + 0x54);
                    }
                    xi = (s32)(182.04445f * v[0]);
                    yi = (s32)(182.04445f * v[1]);
                    a = (xi + 2) >> 2;
                    b = (yi + 2) >> 2;
                    angleToDir(w, a, b);
                    w[3] = v[3];
                    mtxMultVec(w, m, w);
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

void boneKeepAboveGround(BoneSlot *slot, ModelJoint *joint, f32 *arg2) {
    f32 thr;
    f32 d;
    f32 t;
    f32 m[12];
    f32 v[4];
    f32 w[4];
    f32 *p;
    s32 a;
    s32 b;

    if (slot->swing->flags & 0x40) {
        p = (f32 *)jobjGetMtx(joint->jobj);
        PSMTXIdentity((f32 (*)[4]) m);
        mtxSetTrans(m, 1.5f, 0.0f, 0.0f);
        PSMTXConcat((f32 (*)[4]) p, (f32 (*)[4]) m, (f32 (*)[4]) m);
        thr = (slot->flags & 0x40) ? (f32)(0.5 + boneGroundY) : (f32)(f64)boneGroundY;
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
                Vec4Set((Vec4F *)w, t, slot->f54, 0.0f, 0.0f);
                a = ((s32)(182.04445f * w[0]) + 2) >> 2;
                b = ((s32)(182.04445f * w[1]) + 2) >> 2;
                angleToDir(arg2, a, b);
                arg2[3] = w[3];
            } else {
                vecNormalize(v, v, 0x78);
                mtxMultVec(arg2, sysWork.workMtx[1], v);
            }
            if (!(slot->flags & 0x40)) {
                slot->flags |= 0x40;
            }
        } else if (slot->flags & 0x40) {
            slot->flags &= ~0x40;
        }
    }
}

static inline void angleToDir_B8CBC(f32 *out, s32 a, s32 b) {
    f32 *tbl = sinTable;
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
void boneMove(BoneSlot *bones, ModelJoint *ents, s32 idx, f32 *in) {
    BoneSlot *p = &bones[idx];
    ModelJoint *q = &ents[idx];
    f32 *out = in + 4;
    BoneSwing *cfg = p->swing;
    f32 d[4];

    p->flags |= 0x80000000;
    if ((cfg->flags & 0xF) == 1) {
        s32 a = ((s32)(182.04445f * p->rot[0]) + 2) >> 2;
        s32 b = ((s32)(182.04445f * p->rot[1]) + 2) >> 2;
        angleToDir_B8CBC(p->pos, a, b);
        p->pos[3] = p->rot[3];
        p->pos[3] = 0.0f;
    }
    V3_B8CBC_add((V3_B8CBC *)out, (V3_B8CBC *)in, (V3_B8CBC *)p->pos);
    V3_B8CBC_scale((V3_B8CBC *)out, 0.5f);
    V3_B8CBC_sub((V3_B8CBC *)out, (V3_B8CBC *)out, (V3_B8CBC *)p->pos);
    if (cfg->flags & 0x20) {
        V3_B8CBC_scale((V3_B8CBC *)out, cfg->scale);
        if (p->mode & 0x20) {
            vecClamp(out, out, -0.0625f, 0.0625f);
        }
        V3_B8CBC_add((V3_B8CBC *)p->vel, (V3_B8CBC *)p->vel, (V3_B8CBC *)out);
        V3_B8CBC_scale((V3_B8CBC *)p->vel, 0.9f);
        V3_B8CBC_add((V3_B8CBC *)p->pos, (V3_B8CBC *)p->pos, (V3_B8CBC *)p->vel);
    } else {
        V3_B8CBC_scale((V3_B8CBC *)out, 0.125f);
        if (p->mode & 0x20) {
            vecClamp(out, out, -0.0625f, 0.0625f);
        }
        V3_B8CBC_add((V3_B8CBC *)p->pos, (V3_B8CBC *)p->pos, (V3_B8CBC *)out);
        if (p->mode & 0x10) {
            V3_B8CBC_sub((V3_B8CBC *)d, (V3_B8CBC *)&q->quat, (V3_B8CBC *)bones[p->h5C[2]].pos);
            V3_B8CBC_scale((V3_B8CBC *)d, 0.0625f);
            V3_B8CBC_add((V3_B8CBC *)bones[p->h5C[2]].pos, (V3_B8CBC *)bones[p->h5C[2]].pos, (V3_B8CBC *)d);
        }
    }
}


/* direction vector -> pitch, yaw (degrees), keeping the twist */
static inline void dirToAngle4(f32 *out, f32 *in) {
    f32 y = in[1];
    out[1] = 0.005493164f * (f32)mathAtan2(in[2], y);
    out[0] = 0.005493164f * (f32)mathAtan2(sqrtf_800B7AA0(y * y + in[2] * in[2]), in[0]);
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
void boneLimitAngles(BoneSlot *p, ModelJoint *joints, s32 idx, void *dirs) {
    BoneSwing *cfg;
    f32 *in = dirs;
    ModelJoint *q = &joints[idx];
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

    cfg = p->swing;
    dirToAngle4(out, p->pos);
    if (cfg->flags & 0x20000) {
        dirToAngle4(ang, &joints[cfg->refs].quat.x);
        if (out[0] > (f32)cfg->pitchMax) {
            out[0] = (f32)cfg->pitchMax;
        }
        a = ang[1] - p->f54;
        WRAP_ANGLE(a);
        if (fabs_bits(a) <= 90.0f) {
            out[1] = p->f54;
            if (out[0] < ang[0]) {
                out[0] = ang[0];
            }
        } else {
            a = out[1] - p->f54;
            WRAP_ANGLE(a);
            if (fabs_bits(a) > 90.0f) {
                a = 180.0f + p->f54;
                WRAP_ANGLE(a);
                out[1] = a;
                if (out[0] > ang[0]) {
                    out[0] = ang[0];
                }
            } else {
                out[1] = p->f54;
            }
        }
        pitch = ((s32)(182.04445f * out[0]) + 2) >> 2;
        yaw = ((s32)(182.04445f * out[1]) + 2) >> 2;
        angleToDir(p->pos, pitch, yaw);
        p->pos[3] = out[3];
        p->flags |= 0x80000000;
    } else {
        if (p->mode & 0x40) {
            n = 0;
            if (p->f5A & 0x30) {
                if (p->f5A & 0x400) {
                    dirToAngle4(v, &joints[(u8)cfg->refs].quat.x);
                    dirToAngle4(w, &joints[(cfg->refs >> 8) & 0xFF].quat.x);
                    if (p->f5A & 0x20) {
                        t = 180.0f + p->f54;
                        WRAP_ANGLE(t);
                        b = w[1] - t;
                        a = v[1] - t;
                    } else {
                        b = w[1] - p->f54;
                        a = v[1] - p->f54;
                    }
                    WRAP_ANGLE(a);
                    a = fabs_bits(a);
                    if (a <= 90.0f) {
                        switch (p->f5A & 3) {
                        case 1:
                            a *= a / 90.0f;
                            break;
                        }
                        a = 1.0f - a / 90.0f;
                        switch (p->f5A & 0xC) {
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
                        switch (p->f5A & 3) {
                        case 1:
                            b *= b / 90.0f;
                            break;
                        }
                        b = 1.0f - b / 90.0f;
                        switch (p->f5A & 0xC) {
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
                    if (p->f5A & 0x200) {
                        Vec3Add((Vec3F *)v, (Vec3F *)&joints[(u8)cfg->refs].quat,
                                (Vec3F *)&joints[(cfg->refs >> 8) & 0xFF].quat);
                        Vec3Scale((Vec3F *)v, 0.5f);
                        vecNormalize(v, v, 0x78);
                        dirToAngle(v, v);
                    } else {
                        dirToAngle4(v, &joints[(u8)cfg->refs].quat.x);
                    }
                    if (p->f5A & 0x20) {
                        t = 180.0f + p->f54;
                        WRAP_ANGLE(t);
                        a = v[1] - t;
                    } else {
                        a = v[1] - p->f54;
                    }
                    WRAP_ANGLE(a);
                    a = fabs_bits(a);
                    if (a <= 90.0f) {
                        switch (p->f5A & 3) {
                        case 1:
                            a *= a / 90.0f;
                            break;
                        }
                        a = 1.0f - a / 90.0f;
                        switch (p->f5A & 0xC) {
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
                    if (p->f5A & 0x1800) {
                        if (p->f5A & 0x800) {
                            a = p->f54;
                        } else {
                            a = 180.0f + p->f54;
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
        a = out[1] - p->f54;
        WRAP_ANGLE(a);
        if (a > (f32)cfg->yawMax) {
            if (p->flags & 0x200) {
                a = (f32)cfg->yawMin + p->f54;
            } else {
                a = (f32)cfg->yawMax + p->f54;
                p->flags |= 0x400;
            }
            n += 10;
        } else if (a < (f32)cfg->yawMin) {
            if (p->flags & 0x400) {
                a = (f32)cfg->yawMax + p->f54;
            } else {
                a = (f32)cfg->yawMin + p->f54;
                p->flags |= 0x200;
            }
            n += 10;
        } else {
            p->flags &= ~0x600;
        }
        if (n >= 10) {
            if (p->mode & 4) {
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
                q->translate.x += 0.125 * (0.1 * ((f32)cfg->swing * -t) - q->translate.x);
            } else {
                q->translate.x += 0.125f * -q->translate.x;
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
                pitch = ((s32)(182.04445f * out[0]) + 2) >> 2;
                yaw = ((s32)(182.04445f * out[1]) + 2) >> 2;
                angleToDir(p->pos, pitch, yaw);
                p->pos[3] = out[3];
                v[0] = p->pos[0] - v[0];
                v[1] = p->pos[1] - v[1];
                v[2] = p->pos[2] - v[2];
                p->vel[0] += v[0];
                p->vel[1] += v[1];
                p->vel[2] += v[2];
            } else {
                pitch = ((s32)(182.04445f * out[0]) + 2) >> 2;
                yaw = ((s32)(182.04445f * out[1]) + 2) >> 2;
                angleToDir(p->pos, pitch, yaw);
                p->pos[3] = out[3];
                p->flags |= 0x80000000;
            }
        }
    }
}


/* the current bone's direction in the work area */
#define BONE_DIR &sysWork.workVec[8].x

/* push the bone along its wind vector, less when it already points that way */
static inline void addWind(BoneSlot *p, ModelJoint *q) {
    BoneSwing *cfg = p->swing;
    f32 w[3];
    f32 dir[3];
    if (p->mode & 1) {
        if ((u32)vecNormalize(w, &((Vec4F *)boneWind)[p->wind].x, 0x78) != 0) {
            f32 s;
            f32 power;
            f32 push;
            mtxMultVec(dir, sysWork.workMtx[0], &q->quat.x);
            s = w[0] * dir[0] + w[1] * dir[1] + w[2] * dir[2];
            power = 0.5f * (cfg->unk4 + cfg->unkC);
            s = 1.0f + -0.5f * (s - 1.0f);
            power = cfg->unk10 * power;
            push = s * power;
            V3_B8CBC_scaleTo((V3_B8CBC *)w, (V3_B8CBC *)&((Vec4F *)boneWind)[p->wind], push);
            V3_B8CBC_add((V3_B8CBC *)BONE_DIR, (V3_B8CBC *)BONE_DIR, (V3_B8CBC *)w);
        }
    }
}

/* build the bone's matrix from its direction */
static inline void buildBoneMtx(ModelJoint *q, f32 *dir) {
    f32 m[12];
    void *mtx = jobjGetMtx(q->jobj);
    axisToMtx(dir, m);
    PSMTXConcat(sysWork.workMtx[2], (f32 (*)[4]) m, mtx);
}

void boneSwing(u8 *arg0, BoneSlot *bones, ModelJoint *ents, s32 idx) {
    BoneSwing *cfg;
    s32 near;
    BoneSlot *p = &bones[idx];
    ModelJoint *q = &ents[idx];
    f32 v[4];
    f32 m[12];
    f32 t;
    s32 pitch;
    s32 yaw;

    cfg = p->swing;
    q->flags |= 0x1C0;
    if (cfg->flags & 0x3000000) {
        boneSetupParentMtx(p, &ents[cfg->parent]);
        mtxMultVec(v, sysWork.workMtx[0], boneAxisX);
        V3_B8CBC_scale((V3_B8CBC *)v, cfg->unkC);
        V3_B8CBC_add((V3_B8CBC *)BONE_DIR, (V3_B8CBC *)BONE_DIR, (V3_B8CBC *)v);
        mtxMultVec(BONE_DIR, sysWork.workMtx[1], BONE_DIR);
        vecNormalize(BONE_DIR, BONE_DIR, 0x78);
        vecTruncDecimals(BONE_DIR, 2, BONE_DIR);
        V3_B8CBC_scale((V3_B8CBC *)&q->translate, 0.75f);
        V3_B8CBC_sub((V3_B8CBC *)BONE_DIR, (V3_B8CBC *)BONE_DIR, (V3_B8CBC *)p->rot);
        V3_B8CBC_scale((V3_B8CBC *)BONE_DIR, cfg->scale);
        V3_B8CBC_add((V3_B8CBC *)p->vel, (V3_B8CBC *)p->vel, (V3_B8CBC *)BONE_DIR);
        if ((cfg->flags & 0x1000000) && cfg->unk10) {
            vecClampYZ(p->vel, p->vel, -cfg->unk10, cfg->unk10);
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
                q->translate.y += 0.1 * p->rot[1];
                q->translate.z += 0.1 * p->rot[2];
                vecClampYZ(&q->translate.x, &q->translate.x, -0.030000001f, 0.030000001f);
            } else {
                V3_B8CBC_scale((V3_B8CBC *)p->vel, 0.75f);
            }
        } else {
            q->translate.y += 0.1 * p->rot[1];
            q->translate.z += 0.1 * p->rot[2];
            vecClampYZ(&q->translate.x, &q->translate.x, -0.030000001f, 0.030000001f);
        }
    } else {
        boneSetupParentMtx(p, q);
        addWind(p, q);
        if (p->mode & 2) {
            sysWork.workVec[8].y += cfg->unk4;
        } else {
            sysWork.workVec[8].y -= cfg->unk4;
        }
        boneAddSpread(p, ents, idx, BONE_DIR);
        boneLimitToJoint(p, ents, idx);
        bonePushOut((char *)arg0, (char *)p, (s32)ents, BONE_DIR);
        mtxMultVec(v, sysWork.workMtx[0], boneAxisX);
        if (p->flags & 0x100) {
            V3_B8CBC_scale((V3_B8CBC *)v, 0.5f * cfg->unkC);
        } else {
            V3_B8CBC_scale((V3_B8CBC *)v, cfg->unkC);
        }
        V3_B8CBC_add((V3_B8CBC *)BONE_DIR, (V3_B8CBC *)BONE_DIR, (V3_B8CBC *)v);
        mtxMultVec(BONE_DIR, sysWork.workMtx[1], BONE_DIR);
        vecNormalize(BONE_DIR, BONE_DIR, 0x78);
        boneMove(bones, ents, idx, BONE_DIR);
        boneLimitAngles(p, ents, idx, BONE_DIR);
        if (cfg->flags & 1) {
            axisToRot(v, p->pos);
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
                    Vec4Set((Vec4F *)v, p->rot[2], p->f54, 0.0f, 0.0f);
                }
                v[2] = 0.0f;
                pitch = ((s32)(182.04445f * v[0]) + 2) >> 2;
                yaw = ((s32)(182.04445f * v[1]) + 2) >> 2;
                angleToDir(v, pitch, yaw);
                axisToMtx(p->pos, m);
                mtxMultVec(v, m, v);
                V3_B8CBC_add((V3_B8CBC *)p->pos, (V3_B8CBC *)p->pos, (V3_B8CBC *)v);
                vecNormalize(p->pos, p->pos, 0x78);
                p->flags |= 0x80000000;
            } else {
                v[0] += p->rot[2];
                if (v[0] > 180.0f) {
                    v[0] = 180.0f - (v[0] - 180.0f);
                    v[1] += 180.0f;
                } else if (v[0] < 0.0f) {
                    v[0] = -v[0];
                    v[1] += 180.0f;
                }
                pitch = ((s32)(182.04445f * v[0]) + 2) >> 2;
                yaw = ((s32)(182.04445f * v[1]) + 2) >> 2;
                angleToDir(p->pos, pitch, yaw);
                p->pos[3] = v[3];
                p->flags |= 0x80000000;
            }
        }
        PSMTXCopy(jobjGetMtx(q->jobj), sysWork.workMtx[4]);
        buildBoneMtx(q, p->pos);
        boneKeepAboveGround(p, q, BONE_DIR);
        if (p->flags & 0x40) {
            V3_B8CBC_sub((V3_B8CBC *)v, (V3_B8CBC *)BONE_DIR, (V3_B8CBC *)&q->quat);
            V3_B8CBC_scale((V3_B8CBC *)v, 0.5f);
            V3_B8CBC_add((V3_B8CBC *)&q->quat, (V3_B8CBC *)&q->quat, (V3_B8CBC *)v);
        } else if (p->flags & 0x80000000) {
            V3_B8CBC_sub((V3_B8CBC *)v, (V3_B8CBC *)p->pos, (V3_B8CBC *)&q->quat);
            V3_B8CBC_scale((V3_B8CBC *)v, 0.5f);
            V3_B8CBC_add((V3_B8CBC *)&q->quat, (V3_B8CBC *)&q->quat, (V3_B8CBC *)v);
        }
        PSMTXCopy(sysWork.workMtx[4], jobjGetMtx(q->jobj));
    }
    mtxGetTrans(jobjGetMtx(q->jobj), p->prevPos);
}

void boneUpdatePart(Model *model, BoneSlot *bones, ModelJoint *ents, s32 idx) {
    f32 *g = boneWindForce;
    BoneSlot *p;
    BoneSwing *cfg;
    ModelJoint *q;
    s32 moved;

    if (bones != NULL) {
        p = &bones[idx];
        q = &ents[idx];
        cfg = p->swing;
        if (p->flags & 0x2000) {
            vec4SetUnitX(p->pos);
            vec4SetUnitX(&q->quat.x);
            if (p->flags & 0x8000) {
                q->scale.x = 1.0f;
                q->scale.y = 1.0f;
                q->scale.z = 1.0f;
                q->scaleW = 0.0f;
            }
            mtxGetTrans(jobjGetMtx(q->jobj), p->prevPos);
            if (p->flags & 0x2000000) {
                BoneCmd *cmd = (BoneCmd *)p->commands;
                if (cmd != NULL) {
                    q->translate.y = 0.1 * cmd->x;
                }
            }
            p->flags &= ~0x2000;
        }
        moved = 0;
        if (p->flags & 8) {
            if (!(p->flags & 4)) {
                if ((q->flags & 1) && (p->flags & 0x1000)) {
                    f32 v[4];
                    Vec3Sub((Vec3F *)v, (Vec3F *)&g[4], (Vec3F *)p->pos);
                    Vec3Scale((Vec3F *)v, 0.25f);
                    Vec3Add((Vec3F *)p->pos, (Vec3F *)p->pos, (Vec3F *)v);
                    Vec3Sub((Vec3F *)v, (Vec3F *)&g[4], (Vec3F *)&q->quat);
                    Vec3Scale((Vec3F *)v, 0.25f);
                    Vec3Add((Vec3F *)&q->quat, (Vec3F *)&q->quat, (Vec3F *)v);
                    if (fabs_bits(q->quat.y) + fabs_bits(q->quat.z) < 0.1f) {
                        if (p->h5C[7] != 0) {
                            if (!(bones[p->h5C[7]].flags & 0x1000)) {
                                p->flags &= ~0x1000;
                            }
                        } else {
                            p->flags &= ~0x1000;
                        }
                    }
                } else {
                    boneRunCommands(model, bones, ents, idx);
                }
            } else {
                boneRunCommands(model, bones, ents, idx);
            }
            moved = 1;
            q->flags |= 0x1C0;
        }
        if ((q->flags & 1) && (p->flags & 4)) {
            if (moved && (p->flags & 0x20)) {
                copyVec3(p->pos, &q->quat.x);
            }
            if (p->flags & 0x1000) {
                f32 v[4];
                Vec3Sub((Vec3F *)v, (Vec3F *)&g[4], (Vec3F *)p->pos);
                Vec3Scale((Vec3F *)v, 0.25f);
                Vec3Add((Vec3F *)p->pos, (Vec3F *)p->pos, (Vec3F *)v);
                Vec3Sub((Vec3F *)v, (Vec3F *)&g[4], (Vec3F *)&q->quat);
                Vec3Scale((Vec3F *)v, 0.25f);
                Vec3Add((Vec3F *)&q->quat, (Vec3F *)&q->quat, (Vec3F *)v);
                if (fabs_bits(q->quat.y) + fabs_bits(q->quat.z) < 0.1f) {
                    p->flags &= ~0x1000;
                }
            } else {
                if (p->flags & 0x802) {
                    if (p->flags & 2) {
                        if (cfg->flags & 0x3000000) {
                            vec4SetUnitX(p->rot);
                        }
                        vec4Zero(p->vel);
                        if (cfg->flags & 0x100) {
                            ((HSD_JObj *)q->jobj)->flags |= 0x3800000;
                        }
                    }
                    mtxGetTrans(jobjGetMtx(q->jobj), p->prevPos);
                    p->flags &= ~0x802;
                }
                if (!(cfg->flags & 0x100)) {
                    boneSwing((void *)model, bones, ents, idx);
                }
            }
        }
    }
}

void boneEnableShapes(char *arg0, s32 arg1) {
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

void boneUpdate(Model *model, Chr *arg1) {
    extern void boneUpdatePart(void *, void *, s32, s32);
    f32 *src = boneWindForce;
    f32 *p1;
    f32 *p2;
    s32 s = (s32) model->joints;
    char *chan = (char *) model->bones;
    s32 i;
    s32 r;
    char *c;
    s32 n;
    f32 v;
    if (arg1 != NULL && chan != NULL) {
        boneChr = arg1;
        if (arg1 != NULL) {
            boneGroundY = arg1->groundY;
        } else {
            boneGroundY = 0.0f;
        }
        r = ((s32)(u16)HSD_Rand() * 16) / 65536;
        if (r < 8) {
            p1 = src + 1;
            p2 = src + 2;
            for (i = arg1->index * 4; i < (arg1->index + 1) * 4; i++) {
                v = src[0];
                if (v > 0.0f) {
                    ((Vec4F *)boneWind)[i].x = (src[0] * (f32)HSD_Rand()) / 65536.0f;
                } else if (v < 0.0f) {
                    ((Vec4F *)boneWind)[i].x = v + ((-v * (f32)HSD_Rand()) / 65536.0f);
                } else {
                    ((Vec4F *)boneWind)[i].x = 0.0f;
                }
                v = *p1;
                if (v > 0.0f) {
                    ((Vec4F *)boneWind)[i].y = (*p1 * (f32)HSD_Rand()) / 65536.0f;
                } else if (v < 0.0f) {
                    ((Vec4F *)boneWind)[i].y = v + ((-v * (f32)HSD_Rand()) / 65536.0f);
                } else {
                    ((Vec4F *)boneWind)[i].y = 0.0f;
                }
                v = *p2;
                if (v > 0.0f) {
                    ((Vec4F *)boneWind)[i].z = (*p2 * (f32)HSD_Rand()) / 65536.0f;
                } else if (v < 0.0f) {
                    ((Vec4F *)boneWind)[i].z = v + ((-v * (f32)HSD_Rand()) / 65536.0f);
                } else {
                    ((Vec4F *)boneWind)[i].z = 0.0f;
                }
            }
        }
        boneEnableShapes((char *) model, 1);
        c = chan;
        for (n = 0; n < model->count; n++) {
            if (*(u32 *)(c + 4) & 1) {
                if (r < 8 && (*(u32 *)c & 1)) {
                    s32 wind = (s16)(arg1->index * 4 + ((s32)((u16)HSD_Rand() * 4) / 65536));
                    *(s16 *)(c + 0x58) = wind;
                }
                boneUpdatePart(model, chan, s, n);
            }
            c += 0x80;
        }
        boneEnableShapes((char *) model, 0);
    }
}

s32 boneCreateShapes(Model *model, ColSet **out, SrcEnt *src, u32 flags) {
    BoneSlot *slots = model->bones;
    s32 i;
    ModelJoint *ents = model->joints;
    BoneSlot *slot;
    s32 count;
    ColShape *hits;
    ColSet *set;
    s32 j;
    MtxPtr mtx;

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
            set = colSetCreate(count, &btlHitWork[7]);
            if (flags & 0x10000) {
                set->unk2C |= 0x40000000;
            }
            set->flags |= flags & 0xFFFF;
            *out = set;
            hits = set->shapes;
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
                hits[i].id = src->a;
                mtx = jobjGetMtx(ents[src->a].jobj);
                hits[i].mtx = mtx;
                switch (src->flags & 0xFF) {
                default:
                    hits[i].flags = 0x10008;
                    Vec4Set((Vec4F *) hits[i].start, 0.0f, 0.0f, 0.0f, 0.01 * src->c);
                    if (src->flags & 0x200) {
                        hits[i].flags |= 0x10000000;
                        mtxGetTrans(mtx, (Vec4F *) hits[i].end);
                        hits[i].blend = 1.0f;
                    } else if (src->flags & 0x100) {
                        hits[i].mtx2 = jobjGetMtx(ents[src->b].jobj);
                        Vec4Set((Vec4F *) hits[i].end, 0.0f, 0.0f, 0.0f, 1.0f);
                    } else {
                        hits[i].mtx2 = hits[i].mtx;
                        Vec4Set((Vec4F *) hits[i].end, 0.1 * slot->f6C[3], 0.0f, 0.0f, 1.0f);
                        hits[i].blend = 1.0f;
                    }
                    break;
                case 1:
                    hits[i].flags = 0x10008;
                    Vec4Set((Vec4F *) hits[i].start, 0.1 * slot->f6C[3], 0.0f, 0.0f, 0.01 * src->c);
                    if (src->flags & 0x200) {
                        hits[i].flags |= 0x10000000;
                        mtxGetTrans(mtx, (Vec4F *) hits[i].end);
                        hits[i].blend = 1.0f;
                    } else if (src->flags & 0x100) {
                        hits[i].mtx2 = jobjGetMtx(ents[src->b].jobj);
                        Vec4Set((Vec4F *) hits[i].end, 0.1 * slots[src->b].f6C[3], 0.0f, 0.0f, 1.0f);
                        hits[i].blend = 1.0f;
                    } else {
                        hits[i].mtx2 = hits[i].mtx;
                        Vec4Set((Vec4F *) hits[i].end, 0.0f, 0.0f, 0.0f, 1.0f);
                    }
                    break;
                case 0x10:
                    hits[i].flags = 0x10004;
                    Vec4Set((Vec4F *) hits[i].start, 0.0f, 0.0f, 0.0f, 0.01 * src->c);
                    break;
                case 0x11:
                    hits[i].flags = 0x10004;
                    Vec4Set((Vec4F *) hits[i].start, 0.1 * slot->f6C[3], 0.0f, 0.0f, 0.01 * src->c);
                    break;
                case 0x12: {
                    Vec4F *v = (Vec4F *)(src + 1);
                    hits[i].flags = 0x10004;
                    Vec4Set((Vec4F *) hits[i].start, 0.1 * v->x, 0.1 * v->y, 0.1 * v->z, 0.01 * src->c);
                    src++;
                    break;
                }
                case 0x21:
                    hits[i].flags = 0x3F0010;
                    Vec4Set((Vec4F *) hits[i].start, -(0.01 * src->c), -(0.01 * src->c), -(0.01 * src->c), 0.0f);
                    Vec4Set((Vec4F *) hits[i].end, 0.01 * src->c, 0.01 * src->c, 0.01 * src->c, 0.0f);
                    break;
                case 0x22: {
                    Vec4F *v = (Vec4F *)(src + 1);
                    hits[i].flags = 0x3F0010;
                    src += 2;
                    Vec4Set((Vec4F *) hits[i].start, 0.1 * v[0].x, 0.1 * v[0].y, 0.1 * v[0].z, 0.1 * v[0].w);
                    Vec4Set((Vec4F *) hits[i].end, 0.1 * v[1].x, 0.1 * v[1].y, 0.1 * v[1].z, 0.1 * v[1].w);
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

void boneAlloc(Model *model) {
    if (model->bones == NULL) {
        if (model->count != 0) {
            model->bones = (BoneSlot *) heapAlloc((Blk **) mainHeap, model->count * sizeof(BoneSlot));
            boneInitSlots((char *) model->bones, model->count, 0);
        } else {
            model->bones = NULL;
        }
    }
    model->boneHits[1] = NULL;
    model->boneHits[0] = NULL;
}

void boneFree(Model *model) {
    if (model->bones != NULL) {
        if (model->boneHits[0] != NULL) {
            colSetFree(model->boneHits[0], &btlHitWork[7]);
            model->boneHits[0] = NULL;
        }
        if (model->boneHits[1] != NULL) {
            colSetFree(model->boneHits[1], &btlHitWork[7]);
            model->boneHits[1] = NULL;
        }
        heapFree((Blk **) mainHeap, (Blk *) model->bones);
        model->bones = NULL;
    }
}

void boneSetFlag2(Model *model) {
    s32 i;
    BoneSlot *e = model->bones;
    if (e != NULL) {
        for (i = 0; i < model->count; i++) {
            if ((e[i].flags & 1) && (e[i].flags & 4)) {
                e[i].flags |= 2;
            }
        }
    }
}

void boneRequestReset(Model *model) {
    s32 i;
    BoneSlot *e = model->bones;
    if (e != NULL) {
        for (i = 0; i < model->count; i++) {
            if ((e[i].flags & 1) && (e[i].flags & 0x4004)) {
                e[i].flags |= 0x2000;
            }
        }
    }
}

void fn_800BBB48(s32 unused0) {

}
