/* 0x8006D608-0x80072544. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern u32 HSD_Rand();

/* one script task: registers, resume address and stack pointer */
typedef struct SeqTask {
    s32 wait;
    s32 status;
    u8 pad8[0x48];
    s32 loopCount;
    s32 flag;
    s32 pc;
    s32 *sp;
} SeqTask;
typedef struct SeqCtx {
    s32 unk0;
    s32 taskCount;
    s32 unk8;
    s32 stackSize;
    SeqTask *tasks;
    s32 unk14;
    s32 *stacks;
} SeqCtx;

extern void PSMTXConcat(void *, void *, void *);
extern void PSMTXConcat(void *, void *, void *);
extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
s32 taskSendAll(s32 n);
void *fn_8006C780(s32 arg0, s32 arg1, s32 arg2);
extern f32 *lbl_801FF46C;
extern void PSMTXIdentity(void *);
extern void PSMTXCopy(void *, void *);
s32 mathAtan2(f32 x, f32 y);
extern f32 *lbl_801FF46C;
extern f32 *lbl_801FF46C;
void *memset(void *, int, unsigned long);
void taskRun(void *arg0);
s32 taskReply(void);
s32 taskSendAll(s32 arg0);
s32 taskSendAllMax(s32 arg0, s32 arg1);
s32 taskSend(void *arg0);
s32 taskSendList(s32 arg0, s32 arg1, s32 arg2);
extern void PSMTXCopy(void *dst, void *src);
void PSMTXIdentity(void *);
void editAttackFlags(u8 *arg0, void *arg1, u32 *arg2);
extern s32 taskSendAll(s32);
extern void *memset(void *, int, u32);
s32 sprintf(char *s, const char *fmt, ...);
extern u32 HSD_Rand();
extern u32 HSD_Rand();
void *fn_8006C658(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void *fn_8006C6EC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void *fn_8006C780(s32 arg0, s32 arg1, s32 arg2);
void *fn_8006C828(s32 arg0, s32 arg1, s32 arg2);
void scrDebugPrint(void *arg0, s32 arg1);
void fn_8006CB4C(void);
void fn_8006CB50(void);
u32 *scrGetOperand(void *arg0, void *arg1, s32 **arg2, u32 *arg3);
u32 *scrGetTwoOperands(void *arg0, void *arg1, s32 **arg2, s32 **arg3, u32 *arg4);
extern char lbl_801857C8[];
extern void fn_8006CB4C();
extern void fn_8006CB50();
u32 *fn_8006D608(s32 *ctx, u8 *p2, u32 *p) {
    char buf[0x100];
    s32 off;
    s32 i;
    u32 w;

    switch ((*p >> 16) & 0xFF) {
    case 0:
        p = 0;
        break;
    case 1:
        *(s32 *)(p2 + 0x58) = 0;
        p = 0;
        break;
    case 2:
        for (i = 1, off = 0x60; i < ctx[1]; i++) {
            *(s32 *)((u8 *)ctx[4] + off + 0x58) = 0;
            *(s32 *)((u8 *)ctx[4] + off + 4) = 0;
            off += 0x60;
        }
        p = 0;
        break;
    case 3:
        sprintf(buf, lbl_801857C8, ctx, p2, p);
        scrDebugPrint(ctx, (s32)buf);
        if (*(s32 *)((u8 *)ctx[4] + 0x30) > 0) {
            fn_8006CB4C(ctx, 0);
            fn_8006CB50(ctx, -1);
        }
        *(s32 *)1 = 0;
        p += 1;
        break;
    case 4:
        p += 1;
        scrDebugPrint(ctx, (s32)p);
        while (1) {
            w = *p;
            if ((w & 0xFF000000) == 0 || (w & 0xFF0000) == 0 || (w & 0xFF00) == 0 || (w & 0xFF) == 0) {
                break;
            }
            p += 1;
        }
        p += 1;
        break;
    case 5:
        fn_8006CB4C(ctx, 0);
        p += 1;
        break;
    case 6:
        fn_8006CB50(ctx, -1);
        p += 1;
        break;
    case 7:
        p += 1;
        *(u32 *)((u8 *)ctx[4] + 8) &= ~0x10;
        *(s32 *)((u8 *)ctx[4] + 0x5C) = ctx[8];
        break;
    case 8:
        memset((void *)ctx[5], 0, ctx[2] * 4);
        p += 1;
        break;
    }
    return p;
}

static inline void SeqPush(SeqTask *task, s32 value) {
    task->sp -= 1;
    *task->sp = value;
}

static inline u32 *SeqPop(SeqTask *task) {
    s32 value = *task->sp;
    task->sp += 1;
    return (u32 *)value;
}

/* script offsets are relative to the base address kept in the first task's sp */
static inline u32 *SeqAddr(SeqCtx *ctx, s32 offset) {
    return (u32 *)((s32)ctx->tasks->sp + offset);
}

static inline s32 SeqOffset(SeqCtx *ctx, s32 addr) {
    return addr - (s32)ctx->tasks->sp;
}

u32 *fn_8006D7D0(SeqCtx *ctx, SeqTask *task, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
    s32 *a;
    s32 idx;
    s32 n;

    switch ((*p >> 16) & 0xFF) {
    case 0:
        switch (ctx->tasks->status >> 16) {
        case -4:
        case -3:
        case -2:
        case -1:
            break;
        default:
            task->wait += (*p & 0xFFFF) << 8;
            task->pc = (s32)(p + 1);
            break;
        }
        p = 0;
        break;
    case 1:
        p = scrGetOperand(ctx, task, &a, p);
        switch (ctx->tasks->status >> 16) {
        case -4:
        case -3:
        case -2:
        case -1:
            break;
        default:
            task->wait += *a << 8;
            task->pc = (s32)p;
            break;
        }
        p = 0;
        break;
    case 2:
        idx = (s16)*p;
        ctx->tasks[idx].pc = (s32)SeqAddr(ctx, p[1]);
        p += 2;
        ctx->tasks[idx].wait = 0;
        switch (ctx->tasks->status >> 16) {
        case -4:
        case -3:
        case -2:
        case -1:
            if ((ctx->tasks->status & 0xFFFF) != idx) {
                ctx->tasks[idx].sp = ctx->stacks + ctx->stackSize * (ctx->taskCount - idx);
            }
            break;
        default:
            ctx->tasks[idx].sp = ctx->stacks + ctx->stackSize * (ctx->taskCount - idx);
            if ((ctx->tasks->status & 0xFFFF) == idx) {
                p = (u32 *)ctx->tasks[idx].pc;
            }
            break;
        }
        break;
    case 3:
        p = scrGetOperand(ctx, task, &a, p);
        idx = *a;
        ctx->tasks[idx].pc = (s32)SeqAddr(ctx, *p);
        p++;
        ctx->tasks[idx].wait = 0;
        switch (ctx->tasks->status >> 16) {
        case -4:
        case -3:
        case -2:
        case -1:
            if ((ctx->tasks->status & 0xFFFF) != idx) {
                ctx->tasks[idx].sp = ctx->stacks + ctx->stackSize * (ctx->taskCount - idx);
            }
            break;
        default:
            ctx->tasks[idx].sp = ctx->stacks + ctx->stackSize * (ctx->taskCount - idx);
            if ((ctx->tasks->status & 0xFFFF) == idx) {
                p = (u32 *)ctx->tasks[idx].pc;
            }
            break;
        }
        break;
    case 4:
        ctx->tasks[(s16)*p].pc = 0;
        p++;
        break;
    case 5:
        p = scrGetOperand(ctx, task, &a, p);
        ctx->tasks[*a].pc = 0;
        break;
    case 6:
        if (ctx->tasks[(s16)*p].pc != 0) p = 0; else p++;
        break;
    case 7:
        p = scrGetOperand(ctx, task, &a, p);
        if (ctx->tasks[*a].pc != 0) p = 0;
        break;
    case 50:
        p = SeqAddr(ctx, p[1]);
        break;
    case 51:
        if (task->flag == 0) p = SeqAddr(ctx, p[1]); else p += 2;
        break;
    case 52:
        if (task->flag != 0) p = SeqAddr(ctx, p[1]); else p += 2;
        break;
    case 53:
        if (task->flag > 0) p = SeqAddr(ctx, p[1]); else p += 2;
        break;
    case 54:
        if (task->flag >= 0) p = SeqAddr(ctx, p[1]); else p += 2;
        break;
    case 55:
        if (task->flag < 0) p = SeqAddr(ctx, p[1]); else p += 2;
        break;
    case 56:
        if (task->flag <= 0) p = SeqAddr(ctx, p[1]); else p += 2;
        break;
    case 57:
        if (task->flag < 0) p = SeqAddr(ctx, p[1]); else p += 2;
        break;
    case 58:
        if (task->flag >= 0) p = SeqAddr(ctx, p[1]); else p += 2;
        break;
    case 59:
        if (task->loopCount < 0) {
            p = SeqAddr(ctx, p[1]);
        } else {
            task->loopCount -= 1;
            if (task->loopCount != 0) p = SeqAddr(ctx, p[1]); else p += 2;
        }
        break;
    case 60:
        SeqPush(task, (s32)(p + 2));
        p = SeqAddr(ctx, p[1]);
        break;
    case 61:
        if (task->flag == 0) { SeqPush(task, (s32)(p + 2)); p = SeqAddr(ctx, p[1]); } else p += 2;
        break;
    case 62:
        if (task->flag != 0) { SeqPush(task, (s32)(p + 2)); p = SeqAddr(ctx, p[1]); } else p += 2;
        break;
    case 63:
        if (task->flag > 0) { SeqPush(task, (s32)(p + 2)); p = SeqAddr(ctx, p[1]); } else p += 2;
        break;
    case 64:
        if (task->flag >= 0) { SeqPush(task, (s32)(p + 2)); p = SeqAddr(ctx, p[1]); } else p += 2;
        break;
    case 65:
        if (task->flag < 0) { SeqPush(task, (s32)(p + 2)); p = SeqAddr(ctx, p[1]); } else p += 2;
        break;
    case 66:
        if (task->flag <= 0) { SeqPush(task, (s32)(p + 2)); p = SeqAddr(ctx, p[1]); } else p += 2;
        break;
    case 67:
        if (task->flag < 0) { SeqPush(task, (s32)(p + 2)); p = SeqAddr(ctx, p[1]); } else p += 2;
        break;
    case 68:
        if (task->flag >= 0) { SeqPush(task, (s32)(p + 2)); p = SeqAddr(ctx, p[1]); } else p += 2;
        break;
    case 69:
        p = SeqPop(task);
        break;
    case 70:
        if (task->flag == 0) p = SeqPop(task); else p++;
        break;
    case 71:
        if (task->flag != 0) p = SeqPop(task); else p++;
        break;
    case 72:
        if (task->flag > 0) p = SeqPop(task); else p++;
        break;
    case 73:
        if (task->flag >= 0) p = SeqPop(task); else p++;
        break;
    case 74:
        if (task->flag < 0) p = SeqPop(task); else p++;
        break;
    case 75:
        if (task->flag <= 0) p = SeqPop(task); else p++;
        break;
    case 76:
        if (task->flag < 0) p = SeqPop(task); else p++;
        break;
    case 77:
        if (task->flag >= 0) p = SeqPop(task); else p++;
        break;
    case 78:
        p = scrGetOperand(ctx, task, &a, p);
        task->loopCount = *a;
        SeqPush(task, (s32)(p + 1));
        break;
    case 79:
        if (task->loopCount < 0) {
            p = SeqPop(task);
        } else {
            task->loopCount -= 1;
            if (task->loopCount != 0) p = SeqPop(task); else p++;
        }
        break;
    case 80:
        p = scrGetOperand(ctx, task, &a, p);
        idx = *a;
        n = *p++;
        if (idx < 0 || idx >= n || p[idx] == 0) {
            p += n;
        } else {
            p = SeqAddr(ctx, p[idx]);
        }
        break;
    case 81:
        p = scrGetOperand(ctx, task, &a, p);
        idx = *a;
        n = *p++;
        if (idx < 0 || idx >= n || p[idx] == 0) {
            p += n;
        } else {
            SeqPush(task, (s32)(p + n));
            p = SeqAddr(ctx, p[idx]);
        }
        break;
    }
    return p;
}

u32 *fn_8006E1B0(void *a0, u8 *a1, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
    extern void taskSend(s32, s32);
    s32 *a;
    s32 *b;
    s32 r;
    s32 *t;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = (s32)fn_8006C6EC(*(s32 *)((u8 *)a0 + 0x20), *p, *a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        p++;
        break;
    case 1:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = (s32)fn_8006C658(*(s32 *)((u8 *)a0 + 0x20), *p, *a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        p++;
        break;
    case 2:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = (s32)fn_8006C828((s32)p, *a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        for (;;) {
            if (!(*p & 0xFF000000) || !(*p & 0xFF0000) || !(*p & 0xFF00) || !(*p & 0xFF)) {
                break;
            }
            p++;
        }
        p++;
        break;
    case 3:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = (s32)fn_8006C780((s32)p, *a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        for (;;) {
            if (!(*p & 0xFF000000) || !(*p & 0xFF0000) || !(*p & 0xFF00) || !(*p & 0xFF)) {
                break;
            }
            p++;
        }
        p++;
        break;
    case 4:
        t = *(s32 **)(a1 + 0x5C);
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = (s32)fn_8006C828(*a, *b, *t);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    case 5:
        t = *(s32 **)(a1 + 0x5C);
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = (s32)fn_8006C780(*a, *b, *t);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    case 6:
        p = scrGetOperand(a0, a1, &a, p);
        taskSendAll(*a);
        break;
    case 7:
        p = scrGetOperand(a0, a1, &a, p);
        taskRun((void *)*a);
        break;
    case 8:
        p = scrGetOperand(a0, a1, &a, p);
        r = *(s32 *)(*a + 0x18);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 9:
        p = scrGetOperand(a0, a1, &a, p);
        r = *(s32 *)(*a + 0x34);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 10:
        r = *(s32 *)(*(u8 **)((u8 *)a0 + 0x10) + 0x34);
        p++;
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 11:
        r = *(s32 *)((u8 *)a0 + 0x10);
        p++;
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 12:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        taskSendAllMax(*a, *b);
        break;
    case 13:
        p++;
        taskReply();
        break;
    case 14:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        taskSend(*a, *b);
        break;
    case 15:
        t = *(s32 **)(a1 + 0x5C);
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        taskSendList(*a, *b, *t);
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    }
    return p;
}

u32 *fn_8006E5C0(void *a0, u8 *a1, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
    s32 *a;
    s32 *b;
    s32 t;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a = *b;
        break;
    case 1:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *b = *a;
        break;
    case 2:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        t = *a;
        *a = *b;
        *b = t;
        break;
    case 3: {
        s32 *c;
        s32 v;
        p = scrGetOperand(a0, a1, &a, p);
        v = *a;
        *(s32 **)(a1 + 0x5C) -= 1;
        **(s32 **)(a1 + 0x5C) = v;
        break;
    }
    case 4: {
        s32 *d;
        p = scrGetOperand(a0, a1, &a, p);
        t = **(s32 **)(a1 + 0x5C);
        *(s32 **)(a1 + 0x5C) += 1;
        *a = t;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    }
    }
    return p;
}

u32 *fn_8006E71C(void *a0, u8 *a1, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
    extern void editAttackFlags(void *, void *, u32 *);
    extern void scrDebugPrint(void *, char *);
    extern int sprintf(char *, char *, ...);
    extern u32 HSD_Rand(void);
    extern char lbl_8018599C[];
    s32 *a;
    s32 *b;
    switch ((*p >> 16) & 0xFF) {
    case 0: {
        f64 buf[0x20];
        s32 v;
        p = scrGetOperand(a0, a1, &a, p);
        v = *a;
        sprintf((char *)buf, lbl_8018599C, v, v);
        scrDebugPrint(a0, (char *)buf);
        break;
    }
    case 1:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(f32 *)a = (f32)*b;
        break;
    case 2:
        editAttackFlags(a0, a1, p);
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a = *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 3:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *a & *b;
        break;
    case 4:
        editAttackFlags(a0, a1, p);
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a &= ~*b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 5:
        p = scrGetOperand(a0, a1, &a, p);
        *a += 1;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 6:
        p = scrGetOperand(a0, a1, &a, p);
        *a -= 1;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 7:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a += *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 8:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a -= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 9:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a *= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 10:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a /= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 11:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a <<= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 12:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a >>= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 13:
        editAttackFlags(a0, a1, p);
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a &= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 14:
        editAttackFlags(a0, a1, p);
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a |= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 15:
        editAttackFlags(a0, a1, p);
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a ^= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 16:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a = ~*b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 17:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *a - *b;
        break;
    case 18:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a = -*b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 19:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a = ((*b) << 16) >> 16;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 20: {
        s32 *t;
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        t = *(s32 **)(a1 + 0x5C);
        *a = (*a < *b) ? *b : ((*a > *t) ? *t : *a);
        *(s32 *)(a1 + 0x54) = *a;
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    }
    case 21: {
        s32 lo;
        s32 *t;
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        t = *(s32 **)(a1 + 0x5C);
        lo = *b;
        *a = lo + (((*t - lo) * (u16)HSD_Rand()) / 65536);
        *(s32 *)(a1 + 0x54) = *a;
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    }
    }
    return p;
}

u32 *fn_8006EDD4(void *a0, u8 *a1, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, void *, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, void *, void *, u32 *);
    extern void scrDebugPrint(void *, char *);
    extern int sprintf(char *, char *, ...);
    extern u32 HSD_Rand(void);
    extern char lbl_8018599C[];
    s8 *a;
    s8 *b;
    switch ((*p >> 16) & 0xFF) {
    case 0: {
        char buf[0x100];
        p = scrGetOperand(a0, a1, &a, p);
        sprintf(buf, lbl_8018599C, *a, *a);
        scrDebugPrint(a0, buf);
        break;
    }
    case 1:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(f32 *)a = (f32)*b;
        break;
    case 2:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a = *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 3:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *a & *b;
        break;
    case 4:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a &= ~*b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 5:
        p = scrGetOperand(a0, a1, &a, p);
        *a += 1;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 6:
        p = scrGetOperand(a0, a1, &a, p);
        *a -= 1;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 7:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a += *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 8:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a -= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 9:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a *= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 10:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a /= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 11:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a <<= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 12:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a >>= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 13:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a &= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 14:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a |= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 15:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a ^= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 16:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a = ~*b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 17:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *a - *b;
        break;
    case 18:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a = -*b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 19:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a = ((*b << 16) >> 16);
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 20: {
        s32 x, y, v;
        s32 *st;
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        x = *a;
        y = *b;
        st = *(s32 **)(a1 + 0x5C);
        if (x < y) {
            v = y;
        } else if (x > *st) {
            v = *st;
        } else {
            v = x;
        }
        *a = v;
        *(s32 *)(a1 + 0x54) = *a;
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    }
    case 21: {
        s8 x;
        s32 *st;
        s8 r;
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        st = *(s32 **)(a1 + 0x5C);
        x = *b;
        r = x + (((*st - x) * (u16)HSD_Rand()) / 65536);
        *a = r;
        *(s32 *)(a1 + 0x54) = *a;
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    }
    case 22: {
        s32 *c;
        p = scrGetTwoOperands(a0, a1, &c, &b, p);
        *c = *b;
        *(s32 *)(a1 + 0x54) = *c;
        break;
    }
    }
    return p;
}

u32 *fn_8006F51C(void *arg0, u8 *arg1, u32 *arg2) {
    extern int sprintf(char *, char *, ...);
    extern char lbl_8018599C[];
    u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
    void scrDebugPrint(void *, char *);
    s32 *a;
    s32 *b;
    char buf[0x100];
    s32 n;
    s32 *spA;
    switch ((*arg2 >> 16) & 0xFF) {
    case 0:
        arg2 = scrGetOperand(arg0, arg1, &a, arg2);
        n = sprintf(buf, lbl_8018599C, *(s16 *)a, *(s16 *)a);
        scrDebugPrint(arg0, buf);
        break;
    case 1:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *(f32 *)a = *(s16 *)b;
        break;
    case 2:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *(s16 *)a = *(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 3:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *(s32 *)(arg1 + 0x54) = *(s16 *)a & *(s16 *)b;
        break;
    case 4:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *(s16 *)a = *(s16 *)a & ~*(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 5:
        arg2 = scrGetOperand(arg0, arg1, &a, arg2);
        *(s16 *)a = *(s16 *)a + 1;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 6:
        arg2 = scrGetOperand(arg0, arg1, &a, arg2);
        *(s16 *)a = *(s16 *)a - 1;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 7:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *(s16 *)a = *(s16 *)a + *(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 8:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *(s16 *)a -= *(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 9:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *(s16 *)a = *(s16 *)a * *(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 10:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *(s16 *)a = *(s16 *)a / *(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 11:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *(s16 *)a = *(s16 *)a << *(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 12:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *(s16 *)a = *(s16 *)a >> *(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 13:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *(s16 *)a = *(s16 *)a & *(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 14:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *(s16 *)a = *(s16 *)a | *(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 15:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *(s16 *)a = *(s16 *)a ^ *(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 16:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *(s16 *)a = ~*(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 17:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *(s32 *)(arg1 + 0x54) = *(s16 *)a - *(s16 *)b;
        break;
    case 18:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *(s16 *)a = -*(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 19:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *(s16 *)a = (*(s16 *)b << 16) >> 16;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 20: {
        s32 lo, v, r;
        s32 *hi;
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        lo = *(s16 *)b;
        v = *(s16 *)a;
        hi = *(s32 **)(arg1 + 0x5C);
        if (v < lo) {
            r = lo;
        } else if (v > *hi) {
            r = *hi;
        } else {
            r = v;
        }
        *(s16 *)a = (s16)r;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        *(s32 *)(arg1 + 0x5C) += 4;
        break;
    }
    case 21: {
        s32 lo, r;
        s32 *hi;
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        hi = *(s32 **)(arg1 + 0x5C);
        lo = *(s16 *)b;
        r = lo + (((*hi - lo) * (u16)HSD_Rand()) / 0x10000);
        *(s16 *)a = (s16)r;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        *(s32 *)(arg1 + 0x5C) += 4;
        break;
    }
    case 22:
        arg2 = scrGetTwoOperands(arg0, arg1, &spA, &b, arg2);
        *spA = *(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *spA;
        break;
    }
    return arg2;
}

u32 *fn_8006FBD8(void *arg0, u8 *arg1, u32 *arg2) {
    extern u32 *scrGetOperand(void *, void *, void *, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, void *, void *, u32 *);
    extern int sprintf(char *, char *, ...);
    extern void scrDebugPrint(void *, char *);
    extern char lbl_8018599C[];
    s64 *a;
    s64 *b;
    char buf[0x100];
    s32 n;

    switch ((*arg2 >> 16) & 0xFF) {
    case 0:
        arg2 = scrGetOperand(arg0, arg1, &a, arg2);
        n = sprintf(buf, lbl_8018599C, *a, *a);
        scrDebugPrint(arg0, buf);
        break;
    case 1:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *(f32 *)a = (s32)*b;
        break;
    case 2:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *a = *b;
        *(s32 *)(arg1 + 0x54) = *a ? 1 : 0;
        break;
    case 3:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *(s32 *)(arg1 + 0x54) = (*a & *b) ? 1 : 0;
        break;
    case 4:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *a &= ~*b;
        *(s32 *)(arg1 + 0x54) = *a ? 1 : 0;
        break;
    case 5:
        arg2 = scrGetOperand(arg0, arg1, &a, arg2);
        *a += 1;
        *(s32 *)(arg1 + 0x54) = *a;
        break;
    case 6:
        arg2 = scrGetOperand(arg0, arg1, &a, arg2);
        *a -= 1;
        *(s32 *)(arg1 + 0x54) = *a;
        break;
    case 7:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *a += *b;
        *(s32 *)(arg1 + 0x54) = *a;
        break;
    case 8:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *a -= *b;
        *(s32 *)(arg1 + 0x54) = *a;
        break;
    case 9:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *a *= *b;
        *(s32 *)(arg1 + 0x54) = *a;
        break;
    case 10:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *a /= *b;
        *(s32 *)(arg1 + 0x54) = *a;
        break;
    case 11:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *a <<= *b;
        *(s32 *)(arg1 + 0x54) = *a;
        break;
    case 12:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *a >>= *b;
        *(s32 *)(arg1 + 0x54) = *a;
        break;
    case 13:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *a &= *b;
        *(s32 *)(arg1 + 0x54) = *a;
        break;
    case 14:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *a |= *b;
        *(s32 *)(arg1 + 0x54) = *a;
        break;
    case 15:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *a ^= *b;
        *(s32 *)(arg1 + 0x54) = *a;
        break;
    case 16:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *a = ~*b;
        *(s32 *)(arg1 + 0x54) = *a;
        break;
    case 17:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *(s32 *)(arg1 + 0x54) = *a - *b;
        break;
    case 18:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        *a = -*b;
        *(s32 *)(arg1 + 0x54) = *a;
        break;
    case 19:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        break;
    case 20:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        break;
    case 21:
        arg2 = scrGetTwoOperands(arg0, arg1, &a, &b, arg2);
        break;
    case 22:
        break;
    }
    return arg2;
}

static inline f32 fsqrt_80200B8C(f32 x) {
    volatile f32 y;
    if (x > 0.0f) {
        f64 guess = __frsqrte((f64)x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        y = (f32)(x * guess);
        return y;
    }
    return x;
}

u32 *fn_800702D0(void *a0, u8 *a1, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, void *, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, void *, void *, u32 *);
    extern int sprintf(char *, char *, ...);
    extern void scrDebugPrint(void *, char *);
    extern s32 mathAtan2(f32, f32);
    extern s32 HSD_Rand();
    extern char lbl_801FE6A8;
    extern f32 *lbl_801FF46C;
    f32 *a;
    f32 *b;
    char buf[0x100];
    u32 op = (*p >> 16) & 0xFF;
    switch (op) {
    case 0:
        p = scrGetOperand(a0, a1, &a, p);
        sprintf(buf, &lbl_801FE6A8, *a);
        scrDebugPrint(a0, buf);
        break;
    case 1: {
        s32 *ia;
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        ia = (s32 *)a;
        *ia = (s32)*b;
        *(s32 *)(a1 + 0x54) = *ia;
        break;
    }
    case 2:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a = *b;
        break;
    case 3:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a = *a + *b;
        break;
    case 4:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a = *a - *b;
        break;
    case 5:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a = *a * *b;
        break;
    case 6:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a = *a / *b;
        break;
    case 7:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        if (*a - *b > 0.0001f) {
            *(s32 *)(a1 + 0x54) = 1;
        } else if (*b - *a > 0.0001f) {
            *(s32 *)(a1 + 0x54) = -1;
        } else {
            *(s32 *)(a1 + 0x54) = 0;
        }
        break;
    case 8:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a = -*b;
        break;
    case 9:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a = fsqrt_80200B8C(*b);
        break;
    case 10:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *a = fsqrt_80200B8C(1.0f / *b);
        break;
    case 11: {
        s32 t;
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        t = (*(s32 *)b + 2) >> 2;
        *a = lbl_801FF46C[t & 0x3FFF];
        break;
    }
    case 12: {
        s32 t;
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        t = (*(s32 *)b + 2) >> 2;
        *a = lbl_801FF46C[(t + 0x1000) & 0x3FFF];
        break;
    }
    case 13: {
        s32 t;
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        t = (*(s32 *)b + 2) >> 2;
        *a = lbl_801FF46C[t & 0x3FFF] / lbl_801FF46C[(t + 0x1000) & 0x3FFF];
        break;
    }
    case 14: {
        f32 *q = *(f32 **)(a1 + 0x5c);
        s32 *c;
        p = scrGetTwoOperands(a0, a1, &c, &b, p);
        *c = mathAtan2(*b, *q);
        *(u8 **)(a1 + 0x5c) += 4;
        break;
    }
    case 15: {
        f32 *max;
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        max = *(f32 **)(a1 + 0x5c);
        *a = *a < *b ? *b : (*a > *max ? *max : *a);
        *(u8 **)(a1 + 0x5c) += 4;
        break;
    }
    case 16: {
        f32 *q;
        f32 lo;
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        q = *(f32 **)(a1 + 0x5c);
        lo = *b;
        *a = lo + ((*q - lo) * (f32)HSD_Rand()) / 65536.0f;
        *(u8 **)(a1 + 0x5c) += 4;
        break;
    }
    }
    return p;
}

u32 *fn_80070894(SeqCtx *ctx, SeqTask *task, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
    extern char lbl_801FE6B0;
    s32 *a;
    s32 *b;
    char buf[0x100];
    s32 idx;
    s32 value;
    u32 *pc;

    switch ((*p >> 16) & 0xFF) {
    case 0:
        p = scrGetOperand(ctx, task, &a, p);
        sprintf(buf, &lbl_801FE6B0, *a);
        scrDebugPrint(ctx, (s32)buf);
        break;
    case 1:
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        *a = *b;
        task->flag = *a;
        break;
    case 2:
        p = scrGetOperand(ctx, task, &a, p);
        SeqPop(task);
        task->flag = *a;
        break;
    case 3:
        p = scrGetOperand(ctx, task, &a, p);
        *a -= 4;
        task->flag = *a;
        break;
    case 4:
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        *a += *b;
        task->flag = *a;
        break;
    case 5:
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        *a -= *b;
        task->flag = *a;
        break;
    case 6:
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        task->flag = *a - *b;
        break;
    case 7:
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        *a = (s32)b;
        break;
    case 8:
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        *a = (s32)SeqAddr(ctx, *b);
        break;
    case 9:
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        *a = SeqOffset(ctx, *b);
        break;
    case 10:
        p = scrGetOperand(ctx, task, &a, p);
        SeqPush(task, (s32)a);
        break;
    case 11:
        p = scrGetOperand(ctx, task, &a, p);
        value = (s32)SeqPop(task);
        *a = value;
        break;
    case 12:
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        value = SeqAddr(ctx, *p++)[*b];
        *a = value;
        break;
    case 20:
        p = scrGetOperand(ctx, task, &a, p);
        p = SeqAddr(ctx, *a);
        break;
    case 21:
        p = scrGetOperand(ctx, task, &a, p);
        if (task->flag == 0) p = SeqAddr(ctx, *a); else p++;
        break;
    case 22:
        p = scrGetOperand(ctx, task, &a, p);
        if (task->flag != 0) p = SeqAddr(ctx, *a); else p++;
        break;
    case 23:
        p = scrGetOperand(ctx, task, &a, p);
        if (task->flag > 0) p = SeqAddr(ctx, *a); else p++;
        break;
    case 24:
        p = scrGetOperand(ctx, task, &a, p);
        if (task->flag >= 0) p = SeqAddr(ctx, *a); else p++;
        break;
    case 25:
        p = scrGetOperand(ctx, task, &a, p);
        if (task->flag < 0) p = SeqAddr(ctx, *a); else p++;
        break;
    case 26:
        p = scrGetOperand(ctx, task, &a, p);
        if (task->flag <= 0) p = SeqAddr(ctx, *a); else p++;
        break;
    case 27:
        p = scrGetOperand(ctx, task, &a, p);
        if (task->flag < 0) p = SeqAddr(ctx, *a); else p++;
        break;
    case 28:
        p = scrGetOperand(ctx, task, &a, p);
        if (task->flag >= 0) p = SeqAddr(ctx, *a); else p++;
        break;
    case 29:
        p = scrGetOperand(ctx, task, &a, p);
        SeqPush(task, (s32)p);
        p = SeqAddr(ctx, *a);
        break;
    case 30:
        p = scrGetOperand(ctx, task, &a, p);
        if (task->flag == 0) { SeqPush(task, (s32)p); p = SeqAddr(ctx, *a); }
        break;
    case 31:
        p = scrGetOperand(ctx, task, &a, p);
        if (task->flag != 0) { SeqPush(task, (s32)p); p = SeqAddr(ctx, *a); }
        break;
    case 32:
        p = scrGetOperand(ctx, task, &a, p);
        if (task->flag > 0) { SeqPush(task, (s32)p); p = SeqAddr(ctx, *a); }
        break;
    case 33:
        p = scrGetOperand(ctx, task, &a, p);
        if (task->flag >= 0) { SeqPush(task, (s32)p); p = SeqAddr(ctx, *a); }
        break;
    case 34:
        p = scrGetOperand(ctx, task, &a, p);
        if (task->flag < 0) { SeqPush(task, (s32)p); p = SeqAddr(ctx, *a); }
        break;
    case 35:
        p = scrGetOperand(ctx, task, &a, p);
        if (task->flag <= 0) { SeqPush(task, (s32)p); p = SeqAddr(ctx, *a); }
        break;
    case 36:
        p = scrGetOperand(ctx, task, &a, p);
        if (task->flag < 0) { SeqPush(task, (s32)p); p = SeqAddr(ctx, *a); }
        break;
    case 37:
        p = scrGetOperand(ctx, task, &a, p);
        if (task->flag >= 0) { SeqPush(task, (s32)p); p = SeqAddr(ctx, *a); }
        break;
    case 38:
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        idx = *a;
        pc = SeqAddr(ctx, *b);
        ctx->tasks[idx].pc = (s32)pc;
        ctx->tasks[idx].wait = 0;
        switch (ctx->tasks->status >> 16) {
        case -4:
        case -3:
        case -2:
        case -1:
            if ((ctx->tasks->status & 0xFFFF) != idx) {
                ctx->tasks[idx].sp = ctx->stacks + ctx->stackSize * (ctx->taskCount - idx);
            }
            break;
        default:
            ctx->tasks[idx].sp = ctx->stacks + ctx->stackSize * (ctx->taskCount - idx);
            if ((ctx->tasks->status & 0xFFFF) == idx) {
                p = (u32 *)ctx->tasks[idx].pc;
            }
            break;
        }
        break;
    }
    return p;
}

u32 *fn_800711C8(void *a0, u8 *a1, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
    extern char lbl_80185BF4[];
    s32 *a;
    s32 *b;
    char buf[0x100];
    s32 pad[6];
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetOperand(a0, a1, &a, p);
        sprintf(buf, lbl_80185BF4, a[0], a[1], a[2]);
        scrDebugPrint(a0, (s32)buf);
        break;
    case 1:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        ((f32 *)a)[0] = (f32)b[0];
        ((f32 *)a)[4] = (f32)b[4];
        ((f32 *)a)[8] = (f32)b[8];
        break;
    case 2:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        a[0] = b[0];
        a[4] = b[4];
        a[8] = b[8];
        break;
    case 3: {
        s32 **sp;
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        sp = *(s32 ***)(a1 + 0x5C);
        a[0] = b[0] + sp[0][0];
        a[1] = b[1] + sp[0][1];
        a[2] = b[2] + sp[0][2];
        *(s32 ***)(a1 + 0x5C) += 1;
        break;
    }
    case 4: {
        s32 **sp;
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        sp = *(s32 ***)(a1 + 0x5C);
        a[0] = b[0] - sp[0][0];
        a[1] = b[1] - sp[0][1];
        a[2] = b[2] - sp[0][2];
        *(s32 ***)(a1 + 0x5C) += 1;
        break;
    }
    case 5: {
        s32 t0, t1, t2;
        p = scrGetOperand(a0, a1, &a, p);
        t0 = a[0];
        *(s32 **)(a1 + 0x5C) -= 1;
        **(s32 **)(a1 + 0x5C) = t0;
        t1 = a[1];
        *(s32 **)(a1 + 0x5C) -= 1;
        **(s32 **)(a1 + 0x5C) = t1;
        t2 = a[2];
        *(s32 **)(a1 + 0x5C) -= 1;
        **(s32 **)(a1 + 0x5C) = t2;
        break;
    }
    case 6: {
        s32 t0, t1, t2;
        p = scrGetOperand(a0, a1, &a, p);
        t0 = **(s32 **)(a1 + 0x5C);
        *(s32 **)(a1 + 0x5C) += 1;
        a[2] = t0;
        t1 = **(s32 **)(a1 + 0x5C);
        *(s32 **)(a1 + 0x5C) += 1;
        a[1] = t1;
        t2 = **(s32 **)(a1 + 0x5C);
        *(s32 **)(a1 + 0x5C) += 1;
        a[0] = t2;
        break;
    }
    case 7:
    case 8:
    case 9:
    case 10:
        break;
    }
    return p;
}

typedef struct SeqVec {
    f32 x, y, z;
} SeqVec;

extern f32 PSVECSquareMag(SeqVec *);
extern f32 PSVECMag(SeqVec *);
extern f32 PSVECSquareDistance(SeqVec *, SeqVec *);
extern f32 PSVECDistance(SeqVec *, SeqVec *);
extern void PSMTXMultVec(void *, SeqVec *, SeqVec *);

/* a vector pushed on the stack one component at a time: z is on top */
static inline void SeqVecUnstack(f32 *stack, SeqVec *out) {
    f32 z = stack[0];
    f32 y = stack[1];
    f32 x = stack[2];
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void SeqVecCopy(SeqVec *in, SeqVec *out) {
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void SeqVecAdd(SeqVec *a, SeqVec *b, SeqVec *out) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void SeqVecSub(SeqVec *a, SeqVec *b, SeqVec *out) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void SeqVecMul(SeqVec *a, SeqVec *b, SeqVec *out) {
    out->x = a->x * b->x;
    out->y = a->y * b->y;
    out->z = a->z * b->z;
}

static inline void SeqVecDiv(SeqVec *a, SeqVec *b, SeqVec *out) {
    out->x = a->x / b->x;
    out->y = a->y / b->y;
    out->z = a->z / b->z;
}

static inline void SeqVecScale(SeqVec *in, SeqVec *out, f32 s) {
    out->x = in->x * s;
    out->y = in->y * s;
    out->z = in->z * s;
}

static inline f32 SeqVecSquareMag(SeqVec *v) {
    return PSVECSquareMag(v);
}

static inline f32 SeqVecMag(SeqVec *v) {
    return PSVECMag(v);
}

static inline void SeqVecNormalize(SeqVec *out, SeqVec *in) {
    f32 len = SeqVecMag(in);
    if (0.0f != len) {
        SeqVecScale(in, out, 1.0f / len);
    }
}

static inline f32 SeqVecSquareDistance(SeqVec *a, SeqVec *b) {
    return PSVECSquareDistance(a, b);
}

static inline f32 SeqVecDistance(SeqVec *a, SeqVec *b) {
    return PSVECDistance(a, b);
}

static inline void SeqVecCross(SeqVec *a, SeqVec *b, SeqVec *out) {
    f32 x = a->y * b->z - a->z * b->y;
    f32 y = a->z * b->x - a->x * b->z;
    f32 z = a->x * b->y - a->y * b->x;
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline f32 SeqVecDot(SeqVec *a, SeqVec *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void SeqVecLerp(SeqVec *b, SeqVec *a, SeqVec *out, f32 t) {
    out->x = t * (b->x - a->x) + a->x;
    out->y = t * (b->y - a->y) + a->y;
    out->z = t * (b->z - a->z) + a->z;
}

static inline void SeqMtxMultVec(SeqVec *out, void *m, SeqVec *in) {
    PSMTXMultVec(m, in, out);
}

extern void PSMTXTranspose(void *, void *);
extern u32 PSMTXInverse(void *, void *);
extern void PSMTXTrans(void *, f32, f32, f32);

static inline void SeqMtxIdentity(void *m) {
    PSMTXIdentity(m);
}

static inline void SeqMtxCopy(void *in, void *out) {
    PSMTXCopy(in, out);
}

static inline void SeqMtxConcat(f32 (*out)[4], f32 (*a)[4], f32 (*b)[4]) {
    PSMTXConcat(a, b, out);
}

static inline void SeqMtxTranspose(void *in, void *out) {
    PSMTXTranspose(in, out);
}

static inline u32 SeqMtxInverse(void *in, void *out) {
    return PSMTXInverse(in, out);
}

static inline void SeqMtxTranslate(void *out, void *in, SeqVec *v) {
    if (out != in) {
        SeqMtxCopy(in, out);
    }
    PSMTXTrans(out, v->x, v->y, v->z);
}

static inline f32 SeqClamp(f32 v, f32 lo, f32 hi) {
    if (v < lo) {
        return lo;
    }
    return v > hi ? hi : v;
}

static inline void SeqVecClamp(SeqVec *v, f32 lo, f32 hi) {
    v->x = SeqClamp(v->x, lo, hi);
    v->y = SeqClamp(v->y, lo, hi);
    v->z = SeqClamp(v->z, lo, hi);
}

static inline void SeqPushF(SeqTask *task, f32 value) {
    task->sp -= 1;
    *(f32 *)task->sp = value;
}

static inline f32 SeqPopF(SeqTask *task) {
    u32 value = *(f32 *)task->sp;
    task->sp += 1;
    return value;
}

u32 *fn_8007153C(SeqCtx *ctx, SeqTask *task, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, void *, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, void *, void *, u32 *);
    extern int sprintf(char *, char *, ...);
    extern void scrDebugPrint(void *, char *);
    extern s32 HSD_Rand();
    extern char lbl_801857C8[];
    char *data = lbl_801857C8;
    SeqVec *a;
    SeqVec *b;
    char buf[0x100];
    s32 op = (*p >> 16) & 0xFF;

    switch (op) {
    case 0:
        p = scrGetOperand(ctx, task, &a, p);
        sprintf(buf, data + 0x470, a->x, a->y, a->z);
        scrDebugPrint(ctx, buf);
        break;
    case 1:
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        ((s32 *)a)[0] = (s32)((f32 *)b)[0];
        ((s32 *)a)[4] = (s32)((f32 *)b)[4];
        ((s32 *)a)[8] = (s32)((f32 *)b)[8];
        break;
    case 2:
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        SeqVecCopy(b, a);
        break;
    case 3: {
        SeqVec **args;
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        args = (SeqVec **)task->sp;
        SeqVecAdd(b, *args, a);
        task->sp += 1;
        break;
    }
    case 4: {
        SeqVec **args;
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        args = (SeqVec **)task->sp;
        SeqVecSub(b, *args, a);
        task->sp += 1;
        break;
    }
    case 5: {
        SeqVec **args;
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        args = (SeqVec **)task->sp;
        SeqVecMul(b, *args, a);
        task->sp += 1;
        break;
    }
    case 6: {
        SeqVec *v;
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        v = (SeqVec *)task->sp;
        SeqVecDiv(b, v, a);
        task->sp += 1;
        break;
    }
    case 7: {
        f32 *args;
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        args = (f32 *)task->sp;
        SeqVecScale(b, a, *args);
        task->sp += 1;
        break;
    }
    case 8: {
        f32 diff[3];
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        SeqVecSub(a, b, (SeqVec *)diff);
        if (diff[0] < 0.0001f && diff[1] < 0.0001f && diff[2] < 0.0001f) {
            task->flag = 0;
        } else {
            task->flag = 1;
        }
        break;
    }
    case 9:
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        SeqVecScale(b, a, -1.0f);
        break;
    case 10: {
        f32 *v;
        p = scrGetOperand(ctx, task, &a, p);
        v = (f32 *)task->sp;
        SeqVecUnstack(v, a);
        task->sp += 3;
        break;
    }
    case 11:
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        SeqVecNormalize(a, b);
        break;
    case 12: {
        f32 *out;
        p = scrGetTwoOperands(ctx, task, &out, &b, p);
        *out = SeqVecSquareMag(b);
    }
    case 13: {
        f32 *out;
        p = scrGetTwoOperands(ctx, task, &out, &b, p);
        *out = SeqVecMag(b);
        break;
    }
    case 14: {
        SeqVec **args = (SeqVec **)task->sp;
        f32 *out;
        p = scrGetTwoOperands(ctx, task, &out, &b, p);
        *out = SeqVecSquareDistance(b, *args);
        task->sp += 1;
    }
    case 15: {
        SeqVec **args = (SeqVec **)task->sp;
        f32 *out;
        p = scrGetTwoOperands(ctx, task, &out, &b, p);
        *out = SeqVecDistance(b, *args);
        task->sp += 1;
        break;
    }
    case 16: {
        SeqVec **args = (SeqVec **)task->sp;
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        SeqVecCross(b, *args, a);
        task->sp += 1;
        break;
    }
    case 17: {
        SeqVec **args = (SeqVec **)task->sp;
        f32 *out;
        p = scrGetTwoOperands(ctx, task, &out, &b, p);
        *out = SeqVecDot(b, *args);
        task->sp += 1;
        break;
    }
    case 18: {
        f32 *t = (f32 *)task->sp;
        SeqVec **args;
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        args = (SeqVec **)(t + 1);
        SeqVecLerp(b, *args, a, *t);
        task->sp += 2;
        break;
    }
    case 19: {
        SeqVec **args = (SeqVec **)task->sp;
        void *m;
        p = scrGetTwoOperands(ctx, task, &a, &m, p);
        SeqMtxMultVec(a, m, *args);
        task->sp += 1;
        break;
    }
    case 20: {
        f32 *max = (f32 *)task->sp;
        f32 *min;
        p = scrGetTwoOperands(ctx, task, &a, &min, p);
        SeqVecClamp(a, *min, *max);
        task->sp += 1;
        break;
    }
    case 21: {
        f32 *max = (f32 *)task->sp;
        f32 *min;
        f32 lo;
        p = scrGetTwoOperands(ctx, task, &a, &min, p);
        lo = *min;
        a->x = lo + ((*max - lo) * (f32)HSD_Rand()) / 65536.0f;
        lo = *min;
        a->y = lo + ((*max - lo) * (f32)HSD_Rand()) / 65536.0f;
        lo = *min;
        a->z = lo + ((*max - lo) * (f32)HSD_Rand()) / 65536.0f;
        task->sp += 1;
        break;
    }
    case 22:
    case 23:
        break;
    case 24:
        p = scrGetOperand(ctx, task, &a, p);
        SeqPushF(task, ((f32 *)a)[0]);
        SeqPushF(task, ((f32 *)a)[1]);
        SeqPushF(task, ((f32 *)a)[2]);
        SeqPushF(task, ((f32 *)a)[3]);
        break;
    case 25:
        p = scrGetOperand(ctx, task, &a, p);
        ((f32 *)a)[3] = SeqPopF(task);
        ((f32 *)a)[2] = SeqPopF(task);
        ((f32 *)a)[1] = SeqPopF(task);
        ((f32 *)a)[0] = SeqPopF(task);
        break;
    case 26:
        break;
    case 27: {
        f32 *args = (f32 *)task->sp;
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        SeqVecLerp(b, (SeqVec *)(data + 0x464), a, *args);
        task->sp += 1;
        break;
    }
    }
    return p;
}

u32 *fn_80072070(SeqCtx *ctx, SeqTask *task, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, void *, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, void *, void *, u32 *);
    extern int sprintf(char *, char *, ...);
    extern void scrDebugPrint(void *, char *);
    extern char lbl_801857C8[];
    char *data = lbl_801857C8;
    f32 (*a)[4];
    f32 (*b)[4];
    char buf[0x100];
    s32 op = (*p >> 16) & 0xFF;

    switch (op) {
    case 0:
        p = scrGetOperand(ctx, task, &a, p);
        sprintf(buf, data + 0x4F4, a[0][0], a[0][1], a[0][2], a[0][3]);
        scrDebugPrint(ctx, buf);
        sprintf(buf, data + 0x4F4, a[1][0], a[1][1], a[1][2], a[1][3]);
        scrDebugPrint(ctx, buf);
        sprintf(buf, data + 0x4F4, a[2][0], a[2][1], a[2][2], a[2][3]);
        scrDebugPrint(ctx, buf);
        break;
    case 1:
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        SeqMtxCopy(b, a);
        break;
    case 2: {
        f32 (**args)[4] = (f32 (**)[4])task->sp;
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        SeqMtxConcat(a, b, *args);
        task->sp += 1;
        break;
    }
    case 3:
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        SeqMtxTranspose(b, a);
        break;
    case 4:
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        SeqMtxInverse(b, a);
        break;
    case 5: {
        SeqVec **args = (SeqVec **)task->sp;
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        SeqMtxTranslate(a, b, *args);
        task->sp += 1;
        break;
    }
    case 6:
        p = scrGetOperand(ctx, task, &a, p);
        SeqMtxIdentity(a);
        break;
    case 7: {
        s32 i, j;
        p = scrGetOperand(ctx, task, &a, p);
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 4; j++) {
                SeqPushF(task, a[i][j]);
            }
        }
        break;
    }
    case 8: {
        s32 i, j;
        p = scrGetOperand(ctx, task, &a, p);
        for (i = 2; i >= 0; i--) {
            for (j = 3; j >= 0; j--) {
                u32 raw = *(f32 *)task->sp;
                f32 value;
                f32 *out;
                task->sp += 1;
                value = raw;
                out = &a[i][j];
                *out = value;
            }
        }
        break;
    }
    case 9: {
        f32 **args = (f32 **)task->sp;
        s32 i;
        f32 m[3][4];
        p = scrGetTwoOperands(ctx, task, &a, &b, p);
        SeqMtxIdentity(m);
        for (i = 0; i < 3; i++) {
            m[i][i] = (*args)[i];
        }
        SeqMtxConcat(a, b, m);
        task->sp += 1;
        break;
    }
    case 10:
        break;
    }
    return p;
}

s32 fn_8007253C(s32 arg0, s32 arg1, s32 arg2) {
    return arg2;
}
