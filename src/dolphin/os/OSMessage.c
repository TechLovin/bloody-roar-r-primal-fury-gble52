/* dolphin/os/OSMessage.c: 0x800FA72C-0x800FA930. Dolphin SDK; file and function names from the SDK source in doldecomp/melee, whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"
#include "dolphin/os.h"

void OSInitMessageQueue(OSMessageQueue *mq, OSMessage *msgArray, s32 msgCount) {
    OSInitThreadQueue(&mq->queueSend);
    OSInitThreadQueue(&mq->queueReceive);
    mq->msgArray = msgArray;
    mq->msgCount = msgCount;
    mq->firstIndex = 0;
    mq->usedCount = 0;
}

BOOL OSSendMessage(OSMessageQueue *mq, OSMessage msg, s32 flags) {
    s32 en = OSDisableInterrupts();
    while (mq->msgCount <= mq->usedCount) {
        if (!(flags & 1)) {
            OSRestoreInterrupts(en);
            return 0;
        }
        OSSleepThread(&mq->queueSend);
    }
    mq->msgArray[(mq->firstIndex + mq->usedCount) % mq->msgCount] = msg;
    mq->usedCount++;
    OSWakeupThread(&mq->queueReceive);
    OSRestoreInterrupts(en);
    return 1;
}

BOOL OSReceiveMessage(OSMessageQueue *mq, OSMessage *msg, s32 flags) {
    s32 block;
    s32 en;
    en = OSDisableInterrupts();
    block = flags & 1;
    while (mq->usedCount == 0) {
        if (block == 0) {
            OSRestoreInterrupts(en);
            return 0;
        }
        OSSleepThread(&mq->queueReceive);
    }
    if (msg != 0) {
        *msg = mq->msgArray[mq->firstIndex];
    }
    mq->firstIndex = (mq->firstIndex + 1) % mq->msgCount;
    mq->usedCount--;
    OSWakeupThread(&mq->queueSend);
    OSRestoreInterrupts(en);
    return 1;
}
