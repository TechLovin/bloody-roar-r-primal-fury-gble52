/* 0x8002A980-0x8002BAB4. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80007778.h"
#include "auto/text_8000A300.h"
#include "auto/text_80013358.h"
#include "auto/text_80017E34.h"
#include "auto/text_80022F58.h"
#include "auto/text_8002A980.h"
#include "auto/text_8003CC08.h"
#include "auto/text_8004A0F4.h"
#include "auto/text_800C5380.h"
#include "auto/text_800DB7BC.h"
#include "auto/text_800E4388.h"
#include "game/mc_main.h"
#include "sysdolphin/baselib/generator.h"
#include "sysdolphin/baselib/lobj.h"
#include "sysdolphin/baselib/psappsrt.h"

static inline void setVector(f32 *dst, f32 *x, f32 *y, f32 *z) {
    dst[0] = *x;
    dst[1] = *y;
    dst[2] = *z;
}

void hitEffectGuard(Chr *chr, f32 *pos, s32 damageDir, s32 attackAngle) {
    FightWork *fight;
    LightSlot *slot;
    HSD_LObj *lobj;
    s32 zero;
    f32 one;
    f32 two;
    if (!(chr->enemy->moveSetFlags & 0x40)) {
        sysWork.workVec[0].x = pos[0];
        sysWork.workVec[0].y = pos[1];
        sysWork.workVec[0].z = pos[2];
        vecFromLatLong(&sysWork.workVec[1].x, attackAngle - 0x4000, damageDir + 0x4000);
        sysWork.msgFloats[0] = -60.0f;
        zero = 0;
        sysWork.msgPtrs[0] = (void *) zero;
        sysWork.msgTarget = zero;
        sysWork.msg = 2;
        taskSendList(0x10, 0x800, 1);
        fight = gameWork.fight;
        lobj = lightCreatePoint(0, 0);
        HSD_LObjSetPosition(lobj, (Vec *) pos);
        HSD_LObjSetDistAttn(lobj, 20.0f, 0.1f, GX_DA_STEEP);
        slot = fightLightSet(fight, lobj, 0, 0);
        slot->flags = 1;
        slot->x6 = zero;
        slot->blend = 1.0f;
        slot->speed = -0.05f;
        slot->to[0] = one = 0.8f;
        slot->to[1] = 0.2f;
        slot->to[2] = one;
        slot->from[0] = 0.0f;
        slot->from[1] = 0.0f;
        slot->from[2] = 0.0f;
    }
}

void hitEffectCreate(Chr *chr, f32 *hitPos, s32 damageDir, s32 attackAngle, s32 power) {
    f32 *y;
    f32 *z;
    f32 *dir;
    f32 *scale;
    f32 *dirY;
    f32 *dirZ;
    f32 v;
    s32 st;
    HSD_Generator *t;
    FightWork *fight;
    LightSlot *slot;
    HSD_LObj *lobj;
    if (!(chr->enemy->moveSetFlags & 0x40)) {
        setVector((f32 *) &sysWork.workVec[0], hitPos, y = &hitPos[1], z = &hitPos[2]);
        dir = &sysWork.workVec[1].x;
        vecFromLatLong(dir, attackAngle - 0x4000, damageDir + 0x4000);
        if (chr->enemy->attackFlags & 0x20000) {
            sysWork.msgFloats[0] = -56.0f;
            v = 1.2f * (f32)power;
            v = v < 20.0f ? 20.0f : (v > 34.0f ? 34.0f : v);
            sysWork.msgArgs[0] = (s32)v;
            sysWork.msgPtrs[0] = NULL;
            sysWork.msgTarget = 0;
            sysWork.msg = 5;
            taskSendList(0x10, 0x800, 1);
        } else {
            sysWork.msgFloats[0] = -(1.5f * (f32)power + 10.0f);
            sysWork.msgArgs[0] = power;
            sysWork.msgPtrs[0] = NULL;
            sysWork.msgTarget = 0;
            sysWork.msg = 0;
            taskSendList(0x10, 0x800, 1);
        }
        if (dbgOptions.flags & DBG_MOJI) {
            st = chr->enemy->trailKind;
            if (optionData.blood != 0 && (st == 0xC || st == 2 || st == 4)) {
                t = psStartGenerator(0, 0, 2);
                if (t != 0) {
                    scale = &sysWork.msgFloats[0];
                    dirY = &dir[1];
                    dirZ = &dir[2];
                    t->random = *scale / 2.0f;
                    t->random *= 1.8f;
                    t->pos.x = hitPos[0];
                    t->pos.y = *y;
                    t->pos.z = *z;
                    t->vel.x = *dir;
                    t->vel.y = *dirY;
                    t->vel.z = *dirZ;
                    t = psStartGenerator(0, 0, 3);
                    t->random = *scale;
                    t->random *= 1.2f;
                    t->pos.x = hitPos[0];
                    t->pos.y = *y;
                    t->pos.z = *z;
                    t->vel.x = *dir;
                    t->vel.y = *dirY;
                    t->vel.z = *dirZ;
                }
            } else {
                t = psStartGenerator(0, 5, 0);
                if (t != 0) {
                    t->random = sysWork.msgFloats[0];
                    t->pos.x = hitPos[0];
                    t->pos.y = *y;
                    t->pos.z = *z;
                    t->vel.x = dir[0];
                    t->vel.y = dir[1];
                    t->vel.z = dir[2];
                }
            }
        }
        fight = gameWork.fight;
        lobj = lightCreatePoint(0, 0);
        HSD_LObjSetPosition(lobj, (Vec *) hitPos);
        HSD_LObjSetDistAttn(lobj, 20.0f, 0.1f, GX_DA_STEEP);
        slot = fightLightSet(fight, lobj, 0, 0);
        slot->flags = 1;
        slot->x6 = 0;
        slot->blend = 1.0f;
        slot->speed = -0.05f;
        slot->to[0] = 1.0f;
        slot->to[1] = 0.4f;
        slot->to[2] = 0.2f;
        slot->from[0] = 0.0f;
        slot->from[1] = 0.0f;
        slot->from[2] = 0.0f;
    }
}

void hitEffectSpark(Chr *self, f32 *hitPos, s32 damageDir, s32 attackAngle, s32 unused4) {
    f32 *y;
    f32 *z;
    f32 *dir;
    f32 *pos = hitPos;
    HSD_Generator *t;
    u8 *cmd;
    FightWork *fight;
    LightSlot *slot;
    HSD_LObj *lobj;
    if (!(self->enemy->moveSetFlags & 0x40)) {
        setVector((f32 *) &sysWork.workVec[0], pos, y = &pos[1], z = &pos[2]);
        dir = &sysWork.workVec[1].x;
        vecFromLatLong(dir, attackAngle + 0x4000, damageDir + 0x4000);
        sysWork.msgPtrs[0] = NULL;
        sysWork.msgTarget = 0;
        sysWork.msg = 1;
        if (self->enemy->attackFlags & 0x20000) {
            sysWork.msg = 6;
        }
        taskSendList(0x10, 0x800, 1);
        if (self->actionFlags & 0x80000000) {
            t = psStartGenerator(0, 5, 8);
            if (t != 0) {
                t->pos.x = pos[0];
                t->pos.y = *y;
                t->pos.z = *z;
                t->vel.x = dir[0];
                t->vel.y = dir[1];
                t->vel.z = dir[2];
                cmd = t->cmdList;
                cmd[0] = 0xE1;
                cmd[1] = 1;
            }
        } else {
            fight = gameWork.fight;
            lobj = lightCreatePoint(0, 0);
            HSD_LObjSetPosition(lobj, (Vec *) pos);
            HSD_LObjSetDistAttn(lobj, 20.0f, 0.1f, GX_DA_STEEP);
            slot = fightLightSet(fight, lobj, 0, 0);
            slot->flags = 1;
            slot->x6 = 0;
            slot->blend = 1.0f;
            slot->speed = -0.05f;
            slot->to[0] = 0.2f;
            slot->to[1] = 0.4f;
            slot->to[2] = 1.0f;
            slot->from[0] = 0.0f;
            slot->from[1] = 0.0f;
            slot->from[2] = 0.0f;
        }
    }
}

void fn_8002AFE0(Chr *unused0, f32 *unused1, s32 unused2, s32 unused3, s32 unused4) {

}

void chrJointEffect(Chr *chr, s32 joint, s32 unused2, s32 unused3, s32 unused4) {
    switch (joint) {
    case 3: case 6: case 10: case 14: case 17: case 20:
        sysWork.msgPtrs[0] = NULL;
        sysWork.msgPtrs[1] = modelGetMappedJointMtx(chr->motion, chr->model, joint);
        sysWork.msgTarget = 0;
        sysWork.msg = 3;
        taskSendList(0x10, 0x800, 1);
        break;
    case 4: case 5: case 7: case 8: case 9: case 11: case 12: case 13:
    case 15: case 16: case 18: case 19:
        break;
    }
}

void fn_8002B078(Chr *unused0) {

}

void chrTrailColored(Chr *chr, s32 joint, s32 delay, s32 life, s32 fadeTime, s32 unused5) {
    FxTrailBolt *bolt;
    FxTrail *r = (fxTrailCreate(chr, modelGetMappedJointMtx(chr->motion, chr->model, joint), 9, 8, 5));
    if (r != NULL) {
        f32 *f;
        r->color.r = 0x8C;
        r->color.g = 0x50;
        r->color.b = 0xFF;
        r->color.a = 0x8C;
        r->edgeColor.r = 0x6E;
        r->edgeColor.g = 0x1E;
        r->edgeColor.b = 0xD7;
        r->edgeColor.a = 0;
        switch (joint) {
        case 0xE:
        case 0xA:
            f = &chrTrailHandPos[chr->type][1].x;
            r->pos.x = f[0];
            r->pos.y = f[1];
            r->pos.z = f[2];
            break;
        case 0x14:
        case 0x11:
            f = &chrTrailColoredPos[chr->type][1].x;
            r->pos.x = f[0];
            r->pos.y = f[1];
            r->pos.z = f[2];
            break;
        default:
            break;
        }
        r->width = 2.0f;
        r->taper = 0.0f;
        r->delay = (s16)delay;
        r->life = (s16)life;
        r->fadeTime = fadeTime;
    }
    bolt = fxTrailBoltCreate(9, txgLoad((s32)"chr/cmn/1100", 0), chr, 3, 0x10, 2);
    if (bolt != NULL) {
        u8 *p;
        f32 *g;
        FxTrailItem *e;
        FxTrailNode *n;
        bolt->image = 0;
        bolt->texStart = 0.5f;
        bolt->unk20 = 0.0f;
        bolt->delay = (s16)delay;
        bolt->life = (s16)life;
        bolt->fadeTime = fadeTime;
        bolt->width = 0.84f;
        bolt->segLength = 1.8f;
        bolt->jitter = 1.2f;
        switch (joint) {
        case 0xE:
        case 0xA:
            p = (u8 *) chrTrailHandPos[chr->type];
            break;
        case 0x14:
        case 0x11:
            p = (u8 *) chrTrailColoredPos[chr->type];
            break;
        default:
            p = (u8 *) chrTrailHandPos;
            break;
        }
        n = bolt->list.next;
        g = (f32 *)p;
        while ((e = n->item) != (FxTrailItem *)1) {
            e->mtx = modelGetMappedJointMtx(chr->motion, chr->model, joint);
            e->pos.x = g[0];
            e->pos.y = g[1];
            e->pos.z = g[2];
            g += 3;
            n = n->next;
        }
    }
}

void chrTrailClaw(Chr *chr, s32 joint, s32 delay, s32 life, s32 fadeTime) {
    s32 h = txgLoad((s32) fxTrailTexNames[chr->type], 0);
    MtxPtr x = modelGetMappedJointMtx((void *) (s32) chr->motion, (Model *) (s32) chr->model, joint);
    FxTrailClaw *r;
    Vec *s;
    f32 k;
    switch (joint) {
    case 0xE:
    case 0xA:
        r = fxTrailClawCreate(h, chr, x, 3, 8, chrTrailPoints[chr->type][0]);
        if (r == 0) return;
        s = &chrTrailHandPos[chr->type][0];
        r->items[0].pos.x = s->x; r->items[0].pos.y = s->y; r->items[0].pos.z = s->z;
        s = &chrTrailHandPos[chr->type][1];
        r->items[1].pos.x = s->x; r->items[1].pos.y = s->y; r->items[1].pos.z = s->z;
        s = &chrTrailHandPos[chr->type][2];
        r->items[2].pos.x = s->x; r->items[2].pos.y = s->y; r->items[2].pos.z = s->z;
        break;
    case 0x2D:
    case 0x33:
        r = fxTrailClawCreate(h, chr, x, 3, 8, chrTrailPoints[chr->type][1]);
        if (r == 0) return;
        s = &chrTrailFootPos[chr->type][0];
        r->items[0].pos.x = s->x; r->items[0].pos.y = s->y; r->items[0].pos.z = s->z;
        s = &chrTrailFootPos[chr->type][1];
        r->items[1].pos.x = s->x; r->items[1].pos.y = s->y; r->items[1].pos.z = s->z;
        s = &chrTrailFootPos[chr->type][2];
        r->items[2].pos.x = s->x; r->items[2].pos.y = s->y; r->items[2].pos.z = s->z;
        break;
    default:
        break;
    }
    k = 2.2f;
    r->items[0].length = k;
    r->items[1].length = 2.4f;
    r->items[2].length = k;
    r->flags |= 0x11;
    r->delay = delay;
    r->life = life;
    r->fadeTime = fadeTime;
}

void chrTrailBolt(Chr *chr, s32 joint, s32 delay, s32 life, s32 fadeTime, s32 unused5) {
    FxTrailBolt *r = fxTrailBoltCreate(9, txgLoad((s32)"chr/cmn/1100", 0), chr, 3, 0x10, 2);
    if (r != NULL) {
        u8 *p;
        f32 *f;
        FxTrailItem *e;
        FxTrailNode *n;
        r->image = chrTrailImages[chr->type];
        r->texStart = 0.5f;
        r->unk20 = 0.0f;
        r->delay = (s16)delay;
        r->life = (s16)life;
        r->fadeTime = fadeTime;
        r->width = 0.64f;
        r->segLength = 2.0f;
        r->jitter = 1.2f;
        switch (joint) {
        case 0xE:
        case 0xA:
            p = (u8 *) chrTrailHandPos[chr->type];
            break;
        case 0x2D:
        case 0x33:
            p = (u8 *) chrTrailFootPos[chr->type];
            break;
        default:
            p = (u8 *) chrTrailHandPos;
            break;
        }
        n = r->list.next;
        f = (f32 *)p;
        while ((e = n->item) != (FxTrailItem *)1) {
            e->mtx = modelGetMappedJointMtx(chr->motion, chr->model, joint);
            e->pos.x = f[0];
            e->pos.y = f[1];
            e->pos.z = f[2];
            f += 3;
            n = n->next;
        }
    }
}

void chrTrailPlain(Chr *chr, s32 joint, s32 delay, s32 life, s32 fadeTime, s32 unused5) {
    FxTrail *r = (fxTrailCreate(chr, modelGetMappedJointMtx(chr->motion, chr->model, joint), 9, 0xC, 6));
    if (r != NULL) {
        u8 *p = (u8 *) &chrTrailColors[chr->type];
        f32 *f;
        r->color.r = p[0];
        r->color.g = p[1];
        r->color.b = p[2];
        r->color.a = p[3];
        p = (u8 *) &chrTrailColors[chr->type];
        r->edgeColor.r = p[0];
        r->edgeColor.g = p[1];
        r->edgeColor.b = p[2];
        r->edgeColor.a = p[3];
        f = &chrTrailHandPos[chr->type][1].x;
        r->pos.x = f[0];
        r->pos.y = f[1];
        r->pos.z = f[2];
        r->edgeColor.a = 0;
        r->width = 1.8f;
        r->taper = 0.0f;
        r->delay = (s16)delay;
        r->life = (s16)life;
        r->fadeTime = fadeTime;
    }
}

void chrTrailGlow(Chr *chr, s32 joint, s32 delay, s32 life, s32 fadeTime, s32 unused5) {
    FxTrailGlow *r = fxTrailGlowCreate(chr, txgLoad((s32) fxTrailTexNames[chr->type], 0), 1, 0xC, 5);
    if (r != NULL) {
        MtxPtr mtx;
        u8 *p;
        f32 *f;
        FxTrailItem *e;
        FxTrailNode *n;
        r->delay = (s16)delay;
        r->life = (s16)life;
        r->fadeTime = fadeTime;
        r->width = 1.4f;
        r->taper = 0.6f;
        mtx = modelGetMappedJointMtx(chr->motion, chr->model, joint);
        switch (joint) {
        case 0xE:
        case 0xA:
            p = (u8 *) chrTrailHandPos[chr->type];
            break;
        case 0x2D:
        case 0x33:
            p = (u8 *) chrTrailFootPos[chr->type];
            break;
        default:
            p = (u8 *) chrTrailHandPos;
            break;
        }
        n = r->list.next;
        f = (f32 *)p;
        while ((e = n->item) != (FxTrailItem *)1) {
            e->mtx = mtx;
            e->pos.x = f[0];
            e->pos.y = f[1];
            e->pos.z = f[2];
            f += 3;
            n = n->next;
        }
    }
}

void chrTrailParticle(Chr *chr, s32 joint, s32 delay, s32 life) {
    s32 pad[2]; /* needs 8 more bytes of frame here; cause unknown */
    ChrTrailParticle *e;
    FxTrailParticle *r;
    Vec *p;
    if (chr->formFlags & 8) {
        e = &chrTrailBeastParticles[chr->type];
    } else {
        e = &chrTrailParticles[chr->type];
    }
    r = fxTrailParticleCreate(chr, 0, e->bank, e->id);
    if (r != NULL) {
        r->mtx = modelGetMappedJointMtx(chr->motion, chr->model, joint);
        if (e->look == 0) {
            r->flags = 0x10008;
        } else {
            r->flags = 0x20008;
        }
        r->steps = 5;
        r->delay = delay;
        r->life = life;
        r->spacing = 1.4f;
        switch (joint) {
        case 0xE:
        case 0xA:
            p = chrTrailHandPos[chr->type];
            break;
        case 0x2D:
        case 0x33:
            p = chrTrailFootPos[chr->type];
            break;
        default:
            p = chrTrailHandPos[0];
            break;
        }
        r->pos.x = p[1].x;
        r->pos.y = p[1].y;
        r->pos.z = p[1].z;
        {
            s16 a = e->genBank;
            if (a != 0) {
                HSD_Generator *q = psStartGenerator(0, a, e->genId);
                r->gen = q;
                if (q != NULL) {
                    r->genSRT = psAddGeneratorAppSRT_begin(r->gen, 0);
                    r->flags |= 0x40000;
                }
            }
        }
    }
}
