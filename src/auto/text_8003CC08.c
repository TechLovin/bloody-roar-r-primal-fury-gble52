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

void *chrCreateForPlayer(Player *player, s32 arg1) {
    u8 sp10[0x100];
    Chr *r31;
    ScrTask *r30;
    assetMakePath((char *) sp10, 1, player->chr, 0, 0, "");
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
    r30 = scrCreate((s32) sp10, 0xD, 0);
    assetSetDefaultFlags(0);
    if (r30 == NULL) {
        return r30;
    }
    r31 = (Chr *)SCR_MAIN(&r30->script)->script.globals;
    memset(r31, 0, sizeof(Chr));
    gameWork.chrs[player->index] = r31;
    player->fighter = r31;
    chrInitWork(r31, player, r30, arg1);
    return r30;
}

void *chrCreate(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    u8 sp24[0x100];
    Chr *r24;
    ScrTask *r23;
    assetMakePath((char *) sp24, 1, arg2, 0, 0, "");
    if (arg2 == 0) {
        return NULL;
    }
    switch (arg0) {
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
    r23 = scrCreate((s32) sp24, 0xD, 0);
    assetSetDefaultFlags(0);
    if (r23 == NULL) {
        return r23;
    }
    r24 = (Chr *)SCR_MAIN(&r23->script)->script.globals;
    memset(r24, 0, sizeof(Chr));
    gameWork.chrs[arg0] = r24;
    chrInitWork(r24, 0, r23, 0);
    r24->index = arg0;
    r24->mode = arg6;
    r24->control = arg1;
    r24->playerId = arg0;
    r24->type = arg2;
    r24->body = arg3;
    r24->chrFlags = arg4;
    r24->unk28 = arg5;
    return r23;
}

void chrInitRound(Chr *p, s32 arg1) {
    if (arg1 == 0) {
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
    inputInit(p, arg1);
    chrClearState(p, arg1);
    lifeInit(p, arg1);
    chrInitHit(p, arg1);
    cpuCreate(p, arg1);
    if (!(p->chrState & 4)) {
        cmdSetScript(p, 0);
        cmdSetList(p, 0);
        p->loseCount = 0;
        if (gameWork.mode == 8 || gameWork.mode == 9) {
            p->loseCount = gameWork.players[p->index].loseCount;
        }
    }
    moveInit(p, arg1);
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

void chrUpdateInput(Chr *arg0) {
    Model *p;
    int i;
    for (i = 0; i < 4; i++) {
        p = arg0->forms[i].model;
        if (p != NULL) {
            p->flags |= 1;
        }
    }
    moveUpdateTarget(arg0, 0);
    inputUpdate(arg0, chrGetPadHeld(arg0, 0));
    inputUpdateTimers(arg0, 0);
    inputUpdateHistory(arg0, 0);
    chrUpdateInputTimers(arg0, 0);
    cmdUpdate(arg0, 0);
    spAtkUpdate(arg0, 0);
    chrCheckGround(arg0, 0);
    arg0->chrState &= ~0x200;
}

void chrUpdateAction(Chr *arg0) {
    s32 temp_r31;
    s32 temp_r30;

    temp_r30 = arg0->stateFlags;
    chrCheckRingOut(arg0, 0);
    throwUpdate(arg0, 0);
    temp_r31 = lifeUpdate(arg0, 0);
    moveUpdateTurn(arg0, 0);
    chrUpdateEnemyFlags(arg0, 0);
    chrDecideAction(arg0, 0);
    chrPlayDamageVoice(arg0, temp_r30, temp_r31);
}

void chrUpdateMotion(Chr *arg0) {
    chrUpdateTimers(arg0, 0);
    gaugeAddMiss(arg0, 0);
    moveUpdateSpeed(arg0, 0);
    moveUpdateJump(arg0, 0);
    moveApply(arg0, 0);
    arg0->chrState &= ~0x400;
}

void chrUpdateModel(Chr *p, s32 arg1) {
    s16 var_r4;
    if (arg1 == 0) {
        modelUpdate(p->model);
        moveStoreDelta(p, 0);
        chrEnableCollision(p, 0);
    } else {
        *(u32 *) p->model &= ~1;
        var_r4 = 0;
        switch (p->index) {
        case 0: var_r4 = dbgOptions[0x14 / 2]; break;
        case 1: var_r4 = dbgOptions[0x16 / 2]; break;
        case 2: var_r4 = dbgOptions[0x18 / 2]; break;
        case 3: var_r4 = dbgOptions[0x1A / 2]; break;
        }
        if (!(var_r4 & 1)) {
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

void chrUpdateContact(Chr *a) {
    extern void moveSnapToEnemy();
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

void fn_8003D618(void) {

}

void chrDebugPrint(Chr *arg0) {
    u32 v = 0;
    if (arg0->index == 0) {
        v = dbgOptions[0x12];
    }
    if (arg0->index == 1) {
        v = dbgOptions[0x13];
    }
    switch (v) {
    case 1:
        if (arg0->index == 0) {
            fightPrint((s32 *) gameWork.fight, 0);
        }
        if (arg0->index == 1) {
            fightCamPrint((u8 *) gameWork.fight->camera, 0);
        }
        break;
    case 2:
        movePrintPos(arg0, 0);
        break;
    case 3:
        inputPrint(arg0, 0);
        inputPrintHistory(arg0, 0);
        break;
    case 4:
        movePrintSpeed(arg0, 0);
        break;
    case 5:
        chrPrintSpAtk(arg0, 0);
        chrPrintThrow(arg0, 0);
        chrPrintJpAtk(arg0, 0);
        break;
    case 6:
        cmdDebugPrint(arg0, 0);
        break;
    case 7:
        chrPrintFlags(arg0, 0);
        chrPrintFlags(arg0, 1);
        chrPrintFlags(arg0, 2);
        chrPrintFlags(arg0, 3);
        chrPrintFlags(arg0, 4);
        chrPrintFlags(arg0, 5);
        dbgPrintf("PLRF%x ", arg0->chrState);
        motPrintFlags(arg0->motion);
        break;
    case 8:
        chrPrintAction(arg0, 0);
        chrPrintTimers(arg0, 0);
        dbgPrintf("flag%x id%d step%d mode%d cpu%x\n", arg0->chrState, arg0->index, arg0->step, arg0->mode, arg0->control);
        dbgPrintf("plr_id%d type%d body%d beast%x lose%d\n", arg0->playerId, arg0->type, arg0->body, arg0->form, arg0->loseCount);
        dbgPrintf("hflag%x weight%x mrate%x prate%x drate%x\n", arg0->formFlags, arg0->weight, arg0->motionRate, arg0->attackScale, arg0->damageScale);
        break;
    case 9:
        chrPrintAttack(arg0, 0);
        break;
    case 10:
        lifePrint(arg0, 0);
        break;
    case 11:
        chrPrintHit(arg0, 0);
        break;
    case 12:
        fn_80022EEC(arg0, 0);
        break;
    case 13:
        motDebugPrint(arg0->motion);
        break;
    case 14:
        chrPrintCombo(arg0, 0);
        break;
    case 15:
        movePrintMtx(arg0, 0);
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
            heapFree((Blk **) mainHeap, (Blk *) obj->forms[i].motion);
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
static inline s32 gameGetChrInline(s32 arg0) {
    return ((s32 *)((u8 *)&gameWork + 0x668))[arg0];
}

s32 chrFindOther(Chr *arg0, s32 arg1) {
    s32 res = 0;
    s32 cnt = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        u32 p = ((u32 *)&gameWork)[0x19A + i];
        if (p != 0 && (u32) arg0 != p && (*(u32 *)p & 1)) {
            if (arg1 == 0 || ++cnt >= arg1) {
                res = gameGetChrInline(i);
                break;
            }
        }
    }
    return res;
}

s32 chrFindAttacker(Chr *arg0, s32 arg1) {
    s32 res = 0;
    s32 cnt = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        u32 p = ((u32 *)&gameWork)[0x19A + i];
        if (p != 0 && (u32) arg0 != p && (*(u32 *)p & 1) && (u32) arg0 == ((u32 *)p)[0x38 / 4]) {
            if (arg1 == 0 || ++cnt >= arg1) {
                res = gameGetChrInline(i);
                break;
            }
        }
    }
    return res;
}

void chrSetEnemy(Chr *arg0, Chr *arg1) {
    arg0->enemy = arg1;
    if (arg1 == NULL) {
        arg0->enemyScript = NULL;
        return;
    }
    arg0->enemyScript = arg1->script;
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
