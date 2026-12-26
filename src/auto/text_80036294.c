/* 0x80036294-0x80036D40. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_80022F58.h"
#include "auto/text_80036294.h"
#include "auto/text_8003B800.h"
#include "auto/text_8008DFB4.h"
#include "auto/text_800C5380.h"
#include "game/gl_shad.h"

static char lbl_8017E4F0[72] = {
    82, 69, 77, 65, 73, 78, 37, 100, 32, 84, 79, 84, 65, 76, 37, 100, 32, 82, 69, 67, 37, 100, 44,
    37, 100, 44, 37, 100, 10, 0, 0, 0, 77, 65, 88, 37, 100, 32, 68, 77, 71, 37, 100, 44, 37, 100,
    32, 76, 65, 83, 84, 37, 100, 10, 0, 0, 66, 69, 65, 83, 84, 37, 100, 44, 37, 100, 10, 0, 0, 0,
    0, 0,
};

void gaugeAdd(Chr *arg0, s32 arg1) {
    s32 cur;
    s32 v;
    s32 n;
    s32 m;
    cur = arg0->beast;
    if (cur >= 0 && (gameWork.cheatsOn == 0 || !(optionData.cheats & 0x3000))) {
        if (arg0->form / 16 == 3) {
            v = (s32)((f32)cur + (f32)arg1);
        } else {
            n = arg0->hitCount + arg0->addedHits;
            if (n > 1) {
                m = n - 1;
                if (m > 10) {
                    m = 10;
                }
                arg1 = (s32)((f32)arg1 * (1.0f + 0.125f * (f32)m));
            }
            if (arg0->damage * 100 / arg0->maxLife > 0x50) {
                v = (s32)(3.0f * (f32)arg1 + (f32)cur);
            } else {
                v = (s32)((f32)cur + (f32)arg1);
            }
            if (cur < 0x1E00 && v >= 0x1E00) {
                sndRequest(0x300, 0x12C, 0x7F00, 0);
                sysWork.msgArgs[0] = 0;
                sysWork.msgPtrs[0] = (u8 *) arg0;
                sysWork.msgPtrs[1] = (void *) modelGetMappedJointMtx(arg0->motion, arg0->model, 5);
                sysWork.msgTarget = 0;
                sysWork.msg = 0xF;
                taskSendList(0x10, 0x800, 1);
            }
            if (arg0->beast < 0x3BFF && v >= 0x3BFF) {
                sndRequest(0x300, 0x12C, 0x7F00, 0);
                sysWork.msgArgs[0] = 1;
                sysWork.msgPtrs[0] = (u8 *) arg0;
                sysWork.msgPtrs[1] = (void *) modelGetMappedJointMtx(arg0->motion, arg0->model, 5);
                sysWork.msgTarget = 0;
                sysWork.msg = 0xF;
                taskSendList(0x10, 0x800, 1);
            }
        }
        if (v > 0x3BFF) {
            v = 0x3BFF;
        }
        if (v < 0) {
            v = 0;
        }
        arg0->beast = v;
    }
}

/* gaugeAdd's counterpart for negative amounts: no scaling, stops at -1 */
static inline void drainGauge(Chr *arg0, s32 arg1) {
    s32 cur = arg0->beast;
    if (cur >= 0 && (gameWork.cheatsOn == 0 || !(optionData.cheats & 0x3000))) {
        s32 v = (s32)((f32)cur + (f32)arg1);
        if ((s32)((f32)cur + (f32)arg1) < 0) {
            v = -1;
        }
        arg0->beast = v;
    }
}

static inline s32 clampMax(s32 value, s32 max) {
    s32 result = value;
    if (value > max) {
        result = max;
    }
    return result;
}

static inline s32 hasGauge(Chr *arg0) {
    if (arg0->beast < 0) {
        return 0;
    }
    return 1;
}

s32 lifeUpdate(Chr *arg0, s32 arg1) {
    s32 ret = 0;

    if (arg0->damage >= 0 && !(arg0->moveSetFlags & 0x810000)) {
        if (arg0->beast != -2) {
            if (arg0->form / 16 != 3) {
                if (arg0->pendingBeast < 0) {
                    drainGauge(arg0, arg0->pendingBeast);
                    arg0->pendingBeast = 0;
                } else if (arg0->pendingBeast > 0) {
                    gaugeAdd(arg0, arg0->pendingBeast);
                    arg0->pendingBeast = 0;
                }
                if (!(arg0->form & 0xF0)) {
                    if (hasGauge(arg0) && !(arg0->effectFlags & 0x8000)) {
                        gaugeAdd(arg0, 1);
                    } else if (!(arg0->actionFlags & 0x8000)) {
                        arg0->beast = 0;
                    }
                }
            } else if (sysWork.sysMode != 9 || !(arg0->chrFlags & 2)) {
                if (!(arg0->actionFlags & 0x1000000)) {
                    arg0->beast = arg0->beast - 0x15;
                    if (arg0->beast < 0) {
                        arg0->beast = -2;
                    }
                }
                if (gameWork.cheatsOn != 0 && (optionData.cheats & 0x2000)) {
                    arg0->beast = arg0->beast + 0x15;
                }
            }
        }
        if (arg0->fixedDamage > arg0->shownDamage) {
            arg0->shownDamage = arg0->shownDamage + 1;
        }
        if ((arg0->chrState & 1) && !(arg0->chrState & 8)) {
            if ((arg0->form & 0xF0) && !(arg0->actionFlags & 0x10008000) && arg0->fixedDamage < arg0->damage) {
                arg0->recoverCount = arg0->recoverCount + arg0->recoverRate;
                if (arg0->recoverCount >= 0x100) {
                    arg0->damage = arg0->damage - arg0->recoverCount / 256;
                    if (arg0->fixedDamage > arg0->damage) {
                        arg0->damage = arg0->fixedDamage;
                    }
                    arg0->recoverCount = (u8)arg0->recoverCount;
                }
            }
            if (arg0->pendingDamage != 0) {
                s32 *cheatsOn = &gameWork.cheatsOn;
                if (*cheatsOn != 0 && (optionData.cheats & 0x80)) {
                    arg0->pendingDamage = (s32)(0.75f * (f32)arg0->pendingDamage);
                }
                if (*cheatsOn != 0 && (optionData.cheats & 0x40)) {
                    arg0->pendingDamage = (s32)(1.5f * (f32)arg0->pendingDamage);
                }
            }
            if (arg0->pendingDamage < 0) {
                chrRumble(arg0, 0, 5);
                arg0->damage = arg0->damage - arg0->pendingDamage;
                arg0->fixedDamage = arg0->fixedDamage - (arg0->pendingDamage * 0x3C) / 100;
                if (arg0->fixedDamage > arg0->maxLife) {
                    arg0->fixedDamage = arg0->maxLife;
                }
                if (arg0->damage > arg0->maxLife) {
                    arg0->damage = arg0->maxLife;
                }
                arg0->lastDamage = -arg0->pendingDamage;
                arg0->pendingDamage = 0;
            } else if (arg0->pendingDamage != 0) {
                s32 power = arg0->pendingDamage * 4 + 0x40;
                power = clampMax(power, 0xFF);
                chrRumble(arg0, 0, power / 10 + 10);
                arg0->damage = arg0->damage + arg0->pendingDamage;
                arg0->fixedDamage = arg0->fixedDamage + (arg0->pendingDamage * 0x3C) / 100;
                if (arg0->fixedDamage > arg0->maxLife) {
                    arg0->fixedDamage = arg0->maxLife;
                }
                arg0->lastDamage = arg0->pendingDamage;
                arg0->pendingDamage = 0;
            }
            if ((arg0->form & 0xF0) && !(arg0->stateFlags & 0x60000000) && !(arg0->actionFlags & 0x10008000)) {
                arg0->lastDamage = 0;
                arg0->pendingDamage = 0;
            }
            if (arg0->chrFlags & 2) {
                if (arg0->damage > arg0->maxLife) {
                    arg0->fixedDamage = arg0->shownDamage = arg0->damage = arg0->maxLife;
                }
                if (arg0->damage == arg0->maxLife && (arg0->stateFlags & 0x10000000)) {
                    arg0->fixedDamage = arg0->shownDamage = arg0->damage = 0;
                }
            } else if (arg0->damage > arg0->maxLife) {
                chrRumble(arg0, 0, 0x78);
                ret = 1;
                arg0->stateFlags |= 0x200000;
                arg0->chrState |= 0x10;
                arg0->damage = -1;
                arg0->fixedDamage = -1;
                arg0->shownDamage = -1;
                arg0->downTime = -1;
            }
        }
    } else {
        arg0->pendingDamage = 0;
    }
    return ret;
}

void gaugeAddMiss(Chr *arg0, s32 unused1) {
    s32 flags = arg0->effectFlags;
    if ((flags & 0x800) && !(arg0->form & 0xF0) && !(flags & 0x8000)) {
        arg0->pendingBeast += (arg0->attackPower * 0x3C) / 8;
        if (arg0->attack == 0x2D) {
            arg0->pendingBeast += 0x1E0;
        }
    }
}

void gaugeSetMax(Chr *arg0, int arg1) {
    s32 v;
    s32 add;
    s32 f;
    if (arg0->damage < 0) return;
    if (arg0->moveSetFlags & 0x810000) return;
    f = arg0->chrState;
    if (!(f & 1)) return;
    if (f & 8) return;
    v = arg0->beast;
    if (v == 0x3BFF) return;
    if (v < 0) v = 0x3BFF; else v = 0x3BFF - v;
    add = (v * 0x32) / 15359 + 0x1E;
    arg0->damage += add;
    arg0->fixedDamage += (add * 0x3C) / 100;
    if (arg0->fixedDamage > arg0->maxLife) {
        arg0->fixedDamage = arg0->maxLife;
    }
    if (arg0->damage > arg0->maxLife) {
        arg0->damage = arg0->maxLife;
    }
    arg0->beast = 0x3BFF;
}

void lifeRecover(Chr *arg0, s32 arg1) {
    if (arg0->damage >= 0 && !(arg0->moveSetFlags & 0x810000)) {
        s32 f = arg0->chrState;
        if ((f & 1) && !(f & 8)) {
            arg0->damage -= arg1;
            arg0->fixedDamage -= arg1;
            arg0->shownDamage -= arg1;
            if (arg0->damage < 0) arg0->damage = 0;
            if (arg0->fixedDamage < 0) arg0->fixedDamage = 0;
            if (arg0->shownDamage < 0) arg0->shownDamage = 0;
        }
    }
}

void lifePrint(Chr *arg0, s32 unused) {
    char *s = lbl_8017E4F0;
    dbgPrintf(s, arg0->shownDamage, arg0->damage, arg0->fixedDamage, arg0->recoverRate, arg0->recoverCount);
    s += 0x20;
    dbgPrintf(s, arg0->maxLife, arg0->pendingDamage, arg0->addedDamage, arg0->lastDamage);
    dbgPrintf(lbl_8017E4F0 + 0x38, arg0->beast, arg0->pendingBeast);
}
