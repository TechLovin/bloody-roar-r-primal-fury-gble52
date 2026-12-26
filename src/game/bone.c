/* 0x800B3848-0x800BBB4C. GUESS: file name from the content, the original is unknown; boundaries from constant pools. */
#include "common.h"
#include "game/sys_init.h"
#include "game/math_vec.h"
#include "game/heap_task.h"
#include "game/dbg_menu.h"
#include "game/model.h"
#include "game/col_set.h"
#include "game/chr.h"
#include "game/fight_cam.h"
#include "game/util.h"
#include "game/bone.h"
#include "game/ochi_put.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/random.h"
#include "sysdolphin/baselib/robj.h"
#include "dolphin/dtk.h"
#include "dolphin/mtx.h"
#include <math.h>

static Chr *boneChr;
static f32 boneGroundY;
static s32 boneOptions;
static f32 boneWindForce[4] = { 0.0f, 0.0f, 0.0f, 0.0f };


static inline f32 fabs_bits(f32 v) {
    *(u32 *)&v &= 0x7FFFFFFF;
    return v;
}

static inline void Vec4Set(Vec4 *v, f32 x, f32 y, f32 z, f32 w) {
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static inline void Vec3Add(Vec *r, Vec *a, Vec *b) { r->x = a->x + b->x; r->y = a->y + b->y; r->z = a->z + b->z; }
static inline void Vec3Sub(Vec *r, Vec *a, Vec *b) { r->x = a->x - b->x; r->y = a->y - b->y; r->z = a->z - b->z; }
static inline void Vec3Scale(Vec *r, f32 k) { r->x *= k; r->y *= k; r->z *= k; }
static inline void Vec4Add(Vec4 *r, Vec4 *a, Vec4 *b) { r->x = a->x + b->x; r->y = a->y + b->y; r->z = a->z + b->z; r->w = a->w + b->w; }
static inline void Vec4Sub(Vec4 *r, Vec4 *a, Vec4 *b) { r->x = a->x - b->x; r->y = a->y - b->y; r->z = a->z - b->z; r->w = a->w - b->w; }
static inline void Vec4Scale(Vec4 *r, f32 k) { r->x *= k; r->y *= k; r->z *= k; r->w *= k; }
static inline void Vec4Copy(Vec4 *d, Vec4 *s) { d->x = s->x; d->y = s->y; d->z = s->z; d->w = s->w; }
static inline void copyVec3(f32 *d, f32 *s) { d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; }
static inline void copyVec4(f32 *d, f32 *s) { d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3]; }

/* one step of a bone's motion script */
typedef struct BoneCmd {
    /* 0x00 */ u8 op;
    /* 0x01 */ u8 flags;
    /* 0x02 */ s16 idx;
    /* 0x04 */ f32 x, y, z;
} BoneCmd;

static Vec4 boneWind[8];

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

#define randRange(lo, hi) ((lo) + ((hi) - (lo)) * HSD_Rand() / 65536.0f)

#define randRangeInt(lo, hi) ((lo) + ((hi) - (lo)) * (u16)HSD_Rand() / 65536)


void boneRunCommands(Model *model, BoneSlot *bones, ModelJoint *ents, s32 idx) {
    s16 *ids;
    f32 ang[4];
    f32 dir[4];
    f32 a;
    f32 b;
    ModelJoint *q = &ents[idx];
    BoneSlot *p = &bones[idx];
    BoneCmd *cmd = (BoneCmd *)p->commands;
    s32 done = 0;
    MtxPtr mtx0 = sysWork.workMtx[0];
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
            Vec3Add((Vec *)dir, (Vec *)&ents[cmd->idx].quat, (Vec *)boneAxisNegX);
            Vec3Scale((Vec *)dir, 0.5f);
            axisToMtx(dir, mtx0);
            Vec4Set((Vec4 *)dir, ang[0] * cmd->x, 0.0f, 0.0f, 0.0f);
            mtxMultVec((Vec *) dir, mtx0, (Vec *) dir);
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
                Mtx m;
                void *mtx;
                f32 y;
                f32 k;
                if (!(boneOptions & 1) && p->target != NULL) {
                    mtxGetTrans(jobjGetMtx(q->jobj), (Vec *) v);
                    mtxGetTrans(jobjGetMtx(p->target), (Vec *) w);
                    Vec3Sub((Vec *)v, (Vec *)w, (Vec *)v);
                } else {
                    mtxGetTrans(jobjGetMtx(q->jobj), (Vec *) v);
                    HSD_CObjGetEyePosition(camGetCObj(0), (Vec *) w);
                    Vec3Sub((Vec *)v, (Vec *)w, (Vec *)v);
                }
                vecNormalize((Vec *) v, v, 0x79);
                mtx = jobjGetMtx(ents[cmd->idx].jobj);
                PSMTXConcat(mtx, q->mtx, m);
                PSMTXInverse(m, m);
                mtxClearTrans(m);
                vec4SetUnitY(w);
                mtxMultVec((Vec *) w, m, (Vec *) w);
                w[3] = 0.75f * q->quat.w;
                axisToMtx(w, m);
                PSMTXConcat(mtx, m, m);
                PSMTXInverse(m, m);
                mtxClearTrans(m);
                mtxMultVec((Vec *) v, m, (Vec *) v);
                vecDirToAngleDeg(v, v);
                y = v[1];
                if (p->shortVals[0] == 0 && __abs(boneChr->angleDiff) < 0x1000 && fabs_bits(y) > 110.0f) {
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
                Vec3Scale((Vec *)v, k);
                Vec3Add((Vec *)v, (Vec *)v, (Vec *)w);
                vecNormalize((Vec *) v, v, 0x78);
                v[3] = y;
                Vec4Add((Vec4 *)v, (Vec4 *)v, (Vec4 *)boneAxisX);
                Vec4Scale((Vec4 *)v, 0.5f);
                if (boneChr->stateFlags & 0x40000000) {
                    copyVec4(&q->quat.x, v);
                } else {
                    Vec4Sub((Vec4 *)v, (Vec4 *)v, (Vec4 *) &q->quat);
                    Vec4Scale((Vec4 *)v, 0.25f);
                    Vec4Add((Vec4 *) &q->quat, (Vec4 *) &q->quat, (Vec4 *)v);
                }
            }
            break;
        case 4: {
            Mtx m;
            Mtx m2;
            f32 v[4];
            f32 w[4];
            f32 h;
            PSMTXConcat(jobjGetMtx(p->parent), q->mtx, m);
            PSMTXIdentity(m2);
            h = 0.1 * p->floatVals[3];
            if (h < 0.1) {
                h = 1.3f;
            }
            mtxSetTrans(m2, h, 0.0f, 0.0f);
            PSMTXConcat(m, m2, m2);
            if (m2[1][3] < boneGroundY) {
                void *mtx = jobjGetMtx(q->jobj);
                PSMTXIdentity(m);
                mtxSetTrans(m, h, 0.0f, 0.0f);
                PSMTXConcat(mtx, m, m);
                PSMTXConcat(jobjGetMtx(p->parent), q->mtx, m2);
                PSMTXInverse(m2, m2);
                mtxClearTrans(m2);
                mtxGetTrans(mtx, (Vec *) v);
                mtxGetTrans(m, (Vec *) w);
                v[1] = w[1] = (f64)boneGroundY;
                Vec3Sub((Vec *)v, (Vec *)w, (Vec *)v);
                vecNormalize((Vec *) v, v, 0x78);
                mtxMultVec((Vec *) v, m2, (Vec *) v);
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
                Vec3Sub((Vec *)v, (Vec *)boneAxisX, (Vec *)&q->quat);
                Vec3Scale((Vec *)v, 0.375f);
                Vec3Add((Vec *)&q->quat, (Vec *)&q->quat, (Vec *)v);
            }
            break;
        }
        case 5:
            if ((q->flags & 1) && !(p->flags & 0x10000) && !(bones[(s32)cmd->z].flags & 0x90000) && !(boneOptions & 2)) {
                if (p->mode & 0x400) {
                    switch (p->state) {
                    case 0:
                        if (p->shortVals[0] != 0) {
                            p->shortVals[0]--;
                        } else {
                            p->floatVals[0] += (p->floatVals[1] - p->floatVals[0]) / p->shortVals[1];
                            if (--p->shortVals[1] == 0) {
                                p->floatVals[0] = p->floatVals[1];
                                p->shortVals[0] = p->shortVals[2];
                                p->state++;
                            }
                        }
                        break;
                    case 1:
                        if (p->shortVals[0] != 0) {
                            p->shortVals[0]--;
                        } else {
                            p->shortVals[0] = p->shortVals[3];
                            p->state = 0;
                            p->mode &= ~0x400;
                        }
                        break;
                    default:
                        p->floatVals[0] = 0.0f;
                        break;
                    }
                    vecFromRollDeg(&q->quat.x, p->floatVals[0]);
                } else {
                    JointPose *pose = bones[1].target;
                    if (pose != NULL) {
                        f32 v[4];
                        Vec4Sub((Vec4 *)v, (Vec4 *) &pose[3].quat, (Vec4 *) &q->quat);
                        Vec4Scale((Vec4 *)v, cmd->y);
                        Vec4Add((Vec4 *) &q->quat, (Vec4 *) &q->quat, (Vec4 *)v);
                        p->floatVals[0] = vecGetRollDeg(&q->quat);
                    } else {
                        p->floatVals[0] += -p->floatVals[0] * cmd->y;
                        vecFromRollDeg(&q->quat.x, p->floatVals[0]);
                    }
                }
            } else {
                if (p->state != 0) {
                    p->state = 0;
                }
                p->floatVals[0] = vecGetRollDeg(&q->quat);
            }
            break;
        case 6:
            if (!(p->flags & 0x20000) && !(boneOptions & 2)) {
                if (cmd->idx >= 0 || !(bones[__abs(cmd->idx)].flags & 0x20000)) {
                    if (p->mode & 0x800) {
                        p->floatVals[0] += 0.5f * (p->floatVals[1] - p->floatVals[0]);
                        vecFromRollDeg(&q->quat.x, p->floatVals[0]);
                    } else {
                        if (p->shortVals[0] == 0) {
                            if (cmd->idx < 0) {
                                p->shortVals[0] = bones[__abs(cmd->idx)].shortVals[0];
                            } else {
                                p->shortVals[0] = cmd->idx + (s32)randRange(-cmd->z, cmd->z);
                            }
                            if (p->state == 0) {
                                p->state = 1;
                            }
                        } else {
                            p->shortVals[0]--;
                        }
                        if (p->state != 0) {
                            p->floatVals[0] += 0.5f * (cmd->x - p->floatVals[0]);
                            if (fabs_bits(cmd->x - p->floatVals[0]) < 1.0f) {
                                p->state = 0;
                            }
                            vecFromRollDeg(&q->quat.x, p->floatVals[0]);
                        } else {
                            JointPose *pose = bones[1].target;
                            if (pose != NULL) {
                                f32 v[4];
                                s32 i;
                                for (i = 0; i < 13; i++) {
                                    if (idx == i + 0x5A) {
                                        break;
                                    }
                                }
                                Vec4Sub((Vec4 *)v, (Vec4 *) &pose[i].quat, (Vec4 *) &q->quat);
                                Vec4Scale((Vec4 *)v, 0.5f);
                                Vec4Add((Vec4 *) &q->quat, (Vec4 *) &q->quat, (Vec4 *)v);
                                p->floatVals[0] = vecGetRollDeg(&q->quat);
                            } else {
                                p->floatVals[0] += 0.5f * (cmd->y - p->floatVals[0]);
                                vecFromRollDeg(&q->quat.x, p->floatVals[0]);
                            }
                        }
                    }
                } else {
                    if (p->state != 0) {
                        p->state = 0;
                    }
                    p->floatVals[0] = vecGetRollDeg(&q->quat);
                }
            } else {
                if (p->state != 0) {
                    p->state = 0;
                }
                p->floatVals[0] = vecGetRollDeg(&q->quat);
            }
            break;
        case 7:
            if (q->flags & 1) {
                f32 v[4];
                f32 w[4];
                Mtx m;
                if (p->flags & 0x4000000) {
                    Vec3Sub((Vec *)v, (Vec *)boneAxisX, (Vec *)&q->quat);
                    Vec3Scale((Vec *)v, 0.75f);
                    Vec3Add((Vec *)&q->quat, (Vec *)&q->quat, (Vec *)v);
                } else {
                    if (!(boneOptions & 1) && p->target != NULL) {
                        mtxGetTrans(jobjGetMtx(q->jobj), (Vec *) v);
                        mtxGetTrans(jobjGetMtx(p->target), (Vec *) w);
                        Vec3Sub((Vec *)v, (Vec *)w, (Vec *)v);
                    } else {
                        mtxGetTrans(jobjGetMtx(q->jobj), (Vec *) v);
                        HSD_CObjGetEyePosition(camGetCObj(0), (Vec *) w);
                        Vec3Sub((Vec *)v, (Vec *)w, (Vec *)v);
                    }
                    vecNormalize((Vec *) v, v, 0x78);
                    PSMTXConcat(jobjGetMtx(p->parent), q->mtx, m);
                    PSMTXInverse(m, m);
                    mtxClearTrans(m);
                    mtxMultVec((Vec *) v, m, (Vec *) v);
                    Vec3Add((Vec *)v, (Vec *)boneAxisX, (Vec *)v);
                    Vec3Scale((Vec *)v, 0.5f);
                    vecNormalize((Vec *) v, v, 0x78);
                    v[0] = fabs_bits(v[0]);
                    if (v[0] < 0.5f) {
                        v[0] = 0.5f;
                    }
                    clampAbs(&v[2], cmd->x);
                    clampAbs(&v[1], cmd->y);
                    vecNormalize((Vec *) v, v, 0x78);
                    Vec3Sub((Vec *)v, (Vec *)v, (Vec *)&q->quat);
                    Vec3Add((Vec *)&q->quat, (Vec *)&q->quat, (Vec *)v);
                }
            } else if (!(p->mode & 0x80)) {
                f32 v[4];
                Vec3Sub((Vec *)v, (Vec *)p->rot, (Vec *)&q->quat);
                Vec3Scale((Vec *)v, 0.5f);
                Vec3Add((Vec *)&q->quat, (Vec *)&q->quat, (Vec *)v);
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
                        if (bones[other].floatVals[0]) {
                            if (p->state != 0) {
                                rate = bones[other].floatVals[0] + bones[other].floatVals[1];
                            } else {
                                rate = bones[other].floatVals[0] + bones[other].floatVals[2];
                            }
                        }
                        if (bones[other].shortVals[1] != 0) {
                            bones[other].shortVals[1]--;
                            if (bones[other].shortVals[1] == 0) {
                                bones[other].mode &= ~0x1000;
                            }
                        }
                        q->scale.x += 0.25f * (bones[other].floatVals[3] - q->scale.x);
                    }
                } else {
                    on = 1;
                    if (p->floatVals[0]) {
                        rate = p->floatVals[0];
                    }
                    q->scale.x += 0.25f * (p->floatVals[3] - q->scale.x);
                }
                if (on != 0) {
                    if (p->mode & 0x1000) {
                        on++;
                    }
                    if (p->shortVals[1] != 0) {
                        p->shortVals[1]--;
                        if (p->shortVals[1] == 0) {
                            p->mode &= ~0x1000;
                        }
                    }
                    if (on > 1) {
                        if (p->shortVals[0] == 0) {
                            if (cmd->idx < 0) {
                                p->shortVals[0] = bones[other].shortVals[0] + bones[other].shortVals[2];
                            } else {
                                p->shortVals[0] = cmd->idx + (s32)randRange(-cmd->z, cmd->z);
                            }
                            p->state ^= 1;
                        } else {
                            p->shortVals[0]--;
                        }
                        if (p->state != 0) {
                            v[0] = p->vel[0] - q->quat.x;
                            v[1] = p->vel[1] - q->quat.y;
                            v[2] = p->vel[2] - q->quat.z;
                        } else {
                            v[0] = p->rot[0] - q->quat.x;
                            v[1] = p->rot[1] - q->quat.y;
                            v[2] = p->rot[2] - q->quat.z;
                        }
                        Vec3Scale((Vec *)v, rate);
                        Vec3Add((Vec *)&q->quat, (Vec *)&q->quat, (Vec *)v);
                    } else {
                        if (p->state != 0) {
                            p->state = 0;
                        }
                        Vec4Set((Vec4 *)v, cmd->x, cmd->y, 0.0f, cmd->z);
                        rotToAxis(v, v);
                        Vec4Sub((Vec4 *)v, (Vec4 *)v, (Vec4 *) &q->quat);
                        Vec4Scale((Vec4 *)v, 0.125f);
                        Vec4Add((Vec4 *) &q->quat, (Vec4 *) &q->quat, (Vec4 *)v);
                    }
                }
            }
            break;
        case 0xA:
            if (q->flags & 1) {
                f32 v[4];
                Vec3Sub((Vec *)v, (Vec *)boneAxisX, (Vec *)&q->quat);
                Vec3Scale((Vec *)v, 0.25f);
                Vec3Add((Vec *)&q->quat, (Vec *)&q->quat, (Vec *)v);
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
                Vec3Sub((Vec *)v, (Vec *)boneAxisX, (Vec *)&q->quat);
                Vec3Scale((Vec *)v, 0.5f);
                Vec3Add((Vec *)&q->quat, (Vec *)&q->quat, (Vec *)v);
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
                        p->floatVals[0] += 30.0f;
                        if (p->floatVals[0] >= lim) {
                            p->floatVals[0] = lim;
                            q->flags &= ~0xC00;
                            p->flags &= ~0x800000;
                        }
                    } else {
                        p->floatVals[0] -= 30.0f;
                        if (p->floatVals[0] <= 0.0f) {
                            p->floatVals[0] = -p->floatVals[0];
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
                    Vec4Set((Vec4 *)v, p->floatVals[0], d, 0.0f, 0.0f);
                    rotToAxis(&q->quat.x, v);
                }
            } else {
                f32 v[4];
                axisToRot(v, &q->quat.x);
                p->floatVals[0] = v[0];
            }
            break;
        case 0x16:
            if (q->flags & 1) {
                f32 v[4];
                f32 w[4];
                f32 t;
                Vec4Set((Vec4 *)w, cmd->x, cmd->y, 0.0f, cmd->idx);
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
                    if (p->shortVals[0] != 0) {
                        p->floatVals[0] = cmd->z;
                        p->shortVals[0] = 0;
                    }
                    if (p->floatVals[0]) {
                        if (boneCountDown(&p->floatVals[0], &t, 1.0f)) {
                            Vec4Copy((Vec4 *)v, (Vec4 *)w);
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
                    vec4Lerp(&q->quat.x, boneAxisX, &q->quat.x, cmd->z);
                } else {
                    vec4Lerp(&q->quat.x, boneAxisX, &q->quat.x, 0.25f);
                }
            }
            break;
        case 0x17: {
            f32 v[4];
            f32 t;
            if (!(cmd->flags & 0x10)) {
                if (q->flags & 1) {
                    Vec4Set((Vec4 *)v, cmd->x, cmd->y, cmd->z, 0.0f);
                    vecLerp(&q->scale.x, v, &q->scale.x, 0.25f);
                } else if (cmd->flags & 1) {
                    Vec4Set((Vec4 *)v, 1.0f, 1.0f, 1.0f, 0.0f);
                    vecLerp(&q->scale.x, v, &q->scale.x, 0.25f);
                }
            } else {
                if (q->flags & 1) {
                    if (p->floatVals[0]) {
                        Vec4Set((Vec4 *)v, cmd->x, cmd->y, cmd->z, 0.0f);
                        if (boneCountDown(&p->floatVals[0], &t, 1.0f)) {
                            copyVec4(&q->scale.x, v);
                        } else {
                            vecLerp(&q->scale.x, v, &q->scale.x, t);
                        }
                    }
                } else {
                    if (p->floatVals[0]) {
                        Vec4Set((Vec4 *)v, 1.0f, 1.0f, 1.0f, 0.0f);
                        if (boneCountDown(&p->floatVals[0], &t, 1.0f)) {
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
            if (p->shortVals[0] == 0) {
                p->shortVals[0] = cmd->idx;
                p->vel[0] += cmd->x * randRange(-1.0f, 1.0f);
                p->vel[1] += cmd->y * randRange(-1.0f, 1.0f);
                p->vel[2] += cmd->z * randRange(-1.0f, 1.0f);
            } else {
                p->shortVals[0]--;
            }
            break;
        case 0x19:
            switch (cmd->idx) {
            default:
                if (cmd->idx < 8) {
                    p->shortVals[cmd->idx] = cmd->z + randRange(cmd->x, cmd->y);
                }
                break;
            case 8:
                p->wind = cmd->z + randRange(cmd->x, cmd->y);
                break;
            case 9:
                p->state = cmd->z + randRange(cmd->x, cmd->y);
                break;
            }
            break;
        case 0x1A:
            if (cmd->idx != 4) {
                if (cmd->idx < 4) {
                    p->floatVals[cmd->idx] = cmd->z + randRange(cmd->x, cmd->y);
                }
            } else {
                p->restYaw = cmd->z + randRange(cmd->x, cmd->y);
            }
            break;
        case 0x1B:
            if (p->shortVals[0] == 0) {
                f32 v[4];
                if ((HSD_Rand() & 7) == 0) {
                    p->shortVals[0] = cmd->x;
                } else {
                    p->shortVals[0] = randRange(cmd->x, cmd->y);
                }
                if (cmd->z < 0.0f) {
                    Vec4Set((Vec4 *)v, -cmd->z, 180.0f, 0.0f, 0.0f);
                } else {
                    Vec4Set((Vec4 *)v, cmd->z, 0.0f, 0.0f, 0.0f);
                }
                rotToAxis(&q->quat.x, v);
            } else {
                p->shortVals[0]--;
            }
            vecLerp(&q->quat.x, boneAxisX, &q->quat.x, 0.25f);
            break;
        case 0x1C:
            if (p->shortVals[0] == 0) {
                f32 v[4];
                s32 x;
                s32 y;
                s32 range;
                if ((HSD_Rand() & 7) == 0) {
                    p->shortVals[0] = cmd->x;
                } else {
                    p->shortVals[0] = randRange(cmd->x, cmd->y);
                }
                x = randRangeInt(0, cmd->flags);
                range = cmd->idx;
                y = randRangeInt(-range, range);
                Vec4Set((Vec4 *)v, x, y, 0.0f, 0.0f);
                rotToAxis(&q->quat.x, v);
            } else {
                p->shortVals[0]--;
            }
            vecLerp(&q->quat.x, boneAxisX, &q->quat.x, 0.02f);
            break;
        case 0x20: {
            JointPose *pose = p->target;
            f32 *time = p->rot;
            f32 *end = &p->rot[1];
            f32 *step = &p->rot[2];
            if (pose != NULL && p->rot[0] >= 0.0f) {
                s32 i;
                s32 n;
                if (boneCountUp(time, *end, *step)) {
                    ids = boneUnusedJoints;
                    for (i = n = 0; i < 13; i++) {
                        if ((p->flags & 0x80000) && i + 0x5A == ids[n]) {
                            n++;
                        } else {
                            poseToJoint(&model->joints[i + 0x5A], &pose[i + p->shortVals[5] * 13]);
                        }
                    }
                    *time = -1.0f;
                } else {
                    f32 dt = *end - *time;
                    ids = boneUnusedJoints;
                    for (i = n = 0; i < 13; i++) {
                        if ((p->flags & 0x80000) && i + 0x5A == ids[n]) {
                            n++;
                        } else {
                            poseBlendJoint((f32 *)&model->joints[i + 0x5A], (f32 *)&pose[i + p->shortVals[5] * 13], dt);
                        }
                    }
                }
            }
            break;
        }
        case 0x21: {
            JointPose *pose = p->target;
            Vec4 *track = (Vec4 *)p->intVals[0];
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
                        k = p->shortVals[2];
                        ids = boneUnusedJoints;
                        for (i = n = 0; i < 13; i++) {
                            if (i + 0x5A == ids[n]) {
                                f32 v[4];
                                Vec4Sub((Vec4 *)v, (Vec4 *) &pose[k * 13 + i].quat, (Vec4 *)&model->joints[i + 0x5A].quat);
                                Vec4Scale((Vec4 *)v, 0.25f);
                                Vec4Add((Vec4 *)&model->joints[i + 0x5A].quat, (Vec4 *)&model->joints[i + 0x5A].quat, (Vec4 *)v);
                                Vec3Sub((Vec *)v, (Vec *)&pose[k * 13 + i].scale, (Vec *)&model->joints[i + 0x5A].scale);
                                Vec3Scale((Vec *)v, 0.25f);
                                Vec3Add((Vec *)&model->joints[i + 0x5A].scale, (Vec *)&model->joints[i + 0x5A].scale, (Vec *)v);
                                Vec3Sub((Vec *)v, (Vec *)&pose[k * 13 + i].translate, (Vec *)&model->joints[i + 0x5A].translate);
                                Vec3Scale((Vec *)v, 0.25f);
                                Vec3Add((Vec *)&model->joints[i + 0x5A].translate, (Vec *)&model->joints[i + 0x5A].translate, (Vec *)v);
                                model->joints[i + 0x5A].flags |= 0x1C0;
                                n++;
                            }
                        }
                    }
                } else if (pose != NULL && track != NULL && p->shortVals[7] != 0 && p->shortVals[1] < p->shortVals[7] && p->vel[0] >= 0.0f) {
                    f32 dt = *tEnd - *t;
                    if (*frame < 0.0f) {
                        k = p->shortVals[4];
                    } else {
                        k = *frame;
                        if ((p->flags & 0x1000000) && track[p->shortVals[1]].x > 0.0f) {
                            k += p->shortVals[3];
                        }
                        if (k >= 16) {
                            k -= 16;
                        }
                    }
                    if (boneCountUp(t, *tEnd, *tStep)) {
                        ids = boneUnusedJoints;
                        for (i = n = 0; i < 13; i++) {
                            if (i + 0x5A == ids[n]) {
                                poseToJoint(&model->joints[i + 0x5A], &pose[k * 13 + i]);
                                n++;
                            }
                        }
                        p->shortVals[1]++;
                        p->shortVals[4] = k;
                        if (p->shortVals[1] < p->shortVals[7]) {
                            p->shortVals[3] = HSD_Rand() & 3;
                            Vec4Copy((Vec4 *)p->vel, &track[p->shortVals[1]]);
                            *t = 0.0f;
                        } else {
                            p->shortVals[7] = 0;
                            *t = -1.0f;
                            if (p->shortVals[6] != 0) {
                                p->flags &= ~0x80000;
                            }
                        }
                    } else {
                        ids = boneUnusedJoints;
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
            JointPose *pose = p->target;
            f32 *t = p->rot;
            f32 *end = &p->rot[1];
            f32 *step = &p->rot[2];
            if (pose != NULL && p->rot[0] >= 0.0f) {
                s32 i;
                if (boneCountUp(t, *end, *step)) {
                    for (i = 0; i < cmd->flags; i++) {
                        poseToJoint(&model->joints[cmd->idx + i], &pose[i + p->shortVals[6] * 13]);
                    }
                    *t = -1.0f;
                } else {
                    f32 dt = *end - *t;
                    for (i = 0; i < cmd->flags; i++) {
                        poseBlendJoint((f32 *)&model->joints[cmd->idx + i], (f32 *)&pose[i + p->shortVals[6] * 13], dt);
                    }
                }
            }
            break;
        }
        case 0x30: {
            f32 v[4];
            Mtx m;
            Mtx inv;
            PSMTXConcat(jobjGetMtx(p->parent), q->mtx, m);
            mtxClearTrans(m);
            PSMTXInverse(m, inv);
            mtxMultVec((Vec *) v, m, (Vec *) boneAxisX);
            Vec3Scale((Vec *)v, cmd->z);
            v[1] += cmd->y;
            mtxMultVec((Vec *) v, inv, (Vec *) v);
            vecNormalize((Vec *) v, v, 0x78);
            {
                f32 swing = -(0.575f * (v[1] - 1.0f));
                q->translate.y += 0.1 * (0.125f * (cmd->x * swing - q->translate.y));
            }
            break;
        }
        case 0x31: {
            f32 v[4];
            Mtx m;
            Mtx inv;
            f32 swing;
            PSMTXConcat(jobjGetMtx(p->parent), q->mtx, m);
            mtxClearTrans(m);
            PSMTXInverse(m, inv);
            mtxMultVec((Vec *) v, m, (Vec *) boneAxisX);
            Vec3Scale((Vec *)v, cmd->z);
            v[1] += cmd->y;
            mtxMultVec((Vec *) v, inv, (Vec *) v);
            vecNormalize((Vec *) v, v, 0x78);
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
            Mtx m;
            Mtx m2;
            f32 s;
            if ((cmd->flags & 0x80) && !(p->flags & 0x200000)) {
                mtxMultVecSR((Vec *) w, q->mtx, (Vec *) boneAxisX);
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
                        d -= 90.0f;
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
                Vec4Set((Vec4 *)w, p->rot[2], p->rot[3], 0.0f, 0.0f);
                rotToAxis(w, w);
                axisToMtx(w, m2);
                mtxGetTrans(q->mtx, (Vec *) v);
                PSMTXConcat(m2, m, q->mtx);
                mtxSetTransVec((Vec *) v, q->mtx);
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

void boneSetVec(Model *model, s32 idx, u32 kind, f32 *rot) {
    BoneSlot *bones = model->bones;
    ModelJoint *joints = model->joints;
    BoneSlot *p;
    ModelJoint *q;
    if (bones == NULL) return;
    p = &bones[idx];
    q = &joints[idx];
    switch (kind) {
    case 0:
        p->rot[0] = rot[0];
        p->rot[1] = rot[1];
        p->rot[2] = rot[2];
        p->rot[3] = rot[3];
        break;
    case 1:
        p->vel[0] = rot[0];
        p->vel[1] = rot[1];
        p->vel[2] = rot[2];
        p->vel[3] = rot[3];
        break;
    case 2:
        rotToAxis(p->rot, rot);
        p->rot[3] = rot[3];
        break;
    case 3:
        rotToAxis(p->vel, rot);
        p->vel[3] = rot[3];
        break;
    case 8:
        q->quat.x = rot[0];
        q->quat.y = rot[1];
        q->quat.z = rot[2];
        q->quat.w = rot[3];
        break;
    case 9:
        rotToAxis(&q->quat.x, rot);
        q->quat.w = rot[3];
        break;
    }
}

void boneSetInt(Model *model, s32 i, s32 k, s32 v) {
    BoneSlot *p = model->bones;
    if (p != NULL) {
        p += i;
        switch (k) {
        default:
            if (k < 1) p->intVals[k] = v;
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
                p->floatVals[k] = v;
            }
        } else {
            p->restYaw = v;
        }
    }
}

void boneSetShort(Model *model, s32 i, s32 k, s16 v) {
    BoneSlot *p = model->bones;
    if (p != NULL) {
        p += i;
        switch (k) {
        default:
            if (k < 8) p->shortVals[k] = v;
            break;
        case 8: p->wind = v; break;
        case 9: p->state = v; break;
        }
    }
}

f32 vecGetRollDeg(Quaternion *q) {
    return 0.005493164f * mathAtan2(q->y, q->x);
}

void vecFromRollDeg(f32 *out, f32 x) {
    s32 a;
    out[0] = sinTable[((a = ((s32)(182.04445f * x) + 2) >> 2) + 0x1000) & 0x3FFF];
    out[1] = sinTable[a & 0x3FFF];
    out[2] = out[3] = 0.0f;
}

/* whether it is an expression (type 0). GUESS: an inline. */
static inline s32 robjIsExp(HSD_RObj *robj) {
    return !(robj->flags & 0x70000000) ? 1 : 0;
}

s32 boneClearRObj(Model *model, s32 idx, s32 flags) {
    HSD_RObj *q;
    HSD_JObj *p;

    if (idx >= model->count) {
        return 0;
    }
    p = model->joints[idx].jobj;
    if (!(flags & 0x100)) {
        p = HSD_JObjGetParent(p);
    }
    if (p != NULL) {
        if ((q = HSD_JObjGetRObj(p)) != NULL) {
            fn_801544DC(q);
            if (robjIsExp(q) != 0) {
                if (flags & 0x10) {
                    if (flags & 1) {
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

void boneSetCommands(Model *model, s32 idx, s32 commands, s32 options) {
    BoneSlot *bones = model->bones;
    if (bones != NULL) {
        BoneSlot *p = &bones[idx];
        p->flags |= 9;
        p->commands = commands;
        if (options & 1) {
            bonePartEnable(&model->joints[idx]);
        }
        if (options & 2) {
            p->flags |= 0x02000000;
        }
        if (options & 4) {
            p->flags |= 0x4000;
        }
        if (options & 8) {
            p->flags |= 0x8000;
        }
        if (options & 0x10) {
            p->flags |= 0x20;
        }
    }
}

void bonePartEnable(ModelJoint *joint) {
    joint->flags |= 1;
}

void boneSetOptions(s32 options) {
    boneOptions = options;
}

void boneOptionsOr(s32 options) {
    boneOptions |= options;
}

void boneOptionsClear(s32 options) {
    boneOptions &= ~options;
}

void boneFlagsOr(Model *model, s32 idx, s32 flags) {
    BoneSlot *c = model->bones;
    c[idx].flags |= flags;
}

void boneFlagsClear(Model *model, s32 idx, s32 flags) {
    BoneSlot *c = model->bones;
    BoneSlot *e = &c[idx];
    u32 v = e->flags;
    e->flags = v & ~flags;
}

void boneModeOr(Model *model, s32 idx, s32 mode) {
    BoneSlot *p = &model->bones[idx];
    p->mode |= mode;
}

void boneModeClear(Model *model, s32 idx, s32 mode) {
    BoneSlot *bones = model->bones;
    bones[idx].mode &= ~mode;
}


void boneSetWind(f32 x, f32 y, f32 z) {
    int i;

    boneWindForce[0] = x;
    boneWindForce[1] = y;
    boneWindForce[2] = z;
    for (i = 0; i < 8; i++) {
        Vec4 *d = &boneWind[i];
        d->x = boneWindForce[0];
        d->y = boneWindForce[1];
        d->z = boneWindForce[2];
        d->w = boneWindForce[3];
    }
}

void boneInitSlots(BoneSlot *slots, s32 n, s32 unused) {
    f32 tmp[6];
    BoneSlot *q = slots;
    s32 i = 0;
    f32 z = 0.0f;
    tmp[0] = z;
    for (; i < n; i++, q++) {
        q->mode = 0;
        q->flags = 0;
        q->commands = 0;
        q->swing = NULL;
        q->target = NULL;
        vec4SetUnitX(q->pos);
        vec4Zero(q->vel);
        vec4Zero(q->rot);
        vecZero((Vec *) q->prevPos);
        q->parent = NULL;
        q->restYaw = z;
        q->state = 0;
        q->wind = 0;
        q->shortVals[0] = 0;
        q->shortVals[1] = 0;
        q->shortVals[2] = 0;
        q->shortVals[3] = -1;
        q->shortVals[4] = -1;
        q->shortVals[5] = -1;
        q->shortVals[6] = -1;
        q->shortVals[7] = -1;
        q->floatVals[0] = z;
        q->floatVals[1] = z;
        q->floatVals[2] = z;
        q->floatVals[3] = z;
        q->intVals[0] = 0;
    }
}

void boneStartSwing(Model *model, BoneSwing *swing, s32 idx, s32 enable) {
    BoneSlot *slot;
    Mtx m;
    f32 v[4];
    f32 d;

    if (model->bones == NULL) return;
    slot = &model->bones[idx];
    slot->flags |= 0x17;
    vec4SetUnitX(slot->pos);
    vec4Zero(slot->vel);
    vecZero((Vec *) slot->prevPos);
    slot->state = 0;
    slot->restYaw = 0.0f;
    if (enable) {
        model->joints[idx].flags |= 1;
    }
    slot->swing = swing;
    if (swing->wind) {
        slot->mode |= 1;
    }
    switch (swing->flags & 0xF) {
    case 0:
        vec4Zero(slot->rot);
        break;
    case 1:
        Vec4Set((Vec4 *)slot->rot, 0.0f, 0.0f, swing->rotPitch, swing->rotYaw);
        break;
    case 2:
        if (swing->rotYaw) {
            if (swing->rotYaw < 0.0f) {
                d = absAngle(swing->rotYaw);
                if (d > 180.0f) {
                    d -= 360.0f;
                }
                Vec4Set((Vec4 *)v, swing->rotPitch, d, 0.0f, 0.0f);
            } else {
                Vec4Set((Vec4 *)v, swing->rotPitch, slot->restYaw, 0.0f, 0.0f);
            }
        } else {
            Vec4Set((Vec4 *)v, swing->rotPitch, 0.0f, 0.0f, 0.0f);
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
        PSMTXConcat(model->joints[idx].mtx, m, model->joints[idx].mtx);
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
            boneFindParent(q[i].jobj, &p[i]);
        }
        model->boneHits[1] = NULL;
        model->boneHits[0] = NULL;
    }
}

/* GUESS: an inline of its own, for the frame its result takes. */
static inline HSD_JObj *jobjUpdateGetParent(HSD_JObj *jobj) {
    HSD_JObjGetMtxPtr(jobj);
    return HSD_JObjGetParent(jobj);
}

HSD_JObj *boneFindParent(HSD_JObj *jobj, BoneSlot *slot) {
    HSD_JObj *v;
    if (jobj != NULL) {
        v = jobjUpdateGetParent(jobj);
        if (v != NULL) {
            slot->parent = v;
            return v;
        }
    }
    slot->parent = NULL;
    return NULL;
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
    Vec3Sub((Vec *)d, (Vec *)b, (Vec *)a);
    Vec3Scale((Vec *)d, t);
    Vec3Add((Vec *)c, (Vec *)a, (Vec *)d);
}

void vec4Lerp(f32 *a, f32 *b, f32 *c, f32 t) {
    f32 d[4];
    Vec4Sub((Vec4 *)d, (Vec4 *)b, (Vec4 *)a);
    Vec4Scale((Vec4 *)d, t);
    Vec4Add((Vec4 *)c, (Vec4 *)a, (Vec4 *)d);
}

void axisToRot(f32 *rot, f32 *axis) {
    f32 y = axis[1];
    rot[1] = 0.0054931640625f * mathAtan2(axis[2], y);
    rot[0] = 0.0054931640625f * mathAtan2(sqrtf(y * y + axis[2] * axis[2]), axis[0]);
    rot[2] = 0.0f;
    rot[3] = axis[3];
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


void axisToMtx(f32 *in, MtxPtr out) {
    Mtx m;
    f32 inv, bb, cc, s, k, sn, cs;
    s32 a;

    inv = 1.0f / sqrtf(in[0] * in[0] + in[1] * in[1] + in[2] * in[2]);
    out[0][0] = in[0] * inv;
    out[1][0] = in[1] * inv;
    out[2][0] = in[2] * inv;
    bb = out[1][0] * out[1][0];
    cc = out[2][0] * out[2][0];
    s = bb + cc;
    if (0.0f != s) {
        k = (1.0f - out[0][0]) / s;
        out[0][1] = -out[1][0];
        out[1][1] = cc * k + out[0][0];
        out[2][1] = k * (-out[2][0] * out[1][0]);
        out[0][2] = -out[2][0];
        out[1][2] = k * (-out[2][0] * out[1][0]);
        out[2][2] = bb * k + out[0][0];
        if (0.0f != in[3]) {
            a = ((s32)(182.04445f * in[3]) + 2) >> 2;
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
            PSMTXConcat(out, m, out);
        }
    } else {
        a = ((s32)(182.04445f * in[3]) + 2) >> 2;
        sn = sinTable[a & 0x3FFF];
        cs = sinTable[(a + 0x1000) & 0x3FFF];
        out[0][1] = 0.0f;
        out[0][2] = 0.0f;
        out[1][1] = cs;
        out[1][2] = -sn;
        out[2][1] = sn;
        out[2][2] = cs;
    }
    out[0][3] = 0.0f;
    out[1][3] = 0.0f;
    out[2][3] = 0.0f;
}

void poseCopy(JointPose *dst, JointPose *src) {
    dst->quat.x = src->quat.x;
    dst->quat.y = src->quat.y;
    dst->quat.z = src->quat.z;
    dst->quat.w = src->quat.w;
    dst->translate.x = src->translate.x;
    dst->translate.y = src->translate.y;
    dst->translate.z = src->translate.z;
    dst->translate.w = src->translate.w;
    dst->scale.x = src->scale.x;
    dst->scale.y = src->scale.y;
    dst->scale.z = src->scale.z;
    dst->scale.w = src->scale.w;
}

void poseToJoint(ModelJoint *joint, JointPose *pose) {
    joint->quat.x = pose->quat.x;
    joint->quat.y = pose->quat.y;
    joint->quat.z = pose->quat.z;
    joint->quat.w = pose->quat.w;
    joint->translate.x = pose->translate.x;
    joint->translate.y = pose->translate.y;
    joint->translate.z = pose->translate.z;
    joint->translateW = pose->translate.w;
    joint->scale.x = pose->scale.x;
    joint->scale.y = pose->scale.y;
    joint->scale.z = pose->scale.z;
    joint->scaleW = pose->scale.w;
    joint->flags |= 0x1C0;
}

void poseFromJoint(JointPose *pose, ModelJoint *joint) {
    pose->quat.x = joint->quat.x;
    pose->quat.y = joint->quat.y;
    pose->quat.z = joint->quat.z;
    pose->quat.w = joint->quat.w;
    pose->translate.x = joint->translate.x;
    pose->translate.y = joint->translate.y;
    pose->translate.z = joint->translate.z;
    pose->translate.w = joint->translateW;
    pose->scale.x = joint->scale.x;
    pose->scale.y = joint->scale.y;
    pose->scale.z = joint->scale.z;
    pose->scale.w = joint->scaleW;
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
    JointPose *pose = (JointPose *)s;
    f32 pos[4];
    f32 rot[4];
    f32 scale[4];
    f32 inv = 1.0f / t;
    Vec4Sub((Vec4 *)pos, (Vec4 *) &pose->quat, (Vec4 *)&ent->quat);
    Vec4Sub((Vec4 *)rot, (Vec4 *) &pose->translate, (Vec4 *)&ent->translate);
    Vec4Sub((Vec4 *)scale, (Vec4 *) &pose->scale, (Vec4 *)&ent->scale);
    Vec4Scale((Vec4 *)pos, inv);
    Vec4Scale((Vec4 *)rot, inv);
    Vec4Scale((Vec4 *)scale, inv);
    Vec4Add((Vec4 *)&ent->quat, (Vec4 *)&ent->quat, (Vec4 *)pos);
    Vec4Add((Vec4 *)&ent->translate, (Vec4 *)&ent->translate, (Vec4 *)rot);
    Vec4Add((Vec4 *)&ent->scale, (Vec4 *)&ent->scale, (Vec4 *)scale);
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
    mtxClearTrans(m1);
    mtxClearTrans(m2);
    t = jobjGetMtx(joint->jobj);
    b = &g->workVec[16].x;
    mtxGetTrans(t, (Vec *) b);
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
    f = 10.0 * swing->inertia;
    {
        f32 *c = &sysWork.workVec[8].x;
        c[0] *= f;
        c[1] *= f;
        c[2] *= f;
    }
}

void boneAddSpread(BoneSlot *slot, ModelJoint *joints, s32 idx, Vec *dir) {
    Vec a;
    Vec b;
    BoneSwing *swing = slot->swing;

    if (swing->flags & 0x200) {
        mtxGetTrans(jobjGetMtx(joints[(u8)swing->refs].jobj), &a);
        mtxGetTrans(jobjGetMtx(joints[(swing->refs >> 8) & 0xFF].jobj), &b);
        a.x += b.x;
        a.y += b.y;
        a.z += b.z;
        a.x *= 0.5f;
        a.y *= 0.5f;
        a.z *= 0.5f;
        mtxGetTrans(jobjGetMtx(joints[idx].jobj), &b);
        a.x = b.x - a.x;
        a.y = b.y - a.y;
        a.z = b.z - a.z;
        a.x *= 0.75f;
        a.y *= 0.75f;
        a.z *= 0.75f;
        dir->x += a.x;
        dir->y += a.y;
        dir->z += a.z;
    }
    if (swing->flags & 0x2000) {
        f32 s;
        switch (swing->refs) {
        case 0:
            mtxGetAxis(jobjGetMtx(joints->jobj), 'y', &a);
            s = slot->floatVals[0];
            a.x *= s;
            a.y *= s;
            a.z *= s;
            dir->x += a.x;
            dir->y += a.y;
            dir->z += a.z;
            break;
        }
    }
}

static inline void dirToAngle(Vec *out, Vec *in) {
    f32 y = in->y;
    out->y = 0.005493164f * mathAtan2(in->z, y);
    out->x = 0.005493164f * mathAtan2(sqrtf(y * y + in->z * in->z), in->x);
    out->z = 0.0f;
}

void boneLimitToJoint(BoneSlot *slot, ModelJoint *joints, s32 idx) {
    f32 v[4];
    f32 w[4];
    BoneSwing *swing = slot->swing;
    s16 i;
    if (slot->flags & 0x10) {
        i = swing->parent;
        if (i >= 0) {
            mtxGetTrans(jobjGetMtx(joints[i].jobj), (Vec *) v);
            mtxGetTrans(jobjGetMtx(joints[idx].jobj), (Vec *) w);
            v[0] -= w[0];
            v[1] -= w[1];
            v[2] -= w[2];
            vecNormalize((Vec *) v, v, 0x78);
            mtxMultVec((Vec *) v, sysWork.workMtx[1], (Vec *) v);
            dirToAngle((Vec *) v, (Vec *) v);
            slot->restYaw = v[1];
        } else {
            f32 a = fabs_bits(i);
            if (a > 180.0f) {
                a -= 360.0f;
            }
            slot->restYaw = a;
        }
        slot->flags &= ~0x10;
    }
}

static inline void angleToDir(Vec *out, s32 a, s32 b) {
    f32 sa = sinTable[a & 0x3FFF];
    f32 ca = sinTable[(a + 0x1000) & 0x3FFF];
    f32 cb = sinTable[(b + 0x1000) & 0x3FFF];
    f32 sb = sinTable[b & 0x3FFF];
    out->x = ca;
    out->y = sa * cb;
    out->z = sa * sb;
}


/* not in the game, but its constant is; GUESS: name and code */
f32 boneNegHalf(f32 x) {
    return -0.5f * x;
}

static inline void boneVecScale(Vec *out, Vec *in, f32 scale) {
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

void bonePushOut(Model *model, BoneSlot *slot, ModelJoint *unused2, f32 *out) {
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

    if (model->boneHits[0] != NULL && (slot->flags & 0x40000000)) {
        flags = boneChr->actionFlags;
        if ((flags & 0x30000) == 0 || (flags & 0x08000000)) {
            q = &btlHitWork[7];
            found = 0;
            for (i = 3; i < 8; i++) {
                if (slot->shortVals[i] < 0) {
                    break;
                }
                if (colTestShape(model->boneHits[0], slot->shortVals[i], 0x4000, 0, q) != 0) {
                    f32 *g;
                    colSumPush(q);
                    g = &sysWork.workVec[0].x;
                    m = sysWork.workMtx[0];
                    boneVecScale((Vec *) w, (Vec *) g, 1.0f);
                    mtxMultVec((Vec *) v, m, (Vec *) w);
                    len = PSVECMag((Vec *) v);
                    if (0.0f != len) {
                        len = 1.0f / len;
                        v[0] *= len;
                        v[1] *= len;
                        v[2] *= len;
                    }
                    dirToAngle((Vec *) v, (Vec *) v);
                    k = 10.0f * PSVECMag((Vec *) w);
                    if (!(slot->flags & 0x20000000)) {
                        v[1] = slot->restYaw;
                    }
                    xi = 182.04445f * v[0];
                    yi = 182.04445f * v[1];
                    a = (xi + 2) >> 2;
                    b = (yi + 2) >> 2;
                    angleToDir((Vec *) w, a, b);
                    w[3] = v[3];
                    mtxMultVec((Vec *) w, m, (Vec *) w);
                    w[0] *= k;
                    w[1] *= k;
                    w[2] *= k;
                    if (!(slot->flags & 0x100)) {
                        slot->flags |= 0x100;
                    }
                    found = 1;
                    out[0] = w[0];
                    out[1] = w[1];
                    out[2] = w[2];
                    out[3] = w[3];
                    break;
                }
            }
            if (found == 0) {
                if (slot->flags & 0x100) {
                    slot->flags &= ~0x100;
                }
            }
        }
    }
}

void boneKeepAboveGround(BoneSlot *slot, ModelJoint *joint, f32 *dir) {
    f32 thr;
    f32 d;
    f32 t;
    Mtx m;
    f32 v[4];
    f32 w[4];
    MtxPtr p;
    s32 a;
    s32 b;

    if (slot->swing->flags & 0x40) {
        p = jobjGetMtx(joint->jobj);
        PSMTXIdentity(m);
        mtxSetTrans(m, 1.5f, 0.0f, 0.0f);
        PSMTXConcat(p, m, m);
        thr = (slot->flags & 0x40) ? (f32)(0.5 + boneGroundY) : (f32)(f64)boneGroundY;
        if (m[1][3] < thr || p[1][3] < thr) {
            d = thr;
            d -= m[1][3];
            v[0] = m[0][3] - p[0][3];
            v[1] = d;
            v[2] = m[2][3] - p[2][3];
            w[0] = m[0][3] - p[0][3];
            w[1] = m[1][3] - p[1][3];
            w[2] = m[2][3] - p[2][3];
            Vec3Add((Vec *)v, (Vec *)v, (Vec *)w);
            if (v[1] > 0.0f) {
                v[1] = 0.0f;
            }
            if (fabs_bits(v[0]) + fabs_bits(v[2]) < 0.01f) {
                t = 70.0f * fabs_bits(d / 1.5f) + 20.0f;
                if (t > 90.0f) {
                    t = 90.0f;
                }
                Vec4Set((Vec4 *)w, t, slot->restYaw, 0.0f, 0.0f);
                a = ((s32)(182.04445f * w[0]) + 2) >> 2;
                b = ((s32)(182.04445f * w[1]) + 2) >> 2;
                angleToDir((Vec *) dir, a, b);
                dir[3] = w[3];
            } else {
                vecNormalize((Vec *) v, v, 0x78);
                mtxMultVec((Vec *) dir, sysWork.workMtx[1], (Vec *) v);
            }
            if (!(slot->flags & 0x40)) {
                slot->flags |= 0x40;
            }
        } else if (slot->flags & 0x40) {
            slot->flags &= ~0x40;
        }
    }
}

/* as angleToDir; boneMove needs the local pointer to the table */
static inline void angleToDirLocal(Vec *out, s32 a, s32 b) {
    f32 *tbl = sinTable;
    f32 sa = tbl[a & 0x3FFF];
    f32 ca = tbl[(a + 0x1000) & 0x3FFF];
    f32 cb = tbl[(b + 0x1000) & 0x3FFF];
    f32 sb = tbl[b & 0x3FFF];
    out->x = ca;
    out->y = sa * cb;
    out->z = sa * sb;
}
static inline void V3Add(Vec *r, Vec *a, Vec *b) { r->x = a->x + b->x; r->y = a->y + b->y; r->z = a->z + b->z; }
static inline void V3Sub(Vec *r, Vec *a, Vec *b) { r->x = a->x - b->x; r->y = a->y - b->y; r->z = a->z - b->z; }
static inline void V3Scale(Vec *r, f32 k) { r->x *= k; r->y *= k; r->z *= k; }
static inline void V3ScaleTo(Vec *r, Vec *a, f32 k) { r->x = a->x * k; r->y = a->y * k; r->z = a->z * k; }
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
        angleToDirLocal((Vec *) p->pos, a, b);
        p->pos[3] = p->rot[3];
        p->pos[3] = 0.0f;
    }
    V3Add((Vec *)out, (Vec *)in, (Vec *)p->pos);
    V3Scale((Vec *)out, 0.5f);
    V3Sub((Vec *)out, (Vec *)out, (Vec *)p->pos);
    if (cfg->flags & 0x20) {
        V3Scale((Vec *)out, cfg->scale);
        if (p->mode & 0x20) {
            vecClamp((Vec *) out, (Vec *) out, -0.0625f, 0.0625f);
        }
        V3Add((Vec *)p->vel, (Vec *)p->vel, (Vec *)out);
        V3Scale((Vec *)p->vel, 0.9f);
        V3Add((Vec *)p->pos, (Vec *)p->pos, (Vec *)p->vel);
    } else {
        V3Scale((Vec *)out, 0.125f);
        if (p->mode & 0x20) {
            vecClamp((Vec *) out, (Vec *) out, -0.0625f, 0.0625f);
        }
        V3Add((Vec *)p->pos, (Vec *)p->pos, (Vec *)out);
        if (p->mode & 0x10) {
            V3Sub((Vec *)d, (Vec *)&q->quat, (Vec *)bones[p->shortVals[2]].pos);
            V3Scale((Vec *)d, 0.0625f);
            V3Add((Vec *)bones[p->shortVals[2]].pos, (Vec *)bones[p->shortVals[2]].pos, (Vec *)d);
        }
    }
}


/* direction vector -> pitch, yaw (degrees), keeping the twist */
static inline void dirToAngle4(f32 *out, f32 *in) {
    f32 y = in[1];
    out[1] = 0.005493164f * mathAtan2(in[2], y);
    out[0] = 0.005493164f * mathAtan2(sqrtf(y * y + in[2] * in[2]), in[0]);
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
        if (out[0] > cfg->pitchMax) {
            out[0] = cfg->pitchMax;
        }
        a = ang[1] - p->restYaw;
        WRAP_ANGLE(a);
        if (fabs_bits(a) <= 90.0f) {
            out[1] = p->restYaw;
            if (out[0] < ang[0]) {
                out[0] = ang[0];
            }
        } else {
            a = out[1] - p->restYaw;
            WRAP_ANGLE(a);
            if (fabs_bits(a) > 90.0f) {
                a = 180.0f + p->restYaw;
                WRAP_ANGLE(a);
                out[1] = a;
                if (out[0] > ang[0]) {
                    out[0] = ang[0];
                }
            } else {
                out[1] = p->restYaw;
            }
        }
        pitch = ((s32)(182.04445f * out[0]) + 2) >> 2;
        yaw = ((s32)(182.04445f * out[1]) + 2) >> 2;
        angleToDir((Vec *) p->pos, pitch, yaw);
        p->pos[3] = out[3];
        p->flags |= 0x80000000;
    } else {
        if (p->mode & 0x40) {
            n = 0;
            if (p->state & 0x30) {
                if (p->state & 0x400) {
                    dirToAngle4(v, &joints[(u8)cfg->refs].quat.x);
                    dirToAngle4(w, &joints[(cfg->refs >> 8) & 0xFF].quat.x);
                    if (p->state & 0x20) {
                        t = 180.0f + p->restYaw;
                        WRAP_ANGLE(t);
                        b = w[1] - t;
                        a = v[1] - t;
                    } else {
                        b = w[1] - p->restYaw;
                        a = v[1] - p->restYaw;
                    }
                    WRAP_ANGLE(a);
                    a = fabs_bits(a);
                    if (a <= 90.0f) {
                        switch (p->state & 3) {
                        case 1:
                            a *= a / 90.0f;
                            break;
                        }
                        a = 1.0f - a / 90.0f;
                        switch (p->state & 0xC) {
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
                        switch (p->state & 3) {
                        case 1:
                            b *= b / 90.0f;
                            break;
                        }
                        b = 1.0f - b / 90.0f;
                        switch (p->state & 0xC) {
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
                    if (p->state & 0x200) {
                        Vec3Add((Vec *)v, (Vec *)&joints[(u8)cfg->refs].quat,
                                (Vec *)&joints[(cfg->refs >> 8) & 0xFF].quat);
                        Vec3Scale((Vec *)v, 0.5f);
                        vecNormalize((Vec *) v, v, 0x78);
                        dirToAngle((Vec *) v, (Vec *) v);
                    } else {
                        dirToAngle4(v, &joints[(u8)cfg->refs].quat.x);
                    }
                    if (p->state & 0x20) {
                        t = 180.0f + p->restYaw;
                        WRAP_ANGLE(t);
                        a = v[1] - t;
                    } else {
                        a = v[1] - p->restYaw;
                    }
                    WRAP_ANGLE(a);
                    a = fabs_bits(a);
                    if (a <= 90.0f) {
                        switch (p->state & 3) {
                        case 1:
                            a *= a / 90.0f;
                            break;
                        }
                        a = 1.0f - a / 90.0f;
                        switch (p->state & 0xC) {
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
                    if (p->state & 0x1800) {
                        if (p->state & 0x800) {
                            a = p->restYaw;
                        } else {
                            a = 180.0f + p->restYaw;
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
        a = out[1] - p->restYaw;
        WRAP_ANGLE(a);
        if (a > cfg->yawMax) {
            if (p->flags & 0x200) {
                a = cfg->yawMin + p->restYaw;
            } else {
                a = cfg->yawMax + p->restYaw;
                p->flags |= 0x400;
            }
            n += 10;
        } else if (a < cfg->yawMin) {
            if (p->flags & 0x400) {
                a = cfg->yawMax + p->restYaw;
            } else {
                a = cfg->yawMin + p->restYaw;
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
                q->translate.x += 0.125 * (0.1 * (cfg->swing * -t) - q->translate.x);
            } else {
                q->translate.x += 0.125f * -q->translate.x;
            }
        }
        if (out[0] > cfg->pitchMax) {
            out[0] = cfg->pitchMax;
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
                angleToDir((Vec *) p->pos, pitch, yaw);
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
                angleToDir((Vec *) p->pos, pitch, yaw);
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
    Vec w;
    Vec dir;
    if (p->mode & 1) {
        if ((u32)vecNormalize(&w, &boneWind[p->wind].x, 0x78) != 0) {
            f32 s;
            f32 power;
            f32 push;
            mtxMultVec(&dir, sysWork.workMtx[0], (Vec *) &q->quat);
            s = w.x * dir.x + w.y * dir.y + w.z * dir.z;
            power = 0.5f * (cfg->gravity + cfg->stiffness);
            s = 1.0f + -0.5f * (s - 1.0f);
            power = cfg->wind * power;
            push = s * power;
            V3ScaleTo(&w, (Vec *)&boneWind[p->wind], push);
            V3Add((Vec *)BONE_DIR, (Vec *)BONE_DIR, &w);
        }
    }
}

/* build the bone's matrix from its direction */
static inline void buildBoneMtx(ModelJoint *q, f32 *dir) {
    Mtx m;
    void *mtx = jobjGetMtx(q->jobj);
    axisToMtx(dir, m);
    PSMTXConcat(sysWork.workMtx[2], m, mtx);
}

void boneSwing(u8 *model, BoneSlot *bones, ModelJoint *ents, s32 idx) {
    BoneSwing *cfg;
    s32 near;
    BoneSlot *p = &bones[idx];
    ModelJoint *q = &ents[idx];
    f32 v[4];
    Mtx m;
    f32 t;
    s32 pitch;
    s32 yaw;

    cfg = p->swing;
    q->flags |= 0x1C0;
    if (cfg->flags & 0x3000000) {
        boneSetupParentMtx(p, &ents[cfg->parent]);
        mtxMultVec((Vec *) v, sysWork.workMtx[0], (Vec *) boneAxisX);
        V3Scale((Vec *)v, cfg->stiffness);
        V3Add((Vec *)BONE_DIR, (Vec *)BONE_DIR, (Vec *)v);
        mtxMultVec((Vec *) BONE_DIR, sysWork.workMtx[1], (Vec *) BONE_DIR);
        vecNormalize((Vec *) BONE_DIR, BONE_DIR, 0x78);
        vecTruncDecimals((Vec *) BONE_DIR, 2, (Vec *) BONE_DIR);
        V3Scale((Vec *)&q->translate, 0.75f);
        V3Sub((Vec *)BONE_DIR, (Vec *)BONE_DIR, (Vec *)p->rot);
        V3Scale((Vec *)BONE_DIR, cfg->scale);
        V3Add((Vec *)p->vel, (Vec *)p->vel, (Vec *)BONE_DIR);
        if ((cfg->flags & 0x1000000) && cfg->wind) {
            vecClampYZ((Vec *) p->vel, (Vec *) p->vel, -cfg->wind, cfg->wind);
        }
        V3Scale((Vec *)p->vel, 0.9f);
        V3Add((Vec *)p->rot, (Vec *)p->rot, (Vec *)p->vel);
        if (cfg->flags & 0x2000000) {
            if (fabs_bits(p->rot[1]) + fabs_bits(p->rot[2]) < cfg->wind) {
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
                vecClampYZ(&q->translate, &q->translate, -0.030000001f, 0.030000001f);
            } else {
                V3Scale((Vec *)p->vel, 0.75f);
            }
        } else {
            q->translate.y += 0.1 * p->rot[1];
            q->translate.z += 0.1 * p->rot[2];
            vecClampYZ(&q->translate, &q->translate, -0.030000001f, 0.030000001f);
        }
    } else {
        boneSetupParentMtx(p, q);
        addWind(p, q);
        if (p->mode & 2) {
            sysWork.workVec[8].y += cfg->gravity;
        } else {
            sysWork.workVec[8].y -= cfg->gravity;
        }
        boneAddSpread(p, ents, idx, (Vec *) BONE_DIR);
        boneLimitToJoint(p, ents, idx);
        bonePushOut((Model *) model, p, ents, BONE_DIR);
        mtxMultVec((Vec *) v, sysWork.workMtx[0], (Vec *) boneAxisX);
        if (p->flags & 0x100) {
            V3Scale((Vec *)v, 0.5f * cfg->stiffness);
        } else {
            V3Scale((Vec *)v, cfg->stiffness);
        }
        V3Add((Vec *)BONE_DIR, (Vec *)BONE_DIR, (Vec *)v);
        mtxMultVec((Vec *) BONE_DIR, sysWork.workMtx[1], (Vec *) BONE_DIR);
        vecNormalize((Vec *) BONE_DIR, BONE_DIR, 0x78);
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
                    Vec4Set((Vec4 *)v, p->rot[2], t, 0.0f, 0.0f);
                } else {
                    Vec4Set((Vec4 *)v, p->rot[2], p->restYaw, 0.0f, 0.0f);
                }
                v[2] = 0.0f;
                pitch = ((s32)(182.04445f * v[0]) + 2) >> 2;
                yaw = ((s32)(182.04445f * v[1]) + 2) >> 2;
                angleToDir((Vec *) v, pitch, yaw);
                axisToMtx(p->pos, m);
                mtxMultVec((Vec *) v, m, (Vec *) v);
                V3Add((Vec *)p->pos, (Vec *)p->pos, (Vec *)v);
                vecNormalize((Vec *) p->pos, p->pos, 0x78);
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
                angleToDir((Vec *) p->pos, pitch, yaw);
                p->pos[3] = v[3];
                p->flags |= 0x80000000;
            }
        }
        PSMTXCopy(jobjGetMtx(q->jobj), sysWork.workMtx[4]);
        buildBoneMtx(q, p->pos);
        boneKeepAboveGround(p, q, BONE_DIR);
        if (p->flags & 0x40) {
            V3Sub((Vec *)v, (Vec *)BONE_DIR, (Vec *)&q->quat);
            V3Scale((Vec *)v, 0.5f);
            V3Add((Vec *)&q->quat, (Vec *)&q->quat, (Vec *)v);
        } else if (p->flags & 0x80000000) {
            V3Sub((Vec *)v, (Vec *)p->pos, (Vec *)&q->quat);
            V3Scale((Vec *)v, 0.5f);
            V3Add((Vec *)&q->quat, (Vec *)&q->quat, (Vec *)v);
        }
        PSMTXCopy(sysWork.workMtx[4], jobjGetMtx(q->jobj));
    }
    mtxGetTrans(jobjGetMtx(q->jobj), (Vec *) p->prevPos);
}

void boneUpdatePart(Model *model, BoneSlot *bones, ModelJoint *ents, s32 idx) {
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
            mtxGetTrans(jobjGetMtx(q->jobj), (Vec *) p->prevPos);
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
                    Vec3Sub((Vec *)v, (Vec *)boneAxisX, (Vec *)p->pos);
                    Vec3Scale((Vec *)v, 0.25f);
                    Vec3Add((Vec *)p->pos, (Vec *)p->pos, (Vec *)v);
                    Vec3Sub((Vec *)v, (Vec *)boneAxisX, (Vec *)&q->quat);
                    Vec3Scale((Vec *)v, 0.25f);
                    Vec3Add((Vec *)&q->quat, (Vec *)&q->quat, (Vec *)v);
                    if (fabs_bits(q->quat.y) + fabs_bits(q->quat.z) < 0.1f) {
                        if (p->shortVals[7] != 0) {
                            if (!(bones[p->shortVals[7]].flags & 0x1000)) {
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
                Vec3Sub((Vec *)v, (Vec *)boneAxisX, (Vec *)p->pos);
                Vec3Scale((Vec *)v, 0.25f);
                Vec3Add((Vec *)p->pos, (Vec *)p->pos, (Vec *)v);
                Vec3Sub((Vec *)v, (Vec *)boneAxisX, (Vec *)&q->quat);
                Vec3Scale((Vec *)v, 0.25f);
                Vec3Add((Vec *)&q->quat, (Vec *)&q->quat, (Vec *)v);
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
                            (q->jobj)->flags |= 0x3800000;
                        }
                    }
                    mtxGetTrans(jobjGetMtx(q->jobj), (Vec *) p->prevPos);
                    p->flags &= ~0x802;
                }
                if (!(cfg->flags & 0x100)) {
                    boneSwing((void *)model, bones, ents, idx);
                }
            }
        }
    }
}

void boneEnableShapes(Model *model, s32 on) {
    ColSet *p;
    ColShape *q;
    s32 i;
    if (model == NULL) return;
    p = model->boneHits[0];
    if (p != NULL) {
        q = p->shapes;
        i = 0;
        if (on != 0) {
            while (i < p->count) {
                i++;
                q->flags &= ~3;
                q++;
            }
        } else {
            while (i < p->count) {
                i++;
                q->flags |= 3;
                q++;
            }
        }
    }
    p = model->boneHits[1];
    if (p != NULL) {
        q = p->shapes;
        i = 0;
        if (on != 0) {
            while (i < p->count) {
                i++;
                q->flags &= ~3;
                q++;
            }
        } else {
            while (i < p->count) {
                i++;
                q->flags |= 3;
                q++;
            }
        }
    }
}

void boneUpdate(Model *model, Chr *chr) {
    f32 *src = boneWindForce;
    f32 *p1;
    f32 *p2;
    ModelJoint *s = model->joints;
    BoneSlot *chan = model->bones;
    s32 i;
    s32 r;
    BoneSlot *c;
    s32 n;
    f32 v;
    if (chr != NULL && chan != NULL) {
        boneChr = chr;
        if (chr != NULL) {
            boneGroundY = chr->groundY;
        } else {
            boneGroundY = 0.0f;
        }
        r = ((u16)HSD_Rand() * 16) / 65536;
        if (r < 8) {
            p1 = src + 1;
            p2 = src + 2;
            for (i = chr->index * 4; i < (chr->index + 1) * 4; i++) {
                v = src[0];
                if (v > 0.0f) {
                    boneWind[i].x = (src[0] * HSD_Rand()) / 65536.0f;
                } else if (v < 0.0f) {
                    boneWind[i].x = v + ((-v * HSD_Rand()) / 65536.0f);
                } else {
                    boneWind[i].x = 0.0f;
                }
                v = *p1;
                if (v > 0.0f) {
                    boneWind[i].y = (*p1 * HSD_Rand()) / 65536.0f;
                } else if (v < 0.0f) {
                    boneWind[i].y = v + ((-v * HSD_Rand()) / 65536.0f);
                } else {
                    boneWind[i].y = 0.0f;
                }
                v = *p2;
                if (v > 0.0f) {
                    boneWind[i].z = (*p2 * HSD_Rand()) / 65536.0f;
                } else if (v < 0.0f) {
                    boneWind[i].z = v + ((-v * HSD_Rand()) / 65536.0f);
                } else {
                    boneWind[i].z = 0.0f;
                }
            }
        }
        boneEnableShapes(model, 1);
        c = chan;
        for (n = 0; n < model->count; n++) {
            if (c->flags & 1) {
                if (r < 8 && (c->mode & 1)) {
                    s32 wind = chr->index * 4 + (((u16)HSD_Rand() * 4) / 65536);
                    c->wind = wind;
                }
                boneUpdatePart(model, chan, s, n);
            }
            c++;
        }
        boneEnableShapes(model, 0);
    }
}

s32 boneCreateShapes(Model *model, ColSet **out, BoneShapeDef *src, u32 flags) {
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
            if (src[i].joint < 0) break;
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
                set->testFlags |= 0x40000000;
            }
            set->flags |= flags & 0xFFFF;
            *out = set;
            hits = set->shapes;
            for (i = 0; i < count; i++) {
                slot = &slots[src->joint];
                if (src->flags & 0x10000) {
                    slot->flags |= 0x20000000;
                }
                if (!(flags & 0x80000)) {
                    slot->flags |= 0x40000000;
                }
                slot->floatVals[3] = 0.1 * src->length;
                for (j = 3; j < 8; j++) {
                    if (slot->shortVals[j] == -1) {
                        slot->shortVals[j] = i;
                        break;
                    }
                }
                if (j == 8) {
                    *(u32 *)1 = 0;
                }
                hits[i].id = src->joint;
                mtx = jobjGetMtx(ents[src->joint].jobj);
                hits[i].mtx = mtx;
                switch (src->flags & 0xFF) {
                default:
                    hits[i].flags = 0x10008;
                    Vec4Set((Vec4 *) hits[i].start, 0.0f, 0.0f, 0.0f, 0.01 * src->radius);
                    if (src->flags & 0x200) {
                        hits[i].flags |= 0x10000000;
                        mtxGetTrans(mtx, (Vec *) hits[i].end);
                        hits[i].blend = 1.0f;
                    } else if (src->flags & 0x100) {
                        hits[i].mtx2 = jobjGetMtx(ents[src->joint2].jobj);
                        Vec4Set((Vec4 *) hits[i].end, 0.0f, 0.0f, 0.0f, 1.0f);
                    } else {
                        hits[i].mtx2 = hits[i].mtx;
                        Vec4Set((Vec4 *) hits[i].end, 0.1 * slot->floatVals[3], 0.0f, 0.0f, 1.0f);
                        hits[i].blend = 1.0f;
                    }
                    break;
                case 1:
                    hits[i].flags = 0x10008;
                    Vec4Set((Vec4 *) hits[i].start, 0.1 * slot->floatVals[3], 0.0f, 0.0f, 0.01 * src->radius);
                    if (src->flags & 0x200) {
                        hits[i].flags |= 0x10000000;
                        mtxGetTrans(mtx, (Vec *) hits[i].end);
                        hits[i].blend = 1.0f;
                    } else if (src->flags & 0x100) {
                        hits[i].mtx2 = jobjGetMtx(ents[src->joint2].jobj);
                        Vec4Set((Vec4 *) hits[i].end, 0.1 * slots[src->joint2].floatVals[3], 0.0f, 0.0f, 1.0f);
                        hits[i].blend = 1.0f;
                    } else {
                        hits[i].mtx2 = hits[i].mtx;
                        Vec4Set((Vec4 *) hits[i].end, 0.0f, 0.0f, 0.0f, 1.0f);
                    }
                    break;
                case 0x10:
                    hits[i].flags = 0x10004;
                    Vec4Set((Vec4 *) hits[i].start, 0.0f, 0.0f, 0.0f, 0.01 * src->radius);
                    break;
                case 0x11:
                    hits[i].flags = 0x10004;
                    Vec4Set((Vec4 *) hits[i].start, 0.1 * slot->floatVals[3], 0.0f, 0.0f, 0.01 * src->radius);
                    break;
                case 0x12: {
                    Vec4 *v = (Vec4 *)(src + 1);
                    hits[i].flags = 0x10004;
                    Vec4Set((Vec4 *) hits[i].start, 0.1 * v->x, 0.1 * v->y, 0.1 * v->z, 0.01 * src->radius);
                    src++;
                    break;
                }
                case 0x21:
                    hits[i].flags = 0x3F0010;
                    Vec4Set((Vec4 *) hits[i].start, -(0.01 * src->radius), -(0.01 * src->radius), -(0.01 * src->radius), 0.0f);
                    Vec4Set((Vec4 *) hits[i].end, 0.01 * src->radius, 0.01 * src->radius, 0.01 * src->radius, 0.0f);
                    break;
                case 0x22: {
                    Vec4 *v = (Vec4 *)(src + 1);
                    hits[i].flags = 0x3F0010;
                    src += 2;
                    Vec4Set((Vec4 *) hits[i].start, 0.1 * v[0].x, 0.1 * v[0].y, 0.1 * v[0].z, 0.1 * v[0].w);
                    Vec4Set((Vec4 *) hits[i].end, 0.1 * v[1].x, 0.1 * v[1].y, 0.1 * v[1].z, 0.1 * v[1].w);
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
            model->bones = heapAlloc(&mainHeap, model->count * sizeof(BoneSlot));
            boneInitSlots(model->bones, model->count, 0);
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
        heapFree(&mainHeap, model->bones);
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
