/* 0x800813F0-0x800876F8. Original file name unknown; boundaries from constant pools. */
#include "common.h"

typedef struct B87130_E { u32 cpuFlags; u32 autoFlags; u8 p8[3]; u8 escapeCount; u8 pC[8]; s32 keys; u8 p18[2]; s16 frames; } B87130_E;
typedef struct B87130_O {
    s32 chrState; s32 index; u8 p8[0x18]; s32 form; u8 p24[0x14]; struct B87130_O *enemy; struct B87130_E *cpu;
    u8 p40[0xDC]; u32 chrFlags; u32 actionFlags; u32 stateFlags; u32 moveSetFlags; u32 attackFlags; u32 damageFlags; u32 effectFlags;
    u8 p138[0xC]; s16 hitCount; s16 addedHits; u8 p148[0x54]; s32 angleDiff; u8 p1A0[4]; f32 enemyDist; f32 heightDiff; u8 p1AC[0x6C];
    s32 rate; s32 action; u8 p220[0x10]; s32 attack; u8 p234[0xC]; s32 damage; u8 p244[0xC]; s32 maxLife; u8 p254[0xC]; s32 beast;
    u8 p264[4]; s32 attackTime; s32 attackEnd; s32 attackDelay; s32 attackAfter; u8 p278[4]; s32 attackPower; u8 p280[0x18]; s32 downTime; u8 p29C[4]; s32 ukemiTime;
    u8 p2A4[8]; s32 leverTime; s32 throwTime; u8 p2B4[0xBA]; u16 padHeld;
} B87130_O;
typedef struct B87130_A { u8 p0[0x10]; struct { u8 p[0x38]; B87130_O *o; u8 p3C[0x20]; u32 f5C; u8 p60[0xB8]; u32 f118; } *f10; B87130_E *f14; } B87130_A;
/* Script thread: f54 is the last condition result, f5C its return stack. */
typedef struct SeqTask { u8 p0[8]; s32 f8; u8 pC[0x40]; s32 f4C; s32 f50; s32 f54; s32 f58; u32 **sp; } SeqTask;
/* One branch of a random or level choice: weight in bits 8-15, target offset. */
typedef struct SeqBranch { u32 weight; u32 ofs; } SeqBranch;
typedef struct SeqBuf { u32 f0; void *f4; s32 f8; } SeqBuf;
typedef struct GSt664 { u8 pad0[0x1C]; s32 difficulty; } GSt664;
typedef struct GSt { s32 pad0[4]; s32 mode; u8 pad14[0x40]; s32 playerMax; u8 pad58[0x60C]; GSt664 *fight; } GSt;
extern GSt gameWork;
/* Debug menu state, set up by testMenuInit and drawn by its callback. */
typedef struct DbgMenu {
    u8 p0[8]; s16 x; s16 y; s32 fC; u32 page; u32 flags; s32 value; s32 col; s32 row; u8 p24[0x60];
    f32 *range; u8 p88[0xC]; u8 *bytes; s16 *shorts; void *params; f32 *floats; void (*draw)(int);
} DbgMenu;
typedef struct S836 { u32 cpuFlags; u32 autoFlags; s16 state; u8 guardCount; u8 padB[9]; u32 keys; s16 keyTime; s16 frames; s16 waitTime; s16 waitHalf; s16 enemyAct; s16 rangeKind; u16 tableFlags; u8 pad26[0xA]; f32 *range; s16 *waitTable; u8 *reactTable; u8 *guardTable; u8 *hguardTable; u8 *ukemiTable; u8 *escapeTable; u8 *fescapeTable; u8 *leverTable; u8 *throwTable; u8 *ukemiAtkTable; SeqBuf keyRec; } S836;
typedef struct LcgObj { s32 pad0[4]; s32 seed; } LcgObj;
extern s16 pauseState[];
extern u32 padAll[];
extern u32 cpuDebugFlags;
void dbgSetPos(s32 arg0, s32 arg1, s32 arg2);
void dbgSetColor(u8 a, u8 b, u8 c, u8 d);
void dbgSetCharSize(f32 a, f32 b);
s32 dbgPrintf(const char *fmt, ...);
s32 cpuDebugMenuRun();
s32 lcgNext(LcgObj *arg0);
s32 gaugeIsReady(void *arg0);
void gaugeAdd(u8 *arg0, s32 arg1);

s32 cpuRandRange(LcgObj *arg0, s32 arg1, s32 arg2);
void *cpuGetRate(S836 *a, s32 mode);
void cpuDecide(B87130_A *ctx, SeqTask *task);
/* start and end of a waiting time, one pair per CPU level */
typedef struct WaitRange { u16 min; u16 max; } WaitRange;
/* tables of the CPU opponent, reached from the file's first .data object */
typedef struct CpuTables { u8 p0[0x3C4]; u16 airKeys[8]; u16 wakeKeys[8]; s32 actFlags[25]; } CpuTables;
void cpuInitTask(void *a, char *p);
void cpuInitTables(void *unused, void **p);
void cpuMakeKeys(B87130_A *arg0, s32 arg1, s32 arg2);
extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
extern f32 throwGetDistance(char *arg0, char *arg1);
extern void heapFree(void *, void *);
extern void keyRecClear(SeqBuf *s);
extern void keyRecAlloc(SeqBuf *s, s32 size, u32 flags, s32 alloc);
extern void keyRecFlagsAnd(SeqBuf *s, s32 arg1);
extern s32 keyRecWrite(SeqBuf *s, u16 val);
extern s32 keyRecFinish(SeqBuf *s);
extern s32 keyRecGetPercent(SeqBuf *s, s32 arg1);
extern u32 keyRecRead(SeqBuf *s);
extern char mainHeap[];

/* Script words: opcode in bits 16-23, two byte operands below. */
#define SEQ_OP(w) ((u8)((w) >> 16))
#define SEQ_ARG(w) ((u8)((w) >> 8))
#define SEQ_ADDR(ofs) seqGetAddr(ctx, ofs)
#define SEQ_JUMP(ofs) if ((ofs) != 0) { p = SEQ_ADDR(ofs); } else { p = NULL; }
#define SEQ_PUSH(v) seqPush(task, v)


/* Saves a return address on the script stack. */
static inline void seqPush(SeqTask *task, void *ret) {
    task->sp -= 1;
    *task->sp = ret;
}

/* Return address on top of the script stack. */
static inline u32 *seqTop(SeqTask *task) {
    return *task->sp;
}

/* Goes back to the return address on top of the script stack. */
#define SEQ_RETURN() p = seqTop(task); task->sp += 1

/* Address of script data at an offset. */
static inline u32 *seqGetAddr(B87130_A *ctx, u32 ofs) {
    return (u32 *)(ctx->f10->f5C + ofs);
}

/* First byte operand of a script word. */
#define seqGetArg(word) (((word) >> 8) & 0xFF)

/* Extra weight of one random branch, growing with the CPU level. */
#define SEQ_BONUS(bonus, w)                         \
    switch ((u8)(w)) {                              \
    default:                                        \
        bonus = 0;                                  \
        break;                                      \
    case 4:                                         \
        bonus = gameWork.fight->difficulty >> 6;        \
        break;                                      \
    case 8:                                         \
        bonus = gameWork.fight->difficulty >> 5;        \
        break;                                      \
    case 0x10:                                      \
        bonus = gameWork.fight->difficulty >> 4;        \
        break;                                      \
    }

/* Keys the character's own input flags stand for. */
static inline s32 cpuGetInputBits(B87130_O *p) {
    s32 bits = 0;
    if (p->damageFlags & 0x400000) {
        bits = 0x200;
        if (p->damageFlags & 1) bits |= 1;
        if (p->damageFlags & 2) bits |= 2;
        if (p->damageFlags & 4) bits |= 4;
        if (p->damageFlags & 8) bits |= 8;
    }
    return bits;
}

/* Runs one word of a CPU opponent's script; returns the next one, or NULL to wait for the next frame. */
u32 *cpuRunOp(B87130_A *ctx, SeqTask *task, u32 *p) {
    extern u32 inputMapMirror();
    extern s32 gaugeIsReady();
    u32 op = *p;
    S836 *e = (S836 *)ctx->f14;
    B87130_O *me = ctx->f10->o;
    B87130_O *you = me->enemy;
    SeqBuf *buf = &e->keyRec;
    s32 *val;
    s32 *arg;
    u32 bits;
    int n;
    int bonus;

    switch (SEQ_OP(op)) {
    /* branches: on the last result, at random, by level */
    case 0x00: {
        u32 *old = p;
        if (task->f54 == 0) {
            SEQ_JUMP(p[1]);
        } else {
            SEQ_JUMP(p[2]);
        }
        if (p == NULL) {
            p = old + 3;
        }
        break;
    }
    case 0x01: {
        u32 *old = p;
        if (task->f54 > 0) {
            SEQ_JUMP(p[1]);
        } else if (task->f54 < 0) {
            SEQ_JUMP(p[3]);
        } else {
            SEQ_JUMP(p[2]);
        }
        if (p == NULL) {
            p = old + 4;
        }
        break;
    }
    case 0x02: {
        int i;
        int sum;
        int r;
        n = seqGetArg(op);
        p++;
        for (i = 0, sum = 0; i < n; i++) {
            sum += SEQ_ARG(p[i * 2]) * 10;
        }
        r = cpuRandRange((LcgObj *)e, 0, sum);
        for (i = 0; (r -= SEQ_ARG(p[i * 2]) * 10) >= 0; i++) {
        }
        if (p[i * 2 + 1] != 0) {
            p = SEQ_ADDR(p[i * 2 + 1]);
        } else {
            p += n * 2;
        }
        break;
    }
    case 0x03: {
        int n = SEQ_ARG(op);
        int i;
        p++;
        for (i = 0; i < n; i++) {
            if (gameWork.fight->difficulty <= SEQ_ARG(p[i * 2])) {
                if (p[i * 2 + 1] != 0) {
                    p = SEQ_ADDR(p[i * 2 + 1]);
                } else {
                    p += n * 2;
                }
                break;
            }
        }
        if (i == n) {
            p += n * 2;
        }
        break;
    }
    case 0x04: {
        int r;
        int sum;
        u32 w;
        int i;
        n = seqGetArg(op);
        p++;
        for (i = 0, sum = 0; i < n; i++) {
            w = p[i * 2];
            SEQ_BONUS(bonus, w);
            sum += (bonus + SEQ_ARG(w)) * 10;
        }
        r = cpuRandRange((LcgObj *)e, 0, sum);
        i = 0;
        do {
            w = p[i * 2];
            SEQ_BONUS(bonus, w);
            i++;
        } while ((r -= (bonus + SEQ_ARG(w)) * 10) >= 0);
        i--;
        if (p[i * 2 + 1] != 0) {
            p = SEQ_ADDR(p[i * 2 + 1]);
        } else {
            p += n * 2;
        }
        break;
    }

    /* the same as calls: the next word goes on the return stack */
    case 0x08:
        if (task->f54 == 0) {
            SEQ_PUSH(p + 3);
            SEQ_JUMP(p[1]);
        } else {
            SEQ_PUSH(p + 3);
            SEQ_JUMP(p[2]);
        }
        if (p == NULL) {
            SEQ_RETURN();
        }
        break;
    case 0x09:
        if (task->f54 > 0) {
            SEQ_PUSH(p + 4);
            SEQ_JUMP(p[1]);
        } else if (task->f54 < 0) {
            SEQ_PUSH(p + 4);
            SEQ_JUMP(p[3]);
        } else {
            SEQ_PUSH(p + 4);
            SEQ_JUMP(p[2]);
        }
        if (p == NULL) {
            SEQ_RETURN();
        }
        break;
    /* call one branch: at random, by level */
    case 0x0A: {
        int i;
        int sum;
        int r;
        n = seqGetArg(op);
        p++;
        for (i = 0, sum = 0; i < n; i++) {
            sum += SEQ_ARG(p[i * 2]) * 10;
        }
        r = cpuRandRange((LcgObj *)e, 0, sum);
        for (i = 0; (r -= SEQ_ARG(p[i * 2]) * 10) >= 0; i++) {
        }
        SEQ_PUSH(p + n * 2);
        if (p[i * 2 + 1] != 0) {
            p = SEQ_ADDR(p[i * 2 + 1]);
        } else {
            SEQ_RETURN();
        }
        break;
    }
    case 0x0B: {
        int n = SEQ_ARG(op);
        int i;
        p++;
        SEQ_PUSH(&((SeqBranch *)p)[n]);
        for (i = 0; i < n; i++) {
            if (gameWork.fight->difficulty <= SEQ_ARG(p[i * 2])) {
                if (p[i * 2 + 1] != 0) {
                    p = SEQ_ADDR(p[i * 2 + 1]);
                } else {
                    SEQ_RETURN();
                }
                break;
            }
        }
        if (i == n) {
            SEQ_RETURN();
        }
        break;
    }
    /* call one branch at random, weighted by level */
    case 0x0C: {
        int r;
        int sum;
        u32 w;
        int i;
        n = seqGetArg(op);
        p++;
        for (i = 0, sum = 0; i < n; i++) {
            w = p[i * 2];
            SEQ_BONUS(bonus, w);
            sum += (bonus + SEQ_ARG(w)) * 10;
        }
        r = cpuRandRange((LcgObj *)e, 0, sum);
        i = 0;
        do {
            w = p[i * 2];
            SEQ_BONUS(bonus, w);
            i++;
        } while ((r -= (bonus + SEQ_ARG(w)) * 10) >= 0);
        i--;
        SEQ_PUSH(p + n * 2);
        if (p[i * 2 + 1] != 0) {
            p = SEQ_ADDR(p[i * 2 + 1]);
        } else {
            SEQ_RETURN();
        }
        break;
    }

    /* hold keys for a time, then change them */
    case 0x20:
        if (e->keyTime == 0) {
            e->keyTime = (s16)p[1] + 1;
        }
        if (--e->keyTime <= 0) {
            e->keyTime = 0;
            p += 2;
        } else {
            e->keys |= (s16)(p[1] >> 16);
            p = NULL;
        }
        break;
    case 0x21:
        if (e->keyTime == 0) {
            e->keyTime = (s16)p[1] + 1;
            e->cpuFlags &= ~2;
        }
        if (me->stateFlags & 0x02000000) {
            e->guardCount++;
        }
        if (me->actionFlags & 0x10000000) {
            bits = e->keys;
            bits |= (s16)(p[1] >> 16);
            if (me->actionFlags & 0x10) {
                bits |= 8;
            }
            e->keys = bits;
            p = NULL;
        } else if (--e->keyTime <= 0) {
            e->cpuFlags &= ~2;
            e->keyTime = 0;
            p += 2;
        } else {
            bits = e->keys;
            bits |= (s16)(p[1] >> 16);
            if (!(e->cpuFlags & 2) && !(me->stateFlags & 0x400) && !(you->stateFlags & 0x400) && !(you->attackFlags & 0x20000)
                && (you->actionFlags & 0x80000000) && me->enemyDist < 40.0 && you->attackDelay <= you->rate && you->attackDelay >= 0) {
                int r = lcgNext((LcgObj *)e) & 0xFF;
                if ((s32)cpuGetRate(e, 1) > r) {
                    e->cpuFlags |= 2;
                }
            }
            if (e->cpuFlags & 2) {
                if (you->attackEnd != 0) {
                    bits &= ~0x71;
                    if (you->attackFlags & 0x80) {
                        bits &= ~8;
                    } else if (you->attackFlags & 0x40) {
                        bits |= 8;
                    }
                } else {
                    e->cpuFlags &= ~2;
                }
            }
            e->keys = bits;
            p = NULL;
        }
        break;
    case 0x22:
        if (e->keyTime == 0) {
            int lack = 0x100 - gameWork.fight->difficulty;
            int r = lcgNext((LcgObj *)e) & 0xFF;
            r += lcgNext((LcgObj *)e) & 0xFF;
            r += lcgNext((LcgObj *)e) & 0xFF;
            e->keyTime = lack * r / 0x2000 + 1;
        }
        if (--e->keyTime <= 0) {
            e->keyTime = 0;
            p += 2;
        } else {
            e->keys |= (s16)(p[1] >> 16);
            p = NULL;
        }
        break;
    case 0x23:
        e->keys = (u16)op;
        p++;
        break;
    case 0x24:
        e->keys &= ~(u16)op;
        p++;
        break;
    case 0x25:
        e->keys |= (u16)op;
        p++;
        break;
    case 0x26:
        e->keys &= (u16)op;
        p++;
        break;
    case 0x27:
        if ((me->actionFlags & 0x8000) || (me->enemyDist > 40.0 && !(you->attackFlags & 0x02000000))) {
            p++;
            break;
        }
        if (!(you->actionFlags & 0x80000000)) {
            p++;
            break;
        }
        if (you->attackEnd == 0 && you->attackAfter >= 0) {
            p++;
            break;
        }
        p = NULL;
        if (me->stateFlags & 0x40000000) {
            if (you->attackDelay <= you->rate * 2 && me->enemyDist < 35.0
                && (you->attackDelay > 0 || (you->attackAfter < 0 && !(you->attackTime & (you->rate * 4)))) && you->attackPower != 0) {
                e->keys |= 0x200;
            }
        } else if (you->attackDelay <= you->rate * 2 && you->attackPower != 0) {
            e->keys = 0x200;
        }
        break;

    /* wait: a fixed time, at random, by level, by distance */
    case 0x30:
        if (e->keyTime == 0) {
            e->keyTime = (u16)op + 1;
        }
        if (--e->keyTime <= 0) {
            e->keyTime = 0;
            p++;
        } else {
            p = NULL;
        }
        break;
    case 0x31:
        if (e->keyTime == 0) {
            e->keyTime = ((lcgNext((LcgObj *)e) & 0xFF) * SEQ_ARG(op) >> 8) + 1;
        }
        if (--e->keyTime <= 0) {
            e->keyTime = 0;
            p++;
        } else {
            p = NULL;
        }
        break;
    case 0x32:
        if (e->keyTime == 0) {
            int lack = 0x100 - gameWork.fight->difficulty;
            int r = lcgNext((LcgObj *)e) & 0xFF;
            r += lcgNext((LcgObj *)e) & 0xFF;
            r += lcgNext((LcgObj *)e) & 0xFF;
            e->keyTime = lack * r / 0x2000 + 1;
        }
        if (--e->keyTime <= 0) {
            e->keyTime = 0;
            p++;
        } else {
            p = NULL;
        }
        break;
    case 0x33: {
        f32 dist;
        p = scrGetOperand(ctx, task, &arg, p);
        dist = 0.1 * *(f32 *)arg;
        if ((you->actionFlags & 0x800) && dist + me->heightDiff > 0.0001f) {
            p = NULL;
        }
        break;
    }
    case 0x34: {
        f32 dist;
        p = scrGetOperand(ctx, task, &arg, p);
        dist = 0.1 * *(f32 *)arg;
        if ((you->actionFlags & 0x800) && -me->heightDiff - dist > 0.0001f) {
            p = NULL;
        }
        break;
    }
    case 0x35:
        if (e->keyTime == 0) {
            e->keyTime = (s16)((((gameWork.fight->difficulty >> 4) * (lcgNext((LcgObj *)e) & 0xF)) >> 4) * SEQ_ARG(op) >> 4);
        }
        if (--e->keyTime <= 0) {
            e->keyTime = 0;
            p++;
        } else {
            p = NULL;
        }
        break;

    /* wait while the condition holds: own state, then the opponent's */
    case 0x40:
        p++;
        if ((me->actionFlags & 0x80000000) && (me->attackDelay != 0 || me->attackEnd == 0)) {
            p = NULL;
        }
        break;
    case 0x41:
        p++;
        if ((me->actionFlags & 0x80000000) && me->attackAfter <= 0) {
            p = NULL;
        }
        break;
    case 0x42:
        p++;
        if (me->actionFlags & 0x80000000) {
            p = NULL;
        }
        break;
    case 0x43:
        p++;
        if ((me->actionFlags & 0x80000000) && (me->effectFlags & 0x01000000)) {
            p = NULL;
        }
        break;
    case 0x44:
        p++;
        if ((me->actionFlags & 0x80000000) && !(me->effectFlags & 0x4000)) {
            p = NULL;
        }
        break;
    case 0x45: {
        s32 id;
        p++;
        id = *p & 0xFFFF;
        if ((me->actionFlags & 0x80000000) && me->attack != id) {
            p = NULL;
        }
        break;
    }
    case 0x46:
        p++;
        if ((me->actionFlags & 0x800) && !(me->stateFlags & 0x100)) {
            p = NULL;
        }
        break;
    case 0x47:
        p++;
        if (me->actionFlags & 0x8000) {
            p = NULL;
        }
        break;
    case 0x48:
        p++;
        if (me->actionFlags & 0x400000) {
            p = NULL;
        }
        break;
    case 0x49:
        p++;
        if (!(me->stateFlags & 0x4000)) {
            p = NULL;
        }
        break;
    case 0x50:
        p++;
        if ((you->actionFlags & 0x80000000) && (you->attackDelay != 0 || you->attackEnd == 0)) {
            p = NULL;
        }
        break;
    case 0x51:
        p++;
        if ((you->actionFlags & 0x80000000) && you->attackAfter <= 0) {
            p = NULL;
        }
        break;
    case 0x52:
        p++;
        if (you->actionFlags & 0x80000000) {
            p = NULL;
        }
        break;
    case 0x53:
        p++;
        if ((you->actionFlags & 0x80000000) && (you->effectFlags & 0x01000000)) {
            p = NULL;
        }
        break;
    case 0x54:
        p++;
        if ((you->actionFlags & 0x80000000) && !(you->effectFlags & 0x4000)) {
            p = NULL;
        }
        break;
    case 0x55: {
        s32 id;
        p++;
        id = *p & 0xFFFF;
        if ((you->actionFlags & 0x80000000) && you->attack != id) {
            p = NULL;
        }
        break;
    }
    case 0x56:
        p++;
        if ((you->actionFlags & 0x800) && !(you->stateFlags & 0x100)) {
            p = NULL;
        }
        break;
    case 0x57:
        p++;
        if (you->actionFlags & 0x8000) {
            p = NULL;
        }
        break;
    case 0x58:
        p++;
        if (you->actionFlags & 0x400000) {
            p = NULL;
        }
        break;
    case 0x59:
        p++;
        if (!(you->stateFlags & 0x4000)) {
            p = NULL;
        }
        break;

    /* test own state */
    case 0x80:
        task->f54 = me->actionFlags & 0x8000;
        p++;
        break;
    case 0x81:
        if (!(me->actionFlags & 0x400000)) {
            task->f54 = me->actionFlags & 0x10000000;
        } else {
            task->f54 = 0;
        }
        p++;
        break;
    case 0x82:
        task->f54 = me->actionFlags & 0x800;
        p++;
        break;
    case 0x83:
        task->f54 = !(me->actionFlags & 0x800);
        p++;
        break;
    case 0x84:
        task->f54 = me->actionFlags & 0x80000000;
        p++;
        break;
    case 0x85:
        task->f54 = (me->actionFlags & 0x80000000) && me->attackDelay != 0;
        p++;
        break;
    case 0x86:
        task->f54 = (me->actionFlags & 0x80000000) && me->attackDelay == 0 && me->attackEnd != 0;
        p++;
        break;
    case 0x87:
        task->f54 = (me->actionFlags & 0x80000000) && me->attackAfter > 0;
        p++;
        break;
    case 0x88:
        task->f54 = me->form;
        p++;
        break;
    case 0x89:
        task->f54 = (me->actionFlags & 0x80000000) && (me->effectFlags & 0x01000000);
        p++;
        break;
    case 0x8A:
        task->f54 = (me->actionFlags & 0x80000000) && (me->effectFlags & 0x02000000);
        p++;
        break;
    case 0x8B:
        task->f54 = me->actionFlags & 1;
        p++;
        break;
    case 0x8C:
        task->f54 = me->actionFlags & 0x10;
        p++;
        break;
    case 0x8D:
        task->f54 = me->actionFlags & 0x20;
        p++;
        break;
    case 0x8E:
        task->f54 = !(me->actionFlags & 0x80000000) || me->attackAfter > 0;
        p++;
        break;
    case 0x8F:
        task->f54 = gaugeIsReady(me, 0);
        p++;
        break;
    case 0x90:
        task->f54 = (me->actionFlags & 0x80000000) && me->attackDelay > 0 && !(me->stateFlags & 0x40080)
            && (me->attackFlags & 0x40000000) && (me->attackFlags & 0x2000);
        p++;
        break;
    case 0x91:
        task->f54 = me->actionFlags & 0x30000;
        p++;
        break;
    case 0x92:
        task->f54 = me->stateFlags & 0x400000;
        p++;
        break;
    case 0x93:
        task->f54 = me->stateFlags & 0x100000;
        p++;
        break;
    case 0x94:
        task->f54 = me->stateFlags & 0x40000;
        p++;
        break;
    case 0x95:
        task->f54 = (me->actionFlags & 0x80000000) && (me->effectFlags & 0x4000);
        p++;
        break;
    case 0x96:
        task->f54 = me->stateFlags & 0x100;
        p++;
        break;
    case 0x97:
        task->f54 = me->stateFlags & 0x400;
        p++;
        break;
    case 0x98:
        if ((me->actionFlags & 0x02000000) && (me->damageFlags & 0x80000) && (me->actionFlags & 0x8000) && me->ukemiTime <= 0) {
            task->f54 = 1;
        } else {
            task->f54 = 0;
        }
        p++;
        break;
    case 0x99:
        task->f54 = (me->actionFlags & 0x80000000) && (me->actionFlags & 0x80000);
        p++;
        break;
    case 0x9A:
        task->f54 = me->actionFlags & 0x400000;
        p++;
        break;
    case 0x9B:
        task->f54 = me->chrState & 0x4000;
        p++;
        break;
    case 0x9C:
        task->f54 = me->stateFlags & 0x4000;
        p++;
        break;

    /* test the opponent's state */
    case 0xA0:
        task->f54 = you->actionFlags & 0x8000;
        p++;
        break;
    case 0xA1:
        if (!(you->actionFlags & 0x400000)) {
            task->f54 = you->actionFlags & 0x10000000;
        } else {
            task->f54 = 0;
        }
        p++;
        break;
    case 0xA2:
        task->f54 = you->actionFlags & 0x800;
        p++;
        break;
    case 0xA3:
        task->f54 = !(you->actionFlags & 0x800);
        p++;
        break;
    case 0xA4:
        task->f54 = you->actionFlags & 0x80000000;
        p++;
        break;
    case 0xA5:
        task->f54 = (you->actionFlags & 0x80000000) && you->attackDelay != 0;
        p++;
        break;
    case 0xA6:
        task->f54 = (you->actionFlags & 0x80000000) && you->attackDelay == 0 && you->attackEnd != 0;
        p++;
        break;
    case 0xA7:
        task->f54 = (you->actionFlags & 0x80000000) && you->attackAfter > 0;
        p++;
        break;
    case 0xA8:
        task->f54 = you->form;
        p++;
        break;
    case 0xA9:
        task->f54 = (you->actionFlags & 0x80000000) && (you->effectFlags & 0x01000000);
        p++;
        break;
    case 0xAA:
        task->f54 = (you->actionFlags & 0x80000000) && (you->effectFlags & 0x02000000);
        p++;
        break;
    case 0xAB:
        task->f54 = you->actionFlags & 1;
        p++;
        break;
    case 0xAC:
        task->f54 = you->actionFlags & 0x10;
        p++;
        break;
    case 0xAD:
        task->f54 = you->actionFlags & 0x20;
        p++;
        break;
    case 0xAE:
        task->f54 = !(you->actionFlags & 0x80000000) || you->attackAfter > 0;
        p++;
        break;
    case 0xAF:
        task->f54 = gaugeIsReady(you, 0);
        p++;
        break;
    case 0xB0:
        task->f54 = (you->actionFlags & 0x80000000) && you->attackDelay > 0 && !(you->stateFlags & 0x40080)
            && (you->attackFlags & 0x40000000) && (you->attackFlags & 0x2000);
        p++;
        break;
    case 0xB1:
        task->f54 = you->actionFlags & 0x30000;
        p++;
        break;
    case 0xB2:
        task->f54 = you->stateFlags & 0x400000;
        p++;
        break;
    case 0xB3:
        task->f54 = you->stateFlags & 0x100000;
        p++;
        break;
    case 0xB4:
        task->f54 = you->stateFlags & 0x40000;
        p++;
        break;
    case 0xB5:
        task->f54 = (you->actionFlags & 0x80000000) && (you->effectFlags & 0x4000);
        p++;
        break;
    case 0xB6:
        task->f54 = you->stateFlags & 0x100;
        p++;
        break;
    case 0xB7:
        task->f54 = you->stateFlags & 0x400;
        p++;
        break;
    case 0xB8:
        if ((you->actionFlags & 0x02000000) && (you->damageFlags & 0x80000) && (you->actionFlags & 0x8000) && you->ukemiTime <= 0) {
            task->f54 = 1;
        } else {
            task->f54 = 0;
        }
        p++;
        break;
    case 0xB9:
        task->f54 = (you->actionFlags & 0x80000000) && (you->actionFlags & 0x80000);
        p++;
        break;
    case 0xBA:
        task->f54 = you->actionFlags & 0x400000;
        p++;
        break;
    case 0xBB:
        task->f54 = you->chrState & 0x4000;
        p++;
        break;
    case 0xBC:
        task->f54 = you->stateFlags & 0x4000;
        p++;
        break;

    /* compare: 1 above, -1 below, 0 equal */
    case 0xC0: {
        f32 dist;
        p = scrGetOperand(ctx, task, &arg, p);
        dist = 0.1 * *(f32 *)arg;
        if (me->enemyDist - dist > 0.0001f) {
            task->f54 = 1;
        } else if (dist - me->enemyDist > 0.0001f) {
            task->f54 = -1;
        } else {
            task->f54 = 0;
        }
        break;
    }
    case 0xC1:
        if (e->cpuFlags & 0x10) {
            if (!(e->cpuFlags & 8)) {
                e->cpuFlags |= 8;
                task->f54 = 1;
            } else {
                e->cpuFlags &= ~8;
                task->f54 = -1;
            }
            e->cpuFlags &= ~0x10;
        } else {
            task->f54 = 0;
        }
        p++;
        break;
    case 0xC2:
        e->cpuFlags |= 0x10;
        e->state = 0;
        p++;
        break;
    case 0xC3:
        task->f54 = seqGetArg(op) - gameWork.fight->difficulty;
        p++;
        break;
    case 0xC4: {
        f32 dist;
        p = scrGetOperand(ctx, task, &arg, p);
        dist = 0.1 * *(f32 *)arg;
        if (-me->heightDiff - dist > 0.0001f) {
            task->f54 = 1;
        } else if (dist + me->heightDiff > 0.0001f) {
            task->f54 = -1;
        } else {
            task->f54 = 0;
        }
        break;
    }
    case 0xC5: {
        f32 dist;
        f32 d;
        p = scrGetOperand(ctx, task, &arg, p);
        dist = 0.1 * *(f32 *)arg;
        d = throwGetDistance((char *)me, (char *)you);
        if (d - dist > 0.0001f) {
            task->f54 = 1;
        } else if (dist - d > 0.0001f) {
            task->f54 = -1;
        } else {
            task->f54 = 0;
        }
        break;
    }
    case 0xC6:
        if (__abs(me->angleDiff) < (s32)(182.04445f * (*p & 0xFFFF))) {
            task->f54 = -1;
        } else if (__abs(me->angleDiff) > (s32)(182.04445f * (*p & 0xFFFF))) {
            task->f54 = 1;
        } else {
            task->f54 = 0;
        }
        p++;
        break;
    case 0xD0: {
        int n = (u16)op;
        task->f54 = me->hitCount + me->addedHits - n;
        p++;
        break;
    }
    case 0xD1: {
        int n = (u16)op;
        task->f54 = (s32)(100.0f * me->beast / 15359.0f) - n;
        p++;
        break;
    }
    case 0xD2: {
        int n = (u16)op;
        task->f54 = (me->actionFlags & 0x80000000) && me->attack == n;
        p++;
        break;
    }
    case 0xD3: {
        int n = (u16)op;
        task->f54 = 100 - (s32)(100.0f * me->damage / me->maxLife) - n;
        p++;
        break;
    }
    case 0xD8: {
        int n = (u16)op;
        task->f54 = you->hitCount + you->addedHits - n;
        p++;
        break;
    }
    case 0xD9: {
        int n = (u16)op;
        task->f54 = (s32)(100.0f * you->beast / 15359.0f) - n;
        p++;
        break;
    }
    case 0xDA: {
        int n = (u16)op;
        task->f54 = (you->actionFlags & 0x80000000) && you->attack == n;
        p++;
        break;
    }
    case 0xDB: {
        int n = (u16)op;
        task->f54 = 100 - (s32)(100.0f * you->damage / you->maxLife) - n;
        p++;
        break;
    }

    /* sub-scripts, input buffer and the opponent's keys */
    case 0xE0:
        cpuDecide(ctx, task);
        p++;
        break;
    case 0xE1:
        cpuInitTables(ctx, (void **)e);
        p++;
        break;
    case 0xE2:
        cpuInitTask(ctx, (char *)e);
        keyRecClear(buf);
        p++;
        break;
    case 0xE3:
        p++;
        break;
    case 0xE4:
        p = scrGetOperand(ctx, task, &val, p);
        break;
    case 0xE5: {
        s32 bits = keyRecRead(buf) & 0xFFFF;
        if (*p & 0xFF) {
            if (bits != 0xFFFF) {
                e->keys |= bits;
                task->f54 = 0;
            } else {
                task->f54 = 1;
            }
            p++;
        } else if (bits != 0xFFFF) {
            e->keys |= bits;
            p = NULL;
        } else {
            p++;
        }
        break;
    }
    case 0xE6:
        p++;
        break;
    case 0xE7:
        p++;
        break;
    case 0xE8: {
        int mode = seqGetArg(op);
        p = scrGetOperand(ctx, task, &val, p);
        if (mode == 2) {
            if (buf->f4 != NULL) {
                heapFree(mainHeap, buf->f4);
                buf->f4 = NULL;
                buf->f8 = 0;
            }
        } else {
            keyRecAlloc(buf, *val, 0, mode);
        }
        break;
    }
    case 0xE9:
        if ((u8)op == 2) {
            keyRecFlagsAnd(buf, 0xEFFFFFFF);
        } else if ((u8)op != 0) {
            keyRecFinish(buf);
        } else if (SEQ_ARG(op) != 0) {
            task->f54 = keyRecWrite(buf, you->padHeld);
        } else {
            task->f54 = keyRecWrite(buf, me->padHeld);
        }
        p++;
        break;
    case 0xEA:
        task->f54 = task->f4C = keyRecGetPercent(buf, (u8)op);
        p++;
        break;
    case 0xEB: {
        s32 v;
        p = scrGetOperand(ctx, task, &val, p);
        v = *val;
        if (v & 1) {
            v &= ~1;
            v |= 2;
        } else if (v & 2) {
            v &= ~2;
            v |= 1;
        }
        task->f54 = task->f4C = v;
        break;
    }
    case 0xEC: {
        B87130_E *other = you->cpu;
        if (other != NULL) {
            if (SEQ_ARG(op) != 0) {
                e->keys = inputMapMirror(me, me, e->keys);
            } else {
                e->keys = inputMapMirror(you, me, other->keys);
            }
            if (*p & 0xFF) {
                other->cpuFlags |= 0x40000;
            }
        }
        p++;
        break;
    }
    case 0xF0:
        switch ((u8)op) {
        case 1:
            cpuMakeKeys(ctx, (s32)task, 1);
            break;
        case 0:
            cpuMakeKeys(ctx, (s32)task, 0);
            break;
        default:
            cpuDecide(ctx, task);
            break;
        }
        p++;
        break;
    }
    return p;
}

void cpuInitTask(void *a, char *p) {
    s32 v = *(s32 *)(*(char **)((char *)a + 0x10) + 0x38);
    *(s32 *)(p + 0) = 0x1020;
    *(s32 *)(p + 4) = 0;
    *(s16 *)(p + 8) = 0;
    *(s8 *)(p + 0xA) = 0;
    *(s32 *)(p + 0xC) = v;
    *(s16 *)(p + 0x18) = 0;
    *(s16 *)(p + 0x1A) = 0;
    *(s16 *)(p + 0x1C) = 0;
    *(s16 *)(p + 0x1E) = 0;
    *(s16 *)(p + 0x20) = 0;
    *(s16 *)(p + 0x22) = 0;
    *(s16 *)(p + 0x24) = 0;
    *(s16 *)(p + 0x26) = 0;
    *(s16 *)(p + 0x28) = 0;
    *(s16 *)(p + 0x2A) = 0;
    *(s32 *)(p + 0x2C) = 0;
    *(s32 *)(p + 0x30) = 0;
    *(s32 *)(p + 0x34) = 0;
    *(s32 *)(p + 0x38) = 0;
    *(s32 *)(p + 0x3C) = 0;
    *(s32 *)(p + 0x40) = 0;
    *(s32 *)(p + 0x44) = 0;
    *(s32 *)(p + 0x48) = 0;
    *(s32 *)(p + 0x4C) = 0;
    *(s32 *)(p + 0x50) = 0;
    *(s32 *)(p + 0x54) = 0;
    *(s32 *)(p + 0x58) = 0;
}

extern char jumptable_80186C28[];
void cpuInitTables(void *unused, void **p) {
    char *t = jumptable_80186C28;
    p[0xB] = t + 0x528;
    p[0xC] = t + 0x448;
    p[0xD] = t + 0x458;
    p[0xE] = t + 0x498;
    p[0xF] = t + 0x4A8;
    p[0x10] = t + 0x4B8;
    p[0x11] = t + 0x4C8;
    p[0x12] = t + 0x4D8;
    p[0x13] = t + 0x4E8;
    p[0x14] = t + 0x4F8;
    p[0x15] = t + 0x508;
    p[0x16] = t + 0x518;
}

void *cpuGetRate(S836 *a, s32 mode) {
    switch (mode) {
    case 1:
        if (a->tableFlags & 1) { if (a->cpuFlags & 0x2000) return (void *)0xFF; return 0; }
        return (void *)a->reactTable[*(s32 *)(*(u8 **)((u8 *)&gameWork + 0x664) + 0x1c) >> 4];
    case 2:
        if (a->tableFlags & 2) { if (a->cpuFlags & 0x2000) return (void *)0xFF; return 0; }
        return (void *)a->guardTable[*(s32 *)(*(u8 **)((u8 *)&gameWork + 0x664) + 0x1c) >> 4];
    case 4:
        if (a->tableFlags & 4) { if (a->cpuFlags & 0x2000) return (void *)0xFF; return 0; }
        return (void *)a->hguardTable[*(s32 *)(*(u8 **)((u8 *)&gameWork + 0x664) + 0x1c) >> 4];
    case 8:
        if (a->tableFlags & 8) { if (a->cpuFlags & 0x2000) return (void *)0xFF; return 0; }
        return (void *)a->ukemiTable[*(s32 *)(*(u8 **)((u8 *)&gameWork + 0x664) + 0x1c) >> 4];
    case 0x10:
        if (a->tableFlags & 0x10) { if (a->cpuFlags & 0x2000) return (void *)0xFF; return 0; }
        return (void *)a->escapeTable[*(s32 *)(*(u8 **)((u8 *)&gameWork + 0x664) + 0x1c) >> 4];
    case 0x20:
        if (a->tableFlags & 0x20) { if (a->cpuFlags & 0x2000) return (void *)0xFF; return 0; }
        return (void *)a->fescapeTable[*(s32 *)(*(u8 **)((u8 *)&gameWork + 0x664) + 0x1c) >> 4];
    case 0x40:
        if (a->tableFlags & 0x40) { if (a->cpuFlags & 0x2000) return (void *)0xFF; return 0; }
        return (void *)a->leverTable[*(s32 *)(*(u8 **)((u8 *)&gameWork + 0x664) + 0x1c) >> 4];
    case 0x80:
        if (a->tableFlags & 0x80) { if (a->cpuFlags & 0x2000) return (void *)0xFF; return 0; }
        return (void *)a->throwTable[*(s32 *)(*(u8 **)((u8 *)&gameWork + 0x664) + 0x1c) >> 4];
    case 0x100:
        if (a->tableFlags & 0x100) { if (a->cpuFlags & 0x2000) return (void *)0xFF; return 0; }
        return (void *)a->ukemiAtkTable[*(s32 *)(*(u8 **)((u8 *)&gameWork + 0x664) + 0x1c) >> 4];
    }
    return a;
}

void cpuDecide(B87130_A *ctx, SeqTask *task) {
    B87130_O *me = ctx->f10->o;
    B87130_O *you = me->enemy;
    S836 *e = (S836 *)ctx->f14;
    CpuTables *tbl = (CpuTables *)jumptable_80186C28;
    s32 *acts;
    s32 keys;
    u32 flags;
    int hit;
    int r;
    int i;

    if (pauseState[0] != 0) {
        return;
    }
    if (me->moveSetFlags & 0x80018000) {
        e->frames = 0;
        e->cpuFlags &= ~0x80;
        if (e->cpuFlags & 8) {
            e->cpuFlags |= 0x10;
        }
        e->state = 0;
        e->keys = 0;
        return;
    }
    keys = 0;
    switch (e->state) {
    case 0:
        {
            WaitRange *wait = (WaitRange *)e->waitTable;
            int level = gameWork.fight->difficulty >> 4;
            int min = wait[level].min;
            i = min + (wait[level].max - min + 1) * (u8)lcgNext((LcgObj *)e) / 256;
            e->waitTime = i;
        }
        e->waitHalf = e->waitTime >> 1;
        e->cpuFlags &= ~0x102;
        e->cpuFlags |= 1;
        e->enemyAct = -1;
        e->state = 1;
    case 1:
        flags = me->actionFlags;
        if (flags & 0xC0000000) {
            break;
        }
        if ((flags & 0x10000000) && !(flags & 0x400000)) {
            if ((you->actionFlags & 0x80000000) && you->attackDelay <= you->rate * 5 && you->attackDelay >= 0) {
                r = (u8)lcgNext((LcgObj *)e);
                if ((s32)cpuGetRate(e, 1) > r) {
                    goto guard;
                }
            }
            if (me->actionFlags & 0x10) {
                keys = 8;
            }
            break;
        }
        if (flags & 0x8000) {
            e->guardCount = 0;
            hit = 0;
            e->cpuFlags &= ~0x40;
            if (!(you->actionFlags & 0x20000000) && me->throwTime > 0) {
                if (!(e->cpuFlags & 0x80)) {
                    hit = 1;
                } else if (you->action == 0x186) {
                    r = (u8)lcgNext((LcgObj *)e);
                    if ((s32)cpuGetRate(e, 0x80) / 2 > r) {
                        hit = 1;
                    }
                } else {
                    r = (u8)lcgNext((LcgObj *)e);
                    if ((s32)cpuGetRate(e, 0x80) > r) {
                        hit = 1;
                    }
                }
            }
            if ((flags & 0x100000) && (me->effectFlags & 0x10)) {
                r = (u8)lcgNext((LcgObj *)e);
                if ((s32)cpuGetRate(e, 0x80) > r) {
                    keys = 0x30;
                    break;
                }
            }
            if (hit && !(e->cpuFlags & 0x8000)) {
                e->cpuFlags |= 0x80;
                if ((e->cpuFlags & 0x30000) == 0x30000) {
                    e->cpuFlags &= ~0x30000;
                } else {
                    e->cpuFlags |= 0x30000;
                    keys = cpuGetInputBits(me);
                    break;
                }
            }
            e->enemyAct = 0;
            goto act;
        }
        if (e->cpuFlags & 0x8000) {
            e->cpuFlags &= ~0x8000;
        }
        if ((flags & 0x800) && (me->stateFlags & 0x40000)) {
            if ((you->actionFlags & 0x80000000) && you->attackAfter <= 0) {
                r = (u8)lcgNext((LcgObj *)e);
                if ((s32)cpuGetRate(e, 2) > r) {
                    goto guard;
                }
            }
            if (me->chrFlags & 1) {
                keys = 0x80;
            } else {
                keys = 0x82;
            }
            if (me->heightDiff < 17.0 && me->heightDiff > 0.5 && me->enemyDist < 20.0) {
                r = (u8)lcgNext((LcgObj *)e);
                if ((s32)cpuGetRate(e, 0x100) > r) {
                    if (me->form != 0) {
                        keys = tbl->wakeKeys[lcgNext((LcgObj *)e) & 7];
                    } else {
                        keys = tbl->wakeKeys[lcgNext((LcgObj *)e) & 3];
                    }
                    if ((me->stateFlags & 0x400000) && (keys & 1)) {
                        keys &= ~1;
                        keys |= 2;
                    }
                }
            }
            break;
        }
        if (me->stateFlags & 0x02000000) {
            e->guardCount++;
        }
        i = __abs(me->angleDiff);
        if (i > 0x6000) {
            e->enemyAct = 1;
            goto act;
        }
        if (i > 0x2000) {
            e->enemyAct = 2;
            goto act;
        }
        if (e->waitTime == 0 || --e->waitTime <= 0) {
            e->enemyAct = 3;
            goto act;
        }
        if ((you->actionFlags & 0x80000000) && ((you->attackFlags & 0x02000000) || me->enemyDist < 40.0)) {
            if (!(you->attackFlags & 2) && you->attackAfter <= 0) {
                r = (u8)lcgNext((LcgObj *)e);
                if ((s32)cpuGetRate(e, 1) <= r) {
                    goto no_action;
                }
                r = (u8)lcgNext((LcgObj *)e);
                if ((s32)cpuGetRate(e, 2) > r && (!(you->stateFlags & 0x400) || (you->actionFlags & 0x80000))) {
                    goto guard;
                }
                e->enemyAct = 4;
                goto act;
            }
            e->enemyAct = 5;
            goto act;
        }
        acts = tbl->actFlags;
        {
            s32 mask;
            int n;
            for (n = 6; n < 25; n++) {
                mask = acts[n];
                if (mask == (s32)(mask & you->actionFlags)) {
                    e->enemyAct = n;
                    goto found;
                }
            }
        }
        if (me->actionFlags & 0x10) {
            keys = 8;
        }
        e->enemyAct = -1;
        break;

    no_action:
        e->state = 2;
    case 2:
        if ((you->actionFlags & 0x8000) || you->attackEnd == 0) {
            e->state = 0;
            break;
        }
        if (me->stateFlags & 0x40000) {
            e->cpuFlags &= ~1;
            break;
        }
        e->cpuFlags &= ~1;
        if (me->enemyDist < 40.0 && (you->attackFlags & 0x80) && !(you->stateFlags & 0x40000)) {
            if (me->actionFlags & 0x10) {
                keys = 8;
            } else if (you->attackDelay < you->rate * 14 && you->attackDelay > you->rate * 5) {
                r = (u8)lcgNext((LcgObj *)e);
                if (r < 0x10) {
                    keys = 8;
                }
            }
        }
        break;

    guard:
        e->state = 3;
        e->cpuFlags &= ~0x400;
        e->waitTime = 0;
    case 3:
        if (me->stateFlags & 0x02000000) {
            e->guardCount++;
            if (e->cpuFlags & 0x400) {
                keys = 8;
            } else {
                keys = 0;
            }
            e->waitTime = 0;
        } else if (me->stateFlags & 0x40000000) {
            if ((me->actionFlags & 0x400000) && you->attackDelay <= you->rate * 2 && me->enemyDist < 35.0
                && (you->attackDelay > 0 || (you->attackAfter < 0 && !(you->attackTime & (you->rate * 4))))) {
                if (me->stateFlags & 0x80) {
                    r = (u8)lcgNext((LcgObj *)e);
                    if ((s32)cpuGetRate(e, 0x20) > r && you->attackPower != 0) {
                        keys = 0x200;
                    }
                } else {
                    r = (u8)lcgNext((LcgObj *)e);
                    if ((s32)cpuGetRate(e, 0x10) > r && you->attackPower != 0) {
                        keys = 0x200;
                    }
                }
            }
            if ((you->attackFlags & 0x20000) && me->enemyDist < 40.0) {
                r = (u8)lcgNext((LcgObj *)e);
                if ((s32)cpuGetRate(e, 4) > r && you->attackDelay <= you->rate * 2) {
                    if (me->chrFlags & 1) {
                        keys |= 0x80;
                    } else {
                        keys |= 0x82;
                    }
                }
            }
            if (keys == 0 && (e->cpuFlags & 0x400)) {
                keys = 8;
            }
        } else {
            if (you->attackDelay <= you->rate * 2 && me->enemyDist < 35.0) {
                if (me->stateFlags & 0x80) {
                    r = (u8)lcgNext((LcgObj *)e);
                    if ((s32)cpuGetRate(e, 0x20) > r && you->attackPower != 0) {
                        keys = 0x200;
                    }
                } else if (!(e->cpuFlags & 0x400) || (you->attackFlags & 0xC0)) {
                    r = (u8)lcgNext((LcgObj *)e);
                    if ((s32)cpuGetRate(e, 0x10) > r && you->attackPower != 0) {
                        keys = 0x200;
                    }
                }
            }
            if (e->cpuFlags & 0x400) {
                keys |= 8;
            } else if (me->enemyDist < 40.0 && !(you->attackFlags & 0x80) && !(me->actionFlags & 0x10)) {
                if (you->attackFlags & 0x40) {
                    if (you->attackDelay < you->rate * 10) {
                        e->cpuFlags |= 0x400;
                        keys = 0x208;
                    }
                } else if (you->attackDelay > you->rate * 5) {
                    if (gameWork.fight->difficulty / 12 > (u8)lcgNext((LcgObj *)e)) {
                        e->cpuFlags |= 0x400;
                        keys = 0x208;
                    }
                }
            }
            if (e->cpuFlags & 0x100) {
            guard_throw:
                if (you->attackDelay <= you->rate * 2) {
                    if (me->chrFlags & 1) {
                        keys |= 0x80;
                    } else {
                        keys |= 0x82;
                    }
                }
            } else if ((you->attackFlags & 0x20000) && you->attackDelay >= 0) {
                r = (u8)lcgNext((LcgObj *)e);
                if ((s32)cpuGetRate(e, 4) > r && ((you->attackFlags & 0x02000000) || me->enemyDist < 40.0)) {
                    e->cpuFlags |= 0x100;
                    goto guard_throw;
                }
            }
        }
        if (e->cpuFlags & 0x20) {
            if (e->cpuFlags & 0x40) {
                r = (u8)lcgNext((LcgObj *)e);
                if ((e->guardCount - 5) * 3 > r) {
                    goto no_action;
                }
            } else if (e->guardCount > 5) {
                e->cpuFlags |= 0x40;
            }
        }
        if ((me->actionFlags & 0x8000) || (me->stateFlags & 0x400) || (me->enemyDist > 40.0 && !(you->attackFlags & 0x02000000))
            || (you->attackFlags & 2)) {
            e->state = 0;
            break;
        }
        if ((you->stateFlags & 0x400) && !(you->actionFlags & 0x80000000) && !(you->actionFlags & 0x80000)) {
            e->state = 0;
            break;
        }
        if (!(you->actionFlags & 0x80000000)) {
            e->state = 0;
            break;
        }
        if (e->cpuFlags & 0x1000) {
            if (you->attackEnd == 0 && you->attackAfter >= 0) {
                e->state = 0;
            }
        } else if (you->attackEnd == 0 && (!(keys & 8) || you->attackAfter >= 0)) {
            e->state = 0;
        }
        break;

    found:
        if (e->waitTime > e->waitHalf) {
            if (me->actionFlags & 0x10) {
                keys = 8;
            }
            e->enemyAct = -1;
            e->state = 1;
            break;
        }
    act:
        if (e->enemyAct == -1) {
            e->state = 0;
        }
        for (i = 0; i < 3; i++) {
            if (e->range[i] > me->enemyDist) {
                break;
            }
        }
        e->rangeKind = i;
        {
            int lack = 0x100 - gameWork.fight->difficulty;
            int sum = lcgNext((LcgObj *)e) & 0xFF;
            sum += lcgNext((LcgObj *)e) & 0xFF;
            e->waitTime = lack * sum / 0x2000;
        }
        e->cpuFlags &= ~0x102;
        e->state = 4;
    case 4:
        if (!(you->attackFlags & 2) && (you->actionFlags & 0x80000000) && !(me->stateFlags & 0x400) && you->attackAfter <= 0) {
            e->cpuFlags |= 1;
            if (e->cpuFlags & 2) {
                if (!(me->actionFlags & 0x10) && !(you->attackFlags & 0x80) && (you->attackFlags & 0x40)) {
                    keys = 0x208;
                }
                if (e->cpuFlags & 0x100) {
                act_throw:
                    if (me->chrFlags & 1) {
                        keys |= 0x80;
                    } else {
                        keys |= 0x82;
                    }
                } else if ((you->attackFlags & 0x20000) && you->attackDelay >= 0) {
                    r = (u8)lcgNext((LcgObj *)e);
                    if ((s32)cpuGetRate(e, 4) > r) {
                        e->cpuFlags |= 0x100;
                        goto act_throw;
                    }
                }
            } else {
                r = (u8)lcgNext((LcgObj *)e);
                if ((s32)cpuGetRate(e, 1) > r) {
                    if (me->enemyDist < e->range[1]) {
                        e->cpuFlags |= 2;
                    }
                } else {
                    e->cpuFlags &= ~1;
                }
            }
            if (me->actionFlags & 0x10) {
                keys |= 8;
            }
        }
        if (me->stateFlags & 0x02000000) {
            e->guardCount++;
        }
        if (me->actionFlags & 0x8000) {
            if (me->actionFlags & 0x30000) {
                goto down;
            }
            if ((me->actionFlags & 0x100000) && (you->actionFlags & 0x40000000)) {
                e->state = 0;
                break;
            }
            if (me->leverTime > 0) {
                e->state = 7;
                e->waitTime = 0;
                break;
            }
        }
        if ((me->stateFlags & 0x20000000) && !(me->actionFlags & 0x8000)) {
            e->state = 0;
            break;
        }
        if (e->waitTime != 0) {
            e->waitTime--;
            break;
        }
        if (e->cpuFlags & 0x200) {
            e->state = 0;
            break;
        }
        task->f8 = e->rangeKind + e->enemyAct * 4;
        e->cpuFlags &= ~0x10A;
        e->cpuFlags |= 0x10;
        e->state = 5;
        break;

    case 5:
        if (ctx->f10->f118 == 0) {
            e->state = 0;
        }
        if ((you->actionFlags & 0x80000000) && !(me->stateFlags & 0x400) && !(you->stateFlags & 0x400) && you->attackAfter <= 0) {
            r = (u8)lcgNext((LcgObj *)e);
            if ((s32)cpuGetRate(e, 1) > r && e->enemyAct == 3 && !(me->actionFlags & 0x10000000) && me->enemyDist < e->range[1]) {
                r = (u8)lcgNext((LcgObj *)e);
                if ((s32)cpuGetRate(e, 2) > r) {
                    e->cpuFlags |= 0x10;
                    goto guard;
                }
            }
        }
        if (me->stateFlags & 0x02000000) {
            e->guardCount++;
        }
        if (me->actionFlags & 0x8000) {
            if (me->actionFlags & 0x30000) {
                e->cpuFlags |= 0x10;
                goto down;
            }
            if ((me->actionFlags & 0x100000) && (you->actionFlags & 0x40000000)) {
                e->cpuFlags |= 0x10;
                e->state = 0;
                break;
            }
            if (me->leverTime > 0) {
                e->cpuFlags |= 0x10;
                e->state = 7;
                e->waitTime = 0;
                break;
            }
        }
        if ((me->stateFlags & 0x20000000) && !(me->actionFlags & 0x8000)) {
            e->cpuFlags |= 0x10;
            e->state = 0;
        }
        break;

    down:
        e->guardCount = 0;
        e->cpuFlags &= ~0x40;
        e->state = 6;
        r = (u8)lcgNext((LcgObj *)e);
        if (r < 0x20) {
            e->cpuFlags |= 4;
        } else {
            e->cpuFlags &= ~4;
        }
    case 6:
        if ((me->actionFlags & 0x02000000) && (me->damageFlags & 0x80000)) {
            e->state = 8;
            e->waitTime = 0;
            break;
        }
        if (!(me->actionFlags & 0x30000)) {
            if (me->enemyDist < 40.0) {
                r = (u8)lcgNext((LcgObj *)e);
                if (r < 0xC0) {
                    e->enemyAct = 4;
                    goto act;
                }
            }
            e->state = 0;
            break;
        }
        if (me->actionFlags & 0x40000) {
            break;
        }
        if (me->downTime < 0) {
            break;
        }
        if (me->downTime == 0) {
            r = (u8)lcgNext((LcgObj *)e);
            if (r < 0x20) {
                keys = 1;
            } else if (r < 0x40) {
                keys = 2;
            } else if (r < 0x60) {
                keys = 4;
            } else if (r < 0x80) {
                keys = 8;
            }
        } else {
            r = (u8)lcgNext((LcgObj *)e);
            if ((e->cpuFlags & 4) && me->enemyDist < 40.0) {
                if ((gameWork.fight->difficulty + 0x80) / 2 > r) {
                    keys = 0x20;
                }
            } else if ((gameWork.fight->difficulty + 0x20) / 2 > r) {
                if (r & 1) {
                    keys = 2;
                } else {
                    keys = 8;
                }
            }
        }
        break;

    case 7:
        if (me->leverTime == 0 || !(me->actionFlags & 0x8000)) {
            e->state = 0;
            keys = 0x280;
            break;
        }
        switch (e->waitTime) {
        case 0:
            r = (u8)lcgNext((LcgObj *)e);
            if ((s32)cpuGetRate(e, 0x40) < r) {
                break;
            }
        case 1:
            if (e->cpuFlags & 0x4000) {
                keys = 0x82;
            } else {
                keys = 0x88;
            }
            e->cpuFlags ^= 0x4000;
            break;
        default:
            r = (u8)lcgNext((LcgObj *)e);
            if (r < 0x40) {
                e->waitTime = 1;
            } else {
                e->waitTime = 0;
            }
            break;
        }
        break;

    case 8:
        if (!(me->actionFlags & 0x02000000)) {
            e->state = 0;
            break;
        }
        if ((me->actionFlags & 0x8000) && me->ukemiTime <= 0) {
            r = (u8)lcgNext((LcgObj *)e);
            if ((s32)cpuGetRate(e, 8) > r
                && (!(you->actionFlags & 0x80000000) || you->attackDelay > you->rate * 5 || you->attackAfter > you->rate * 32)) {
                keys = tbl->airKeys[lcgNext((LcgObj *)e) & 7];
                e->state = 0;
            }
        }
        break;
    }
    if ((!(e->cpuFlags & 0x80) && e->frames > 90) || gameWork.fight->difficulty < 0xC0) {
        e->cpuFlags |= 0x80;
    }
    if (e->cpuFlags & 1) {
        keys |= 0x400;
    }
    if (e->autoFlags & 1) {
        keys &= ~0x480;
    } else if (e->autoFlags & 2) {
        keys &= ~0x80;
    }
    e->keys = keys;
    e->frames++;
}

void cpuDebugDraw(B87130_A *arg0, s32 arg1, s32 arg2) {
    char *text = jumptable_80186C28;
    B87130_O *o = arg0->f10->o;
    S836 *e = (S836 *)arg0->f14;
    s32 i;
    s32 cur;

    if (((cpuDebugFlags & 0x10) && o->index == 0) || ((cpuDebugFlags & 0x1000) && o->index != 0)) {
        cpuDebugMenuRun(arg0, arg1);
        cpuDebugFlags &= ~0x1010;
    } else {
        if (o->index == 0 && (padAll[9] & 0x800) && (padAll[10] & 0x200)) {
            if (cpuDebugFlags & 2) {
                cpuDebugFlags ^= 1;
            }
            cpuDebugFlags ^= 2;
        }
        if (o->index != 0 && (padAll[9] & 0x800) && (padAll[10] & 0x400)) {
            if (cpuDebugFlags & 0x200) {
                cpuDebugFlags ^= 0x100;
            }
            cpuDebugFlags ^= 0x200;
        }
    }
    if (((cpuDebugFlags & 1) && o->index == 0) || ((cpuDebugFlags & 0x100) && o->index != 0)) {
        dbgSetPos(o->index * 0x140 + 8, 0xF0, 0);
        dbgSetCharSize(9.0f, 12.0f);
        dbgSetColor(0xFF, 0xFF, 0, 0xFF);
        dbgPrintf("RANGE :");
        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        dbgPrintf(text + 0x5CC, e->range[0], e->range[1], e->range[2]);

        cur = gameWork.fight->difficulty >> 4;
        dbgPrintf(text + 0x5E0);
        for (i = 0; i < 0x10; i++) {
            if (e->tableFlags & 1) {
                if (e->cpuFlags & 0x2000) {
                    dbgSetColor(0xFF, 0, 0, 0xFF);
                } else {
                    dbgSetColor(0, 0xFF, 0, 0xFF);
                }
            } else if (cur == i) {
                dbgSetColor(0xFF, 0xFF, 0, 0xFF);
            } else {
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            }
            if (i != 0 && i % 8 == 0) {
                dbgPrintf(text + 0x5EC);
            }
            dbgPrintf("%2x:", e->reactTable[i]);
        }
        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        dbgPrintf("\n");

        dbgPrintf(text + 0x5F8);
        for (i = 0; i < 0x10; i++) {
            if (e->tableFlags & 2) {
                if (e->cpuFlags & 0x2000) {
                    dbgSetColor(0xFF, 0, 0, 0xFF);
                } else {
                    dbgSetColor(0, 0xFF, 0, 0xFF);
                }
            } else if (cur == i) {
                dbgSetColor(0xFF, 0xFF, 0, 0xFF);
            } else {
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            }
            if (i != 0 && i % 8 == 0) {
                dbgPrintf(text + 0x5EC);
            }
            dbgPrintf("%2x:", e->guardTable[i]);
        }
        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        dbgPrintf("\n");

        dbgPrintf(text + 0x604);
        for (i = 0; i < 0x10; i++) {
            if (e->tableFlags & 4) {
                if (e->cpuFlags & 0x2000) {
                    dbgSetColor(0xFF, 0, 0, 0xFF);
                } else {
                    dbgSetColor(0, 0xFF, 0, 0xFF);
                }
            } else if (cur == i) {
                dbgSetColor(0xFF, 0xFF, 0, 0xFF);
            } else {
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            }
            if (i != 0 && i % 8 == 0) {
                dbgPrintf(text + 0x5EC);
            }
            dbgPrintf("%2x:", e->hguardTable[i]);
        }
        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        dbgPrintf("\n");

        switch (e->state) {
        case 0:
            dbgPrintf("WAIT_I\n");
            break;
        case 1:
            dbgPrintf(" WAIT :");
            dbgSetColor(0xFF, 0xFF, 0, 0xFF);
            dbgPrintf("%d", e->waitTime);
            dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            dbgPrintf("(%d)\n", e->waitHalf);
            break;
        case 2:
            dbgPrintf("NOACTI\n");
            break;
        case 3:
            dbgPrintf("GUARD:");
            if (e->cpuFlags & 0x20) {
                dbgPrintf("FG:");
            }
            if (e->cpuFlags & 0x40) {
                dbgSetColor(0xFF, 0, 0, 0xFF);
            } else {
                dbgSetColor(0xFF, 0xFF, 0, 0xFF);
            }
            dbgPrintf("%d", e->guardCount);
            dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            dbgPrintf(text + 0x610);
            cur = gameWork.fight->difficulty >> 4;
            for (i = 0; i < 0x10; i++) {
                if ((!(o->stateFlags & 0x80) && (e->tableFlags & 0x10)) || ((o->stateFlags & 0x80) && (e->tableFlags & 0x20))) {
                    if (e->cpuFlags & 0x2000) {
                        dbgSetColor(0xFF, 0, 0, 0xFF);
                    } else {
                        dbgSetColor(0, 0xFF, 0, 0xFF);
                    }
                } else if (cur == i) {
                    dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                } else {
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                }
                if (i != 0 && i % 8 == 0) {
                    dbgPrintf(text + 0x5EC);
                }
                if (o->stateFlags & 0x80) {
                    dbgPrintf("%2x:", e->fescapeTable[i]);
                } else {
                    dbgPrintf("%2x:", e->escapeTable[i]);
                }
            }
            dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            dbgPrintf("\n");
            break;
        case 4:
            dbgPrintf(text + 0x61C);
            dbgSetColor(0xFF, 0xFF, 0, 0xFF);
            dbgPrintf("%d:", e->waitTime);
            goto print_action;
        case 5:
            dbgPrintf(" ACTI :");
            dbgSetColor(0xFF, 0xFF, 0, 0xFF);
        print_action:
            switch (e->enemyAct) {
            case 0: dbgPrintf("MY_DMG"); break;
            case 1: dbgPrintf("E_BACK"); break;
            case 2: dbgPrintf("E_YOKO"); break;
            case 3: dbgPrintf("ACTIVE"); break;
            case 4: dbgPrintf("ATTACK"); break;
            case 5: dbgPrintf("FREEZE"); break;
            case 6: dbgPrintf(" DASH "); break;
            case 7: dbgPrintf("QFORWD"); break;
            case 8: dbgPrintf("Q_BACK"); break;
            case 9: dbgPrintf(" FSIT "); break;
            case 10: dbgPrintf(" BSIT "); break;
            case 11: dbgPrintf("F_JUMP"); break;
            case 12: dbgPrintf("B_JUMP"); break;
            case 13: dbgPrintf("FLOAT "); break;
            case 14: dbgPrintf(" JUMP "); break;
            case 15: dbgPrintf("FORWAR"); break;
            case 16: dbgPrintf(" BACK "); break;
            case 17: dbgPrintf("GUARD "); break;
            case 18: dbgPrintf("GETUP "); break;
            case 19: dbgPrintf("U_DOWN"); break;
            case 20: dbgPrintf("O_DOWN"); break;
            case 21: dbgPrintf("UKEMI "); break;
            case 22: dbgPrintf("DAMEGE"); break;
            case 23: dbgPrintf(" FUSE "); break;
            case 24: dbgPrintf(" TURN "); break;
            }
            dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            switch (e->rangeKind) {
            case 0: dbgPrintf(":SHOR\n"); break;
            case 1: dbgPrintf(":MIDL\n"); break;
            case 2: dbgPrintf(":LONG\n"); break;
            case 3: dbgPrintf(":OVER\n"); break;
            }
            break;
        case 6:
            dbgPrintf(" DOWN \n");
            break;
        case 7:
            dbgPrintf(" YORO :");
            dbgSetColor(0xFF, 0xFF, 0, 0xFF);
            dbgPrintf("%d\n", o->leverTime);
            dbgPrintf(text + 0x628);
            for (i = 0; i < 0x10; i++) {
                if (e->tableFlags & 0x40) {
                    if (e->cpuFlags & 0x2000) {
                        dbgSetColor(0xFF, 0, 0, 0xFF);
                    } else {
                        dbgSetColor(0, 0xFF, 0, 0xFF);
                    }
                } else if (cur == i) {
                    dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                } else {
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                }
                if (i != 0 && i % 8 == 0) {
                    dbgPrintf(text + 0x5EC);
                }
                dbgPrintf("%2x:", e->leverTable[i]);
            }
            dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            dbgPrintf("\n");
            break;
        case 8:
            dbgPrintf("FLOAT \n");
            dbgSetColor(0xFF, 0xFF, 0, 0xFF);
            dbgPrintf(text + 0x634);
            for (i = 0; i < 0x10; i++) {
                if (e->tableFlags & 8) {
                    if (e->cpuFlags & 0x2000) {
                        dbgSetColor(0xFF, 0, 0, 0xFF);
                    } else {
                        dbgSetColor(0, 0xFF, 0, 0xFF);
                    }
                } else if (cur == i) {
                    dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                } else {
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                }
                if (i != 0 && i % 8 == 0) {
                    dbgPrintf(text + 0x5EC);
                }
                dbgPrintf("%2x:", e->ukemiTable[i]);
            }
            dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            dbgPrintf("\n");
            break;
        }
        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        if (((cpuDebugFlags & 2) && o->index == 0) || ((cpuDebugFlags & 0x200) && o->index != 0)) {
            e->keys &= ~0x480;
            dbgPrintf(text + 0x640);
        }
        dbgSetCharSize(12.0f, 12.0f);
        dbgSetPos(0, 0, 1);
    }
    if (pauseState[0] != 0) {
        if (o->index != 0 && !(cpuDebugFlags & 0x10) && (padAll[9] & 0x100) && (padAll[10] & 0x400)) {
            cpuDebugFlags ^= 0x1000;
        }
        if (o->index == 0 && !(cpuDebugFlags & 0x1000) && (padAll[9] & 0x100) && (padAll[10] & 0x200)) {
            cpuDebugFlags ^= 0x10;
        }
    }
}

typedef struct DbgWork { u8 p0[0x34]; u32 frame; } DbgWork;
extern DbgWork sysWork;
/* on for half of the time, to blink the entry under the cursor */
#define DBG_BLINK (sysWork.frame & 8)

/* names of the flags that are set, separated by | */
#define DBG_FLAG_SEPARATOR(n)                   \
    if (n != 0) {                               \
        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);    \
        dbgPrintf("|");                       \
    }
#define DBG_FLAG_NAME(name)                     \
    dbgSetColor(0xFF, 0xFF, 0, 0xFF);           \
    dbgPrintf(name)

void cpuDebugMenuDraw(DbgMenu *m)
{
    char *text = jumptable_80186C28;
    s32 i;
    s32 n;

    dbgSetPos(m->x, m->y, 0);
    dbgSetCharSize(9.0f, 12.0f);
    dbgPrintf(text + 0x6D4);
    if (m->flags & 1) {
        switch (m->page) {
        case 0: {
            s32 i;

            dbgPrintf("RANGE\n");
            for (i = 0; i < 3; i++) {
                if (m->flags & 2) {
                    if (m->col == i && DBG_BLINK) {
                        dbgSetColor(0xFF, 0, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf("%f:", m->floats[i]);
                } else {
                    if (m->col == i && DBG_BLINK) {
                        dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf("%f:", m->floats[i]);
                }
            }
            dbgPrintf("\n");
            break;
        }
        case 1: {
            s32 j;
            s32 i;

            dbgPrintf("WAIT\n");
            for (i = 0; i < 0x10; i++) {
                for (j = 0; j < 2; j++) {
                    if (m->flags & 2) {
                        if (m->col == j && m->row == i) {
                            if (DBG_BLINK) {
                                dbgSetColor(0xFF, 0, 0, 0xFF);
                            } else {
                                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                            }
                        } else if (gameWork.fight->difficulty >> 4 == i) {
                            dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                        } else {
                            dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                        }
                        dbgPrintf("%d:", m->shorts[i * 2 + j]);
                    } else {
                        if (m->col == j && m->row == i) {
                            if (DBG_BLINK) {
                                dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                            } else {
                                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                            }
                        } else if (gameWork.fight->difficulty >> 4 == i) {
                            dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                        } else {
                            dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                        }
                        dbgPrintf("%d:", m->shorts[i * 2 + j]);
                    }
                }
                dbgPrintf("\n");
            }
            break;
        }
        case 2:
            dbgPrintf(text + 0x6E8);
            goto print_bytes;
        case 3:
            dbgPrintf("GUARD\n");
            goto print_bytes;
        case 4:
            dbgPrintf("HGUARD\n");
            goto print_bytes;
        case 5:
            dbgPrintf("UKEMI\n");
            goto print_bytes;
        case 6:
            dbgPrintf("ESCAPE\n");
            goto print_bytes;
        case 7:
            dbgPrintf(text + 0x6F4);
            goto print_bytes;
        case 8:
            dbgPrintf("LEVER\n");
            goto print_bytes;
        case 9:
            dbgPrintf("THROW\n");
            goto print_bytes;
        case 10:
            dbgPrintf(text + 0x700);
        print_bytes:
            for (i = 0; i < 0x10; i++) {
                if (i != 0 && i % 8 == 0) {
                    dbgPrintf("\n");
                }
                if (m->flags & 2) {
                    if (m->col == i) {
                        if (DBG_BLINK) {
                            dbgSetColor(0xFF, 0, 0, 0xFF);
                        } else {
                            dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                        }
                    } else if (gameWork.fight->difficulty >> 4 == i) {
                        dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf("%2x:", m->bytes[i]);
                } else {
                    if (m->col == i) {
                        if (DBG_BLINK) {
                            dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                        } else {
                            dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                        }
                    } else if (gameWork.fight->difficulty >> 4 == i) {
                        dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf("%2x:", m->bytes[i]);
                }
            }
            dbgPrintf("\n");
            break;
        case 11: {
            s32 i;
            s32 n;
            u32 flags;

            dbgPrintf("FLAG : ");
            n = 0;
            flags = *(u32 *)m->params;
            if (flags & 0x200) {
                DBG_FLAG_NAME("NOREACT");
                n++;
            }
            if (flags & 0x20) {
                DBG_FLAG_SEPARATOR(n);
                DBG_FLAG_NAME("FGGUARD");
                n++;
            }
            if (flags & 0x800) {
                DBG_FLAG_SEPARATOR(n);
                DBG_FLAG_NAME("LOWACT");
                n++;
            }
            if (flags & 0x1000) {
                DBG_FLAG_SEPARATOR(n);
                DBG_FLAG_NAME("MATK_GD");
                n++;
            }
            if (flags & 0x2000) {
                DBG_FLAG_SEPARATOR(n);
                if (n != 0 && n % 4 == 0) {
                    dbgPrintf(text + 0x70C);
                }
                DBG_FLAG_NAME("TBLMAX");
            }
            dbgPrintf("\n\n");
            for (i = 0; i < 5; i++) {
                if (m->value == i && DBG_BLINK) {
                    dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                } else {
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                }
                switch (i) {
                case 0: dbgPrintf(text + 0x718); break;
                case 1: dbgPrintf(text + 0x724); break;
                case 2: dbgPrintf("LOWACT "); break;
                case 3: dbgPrintf(text + 0x730); break;
                case 4: dbgPrintf("TBLMAX "); break;
                }
            }
            break;
        }
        case 12: {
            s16 flags;

            dbgPrintf(text + 0x73C);
            n = 0;
            flags = *m->shorts;
            if (flags & 1) {
                DBG_FLAG_NAME("REACT");
                n++;
            }
            if (flags & 2) {
                DBG_FLAG_SEPARATOR(n);
                DBG_FLAG_NAME("GUARD");
                n++;
            }
            if (flags & 4) {
                DBG_FLAG_SEPARATOR(n);
                DBG_FLAG_NAME("HGUAR");
                n++;
            }
            if (flags & 8) {
                DBG_FLAG_SEPARATOR(n);
                DBG_FLAG_NAME("UKEMI");
                n++;
            }
            if (flags & 0x10) {
                DBG_FLAG_SEPARATOR(n);
                if (n != 0 && n % 4 == 0) {
                    dbgPrintf(text + 0x748);
                }
                DBG_FLAG_NAME("ESCAP");
                n++;
            }
            if (flags & 0x20) {
                DBG_FLAG_SEPARATOR(n);
                if (n != 0 && n % 4 == 0) {
                    dbgPrintf(text + 0x748);
                }
                DBG_FLAG_NAME("FESCA");
                n++;
            }
            if (flags & 0x40) {
                DBG_FLAG_SEPARATOR(n);
                if (n != 0 && n % 4 == 0) {
                    dbgPrintf(text + 0x748);
                }
                DBG_FLAG_NAME("LEVER");
                n++;
            }
            if (flags & 0x80) {
                DBG_FLAG_SEPARATOR(n);
                if (n != 0 && n % 4 == 0) {
                    dbgPrintf(text + 0x748);
                }
                DBG_FLAG_NAME("THROW");
                n++;
            }
            if (flags & 0x100) {
                DBG_FLAG_SEPARATOR(n);
                if (n != 0 && n % 4 == 0) {
                    dbgPrintf(text + 0x748);
                }
                DBG_FLAG_NAME("UKATK");
            }
            dbgPrintf("\n\n");
            for (i = 0; i < 9; i++) {
                if (m->value == i && DBG_BLINK) {
                    dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                } else {
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                }
                switch (i) {
                case 0: dbgPrintf("REACT "); break;
                case 1: dbgPrintf("GUARD "); break;
                case 2: dbgPrintf("HGUAR "); break;
                case 3: dbgPrintf("UKEMI "); break;
                case 4: dbgPrintf("ESCAP "); break;
                case 5: dbgPrintf("FESCA "); break;
                case 6: dbgPrintf("LEVER "); break;
                case 7: dbgPrintf("THROW "); break;
                case 8: dbgPrintf("UKATK "); break;
                }
                if (i != 0 && i % 5 == 0) {
                    dbgPrintf("\n");
                }
            }
            break;
        }
        case 13:
            dbgPrintf(text + 0x758);
            if (DBG_BLINK) {
                dbgSetColor(0xFF, 0, 0, 0xFF);
            } else {
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            }
            dbgPrintf("%2x\n", (u8)m->value);
            break;
        case 14:
            dbgPrintf("FILE : ");
            if (m->flags & 2) {
                if (m->col != 0) {
                    if (DBG_BLINK) {
                        dbgSetColor(0xFF, 0, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf("YES\n");
                    dbgPrintf(text + 0x764);
                } else {
                    if (DBG_BLINK) {
                        dbgSetColor(0xFF, 0, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf("NO\n");
                }
            } else {
                if (m->col != 0) {
                    if (DBG_BLINK) {
                        dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf("YES\n");
                } else {
                    if (DBG_BLINK) {
                        dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf("NO\n");
                }
            }
            break;
        }
    } else {
        for (i = 0; i < 0x10; i++) {
            if ((s32)m->page == i && DBG_BLINK) {
                dbgSetColor(0xFF, 0xFF, 0, 0xFF);
            } else {
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            }
            switch (i) {
            case 0: dbgPrintf("RANGE\n"); break;
            case 1: dbgPrintf("WAIT\n"); break;
            case 2: dbgPrintf(text + 0x6E8); break;
            case 3: dbgPrintf("GUARD\n"); break;
            case 4: dbgPrintf("HGUARD\n"); break;
            case 5: dbgPrintf("UKEMI\n"); break;
            case 6: dbgPrintf("ESCAPE\n"); break;
            case 7: dbgPrintf(text + 0x6F4); break;
            case 8: dbgPrintf("LEVER\n"); break;
            case 9: dbgPrintf("THROW\n"); break;
            case 10: dbgPrintf(text + 0x700); break;
            case 11: dbgPrintf("FLAG\n"); break;
            case 12: dbgPrintf(text + 0x770); break;
            case 13: dbgPrintf("DIFFIC\n"); break;
            case 14: dbgPrintf("FILE\n"); break;
            case 15: dbgPrintf("EXIT\n"); break;
            }
        }
    }
    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    dbgSetCharSize(12.0f, 12.0f);
    dbgSetPos(0, 0, 1);
}

extern void testMenuInit(void *, void (*)(), s32, s32);
extern s32 padAdjustWrapV(void *, s32, s32);
extern s32 padAdjustClampH(void *, s32, s32);
extern s32 padAdjustWrapH(void *, s32, s32);
extern s32 padSetFlagOnPress(void *, u32, u32);
extern s32 padClearFlagOnPress(void *, u32, u32);
extern s32 padToggleFlagOnPress(void *, u32, u32);
extern s32 testMenuDraw(void *);

/* One frame of the debug menu: page selection, or editing the open page. */
static inline void DbgMenu_update(DbgMenu *m, S836 *e) {
    if (!(m->flags & 1)) {
        testMenuDraw(m);
        if (padAdjustWrapV(&m->page, 1, 0x10) != 0) {
            m->row = 0;
            m->col = 0;
            m->flags &= ~2;
        }
        if (padSetFlagOnPress(&m->flags, 0x100, 1) != 0) {
            m->value = 0;
        }
        if (padClearFlagOnPress(&m->flags, 0x200, 1) != 0) {
            m->page = -1;
        }
    } else {
        switch (m->page) {
        case 0:
            m->floats = e->range;
            padToggleFlagOnPress(&m->flags, 0x100, 2);
            if (m->flags & 2) {
                m->value = m->floats[m->col];
                padAdjustClampH(&m->value, 1, 0);
                m->floats[m->col] = m->value;
                padClearFlagOnPress(&m->flags, 0x200, 2);
            } else {
                padAdjustWrapH(&m->col, 1, 3);
                padClearFlagOnPress(&m->flags, 0x200, 1);
            }
            break;
        case 1:
            m->shorts = e->waitTable;
            padToggleFlagOnPress(&m->flags, 0x100, 2);
            if (m->flags & 2) {
                m->value = ((s16 (*)[2])m->shorts)[m->row][m->col];
                padAdjustClampH(&m->value, 1, 0);
                ((s16 (*)[2])m->shorts)[m->row][m->col] = m->value;
                padClearFlagOnPress(&m->flags, 0x200, 2);
            } else {
                padAdjustWrapV(&m->row, 1, 0x10);
                padAdjustWrapH(&m->col, 1, 2);
                padClearFlagOnPress(&m->flags, 0x200, 1);
            }
            break;
        case 2:
            m->bytes = e->reactTable;
            goto edit_bytes;
        case 3:
            m->bytes = e->guardTable;
            goto edit_bytes;
        case 4:
            m->bytes = e->hguardTable;
            goto edit_bytes;
        case 5:
            m->bytes = e->ukemiTable;
            goto edit_bytes;
        case 6:
            m->bytes = e->escapeTable;
            goto edit_bytes;
        case 7:
            m->bytes = e->fescapeTable;
            goto edit_bytes;
        case 8:
            m->bytes = e->leverTable;
            goto edit_bytes;
        case 9:
            m->bytes = e->throwTable;
            goto edit_bytes;
        case 10:
            m->bytes = e->ukemiAtkTable;
        edit_bytes:
            padToggleFlagOnPress(&m->flags, 0x100, 2);
            if (m->flags & 2) {
                m->value = m->bytes[m->col];
                padAdjustWrapH(&m->value, 1, 0x100);
                m->bytes[m->col] = m->value;
                padClearFlagOnPress(&m->flags, 0x200, 2);
            } else {
                if (padAll[8] & 8) {
                    if (m->col >= 8) {
                        m->col -= 8;
                    }
                } else if (padAll[8] & 4) {
                    if (m->col <= 7) {
                        m->col += 8;
                    }
                }
                padAdjustWrapH(&m->col, 1, 0x10);
                padClearFlagOnPress(&m->flags, 0x200, 1);
            }
            break;
        case 11:
            m->params = e;
            if (padSetFlagOnPress(&m->flags, 0x100, 2) != 0) {
                switch (m->value) {
                case 0: e->cpuFlags ^= 0x200; break;
                case 1: e->cpuFlags ^= 0x20; break;
                case 2: e->cpuFlags ^= 0x800; break;
                case 3: e->cpuFlags ^= 0x1000; break;
                case 4: e->cpuFlags ^= 0x2000; break;
                }
                m->flags &= ~2;
            }
            padAdjustWrapH(&m->value, 1, 5);
            padClearFlagOnPress(&m->flags, 0x200, 1);
            break;
        case 12:
            m->shorts = (s16 *)&e->tableFlags;
            if (padSetFlagOnPress(&m->flags, 0x100, 2) != 0) {
                switch (m->value) {
                case 0: e->tableFlags ^= 1; break;
                case 1: e->tableFlags ^= 2; break;
                case 2: e->tableFlags ^= 4; break;
                case 3: e->tableFlags ^= 8; break;
                case 4: e->tableFlags ^= 0x10; break;
                case 5: e->tableFlags ^= 0x20; break;
                case 6: e->tableFlags ^= 0x40; break;
                case 7: e->tableFlags ^= 0x80; break;
                case 8: e->tableFlags ^= 0x100; break;
                }
                m->flags &= ~2;
            }
            padAdjustWrapH(&m->value, 1, 9);
            padClearFlagOnPress(&m->flags, 0x200, 1);
            break;
        case 13:
            m->value = gameWork.fight->difficulty;
            padAdjustWrapH(&m->value, 1, 0x100);
            gameWork.fight->difficulty = m->value;
            padClearFlagOnPress(&m->flags, 0x300, 1);
            break;
        case 14:
            if (m->flags & 2) {
                if (m->col == 0) {
                    m->flags &= ~1;
                }
                m->flags &= ~2;
            } else {
                padAdjustWrapH(&m->col, 1, 2);
                padToggleFlagOnPress(&m->flags, 0x100, 2);
                padClearFlagOnPress(&m->flags, 0x200, 1);
            }
            break;
        default:
            m->page = -1;
            break;
        }
        testMenuDraw(m);
    }
}

s32 cpuDebugMenuRun(B87130_A *arg0) {
    extern void frameDraw(void);
    extern u8 frameWait(void);
    extern void padUpdate(void);
    DbgMenu menu;
    DbgMenu *m = &menu;
    B87130_O *o = arg0->f10->o;
    S836 *e = (S836 *)arg0->f14;
    s32 side = o->index;
    s32 x = side * 0x140 + 8;

    testMenuInit(m, cpuDebugMenuDraw, x, 0x3C);
    m->range = e->range;
    while (1) {
        DbgMenu_update(m, e);
        frameDraw();
        if (m->page == -1) {
            return 1;
        }
        frameWait();
        padUpdate();
    }
}

void cpuMakeKeys(B87130_A *arg0, s32 arg1, s32 arg2) {
    extern u32 inputMapMirror();
    extern s32 gaugeIsReady();
    extern u16 cpuKeyTable[];
    extern f64 lbl_80200D38;
    extern f64 lbl_80200D50;
    B87130_O *p = arg0->f10->o;
    B87130_O *c = p->enemy;
    B87130_E *e = arg0->f14;
    s32 var;
    s32 cnt;
    s32 cond;
    if (pauseState[0] == 0) {
        if (arg2 != 0) {
            var = e->keys;
        } else {
            var = 0;
        }
        if (!(p->actionFlags & 0xC0000000)) {
            if ((c->padHeld & 0x1A00) == 0x1A00) {
                var |= inputMapMirror(c, p, c->cpu->keys) & 3;
            }
            if (p->actionFlags & 0x8000) {
                if (!(p->actionFlags & 0x08000000) && (p->actionFlags & 0x30000) && (e->autoFlags & 0x40)) {
                    if (e->frames & 1) {
                        var = 0x20;
                    }
                    e->autoFlags |= 0x20000000;
                    goto end;
                } else if ((e->autoFlags & 4) && p->leverTime > 0) {
                    if (e->cpuFlags & 0x4000) {
                        var = 0x82;
                    } else {
                        var = 0x88;
                    }
                    e->cpuFlags ^= 0x4000;
                    e->autoFlags |= 0x20000000;
                    goto end;
                } else if (e->autoFlags & 0x3800) {
                    cnt = (e->autoFlags >> 11) & 7;
                    if (!(c->actionFlags & 0x20000000) && p->throwTime == 0x800) {
                        e->escapeCount++;
                        if (cnt == 5) {
                            cond = ((lcgNext((LcgObj *)e) & 0xFF) < 0x40) ? 1 : 0;
                        } else {
                            cond = (cnt <= e->escapeCount) ? 1 : 0;
                        }
                        if (cond != 0) {
                            e->escapeCount = 0;
                            var = cpuGetInputBits(p);
                            e->autoFlags |= 0x20000000;
                            goto end;
                        }
                    }
                    if (p->actionFlags & 0x100000) {
                        if (p->effectFlags & 0x10) {
                            if (!(e->autoFlags & 0x40000000)) {
                                e->escapeCount++;
                                e->autoFlags |= 0x40000000;
                                if (cnt == 5) {
                                    cond = ((lcgNext((LcgObj *)e) & 0xFF) < 0x80) ? 1 : 0;
                                } else {
                                    cond = (cnt <= e->escapeCount) ? 1 : 0;
                                }
                                if (cond != 0) {
                                    e->escapeCount = 0;
                                    var = 0x30;
                                    e->autoFlags |= 0x20000000;
                                    goto end;
                                }
                            }
                        } else if (e->autoFlags & 0x40000000) {
                            e->autoFlags &= 0xBFFFFFFF;
                        }
                    }
                } else if (e->escapeCount != 0) {
                    e->escapeCount = 0;
                }
            }
            if ((c->actionFlags & 0x80000000) && (c->attackFlags & 0x20000) && c->attackDelay <= c->rate * 2 && c->attackAfter <= 0) {
                if (p->chrFlags & 1) {
                    var |= 0x80;
                } else {
                    var |= 0x82;
                }
            }
        }
        if (e->autoFlags & 0xC000) {
            switch (e->autoFlags & 0xC000) {
            case 0x4000:
                if (c->form == 0) gaugeAdd((u8 *)c, 0x1E0);
                break;
            case 0x8000:
                if (p->form == 0) gaugeAdd((u8 *)p, 0x1E0);
                break;
            case 0xC000:
                if (p->form == 0) gaugeAdd((u8 *)p, 0x1E0);
                if (c->form == 0) gaugeAdd((u8 *)c, 0x1E0);
                break;
            }
        }
        if (e->autoFlags & 8) {
            if (e->autoFlags & 0x10000) {
                if (p->form / 16 != 3 && (e->frames & 1)) {
                    var |= 0x2000;
                }
            } else if (p->form == 0 && gaugeIsReady(p, 0) != 0 && (e->frames & 1)) {
                var |= 0x40;
            }
        }
        if (e->autoFlags & 0x10) {
            if (e->autoFlags & 0x20) {
                if (!(p->damageFlags & 0x20000000)) {
                    p->damageFlags |= 0x20000000;
                }
            } else {
                if (p->damageFlags & 0x20000000) {
                    p->damageFlags &= 0xDFFFFFFF;
                }
                if (!(p->damageFlags & 0x10000000)) {
                    p->damageFlags |= 0x10000000;
                }
            }
        } else if (p->damageFlags & 0x30000000) {
            p->damageFlags &= 0xCFFFFFFF;
        }
        if (e->autoFlags & 0x380) {
            s32 lvl = (e->autoFlags >> 7) & 7;
            if ((p->stateFlags & 0x40000) && c->hitCount >= lvl) {
                if ((p->actionFlags & 0x02000000) && (p->actionFlags & 0x8000) && p->ukemiTime <= 0) {
                    e->autoFlags |= 0x80000000;
                    var |= 0x30;
                }
            }
            if ((e->autoFlags & ((1 << 31) | (1 << 10))) == ((1 << 31) | (1 << 10))) {
                if (p->heightDiff > lbl_80200D38) {
                    if (p->heightDiff < lbl_80200D50 && (p->stateFlags & 0x4000)) {
                        if (p->form != 0) {
                            var = cpuKeyTable[lcgNext((LcgObj *)e) & 7];
                        } else {
                            var = cpuKeyTable[lcgNext((LcgObj *)e) & 3];
                        }
                    }
                } else {
                    e->autoFlags &= 0x7FFFFFFF;
                }
            }
        }
        var |= 0x400;
        if (e->autoFlags & 1) {
            var &= ~0x480;
        } else if ((e->autoFlags & 2) && !(var & 0x200)) {
            var &= ~0x80;
        }
end:
        e->keys = var;
        e->frames++;
    }
}
