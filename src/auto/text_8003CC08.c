/* 0x8003CC08-0x8003DD68. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8000EBC4.h"
#include "auto/text_80010120.h"
#include "auto/text_80013F24.h"
#include "auto/text_80016DE4.h"
#include "auto/text_8001BE98.h"
#include "auto/text_8001E430.h"
#include "auto/text_80021D60.h"
#include "auto/text_800225B0.h"
#include "auto/text_80022DCC.h"
#include "auto/text_80022F58.h"
#include "auto/text_8002E124.h"
#include "auto/text_800315DC.h"
#include "auto/text_80036294.h"
#include "auto/text_80036D40.h"
#include "auto/text_800393D8.h"
#include "auto/text_8003A81C.h"
#include "auto/text_8003CC08.h"
#include "auto/text_8003DD68.h"
#include "auto/text_800415EC.h"
#include "auto/text_80041CD8.h"
#include "auto/text_80042844.h"
#include "auto/text_8006BEF8.h"
#include "auto/text_8008DFB4.h"
#include "auto/text_800B3848.h"
#include "game/d_put.h"
#include "game/gl_shad.h"
#include "stdio.h"
#include "string.h"

void chrInitWork(Chr *p, Player *player, ScrTask *script, s32 unused3) {
    p->chrState = 1;
    p->step = 0;
    p->mode = 0;
    p->form = 0;
    p->unk28 = 0x64;
    p->player = NULL;
    p->script = script;
    p->enemyScript = NULL;
    p->enemy = NULL;
    p->cpu = NULL;
    if (player != NULL) {
        p->index = player->index;
        p->mode = player->mode;
        p->control = player->control;
        p->playerId = player->index;
        p->type = player->chr;
        p->body = player->color;
        p->chrFlags = player->chrFlags;
        p->unk28 = player->life;
        p->player = player;
    }
    p->forms[0].model = NULL;
    p->forms[0].hitSetA = NULL;
    p->forms[0].hitSetB = NULL;
    p->forms[0].bodySet = NULL;
    p->forms[0].unk8 = 0;
    p->forms[0].motion = NULL;
    p->forms[1].model = NULL;
    p->forms[1].hitSetA = NULL;
    p->forms[1].hitSetB = NULL;
    p->forms[1].bodySet = NULL;
    p->forms[1].unk8 = 0;
    p->forms[1].motion = NULL;
    p->forms[2].model = NULL;
    p->forms[2].hitSetA = NULL;
    p->forms[2].hitSetB = NULL;
    p->forms[2].bodySet = NULL;
    p->forms[2].unk8 = 0;
    p->forms[2].motion = NULL;
    p->forms[3].model = NULL;
    p->forms[3].hitSetA = NULL;
    p->forms[3].hitSetB = NULL;
    p->forms[3].bodySet = NULL;
    p->forms[3].unk8 = 0;
    p->forms[3].motion = NULL;
    p->formFlags = 0;
    p->curForm = NULL;
    p->model = NULL;
    p->motion = NULL;
}

void *chrCreateForPlayer(Player *player, s32 unused1) {
    u8 path[0x100];
    Chr *r31;
    ScrTask *r30;
    assetMakePath((char *) path, 1, player->chr, 0, 0, "");
    if (player->chr == 0) {
        return NULL;
    }
    switch (player->index) {
    case 0:
        assetSetDefaultFlags(0x04002000);
        break;
    case 1:
        assetSetDefaultFlags(0x08002000);
        break;
    case 2:
        assetSetDefaultFlags(0x10002000);
        break;
    case 3:
        assetSetDefaultFlags(0x20002000);
        break;
    }
    r30 = scrCreate((s32) path, 0xD, 0);
    assetSetDefaultFlags(0);
    if (r30 == NULL) {
        return r30;
    }
    r31 = (Chr *)SCR_MAIN(&r30->script)->script.globals;
    memset(r31, 0, sizeof(Chr));
    gameWork.chrs[player->index] = r31;
    player->fighter = r31;
    chrInitWork(r31, player, r30, unused1);
    return r30;
}

void *chrCreate(s32 index, s32 control, s32 type, s32 body, s32 chrFlags, s32 life, s32 mode) {
    u8 path[0x100];
    Chr *r24;
    ScrTask *r23;
    assetMakePath((char *) path, 1, type, 0, 0, "");
    if (type == 0) {
        return NULL;
    }
    switch (index) {
    case 0:
        assetSetDefaultFlags(0x04002000);
        break;
    case 1:
        assetSetDefaultFlags(0x08002000);
        break;
    case 2:
        assetSetDefaultFlags(0x10002000);
        break;
    case 3:
        assetSetDefaultFlags(0x20002000);
        break;
    }
    r23 = scrCreate((s32) path, 0xD, 0);
    assetSetDefaultFlags(0);
    if (r23 == NULL) {
        return r23;
    }
    r24 = (Chr *)SCR_MAIN(&r23->script)->script.globals;
    memset(r24, 0, sizeof(Chr));
    gameWork.chrs[index] = r24;
    chrInitWork(r24, 0, r23, 0);
    r24->index = index;
    r24->mode = mode;
    r24->control = control;
    r24->playerId = index;
    r24->type = type;
    r24->body = body;
    r24->chrFlags = chrFlags;
    r24->unk28 = life;
    return r23;
}

void chrInitRound(Chr *p, s32 mode) {
    if (mode == 0) {
        p->form = 0;
    } else if (p->effectFlags & 0x8000) {
        if (p->form / 16 == 3) {
            chrEndBeast(p, 0x33, 0);
        } else {
            p->pendingBeast = 0;
            p->beast = 0;
            p->form = 0;
        }
    }
    p->chrState &= 0x206007;
    inputInit(p, mode);
    chrClearState(p, mode);
    lifeInit(p, mode);
    chrInitHit(p, mode);
    cpuCreate(p, mode);
    if (!(p->chrState & 4)) {
        cmdSetScript(p, 0);
        cmdSetList(p, 0);
        p->loseCount = 0;
        if (gameWork.mode == 8 || gameWork.mode == 9) {
            p->loseCount = gameWork.players[p->index].loseCount;
        }
    }
    moveInit(p, mode);
    if (p->form / 16 == 3) {
        chrEndBeast(p, 0x33, 0);
    } else {
        chrSetForm(p, -1);
    }
    if (p->loseCount + 1 >= gameWork.winsNeeded) {
        p->chrState |= 0x4000;
    }
    p->rateFrom = 0.0f;
    p->rateTo = 0.0f;
    p->rateScale = 0.0f;
    p->trailKind = -1;
    p->trailStart = -1;
    p->trailEnd = -1;
    p->trailLength = -1;
    p->voice = -1;
    p->voiceTime = -1;
    p->damageVoice = -1;
    p->attackVoice = -1;
    p->attackVoiceTime = 0;
    p->chrState |= 4;
}

void chrUpdateInput(Chr *chr, s32 unused1) {
    Model *p;
    int i;
    for (i = 0; i < 4; i++) {
        p = chr->forms[i].model;
        if (p != NULL) {
            p->flags |= 1;
        }
    }
    moveUpdateTarget(chr, 0);
    inputUpdate(chr, chrGetPadHeld(chr, 0));
    inputUpdateTimers(chr, 0);
    inputUpdateHistory(chr, 0);
    chrUpdateInputTimers(chr, 0);
    cmdUpdate(chr, 0);
    spAtkUpdate(chr, 0);
    chrCheckGround(chr, 0);
    chr->chrState &= ~0x200;
}

void chrUpdateAction(Chr *chr, s32 unused1) {
    s32 knockedOut;
    s32 oldStateFlags;

    oldStateFlags = chr->stateFlags;
    chrCheckRingOut(chr, 0);
    throwUpdate(chr, 0);
    knockedOut = lifeUpdate(chr, 0);
    moveUpdateTurn(chr, 0);
    chrUpdateEnemyFlags(chr, 0);
    chrDecideAction(chr, 0);
    chrPlayDamageVoice(chr, oldStateFlags, knockedOut);
}

void chrUpdateMotion(Chr *chr, s32 unused1) {
    chrUpdateTimers(chr, 0);
    gaugeAddMiss(chr, 0);
    moveUpdateSpeed(chr, 0);
    moveUpdateJump(chr, 0);
    moveApply(chr, 0);
    chr->chrState &= ~0x400;
}

void chrUpdateModel(Chr *p, s32 arg1) {
    s16 disp;
    if (arg1 == 0) {
        modelUpdate(p->model);
        moveStoreDelta(p, 0);
        chrEnableCollision(p, 0);
    } else {
        *(u32 *) p->model &= ~1;
        disp = 0;
        switch (p->index) {
        case 0: disp = dbgOptions.disp[0]; break;
        case 1: disp = dbgOptions.disp[1]; break;
        case 2: disp = dbgOptions.disp[2]; break;
        case 3: disp = dbgOptions.disp[3]; break;
        }
        if (!(disp & 1)) {
            *(u32 *) p->model |= 1;
        }
        if (p->moveSetFlags & 2) {
            *(u32 *) p->model |= 1;
        }
        if (p->effectFlags & 0x400) {
            *(u32 *) p->model |= 1;
        }
    }
}

void chrUpdateContact(Chr *a, s32 unused1) {
    Chr *b = a->enemy;
    if (b != 0 && b->model != NULL) {
        if (!(a->chrState & 0x400) && !(b->chrState & 0x400)) {
            a->chrState |= 0x400;
            a->enemy->chrState |= 0x400;
            moveCheckLanding(a, 0);
            moveCheckLanding(a->enemy, 0);
            moveSnapToEnemy(a, 0);
            moveSnapToEnemy(a->enemy, 0);
            hitUpdate(a, 0);
            bodyPushApart(a, 0);
            wallUpdate(a, 0);
            if (a->actionFlags & 0x100) {
                if (!(a->damageFlags & 0x80000000)) {
                    a->damageFlags |= 0x80000000;
                }
            } else if (a->damageFlags & 0x80000000) {
                a->damageFlags &= 0x7FFFFFFF;
            }
            if (a->enemy->actionFlags & 0x100) {
                if (!(a->enemy->damageFlags & 0x80000000)) {
                    a->enemy->damageFlags |= 0x80000000;
                }
            } else if (a->enemy->damageFlags & 0x80000000) {
                a->enemy->damageFlags &= 0x7FFFFFFF;
            }
        }
    }
    moveUpdatePos(a, 0);
    chrUpdateLookTarget(a);
}

void fn_8003D618(s32 unused0, s32 unused1) {

}

void chrDebugPrint(Chr *chr, s32 unused1) {
    u32 v = 0;
    if (chr->index == 0) {
        v = dbgOptions.mess[0];
    }
    if (chr->index == 1) {
        v = dbgOptions.mess[1];
    }
    switch (v) {
    case 1:
        if (chr->index == 0) {
            fightPrint(gameWork.fight, 0);
        }
        if (chr->index == 1) {
            fightCamPrint(gameWork.fight->camera, 0);
        }
        break;
    case 2:
        movePrintPos(chr, 0);
        break;
    case 3:
        inputPrint(chr, 0);
        inputPrintHistory(chr, 0);
        break;
    case 4:
        movePrintSpeed(chr, 0);
        break;
    case 5:
        chrPrintSpAtk(chr, 0);
        chrPrintThrow(chr, 0);
        chrPrintJpAtk(chr, 0);
        break;
    case 6:
        cmdDebugPrint(chr, 0);
        break;
    case 7:
        chrPrintFlags(chr, 0);
        chrPrintFlags(chr, 1);
        chrPrintFlags(chr, 2);
        chrPrintFlags(chr, 3);
        chrPrintFlags(chr, 4);
        chrPrintFlags(chr, 5);
        dbgPrintf("PLRF%x ", chr->chrState);
        motPrintFlags(chr->motion);
        break;
    case 8:
        chrPrintAction(chr, 0);
        chrPrintTimers(chr, 0);
        dbgPrintf("flag%x id%d step%d mode%d cpu%x\n", chr->chrState, chr->index, chr->step, chr->mode, chr->control);
        dbgPrintf("plr_id%d type%d body%d beast%x lose%d\n", chr->playerId, chr->type, chr->body, chr->form, chr->loseCount);
        dbgPrintf("hflag%x weight%x mrate%x prate%x drate%x\n", chr->formFlags, chr->weight, chr->motionRate, chr->attackScale, chr->damageScale);
        break;
    case 9:
        chrPrintAttack(chr, 0);
        break;
    case 10:
        lifePrint(chr, 0);
        break;
    case 11:
        chrPrintHit(chr, 0);
        break;
    case 12:
        fn_80022EEC(chr, 0);
        break;
    case 13:
        motDebugPrint(chr->motion);
        break;
    case 14:
        chrPrintCombo(chr, 0);
        break;
    case 15:
        movePrintMtx(chr, 0);
        break;
    case 16:
        break;
    }
}

void chrFree(Chr *obj) {
    int i;
    if (obj->forms[0].model == obj->forms[3].model) {
        obj->forms[3].model = 0;
        obj->forms[3].motion = 0;
        obj->forms[3].hitSetA = 0;
        obj->forms[3].hitSetB = 0;
        obj->forms[3].bodySet = 0;
    }
    for (i = 0; i < 4; i++) {
        if (obj->forms[i].model != 0) {
            boneFree((Model *) obj->forms[i].model);
            modelFreeTree((Model *) obj->forms[i].model);
        }
        if (obj->forms[i].motion != 0) {
            heapFree(&mainHeap, obj->forms[i].motion);
        }
        if (obj->forms[i].hitSetA != 0) {
            colSetFree(obj->forms[i].hitSetA, &btlHitWork[2]);
        }
        if (obj->forms[i].hitSetB != 0) {
            colSetFree(obj->forms[i].hitSetB, &btlHitWork[2]);
        }
        if (obj->forms[i].bodySet != 0) {
            colSetFree(obj->forms[i].bodySet, &btlHitWork[0]);
        }
    }
    fn_80034204(obj);
    if (obj->hitSetA != NULL) {
        colSetFree(obj->hitSetA, &btlHitWork[2]);
    }
    if (obj->player != NULL) {
        obj->player->fighter = NULL;
    }
    gameWork.chrs[obj->index] = NULL;
}

/* gameGetChr (another file) is expanded in place here, so it was probably an inline in a header. GUESS */
static inline s32 gameGetChrInline(s32 idx) {
    return (s32) gameWork.chrs[idx];
}

s32 chrFindOther(Chr *chr, s32 n) {
    s32 res = 0;
    s32 cnt = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        Chr *p = gameWork.chrs[i];
        if (p != NULL && chr != p && (p->chrState & 1)) {
            if (n == 0 || ++cnt >= n) {
                res = gameGetChrInline(i);
                break;
            }
        }
    }
    return res;
}

s32 chrFindAttacker(Chr *chr, s32 n) {
    s32 res = 0;
    s32 cnt = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        Chr *p = gameWork.chrs[i];
        if (p != NULL && chr != p && (p->chrState & 1) && chr == p->enemy) {
            if (n == 0 || ++cnt >= n) {
                res = gameGetChrInline(i);
                break;
            }
        }
    }
    return res;
}

void chrSetEnemy(Chr *chr, Chr *enemy) {
    chr->enemy = enemy;
    if (enemy == NULL) {
        chr->enemyScript = NULL;
        return;
    }
    chr->enemyScript = enemy->script;
}

s32 chrCount(s32 unused) {
    s32 n = 0;
    s32 i;
    s32 **g = (s32 **)&gameWork;
    for (i = 0; i < 4; i++) {
        s32 *e = g[0x668 / 4 + i];
        if (e != NULL && (*e & 1)) n++;
    }
    return n;
}
