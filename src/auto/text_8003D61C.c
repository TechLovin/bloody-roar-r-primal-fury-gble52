/* 0x8003D61C-0x8003DD68. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_8000709C.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_80010120.h"
#include "auto/text_80013F24.h"
#include "auto/text_80016DE4.h"
#include "auto/text_8001BE98.h"
#include "auto/text_8001E430.h"
#include "auto/text_80022F58.h"
#include "auto/text_8002E124.h"
#include "auto/text_800315DC.h"
#include "auto/text_80036294.h"
#include "auto/text_800393D8.h"
#include "auto/text_8003AA6C.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003D61C.h"
#include "auto/text_800415EC.h"
#include "auto/text_80042844.h"
#include "auto/text_800B3848.h"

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
            fightPrint(*(void **)((u8 *)&gameWork + 0x664), 0);
        }
        if (arg0->index == 1) {
            fightCamPrint(*(void **)(*(u8 **)((u8 *)&gameWork + 0x664) + 0x30), 0);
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
        motPrintFlags((u32 *) arg0->motion);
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
            colSetFree((G16 *) obj->forms[i].hitSetA, (O16 *) &btlHitWork[2]);
        }
        if (obj->forms[i].hitSetB != 0) {
            colSetFree((G16 *) obj->forms[i].hitSetB, (O16 *) &btlHitWork[2]);
        }
        if (obj->forms[i].bodySet != 0) {
            colSetFree((G16 *) obj->forms[i].bodySet, (O16 *) &btlHitWork[0]);
        }
    }
    fn_80034204(obj);
    if (obj->hitSetA != NULL) {
        colSetFree((G16 *) obj->hitSetA, (O16 *) &btlHitWork[2]);
    }
    if ((D8A4_Sub *) obj->player != 0) {
        ((D8A4_Sub *) obj->player)->unk28 = 0;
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
    arg0->enemyScript = (u8 *) (s32) arg1->script;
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
