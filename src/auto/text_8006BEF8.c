/* 0x8006BEF8-0x8006D608. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_8000709C.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000B108.h"
#include "auto/text_8000C85C.h"
#include "auto/text_8000DDBC.h"
#include "auto/text_8000EBC4.h"
#include "auto/text_80017E34.h"
#include "auto/text_80022F58.h"
#include "auto/text_8006BEF8.h"
#include "auto/text_8008DFB4.h"
#include "auto/text_800B083C.h"
#include "game/d_put.h"
#include "string.h"

typedef u32 *(*ScrOp)(Script *script, ScrThread *thread, u32 *pc);

void scrInit(ScrTask *task, s32 code, s32 asset, s32 offset);
extern s32 scrTask();
s32 unlockRun(s32 unused0) {
    char *str = 0;
    s32 cnt = 0;
    s32 a = -1;
    s32 b = -1;
    u32 in = gameWork.f688;
    u32 *fl;
    u32 f;
    s32 *state;
    SysWork *d;

    if (in == 0) {
        return 0;
    }
    fl = &optionData.unlockedChrs;
    f = *fl;
    if (!(f & 4)) {
        if (in & 2) {
            *fl |= 4;
            a = 0;
        }
    } else if (!(f & 8) && (f & 4)) {
        if (in & 4) {
            *fl |= 8;
            a = 1;
        }
    } else if (!(f & 1) && (f & 8)) {
        if (in & 8) {
            *fl |= 1;
            a = 2;
        }
    } else if (!(f & 2) && (f & 1)) {
        if (in & 0x10) {
            *fl |= 2;
            a = 3;
        }
    } else if (!(f & 0x10) && (f & 2)) {
        if (in & 0x20) {
            *fl |= 0x10;
            a = 4;
        }
    }
    if (in & 1) {
        s16 *cp = &optionData.nextUnlock;
        s32 next;
        b = next = *cp;
        if (next >= 0) {
            (*cp)++;
            switch (b) {
            case 0: optionData.unlockedModes |= 1; break;
            case 1: optionData.unlockedModes |= 2; break;
            case 2: optionData.unlockedCheats |= 2; break;
            case 3: optionData.unlockedCheats |= 1; break;
            case 4: optionData.unlockedCheats |= 4; break;
            case 5: optionData.unlockedCheats |= 8; break;
            case 6: optionData.unlockedCheats |= 0x20; break;
            case 7: optionData.unlockedCheats |= 0x10; break;
            case 8: optionData.unlockedCheats |= 0x40; break;
            case 9: optionData.unlockedCheats |= 0x80; break;
            case 10: optionData.unlockedCheats |= 0x100; break;
            case 11: optionData.unlockedCheats |= 0x200; break;
            case 12: optionData.unlockedCheats |= 0x400; break;
            case 13: optionData.unlockedCheats |= 0x800; break;
            case 14: optionData.unlockedCheats |= 0x1000; break;
            case 15: optionData.unlockedCheats |= 0x2000; break;
            default:
                *cp = -1;
                b = -1;
                break;
            }
        }
    }
    if (a < 0 && b < 0) {
        return 0;
    }
    {
        s32 ioff;
        aramFileSetCacheFlags(0x2000);
        ioff = packOpen("fpack/game0003.fpk", 0);
        texIdSet(txgLoad((s32)"game/0160.txg", 0x800), 0x69);
        packClose(ioff);
    }
    aramFileSetCacheFlags(0);
    d = &sysWork;
    state = &d->result;
    d->result = 0;
    d->unk50 = 0;
    while (*state >= 0) {
        d->padCount = 0;
        frameWait();
        sysCheckReset();
        padUpdate();
        switch (*state) {
        case 0:
            *state = *state + 1;
            cnt = 0;
        case 1:
            if (a < 0) {
                *state = 0xb;
            } else {
                switch (a) {
                case 0: str = "You've unlocked GANESHA and\nthe INDIAN PALACE stage!\n"; break;
                case 1: str = "You've unlocked CRONOS and\nthe EVIL LABORATORY stage!\n"; break;
                case 2: str = "You've unlocked KOHRYU!\n"; break;
                case 3: str = "You've unlocked URANUS and\nthe CHAOS LABORATORY stage!\n"; break;
                default: a = 0; break;
                }
                if (cnt == 0) {
                    sndRequest(0x300, 1, 0x7f00, 0);
                    fadeFromTo(0, 255.0f, 0.0f, 12.0f);
                    fadeFromTo(1, 0.0f, 0.0f, 0.0f);
                    fadeStart(0, 4);
                }
                if ((fadeGetDone() & 1) && (padAll.pressed & 0x100)) {
                    sndRequest(0x300, 6, 0x7f00, 0);
                    *state = 2;
                    cnt = 0;
                } else {
                    cnt++;
                }
            }
            break;
        case 2:
            if (cnt == 0) {
                fadeFromTo(0, 0.0f, 255.0f, 12.0f);
                fadeFromTo(1, 0.0f, 0.0f, 0.0f);
                fadeSetHold(0);
                fadeStart(0, 0);
            }
            cnt++;
            if (fadeGetDone() & 1) {
                *state = 0xb;
                cnt = 0;
            }
            break;
        case 0xb:
            if (b < 0) {
                *state = 0xf0;
            } else {
                switch (b) {
                case 0: str = "You've unlocked the MOVIE PLAYER!\n"; break;
                case 1: str = "You've unlocked COM BATTLE mode!\n"; break;
                case 2: str = "You've unlocked a CHEAT!\nPlay as a kid in KIDS MODE!\n"; break;
                case 3: str = "You've unlocked a CHEAT!\nGet a big head in KIDS MODE!\n"; break;
                case 4: str = "You've unlocked a CHEAT!\nGet super buff in KIDS MODE!\n"; break;
                case 5: str = "You've unlocked a CHEAT!\nEliminate all walls on the CHEATS menu!\n"; break;
                case 6: str = "You've unlocked a CHEAT!\nWeaken all walls on the CHEATS menu!\n"; break;
                case 7: str = "You've unlocked a CHEAT!\nBreak walls only in the FINAL ROUND!\n"; break;
                case 8: str = "You've unlocked a CHEAT!\nSlow down the action on the CHEATS menu!\n"; break;
                case 9: str = "You've unlocked a CHEAT!\nSpeed things up on the CHEATS menu!\n"; break;
                case 10: str = "You've unlocked a CHEAT!\nBetter play fast in NO BLOCKING MODE!\n"; break;
                case 11: str = "You've unlocked a CHEAT!\nAre you ready to play at MAX DIFFICULTY!?\n"; break;
                case 12: str = "You've unlocked a CHEAT!\nOne hit will knock you down\nin KNOCK DOWN BATTLE MODE!\n"; break;
                case 13: str = "You've unlocked a CHEAT!\nPlay as a human in HUMAN MODE!\n"; break;
                case 14: str = "You've unlocked a CHEAT!\nFight like an animal in BEAST MODE!\n"; break;
                case 15: str = "You've unlocked a CHEAT!\nGo wild and fight in HYPER MODE!\n"; break;
                default: b = 0; break;
                }
                if (cnt == 0) {
                    sndRequest(0x300, 1, 0x7f00, 0);
                    fadeFromTo(0, 255.0f, 0.0f, 12.0f);
                    fadeFromTo(1, 0.0f, 0.0f, 0.0f);
                    fadeStart(0, 4);
                }
                if ((fadeGetDone() & 1) && (padAll.pressed & 0x100)) {
                    sndRequest(0x300, 6, 0x7f00, 0);
                    *state = 0xc;
                    cnt = 0;
                } else {
                    cnt++;
                }
            }
            break;
        case 0xc:
            if (cnt == 0) {
                fadeFromTo(0, 0.0f, 255.0f, 12.0f);
                fadeFromTo(1, 0.0f, 0.0f, 0.0f);
                fadeSetHold(0);
                fadeStart(0, 0);
            }
            cnt++;
            if (fadeGetDone() & 1) {
                *state = 0xf0;
            }
            break;
        case 0xf0:
            *state = 0xf1;
        case 0xf1:
            *state = -1;
            break;
        }
        if (*state > 0 && *state < 0xf0) {
            textPutColor(-1);
            textPutFlagsOr(0x13);
            textPutSize(0x18, 0x18);
            textPutPos(0x10, 0x96);
            if (str != 0) {
                textPutString(str);
            }
            textPutSize(0x16, 0x16);
            textPutPos(0x10, 0x12c);
            textPutString("Press the A Button.\n");
            textPutFlagsAnd(-4);
            textPutFlagsAnd(-0x31);
            spriteBeginCentered(0x69, 4);
            spriteCurSetTex(0, 0, 0);
            spriteCurSetPos(0x140, 0xf0);
            spriteCurSetColor(0x841f00ff);
            spriteCurSetSize(0x280, 0x1e0);
            spriteCurClear();
        }
        taskRunAll();
        frameDraw();
    }
    return 1;
}

ScrTask *scrCreateFrom(s32 code, s32 offset, s32 list, s32 arg) {
    ScrTask *p = (ScrTask *)taskCreate(list, scrTask, sizeof(ScrTask));
    if (p == NULL) {
        return NULL;
    }
    p->state = 0;
    p->arg = arg;
    scrInit(p, code, 0, offset);
    return p;
}

ScrTask *scrCreateFromFirst(s32 code, s32 offset, s32 list, s32 arg) {
    ScrTask *p = (ScrTask *)taskCreateFirst(list, scrTask, sizeof(ScrTask));
    if (p == NULL) {
        return NULL;
    }
    p->state = 0;
    p->arg = arg;
    scrInit(p, code, 0, offset);
    return p;
}

ScrTask *scrCreate(s32 path, s32 list, s32 arg) {
    ScrTask *p = (ScrTask *)taskCreate(list, scrTask, sizeof(ScrTask));
    char *q;
    if (p == NULL) {
        return NULL;
    }
    p->state = 0;
    p->arg = arg;
    q = (char *) assetLoad(path, 0x10);
    if (q == NULL) {
        taskDelete(p);
        return NULL;
    }
    scrInit(p, *(s32 *)(q + 0x3C), (s32)q, 0);
    return p;
}

ScrTask *scrCreateFirst(s32 path, s32 list, s32 arg) {
    ScrTask *p = (ScrTask *)taskCreateFirst(list, scrTask, sizeof(ScrTask));
    char *q;
    if (p == NULL) {
        return NULL;
    }
    p->state = 0;
    p->arg = arg;
    q = (char *) assetLoad(path, 0x10);
    if (q == NULL) {
        taskDelete(p);
        return NULL;
    }
    scrInit(p, *(s32 *)(q + 0x3C), (s32)q, 0);
    return p;
}

void scrAlloc(Script *script, s32 threadCount, s32 globalCount, s32 stackSize);
void scrInit(ScrTask *task, s32 code, s32 asset, s32 offset) {
    s32 *p = (s32 *)(code + offset);
    Script *script = &task->script;
    ScrMain *main;
    int i;
    script->code = code;
    script->asset = (u32 *)asset;
    scrAlloc(script, p[0], p[1], p[2]);
    for (i = 1; i < script->threadCount; i++) {
        script->threads[i].sp = script->stacks + script->stackSize * (script->threadCount - i);
    }
    main = SCR_MAIN(script);
    for (i = 0; i < 0x17; i++) {
        ((s32 *)main)[i] = 0;
    }
    main->task = task;
    main->script.size = script->size;
    main->script.threadCount = script->threadCount;
    main->script.globalCount = script->globalCount;
    main->script.stackSize = script->stackSize;
    main->script.threads = script->threads;
    main->script.globals = script->globals;
    main->script.stacks = script->stacks;
    main->script.asset = script->asset;
    main->script.code = script->code;
    main->speed = 0x100;
    script->threads[1].pc = (u32 *)(p + 4);
}

void scrAlloc(Script *script, s32 threadCount, s32 globalCount, s32 stackSize) {
    script->threadCount = threadCount + 1;
    script->globalCount = globalCount;
    script->stackSize = stackSize;
    script->size = script->globalCount + ((u32)(script->threadCount * sizeof(ScrThread)) >> 2) + script->stackSize * (script->threadCount - 1);
    script->threads = (ScrThread *)heapAlloc((Blk **) mainHeap, script->size << 2);
    script->globals = (s32 *)((char *)script->threads + ((script->threadCount * sizeof(ScrThread)) & ~3));
    script->stacks = script->globals + script->globalCount;
    memset(script->threads, 0, (script->threadCount * sizeof(ScrThread)) & ~3);
}

void scrDebugPrint(Script *script, s32 arg1) {
    ScrMain *main = SCR_MAIN(script);
    if (main->unk30 <= 0 && (main->flags & 4)) {
        dbgPrintf((const char *)arg1);
    }
}

void fn_8006CB4C(void) {

}

void fn_8006CB50(void) {

}

static u8 scrHandlers[220] = {
    0x80, 0x06, 0xD6, 0x08, 0x80, 0x06, 0xD7, 0xD0, 0x80, 0x06, 0xE1, 0xB0, 0x80, 0x06, 0xE5, 0xC0,
    0x80, 0x06, 0xE7, 0x1C, 0x80, 0x06, 0xED, 0xD4, 0x80, 0x06, 0xF5, 0x1C, 0x80, 0x06, 0xFB, 0xD8,
    0x80, 0x07, 0x02, 0xD0, 0x80, 0x07, 0x08, 0x94, 0x80, 0x07, 0x11, 0xC8, 0x80, 0x07, 0x15, 0x3C,
    0x80, 0x07, 0x20, 0x70, 0x80, 0x07, 0x25, 0x3C, 0x80, 0x07, 0x25, 0x44, 0x80, 0x07, 0x28, 0x14,
    0x80, 0x07, 0x2E, 0x4C, 0x80, 0x07, 0x34, 0xE4, 0x80, 0x07, 0x37, 0x2C, 0x80, 0x07, 0x3F, 0x58,
    0x80, 0x07, 0x48, 0x80, 0x80, 0x07, 0x57, 0xE0, 0x80, 0x07, 0x59, 0x20, 0x80, 0x07, 0x5B, 0xA4,
    0x80, 0x07, 0x5C, 0x84, 0x80, 0x07, 0x5D, 0x74, 0x80, 0x07, 0x62, 0xAC, 0x80, 0x07, 0x68, 0xF8,
    0x80, 0x07, 0x6A, 0x38, 0x80, 0x07, 0xBD, 0xA4, 0x80, 0x07, 0xC0, 0x98, 0x80, 0x07, 0xC1, 0x70,
    0x80, 0x07, 0xC4, 0x04, 0x80, 0x07, 0xC6, 0xD4, 0x80, 0x07, 0xD4, 0x68, 0x80, 0x07, 0xDB, 0xE8,
    0x80, 0x07, 0xE0, 0x84, 0x80, 0x08, 0x11, 0xF4, 0x80, 0x08, 0x13, 0xF0, 0x80, 0x07, 0x6B, 0x40,
    0x80, 0x07, 0x73, 0xBC, 0x80, 0x07, 0x7A, 0x1C, 0x80, 0x07, 0x7E, 0x88, 0x80, 0x07, 0x88, 0x84,
    0x80, 0x07, 0xBD, 0x7C, 0x80, 0x07, 0xBD, 0x84, 0x80, 0x07, 0xBD, 0x8C, 0x80, 0x07, 0xBD, 0x94,
    0x80, 0x07, 0xBD, 0x9C, 0x80, 0x07, 0x8A, 0x50, 0x80, 0x07, 0x92, 0x84, 0x80, 0x07, 0x98, 0x9C,
    0x80, 0x07, 0xA3, 0x88, 0x80, 0x07, 0xA8, 0x04, 0x00, 0x00, 0x00, 0x00,
};

s32 scrGetGlobal(s32 c, s32 *out, s32 r5) {
    switch (c) {
    case 0x30: *out = (s32)(u8 *)&sysWork; break;
    case 0x32: *out = (s32)padStates; break;
    case 0x33: *out = (s32)&padAll; break;
    case 0x34: *out = (s32)videoConfig; break;
    case 0x39: *out = (s32)&optionData; break;
    case 0x3A: *out = (s32)dbgOptions; break;
    case 0x3B: *out = (s32)pauseState; break;
    case 0x3C: *out = (s32)&gameWork; break;
    case 0x3E: *out = r5 + 4; r5 += 8; break;
    case 0x3F: r5 += 4; *out = r5; break;
    }
    return r5;
}

u32 *scrGetOperand(Script *script, ScrThread *thread, s32 **out, u32 *pc) {
    s32 idx = pc[0] & 0xFF;
    if (idx & 0x40) {
        idx = idx & 0x3F;
        if (idx < 0x18) {
            *(s32 *)out = ((s32 *)thread)[idx];
        } else if (idx < 0x30) {
            *(s32 *)out = (*(s32 **)&script->threads + idx)[-24];
        } else {
            scrGetGlobal(idx, (s32 *)out, (s32)(pc + 1));
        }
        *(s32 *)out += pc[1];
        pc += 2;
    } else if (idx & 0x80) {
        u32 w;
        s32 r5;
        idx = idx & 0x3F;
        if (idx < 0x18) {
            *(s32 *)out = ((s32 *)thread)[idx];
        } else if (idx < 0x30) {
            *(s32 *)out = (*(s32 **)&script->threads + idx)[-24];
        } else {
            scrGetGlobal(idx, (s32 *)out, (s32)(pc + 1));
        }
        w = pc[1];
        if ((s32)(w & 0xFFFF) < 0x18) {
            r5 = ((s32 *)thread)[w & 0xFFFF];
        } else {
            r5 = (*(s32 **)&script->threads + (w & 0xFFFF))[-24];
        }
        r5 += (s32)w >> 16;
        pc += 2;
        *(s32 *)out += r5;
    } else if (idx < 0x18) {
        *(s32 *)out = (s32)((s32 *)thread + idx);
        pc += 1;
    } else if (idx < 0x30) {
        *(s32 *)out = (s32)(*(s32 **)&script->threads + (idx - 0x18));
        pc += 1;
    } else {
        pc = (u32 *)(scrGetGlobal(idx, (s32 *)out, (s32)pc) + 4);
    }
    return pc;
}

u32 *scrGetTwoOperands(Script *script, ScrThread *thread, s32 **out1, s32 **out2, u32 *pc) {
    s32 idx = (pc[0] >> 8) & 0xFF;
    u32 w;
    s32 r5;
    if (idx & 0x40) {
        idx = idx & 0x3F;
        if (idx < 0x18) {
            *(s32 *)out1 = ((s32 *)thread)[idx];
        } else if (idx < 0x30) {
            *(s32 *)out1 = (*(s32 **)&script->threads + idx)[-24];
        } else {
            scrGetGlobal(idx, (s32 *)out1, (s32)(pc + 1));
        }
        *(s32 *)out1 += pc[1];
        pc += 2;
        idx = pc[0] >> 24;
    } else if (idx & 0x80) {
        idx = idx & 0x3F;
        if (idx < 0x18) {
            *(s32 *)out1 = ((s32 *)thread)[idx];
        } else if (idx < 0x30) {
            *(s32 *)out1 = (*(s32 **)&script->threads + idx)[-24];
        } else {
            scrGetGlobal(idx, (s32 *)out1, (s32)(pc + 1));
        }
        w = pc[1];
        if ((s32)(w & 0xFFFF) < 0x18) {
            r5 = ((s32 *)thread)[w & 0xFFFF];
        } else {
            r5 = (*(s32 **)&script->threads + (w & 0xFFFF))[-24];
        }
        r5 += (s32)w >> 16;
        pc += 2;
        *(s32 *)out1 += r5;
        idx = pc[0] >> 24;
    } else if (idx < 0x18) {
        *(s32 *)out1 = (s32)((s32 *)thread + idx);
        idx = pc[0] & 0xFF;
    } else if (idx < 0x30) {
        *(s32 *)out1 = (s32)(*(s32 **)&script->threads + (idx - 0x18));
        idx = pc[0] & 0xFF;
    } else {
        pc = (u32 *)scrGetGlobal(idx, (s32 *)out1, (s32)pc);
        idx = pc[1] >> 24;
        pc += 1;
    }
    if (idx & 0x40) {
        idx = idx & 0x3F;
        if (idx < 0x18) {
            *(s32 *)out2 = ((s32 *)thread)[idx];
        } else if (idx < 0x30) {
            *(s32 *)out2 = (*(s32 **)&script->threads + idx)[-24];
        } else {
            scrGetGlobal(idx, (s32 *)out2, (s32)(pc + 1));
        }
        *(s32 *)out2 += pc[1];
        pc += 2;
    } else if (idx & 0x80) {
        idx = idx & 0x3F;
        if (idx < 0x18) {
            *(s32 *)out2 = ((s32 *)thread)[idx];
        } else if (idx < 0x30) {
            *(s32 *)out2 = (*(s32 **)&script->threads + idx)[-24];
        } else {
            scrGetGlobal(idx, (s32 *)out2, (s32)(pc + 1));
        }
        w = pc[1];
        if ((s32)(w & 0xFFFF) < 0x18) {
            r5 = ((s32 *)thread)[w & 0xFFFF];
        } else {
            r5 = (*(s32 **)&script->threads + (w & 0xFFFF))[-24];
        }
        r5 += (s32)w >> 16;
        pc += 2;
        *(s32 *)out2 += r5;
    } else if (idx < 0x18) {
        *(s32 *)out2 = (s32)((s32 *)thread + idx);
        pc += 1;
    } else if (idx < 0x30) {
        *(s32 *)out2 = (s32)(*(s32 **)&script->threads + (idx - 0x18));
        pc += 1;
    } else {
        pc = (u32 *)(scrGetGlobal(idx, (s32 *)out2, (s32)pc) + 4);
    }
    return pc;
}

u32 *scrRunExit();
s32 scrTask(ScrTask *p, s32 flags) {
    if (flags != 0) {
        scrSendMessage(&p->script, p->arg, (u32 *)flags);
        if (flags & 1) {
            if (!(SCR_MAIN(&p->script)->flags & 8)) {
                p->state = 0xF0;
            }
            return 1;
        }
        if (flags & 0x200) {
            return 1;
        }
        return 0;
    }
    if (p->state != 0xF0 && scrRun(&p->script, p->arg) == 0) {
        p->state = 0xF0;
    }
    if (p->state == 0xF0) {
        scrRunExit(&p->script, (u32 *)p->arg);
        if (p->script.asset != NULL && !(*p->script.asset & 0x30000)) {
            assetFree(p->script.asset);
        }
        p->script.asset = NULL;
        p->script.code = 0;
        if (p->script.threads != NULL) {
            heapFree((Blk **) mainHeap, (Blk *) ((s32)p->script.threads));
        }
        p->script.threads = NULL;
        taskDelete(p);
    }
    return 0;
}

int scrRun(Script *script) {
    ScrMain *ctx = SCR_MAIN(script);
    ScrOp *tbl = (ScrOp *) scrHandlers;
    ScrThread *slot;
    u32 *h;
    s32 i;
    s32 count = 0;

    if (ctx->eventMask != 0) {
        ctx->event = 0;
        if (ctx->eventMask & 0x400) {
            ctx->u.timers[0]--;
            if (ctx->u.timers[0] == 0) ctx->event = 0x400;
        }
        if (ctx->eventMask & 0x800) {
            ctx->u.timers[1]--;
            if (ctx->u.timers[1] == 0) ctx->event = 0x800;
        }
        if (ctx->eventMask & 0x1000) {
            ctx->u.timers[2]--;
            if (ctx->u.timers[2] == 0) ctx->event = 0x1000;
        }
        SCR_MAIN(script)->current = -0xFFFF;
        ctx = SCR_MAIN(script);
        slot = (ScrThread *)ctx + 1;
        if (ctx->event != 0 && (h = ctx->handler) != 0) {
            do {
                h = tbl[*h >> 24](script, slot, h);
            } while (h != 0);
            SCR_MAIN(script)->event = 0;
        }
    }
    ctx = SCR_MAIN(script);
    slot = (ScrThread *)ctx + 1;
    h = slot->frameCode;
    if (h != 0) {
        ctx->current = -0x1FFFF;
        do {
            h = tbl[*h >> 24](script, slot, h);
        } while (h != 0);
    }
    for (i = 1; i < script->threadCount; i++) {
        ctx = SCR_MAIN(script);
        slot = (ScrThread *)ctx + i;
        if ((ctx->flags & 1) && pauseState[0] != 0) {
            count++;
        } else {
            h = slot->pc;
            if (h != 0) {
                count++;
                if (slot->wait <= 0 || (slot->wait -= ctx->speed, slot->wait / 256 <= 0)) {
                    SCR_MAIN(script)->current = i;
                    while (TRUE) {
                        h = tbl[*h >> 24](script, slot, h);
                        if (h == 0) {
                            if (slot->pc == 0) count--;
                            break;
                        }
                        slot->pc = h;
                    }
                }
            }
        }
        if (i != 1) {
            h = slot->frameCode;
            if (h != 0) {
                SCR_MAIN(script)->current = i - 0x20000;
                do {
                    h = tbl[*h >> 24](script, slot, h);
                } while (h != 0);
            }
        }
    }
    SCR_MAIN(script)->frame++;
    return count;
}

static inline u32 *runCommands(Script *script, ScrThread *slot, u32 *cmd) {
    do {
        cmd = (*(ScrOp *)(scrHandlers + ((*cmd >> 22) & 0x3FC)))(script, slot, cmd);
    } while (cmd != NULL);
    return cmd;
}

s32 scrSendMessage(Script *script, s32 unused1, u32 *message) {
    ScrMain *main = SCR_MAIN(script);
    ScrThread *slot;
    s32 saved;
    s32 *current;
    if (main->flags & 0x10) {
        return 0;
    }
    main->message = (s32)message;
    main->event = 0;
    if ((u32)main->eventMask & 0x100) {
        main->event = 0x100;
        main = SCR_MAIN(script);
        slot = (ScrThread *)main + 1;
        if ((message = main->handler) != NULL) {
            current = &main->current;
            saved = *current;
            *current = 0xFFFD0001;
            runCommands(script, slot, message);
            SCR_MAIN(script)->current = saved;
            return 1;
        }
    }
    return 0;
}

u32 *scrRunExit(Script *script) {
    ScrMain *ctx = SCR_MAIN(script);
    ScrThread *slot;
    u32 *h;

    ctx->event = 0;
    if (ctx->eventMask & 0x200) {
        ctx->event = 0x200;
        SCR_MAIN(script)->current = 0xFFFC0001;
        ctx = SCR_MAIN(script);
        slot = (ScrThread *)ctx + 1;
        if ((h = ctx->handler) != NULL) {
            h = runCommands(script, slot, h);
        }
    }
    return h;
}
