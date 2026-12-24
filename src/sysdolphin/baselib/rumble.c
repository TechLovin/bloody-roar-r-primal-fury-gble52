/* 0x80151974-0x801522FC. File name from function sizes that match Melee's sysdolphin. GUESS */
#include "common.h"

typedef struct { u8 b[0x34]; } S34_80151974;
typedef struct { u8 b[0x44]; } S44_80151974;
typedef struct SeqState {
    u8 pad0[8];
    u8 state;
    u8 pad9;
    u8 val;
    u8 padB;
    u16 loopCnt;
    u16 runCnt;
    s32 remain;
    u8 *loopPtr;
    u8 *cur;
    u8 *start;
} SeqState;
extern u8 lbl_801FB2F0[];
extern u8 lbl_801FB098[];
extern void fn_80151BBC();
typedef struct QNode {
    struct QNode *next;
    s32 unk4;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u16 unkC;
    u16 unkE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} QNode;
typedef struct QPool {
    u16 max;
    u16 pad;
    QNode *free;
} QPool;
typedef struct QList {
    u32 pad0;
    u16 count;
    u16 pad6;
    QNode *head;
} QList;
typedef struct QInit { s32 a, b, c; } QInit;
extern QInit lbl_801A6CE0;
typedef struct N151 {
    struct N151 *next;
} N151;
typedef struct E151 {
    u8 cur;
    u8 prev;
    u8 raw;
    u8 pad3;
    u16 count;
    u8 pad6[2];
    N151 *list;
} E151;
extern u8 lbl_801FB098[];
extern u8 lbl_801FB098[];
extern void fn_80151FD4(void);
extern S34_80151974 lbl_801A6CAC;
extern S44_80151974 lbl_801A6C68;
void PADInit(void);
void fn_801520F8(u16, s32);
void fn_80151974(u8 arg0, s32 arg1, u16 arg2, s32 arg3) {
    u8 *g = lbl_801FB098;
    S44_80151974 tmp;
    s32 i;
    *(S34_80151974 *)g = lbl_801A6CAC;
    g[0] = arg0;
    *(s32 *)(g + 8) = arg1;
    fn_801520F8(arg2, arg3);
    tmp = lbl_801A6C68;
    for (i = 0; i < 4; i++) {
        S44_80151974 *a = &((S44_80151974 *)(g + 0x34))[i];
        S44_80151974 *b = &((S44_80151974 *)(g + 0x144))[i];
        *a = tmp;
        *b = tmp;
    }
    PADInit();
}

#pragma push
#pragma dont_inline on
void fn_80151BBC(QList *q, QNode *n) {
    QPool *pool = (QPool *)(lbl_801FB098 + 0x2C);
    QNode **pp = &q->head;
    while (*pp != n) {
        pp = &(*pp)->next;
    }
    *pp = n->next;
    q->count--;
    n->next = pool->free;
    pool->free = n;
}
#pragma pop

void fn_80151C04(u8 arg0) {
    QList *q = (QList *)(lbl_801FB2F0 + arg0 * 0xC);
    QPool *pool;
    QNode *next;
    QNode *n;
    QNode **pp;
    BOOL en = OSDisableInterrupts();
    n = q->head;
    pool = (QPool *)(lbl_801FB098 + 0x2C);
    while (n != NULL) {
        next = n->next;
        pp = &q->head;
        while (*pp != n) {
            pp = &(*pp)->next;
        }
        *pp = next;
        q->count--;
        n->next = pool->free;
        pool->free = n;
        n = next;
    }
    OSRestoreInterrupts(en);
}

#pragma push
#pragma dont_inline off
void fn_80151C9C(void) {
    QList *q;
    s32 en;
    QNode *n;
    QNode *next;
    s32 i;
    for (i = 0; i < 4; i++) {
        q = (QList *)(lbl_801FB2F0 + (u8)i * 0xC);
        en = OSDisableInterrupts();
        n = q->head;
        while (n != NULL) {
            next = n->next;
            fn_80151BBC(q, n);
            n = next;
        }
        OSRestoreInterrupts(en);
    }
}
#pragma pop

s32 fn_80151D14(u8 arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4) {
    QPool *pool = (QPool *)(lbl_801FB098 + 0x2C);
    QList *q = (QList *)(lbl_801FB2F0 + arg0 * 0xC);
    s32 ret = 0;
    QNode *n;
    QNode **pp;
    OSDisableInterrupts();
    n = pool->free;
    if (n != NULL && q->count < pool->max) {
        pool->free = n->next;
        n->unk4 = arg1;
        n->unk8 = 0;
        n->unk9 = arg3;
        n->unkA = 0;
        n->unkC = 0;
        n->unkE = 0;
        n->unk10 = arg2;
        n->unk14 = 0;
        n->unk1C = arg4;
        n->unk18 = arg4;
        pp = &q->head;
        while (*pp != NULL && (*pp)->unk9 <= n->unk9) {
            pp = &(*pp)->next;
        }
        n->next = *pp;
        ret = 1;
        *pp = n;
        q->count++;
    }
    OSRestoreInterrupts();
    return ret;
}

void fn_80151E08(s16 arg0) {
    s32 en = OSDisableInterrupts();
    *(s16 *)(lbl_801FB098 + 0x2C) = arg0;
    OSRestoreInterrupts(en);
}

s32 fn_80151E44(SeqState *s, u8 *out) {
    if (s->state == 1) {
        return 0;
    }
    while (s->runCnt == 0) {
        switch ((*s->cur >> 5) & 7) {
        case 0:
            if (s->remain == -2) {
                return 1;
            }
            s->cur = s->start;
            break;
        case 1:
            s->val = 2;
            s->runCnt = *(u16 *)s->cur & 0x1FFF;
            s->cur += 2;
            break;
        case 2:
            s->val = 1;
            s->runCnt = *(u16 *)s->cur & 0x1FFF;
            s->cur += 2;
            break;
        case 3:
            s->val = 0;
            s->runCnt = *(u16 *)s->cur & 0x1FFF;
            s->cur += 2;
            break;
        case 4:
            s->loopCnt = *(u16 *)s->cur & 0x1FFF;
            s->cur += 2;
            s->loopPtr = s->cur;
            break;
        case 5:
            if (--s->loopCnt != 0) {
                s->cur = s->loopPtr;
            } else {
                s->cur += 2;
            }
            break;
        }
    }
    *out = s->val;
    s->runCnt--;
    if (s->remain != -1 && s->remain != -2) {
        if (--s->remain == 0) {
            return 1;
        }
    }
    return 0;
}

void fn_80151FD4(void) {
    extern void PADControlMotor(s32, s32);
    extern s32 fn_80151E44(N151 *, u8 *);
    extern u8 lbl_801FB098[];
    extern u8 lbl_801FB2F0[];
    N151 **pool;
    E151 *e;
    N151 *n;
    N151 *next;
    N151 *q;
    s32 i;
    s32 pad[2];
    e = (E151 *)lbl_801FB2F0;
    pool = (N151 **)(lbl_801FB098 + 0x2C);
    for (i = 0; i < 4; i++, e++) {
        e->prev = e->raw;
        for (n = e->list; n != NULL; n = next) {
            next = n->next;
            if (fn_80151E44(n, &e->prev) != 0) {
                q = (N151 *)&e->list;
                while (q->next != n) {
                    q = q->next;
                }
                q->next = n->next;
                e->count--;
                n->next = pool[1];
                pool[1] = n;
            }
        }
        if (e->prev != e->cur) {
            switch (e->prev) {
            case 0:
                PADControlMotor(i, 2);
                break;
            case 1:
                PADControlMotor(i, 0);
                break;
            case 2:
                PADControlMotor(i, 1);
                break;
            }
            e->cur = e->prev;
        }
    }
}

void fn_801520F8(u16 arg0, s32 arg1) {
    QPool *pool = (QPool *)(lbl_801FB098 + 0x2C);
    QInit tmp;
    QInit *dst = (QInit *)lbl_801FB2F0;
    s32 i;
    s32 n = arg0;
    s32 pad[2];
    pool->max = arg0;
    pool->free = (QNode *)arg1;
    if (n != 0) {
        s32 last = n - 1;
        for (i = 0; i < last; i++) {
            pool->free[i].next = &pool->free[i + 1];
        }
        pool->free[i].next = NULL;
    }
    tmp = lbl_801A6CE0; dst[0] = tmp;
    tmp = lbl_801A6CE0; dst[1] = tmp;
    tmp = lbl_801A6CE0; dst[2] = tmp;
    tmp = lbl_801A6CE0; dst[3] = tmp;
}
