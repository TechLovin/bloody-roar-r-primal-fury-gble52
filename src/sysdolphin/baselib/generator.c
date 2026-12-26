/* 0x80169FBC-0x8016C470. File name from an assert. */
#include "common.h"

#include <math.h>
#include <dolphin/mtx.h>
#include "sysdolphin/baselib/generator.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/list.h"
#include "sysdolphin/baselib/memory.h"
#include "sysdolphin/baselib/particle.h"
#include "sysdolphin/baselib/psappsrt.h"
#include "sysdolphin/baselib/random.h"
#include "sysdolphin/baselib/psinterpret.h"

static u16 psNextID = 256;
HSD_Generator *psGeneratorFree;
HSD_Generator *psGenerators;
HSD_Generator *psLastGenerator;
HSD_SList *psDelayedList;
HSD_CObj *psCamera;
void (*psStartCallback)(HSD_Generator *);
void (*psMtxCallback)(HSD_Generator *, Mtx); /* called for generators of an unknown kind */

static inline s32 flg2FC(HSD_JObj *o) {
    s32 r;
    if (o == 0) {
        __assert("jobj.h", 0x232, "jobj");
    }
    r = 0;
    if (!(o->flags & 0x800000) && (o->flags & 0x40)) {
        r = 1;
    }
    return r;
}

u16 psGetNewIDNum(void) {
    psNextID += 1;
    if ((u16) psNextID < 0x100U) {
        psNextID = 0x100;
    }
    return psNextID;
}

void psInitGenerators(s32 n) {
    s32 i;
    HSD_Generator *p;
    i = n - 1;
    psGenerators = NULL;
    psGeneratorFree = NULL;
    while (i >= 0) {
        p = (HSD_Generator *) HSD_MemAlloc(sizeof(HSD_Generator));
        memset(p, 0, sizeof(HSD_Generator));
        if (p == NULL) {
            return;
        }
        i--;
        p->next = psGeneratorFree;
        psGeneratorFree = p;
    }
    psGeneratorCount = 0;
    psGeneratorPeak = 0;
    psDelayedList = NULL;
    psCamera = 0;
    psMtxCallback = 0;
    psStartCallback = 0;
    psLastGenerator = 0;
}

void psFreeGenerators(void) {
    HSD_Generator *p;
    psKillAllParticles();
    psKillAllGenerators();
    p = psGeneratorFree;
    while (p != NULL) {
        HSD_Generator *next = p->next;
        HSD_Free(p);
        p = next;
    }
    psGeneratorFree = NULL;
    psSetCamera(0);
}

HSD_Generator *psUnlinkGenerator(HSD_Generator *gp, HSD_Generator *prev) {
    if (gp->type & 0x80) {
        psKillGeneratorParticles(gp);
    }
    if (gp->numChild != 0) {
        gp->random = 0.0f;
        gp->genLife = 1;
        return gp;
    }
    if ((gp->type & 0x200) && gp->jobj != NULL && (gp->type & 0x100)) {
        HSD_psAppSRT *srt = gp->appsrt;
        if (srt != NULL && srt->gp == gp && srt->usedCount != 1) {
            gp->random = 0.0f;
            gp->genLife = 1;
            return gp;
        }
    }
    if (prev == NULL) {
        psGenerators = gp->next;
    } else {
        prev->next = gp->next;
    }
    if (gp->appsrt != NULL) {
        psRemoveGeneratorSRT(gp);
    }
    gp->next = psGeneratorFree;
    psGeneratorFree = gp;
    psGeneratorCount -= 1;
    if (gp->jobj != NULL) {
        HSD_JObjUnref(gp->jobj);
        gp->jobj = NULL;
    }
    return prev;
}

void psKillGenerator(HSD_Generator *gp) {
    HSD_Generator *p = psGenerators;
    psLastGenerator = NULL;
    while (p != NULL) {
        if (p == gp) {
            psLastGenerator = psUnlinkGenerator(gp, psLastGenerator);
            if (psLastGenerator != NULL) {
                while (psLastGenerator->next != NULL) {
                    psLastGenerator = psLastGenerator->next;
                }
                return;
            }
            if (psGenerators != NULL) {
                psLastGenerator = psGenerators;
                while (psLastGenerator->next != NULL) {
                    psLastGenerator = psLastGenerator->next;
                }
            }
            return;
        }
        psLastGenerator = p;
        p = p->next;
    }
}

void psKillAllGenerators(void) {
    HSD_Generator *p = psGenerators;
    while (p != NULL) {
        HSD_Generator *next = p->next;
        psKillGenerator(p);
        p = next;
    }
    while (psDelayedList != NULL) {
        psDelayedList = HSD_SListRemove(psDelayedList);
    }
}

void psUpdateGeneratorJObj(HSD_Generator *gp) {
    Mtx m;
    Vec v;
    Vec d;
    HSD_JObj *jobj;
    if (gp->type & 0x200) {
        if ((jobj = gp->jobj) != 0) {
            if (jobj != 0 && flg2FC(jobj)) {
                HSD_JObjSetupMatrixSub(jobj);
            }
            if ((gp->type & 0x100) && gp->appsrt != 0) {
                if (gp->appsrt->gp == gp) {
                    gp->appsrt->translate.x = jobj->mtx[0][3];
                    gp->appsrt->translate.y = jobj->mtx[1][3];
                    gp->appsrt->translate.z = jobj->mtx[2][3];
                }
            } else {
                gp->pos.x = jobj->mtx[0][3];
                gp->pos.y = jobj->mtx[1][3];
                gp->pos.z = jobj->mtx[2][3];
            }
            v.x = jobj->mtx[0][0]; v.y = jobj->mtx[1][0]; v.z = jobj->mtx[2][0];
            PSVECNormalize(&v, &v);
            m[0][0] = v.x; m[1][0] = v.y; m[2][0] = v.z;
            v.x = jobj->mtx[0][1]; v.y = jobj->mtx[1][1]; v.z = jobj->mtx[2][1];
            PSVECNormalize(&v, &v);
            m[0][1] = v.x; m[1][1] = v.y; m[2][1] = v.z;
            v.x = jobj->mtx[0][2]; v.y = jobj->mtx[1][2]; v.z = jobj->mtx[2][2];
            PSVECNormalize(&v, &v);
            m[0][2] = v.x; m[1][2] = v.y; m[2][2] = v.z;
            d.x = gp->vel.x; d.y = gp->vel.y; d.z = gp->vel.z;
            gp->vel.x = m[0][0] * d.x + m[0][1] * d.y + m[0][2] * d.z;
            gp->vel.y = m[1][0] * d.x + m[1][1] * d.y + m[1][2] * d.z;
            gp->vel.z = m[2][0] * d.x + m[2][1] * d.y + m[2][2] * d.z;
            if ((gp->type & 0xF) == 1) {
                d.x = gp->aux.line.x2; d.y = gp->aux.line.y2; d.z = gp->aux.line.z2;
                gp->aux.line.x2 = jobj->mtx[0][0] * d.x + jobj->mtx[0][1] * d.y + jobj->mtx[0][2] * d.z;
                gp->aux.line.y2 = jobj->mtx[1][0] * d.x + jobj->mtx[1][1] * d.y + jobj->mtx[1][2] * d.z;
                gp->aux.line.z2 = jobj->mtx[2][0] * d.x + jobj->mtx[2][1] * d.y + jobj->mtx[2][2] * d.z;
            }
        }
    }
}

HSD_Generator *psAllocGenerator(void) {
    HSD_Generator *gp;
    HSD_Generator *next;
    if (psGeneratorFree == NULL) {
        psGeneratorFree = (HSD_Generator *) HSD_MemAlloc(sizeof(HSD_Generator));
        memset(psGeneratorFree, 0, sizeof(HSD_Generator));
    }
    gp = psGeneratorFree;
    if (psGeneratorFree == NULL) {
        return NULL;
    }
    psGeneratorCount += 1;
    if (psGeneratorCount > psGeneratorPeak) {
        psGeneratorPeak = psGeneratorCount;
    }
    psGeneratorFree = gp->next;
    if (psLastGenerator == NULL || (next = psLastGenerator->next) == NULL) {
        if (psGenerators == NULL) {
            gp->next = NULL;
            psGenerators = gp;
        } else {
            gp->next = psGenerators->next;
            psGenerators->next = gp;
        }
    } else {
        gp->next = next->next;
        psLastGenerator->next->next = gp;
    }
    psNextID += 1;
    if (psNextID < 0x100) {
        psNextID = 0x100;
    }
    gp->idnum = psNextID;
    gp->appsrt = NULL;
    gp->userfunc = NULL;
    return gp;
}

f32 psEmitParticles(HSD_Generator *gp)
{
    f32 len;
    Vec dir;
    f32 speed;
    Vec pos;
    Vec tmp;
    Vec vel;
    Mtx mtx;
    f32 rx = 0.0f;
    f32 ry = 0.0f;
    f32 ang;
    f32 step;
    f32 a;
    f32 r;
    f32 t;
    HSD_JObj *jobj;

    if (gp->count < 1.0f) {
        return gp->count;
    }
    dir.x = gp->vel.x;
    dir.y = gp->vel.y;
    dir.z = gp->vel.z;
    speed = sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    PSMTXIdentity(mtx);
    if ((gp->type & 0x200) && (jobj = gp->jobj) != NULL) {
        Mtx jmtx;
        PSMTXCopy(jobj->mtx, jmtx);
        if (!(gp->kind & 0x30000)) {
            vel.x = jmtx[0][0];
            vel.y = jmtx[1][0];
            vel.z = jmtx[2][0];
            PSVECNormalize(&vel, &vel);
            mtx[0][0] = vel.x;
            mtx[1][0] = vel.y;
            mtx[2][0] = vel.z;
            vel.x = jmtx[0][1];
            vel.y = jmtx[1][1];
            vel.z = jmtx[2][1];
            PSVECNormalize(&vel, &vel);
            mtx[0][1] = vel.x;
            mtx[1][1] = vel.y;
            mtx[2][1] = vel.z;
            vel.x = jmtx[0][2];
            vel.y = jmtx[1][2];
            vel.z = jmtx[2][2];
            PSVECNormalize(&vel, &vel);
            mtx[0][2] = vel.x;
            mtx[1][2] = vel.y;
            mtx[2][2] = vel.z;
            mtx[0][3] = mtx[1][3] = mtx[2][3] = 0.0f;
        }
    }
    if (gp->kind & 0x10000) {
        Vec eye;
        Vec up;
        Vec right;
        if (psCamera == NULL) {
            __assert("generator.c", 0x204, "psCamera");
        }
        eye.x = psCamera->eyepos->pos.x - gp->pos.x;
        eye.y = psCamera->eyepos->pos.y - gp->pos.y;
        eye.z = psCamera->eyepos->pos.z - gp->pos.z;
        PSVECNormalize(&eye, &eye);
        HSD_CObjGetUpVector(psCamera, &up);
        PSVECNormalize(&up, &up);
        PSVECCrossProduct(&up, &eye, &right);
        PSVECCrossProduct(&eye, &right, &up);
        mtx[0][0] = right.x;
        mtx[1][0] = right.y;
        mtx[2][0] = right.z;
        mtx[0][1] = up.x;
        mtx[1][1] = up.y;
        mtx[2][1] = up.z;
        mtx[0][2] = eye.x;
        mtx[1][2] = eye.y;
        mtx[2][2] = eye.z;
    }
    if ((gp->type & 0xF) != 1 && speed > 1.1920929e-07f) {
        Vec n;
        Mtx rot;
        f32 sx, cx, sy, cy;
        f32 pitch, yaw, h;
        n.x = gp->vel.x;
        n.y = gp->vel.y;
        n.z = gp->vel.z;
        PSVECNormalize(&n, &n);
        if (gen_fabsf(n.z) < 1.17549435e-38f) {
            if (n.y >= 0.0f) {
                pitch = 1.5707964f;
            } else {
                pitch = -1.5707964f;
            }
        } else {
            pitch = atan2(n.y, n.z);
        }
        sx = sin(pitch);
        cx = cos(pitch);
        h = n.y * sx + n.z * cx;
        if (gen_fabsf(h) < 1.17549435e-38f) {
            if (n.x >= 0.0f) {
                yaw = 1.5707964f;
            } else {
                yaw = -1.5707964f;
            }
        } else {
            yaw = atan2(n.x, h);
        }
        sy = sin(yaw);
        cy = cos(yaw);
        rot[0][0] = cy;
        rot[0][1] = 0.0f;
        rot[0][2] = sy;
        rot[0][3] = 0.0f;
        rot[1][0] = -sx * sy;
        rot[1][1] = cx;
        rot[1][2] = sx * cy;
        rot[1][3] = 0.0f;
        rot[2][0] = -cx * sy;
        rot[2][1] = -sx;
        rot[2][2] = cx * cy;
        rot[2][3] = 0.0f;
        PSMTXConcat(mtx, rot, mtx);
    }
    if ((gp->type & 0xF) == 2) {
        f32 h;
        if (gen_fabsf(mtx[2][2]) < 1.17549435e-38f) {
            if (mtx[1][2] >= 0.0f) {
                rx = 1.5707964f;
            } else {
                rx = -1.5707964f;
            }
        } else {
            rx = atan2(mtx[1][2], mtx[2][2]);
        }
        h = mtx[1][2] * sin(rx) + mtx[2][2] * cos(rx);
        if (gen_fabsf(h) < 1.17549435e-38f) {
            if (mtx[0][2] >= 0.0f) {
                ry = 1.5707964f;
            } else {
                ry = -1.5707964f;
            }
        } else {
            ry = atan2(mtx[0][2], h);
        }
    }
    if (gp->angle < 0.0f) {
        switch (gp->type & 0xF) {
        case 0:
        case 3:
        case 4:
            ang = gp->aux.cone.minAngle + (gp->aux.cone.maxAngle - gp->aux.cone.minAngle) / (s32)gp->count * HSD_Randf();
            step = (gp->aux.cone.maxAngle - gp->aux.cone.minAngle) / (s32)gp->count;
            break;
        case 6:
        case 7:
            ang = gp->aux.cone.minAngle + (gp->aux.cone.maxAngle - gp->aux.cone.minAngle) / (s32)gp->count * HSD_Randf();
            step = (gp->aux.cone.maxAngle - gp->aux.cone.minAngle) / (s32)gp->count;
            break;
        case 5:
        default:
            ang = 2.0 * (M_PI * HSD_Randf());
            step = 2.0 * M_PI / (s32)gp->count;
            break;
        }
    }
    while (gp->count >= 1.0f) {
        switch (gp->type & 0xF) {
        case 0:
        case 3:
        case 4:
        case 6:
        case 7:
            if (gp->radius < 0.0f) {
                r = -gp->radius;
                t = 1.0f;
            } else {
                t = HSD_Randf();
                if ((gp->type & 0xF) == 3 || (gp->type & 0xF) == 4) {
                    t = sqrtf(t);
                }
                r = t * gp->radius;
            }
            switch (gp->type & 0xF) {
            case 6:
                if (gp->angle < 0.0f) {
                    ang += step;
                    if (gen_fabsf(r) < 1.17549435e-38f) {
                        if (gp->aux.cone.height >= 0.0f) {
                            a = -gp->angle;
                        } else {
                            a = M_PI - gp->angle;
                        }
                    } else {
                        a = M_PI_2 - atan2(gp->aux.cone.height, r) - gp->angle;
                    }
                } else {
                    ang = gp->aux.cone.minAngle + (gp->aux.cone.maxAngle - gp->aux.cone.minAngle) * HSD_Randf();
                    if (gen_fabsf(r) < 1.17549435e-38f) {
                        if (gp->aux.cone.height >= 0.0f) {
                            a = gp->angle;
                        } else {
                            a = M_PI + gp->angle;
                        }
                    } else {
                        a = gp->angle + (M_PI_2 - atan2(gp->aux.cone.height, r));
                    }
                }
                break;
            case 7:
                if (gp->angle < 0.0f) {
                    ang += step;
                    a = M_PI_2 - gp->angle;
                } else {
                    ang = gp->aux.cone.minAngle + (gp->aux.cone.maxAngle - gp->aux.cone.minAngle) * HSD_Randf();
                    a = M_PI_2 + gp->angle;
                }
                break;
            default:
                if (gp->angle < 0.0f) {
                    ang += step;
                    a = t * -gp->angle;
                } else {
                    ang = gp->aux.cone.minAngle + (gp->aux.cone.maxAngle - gp->aux.cone.minAngle) * HSD_Randf();
                    a = t * gp->angle;
                }
                break;
            }
            pos.x = r * cos(ang);
            pos.y = r * sin(ang);
            if ((gp->type & 0xF) == 6 || (gp->type & 0xF) == 7) {
                pos.z = HSD_Randf();
                if ((gp->type & 0xF) == 6) {
                    pos.x *= 1.0f - pos.z;
                    pos.y *= 1.0f - pos.z;
                }
                pos.z *= gp->aux.cone.height;
            } else {
                pos.z = 0.0f;
            }
            r = speed * sin(a);
            vel.x = r * cos(ang);
            vel.y = r * sin(ang);
            vel.z = speed * cos(a);
            if ((gp->type & 0xF) == 3) {
                vel.x *= t;
                vel.y *= t;
                vel.z *= t;
            }
            PSMTXMultVec(mtx, &pos, &pos);
            pos.x += gp->pos.x;
            pos.y += gp->pos.y;
            pos.z += gp->pos.z;
            PSMTXMultVec(mtx, &vel, &vel);
            psEmitParticle(gp->linkNo, gp->bank, gp->kind, gp->texGroup, gp->cmdList, gp->life, 0, gp,
                        pos.x, pos.y, pos.z, vel.x, vel.y, vel.z, gp->size, gp->grav, gp->fric);
            break;
        case 1: {
            f32 frac = HSD_Randf();
            pos.x = frac * gp->aux.line.x2;
            pos.y = frac * gp->aux.line.y2;
            pos.z = frac * gp->aux.line.z2;
            PSMTXMultVec(mtx, &pos, &pos);
            pos.x += gp->pos.x;
            pos.y += gp->pos.y;
            pos.z += gp->pos.z;
            PSMTXMultVec(mtx, &dir, &vel);
            psEmitParticle(gp->linkNo, gp->bank, gp->kind, gp->texGroup, gp->cmdList, gp->life, 0, gp,
                        pos.x, pos.y, pos.z, vel.x, vel.y, vel.z, gp->size, gp->grav, gp->fric);
            break;
        }
        case 2:
            if (gp->radius < 0.0f) {
                a = 1.0f;
            } else {
                a = HSD_Randf();
            }
            if (gp->angle < 0.0f) {
                ang += step;
            } else {
                ang = 2.0 * (M_PI * HSD_Randf());
            }
            gp->aux.disc.speed = speed;
            psEmitParticle(gp->linkNo, gp->bank, gp->kind | 4, gp->texGroup, gp->cmdList, gp->life, 0, gp,
                        0.0f, 0.0f, 0.0f, ang, a, 0.0f, gp->size, rx, ry);
            break;
        case 5: {
            f32 ratio;
            pos.x = HSD_Randf();
            pos.y = HSD_Randf();
            pos.z = HSD_Randf();
            switch (gp->aux.rect.flag) {
            case 0:
                break;
            case 1:
                pos.x = pos.x > 0.5f ? 1.0f : 0.0f;
                break;
            case 2:
                pos.y = pos.y > 0.5f ? 1.0f : 0.0f;
                break;
            case 3:
                if (HSD_Randf() > gp->aux.rect.x / (gp->aux.rect.x + gp->aux.rect.y)) {
                    pos.y = pos.y > 0.5f ? 1.0f : 0.0f;
                } else {
                    pos.x = pos.x > 0.5f ? 1.0f : 0.0f;
                }
                break;
            case 4:
                pos.z = pos.z > 0.5f ? 1.0f : 0.0f;
                break;
            case 5:
                if (HSD_Randf() > gp->aux.rect.x / (gp->aux.rect.x + gp->aux.rect.z)) {
                    pos.z = pos.z > 0.5f ? 1.0f : 0.0f;
                } else {
                    pos.x = pos.x > 0.5f ? 1.0f : 0.0f;
                }
                break;
            case 6:
                if (HSD_Randf() > gp->aux.rect.y / (gp->aux.rect.y + gp->aux.rect.z)) {
                    pos.z = pos.z > 0.5f ? 1.0f : 0.0f;
                } else {
                    pos.y = pos.y > 0.5f ? 1.0f : 0.0f;
                }
                break;
            case 7: {
                f32 p = HSD_Randf();
                f32 scale = 1.0f / (gp->aux.rect.x * (gp->aux.rect.y + gp->aux.rect.z) + gp->aux.rect.y * gp->aux.rect.z);
                if (p < scale * (gp->aux.rect.x * gp->aux.rect.y)) {
                    pos.z = pos.z > 0.5f ? 1.0f : 0.0f;
                } else if (p > 1.0f - scale * (gp->aux.rect.x * gp->aux.rect.z)) {
                    pos.y = pos.y > 0.5f ? 1.0f : 0.0f;
                } else {
                    pos.x = pos.x > 0.5f ? 1.0f : 0.0f;
                }
                break;
            }
            }
            pos.x -= 0.5f;
            pos.y -= 0.5f;
            pos.z -= 0.5f;
            tmp.x = gp->aux.rect.mtx[0][0] * pos.x + gp->aux.rect.mtx[1][0] * pos.y + gp->aux.rect.mtx[2][0] * pos.z;
            tmp.y = gp->aux.rect.mtx[0][1] * pos.x + gp->aux.rect.mtx[1][1] * pos.y + gp->aux.rect.mtx[2][1] * pos.z;
            tmp.z = gp->aux.rect.mtx[0][2] * pos.x + gp->aux.rect.mtx[1][2] * pos.y + gp->aux.rect.mtx[2][2] * pos.z;
            PSMTXMultVec(mtx, &tmp, &pos);
            pos.x += gp->pos.x;
            pos.y += gp->pos.y;
            pos.z += gp->pos.z;
            len = sqrtf(gp->aux.rect.mtx[2][0] * gp->aux.rect.mtx[2][0] + gp->aux.rect.mtx[2][1] * gp->aux.rect.mtx[2][1] + gp->aux.rect.mtx[2][2] * gp->aux.rect.mtx[2][2]);
            ratio = speed / len;
            vel.x = gp->aux.rect.mtx[2][0] * ratio;
            vel.y = gp->aux.rect.mtx[2][1] * ratio;
            vel.z = gp->aux.rect.mtx[2][2] * ratio;
            PSMTXMultVec(mtx, &vel, &vel);
            psEmitParticle(gp->linkNo, gp->bank, gp->kind, gp->texGroup, gp->cmdList, gp->life, 0, gp,
                        pos.x, pos.y, pos.z, vel.x, vel.y, vel.z, gp->size, gp->grav, gp->fric);
            break;
        }
        case 8: {
            f32 lat, lon;
            f32 radius;
            if (0.0f == gp->aux.sphere.latRange) {
                lat = M_PI * sqrtf(HSD_Randf());
            } else {
                lat = gp->aux.sphere.latRange * sqrtf(HSD_Randf());
            }
            lon = 2.0 * (M_PI * HSD_Randf());
            radius = gp->radius;
            if (radius < 0.0f) {
                r = -radius;
            } else {
                r = radius * sqrtf(HSD_Randf());
            }
            vel.x = sin(lat) * cos(lon);
            vel.y = sin(lat) * sin(lon);
            vel.z = cos(lat);
            PSMTXMultVec(mtx, &vel, &pos);
            vel.x = pos.x * gp->aux.sphere.speed;
            vel.y = pos.y * gp->aux.sphere.speed;
            vel.z = pos.z * gp->aux.sphere.speed;
            if (gp->radius >= 0.0f && gp->aux.sphere.speed < 0.0f) {
                f32 ratio = r / gp->radius;
                vel.x *= ratio;
                vel.y *= ratio;
                vel.z *= ratio;
            }
            pos.x = r * pos.x + gp->pos.x;
            pos.y = r * pos.y + gp->pos.y;
            pos.z = r * pos.z + gp->pos.z;
            psEmitParticle(gp->linkNo, gp->bank, gp->kind, gp->texGroup, gp->cmdList, gp->life, 0, gp,
                        pos.x, pos.y, pos.z, vel.x, vel.y, vel.z, gp->size, gp->grav, gp->fric);
            break;
        }
        default:
            if (psMtxCallback != NULL) {
                psMtxCallback(gp, mtx);
            }
            break;
        }
        gp->count -= 1.0f;
    }
    return gp->count;
}

void psRunGenerators(u32 mask) {
    HSD_Generator *gp;
    while (psDelayedList != NULL) {
        HSD_Generator *child = psDelayedList->data;
        psUpdateGeneratorJObj(child);
        psDelayedList = HSD_SListRemove(psDelayedList);
        if (child->jobj != NULL) {
            HSD_JObjUnref(child->jobj);
            child->jobj = NULL;
        }
    }
    gp = psGenerators;
    psLastGenerator = NULL;
    while (gp != NULL) {
        if (mask & (1 << (gp->linkNo + 0x10))) {
            psLastGenerator = gp;
            gp = gp->next;
        } else if (gp->kind & 0x800) {
            psLastGenerator = gp;
            gp = gp->next;
        } else {
            if (gp->type & 0x200) {
                HSD_JObj *jobj;
                if ((jobj = gp->jobj) != NULL) {
                    if (jobj != NULL && flg2FC(jobj)) {
                        HSD_JObjSetupMatrixSub(jobj);
                    }
                    if ((gp->type & 0x100) && gp->appsrt != NULL) {
                        if (gp->appsrt->gp == gp) {
                            gp->appsrt->translate.x = gp->jobj->mtx[0][3];
                            gp->appsrt->translate.y = gp->jobj->mtx[1][3];
                            gp->appsrt->translate.z = gp->jobj->mtx[2][3];
                        }
                    } else {
                        gp->pos.x = gp->jobj->mtx[0][3];
                        gp->pos.y = gp->jobj->mtx[1][3];
                        gp->pos.z = gp->jobj->mtx[2][3];
                    }
                }
            }
            if (gp->random < 0.0f) {
                gp->count -= gp->random;
            } else {
                gp->count += gp->random * HSD_Randf();
            }
            if (gp->count >= 1.0f) {
                gp->count = psEmitParticles(gp);
            }
            if (gp->genLife != 0 && --gp->genLife == 0) {
                psLastGenerator = psUnlinkGenerator(gp, psLastGenerator);
                if (psLastGenerator != NULL) {
                    gp = psLastGenerator->next;
                } else {
                    gp = psGenerators;
                }
            } else {
                psLastGenerator = gp;
                gp = gp->next;
            }
        }
    }
}

HSD_Generator *psStartGeneratorJObj(s32 a, s32 b, s32 c, HSD_JObj *jobj) {
    HSD_Generator *gp = psStartGenerator(a, b, c);
    if (gp == NULL) {
        return NULL;
    }
    if (gp != NULL) {
        gp->jobj = jobj;
        if (jobj != NULL) {
            if (jobj != NULL) {
                jobj->object.ref_count++;
                if (jobj->object.ref_count == 0xFFFF) {
                    __assert("object.h", 0x5D, "HSD_OBJ(o)->ref_count != HSD_OBJ_NOREF");
                }
            }
        }
    }
    gp->type |= 0x200;
    return gp;
}

HSD_Generator *psStartGenerator(s32 linkNo, s32 bank, s32 id) {
    HSD_Generator *gp;
    HSD_psTexGroup *group;
    f32 len;

    if (bank >= 0x40) return NULL;
    if (linkNo >= 8) return NULL;
    if (id >= psCmdCounts[bank]) return NULL;
    if (psCmdBanks[bank][id] == NULL) return NULL;
    gp = psAllocGenerator();
    if (gp != NULL) {
        gp->type = psCmdBanks[bank][id]->type;
        gp->bank = bank;
        gp->linkNo = linkNo;
        gp->kind = psCmdBanks[bank][id]->kind;
        gp->texGroup = psCmdBanks[bank][id]->texGroup;
        gp->life = psCmdBanks[bank][id]->life;
        gp->genLife = psCmdBanks[bank][id]->genLife;
        gp->pos.x = gp->pos.y = gp->pos.z = 0.0f;
        gp->vel.x = psCmdBanks[bank][id]->vx;
        gp->vel.y = psCmdBanks[bank][id]->vy;
        gp->vel.z = psCmdBanks[bank][id]->vz;
        gp->grav = psCmdBanks[bank][id]->grav;
        gp->fric = psCmdBanks[bank][id]->fric;
        gp->size = psCmdBanks[bank][id]->size;
        gp->cmdList = psCmdBanks[bank][id]->cmdList;
        gp->radius = psCmdBanks[bank][id]->radius;
        gp->angle = psCmdBanks[bank][id]->angle;
        gp->random = psCmdBanks[bank][id]->random;
        if (gp->kind & 0x100) {
            if (gp->random < 0.0f) {
                gp->count = (1.0f + gp->random > 1.1920929e-07f) ? 1.0f : 0.0f;
            } else {
                gp->count = 1.0f - 1.1920929e-07f;
            }
        } else {
            if (gp->random < 0.0f) {
                gp->count = 0.0f;
            } else {
                gp->count = HSD_Randf();
            }
        }
        group = psTexBanks[bank][gp->texGroup];
        if (group != NULL && group->palnum != 0) {
            gp->kind |= 0x10;
        }
        gp->jobj = NULL;
        gp->numChild = 0;
        switch (gp->type & 0xF) {
        case 0:
        case 3:
        case 4:
            if (0.0f == psCmdBanks[bank][id]->param1 && 0.0f == psCmdBanks[bank][id]->param2) {
                gp->aux.cone.minAngle = 0.0f;
                gp->aux.cone.maxAngle = 6.2831855f;
            } else {
                gp->aux.cone.minAngle = psCmdBanks[bank][id]->param1;
                gp->aux.cone.maxAngle = psCmdBanks[bank][id]->param2;
            }
            break;
        case 1:
            gp->aux.line.x2 = psCmdBanks[bank][id]->param1;
            gp->aux.line.y2 = psCmdBanks[bank][id]->param2;
            gp->aux.line.z2 = psCmdBanks[bank][id]->param3;
            break;
        case 2:
            break;
        case 6:
        case 7:
            if (0.0f == psCmdBanks[bank][id]->param1 && 0.0f == psCmdBanks[bank][id]->param2) {
                gp->aux.cone.minAngle = 0.0f;
                gp->aux.cone.maxAngle = 6.2831855f;
            } else {
                gp->aux.cone.minAngle = psCmdBanks[bank][id]->param1;
                gp->aux.cone.maxAngle = psCmdBanks[bank][id]->param2;
            }
            gp->aux.cone.height = psCmdBanks[bank][id]->param3;
            break;
        case 5:
            gp->aux.rect.mtx[0][0] = gp->aux.rect.x = psCmdBanks[bank][id]->param1;
            gp->aux.rect.mtx[1][1] = gp->aux.rect.y = psCmdBanks[bank][id]->param2;
            gp->aux.rect.mtx[2][2] = gp->aux.rect.z = psCmdBanks[bank][id]->param3;
            gp->aux.rect.mtx[0][1] = gp->aux.rect.mtx[0][2] = gp->aux.rect.mtx[1][0] =
                gp->aux.rect.mtx[1][2] = gp->aux.rect.mtx[2][0] = gp->aux.rect.mtx[2][1] = 0.0f;
            gp->aux.rect.flag = 0;
            if (psCmdBanks[bank][id]->param1 < 0.0f) {
                gp->aux.rect.flag |= 1;
            }
            if (psCmdBanks[bank][id]->param2 < 0.0f) {
                gp->aux.rect.flag |= 2;
            }
            if (psCmdBanks[bank][id]->param3 < 0.0f) {
                gp->aux.rect.flag |= 4;
            }
            break;
        case 8:
            gp->aux.sphere.speed = sqrtf(gp->vel.x * gp->vel.x + gp->vel.y * gp->vel.y + gp->vel.z * gp->vel.z);
            len = sqrtf(gp->vel.x * gp->vel.x + gp->vel.z * gp->vel.z);
            if (len < 1.17549435e-38f) {
                if (gp->vel.y >= 0.0f) {
                    gp->aux.sphere.latMid = 1.5707964f;
                } else {
                    gp->aux.sphere.latMid = -1.5707964f;
                }
            } else {
                gp->aux.sphere.latMid = atan2(gp->vel.y, len);
            }
            if (gen_fabsf(gp->vel.x) < 1.17549435e-38f) {
                if (gp->vel.z >= 0.0f) {
                    gp->aux.sphere.lonMid = 1.5707964f;
                } else {
                    gp->aux.sphere.lonMid = -1.5707964f;
                }
            } else {
                gp->aux.sphere.lonMid = atan2(gp->vel.z, gp->vel.x);
            }
            gp->aux.sphere.latRange = psCmdBanks[bank][id]->param1;
            if (gp->aux.sphere.latRange < 0.0f) {
                gp->aux.sphere.latRange = -gp->aux.sphere.latRange;
                gp->aux.sphere.speed = -gp->aux.sphere.speed;
            }
            gp->aux.sphere.lonRange = psCmdBanks[bank][id]->param2;
            break;
        default:
            if (psStartCallback != NULL) {
                psStartCallback(gp);
            }
            break;
        }
        if (gp->kind & 0x20000) {
            gp->type |= 0x100;
            psAddGeneratorAppSRT_begin(gp, 0);
            if (gp->appsrt != NULL) {
                gp->appsrt->billboard = 1;
                gp->appsrt->gp = gp;
            }
        }
    }
    return gp;
}

HSD_Generator *psStartGeneratorJObjDelayed(s32 a, s32 b, s32 c, HSD_JObj *jobj) {
    HSD_Generator *gp = psStartGenerator(a, b, c);
    if (gp == NULL) {
        return NULL;
    }
    if (gp != NULL) {
        gp->jobj = jobj;
        if (jobj != NULL) {
            if (jobj != NULL) {
                jobj->object.ref_count++;
                if (jobj->object.ref_count == 0xFFFF) {
                    __assert("object.h", 0x5D, "HSD_OBJ(o)->ref_count != HSD_OBJ_NOREF");
                }
            }
        }
    }
    gp->type |= 0x200;
    psDelayedList = HSD_SListAllocAndAppend(psDelayedList, gp);
    return gp;
}

/* object.h inline, with this file's copies of the strings */
static inline void ref_INC(void *o) {
    if (o != NULL) {
        HSD_OBJ(o)->ref_count++;
        if (HSD_OBJ(o)->ref_count == HSD_OBJ_NOREF) {
            __assert("object.h", 0x5D, "HSD_OBJ(o)->ref_count != HSD_OBJ_NOREF");
        }
    }
}

static inline void HSD_CObjUnref(HSD_CObj *cobj) {
    if (cobj != NULL) {
        if (ref_DEC(cobj)) {
            hsdDelete(cobj);
        }
    }
}

void psSetCamera(HSD_CObj *cobj) {
    if (psCamera != NULL) {
        HSD_CObjUnref(psCamera);
    }
    if (cobj != NULL) {
        ref_INC(psCamera);
    }
    psCamera = cobj;
}
