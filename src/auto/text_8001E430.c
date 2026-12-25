/* 0x8001E430-0x80022F58. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_80010120.h"
#include "auto/text_80013F24.h"
#include "auto/text_80016DE4.h"
#include "auto/text_8001BE98.h"
#include "auto/text_8001E430.h"
#include "auto/text_80022F58.h"
#include "auto/text_80026218.h"
#include "auto/text_8002A980.h"
#include "auto/text_800315DC.h"
#include "auto/text_80036D40.h"
#include "auto/text_800393D8.h"
#include "auto/text_8003AA6C.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003DD68.h"
#include "auto/text_80046AE8.h"
#include "auto/text_8005A7A4.h"
#include "auto/text_8006BEF8.h"
#include "auto/text_8008DFB4.h"
#include "sysdolphin/baselib/random.h"
#include "string.h"

extern s32 chrNextAction;
extern s32 chrNextCommand;
extern s32 cmdDirHeld;
extern s32 cmdDirRepeat;
extern s32 cmdRecent;

void chrSetForm(Chr *self, s32 arg1) {
    ChrForm *form;
    Model *oldModel;
    ArObj *oldMotion;
    s32 sel;
    ColSet *a;
    sel = 0;
    oldModel = self->model;
    oldMotion = self->motion;
    if (arg1 >= 0) {
        self->form = arg1;
    } else {
        u32 t = self->form & 0xF0;
        if (t != 0) {
            self->form = t | 1;
            self->formFlags = 4;
        } else {
            self->form = t;
            self->formFlags = 1;
        }
    }
    if (!(self->moveSetFlags & 0x810001)) {
        if (gameWork.debugOn != 0 && (*(u32 *)((u8 *)optionData + 0x54) & 0x1000) && gameWork.phase != 6) {
            self->beast = 0x3BFF;
            self->formFlags = 4;
            self->form = 0x11;
        }
        if (gameWork.debugOn != 0 && (*(u32 *)((u8 *)optionData + 0x54) & 0x2000) && gameWork.phase != 6) {
            self->beast = 0x3BFF;
            self->formFlags = 8;
            self->form = 0x11;
        }
    }
    if (self->form & 0xF0) {
        if (self->formFlags & 1) {
            chrRequestForm(self, 0);
        }
    } else if (!(self->formFlags & 1)) {
        self->formFlags = 1;
    }
    if (self->formFlags & 1) {
        form = &self->forms[0];
        sel = 0;
    }
    if (self->formFlags & 2) {
        form = &self->forms[1];
        sel = 0x10;
    }
    if (self->formFlags & 4) {
        form = &self->forms[2];
        sel = 0x20;
    }
    if (self->formFlags & 8) {
        form = &self->forms[3];
        sel = 0x30;
    }
    self->form = (self->form & 0xF) | sel;
    self->curForm = form;
    self->formFlags = (self->formFlags & 0xF) | form->flags;
    self->recoverRate = 0x100 / form->recovery + 1;
    self->weight = form->weight;
    self->motionRate = form->motionRate;
    self->attackScale = form->attackScale;
    self->damageScale = form->damageScale;
    if (gameWork.debugOn != 0 && (*(u32 *)((u8 *)optionData + 0x54) & 0x80)) {
        self->motionRate = (s32)(1.5 * form->motionRate);
    }
    if (gameWork.debugOn != 0 && (*(u32 *)((u8 *)optionData + 0x54) & 0x40) && self->motionRate > 1) {
        self->motionRate = (s32)(0.75 * form->motionRate);
    }
    if (!(self->form & 0xF)) {
        form = &self->forms[0];
    }
    if (form->model == NULL) {
        form = &self->forms[1];
    }
    if ((a = self->hitSetB) != NULL) {
        colSetEnable(a, 0);
    }
    a = self->bodySet;
    if (a != NULL) {
        colSetEnable(a, 0);
    }
    self->model = form->model;
    self->hitSetB = form->hitSetB;
    self->bodySet = form->bodySet;
    self->motion = form->motion;
    *(ChrForm **)(*(u8 **)(self->script + 0x18) + 0x28) = self->curForm;
    *(Model **)(*(u8 **)(self->script + 0x18) + 0x24) = form->model;
    *(ArObj **)(*(u8 **)(self->script + 0x18) + 0x20) = form->motion;
    a = self->hitSetB;
    if (a != NULL) {
        colSetEnable(a, 1);
    }
    a = self->bodySet;
    if (a != NULL) {
        colSetEnable(a, 1);
    }
    if (oldModel != NULL) {
        modelCopyPose(self->model, oldModel, 4);
        motCopy((u32) self->motion, (s32) oldMotion, 4, 8, 0x15);
    }
}

void chrEndBeast(Chr *p, s32 a, s32 b) {
    u32 f20;
    if (a < 0) {
        p->formFlags = 1;
        chrSetForm(p, 0);
        if (p->beast < 0x1E00) {
            p->beast = 0x1E00;
        }
    } else {
        p->effectFlags &= 0xFFFF7FFF;
        f20 = p->form;
        if ((f20 & 0xF0) && ((a & 0x10) || ((gameWork.debugOn == 0 || !(*(u32 *)((u8 *)optionData + 0x54) & 0x1000) || (p->moveSetFlags & 0x810001)) && (((s32)f20 / 16 != 3) || ((p->moveSetFlags & 0x810001) && !(p->actionFlags & 0x80000000)))))) {
            if (!(a & 2) && (f20 & 0xF)) {
                if (b == 0) {
                    sndRequest(0x300, 0x12A, 0x7F00, 0);
                } else {
                    sndRequest(0x300, 0x12B, 0x7F00, 0);
                }
            }
            if (!(a & 1) && (p->form & 0xF)) {
                fxSendBeastEnd(p, 0);
            }
            p->fixedDamage = p->damage;
            if (!(a & 4)) {
                p->beast = 0;
            }
            if (!(a & 0x20) && (p->formFlags & 0x200000)) {
                fn_8001C1B8(p, -0x20, 0);
            }
            p->formFlags = 1;
            p->pendingBeast = 0;
            chrSetForm(p, 0);
            cmdClear(p);
            chrClearSpAtk(p);
            chrClearThrow(p);
            chrClearJpAtk(p);
        }
    }
}

s32 chrCanAutoGuard(Chr *arg0) {
    s32 r;
    Chr *p;
    s32 v;
    if (arg0->stateFlags & 0x02000000) {
        return -1;
    }
    if (!(arg0->actionFlags & 0x400000) && ((arg0->actionFlags & 0x10000000) || (arg0->stateFlags & 0x40000000))) {
        return -1;
    }
    chrAutoGuardCount++;
    r = inputCheckGuard(arg0, 0);
    if (r != 0) {
        p = arg0->enemy;
        if ((p->actionFlags & 0x80000000) &&
            (v = p->attackDelay) >= 0 &&
            v < dbgOptions[0x31] * p->rate &&
            p->attackAfter <= 0 &&
            (arg0->enemyDist < 35.0 || (p->attackFlags & 0x02000000))) {
            if (!(arg0->actionFlags & 0x400000) && r != 2) {
                inputResetGuard(arg0);
                return -1;
            }
            if (p->attackPower == 0) {
                return -1;
            }
            return 0;
        }
        inputResetGuard(arg0);
    }
    return -1;
}

void chrUpdateGuardFlags(Chr *arg0) {
    if (gameWork.debugOn != 0) {
        if (*(u32 *)((u8 *)optionData + 0x54) & 0x100) return;
    }
    if (!(arg0->padHeld & 0x400)) return;
    if (arg0->moveSetFlags & 0x01000000) return;
    if (!(arg0->stateFlags & 0x1000)) return;
    if (arg0->stateFlags & 0x400) return;
    if (arg0->padHeld & 0x80) {
        if ((arg0->chrFlags & 1) || (cmdDirHeld & 2)) {
            arg0->stateFlags |= 2;
        }
        arg0->stateFlags |= 1;
        return;
    }
    if (!(cmdDirHeld & 1)) {
        arg0->stateFlags |= 1;
    }
}

s32 chrChooseGuard(Chr *arg0) {
    s32 v;
    Chr *p;
    s32 *q;
    s32 r;
    chrUpdateGuardFlags(arg0);
    v = chrCanAutoGuard(arg0);
    if (v == 0) {
        arg0->effectFlags &= ~0x20;
        arg0->guardCount = 0;
        if (arg0->enemy->effectFlags & 0x800) {
            arg0->guardCount = arg0->guardCount + 1;
        }
        q = (s32 *)&arg0->enemy->attackActive;
        if (*q >= 0) {
            *q = -1;
        }
        p = arg0->enemy;
        if (p->attackDir != 0) {
            arg0->effectFlags |= 8;
        } else {
            r = p->attackAngle;
            if (__abs(r) <= 0x2AAA || __abs(r) >= 0x5555) {
                arg0->effectFlags &= ~8;
            }
        }
        if (arg0->actionFlags & 0x800) {
            if (!arg0->accelY) {
                arg0->accelY = -0.048828125f;
            }
            v = 0x25;
        } else {
            v = 0x24;
        }
        if (!(arg0->form & 0xF) && arg0->action != v) {
            arg0->pendingBeast += 0x168;
        }
    }
    return v;
}

s32 chrChooseThrow(Chr *p, s32 arg1) {
    if (p->effectFlags & 0x400000) {
        p->effectFlags &= ~0x400000;
        p->effectFlags &= ~0x81000;
        p->stateFlags &= ~0x2000004;
        chrNextCommand = p->throwPriority;
        p->throwPriority = -1;
        p->throwIndex = -1;
        chrClearSpAtk(p);
        cmdClear(p);
        return chrNextCommand + 0x2090;
    }
    if (p->effectFlags & 0x800000) {
        p->leverTime = 0;
        p->throwTime = 0;
        p->effectFlags &= ~0x800000;
        p->effectFlags &= ~0x81000;
        if (p->effectFlags & 0x8000) {
            chrEndBeast(p, 0, 0);
        } else {
            chrClearSpAtk(p);
            cmdClear(p);
        }
        fn_8001C1B8(p, -10, 0);
        return p->caughtBy + 0x10E0;
    }
    if (p->actionFlags & 0x40000000) {
        if (p->effectFlags & 0x4000000) {
            p->effectFlags &= ~0x4000000;
            p->cancelTime = p->rate * 0x26;
            chrClearSpAtk(p);
            chrClearThrow(p);
            chrClearJpAtk(p);
            return 0x7F;
        }
        if (p->effectFlags & 0x80000) {
            p->effectFlags &= ~0x80000;
            chrNextAction = p->throwAction;
            return chrNextAction;
        }
        if (!(p->enemy->actionFlags & 0x100000) && (p->stateFlags & 0x4000000)) {
            return -2;
        }
        p->stateFlags &= ~0x4000000;
        return p->action;
    }
    if (p->actionFlags & 0x100000) {
        if (p->throwTime != 0) {
            p->throwTime -= 0x100;
            if (p->throwTime < 0) {
                p->throwTime = 0;
            }
        }
        if (p->effectFlags & 0x4000000) {
            p->effectFlags &= ~0x4000000;
            p->cancelTime = p->rate * 0x26;
            chrClearSpAtk(p);
            chrClearThrow(p);
            chrClearJpAtk(p);
            return 0x7E;
        }
        if (p->effectFlags & 0x80000) {
            p->effectFlags &= ~0x80000;
            chrNextAction = p->throwAction;
            return chrNextAction;
        }
        if (p->stateFlags & 0x4000000) {
            if (!(p->damageFlags & 0x80000)) {
                p->stateFlags &= ~0x4000000;
            } else {
                p->actionFlags &= ~0x100000;
                return -2;
            }
        }
        return p->action;
    }
    if (p->formFlags & 0x1000000) {
        if (p->stateFlags & 0x4000000) {
            if (!(p->damageFlags & 0x80000)) {
                p->stateFlags &= ~0x4000000;
            } else {
                return -2;
            }
        }
    }
    return -2;
}

s32 chrChooseDamage(Chr *arg0, s32 arg1) {
    if (!(arg0->stateFlags & 0x4000000)) {
        return -2;
    }
    arg0->stateFlags &= ~0x4000000;
    arg0->effectFlags &= 0xFFF7EFFF;
    arg0->oldAction = -1;
    fn_8002B078(arg0);
    if (arg0->effectFlags & 0x8000) {
        chrEndBeast(arg0, 0, 0);
    } else {
        chrClearSpAtk(arg0);
    }
    fn_8001C1B8(arg0, -0x100, 0);
    if (arg0->damageFlags & 0x200000) {
        if (arg0->actionFlags & 0x20000) {
            chrNextAction = 0x69;
            return 0x69;
        }
        if (arg0->actionFlags & 0x10000) {
            chrNextAction = 0x6A;
            return 0x6A;
        }
    }
    if (arg0->chrState & 0x10) {
        arg0->stateFlags &= ~0x200000;
        if (arg0->damageFlags & 0x800) {
            arg0->damageFlags |= 0x80000;
            hitSpeedUki(arg0->enemy, arg0);
        } else if (arg0->damageFlags & 0x100) {
            arg0->damageFlags |= 0x80000;
            hitSpeedUki(arg0->enemy, arg0);
        } else if (arg0->damageFlags & 0x2000) {
            arg0->damageFlags |= 0x80000;
            hitSpeedKoro(arg0->enemy, arg0);
        } else if (arg0->damageFlags & 0x400) {
            arg0->damageFlags |= 0x80000;
            hitSpeedButt(arg0->enemy, arg0);
        } else if (arg0->damageFlags & 0x4000) {
            arg0->damageFlags |= 0x80000;
            hitSpeedTata(arg0->enemy, arg0);
        } else {
            if ((arg0->form & 0xF0)
                && ((arg0->chrState & 0x4000) || gaugeExists(arg0) == 0 || (s32)arg0->form / 16 == 3)
                && (gameWork.debugOn == 0 || !(*(u32 *)((u8 *)optionData + 0x54) & 0x3000))) {
                chrEndBeast(arg0, 0x10, 0);
            }
            arg0->oldAction = -1;
            chrNextAction = 0x6C;
            return 0x6C;
        }
    }
    if (((arg0->damageFlags & 0x200000) || ((arg0->damageFlags & 0x80000) && (arg0->damageFlags & 0x6D00)) || (arg0->damageFlags & 0x400))
        && (arg0->form & 0xF0) && gaugeExists(arg0) == 0) {
        chrEndBeast(arg0, 0, 0);
    }
    if (arg0->damageFlags & 0x100000) {
        chrNextAction = 0x6B;
        return 0x6B;
    }
    if ((arg0->damageFlags & 3) == 2 && !(arg0->padHolding & 0x80)) {
        chrNextAction = 0x45;
    } else if (arg0->actionFlags & 0x30) {
        if (arg0->damageFlags & 0x10000) {
            chrNextAction = 0x44;
        } else if (arg0->damageFlags & 0x60000) {
            chrNextAction = 0x43;
        }
    } else if (arg0->damageFlags & 0x10000) {
        chrNextAction = 0x42;
    } else if (arg0->damageFlags & 0x20000) {
        chrNextAction = 0x41;
    } else if (arg0->damageFlags & 0x40000) {
        chrNextAction = 0x40;
    }
    if (arg0->damageFlags & 0x100) {
        if (arg0->stateFlags & 0x100000) {
            switch (arg0->damageFlags & 0xC) {
            case 8: chrNextAction = 0x59; break;
            case 4: chrNextAction = 0x58; break;
            }
        } else {
            switch (arg0->damageFlags & 0xC) {
            case 4: chrNextAction = 0x59; break;
            case 8: chrNextAction = 0x58; break;
            }
        }
    }
    if (arg0->damageFlags & 0x200) {
        switch ((s32)(arg0->damageFlags & 3)) {
        case 2: chrNextAction = 0x53; break;
        default: chrNextAction = 0x4F; break;
        }
    }
    if (arg0->damageFlags & 0x400) {
        if (arg0->damageFlags & 0x80000) {
            switch ((s32)(arg0->damageFlags & 3)) {
            case 2: chrNextAction = 0x51; break;
            default: chrNextAction = 0x50; break;
            }
        } else {
            switch (arg0->damageFlags & 0xC) {
            case 4: chrNextAction = 0x84; break;
            case 8: chrNextAction = 0x85; break;
            }
            switch (arg0->damageFlags & 3) {
            case 1: chrNextAction = 0x88; break;
            case 2: chrNextAction = 0x89; break;
            }
        }
    }
    if (arg0->damageFlags & 0x800) {
        if (arg0->damageFlags & 0x80000) {
            chrNextAction = 0x5B;
        } else {
            switch ((s32)(arg0->damageFlags & 3)) {
            case 2: chrNextAction = 0x82; break;
            default: chrNextAction = 0x80; break;
            }
        }
    }
    if (arg0->damageFlags & 0x1000) {
        switch (arg0->damageFlags & 0xC) {
        case 4: chrNextAction = 0x5F; break;
        case 8: chrNextAction = 0x5E; break;
        }
        if (arg0->stateFlags & 0x100000) {
            chrNextAction = 0x53;
        }
    }
    if (arg0->damageFlags & 0x2000) {
        if (arg0->damageFlags & 0x80000) {
            switch (arg0->damageFlags & 0xC) {
            case 4: chrNextAction = 0x55; break;
            case 8: chrNextAction = 0x56; break;
            }
            switch ((s32)(arg0->damageFlags & 3)) {
            case 1: chrNextAction = 0x60; break;
            }
        } else {
            switch (arg0->damageFlags & 0xC) {
            case 4: chrNextAction = 0x87; break;
            case 8: chrNextAction = 0x86; break;
            }
            switch (arg0->damageFlags & 3) {
            case 1: chrNextAction = 0x8C; break;
            case 2: chrNextAction = 0x8D; break;
            }
        }
    }
    if (arg0->damageFlags & 0x4000) {
        if (arg0->damageFlags & 0x80000) {
            switch ((s32)(arg0->damageFlags & 3)) {
            case 2: chrNextAction = 0x57; break;
            default: chrNextAction = 0x54; break;
            }
        } else {
            switch ((s32)(arg0->damageFlags & 3)) {
            case 2: chrNextAction = 0x83; break;
            default: chrNextAction = 0x81; break;
            }
        }
    }
    return chrNextAction;
}

s32 chrChooseGuardReaction(Chr *a, s32 arg1) {
    extern s32 chrChooseGuard(Chr *);
    Chr *t;
    s32 r;
    if (!(a->actionFlags & 0x80000000)) {
        if (a->stateFlags & 0x02000000) {
            a->action = 0x30;
            a->oldAction = -1;
            a->ukemiTime = 0;
            if (a->actionFlags & 0x800) {
                if (!a->accelY) {
                    a->accelY = -0.048828125f;
                }
                if (a->stateFlags & 4) {
                    chrNextAction = 0x34;
                } else {
                    chrNextAction = 0x33;
                }
            } else if (a->stateFlags & 4) {
                if (a->actionFlags & 0x10) {
                    chrNextAction = 0x38;
                } else if (a->damageFlags & 0x40000) {
                    chrNextAction = 0x36;
                } else {
                    chrNextAction = 0x37;
                }
            } else if (a->actionFlags & 0x10) {
                chrNextAction = 0x32;
            } else if (a->damageFlags & 0x40000) {
                chrNextAction = 0x30;
            } else {
                chrNextAction = 0x31;
            }
        } else if (a->actionFlags & 0x400000) {
            if (a->actionTime >= a->rate * 4) {
                if (a->guardCount > 0 && chrCanAutoGuard(a) >= 0) {
                    a->effectFlags |= 0x20;
                }
                t = a->enemy;
                if (t->effectFlags & 0x800) {
                    if ((a->effectFlags & 0x20) && t->attackPower != 0) {
                        a->effectFlags &= ~0x20;
                        if (a->enemy->attackActive >= 0) {
                            a->enemy->attackActive = -1;
                        }
                        if (!(a->form & 0xF)) {
                            a->pendingBeast += 0x168;
                        }
                        a->oldAction = -1;
                        chrNextAction = 0x24;
                        return 0x24;
                    }
                }
            }
            t = a->enemy;
            if (t->effectFlags & 0x800) {
                if (a->actionTime < dbgOptions[0x32] * a->rate && a->guardCount > 0 && t->attackPower != 0) {
                    a->effectFlags &= ~0x20;
                    if (a->enemy->attackActive >= 0) {
                        a->enemy->attackActive = -1;
                    }
                    a->oldAction = -1;
                    chrNextAction = 0x24;
                    return 0x24;
                }
                a->guardCount += 1;
            }
            if (a->actionTime >= dbgOptions[0x32] * a->rate) {
                a->damageActive = 0;
            }
            if (a->actionTime >= dbgOptions[0x33] * a->rate) {
                if (!(a->actionFlags & 0x800)) {
                    chrUpdateGuardFlags(a);
                    if (cmdDirHeld & 4) {
                        return 1;
                    }
                    if (cmdDirHeld & 1) {
                        return 1;
                    }
                    if (cmdDirHeld & 8) {
                        return 0xB;
                    }
                    if (cmdDirHeld & 2) {
                        return 3;
                    }
                }
                return -2;
            }
            return -1;
        }
        a->stateFlags &= 0xFDFFFFFB;
        if (a->actionTime > a->rate * 2 && chrStartHyper(a, 0) != 0) {
            chrClearSpAtk(a);
            cmdClear(a);
            return 0xBE;
        }
        if ((a->formFlags & 0x20) && a->actionTime == a->rate * 5) {
            if (a->actionFlags & 0x10) {
                chrNextAction = 0xB;
            } else {
                chrNextAction = 1;
            }
            return chrNextAction;
        }
        a->ukemiTime += a->rate;
        if (a->action != 0x35 && a->action != 0x3F) {
            r = chrChooseGuard(a);
            if (r >= 0) {
                chrNextAction = r;
            }
            return chrNextAction;
        }
        if (a->moveSetFlags & 0x04000000) {
            a->stateFlags |= 1;
            return chrNextAction;
        }
        goto done;
    }
    a->stateFlags &= 0xFDFFFFFB;
    a->stateFlags |= 1;
done:
    return -2;
}

s32 chrChooseUki(Chr *p, s32 arg1) {
    ModelJoint *joints;
    f64 d;
    s32 v;
    if (!(p->actionFlags & 0x800)) {
        return chrNextAction;
    }
    if (p->speedY < -0.5 && (p->actionFlags & 0x20000)) {
        joints = p->model->joints;
        d = 4.0 + p->groundY;
        if (joints[17].jobj->mtx[1][3] < d || joints[20].jobj->mtx[1][3] < d) {
            if (p->actionFlags & 0x4000000) {
                v = p->throwAction;
                chrNextAction = v;
                return v;
            }
            if (p->action != 0x5A) {
                chrNextAction = 0x5A;
                return 0x5A;
            }
        }
    }
    if (p->ukemiTime > 0) {
        p->ukemiTime = p->ukemiTime - p->rate;
        if (p->ukemiTime < 0) {
            p->ukemiTime = 0;
        }
    }
    if (p->stateFlags & 0x80000) {
        if ((p->stateFlags & 0x1000000) && !(p->moveSetFlags & 0x20000000)) {
            if ((p->model)->joints[3].jobj->mtx[1][3] > 10.0 + p->groundY) {
                if (p->jumpDir == 0x800) {
                    chrNextAction = 0x61;
                } else {
                    chrNextAction = 0x62;
                }
            } else {
                chrNextAction = 0x8A;
            }
            return chrNextAction;
        }
        return -2;
    }
    if (p->actionFlags & 0x4000000) {
        if ((p->stateFlags & 0x1000000) && !(p->moveSetFlags & 0x20000000) && (!(p->chrState & 0x10) || !(p->chrState & 0x4000))) {
            if ((p->model)->joints[3].jobj->mtx[1][3] > 10.0 + p->groundY) {
                if (p->jumpDir == 0x800) {
                    chrNextAction = 0x61;
                } else {
                    chrNextAction = 0x62;
                }
            } else {
                chrNextAction = 0x8A;
            }
            return chrNextAction;
        }
    } else if (p->action != 0x22 && (0.0f != p->damageSpeed || __fabs(p->jumpSpeed) >= 0.3125) && (p->stateFlags & 0x1000000) && !(p->moveSetFlags & 0x20000000)) {
        if ((p->model)->joints[3].jobj->mtx[1][3] > 10.0 + p->groundY) {
            if (p->jumpDir == 0x800) {
                chrNextAction = 0x61;
            } else {
                chrNextAction = 0x62;
            }
        } else {
            chrNextAction = 0x8A;
        }
        return chrNextAction;
    }
    if (p->ukemiTime == 0 && !(p->stateFlags & 0x80000)) {
        u16 h;
        s32 m;
        if (p->downTime > 0) {
            p->downTime = 0;
        }
        h = p->padPressed;
        m = h & 0x270;
        if (m != 0) {
            if ((p->model)->joints[3].jobj->mtx[1][3] < 9.0 + p->groundY) {
                chrNextAction = 0x3E;
                return 0x3E;
            }
            if (cmdDirHeld != 0 && (h & 0x200)) {
                p->speedY = 0.390625f;
                chrNextAction = 0x3F;
                return 0x3F;
            }
            if (m != 0) {
                chrNextAction = 0x3D;
                return 0x3D;
            }
        }
    }
    return -2;
}

s32 chrChooseGetUp(Chr *arg0, s32 arg1) {
    s32 var_r5;
    if (arg0->actionFlags & 0x08000000) {
        return chrNextAction;
    }
    arg0->stateFlags |= 0x8000;
    if (arg0->downTime > 0) {
        arg0->downTime = arg0->downTime - arg0->rate;
        if (arg0->downTime < 0) {
            arg0->downTime = 0;
        }
        if (arg0->padPressed & 0x7F) {
            if (arg0->downTime != 0) {
                arg0->downTime = arg0->downTime - arg0->rate;
            }
            if (arg0->downTime < 0) {
                arg0->downTime = 0;
            }
        }
        if ((arg0->downTime < 0xF00) && (arg0->padRecent & 0x20)) {
            arg0->effectFlags |= 0x10000;
        }
    } else if (arg0->downTime == 0) {
        var_r5 = cmdDirHeld;
        if (arg0->padHeld & 0x100) {
            var_r5 = cmdDirHeld & ~0xC;
            if (cmdDirHeld & 4) {
                var_r5 |= 8;
            }
            if (cmdDirHeld & 8) {
                var_r5 |= 4;
            }
        }
        if (arg0->actionFlags & 0x20000) {
            if (arg0->effectFlags & 0x10000) {
                chrNextCommand = 0x1E;
            } else {
                switch (var_r5) {
                case 4: chrNextAction = 0x76; break;
                case 8: chrNextAction = 0x75; break;
                case 1: chrNextAction = 0x73; break;
                case 2: chrNextAction = 0x74; break;
                default: chrNextAction = 0x71; break;
                }
            }
        } else if (arg0->effectFlags & 0x10000) {
            chrNextCommand = 0x1F;
        } else {
            switch (var_r5) {
            case 4: chrNextAction = 0x7C; break;
            case 8: chrNextAction = 0x7B; break;
            case 1: chrNextAction = 0x79; break;
            case 2: chrNextAction = 0x7A; break;
            default: chrNextAction = 0x77; break;
            }
        }
    }
    return -2;
}

s32 chrChooseJump(Chr *arg0, s32 arg1) {
    extern s32 chrChooseGuard();
    u32 f = arg0->actionFlags;
    if (!(f & 0x40)) {
        switch (f & 0x2800) {
        case 0:
            arg0->stateFlags |= 0x4000;
            break;
        case 0x2000:
            arg0->stateFlags |= 0x4000;
            {
                s32 r = chrChooseGuard();
                if (r >= 0) return r;
            }
            break;
        case 0x800:
        case 0x2800:
            if (!(f & 0x4000)) {
                s32 r;
                arg0->stateFlags |= 0x4000;
                r = chrChooseGuard();
                if (r >= 0) return r;
            }
            break;
        }
    }
    return -2;
}

s32 chrChooseSlant(Chr *arg0) {
    extern s32 chrChooseGuard();
    s32 r;
    u32 f;
    f32 z;
    u32 *fp = (u32 *)&arg0->stateFlags;
    *fp |= 0x10000000;
    *fp |= 0x4000;
    r = chrChooseGuard();
    if (r >= 0) return r;
    if (arg0->padPressed & 0x200) return 1;
    f = arg0->padHeld;
    if (!(f & 0x1800) && (!(f & 0x200) || !(f & 0x70))) return 1;
    if ((f & 0x200) && (f & 0x70) && !(cmdDirHeld & 0xC)) {
        chrNextAction = 0x39;
        return 0x39;
    }
    arg0->damageDir = ((arg0->modelAngle + arg0->angleDiff) << 16) >> 16;
    arg0->damageBrake = z = 0.0f;
    arg0->damageSpeed = z;
    if (cmdDirHeld & 3) arg0->damageSpeed = 0.15f;
    if (cmdDirHeld & 2) arg0->damageDir += 0x8000;
    if (cmdDirHeld & 0x100) arg0->damageDir += 0x8000;
    r = arg0->action;
    if (r == 0x1F && (arg0->padPressed & 0x1000)) return 0x1E;
    if (r == 0x1E && (arg0->padPressed & 0x800)) return 0x1F;
    return -2;
}

s32 chrChooseQuick(Chr *arg0, s32 arg1) {
    s32 chrChooseGuard();
    s32 temp_r3;
    s32 temp_r4;

    temp_r4 = arg0->actionFlags;
    if (temp_r4 & 8) {
        if (temp_r4 & 2) {
            switch ((s32) cmdDirHeld) {           /* irregular */
            case 1:
                break;
            case 4:
                chrNextAction = 0x1A;
                break;
            case 5:
                chrNextAction = 0x1B;
                break;
            case 6:
                chrNextAction = 0x1C;
                break;
            default:
                chrNextAction = 6;
                break;
            }
            if (arg0->stateFlags & 0x01000000) {
                chrNextAction = 6;
            }
        }
        arg0->stateFlags = (s32) (arg0->stateFlags | 0x4000);
    } else if ((s32) cmdDirHeld != 1) {
        arg0->nextAction = 6;
    }
    if (arg0->padPressed & 0x200) {
        chrNextAction = 0x3C;
    }
    if ((s32) arg0->action == 6) {
        temp_r3 = chrChooseGuard();
        if (temp_r3 >= 0) {
            return temp_r3;
        }
    }
    return -2;
}

s32 chrChooseNeutral(Chr *p, s32 arg1) {
    extern s32 chrChooseGuard();
    s32 r;
    p->stateFlags |= 0x10000000;
    if (p->moveSetFlags & 1) {
        return -2;
    }
    if (p->pos[1] - p->groundY > 1.0 && !(p->actionFlags & 0x40101800)) {
        p->stateFlags &= ~0x10000000;
        p->action = 0x22;
        p->oldAction = -1;
        return chrNextAction;
    }
    chrNextAction = 1;
    if (p->cancelTime > 0) {
        return 1;
    }
    if (p->downTime > 0) {
        p->downTime = 0;
    }
    p->stateFlags |= 0x4000;
    r = chrChooseGuard(p);
    if (r >= 0) {
        return r;
    }
    if (p->padHeld & 0x200) {
        if (chrStartHyper(p, 0) != 0) {
            chrClearSpAtk(p);
            cmdClear(p);
            return 0xBE;
        }
        if ((p->padRecent & 0x40) && !(p->form & 0xF0)) {
            if (gaugeIsReady(p, 0) != 0) {
                chrClearSpAtk(p);
                cmdClear(p);
                chrRequestForm(p, 4);
                return 0xBE;
            }
            return 0xBD;
        }
    }
    if (p->padHeld & 0x80) {
        Chr *o = p->enemy;
        if (o != NULL && ((p->chrFlags & 1) || (cmdDirHeld & 2))) {
            if ((o->actionFlags & 0x80000000) && o->attackDelay < o->rate * 10 && o->attackAfter <= 0) {
                if (o->enemyDist <= 2500.0) {
                    if (cmdDirHeld & 8) {
                        chrNextAction = 0x3B;
                    } else if (o->attackFlags & 0x100) {
                        chrNextAction = 0x39;
                    } else {
                        chrNextAction = 0x3A;
                    }
                    if (p->padHeld & 0x200) {
                        return chrNextAction;
                    }
                    goto skip;
                }
            }
            if (p->padHeld & 0x200) {
                p->oldAction = -1;
                if (cmdDirHeld & 8) {
                    chrNextAction = 0x3B;
                } else {
                    chrNextAction = 0x39;
                }
                return chrNextAction;
            }
        }
skip:
        if (!(cmdDirHeld & 0xA)) {
            return -2;
        }
    }
    switch (cmdDirHeld) {
    case 1:
        chrNextAction = 2;
        break;
    case 2:
        if (p->stateFlags & 0x100000) {
            p->oldAction = -1;
        }
        chrNextAction = 3;
        break;
    case 8:
        chrNextAction = 0xB;
        break;
    case 9:
        chrNextAction = 0xD;
        break;
    case 10:
        if (p->stateFlags & 0x100000) {
            p->oldAction = -1;
        }
        chrNextAction = 0xE;
        break;
    }
    switch (cmdDirRepeat) {
    case 1:
        chrNextAction = 4;
        p->nextAction = 5;
        break;
    case 2:
        chrNextAction = 7;
        break;
    case 8:
        chrNextAction = 0x11;
        break;
    }
    if (cmdDirHeld & 4) {
        switch (cmdDirHeld & 3) {
        case 1:
            chrNextAction = 0x13;
            return 0x13;
        case 2:
            chrNextAction = 0x13;
            return 0x13;
        default:
            chrNextAction = 0x13;
            return 0x13;
        }
    }
    if (p->padHeld & 0x1000) {
        chrNextAction = 0x1E;
        return 0x1E;
    }
    if (p->padHeld & 0x800) {
        chrNextAction = 0x1F;
        return 0x1F;
    }
    return -2;
}


/* Leaves stance 3 when the fighter is free to act; TRUE if it did. */
static inline s32 leaveStance3(Chr *p) {
    s32 ret = 0;
    s32 stance;
    if (p->moveSetFlags & 0x810001) {
        return ret;
    }
    if (gaugeExists(p) != 0) {
        return ret;
    }
    if (p->actionFlags & 0x80000000) {
        return ret;
    }
    stance = p->form / 16;
    if (stance == 3) {
        ret = 1;
        fn_8001C1B8(p, -0x20, 0);
        chrEndBeast(p, 0x10, 0);
    }
    return ret;
}

/* Starts the queued special attack; its action, or negative if there is none. */
static inline s32 startQueuedAttack(Chr *p) {
    chrNextCommand = chrTakeCommand(p);
    return chrNextCommand;
}

int chrChooseAttack(Chr *p, int arg1) {
    s32 canAct = 0;
    s32 canChain = 0;
    s32 action;

    if ((p->actionFlags & 0x80000000) && p->attackAfter == p->rate && !(p->attackFlags & 2) && !(p->effectFlags & 0x8000)) {
        canAct = 1;
        if (p->attackFlags & 0x80000000) {
            canChain = 1;
        }
        if (p->formFlags & 0x10) {
            canChain = 1;
        }
        if ((p->formFlags & 0x800) && !(p->attackFlags & 0x2000)) {
            canChain = 1;
        }
    }
    if (((p->form & 0xF0) || (p->formFlags & 0x100)) && (p->actionFlags & 0x80000000) && p->attackAfter >= p->rate
        && !(p->stateFlags & 0x80) && !(p->actionFlags & 0x800) && (p->enemy->actionFlags & 0x2000080)
        && !(p->actionFlags & 0x1000000) && !(p->attackFlags & 2) && !(p->effectFlags & 0x8000) && (p->padPressed & 4)) {
        fn_8001C1B8(p, -0x20, 0);
        chrNextAction = 0x21;
        return 0x21;
    }
    if (p->actionFlags & 0x40000) {
        return -2;
    }
    if (p->actionFlags & 0x40) {
        return -2;
    }
    if (p->actionFlags & 0x8000) {
        return -2;
    }
    if ((p->actionFlags & 0x80000) && !(p->actionFlags & 0x80000000)) {
        return -2;
    }
    if ((p->actionFlags & 0x200) && (p->actionFlags & 8)) {
        return -2;
    }
    if (p->actionFlags & 0x1000000) {
        return -2;
    }
    if (p->actionFlags & 0x80000000) {
        if (canAct && chrStartHyper(p, 0) != 0) {
            chrClearSpAtk(p);
            cmdClear(p);
            return 0xBE;
        }
        if (canChain) {
            if (((p->padRecent & 0x270) == 0x70 || (p->padRecent & 0x270) == 0x260 || (p->padRecent & 0x270) == 0x250) && !(p->form & 0xF0)) {
                chrClearSpAtk(p);
                cmdClear(p);
                if (gaugeIsReady(p, 0) != 0) {
                    chrRequestForm(p, 4);
                    return 0xBE;
                }
                return 0xBD;
            }
            if (p->spAtkPriority >= 0 && (p->spAtkFlags & 0x20)) {
                if (leaveStance3(p)) {
                    return -2;
                }
                action = startQueuedAttack(p);
                if (action >= 0) {
                    return action;
                }
            }
        }
        if (p->comboStep != p->comboCount && p->attackAfter > 0 && p->attackAfter >= ((s16 *)p->values)[p->comboStep]) {
            if (leaveStance3(p)) {
                return -2;
            }
            chrNextCommand = p->history[p->comboStep];
            if (p->comboStep == p->bufferedStep) {
                p->bufferedStep = -1;
            }
            p->comboStep = (p->comboStep + 1) % 16;
            p->oldAction = -1;
            return chrNextCommand + 0x8090;
        }
        if (p->attackDelay > 0 && !(p->stateFlags & 0x40080) && (p->attackFlags & 0x40000000) && (p->attackFlags & 0x2000) && (p->padPressed & 0x200)) {
            if (p->effectFlags & 0x8000) {
                chrEndBeast(p, 0, 0);
            } else {
                cmdClear(p);
                chrClearSpAtk(p);
                chrClearThrow(p);
                chrClearJpAtk(p);
            }
            if (p->actionFlags & 0x10) {
                fn_8002B078(p);
                fn_8001C1B8(p, -0x20, 0);
                p->cancelTime = 0xA00;
                chrNextAction = 0xB;
            } else {
                fn_8002B078(p);
                fn_8001C1B8(p, -0x20, 0);
                p->cancelTime = 0xA00;
                chrNextAction = 1;
            }
        }
    } else if (p->actionFlags & 0x1000) {
        if (!(p->actionFlags & 0x40)) {
            if (!(p->actionFlags & 0x2800) && p->spAtkPriority >= 0) {
                if (leaveStance3(p)) {
                    return -2;
                }
                action = startQueuedAttack(p);
                if (action >= 0) {
                    return action;
                }
            }
            if (p->jpAtkFlags & 0x20000) {
                if (!(p->actionFlags & 0x2800)) {
                    chrNextCommand = p->jpAtkPriority;
                    p->jpAtkPriority = -1;
                }
            } else if (p->jpAtkFlags & 0x40000) {
                if ((p->actionFlags & 0x2800) == 0x2000) {
                    p->jpAtkPriority = -1;
                }
            } else if (p->actionFlags & 0x800) {
                if (*(f32 *)(*(u8 **)(*(u8 **)((u8 *) p->model + 0x38) + 0x2C4) + 0x60) > p->groundY + p->jpAtkDist) {
                    chrNextCommand = p->jpAtkPriority;
                    p->jpAtkPriority = -1;
                }
            }
            switch ((s32)(p->actionFlags & 0x2800)) {
            case 0:
                break;
            case 0x2000:
                break;
            case 0x800:
            case 0x2800:
                if ((p->padRecent & 0x40) && gaugeIsReady(p, 0) != 0 && !(p->form & 0xF0)) {
                    chrRequestForm(p, 4);
                    return 0xBE;
                }
                break;
            }
        }
    } else if (p->actionFlags & 0x400) {
        if (p->actionFlags & 8) {
            if (!(p->actionFlags & 2) || !(cmdDirHeld & 1)) {
                goto standing;
            }
            if (cmdRecent & 0x10) {
                chrNextCommand = 7;
            } else if (cmdRecent & 0x20) {
                chrNextCommand = 0x17;
            } else if (p->padRecent & 0x40) {
                if (!(p->form & 0xF0)) {
                    if (gaugeIsReady(p, 0) != 0) {
                        chrRequestForm(p, 4);
                        chrNextCommand = 0x27;
                        return 0xB7;
                    }
                } else {
                    chrNextCommand = 0x27;
                }
            }
        } else if (p->actionFlags & 2) {
            if (cmdRecent & 0x10) {
                chrNextCommand = 6;
            } else if (cmdRecent & 0x20) {
                chrNextCommand = 0x16;
            } else if (cmdRecent & 0x40) {
                chrNextCommand = 0x26;
            }
        }
    } else if (p->actionFlags & 0x20) {
        if (cmdRecent & 0x10) {
            chrNextCommand = 0xA;
        } else if (cmdRecent & 0x20) {
            chrNextCommand = 0x1A;
        } else if (cmdRecent & 0x40) {
            chrNextCommand = 0x2A;
        }
    } else {
standing:
        if (p->spAtkPriority >= 0) {
            if (leaveStance3(p)) {
                return -2;
            }
            action = startQueuedAttack(p);
            if (action >= 0) {
                return action;
            }
        }
        if (cmdDirHeld & 8) {
            if (p->stateFlags & 0x400000) {
                if (cmdRecent & 0x10) {
                    chrNextCommand = 0xC;
                } else if (cmdRecent & 0x20) {
                    chrNextCommand = 0x1C;
                } else if (cmdRecent & 0x40) {
                    chrNextCommand = 0x2C;
                }
            } else if (cmdDirHeld & 1) {
                if (cmdRecent & 0x10) {
                    chrNextCommand = 4;
                } else if (cmdRecent & 0x20) {
                    chrNextCommand = 0x14;
                } else if (cmdRecent & 0x40) {
                    chrNextCommand = 0x24;
                }
            } else if (cmdDirHeld & 2) {
                if (cmdRecent & 0x10) {
                    chrNextCommand = 5;
                } else if (cmdRecent & 0x20) {
                    chrNextCommand = 0x15;
                } else if (cmdRecent & 0x40) {
                    chrNextCommand = 0x25;
                }
            } else {
                if (cmdRecent & 0x10) {
                    chrNextCommand = 3;
                } else if (cmdRecent & 0x20) {
                    chrNextCommand = 0x13;
                } else if (cmdRecent & 0x40) {
                    chrNextCommand = 0x23;
                }
            }
            if ((p->stateFlags & 0x800) && p->enemyDist < 25.0 && (p->padRecent & 8)) {
                if (cmdRecent & 0x10) {
                    chrNextCommand = 0x30;
                } else if (cmdRecent & 0x20) {
                    chrNextCommand = 0x31;
                } else if (cmdRecent & 0x40) {
                    chrNextCommand = 0x32;
                }
            }
        } else {
            if (p->stateFlags & 0x400000) {
                if (cmdRecent & 0x10) {
                    chrNextCommand = 0xB;
                } else if (cmdRecent & 0x20) {
                    chrNextCommand = 0x1B;
                } else if (cmdRecent & 0x40) {
                    chrNextCommand = 0x2B;
                }
            } else if (cmdDirHeld & 1) {
                if (cmdRecent & 0x10) {
                    chrNextCommand = 1;
                } else if (cmdRecent & 0x20) {
                    chrNextCommand = 0x11;
                } else if (cmdRecent & 0x40) {
                    chrNextCommand = 0x21;
                }
            } else if (cmdDirHeld & 2) {
                if (cmdRecent & 0x10) {
                    chrNextCommand = 2;
                } else if (cmdRecent & 0x20) {
                    chrNextCommand = 0x12;
                } else if (cmdRecent & 0x40) {
                    chrNextCommand = 0x22;
                }
            } else {
                if (cmdRecent & 0x10) {
                    chrNextCommand = 0;
                } else if (cmdRecent & 0x20) {
                    chrNextCommand = 0x10;
                } else if (cmdRecent & 0x40) {
                    chrNextCommand = 0x20;
                }
            }
        }
        if (chrStartHyper(p, 0) != 0) {
            chrClearSpAtk(p);
            cmdClear(p);
            return 0xBE;
        }
        if ((p->padRecent & 0x40) && !(p->form & 0xF0)) {
            chrClearSpAtk(p);
            cmdClear(p);
            if (gaugeIsReady(p, 0) != 0) {
                chrRequestForm(p, 4);
                return 0xBE;
            }
            return 0xBD;
        }
    }
    return -2;
}

extern s32 cmdPressed;

static inline s32 checkPendingAttack(Chr *p) {
    extern s32 chrChooseGuard();
    s32 r;
    if (!(p->effectFlags & 0x80000)) {
        return -2;
    }
    p->effectFlags &= ~0x80000;
    if ((p->actionFlags & 0x3000) == 0x3000) {
        p->stateFlags |= 0x4000;
        r = chrChooseGuard(p);
        if (r >= 0) {
            return r;
        }
    }
    return p->throwAction;
}

static inline f32 getHeightAboveGround(Chr *p) {
    return p->pos[1] - p->groundY;
}

static inline s32 getNextAction(void) {
    if (chrNextCommand >= 0) {
        return chrNextCommand + 0x90;
    }
    return chrNextAction;
}

s32 chrChooseAction(Chr *p, s32 arg1) {
    extern s32 chrChooseSlant();
    s32 r;
    u32 f;

    chrNextAction = -1;
    chrNextCommand = -1;
    if (p->chrState & 8) {
        chrClearSpAtk(p);
        cmdClear(p);
        chrClearJpAtk(p);
        inputClear(p);
    }
    cmdDirHeld = p->padHeld & 0xF;
    cmdDirRepeat = p->padRepeat & 0xF;
    if (p->form & 0xF0) {
        cmdRecent = p->padRecent & 0x2F0;
        cmdPressed = p->padPressed & 0x2F0;
    } else {
        cmdRecent = p->padRecent & 0x2B0;
        cmdPressed = p->padPressed & 0x2B0;
    }
    if (!(p->form & 0xF0)) {
        cmdRecent &= ~0x40;
        cmdPressed &= ~0x40;
    }
    if (p->cancelTime > 0) {
        p->cancelTime -= p->rate;
        if (p->cancelTime < 0) {
            p->cancelTime = 0;
        }
    }
    if (fn_80047FFC(0) != 0) {
        chrClearSpAtk(p);
        cmdClear(p);
        chrClearJpAtk(p);
    }
    r = chrChooseThrow(p, 0);
    if (r >= -1) {
        return r;
    }
    r = chrChooseDamage(p, 0);
    if (r >= -1) {
        return r;
    }
    r = checkPendingAttack(p);
    if (r >= -1) {
        return r;
    }

    f = p->actionFlags;
    if ((f & 0x10000000) || (p->stateFlags & 0x02000000)) {
        leaveStance3(p);
        r = chrChooseGuardReaction(p, 0);
        if (r >= -1) {
            return r;
        }
    } else if (f & 0x40000) {
        leaveStance3(p);
        if (chrStartHyper(p, 0) != 0) {
            chrClearSpAtk(p);
            cmdClear(p);
            return 0xBE;
        }
    } else if (f & 0x40) {
        leaveStance3(p);
        if (chrStartHyper(p, 0) != 0) {
            chrClearSpAtk(p);
            cmdClear(p);
            return 0xBE;
        }
    } else if (f & 0x06000000) {
        leaveStance3(p);
        if (p->actionTime > p->rate * 2 && chrStartHyper(p, 0) != 0) {
            chrClearSpAtk(p);
            cmdClear(p);
            return 0xBE;
        }
        r = chrChooseUki(p, 0);
        if (r >= -1) {
            return r;
        }
    } else if ((f & 0x30000) && !(p->moveSetFlags & 0x20)) {
        leaveStance3(p);
        if (p->actionTime > p->rate * 2 && chrStartHyper(p, 0) != 0) {
            chrClearSpAtk(p);
            cmdClear(p);
            return 0xBE;
        }
        if (getHeightAboveGround(p) > 1.0 && !(p->actionFlags & 0xC0101840)) {
            p->stateFlags &= ~0x10000000;
            p->action = 0x22;
            p->oldAction = -1;
            return chrNextAction;
        }
        r = chrChooseGetUp(p, 0);
        if (r >= -1) {
            return r;
        }
    } else if (f & 0x100000) {
        leaveStance3(p);
    } else if (f & 0x8000) {
        leaveStance3(p);
        if (!(p->enemy->actionFlags & 0x40000000)) {
            if (p->actionTime > p->rate * 2 && chrStartHyper(p, 0) != 0) {
                chrClearSpAtk(p);
                cmdClear(p);
                return 0xBE;
            }
            if ((p->formFlags & 0x1000080) && (p->actionFlags & 0x100) && p->actionTime == dbgOptions[0x34] * p->rate) {
                chrNextAction = 0x3E;
                return 0x3E;
            }
            if ((p->formFlags & 0x1000040) && (p->actionFlags & 0x11) && p->actionTime == dbgOptions[0x34] * p->rate) {
                if (p->actionFlags & 0x10) {
                    chrNextAction = chrNextAction = 0xB;
                } else {
                    chrNextAction = chrNextAction = 1;
                }
                return chrNextAction;
            }
        }
    } else if (f & 0x80000) {
        leaveStance3(p);
        if (!(p->actionFlags & 0x80000000) && chrStartHyper(p, 0) != 0) {
            chrClearSpAtk(p);
            cmdClear(p);
            return 0xBE;
        }
    } else if (!(f & 0x01000000) && !(f & 0x80000000)) {
        if (f & 0x1000) {
            if (!(f & 0x40)) {
                switch (f & 0x2800) {
                case 0:
                    break;
                case 0x2000:
                    break;
                case 0x800:
                case 0x2800:
                    if (p->oldAction != 0xBE && chrStartHyper(p, 0) != 0) {
                        chrClearSpAtk(p);
                        cmdClear(p);
                        return 0xBE;
                    }
                    break;
                }
            }
            r = chrChooseJump(p, 0);
            if (r >= -1) {
                return r;
            }
        } else if (f & 0x200) {
            if (leaveStance3(p) != 0) {
                p->oldAction = -1;
            }
            if (chrStartHyper(p, 0) != 0) {
                chrClearSpAtk(p);
                cmdClear(p);
                return 0xBE;
            }
            r = chrChooseSlant(p, 0);
            if (r >= -1) {
                return r;
            }
        } else if (f & 0x400) {
            if (chrStartHyper(p, 0) != 0) {
                chrClearSpAtk(p);
                cmdClear(p);
                return 0xBE;
            }
            r = chrChooseQuick(p, 0);
            if (r >= -1) {
                return r;
            }
        } else if (f & 0x20) {
            if (chrStartHyper(p, 0) != 0) {
                chrClearSpAtk(p);
                cmdClear(p);
                return 0xBE;
            }
            if (!(p->padHeld & 8)) {
                chrNextAction = 1;
            }
        } else if (f & 0x200000) {
            return chrNextAction;
        } else {
            if (leaveStance3(p) != 0) {
                p->oldAction = -1;
            }
            r = chrChooseNeutral(p, 0);
            if (r >= -1) {
                return r;
            }
        }
    }

    if (getHeightAboveGround(p) > 1.0 && !(p->actionFlags & 0xC0101840)) {
        p->stateFlags &= ~0x10000000;
        p->action = 0x22;
        p->oldAction = -1;
        return chrNextAction;
    }
    if (p->moveSetFlags & 0x10000) {
        return getNextAction();
    }
    if (p->cancelTime > 0) {
        return chrNextAction;
    }
    r = chrChooseAttack(p, 0);
    if (r >= -1) {
        return r;
    }
    return getNextAction();
}

WinWork saveData;

void saveDataClearDirty() {
    saveData.dirty = 0;
}

void fn_80021D74(void *unused, s32 unused2) {
    if (gameWork.mode == 2) {
        return;
    } else if (gameWork.mode >= 2) {
        return;
    } else if (gameWork.mode < 2) {
        return;
    }
}

void recordEndGame(void *arg0, s32 arg1) {
    u8 *s = (u8 *)&saveData;
    s16 *a = arg0;
    switch (gameWork.mode) {
    case 2:
        switch (arg1) {
        case 0:
            if (!(*(u32 *)((u8 *)&gameWork + 0x688) & 0x40)) {
                *(u32 *)((u8 *)&gameWork + 0x688) = 0;
            }
            return;
        case 1:
            if (!(*(u32 *)((u8 *)&gameWork + 0x688) & 0x40)) {
                *(u32 *)((u8 *)&gameWork + 0x688) = 0;
            }
            break;
        case 2:
            *(s32 *)(s + 0x904) += 1;
            *(s32 *)(s + 0x90C) += a[8];
            *(s32 *)(s + 0x908) += *(s32 *)(a + 10);
            *(s32 *)(s + 0x20) = 1;
            *(u32 *)((char *)optionData + 0x20) |= 1 << a[5];
            *(u32 *)((u8 *)&gameWork + 0x688) |= 1;
            if (a[5] == 5) {
                *(u32 *)((u8 *)&gameWork + 0x688) |= 0x20;
            }
            break;
        }
        if (a[8] == 1) {
            *(s32 *)(s + 0x8F8) += 1;
        } else if (a[8] < 6) {
            *(s32 *)(s + 0x8FC) += 1;
        } else {
            *(s32 *)(s + 0x900) += 1;
        }
        *(s32 *)(s + 0x20) = 1;
        break;
    case 5:
        switch (arg1) {
        case 0:
            if (!(*(u32 *)((u8 *)&gameWork + 0x688) & 0x40)) {
                *(u32 *)((u8 *)&gameWork + 0x688) = 0;
            }
            break;
        case 1:
        case 2:
            break;
        }
        break;
    case 6:
        switch (arg1) {
        case 0:
            if (!(*(u32 *)((u8 *)&gameWork + 0x688) & 0x40)) {
                *(u32 *)((u8 *)&gameWork + 0x688) = 0;
            }
            break;
        case 1:
            if (!(*(u32 *)((u8 *)&gameWork + 0x688) & 0x40)) {
                *(u32 *)((u8 *)&gameWork + 0x688) = 0;
            }
            break;
        case 2:
            break;
        }
        break;
    case 3:
    case 4:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        return;
    }
}

void recordAddWin(s32 *a, s32 b) {
    u16 *p = (u16 *)((u8 *)&saveData + 0x54c + *(s16 *)((u8 *)a + 0xA) * 0x32);
    switch (gameWork.mode) {
    case 0:
    case 1:
    case 4:
    case 7:
    case 8:
    case 9:
    case 13:
        return;
    case 2:
    case 3:
    case 5:
    case 6:
    case 10:
    case 11:
    case 12:
        if (b == 0) {
            p[4]++;
            p[5]++;
            p[7 + *(s32 *)(*(s32 *)(*(s32 *)((u8 *)a + 0x28) + 0x38) + 0x18)]++;
        } else {
            p[2]++;
            p[3]++;
        }
        p[1]++;
        if (p[6] < *(s32 *)((u8 *)a + 0x3c)) {
            p[6] = *(s32 *)((u8 *)a + 0x3c);
        }
        *(s32 *)((u8 *)&saveData + 0x20) = 1;
        break;
    }
}

void recordAddLoss(s32 *a, s32 b) {
    u16 *p = (u16 *)((u8 *)&saveData + 0x54c + *(s16 *)((u8 *)a + 0xA) * 0x32);
    switch (gameWork.mode) {
    case 0:
    case 1:
    case 4:
    case 7:
    case 8:
    case 9:
    case 13:
        return;
    case 2:
    case 3:
    case 5:
    case 6:
    case 10:
    case 11:
    case 12:
        if (b == 0) {
            p[5]++;
        } else {
            p[3]++;
        }
        *(s32 *)((u8 *)&saveData + 0x20) = 1;
        break;
    }
}

void recordAddUse(void *arg, s32 b) {
    s32 *a = arg;
    WinWork *g = (WinWork *)&saveData;
    u8 *s = (u8 *)&gameWork;
    int i;
    int sum;

    if (a[5] == 0) {
        return;
    }
    switch (*(s32 *)(s + 0x10)) {
    case 0:
    case 1:
    case 4:
    case 7:
    case 13:
        break;
    case 2:
    case 3:
    case 5:
    case 6:
    case 10:
    case 11:
    case 12:
        g->entries[*(s16 *)((u8 *)a + 0xA)].count++;
        g->dirty = 1;
        break;
    case 8:
    case 9:
        for (i = 0; i < *(s32 *)(s + 0x5C); i++) {
            g->entries[a[0x19 + i]].count++;
        }
        g->dirty = 1;
        break;
    }
    sum = 0;
    for (i = 1; i < 18; i++) {
        sum += g->entries[i].count;
    }
#define FL (*(u32 *)((u8 *)optionData + 0x24))
    if (!(FL & 4)) {
        if (sum > 0x32) {
            *(u32 *)((u8 *)&gameWork + 0x688) |= 2;
            *(u32 *)((u8 *)&gameWork + 0x688) |= 0x40;
        }
    } else if (!(FL & 8) && (FL & 4)) {
        if (sum > 0x64) {
            *(u32 *)((u8 *)&gameWork + 0x688) |= 4;
            *(u32 *)((u8 *)&gameWork + 0x688) |= 0x40;
        }
    } else if (!(FL & 1) && (FL & 8)) {
        if (sum > 0x96) {
            *(u32 *)((u8 *)&gameWork + 0x688) |= 8;
            *(u32 *)((u8 *)&gameWork + 0x688) |= 0x40;
        }
    } else if (!(FL & 2)) {
        if ((FL & 1) && sum > 0xC8) {
            *(u32 *)((u8 *)&gameWork + 0x688) |= 0x10;
            *(u32 *)((u8 *)&gameWork + 0x688) |= 0x40;
        }
    }
}

void recordAddTime(s32 arg0) {
    saveData.unk8F0++;
    switch (arg0) {
    case 0:
        break;
    case 1:
    case 2:
    default:
        saveData.unk8F4++;
        break;
    }
}

void *saveDataCollect(void) {
    memcpy(saveData.rule, optionData, sizeof(saveData.rule));
    memcpy(saveData.option, dbgOptions, sizeof(saveData.option));
    return &saveData;
}

/* Number of leading key bytes that agree with the stored (inverted) key. */
static inline int countKeyBytes(int i) {
    extern s8 *lbl_801FDE60;

    for (; i < 16; i++) {
        if (saveData.key[i] != ((lbl_801FDE60[i] ^ 0xFF) & 0xFF)) {
            break;
        }
    }
    return i;
}

void saveDataApply(void *arg0) {
    int i;

    memcpy(&saveData, arg0, sizeof(saveData));
    memcpy(optionData, saveData.rule, sizeof(saveData.rule));
    memcpy(dbgOptions, saveData.option, sizeof(saveData.option));
    i = 0;
    saveData.dirty = i;
    optionsApply((u8 *)optionData);
    saveDataInitHeader(dbgOptions);
    dbgOptions[0] = i;
    i = countKeyBytes(i);
    if (i == 16) {
        dbgOptions[0] = 1;
    }
    for (i = 0; i < 16; i++) {
        saveData.key[i] = 0;
    }
}

void cmdClearStates(ComboState *p) {
    int i, j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 16; j++) {
            p[j].pos = 0;
            p[j].count = 0;
            p[j].input = 0;
        }
        p += 16;
    }
}

void cmdClear(Chr *base) {
    Chr *p;
    int i, j;
    base->comboCount = 0;
    base->comboStep = 0;
    base->bufferedStep = -1;
    p = base;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 16; j++) {
            ((s16 *) p)[0x284 + j * 5 + 0] = 0;
            ((s16 *) p)[0x284 + j * 5 + 1] = 0;
            ((s16 *) p)[0x284 + j * 5 + 2] = 0;
        }
        (s16 *) p += 0x50;
    }
}

void cmdSetScript(Chr *arg0, s32 arg1) {
    arg0->cmdScript = (u32 *) arg1;
}


typedef struct CmdData {
    u8 pad0[0x5C];
    u32 base;
} CmdData;

typedef struct CmdVm {
    u8 pad0[0x10];
    CmdData *data;
} CmdVm;

typedef struct CmdOwner {
    u8 pad0[8];
    CmdVm vm;
} CmdOwner;

void cmdUpdate(Chr *arg0, int arg1) {
    u16 *p;
    s32 cur;
    s32 i;
    u16 mask;
    ComboState *st;
    s16 best;
    s16 value;
    u32 *script;
    s32 clear;
    Chr *obj = arg0;
    CmdVm *vm;
    s32 n;
    s32 k;
    u16 v;
    s16 input;

    st = obj->comboStates;
    best = -1;
    value = 0;
    script = obj->cmdScript;
    clear = 0;
    if (script != NULL && !(obj->moveSetFlags & 0x40000)) {
        if (!(obj->stateFlags & 0x40) && obj->bufferedStep < 0) {
            obj->comboPower = 0;
            obj->comboStep = 0;
            obj->comboCount = 0;
        }
        obj->effectFlags &= ~0x03000000;
        input = obj->attack;
        if (obj->bufferedStep >= 0) {
            obj->effectFlags |= 0x01000000;
            input = obj->history[obj->bufferedStep];
        }
        cur = input;
        for (i = 0; i < 64; i++) {
            if (*script == 0) {
                break;
            }
            vm = &((CmdOwner *) obj->script)->vm;
            if (*script == 0) {
                p = NULL;
            } else {
                p = (u16 *)(vm->data->base + *script);
            }
        again:
            switch (p[st->pos]) {
            case 0:
                st->pos = 0;
                clear = 1;
                break;
            case 1:
                if (obj->actionFlags & 0x80000000) {
                    v = p[st->pos + 1];
                    if (v & 0x4000) {
                        n = (v & 0xFFF) + 1;
                        k = 1;
                    } else {
                        k = 0;
                        n = 1;
                    }
                    for (; k < n; k++) {
                        v = p[st->pos + 1 + k];
                        if ((!(v & 0x1000) || (obj->comboStep == obj->comboCount && !(obj->stateFlags & 0x40))) &&
                            cur == (v & 0xFFF)) {
                            st->input = v;
                            st->limit = -1;
                            st->value = 0;
                            st->pos += n + 1;
                            st->count = 0;
                            goto next;
                        }
                    }
                }
                st->pos = 0;
                break;
            case 2:
                if (obj->actionFlags & 0x80000000) {
                    if ((st->input & 0xFFF) != cur) {
                        st->pos = 0;
                        break;
                    }
                    if (st->input & 0x1000) {
                        if (obj->comboStep != obj->comboCount) {
                            st->pos = 0;
                            break;
                        }
                        if (obj->stateFlags & 0x40) {
                            st->pos = 0;
                            break;
                        }
                    }
                } else {
                    st->pos = 0;
                    break;
                }
                if (st->limit >= 0 && obj->bufferedStep < 0 && st->limit < obj->attackAfter) {
                    break;
                }
                obj->effectFlags |= 0x02000000;
                switch (p[st->pos + 2]) {
                case 0:
                case 1:
                    mask = obj->padHeld;
                    break;
                case 2:
                    mask = obj->padPressed;
                    break;
                case 3:
                    mask = obj->padRecent;
                    break;
                case 4:
                    mask = obj->padHolding;
                    break;
                case 5:
                    mask = obj->padRepeat;
                    break;
                case 6:
                    mask = (obj->padHeld & 0xF) | (obj->padPressed & 0x270);
                    break;
                case 7:
                    mask = (obj->padHeld & 0xF) | (obj->padPressed & 0x270);
                    if (mask & 0x200) {
                        break;
                    }
                    goto next;
                case 8:
                    mask = (obj->padHeld & 0xF) | (obj->padRecent & 0x270);
                    break;
                case 9:
                    mask = (obj->padHeld & 0x4F) | (obj->padPressed & 0x230);
                    break;
                }
                if (!(obj->form & 0xF0) && gaugeIsReady(obj, 0) == 0) {
                    mask &= ~0x40;
                }
                if ((mask & p[st->pos + 3]) != p[st->pos + 4]) {
                    break;
                }
                st->count++;
                if (st->count < p[st->pos + 1]) {
                    break;
                }
                st->pos += 5;
                st->count = 0;
                goto again;
            case 3:
                v = p[st->pos + 1];
                clear = 0;
                if ((s16)v & 0x2000) {
                    for (k = 0; k < obj->comboCount; k++) {
                        if (((s16)v & 0xFFF) == obj->history[k]) {
                            st->pos = 0;
                            goto next;
                        }
                    }
                }
                value = st->value;
                best = v & 0xFFF;
                st->input = best;
                st->limit = -1;
                st->value = 0;
                st->pos += 2;
                st->count = 0;
                if (p[st->pos] == 0) {
                    continue;
                }
                break;
            case 4:
                st->limit = p[st->pos + 1] << 8;
                st->value = p[st->pos + 2] << 8;
                st->pos += 3;
                st->count = 0;
                break;
            }
        next:
            script++;
            st++;
        }
        if (clear) {
            st = obj->comboStates;
            for (i = 0; i < 64; i++, st++) {
                st->pos = 0;
            }
        }
        if (best >= 0) {
            if (!(obj->stateFlags & 0x40) && obj->bufferedStep < 0) {
                obj->comboPower = (s16)obj->attackPower;
            }
            obj->history[obj->comboCount] = best;
            obj->values[obj->comboCount] = value;
            obj->bufferedStep = obj->comboCount;
            obj->comboCount = (obj->comboCount + 1) % 16;
        }
    }
}

extern char lbl_8017D418[];
extern char lbl_8017D434[];
extern char lbl_801FDE70;
extern char lbl_801FDE74;
extern char lbl_801FDE7C;
extern char lbl_801FDE80;
void cmdDebugPrint(Chr *arg0, s32 unused) {
    s32 i;
    dbgPrintf(lbl_8017D418, arg0->comboStep + 1, arg0->comboCount + 1, arg0->comboPower);
    dbgPrintf(lbl_8017D434, arg0->bufferedStep);
    if (arg0->stateFlags & 0x40) {
        dbgPrintf(&lbl_801FDE70);
        for (i = 0; i < arg0->comboCount; i++) {
            dbgPrintf(&lbl_801FDE74, arg0->history[i]);
        }
        dbgPrintf(&lbl_801FDE7C);
    }
    dbgPrintf(&lbl_801FDE80);
}

void *cpuCreate(Chr *arg0, s32 unused1) {
    extern char lbl_801FDE88;
    f64 sp10[0x20];
    s32 *p;

    if (arg0->mode != 0) {
        return NULL;
    }
    if (!(arg0->chrState & 4)) {
        arg0->cpu = NULL;
        assetMakePath((char *) sp10, 1, arg0->type, 0, 0xA, &lbl_801FDE88);
        p = scrCreate((s32) sp10, 0xB, 0);
        if (p == NULL) {
            return p;
        }
        ((s32 *)p[6])[0x1A] = (s32)arg0;
        arg0->cpu = (struct B87130_E *) (((s32 *)p[6])[0x14]);
        (((s32 *) arg0->cpu))[4] = (s32)HSD_Rand() >> 8;
    }
    if (arg0->control != 0) {
        arg0->chrState |= 2;
    }
    return arg0->cpu;
}

s32 chrGetPadHeld(Chr *arg0, s32 arg1) {
    void *temp_r4 = arg0->cpu;
    if (temp_r4 == NULL) {
        return padStates[arg0->playerId].held;
    }
    if (arg0->control == 0) {
        return *(s32 *)((u8 *)temp_r4 + 0x14);
    }
    if (arg0->chrState & 0x200000) {
        return 0;
    }
    return *(s32 *)((u8 *)temp_r4 + 0x14);
}

void fn_80022EEC(Chr *arg0, s32 unused) {

}

s32 lcgNext(LcgObj *arg0) {
    arg0->seed = arg0->seed * 0x41C64E6D + 0x3039;
    return (arg0->seed / 65536) & 0x7FFF;
}

s32 cpuRandRange(LcgObj *arg0, s32 arg1, s32 arg2) {
    arg0->seed = arg0->seed * 0x41C64E6D + 0x3039;
    return arg1 + ((u32)(((arg0->seed / 65536) & 0x7FFF) * (arg2 - arg1)) >> 15);
}
