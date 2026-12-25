/* 0x8001BE98-0x8001E430. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_8000709C.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_80010120.h"
#include "auto/text_80013F24.h"
#include "auto/text_8001BE98.h"
#include "auto/text_8001E430.h"
#include "auto/text_80022F58.h"
#include "auto/text_8002A980.h"
#include "auto/text_800315DC.h"
#include "auto/text_80036294.h"
#include "auto/text_8003AA6C.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003DD68.h"
#include "auto/text_8008DFB4.h"
#include "auto/text_800B3848.h"
#include "game/gl_shad.h"
#include "sysdolphin/baselib/random.h"

typedef struct Slot8001C1B8 { char pad[0x34]; s32 a, b, c, d; } Slot8001C1B8;
typedef struct Glob8001C1B8 { char pad[0x664]; Slot8001C1B8 *slot; } Glob8001C1B8;
void chrDecideAction(Chr *arg0) {
    struct S { u8 pad[0x124]; u32 flags; u8 pad2[0x21C - 0x128]; s32 val; };
    s32 temp_r31;
    s32 temp_r3;

    chrAutoGuardCount = 0;
    temp_r31 = chrChooseAction(arg0, 0);
    if (chrAutoGuardCount == 0 && inputCheckGuard(arg0, 0) != 0) {
        inputResetGuard(arg0);
    }
    temp_r3 = temp_r31 & 0x3FFF;
    if (temp_r31 >= 0 && arg0->action != temp_r3) {
        arg0->action = temp_r3;
        if (temp_r31 & 0x8000) {
            arg0->stateFlags |= 0x40;
        } else {
            arg0->stateFlags &= ~0x40;
        }
    }
}

s32 chrStartAction(Chr *o) {
    f32 z;
    if (o->form / 16 != 3 || !(o->actionFlags & 0x1000000)) {
        if (o->chrState & 0x800) {
            o->chrState &= ~0x800;
            o->action = o->pendingAction;
        }
        if ((o->chrState & 0x1000) && (o->stateFlags & 0x10000000)) {
            o->chrState &= ~0x1000;
            o->action = o->pendingAction;
        }
    }
    if (o->action < 0) {
        return 0;
    }
    if (o->action != o->oldAction) {
        if (o->action >= 0x90) {
            o->stateFlags &= 0xEFFFBFFC;
            o->attack = (o->action - 0x90) & 0xFFF;
        }
        o->stateFlags &= 0xFFFC7FC7;
        o->moveSetFlags &= 0x91CFFE2E;
        o->effectFlags &= ~0x2010;
        if (o->action >= 0x2000) {
            o->moveSetFlags |= 0x100;
            o->action -= 0x2000;
        } else if (o->action >= 0x1000) {
            o->moveSetFlags |= 0x10000000;
        }
        chrClearMotionRate(o, 0);
        z = 0.0f;
        o->moveSpeed = z;
        o->moveAccel = z;
        o->attackActive = -1;
        o->attackAfter = -1;
        chrDisableAttack(o);
        o->damageActive = 0;
        o->attackDelay = 0;
        o->attackEnd = 0;
        o->attackTime = 0;
        o->actionTime = 0;
        o->reversalDelay = 0;
        o->reversalTime = -1;
        return 1;
    }
    return 0;
}

void chrClearMotionRate(Chr *arg0, s32 unused1) {
    f32 z = 0.0f;
    arg0->rateFrom = z;
    arg0->rateTo = z;
    arg0->rateScale = z;
}

void chrSetMotionRate(Chr *o, s32 arg1, f32 farg0, f32 farg1) {
    if (!(o->stateFlags & 0x10)) {
        o->rateFrom = farg0;
        o->rateTo = farg1;
        o->rateScale = (o->rateTo - o->rateFrom) / ((f32)arg1 / 60.0f);
    }
}

void chrSetMotionRateAdd(Chr *o, s32 arg1, f32 farg0, f32 farg1) {
    if (!(o->stateFlags & 0x10)) {
        o->rateFrom = farg0;
        o->rateTo = farg1;
        o->rateScale = (o->rateTo - o->rateFrom) / ((f32)arg1 / 60.0f + (o->rateTo - o->rateFrom));
    }
}

void fn_8001C1B8(Chr *arg0, s32 arg1, s32 arg2) {
    Slot8001C1B8 **p = &((Glob8001C1B8 *)&gameWork)->slot;
    (*p)->a = 0x14;
    (*p)->b = arg0->index;
    (*p)->c = arg1;
    (*p)->d = arg2;
    taskSendAll(0x100);
}

s32 fn_8001C210(Chr *o) {
    Slot8001C1B8 **p = &((Glob8001C1B8 *)&gameWork)->slot;
    (*p)->a = 0x15;
    (*p)->b = o->index;
    taskSendAll(0x100);
    return (*p)->a;
}

void chrSetReversalDelay(Chr *arg0, s32 arg1) {
    arg0->reversalDelay = (s32) (arg1 << 8);
}

void chrSetReversalTime(Chr *arg0, s32 arg1) {
    if (arg1 < 0) {
        arg0->reversalTime = -1;
        return;
    }
    arg0->reversalTime = (s32) (arg1 << 8);
}

/* Seconds to the nearest frame. */

/* The frame an animation is on at the given time. */
static inline s32 timeToFrame(f32 time) {
    s32 cur, frame;
    if (60.0f * time > 0.0f) {
        cur = 60.0f * time + 0.5f;
    } else {
        cur = 60.0f * time - 0.5f;
    }
    frame = cur - 1;
    if (cur - 1 < 0) {
        frame = 0;
    }
    return frame;
}

void chrSyncMotionToEnemy(Chr *chr, s32 arg1) {
    s32 length, frames;
    Chr *enemy = chr->enemy;
    Anim8001BE98 *anim = (Anim8001BE98 *) chr->motion;
    Anim8001BE98 *enemyAnim = (Anim8001BE98 *) enemy->motion;

    if (enemy->reversalTime >= 0) {
        chr->stateFlags |= 0x10;
        enemy = chr->enemy;
        length = enemy->reversalTime;
        frames = length;
        if (length == 0) {
            frames = timeToFrame(enemyAnim->end->time) - timeToFrame(enemyAnim->time) + 1;
        }
        frames += enemy->reversalDelay + arg1;
        chr->rateFrom = anim->time;
        chr->rateTo = anim->end->time;
        chr->rateScale = (chr->rateTo - chr->rateFrom) / ((f32)frames / 60.0f);
    }
}

void chrSetRate(Chr *arg0, s32 arg1) {
    s32 temp_r5;
    s32 var_r6;

    temp_r5 = arg0->actionFlags;
    var_r6 = 0x100;
    if ((temp_r5 & 0x80000000) && !(temp_r5 & 0x40000000) && ((s32) arg0->action != 0xBE)) {
        var_r6 = arg0->motionRate;
    }
    if (arg1 != 0) {
        var_r6 = arg1;
    }
    arg0->rate = var_r6;
    *(s32 *)(*(u8 **)(arg0->script + 0x18) + 0x2C) = var_r6;
}

void chrUpdateTimers(Chr *p, s32 unused1) {
    f32 *f = (f32 *)p;
    Chr *q;
    s32 t;
    (((f32 *) p->motion))[4] = 0.0166666666 * (f32)p->rate / 256.0;
    if (f[0x46] != 0.0f) {
        f32 *r = (f32 *) p->motion;
        if (r[3] >= f[0x44] - 0.0001f && r[3] <= f[0x45]) {
            r[4] = r[4] * f[0x46];
        }
    }
    p->actionTime = p->actionTime + p->rate;
    p->attackTime = p->attackTime + p->rate;
    if (p->attackDelay > 0) {
        p->attackDelay = p->attackDelay - p->rate;
        if (p->attackDelay < p->rate) {
            Chr *o;
            p->attackDelay = 0;
            o = p->enemy;
            if (!(o->actionFlags & 0x400000) || !(o->actionFlags & 0x10000000) || !(o->effectFlags & 0x20)) {
                p->attackActive = 0;
            }
            if (p->form / 16 == 3 && (p->actionFlags & 0x1000000)) {
                p->attackActive = -1;
            } else {
                p->effectFlags |= 0x800;
            }
        }
    }
    if (p->attackEnd > 0) {
        p->attackEnd = p->attackEnd - p->rate;
        if (p->attackEnd <= 0) {
            p->attackEnd = 0;
            p->attackActive = -1;
        }
    }
    if (p->attackDelay == 0 && p->attackEnd == 0) {
        if (p->attackAfter >= 0) {
            p->attackAfter = p->attackAfter + p->rate;
        }
    }
    if (p->getTime > 0) {
        p->damageActive = -1;
        if ((p->getTime = p->getTime - p->rate) <= 0 || p->action != 1) {
            p->getTime = 0;
            p->damageActive = 0;
        }
    }
    q = p->enemy;
    if (q != 0 && (q->actionFlags & 0x10400000) == 0x10400000 && q->guardCount == 0 && p->attackActive >= 0) {
        p->attackActive = -1;
    }
    if ((p->attackFlags & 0x80000000) && p->attackEnd < 0xC00 && p->attackAfter <= p->rate) {
        p->effectFlags |= 0x4000;
    } else {
        p->effectFlags &= ~0x4000;
    }
    if (p->leverTime > 0) {
        if (p->padPressed & 0x27F) {
            p->leverTime = p->leverTime - p->rate * 2;
        }
        if ((p->leverTime = p->leverTime - p->rate) <= 0) {
            p->leverTime = 0;
        }
        chrClearSpAtk(p);
        chrClearThrow(p);
    }
    if (p->attackVoiceTime > 0) {
        if ((p->attackVoiceTime = p->attackVoiceTime - p->rate) <= 0) {
            p->attackVoiceTime = 0;
            t = p->attackVoice;
            if (t >= 0 && (p->actionFlags & 0x80000000)) {
                if ((t & 0xF00) == 0x200) {
                    sndRequest(0x300, t + (p->index << 8), 0x7F00, 0);
                } else {
                    sndRequest(0x300, t, 0x7F00, 0);
                }
            }
        }
    }
    if (p->voiceTime > 0) {
        if ((p->voiceTime = p->voiceTime - p->rate) <= 0) {
            p->voiceTime = 0;
            t = p->voice;
            if (t >= 0) {
                if ((t & 0xF00) == 0x200) {
                    sndRequest(0x300, t + (p->index << 8), 0x7F00, 0);
                } else {
                    sndRequest(0x300, t, 0x7F00, 0);
                }
            }
        }
    }
}

void chrSetAttackPower(Chr *p, s32 mode, s32 a, s32 b) {
    switch (mode) {
    case 0:
        p->attackPower = a;
        p->attackStun = b;
        break;
    case 1:
    case 2:
        p->attackPower = p->attackPower + a;
        p->attackStun = p->attackStun + b;
        break;
    case 3:
        if (p->effectFlags & 0x100) {
            a = (a * (p->beast * 2 + 0x12BFB)) / 153590;
        } else {
            a = (a * (p->beast * 4 + 0x1A3F9)) / 153590;
        }
        p->attackPower = a;
        p->attackStun = b;
        break;
    }
    p->comboPower = p->comboPower + a;
    if (p->attackFlags & 0x10000000) {
        p->enemy->damageVoice = 0x10B;
    } else {
        p->enemy->damageVoice = 0x100;
    }
    switch (p->attackFlags & 0x38) {
    case 8:
        p->attackVoice = 0x110;
        return;
    case 16:
        p->attackVoice = 0x111;
        return;
    case 32:
        p->attackVoice = 0x112;
        return;
    case 0:
        p->attackVoice = 0x112;
        return;
    default:
        if (p->attackPower > 0x19) {
            p->attackVoice = 0x112;
            return;
        }
        if (p->attackPower > 0x14) {
            p->attackVoice = 0x111;
            return;
        }
        p->attackVoice = 0x110;
        return;
    }
}

void chrSetAttackAngle(Chr *o, s32 a, s32 b) {
    o->attackAngle = a;
    if (o->motion->flags & 4) {
        o->attackDir = (-b << 16) >> 16;
    } else {
        o->attackDir = (b << 16) >> 16;
    }
}

void chrSetAttackTime(Chr *o, s32 a, s32 b, s32 c) {
    Chr *p;
    o->attackActive = -1;
    chrDisableAttack(o);
    if (a == 0) {
        o->attackAfter = 0;
    } else {
        o->attackAfter = -1;
    }
    if (b < 0) {
        fn_8002B078(o);
        o->attackDelay = -1;
    } else {
        o->attackDelay = b << 8;
        if (o->attackDelay == 0) {
            o->effectFlags |= 0x800;
            p = o->enemy;
            if (!(p->actionFlags & 0x400000) || !(p->actionFlags & 0x10000000) || !(p->effectFlags & 0x20)) {
                o->attackActive = 0;
            }
        }
    }
    if (c < 0) {
        o->attackEnd = -1;
    } else {
        o->attackEnd = c << 8;
    }
    o->attackVoiceTime = o->attackDelay;
}

void chrClearTrail(Chr *arg0) {
    arg0->trailKind = -1;
    arg0->trailStart = -1;
    arg0->trailEnd = -1;
    arg0->trailLength = -1;
}

extern u32 chrTrailLastType;
extern Chr *chrTrailLastChr;
void chrMakeTrail(Chr *a, s32 b, s32 c) {
    extern void chrTrailClaw(); /* used differently here than in its header */
    s32 x, y, z;
    if (!(*(u32 *)((u8 *)dbgOptions + 4) & 8)) return;
    if (a->trailStart < 0) x = a->attackDelay / a->rate - 4;
    else x = (a->trailStart << 8) / a->rate;
    if (a->trailEnd < 0) y = a->attackEnd / a->rate;
    else y = (a->trailEnd << 8) / a->rate;
    if (a->trailLength < 0) z = 4;
    else z = (a->trailLength << 8) / a->rate;
    switch (a->trailKind) {
    case -1:
        /* the original has a body here that generates no code; its contents are unknown */
        (void)a->trailKind;
        break;
    case 6:
        switch (b) {
        case 10: chrTrailColored(a, 10, x, y, z, c); break;
        case 14: chrTrailColored(a, 14, x, y, z, c); break;
        case 17: chrTrailColored(a, 17, x, y, z, c); break;
        case 20: chrTrailColored(a, 20, x, y, z, c); break;
        }
        break;
    case 2:
    case 3:
        switch (b) {
        case 10: chrTrailClaw(a, 10, x, y, z, c); break;
        case 14: chrTrailClaw(a, 14, x, y, z, c); break;
        case 17: chrTrailClaw(a, 45, x, y, z, c); break;
        case 20: chrTrailClaw(a, 51, x, y, z, c); break;
        }
        break;
    case 4:
        switch (b) {
        case 10: chrTrailBolt(a, 10, x, y, z, c); break;
        case 14: chrTrailBolt(a, 14, x, y, z, c); break;
        case 17: chrTrailBolt(a, 45, x, y, z, c); break;
        case 20: chrTrailBolt(a, 51, x, y, z, c); break;
        }
        break;
    case 1:
        switch (b) {
        case 10: chrTrailPlain(a, 10, x, y, z, c); break;
        case 14: chrTrailPlain(a, 14, x, y, z, c); break;
        case 17: chrTrailPlain(a, 45, x, y, z, c); break;
        case 20: chrTrailPlain(a, 51, x, y, z, c); break;
        }
        break;
    case 7:
        switch (b) {
        case 10: chrTrailParticle(a, 10, x, y, z, c); break;
        case 14: chrTrailParticle(a, 14, x, y, z, c); break;
        case 17: chrTrailParticle(a, 45, x, y, z, c); break;
        case 20: chrTrailParticle(a, 51, x, y, z, c); break;
        }
        break;
    case 5:
        switch (b) {
        case 10: chrTrailGlow(a, 10, x, y, z, c); break;
        case 14: chrTrailGlow(a, 14, x, y, z, c); break;
        case 17: chrTrailGlow(a, 45, x, y, z, c); break;
        case 20: chrTrailGlow(a, 51, x, y, z, c); break;
        }
        break;
    }
    if (a->formFlags & 0x40000) a->attackFlags |= 0x20000;
    if (a->formFlags & 0x400000) {
        if (hitHasJoint(a, 16) || hitHasJoint(a, 17) || hitHasJoint(a, 19) || hitHasJoint(a, 20))
            a->attackFlags |= 0x20000;
    }
    if ((a->attackFlags & 0x20000) && a->action != 0x11F && !(a->moveSetFlags & 0x80)) {
        u32 t;
        chrJointEffect(a, b, 0, 0, 0);
        t = sysWork.frame;
        if (t == chrTrailLastType && a == chrTrailLastChr) return;
        chrTrailLastType = t;
        chrTrailLastChr = a;
        sndRequest(0x300, 0x124, 0x7F00, 0);
    }
}

void chrPlayDamageVoice(Chr *p, s32 arg1, s32 arg2) {
    s32 v;
    s32 t;
    if (arg2 != 0) {
        if (!(p->form & 0xF)) {
            v = *(s32 *)((char *) p->voices + 0x8);
        } else {
            v = *(s32 *)((char *) p->voices + 0x14);
        }
        if (v >= 0) {
            if ((v & 0xF00) == 0x200) {
                sndRequest(0x300, v + (p->index << 8), 0x7F00, 5);
                return;
            }
            sndRequest(0x300, v, 0x7F00, 5);
        }
    } else {
        t = p->damageFlags;
        if ((t & 0x08000000) && (arg1 & 0x04000000)) {
            if (!(p->form & 0xF)) {
                if (!(t & 0x80)) {
                    v = *(s32 *)((char *) p->voices + 0);
                    sndRequest(0x300, 0x11A, 0x7F00, 0);
                } else {
                    v = *(s32 *)((char *) p->voices + 4);
                    sndRequest(0x300, 0x11B, 0x7F00, 0);
                }
            } else {
                if (!(t & 0x80)) {
                    sndRequest(0x300, 0x11A, 0x7F00, 0);
                } else {
                    sndRequest(0x300, 0x11B, 0x7F00, 0);
                }
                v = *(s32 *)((char *) p->voices + 0xC);
            }
            if (v >= 0) {
                if ((v & 0xF00) == 0x200) {
                    sndRequest(0x300, v + (p->index << 8), 0x7F00, 5);
                    return;
                }
                sndRequest(0x300, v, 0x7F00, 5);
            }
        }
    }
}

s32 fn_8001D07C(Chr *arg0) {
    s32 temp_r4;

    temp_r4 = arg0->form;
    if (!(temp_r4 & 0xF)) {
        return arg0->voices[8];
    }
    if ((s32) (temp_r4 / 16) == 3) {
        return arg0->voices[10];
    }
    return arg0->voices[9];
}

s32 fn_8001D0BC(Chr *arg0) {
    s32 temp_r4;

    temp_r4 = arg0->form;
    if (!(temp_r4 & 0xF)) {
        return arg0->voices[8];
    }
    if ((s32) (temp_r4 / 16) == 3) {
        return arg0->voices[10];
    }
    return arg0->voices[9];
}

void chrPlayHyperVoice(Chr *o) {
    s32 v;
    v = o->voices[6];
    if ((v & 0xF00) == 0x200) {
        sndRequest(0x308, v + (o->index << 8), 0x7F00, 0);
    } else {
        sndRequest(0x308, o->voices[6], 0x7F00, 0);
    }
    v = o->voices[7];
    if ((v & 0xF00) == 0x200) {
        sndRequest(0x308, v + (o->index << 8), 0x7F00, 0x14);
    } else {
        sndRequest(0x308, o->voices[7], 0x7F00, 0x14);
    }
}

s32 chrMapVoice(Chr *p, s32 arg1) {

    if (!(p->form & 0xF)) {
        switch (arg1) {
        case 0x21F:
            arg1 = *p->voices;
            break;
        case 0x21E:
            arg1 = p->voices[1];
            break;
        case 0x21D:
            arg1 = p->voices[2];
            break;
        case 0x21C:
            arg1 = p->voices[4];
            break;
        case 0x21A:
        case 0x21B:
            if ((HSD_Rand() >> 8) & 1) {
                arg1 = p->voices[0x2C / 4];
            } else {
                arg1 = p->voices[0x30 / 4];
            }
            break;
        }
    } else {
        switch (arg1) {
        case 0x21C:
        case 0x21D:
        case 0x21E:
        case 0x21F:
            arg1 = p->voices[3];
            break;
        }
    }
    return arg1;
}

void chrPrintAction(Chr *arg0, s32 unused) {
    dbgPrintf("RATE%03x NO%03x (O%03x,N%03x,T%03x)\n", arg0->rate, arg0->action, arg0->oldAction, arg0->nextAction, arg0->throwAction);
}

void chrPrintAttack(Chr *arg0, s32 unused) {
    dbgPrintf("ATK(%03x,%03x) FLAG%d\n", arg0->attack, arg0->unk234, arg0->attackActive);
    dbgPrintf("CNT%03x TIME%03x DELAY%03x END%03x\n", arg0->attackTime, arg0->attackEnd, arg0->attackDelay, arg0->attackAfter);
    dbgPrintf("DIR%03x POW%03x ANG%03x DMG%03x\n", arg0->attackDir, arg0->attackPower, arg0->attackAngle, arg0->attackStun);
    dbgPrintf("REV%03x,%03x\n", arg0->reversalDelay, arg0->reversalTime);
}

void chrPrintTimers(Chr *arg0, s32 unused) {
    dbgPrintf("GURD%03x DOWN%03x DMG%03x UKEMI%03x CAN%03x\n", arg0->guardTime, arg0->downTime, arg0->damageTime, arg0->ukemiTime, arg0->cancelTime);
    dbgPrintf("GET%03x LEV%03x THROW%03x ETC%03x ACT%03x\n", arg0->getTime, arg0->leverTime, arg0->throwTime, arg0->etcTime, arg0->actionTime);
}

/* Names of the bits in the flag words at 0x120-0x134, lowest bit first. */
static char *afNames[64] = {
    "STAND", "FORWARD", "BACK", "DASH", "SIT", "FUSE", "UKEMI", "KIRI",
    "SPMDMG", "SLANT", "QUICK", "FLOAT", "JUMP", "FALL", "SMALL", "DAMAGE",
    "DOWNU", "DOWNO", "GETUP", "TURN", "TDOWN", "CANTACT", "ESCAPE", "BDEF",
    "BEAST", "UKI", "BUTT", "NDOWN", "DEF", "TFAIL", "THROW", "ATTACK",
};

static char *pfNames[64] = {
    "DEFOK", "BDEFOK", "BGUARD", "HIT", "REVERSAL", "GHIT", "COMBO", "FLOAT",
    "FALL", "ENEDMG", "DIRNOGRD", "ENEDWN", "ENEATK", "BDEF", "THROWOK", "BTNOMOVE",
    "NECKTURN", "ABSTURN", "AIR", "RINGOUT", "TURN", "ZOMBIE", "BACK", "BODY",
    "M_KABE", "GUARD", "DAMAGE", "ABSTURNR", "NORMAL", "DMG", "DEF", "OUT",
};

static char *nfNames[64] = {
    "KAMAE", "DISP", "TDMG", "3", "LEVERDIR", "GETUP", "HITEFT", "BREEFT",
    "HYPER", "9", "10", "JUMP", "FALL", "JSPD", "14", "MOVE",
    "ATTACK", "BUTTON", "COMBO", "19", "KABEHIT", "BODYTOUCH", "AGUARD", "DAMAGE",
    "GUARD", "AUTODIR", "ENEAUTO", "NJPTURN", "RINGOUT", "KABE", "TDOWN", "LEVER",
};

static char *kfNames[64] = {
    "REPLAY", "BDRIVE", "2", "POW_W", "POW_M", "POW_S", "LOW", "MIDDLE",
    "HIGH", "PUNCH", "KICK", "THROW", "OIUCHI", "SPECIAL", "NOGUARD", "TDOWN",
    "COUNTER", "BREAK", "COMBO", "DOWN", "YORO", "BUTT", "UKI", "FURI",
    "KORO", "REACH_L", "TATA", "HENSIN", "BEAST", "FREEZE", "CANCEL", "ATKCAN",
};

static char *dfNames[64] = {
    "F", "B", "R", "L", "W", "M", "S", "SPECIAL",
    "DOWN", "YORO", "BUTT", "UKI", "FURI", "KORO", "TATA", "NODIS",
    "A_LOW", "A_MIDDLE", "A_HIGH", "BREAK", "NBREAK", "OIUCHI", "TESCAPE", "MEKURI",
    "24", "25", "26", "COUNTER", "HITCNT", "HITCNT2", "OFFSET", "SPMDMG",
};

static char *efNames[64] = {
    "KABE", "KABEN", "KABEC", "ESCAPE", "COMNUKE", "RESCAPE", "HOKAN", "WARPHIP",
    "EASYCMD", "DISP", "BKOUT", "ATK", "SPOSE", "LEVERREV", "ATKCAN", "OFFBEAST",
    "HOPUP", "WARP", "FIX", "TAKEON", "RINGOUT", "TFAIL", "THROW", "TDOWN",
    "COMBO0", "COMBO1", "TESCAPE", "TIGER", "FLAG0", "FLAG1", "FLAG2", "FLAG3",
};

s32 chrGetAttackFlagName(s32 arg0) {
    return (s32)kfNames[arg0];
}

void chrPrintFlags(Chr *arg0, s32 arg1) {
    s32 i;
    u32 bits;
    switch (arg1) {
    case 0:
        dbgPrintf("AF");
        bits = arg0->actionFlags;
        for (i = 0; i < 0x20; i++) {
            if (bits & 1) dbgPrintf(" %s", afNames[i]);
            bits >>= 1;
        }
        dbgPrintf("\n");
        break;
    case 1:
        dbgPrintf("PF");
        bits = arg0->stateFlags;
        for (i = 0; i < 0x20; i++) {
            if (bits & 1) dbgPrintf(" %s", pfNames[i]);
            bits >>= 1;
        }
        dbgPrintf("\n");
        break;
    case 2:
        dbgPrintf("NF");
        bits = arg0->moveSetFlags;
        for (i = 0; i < 0x20; i++) {
            if (bits & 1) dbgPrintf(" %s", nfNames[i]);
            bits >>= 1;
        }
        dbgPrintf("\n");
        break;
    case 3:
        dbgPrintf("KF");
        bits = arg0->attackFlags;
        for (i = 0; i < 0x20; i++) {
            if (bits & 1) dbgPrintf(" %s", kfNames[i]);
            bits >>= 1;
        }
        dbgPrintf("\n");
        break;
    case 4:
        dbgPrintf("DF");
        bits = arg0->damageFlags;
        for (i = 0; i < 0x20; i++) {
            if (bits & 1) dbgPrintf(" %s", dfNames[i]);
            bits >>= 1;
        }
        dbgPrintf("\n");
        break;
    case 5:
        dbgPrintf("EF");
        bits = arg0->effectFlags;
        for (i = 0; i < 0x20; i++) {
            if (bits & 1) dbgPrintf(" %s", efNames[i]);
            bits >>= 1;
        }
        dbgPrintf("\n");
        break;
    }
}

/* One hit of the combo shown by chrPrintCombo; times are in frames. */
typedef struct ComboHit8001D684 {
    s16 start;
    s16 active;
    s16 recover;
    s16 stun;
    s16 total;
    s16 power;
} ComboHit8001D684;


typedef Anim8001BE98 Anim8001D684;

/* Number of the last frame when a stretch has n frames. */

/* Tenths of the damage left after n linked hits, at least one. */
#define DAMAGE_SCALE(n) (10 - ((n) >= 9 ? 9 : (n)))


static inline void printHitFlags(u32 flags) {
    if (flags & 0x40) {
        dbgPrintf("L");
    }
    if (flags & 0x80) {
        dbgPrintf("M");
    }
    if (flags & 0x100) {
        dbgPrintf("H");
    }
    if (flags & 0x20000) {
        dbgPrintf("G");
    }
    if (flags & 0x10000) {
        if (flags & 0x80000) {
            dbgPrintf("#1D");
        }
        if (flags & 0x100000) {
            dbgPrintf("#1Y");
        }
        if (flags & 0x200000) {
            dbgPrintf("#1B");
        }
        if (flags & 0x400000) {
            dbgPrintf("#1U");
        }
        if (flags & 0x800000) {
            dbgPrintf("#1F");
        }
        if (flags & 0x1000000) {
            dbgPrintf("#1K");
        }
        if (flags & 0x4000000) {
            dbgPrintf("#1T");
        }
    } else {
        if (flags & 0x80000) {
            dbgPrintf("#6D");
        }
        if (flags & 0x100000) {
            dbgPrintf("#6Y");
        }
        if (flags & 0x200000) {
            dbgPrintf("#6B");
        }
        if (flags & 0x400000) {
            dbgPrintf("#6U");
        }
        if (flags & 0x800000) {
            dbgPrintf("#6F");
        }
        if (flags & 0x1000000) {
            dbgPrintf("#6K");
        }
        if (flags & 0x4000000) {
            dbgPrintf("#6T");
        }
    }
    if (flags & 0x80000000) {
        dbgPrintf("#7C");
    }
}

/* Number of the last recorded hit and the frames since it. */
typedef struct ComboCount {
    s16 last;
    s16 wait;
} ComboCount;

/* Prints the frames and the damage of one hit. */
static inline void printComboHit(ComboHit8001D684 *hit, s16 *page, int i, int *streak, int stun, int *a, int *power) {
    int b;
    int length; /* frames of the previous hit from its active part on */

    if (!(*page & 1)) {
        *a = hit->power;
        b = hit->stun;
        if (b == *a) {
            dbgPrintf("(%2d.#4%2d#3.#1%2d#3)#4%2d#3    ", hit->start, hit->active, hit->recover, b);
        } else {
            dbgPrintf("(%2d.#4%2d#3.#1%2d#3)#4%2d#3(%2d)", hit->start, hit->active, hit->recover, *a, b);
        }
    } else {
        dbgPrintf("(%2d.#4%2d#3.#2%2d#3)", hit->start, hit->active, hit->total);
        if (i != 0 && (length = hit[-1].active + hit[-1].total) - 1 + hit->start < stun) {
            (*streak)++;
            if (hit->stun != 0) {
                b = hit->stun * DAMAGE_SCALE(*streak) / 10;
                if (b == 0) {
                    b = 1;
                }
                *a = hit->power * DAMAGE_SCALE(*streak) / 10;
                if (*a == 0) {
                    *a = 1;
                }
            } else {
                b = *a = 0;
            }
            if (b == *a) {
                dbgPrintf("#6%2d    ", b);
            } else {
                dbgPrintf("#6%2d#3(%2d)", *a, b);
            }
        } else if (i != 0 && hit[-1].active > 1 && hit[-1].total + hit->start < stun) {
            (*streak)++;
            b = hit->stun * DAMAGE_SCALE(*streak) / 10;
            if (b == 0) {
                b = 1;
            }
            *a = hit->power * DAMAGE_SCALE(*streak) / 10;
            if (*a == 0) {
                *a = 1;
            }
            if (b == *a) {
                dbgPrintf("#1%2d    ", b);
            } else {
                dbgPrintf("#1%2d#3(%2d)", *a, b);
            }
        } else {
            *a = hit->power;
            b = hit->stun;
            *streak = 0;
            if (b == *a) {
                dbgPrintf("#4%2d    ", b);
            } else {
                dbgPrintf("#4%2d#3(%2d)", *a, b);
            }
        }
    }
    *power = b;
}

static ComboHit8001D684 comboHits[2][11];
static u32 comboFlags[2][11];

void chrPrintCombo(Chr *chr, s32 unused) {
    static s16 comboPage[2];
    static s16 comboMode[2];
    static ComboCount comboCount[2];
    int i, streak, sum;
    int n;
    s32 start, active;
    s16 state;
    int id = chr->index;
    s16 *mode;
    int power, stun, damage;
    s32 w, h;

    if (chr->model != NULL && (Anim8001D684 *) chr->motion != NULL && ((Anim8001D684 *) chr->motion)->end != NULL) {
        if (pauseState[0] != 0 && (padStates[id].pressed & 0x800)) {
            comboPage[id]++;
        }
        if (pauseState[0] == 0) {
            comboCount[id].wait++;
        }
        mode = &comboMode[id];
        state = *mode;
        if (state >= 0 && ((chr->attackAfter == -1 && (chr->attackDelay != 0 || chr->attackEnd != 0)) || chr->attackAfter == 0)) {
            if (state == 0) {
                comboCount[id].last = 0;
                n = 0;
            } else if (comboCount[id].last < 10) {
                n = ++comboCount[id].last;
            } else {
                n = comboCount[id].last;
            }
            start = comboHits[id][n].start = chr->attackDelay / 256;
            active = comboHits[id][n].active = chr->attackEnd / 256 - start;
            if (state == 2) {
                comboHits[id][n].total = comboHits[id][n].recover =
                    timeToFrame(((Anim8001D684 *) chr->motion)->end->time) - timeToFrame(((Anim8001D684 *) chr->motion)->time) - start - active;
                comboHits[id][n - 1].total = comboHits[id][n - 1].recover -= active + (comboHits[id][n].recover + start);
            } else {
                comboHits[id][n].total = comboHits[id][n].recover = timeToFrame(((Anim8001D684 *) chr->motion)->end->time) - start - active;
                if (n != 0) {
                    comboHits[id][n - 1].total = comboCount[id].wait - comboHits[id][n - 1].start - comboHits[id][n - 1].active;
                }
            }
            comboCount[id].wait = 0;
            comboHits[id][n].power = (s16)chr->attackPower;
            comboHits[id][n].stun = (s16)chr->attackStun;
            comboFlags[id][n] = chr->attackFlags;
        }
        dbgPrintf("  H  J  K Pw(  ) NG(BG) DM CT\n");
        sum = 0;
        stun = 0;
        streak = 0;
        for (i = 0; i <= comboCount[id].last; i++) {
            printComboHit(&comboHits[id][i], &comboPage[id], i, &streak, stun, &damage, &power);
            sum += damage;
            w = comboHits[id][i].stun / 2 + 5;
            h = comboHits[id][i].stun * 4 / 4 + 9;
            if (w < 10) {
                w = 10;
            }
            if (w > 24) {
                w = 24;
            }
            if (h < 13) {
                h = 13;
            }
            if (h > 120) {
                h = 120;
            }
            dbgPrintf(" %2d(%2d)", w, h);
            if (!(comboPage[id] & 1)) {
                power = comboHits[id][i].stun;
            }
            w = power * 128 / 128 + 6;
            if (w < 16) {
                w = 16;
            }
            stun = w;
            dbgPrintf(" %2d", w);
            w = power * 153 / 128 + 6;
            if (w < 16) {
                w = 16;
            }
            dbgPrintf(" %2d", w);
            dbgPrintf(" ");
            printHitFlags(comboFlags[id][i]);
            dbgPrintf("\n");
        }
        dbgPrintf("         %3d\n", sum);
        if (!(chr->actionFlags & 0x80000000)) {
            *mode = 0;
        } else if (chr->attackDelay == 0 && chr->attackEnd == 0) {
            if (chr->attackAfter == -1) {
                *mode = 2;
            } else {
                *mode = 1;
            }
        } else {
            *mode = -1;
        }
    }
}

void chrUpdateLookTarget(Chr *p) {
    u8 *q;
    HSD_JObj *jobj = NULL;

    q = (u8 *) p->enemy;
    if (q != 0) {
        q = *(u8 **)(q + 0x108);
        if (q != 0) {
            jobj = ((Model *) q)->joints[6].jobj;
        }
    }
    p->model->bones[97].target = jobj;
    p->model->bones[100].target = jobj;
    if (p->stateFlags & 0x10000) {
        ModelJoint *joints = p->model->joints;
        joints[6].flags |= 1;
        p->model->bones[6].target = jobj;
        return;
    }
    {
        ModelJoint *joints = p->model->joints;
        joints[6].flags &= ~1;
    }
}

s32 chrTakeCommand(Chr *p) {
    s16 t;
    if (p->spAtkFlags & 0x100000) {
        p->effectFlags |= 0x100;
    }
    if ((p->stateFlags & 0x800) && (p->spAtkFlags & 0x10)) {
        t = p->spAtkPriority; p->spAtkPriority = -1; chrClearSpAtk(p); cmdClear(p); return t + 0x90;
    }
    if (p->actionFlags & 0x800) {
        if (p->spAtkFlags & 4) {
            t = p->spAtkPriority; p->spAtkPriority = -1; chrClearSpAtk(p); cmdClear(p); return t + 0x90;
        }
        if (p->spAtkFlags & 8) {
            t = p->spAtkPriority; p->spAtkPriority = -1; chrClearSpAtk(p); cmdClear(p); return t + 0x90;
        }
    } else if (p->actionFlags & 0x10) {
        if (p->spAtkFlags & 2) {
            t = p->spAtkPriority; p->spAtkPriority = -1; chrClearSpAtk(p); cmdClear(p); return t + 0x90;
        }
    } else if (p->spAtkFlags & 1) {
        t = p->spAtkPriority; p->spAtkPriority = -1; chrClearSpAtk(p); cmdClear(p); return t + 0x90;
    }
    p->effectFlags &= ~0x100;
    return -1;
}

#pragma push
#pragma inline_depth(0)
s32 chrStartHyper(Chr *arg0, int arg1) {
    Chr *q;
    if (arg0->chrState & 0x10) {
        return 0;
    }
    if (gameWork.debugOn != 0 && (*(s32 *)((u8 *)optionData + 0x54) & 0x800)) {
        return 0;
    }
    if (gameWork.debugOn != 0 && (*(s32 *)((u8 *)optionData + 0x54) & 0x1000)) {
        return 0;
    }
    q = arg0->enemy;
    if (q->moveSetFlags & 0x100) {
        return 0;
    }
    if (q->moveSetFlags & 0x810001) {
        return 0;
    }
    if (q->throwFlags & 0x8000) {
        return 0;
    }
    if (arg0->effectFlags & 0x800000) {
        return 0;
    }
    if (arg0->moveSetFlags & 0x10000) {
        return 0;
    }
    if (arg1 == 0) {
        if (!(arg0->padRecent & 0x2000)) {
            if (!(arg0->padHeld & 0x200) || !(arg0->padRecent & 0x40) || !(arg0->padHeld & 0x30)) {
                return 0;
            }
        }
        if (arg0->formFlags & 8) {
            return 0;
        }
    }
    chrRumble(arg0, 0, 0x3C);
    gaugeSetMax(arg0, 0);
    arg0->formFlags = 8;
    chrPlayHyperVoice(arg0);
    return 1;
}
#pragma pop

void chrRequestForm(Chr *self, int arg) {
    u16 h;
    u32 f;
    switch (arg) {
    case -1:
        if (self->beast == 0x3BFF) {
            chrStartHyper(self, 1);
        } else {
            self->formFlags = 4;
        }
        break;
    case 0:
        self->formFlags = 4;
        break;
    case 1:
        self->formFlags = 2;
        break;
    case 2:
        self->formFlags = 4;
        break;
    case 3:
        self->formFlags = 8;
        break;
    case 4:
        chrRumble(self, 0, 0x3C);
        h = self->padHeld;
        if ((h & 0x200) && (h & 0x30) && !(self->formFlags & 8)) {
            chrStartHyper(self, 1);
        } else {
            self->formFlags = 4;
        }
        break;
    case 5:
        if (!(f = self->formFlags & 8)) {
            h = self->padRecent;
            if ((h & 0x200) && (h & 0x30) && !f) {
                chrStartHyper(self, 1);
            }
        }
        break;
    }
}
