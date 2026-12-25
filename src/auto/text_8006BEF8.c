/* 0x8006BEF8-0x8006D608. Original file name unknown; boundaries from constant pools. */
#include "common.h"

typedef struct Fn6D1D8Slot {
    s32 wait;
    u32 *unk4;
    u8 pad8[0x50];
    u32 *pc;
    u8 pad5C[4];
} Fn6D1D8Slot;
typedef struct Fn6D1D8Ctx {
    u8 pad0[4];
    s32 current;
    u32 flags;
    s32 event;
    s32 eventMask;
    u32 *handler;
    s32 unk18;
    s32 frame;
    s32 timer0;
    s32 timer1;
    s32 timer2;
    s32 speed;
} Fn6D1D8Ctx;
typedef struct Fn6D1D8Obj {
    u8 pad0[4];
    s32 threadCount;
    u8 pad8[8];
    Fn6D1D8Ctx *threads;
} Fn6D1D8Obj;
extern void textPutPos(s16, s16);
extern void textPutColor(u32);
extern void spriteCurSetColor(s32);
extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
s32 sndRequest(s32, s32, s32, s32);
void spriteBeginCentered(s16 arg0, s32 arg1);
void spriteCurSetTex(s8 a, s8 b, s8 c);
void spriteCurSetPos(s16 arg0, s16 arg1);
void spriteCurSetSize(s16 arg0, s16 arg1);
void spriteCurClear(void);
typedef struct Obj6C { s32 size, threadCount, globalCount, localCount; void *threads; char *globals; char *locals; s32 asset; s32 code; } Obj6C;
typedef struct Obj6D { s32 state; s32 arg; Obj6C ctx; } Obj6D;
typedef struct GSt { s32 pad0[4]; s32 mode; u8 pad14[0x40]; s32 playerMax; } GSt;
extern GSt gameWork;
extern s32 txgLoad(s32, s32);
extern u32 padAll[];
extern s32 aramFileSetCacheFlags(s32);
extern s32 packOpen(void *, s32);
extern s32 packClose(s32);
extern s32 texIdSet(s32, s32);
void *scrCreate(s32 arg0, s32 arg1, s32 arg2);
extern void scrInit(Obj6D *, s32, s32, s32);
extern s32 scrTask();
extern void *assetLoad(s32, s32);
extern u32 assetFree(u32 *);
extern char mainHeap[];
extern int heapAlloc();
s32 *taskCreate(s32, void *, s32);
extern s32 dbgPrintf(const char *, ...);
extern u8 sysWork[];
extern s16 optionData[];
extern s16 pauseState[];
extern s16 dbgOptions[];
u8 frameWait(void);
void frameDraw(void);
void *memset(void *, int, unsigned long);
void heapFree();
int heapAlloc();
s32 *taskCreateFirst(s32 arg0, void *arg1, s32 arg2);
s32 *taskCreate(s32 arg0, void *arg1, s32 arg2);
void taskRunAll(void);
void taskDelete();
s32 dbgPrintf(const char *fmt, ...);
void padUpdate(void);
void sysCheckReset(void);
extern void heapFree(void *, s32);
s32 aramFileSetCacheFlags(s32 arg0);
s32 packOpen(void *arg0, s32 flags);
s32 packClose(s32 arg0);
u32 assetFree(u32 *arg0);
void *assetLoad(s32 arg0, s32 flags);
s32 txgLoad(s32 arg0, s32 arg1);
extern s16 optionData[];
extern s16 dbgOptions[];
extern u8 padStates[];
extern void *memset(void *, int, u32);
extern void textPutPos(s16, s16);
extern void textPutColor(u32);
extern void fadeStart(s16, u16);
extern void fadeFromTo(u32, f32, f32, f32);
void textPutFlagsOr(u32);
void textPutColor(u32);
void textPutSize(u8, u8);
void textPutPos(s16, s16);
void textPutString(const char *);
void textPutFlagsAnd(u32);
extern s32 aramFileSetCacheFlags(s32);
extern s32 packOpen(void *, s32);
extern u8 videoConfig[];
s32 unlockRun(void)
{
    extern u8 fadeGetDone(void);
    extern void fadeSetHold(s32);
    u8 *gp = (u8 *)&gameWork;
    char *str = 0;
    s32 cnt = 0;
    s32 a = -1;
    s32 b = -1;
    u32 in = *(u32 *)(gp + 0x688);
    u32 *fl;
    u32 f;
    s32 *state;
    u8 *d;

    if (in == 0) {
        return 0;
    }
    fl = (u32 *)((u8 *)optionData + 0x24);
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
        s16 *cp = (s16 *)((u8 *)optionData + 0x58);
        s32 next;
        b = next = *cp;
        if (next >= 0) {
            (*cp)++;
            switch (b) {
            case 0: *(u32 *)((u8 *)optionData + 0x2c) |= 1; break;
            case 1: *(u32 *)((u8 *)optionData + 0x2c) |= 2; break;
            case 2: *(u32 *)((u8 *)optionData + 0x28) |= 2; break;
            case 3: *(u32 *)((u8 *)optionData + 0x28) |= 1; break;
            case 4: *(u32 *)((u8 *)optionData + 0x28) |= 4; break;
            case 5: *(u32 *)((u8 *)optionData + 0x28) |= 8; break;
            case 6: *(u32 *)((u8 *)optionData + 0x28) |= 0x20; break;
            case 7: *(u32 *)((u8 *)optionData + 0x28) |= 0x10; break;
            case 8: *(u32 *)((u8 *)optionData + 0x28) |= 0x40; break;
            case 9: *(u32 *)((u8 *)optionData + 0x28) |= 0x80; break;
            case 10: *(u32 *)((u8 *)optionData + 0x28) |= 0x100; break;
            case 11: *(u32 *)((u8 *)optionData + 0x28) |= 0x200; break;
            case 12: *(u32 *)((u8 *)optionData + 0x28) |= 0x400; break;
            case 13: *(u32 *)((u8 *)optionData + 0x28) |= 0x800; break;
            case 14: *(u32 *)((u8 *)optionData + 0x28) |= 0x1000; break;
            case 15: *(u32 *)((u8 *)optionData + 0x28) |= 0x2000; break;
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
    d = sysWork;
    state = (s32 *)(d + 0x4c);
    *(s32 *)(d + 0x4c) = 0;
    *(s32 *)(d + 0x50) = 0;
    while (*state >= 0) {
        *(s32 *)(d + 0x3c) = 0;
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
                if ((fadeGetDone() & 1) && (padAll[10] & 0x100)) {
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
                if ((fadeGetDone() & 1) && (padAll[10] & 0x100)) {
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

void *scrCreateFrom(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Obj6D *p = (Obj6D *)taskCreate(arg2, scrTask, 0x2C);
    if (p == NULL) {
        return NULL;
    }
    p->state = 0;
    p->arg = arg3;
    scrInit(p, arg0, 0, arg1);
    return p;
}

s32 *taskCreateFirst(s32, void *, s32);
void *scrCreateFromFirst(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Obj6D *p = (Obj6D *)taskCreateFirst(arg2, scrTask, 0x2C);
    if (p == NULL) {
        return NULL;
    }
    p->state = 0;
    p->arg = arg3;
    scrInit(p, arg0, 0, arg1);
    return p;
}

void *scrCreate(s32 arg0, s32 arg1, s32 arg2) {
    Obj6D *p = (Obj6D *)taskCreate(arg1, scrTask, 0x2C);
    char *q;
    if (p == NULL) {
        return NULL;
    }
    p->state = 0;
    p->arg = arg2;
    q = assetLoad(arg0, 0x10);
    if (q == NULL) {
        taskDelete(p);
        return NULL;
    }
    scrInit(p, *(s32 *)(q + 0x3C), (s32)q, 0);
    return p;
}

void *scrCreateFirst(s32 arg0, s32 arg1, s32 arg2) {
    Obj6D *p = (Obj6D *)taskCreateFirst(arg1, scrTask, 0x2C);
    char *q;
    if (p == NULL) {
        return NULL;
    }
    p->state = 0;
    p->arg = arg2;
    q = assetLoad(arg0, 0x10);
    if (q == NULL) {
        taskDelete(p);
        return NULL;
    }
    scrInit(p, *(s32 *)(q + 0x3C), (s32)q, 0);
    return p;
}

typedef struct Slot6C {
    u8 pad0[0x2C];
    s32 f2C;
    s32 f30;
    void *f34;
    s32 f38;
    Obj6C ctx;
} Slot6C;
void scrAlloc(Obj6C *o, s32 a, s32 b, s32 c);
void scrInit(Obj6D *task, s32 arg1, s32 arg2, s32 arg3) {
    s32 *p = (s32 *)(arg1 + arg3);
    Obj6C *q = &task->ctx;
    Slot6C *r;
    int i;
    q->code = arg1;
    q->asset = arg2;
    scrAlloc(q, p[0], p[1], p[2]);
    for (i = 1; i < q->threadCount; i++) {
        ((Slot6C *)q->threads)[i].ctx.code = (s32)(q->locals + q->localCount * (q->threadCount - i) * 4);
    }
    r = (Slot6C *)q->threads;
    for (i = 0; i < 0x17; i++) {
        ((s32 *)r)[i] = 0;
    }
    r->f34 = task;
    r->ctx.size = q->size;
    r->ctx.threadCount = q->threadCount;
    r->ctx.globalCount = q->globalCount;
    r->ctx.localCount = q->localCount;
    r->ctx.threads = q->threads;
    r->ctx.globals = q->globals;
    r->ctx.locals = q->locals;
    r->ctx.asset = q->asset;
    r->ctx.code = q->code;
    r->f2C = 0x100;
    ((Slot6C *)q->threads)[1].ctx.asset = (s32)(p + 4);
}

void scrAlloc(Obj6C *o, s32 a, s32 b, s32 c) {
    o->threadCount = a + 1;
    o->globalCount = b;
    o->localCount = c;
    o->size = o->globalCount + ((u32)(o->threadCount * 0x60) >> 2) + o->localCount * (o->threadCount - 1);
    o->threads = (void *)heapAlloc(mainHeap, o->size << 2);
    o->globals = (char *)o->threads + ((o->threadCount * 0x60) & ~3);
    o->locals = o->globals + o->globalCount * 4;
    memset(o->threads, 0, (o->threadCount * 0x60) & ~3);
}

void scrDebugPrint(void *arg0, s32 arg1) {
    char *t = *(char **)((char *)arg0 + 0x10);
    if (*(s32 *)(t + 0x30) <= 0 && (*(s32 *)(t + 8) & 4)) {
        dbgPrintf((const char *)arg1);
    }
}

void fn_8006CB4C(void) {

}

void fn_8006CB50(void) {

}

s32 scrGetGlobal(s32 c, s32 *out, s32 r5) {
    switch (c) {
    case 0x30: *out = (s32)sysWork; break;
    case 0x32: *out = (s32)padStates; break;
    case 0x33: *out = (s32)padAll; break;
    case 0x34: *out = (s32)videoConfig; break;
    case 0x39: *out = (s32)optionData; break;
    case 0x3A: *out = (s32)dbgOptions; break;
    case 0x3B: *out = (s32)pauseState; break;
    case 0x3C: *out = (s32)&gameWork; break;
    case 0x3E: *out = r5 + 4; r5 += 8; break;
    case 0x3F: r5 += 4; *out = r5; break;
    }
    return r5;
}

u32 *scrGetOperand(void *arg0, void *arg1, s32 **arg2, u32 *arg3) {
    s32 idx = arg3[0] & 0xFF;
    if (idx & 0x40) {
        idx = idx & 0x3F;
        if (idx < 0x18) {
            *(s32 *)arg2 = ((s32 *)arg1)[idx];
        } else if (idx < 0x30) {
            *(s32 *)arg2 = (*(s32 **)((u8 *)arg0 + 0x10) + idx)[-24];
        } else {
            scrGetGlobal(idx, (s32 *)arg2, (s32)(arg3 + 1));
        }
        *(s32 *)arg2 += arg3[1];
        arg3 += 2;
    } else if (idx & 0x80) {
        u32 w;
        s32 r5;
        idx = idx & 0x3F;
        if (idx < 0x18) {
            *(s32 *)arg2 = ((s32 *)arg1)[idx];
        } else if (idx < 0x30) {
            *(s32 *)arg2 = (*(s32 **)((u8 *)arg0 + 0x10) + idx)[-24];
        } else {
            scrGetGlobal(idx, (s32 *)arg2, (s32)(arg3 + 1));
        }
        w = arg3[1];
        if ((s32)(w & 0xFFFF) < 0x18) {
            r5 = ((s32 *)arg1)[w & 0xFFFF];
        } else {
            r5 = (*(s32 **)((u8 *)arg0 + 0x10) + (w & 0xFFFF))[-24];
        }
        r5 += (s32)w >> 16;
        arg3 += 2;
        *(s32 *)arg2 += r5;
    } else if (idx < 0x18) {
        *(s32 *)arg2 = (s32)((s32 *)arg1 + idx);
        arg3 += 1;
    } else if (idx < 0x30) {
        *(s32 *)arg2 = (s32)(*(s32 **)((u8 *)arg0 + 0x10) + (idx - 0x18));
        arg3 += 1;
    } else {
        arg3 = (u32 *)(scrGetGlobal(idx, (s32 *)arg2, (s32)arg3) + 4);
    }
    return arg3;
}

u32 *scrGetTwoOperands(void *arg0, void *arg1, s32 **arg2, s32 **arg3, u32 *arg4) {
    s32 idx = (arg4[0] >> 8) & 0xFF;
    u32 w;
    s32 r5;
    if (idx & 0x40) {
        idx = idx & 0x3F;
        if (idx < 0x18) {
            *(s32 *)arg2 = ((s32 *)arg1)[idx];
        } else if (idx < 0x30) {
            *(s32 *)arg2 = (*(s32 **)((u8 *)arg0 + 0x10) + idx)[-24];
        } else {
            scrGetGlobal(idx, (s32 *)arg2, (s32)(arg4 + 1));
        }
        *(s32 *)arg2 += arg4[1];
        arg4 += 2;
        idx = arg4[0] >> 24;
    } else if (idx & 0x80) {
        idx = idx & 0x3F;
        if (idx < 0x18) {
            *(s32 *)arg2 = ((s32 *)arg1)[idx];
        } else if (idx < 0x30) {
            *(s32 *)arg2 = (*(s32 **)((u8 *)arg0 + 0x10) + idx)[-24];
        } else {
            scrGetGlobal(idx, (s32 *)arg2, (s32)(arg4 + 1));
        }
        w = arg4[1];
        if ((s32)(w & 0xFFFF) < 0x18) {
            r5 = ((s32 *)arg1)[w & 0xFFFF];
        } else {
            r5 = (*(s32 **)((u8 *)arg0 + 0x10) + (w & 0xFFFF))[-24];
        }
        r5 += (s32)w >> 16;
        arg4 += 2;
        *(s32 *)arg2 += r5;
        idx = arg4[0] >> 24;
    } else if (idx < 0x18) {
        *(s32 *)arg2 = (s32)((s32 *)arg1 + idx);
        idx = arg4[0] & 0xFF;
    } else if (idx < 0x30) {
        *(s32 *)arg2 = (s32)(*(s32 **)((u8 *)arg0 + 0x10) + (idx - 0x18));
        idx = arg4[0] & 0xFF;
    } else {
        arg4 = (u32 *)scrGetGlobal(idx, (s32 *)arg2, (s32)arg4);
        idx = arg4[1] >> 24;
        arg4 += 1;
    }
    if (idx & 0x40) {
        idx = idx & 0x3F;
        if (idx < 0x18) {
            *(s32 *)arg3 = ((s32 *)arg1)[idx];
        } else if (idx < 0x30) {
            *(s32 *)arg3 = (*(s32 **)((u8 *)arg0 + 0x10) + idx)[-24];
        } else {
            scrGetGlobal(idx, (s32 *)arg3, (s32)(arg4 + 1));
        }
        *(s32 *)arg3 += arg4[1];
        arg4 += 2;
    } else if (idx & 0x80) {
        idx = idx & 0x3F;
        if (idx < 0x18) {
            *(s32 *)arg3 = ((s32 *)arg1)[idx];
        } else if (idx < 0x30) {
            *(s32 *)arg3 = (*(s32 **)((u8 *)arg0 + 0x10) + idx)[-24];
        } else {
            scrGetGlobal(idx, (s32 *)arg3, (s32)(arg4 + 1));
        }
        w = arg4[1];
        if ((s32)(w & 0xFFFF) < 0x18) {
            r5 = ((s32 *)arg1)[w & 0xFFFF];
        } else {
            r5 = (*(s32 **)((u8 *)arg0 + 0x10) + (w & 0xFFFF))[-24];
        }
        r5 += (s32)w >> 16;
        arg4 += 2;
        *(s32 *)arg3 += r5;
    } else if (idx < 0x18) {
        *(s32 *)arg3 = (s32)((s32 *)arg1 + idx);
        arg4 += 1;
    } else if (idx < 0x30) {
        *(s32 *)arg3 = (s32)(*(s32 **)((u8 *)arg0 + 0x10) + (idx - 0x18));
        arg4 += 1;
    } else {
        arg4 = (u32 *)(scrGetGlobal(idx, (s32 *)arg3, (s32)arg4) + 4);
    }
    return arg4;
}

typedef struct O6D {
    s32 state;
    s32 arg;
    u8 pad8[0x10];
    u32 *work;
    u8 pad1c[8];
    u32 *asset;
    s32 f28;
} O6D;
s32 scrSendMessage(u8 *arg0, s32 a1, u32 *arg2);
u32 *scrRunExit();
s32 scrTask(O6D *p, s32 flags) {
    if (flags != 0) {
        scrSendMessage((u8 *)p + 8, p->arg, (u32 *)flags);
        if (flags & 1) {
            if (!(p->work[2] & 8)) {
                p->state = 0xF0;
            }
            return 1;
        }
        if (flags & 0x200) {
            return 1;
        }
        return 0;
    }
    if (p->state != 0xF0 && scrRun((u8 *)p + 8, p->arg) == 0) {
        p->state = 0xF0;
    }
    if (p->state == 0xF0) {
        scrRunExit((u8 *)p + 8, (u32 *)p->arg);
        if (p->asset != NULL && !(*p->asset & 0x30000)) {
            assetFree(p->asset);
        }
        p->asset = NULL;
        p->f28 = 0;
        if (p->work != NULL) {
            heapFree(mainHeap, (s32)p->work);
        }
        p->work = NULL;
        taskDelete(p);
    }
    return 0;
}

typedef u32 *(*Fn6D1D8Handler)(Fn6D1D8Obj *, Fn6D1D8Slot *, u32 *);
int scrRun(Fn6D1D8Obj *obj) {
    extern Fn6D1D8Handler scrHandlers[];
    Fn6D1D8Ctx *ctx = obj->threads;
    Fn6D1D8Handler *tbl = scrHandlers;
    Fn6D1D8Slot *slot;
    u32 *h;
    s32 i;
    s32 count = 0;

    if (ctx->eventMask != 0) {
        ctx->event = 0;
        if (ctx->eventMask & 0x400) {
            ctx->timer0--;
            if (ctx->timer0 == 0) ctx->event = 0x400;
        }
        if (ctx->eventMask & 0x800) {
            ctx->timer1--;
            if (ctx->timer1 == 0) ctx->event = 0x800;
        }
        if (ctx->eventMask & 0x1000) {
            ctx->timer2--;
            if (ctx->timer2 == 0) ctx->event = 0x1000;
        }
        obj->threads->current = -0xFFFF;
        ctx = obj->threads;
        slot = (Fn6D1D8Slot *)ctx + 1;
        if (ctx->event != 0 && (h = ctx->handler) != 0) {
            do {
                h = tbl[*h >> 24](obj, slot, h);
            } while (h != 0);
            obj->threads->event = 0;
        }
    }
    ctx = obj->threads;
    slot = (Fn6D1D8Slot *)ctx + 1;
    h = slot->unk4;
    if (h != 0) {
        ctx->current = -0x1FFFF;
        do {
            h = tbl[*h >> 24](obj, slot, h);
        } while (h != 0);
    }
    for (i = 1; i < obj->threadCount; i++) {
        ctx = obj->threads;
        slot = (Fn6D1D8Slot *)ctx + i;
        if ((ctx->flags & 1) && pauseState[0] != 0) {
            count++;
        } else {
            h = slot->pc;
            if (h != 0) {
                count++;
                if (slot->wait <= 0 || (slot->wait -= ctx->speed, slot->wait / 256 <= 0)) {
                    obj->threads->current = i;
                    while (TRUE) {
                        h = tbl[*h >> 24](obj, slot, h);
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
            h = slot->unk4;
            if (h != 0) {
                obj->threads->current = i - 0x20000;
                do {
                    h = tbl[*h >> 24](obj, slot, h);
                } while (h != 0);
            }
        }
    }
    obj->threads->frame++;
    return count;
}

static inline u32 *runCommands(Fn6D1D8Obj *obj, Fn6D1D8Slot *slot, u32 *cmd) {
    extern u8 scrHandlers[];
    do {
        cmd = (*(Fn6D1D8Handler *)(scrHandlers + ((*cmd >> 22) & 0x3FC)))(obj, slot, cmd);
    } while (cmd != NULL);
    return cmd;
}

s32 scrSendMessage(u8 *arg0, s32 a1, u32 *arg2) {
    extern u8 scrHandlers[];
    u8 *s = *(u8 **)(arg0 + 0x10);
    u8 *p;
    s32 saved;
    s32 *sp;
    if (*(u32 *)(s + 8) & 0x10) {
        return 0;
    }
    *(u32 **)(s + 0x18) = arg2;
    *(s32 *)(s + 0xC) = 0;
    if (*(u32 *)(s + 0x10) & 0x100) {
        *(s32 *)(s + 0xC) = 0x100;
        s = *(u8 **)(arg0 + 0x10);
        p = s + 0x60;
        if ((arg2 = *(u32 **)(s + 0x14)) != NULL) {
            sp = (s32 *)(s + 4);
            saved = *sp;
            *sp = 0xFFFD0001;
            do {
                arg2 = ((u32 *(*)(u8 *, u8 *, u32 *))*(u32 *)(scrHandlers + ((*arg2 >> 22) & 0x3FC)))(arg0, p, arg2);
            } while (arg2 != NULL);
            *(s32 *)(*(u8 **)(arg0 + 0x10) + 4) = saved;
            return 1;
        }
    }
    return 0;
}

u32 *scrRunExit(Fn6D1D8Obj *obj) {
    Fn6D1D8Ctx *ctx = obj->threads;
    Fn6D1D8Slot *slot;
    u32 *h;

    ctx->event = 0;
    if (ctx->eventMask & 0x200) {
        ctx->event = 0x200;
        obj->threads->current = 0xFFFC0001;
        ctx = obj->threads;
        slot = (Fn6D1D8Slot *)ctx + 1;
        if ((h = ctx->handler) != NULL) {
            h = runCommands(obj, slot, h);
        }
    }
    return h;
}
