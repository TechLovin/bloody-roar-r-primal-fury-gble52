#ifndef AUTO_TEXT_8006BEF8_H
#define AUTO_TEXT_8006BEF8_H

#include "common.h"

/*
 * The script engine. A script is a list of 32-bit words: the opcode's group in bits 24-31 (scrHandlers),
 * its number in bits 16-23, then operands (scrGetOperand). A script runs several threads.
 */

/* One thread. The operands 0 to 0x17 are the words of this struct. */
typedef struct ScrThread {
    /* 0x00 */ s32 wait;        /* frames times 256 until it goes on */
    /* 0x04 */ u32 *frameCode;  /* runs every frame after the thread itself */
    /* 0x08 */ s32 regs[17];    /* regs[0] of thread 1 is the argument of the script's creator */
    /* 0x4C */ s32 result;      /* of the last opcode */
    /* 0x50 */ s32 loopCount;
    /* 0x54 */ s32 cond;        /* value the branches test */
    /* 0x58 */ u32 *pc;         /* next word, NULL: the thread has ended */
    /* 0x5C */ s32 *sp;
} ScrThread; /* size: 0x60 */

typedef struct Script {
    /* 0x00 */ s32 size;        /* words allocated by scrAlloc */
    /* 0x04 */ s32 threadCount;
    /* 0x08 */ s32 globalCount;
    /* 0x0C */ s32 stackSize;   /* words of each thread */
    /* 0x10 */ ScrThread *threads; /* the first one is a ScrMain */
    /* 0x14 */ s32 *globals;
    /* 0x18 */ s32 *stacks;
    /* 0x1C */ struct Asset *asset;
    /* 0x20 */ char *code;
} Script; /* size: 0x24 */

/* Thread 0, which only runs the others. The operands 0x18 to 0x2F are its words. */
typedef struct ScrMain {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 current;     /* number of the running thread; its upper half tells what runs, 0 for pc */
    /* 0x08 */ u32 flags;       /* 1: stops during a pause, 4: scrDebugPrint prints, 8: message 1 does not end it, 0x10: takes no message */
    /* 0x0C */ s32 event;       /* given to the handler */
    /* 0x10 */ s32 eventMask;   /* events it handles: 0x100 message, 0x200 exit, 0x400, 0x800, 0x1000 timers */
    /* 0x14 */ u32 *handler;
    /* 0x18 */ s32 message;
    /* 0x1C */ s32 frame;
    /* 0x20 */ union {
        s32 timers[3];
        struct {
            struct Motion *motion;
            struct Model *model;
            struct ChrForm *form;
        } chr;                  /* in a fighter's script */
    } u;
    /* 0x2C */ s32 speed;       /* taken from each wait; 0x100 is one frame */
    /* 0x30 */ s32 unk30;
    /* 0x34 */ struct ScrTask *task;
    /* 0x38 */ struct Chr *chr; /* in the scripts of fighters and CPU opponents */
    /* 0x3C */ Script script;   /* copy; its code is where the script's addresses start */
} ScrMain; /* size: 0x60 */

/* The task that runs a script. */
typedef struct ScrTask {
    /* 0x00 */ s32 state;       /* 0xF0 ends it */
    /* 0x04 */ s32 arg;
    /* 0x08 */ Script script;
} ScrTask; /* size: 0x2C */

#define SCR_MAIN(script) ((ScrMain *)(script)->threads)

/* An address in the script's own file. */
static inline void *scrGetData(Script *script, u32 offset) {
    return SCR_MAIN(script)->script.code + offset;
}

typedef u32 *(*ScrOp)(Script *script, ScrThread *thread, u32 *pc);

s32 unlockRun(s32 unused0);
ScrTask *scrCreateFrom(char *code, s32 offset, s32 list, s32 arg);
ScrTask *scrCreateFromFirst(char *code, s32 offset, s32 list, s32 arg);
ScrTask *scrCreate(char *path, s32 list, s32 arg);
ScrTask *scrCreateFirst(char *path, s32 list, s32 arg);
void scrDebugPrint(Script *script, char *text);
void fn_8006CB4C(Script *unused0, s32 unused1);
void fn_8006CB50(Script *unused0, s32 unused1);
u32 *scrGetOperand(Script *script, ScrThread *thread, s32 **out, u32 *pc);
u32 *scrGetTwoOperands(Script *script, ScrThread *thread, s32 **out1, s32 **out2, u32 *pc);
s32 scrSendMessage(Script *script, s32 unused1, u32 *message);

/* the opcode groups, in text_8006D608.c to text_800813F0.c */
u32 *scrOpSys(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpFlow(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpTask(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpStack(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpInt(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpChar(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpShort(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpInt64(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpFloat(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpPointer(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpIntVec(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpVec(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpMtx(Script *script, ScrThread *thread, u32 *pc);
u32 *fn_8007253C(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpHeap(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpFile(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpGObj(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpAsset(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpModel(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpMot(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpCol(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpPause(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpSnd(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpDebugFile(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpTxg(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpDbg(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpLight(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpCam(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpAnim(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpBone(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpFade(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpMtxJoint(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpEffect(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpParticle(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpText(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpSprite(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpPrim(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpMenu2D(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpGameMenu(Script *script, ScrThread *thread, u32 *pc);
u32 *fn_8007BD7C(Script *script, ScrThread *thread, u32 *pc);
u32 *fn_8007BD84(Script *script, ScrThread *thread, u32 *pc);
u32 *fn_8007BD8C(Script *script, ScrThread *thread, u32 *pc);
u32 *fn_8007BD94(Script *script, ScrThread *thread, u32 *pc);
u32 *fn_8007BD9C(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpGame(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpPlayer(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpFight(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpChr(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpAttack(Script *owner, ScrThread *thread, u32 *pc);
u32 *scrOpFightCam(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpStage(Script *script, ScrThread *thread, u32 *pc);
u32 *scrOpAction(Script *owner, ScrThread *thread, u32 *pc);
u32 *scrOpReplay(Script *script, ScrThread *thread, u32 *pc);
u32 *cpuRunOp(Script *script, ScrThread *thread, u32 *pc);

#endif
