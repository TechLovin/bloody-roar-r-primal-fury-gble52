/* 0x8001E430-0x8001EADC. GUESS: file name from the content, the original is unknown; boundaries from constant pools. */
#include "common.h"
#include "game/dbg_text.h"
#include "game/pad_input.h"
#include "game/dbg_menu.h"
#include "game/model.h"
#include "game/motion.h"
#include "game/col_set.h"
#include "game/chr_action.h"
#include "game/chr_form.h"
#include "game/command.h"
#include "game/game.h"
#include "game/edit.h"
#include "game/hit_effect.h"
#include "game/hit.h"
#include "game/dbg_game_menu.h"
#include "game/player_input.h"
#include "game/chr.h"
#include "game/replay_ranking.h"
#include "game/stage.h"
#include "game/main.h"
#include "game/script.h"
#include "game/sound.h"
#include "sysdolphin/baselib/random.h"
#include "string.h"

s32 chrAutoGuardCount;

void chrSetForm(Chr *self, s32 formId) {
    ChrForm *form;
    Model *oldModel;
    Motion *oldMotion;
    s32 sel;
    ColSet *a;
    sel = 0;
    oldModel = self->model;
    oldMotion = self->motion;
    if (formId >= 0) {
        self->form = formId;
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
        self->motionRate = 1.5 * form->motionRate;
    }
    if (gameWork.cheatsOn != 0 && (optionData.cheats & 0x40) && self->motionRate > 1) {
        self->motionRate = 0.75 * form->motionRate;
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
    u32 form;
    if (a < 0) {
        p->formFlags = 1;
        chrSetForm(p, 0);
        if (p->beast < 0x1E00) {
            p->beast = 0x1E00;
        }
    } else {
        p->effectFlags &= 0xFFFF7FFF;
        form = p->form;
        if ((form & 0xF0) && ((a & 0x10) || ((gameWork.cheatsOn == 0 || !(optionData.cheats & 0x1000) || (p->moveSetFlags & 0x810001)) && (((s32)form / 16 != 3) || ((p->moveSetFlags & 0x810001) && !(p->actionFlags & 0x80000000)))))) {
            if (!(a & 2) && (form & 0xF)) {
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

s32 chrCanAutoGuard(Chr *chr) {
    s32 r;
    Chr *p;
    s32 v;
    if (chr->stateFlags & 0x02000000) {
        return -1;
    }
    if (!(chr->actionFlags & 0x400000) && ((chr->actionFlags & 0x10000000) || (chr->stateFlags & 0x40000000))) {
        return -1;
    }
    chrAutoGuardCount++;
    r = inputCheckGuard(chr, 0);
    if (r != 0) {
        p = chr->enemy;
        if ((p->actionFlags & 0x80000000) &&
            (v = p->attackDelay) >= 0 &&
            v < dbgOptions.escapeTime * p->rate &&
            p->attackAfter <= 0 &&
            (chr->enemyDist < 35.0 || (p->attackFlags & 0x02000000))) {
            if (!(chr->actionFlags & 0x400000) && r != 2) {
                inputResetGuard(chr);
                return -1;
            }
            if (p->attackPower == 0) {
                return -1;
            }
            return 0;
        }
        inputResetGuard(chr);
    }
    return -1;
}
