/* 0x8001E430-0x8001EADC. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_80010120.h"
#include "auto/text_80013F24.h"
#include "auto/text_80016DE4.h"
#include "auto/text_8001BE98.h"
#include "auto/text_8001E430.h"
#include "auto/text_800225B0.h"
#include "auto/text_80022F58.h"
#include "auto/text_80026218.h"
#include "auto/text_8002A980.h"
#include "auto/text_800315DC.h"
#include "auto/text_80036D40.h"
#include "auto/text_8003A81C.h"
#include "auto/text_8003CC08.h"
#include "auto/text_8003DD68.h"
#include "auto/text_80046AE8.h"
#include "auto/text_8005A7A4.h"
#include "auto/text_8006BEF8.h"
#include "auto/text_8008DFB4.h"
#include "sysdolphin/baselib/random.h"
#include "string.h"

s32 chrAutoGuardCount;

void chrSetForm(Chr *self, s32 arg1) {
    ChrForm *form;
    Model *oldModel;
    Motion *oldMotion;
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
        if (gameWork.cheatsOn != 0 && (optionData.cheats & 0x1000) && gameWork.phase != 6) {
            self->beast = 0x3BFF;
            self->formFlags = 4;
            self->form = 0x11;
        }
        if (gameWork.cheatsOn != 0 && (optionData.cheats & 0x2000) && gameWork.phase != 6) {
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
    if (gameWork.cheatsOn != 0 && (optionData.cheats & 0x80)) {
        self->motionRate = (s32)(1.5 * form->motionRate);
    }
    if (gameWork.cheatsOn != 0 && (optionData.cheats & 0x40) && self->motionRate > 1) {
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
    SCR_MAIN(&self->script->script)->u.chr.form = self->curForm;
    SCR_MAIN(&self->script->script)->u.chr.model = form->model;
    SCR_MAIN(&self->script->script)->u.chr.motion = form->motion;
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
        motCopy(self->motion, oldMotion, 4, 8, 0x15);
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
        if ((f20 & 0xF0) && ((a & 0x10) || ((gameWork.cheatsOn == 0 || !(optionData.cheats & 0x1000) || (p->moveSetFlags & 0x810001)) && (((s32)f20 / 16 != 3) || ((p->moveSetFlags & 0x810001) && !(p->actionFlags & 0x80000000)))))) {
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
            v < dbgOptions.escapeTime * p->rate &&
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
