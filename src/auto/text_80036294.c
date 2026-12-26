/* 0x80036294-0x80036D40. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000A300.h"
#include "auto/text_80022F58.h"
#include "auto/text_80036294.h"
#include "auto/text_8003CC08.h"
#include "auto/text_8008DFB4.h"
#include "auto/text_800C5380.h"
#include "game/gl_shad.h"

static char lbl_8017E4F0[72] = {
    82, 69, 77, 65, 73, 78, 37, 100, 32, 84, 79, 84, 65, 76, 37, 100, 32, 82, 69, 67, 37, 100, 44,
    37, 100, 44, 37, 100, 10, 0, 0, 0, 77, 65, 88, 37, 100, 32, 68, 77, 71, 37, 100, 44, 37, 100,
    32, 76, 65, 83, 84, 37, 100, 10, 0, 0, 66, 69, 65, 83, 84, 37, 100, 44, 37, 100, 10, 0, 0, 0,
    0, 0,
};

void gaugeAdd(Chr *chr, s32 amount) {
    s32 cur;
    s32 v;
    s32 n;
    s32 m;
    cur = chr->beast;
    if (cur >= 0 && (gameWork.cheatsOn == 0 || !(optionData.cheats & 0x3000))) {
        if (chr->form / 16 == 3) {
            v = (s32)((f32)cur + (f32)amount);
        } else {
            n = chr->hitCount + chr->addedHits;
            if (n > 1) {
                m = n - 1;
                if (m > 10) {
                    m = 10;
                }
                amount = (s32)((f32)amount * (1.0f + 0.125f * (f32)m));
            }
            if (chr->damage * 100 / chr->maxLife > 0x50) {
                v = (s32)(3.0f * (f32)amount + (f32)cur);
            } else {
                v = (s32)((f32)cur + (f32)amount);
            }
            if (cur < 0x1E00 && v >= 0x1E00) {
                sndRequest(0x300, 0x12C, 0x7F00, 0);
                sysWork.msgArgs[0] = 0;
                sysWork.msgPtrs[0] = (u8 *) chr;
                sysWork.msgPtrs[1] = modelGetMappedJointMtx(chr->motion, chr->model, 5);
                sysWork.msgTarget = 0;
                sysWork.msg = 0xF;
                taskSendList(0x10, 0x800, 1);
            }
            if (chr->beast < 0x3BFF && v >= 0x3BFF) {
                sndRequest(0x300, 0x12C, 0x7F00, 0);
                sysWork.msgArgs[0] = 1;
                sysWork.msgPtrs[0] = (u8 *) chr;
                sysWork.msgPtrs[1] = modelGetMappedJointMtx(chr->motion, chr->model, 5);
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
        chr->beast = v;
    }
}

/* gaugeAdd's counterpart for negative amounts: no scaling, stops at -1 */
static inline void drainGauge(Chr *chr, s32 amount) {
    s32 cur = chr->beast;
    if (cur >= 0 && (gameWork.cheatsOn == 0 || !(optionData.cheats & 0x3000))) {
        s32 v = (s32)((f32)cur + (f32)amount);
        if ((s32)((f32)cur + (f32)amount) < 0) {
            v = -1;
        }
        chr->beast = v;
    }
}

static inline s32 clampMax(s32 value, s32 max) {
    s32 result = value;
    if (value > max) {
        result = max;
    }
    return result;
}

static inline s32 hasGauge(Chr *chr) {
    if (chr->beast < 0) {
        return 0;
    }
    return 1;
}

s32 lifeUpdate(Chr *chr, s32 unused1) {
    s32 ret = 0;

    if (chr->damage >= 0 && !(chr->moveSetFlags & 0x810000)) {
        if (chr->beast != -2) {
            if (chr->form / 16 != 3) {
                if (chr->pendingBeast < 0) {
                    drainGauge(chr, chr->pendingBeast);
                    chr->pendingBeast = 0;
                } else if (chr->pendingBeast > 0) {
                    gaugeAdd(chr, chr->pendingBeast);
                    chr->pendingBeast = 0;
                }
                if (!(chr->form & 0xF0)) {
                    if (hasGauge(chr) && !(chr->effectFlags & 0x8000)) {
                        gaugeAdd(chr, 1);
                    } else if (!(chr->actionFlags & 0x8000)) {
                        chr->beast = 0;
                    }
                }
            } else if (sysWork.sysMode != 9 || !(chr->chrFlags & 2)) {
                if (!(chr->actionFlags & 0x1000000)) {
                    chr->beast = chr->beast - 0x15;
                    if (chr->beast < 0) {
                        chr->beast = -2;
                    }
                }
                if (gameWork.cheatsOn != 0 && (optionData.cheats & 0x2000)) {
                    chr->beast = chr->beast + 0x15;
                }
            }
        }
        if (chr->fixedDamage > chr->shownDamage) {
            chr->shownDamage = chr->shownDamage + 1;
        }
        if ((chr->chrState & 1) && !(chr->chrState & 8)) {
            if ((chr->form & 0xF0) && !(chr->actionFlags & 0x10008000) && chr->fixedDamage < chr->damage) {
                chr->recoverCount = chr->recoverCount + chr->recoverRate;
                if (chr->recoverCount >= 0x100) {
                    chr->damage = chr->damage - chr->recoverCount / 256;
                    if (chr->fixedDamage > chr->damage) {
                        chr->damage = chr->fixedDamage;
                    }
                    chr->recoverCount = (u8)chr->recoverCount;
                }
            }
            if (chr->pendingDamage != 0) {
                s32 *cheatsOn = &gameWork.cheatsOn;
                if (*cheatsOn != 0 && (optionData.cheats & 0x80)) {
                    chr->pendingDamage = (s32)(0.75f * (f32)chr->pendingDamage);
                }
                if (*cheatsOn != 0 && (optionData.cheats & 0x40)) {
                    chr->pendingDamage = (s32)(1.5f * (f32)chr->pendingDamage);
                }
            }
            if (chr->pendingDamage < 0) {
                chrRumble(chr, 0, 5);
                chr->damage = chr->damage - chr->pendingDamage;
                chr->fixedDamage = chr->fixedDamage - (chr->pendingDamage * 0x3C) / 100;
                if (chr->fixedDamage > chr->maxLife) {
                    chr->fixedDamage = chr->maxLife;
                }
                if (chr->damage > chr->maxLife) {
                    chr->damage = chr->maxLife;
                }
                chr->lastDamage = -chr->pendingDamage;
                chr->pendingDamage = 0;
            } else if (chr->pendingDamage != 0) {
                s32 power = chr->pendingDamage * 4 + 0x40;
                power = clampMax(power, 0xFF);
                chrRumble(chr, 0, power / 10 + 10);
                chr->damage = chr->damage + chr->pendingDamage;
                chr->fixedDamage = chr->fixedDamage + (chr->pendingDamage * 0x3C) / 100;
                if (chr->fixedDamage > chr->maxLife) {
                    chr->fixedDamage = chr->maxLife;
                }
                chr->lastDamage = chr->pendingDamage;
                chr->pendingDamage = 0;
            }
            if ((chr->form & 0xF0) && !(chr->stateFlags & 0x60000000) && !(chr->actionFlags & 0x10008000)) {
                chr->lastDamage = 0;
                chr->pendingDamage = 0;
            }
            if (chr->chrFlags & 2) {
                if (chr->damage > chr->maxLife) {
                    chr->fixedDamage = chr->shownDamage = chr->damage = chr->maxLife;
                }
                if (chr->damage == chr->maxLife && (chr->stateFlags & 0x10000000)) {
                    chr->fixedDamage = chr->shownDamage = chr->damage = 0;
                }
            } else if (chr->damage > chr->maxLife) {
                chrRumble(chr, 0, 0x78);
                ret = 1;
                chr->stateFlags |= 0x200000;
                chr->chrState |= 0x10;
                chr->damage = -1;
                chr->fixedDamage = -1;
                chr->shownDamage = -1;
                chr->downTime = -1;
            }
        }
    } else {
        chr->pendingDamage = 0;
    }
    return ret;
}

void gaugeAddMiss(Chr *chr, s32 unused1) {
    s32 flags = chr->effectFlags;
    if ((flags & 0x800) && !(chr->form & 0xF0) && !(flags & 0x8000)) {
        chr->pendingBeast += (chr->attackPower * 0x3C) / 8;
        if (chr->attack == 0x2D) {
            chr->pendingBeast += 0x1E0;
        }
    }
}

void gaugeSetMax(Chr *chr, int unused1) {
    s32 v;
    s32 add;
    s32 f;
    if (chr->damage < 0) return;
    if (chr->moveSetFlags & 0x810000) return;
    f = chr->chrState;
    if (!(f & 1)) return;
    if (f & 8) return;
    v = chr->beast;
    if (v == 0x3BFF) return;
    if (v < 0) v = 0x3BFF; else v = 0x3BFF - v;
    add = (v * 0x32) / 15359 + 0x1E;
    chr->damage += add;
    chr->fixedDamage += (add * 0x3C) / 100;
    if (chr->fixedDamage > chr->maxLife) {
        chr->fixedDamage = chr->maxLife;
    }
    if (chr->damage > chr->maxLife) {
        chr->damage = chr->maxLife;
    }
    chr->beast = 0x3BFF;
}

void lifeRecover(Chr *chr, s32 amount) {
    if (chr->damage >= 0 && !(chr->moveSetFlags & 0x810000)) {
        s32 f = chr->chrState;
        if ((f & 1) && !(f & 8)) {
            chr->damage -= amount;
            chr->fixedDamage -= amount;
            chr->shownDamage -= amount;
            if (chr->damage < 0) chr->damage = 0;
            if (chr->fixedDamage < 0) chr->fixedDamage = 0;
            if (chr->shownDamage < 0) chr->shownDamage = 0;
        }
    }
}

void lifePrint(Chr *chr, s32 unused) {
    char *s = lbl_8017E4F0;
    dbgPrintf(s, chr->shownDamage, chr->damage, chr->fixedDamage, chr->recoverRate, chr->recoverCount);
    s += 0x20;
    dbgPrintf(s, chr->maxLife, chr->pendingDamage, chr->addedDamage, chr->lastDamage);
    dbgPrintf(lbl_8017E4F0 + 0x38, chr->beast, chr->pendingBeast);
}
