/* dolphin/os/OSMessage.c: 0x800FA72C-0x800FA930. Dolphin SDK; file and function names from the SDK source in doldecomp/melee, whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"

typedef struct MQ {
    u32 q0[2];
    u32 q1[2];
    void *msgArray;
    s32 msgCount;
    s32 firstIndex;
    s32 usedCount;
} MQ;
s32 OSDisableInterrupts(void);
void OSRestoreInterrupts(s32);
typedef struct MsgQ { char pad[8]; char queue[8]; void **msgArray; s32 msgCount; s32 firstIndex; s32 usedCount; } MsgQ;
extern void OSSleepThread(void *);
extern void OSWakeupThread(void *);
void OSInitThreadQueue(void *arg0);
void OSInitMessageQueue(MQ *mq, void *msgArray, s32 msgCount) {
    OSInitThreadQueue(&mq->q0);
    OSInitThreadQueue(&mq->q1);
    mq->msgArray = msgArray;
    mq->msgCount = msgCount;
    mq->firstIndex = 0;
    mq->usedCount = 0;
}

s32 OSSendMessage(MsgQ *mq, void *msg, s32 flags) {
    s32 en = OSDisableInterrupts();
    while (mq->msgCount <= mq->usedCount) {
        if (!(flags & 1)) {
            OSRestoreInterrupts(en);
            return 0;
        }
        OSSleepThread(mq);
    }
    mq->msgArray[(mq->firstIndex + mq->usedCount) % mq->msgCount] = msg;
    mq->usedCount++;
    OSWakeupThread(mq->queue);
    OSRestoreInterrupts(en);
    return 1;
}

s32 OSReceiveMessage(MsgQ *mq, void **msg, s32 flags) {
    s32 block;
    s32 en;
    en = OSDisableInterrupts();
    block = flags & 1;
    while (mq->usedCount == 0) {
        if (block == 0) {
            OSRestoreInterrupts(en);
            return 0;
        }
        OSSleepThread(mq->queue);
    }
    if (msg != 0) {
        *msg = mq->msgArray[mq->firstIndex];
    }
    mq->firstIndex = (mq->firstIndex + 1) % mq->msgCount;
    mq->usedCount--;
    OSWakeupThread(mq);
    OSRestoreInterrupts(en);
    return 1;
}
