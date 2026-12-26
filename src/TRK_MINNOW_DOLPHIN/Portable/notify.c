/* TRK_MINNOW_DOLPHIN/Portable/notify.c: 0x800F3834-0x800F390C. Split from src/auto/text_800DE928.c by address (file boundaries from sabishii-bit's Gauntlet decomp). */
#include "common.h"
typedef struct TRKBuffer {
    /* 0x00 */ u32 mutex;
    /* 0x04 */ s32 isInUse;
    /* 0x08 */ u32 length;
    /* 0x0C */ u32 position;
    /* 0x10 */ u8 data[0x880];
} TRKBuffer;
static inline s32 TRKAppendBuffer1_ui8(TRKBuffer *buf, const u8 data) {
    if (buf->position >= 0x880) {
        return 0x301;
    }
    buf->data[buf->position++] = data;
    buf->length++;
    return 0;
}
s32 TRKRequestSend(TRKBuffer *buf, s32 *replyBufID, s32 minReplySize, s32 retries, s32 useTimeout);
void TRKReleaseBuffer(s32 bufID);
s32 TRKGetFreeBuffer(s32 *bufID, TRKBuffer **outBuf);
s32 TRKTargetAddStopInfo(void *buffer);
s32 TRKTargetAddExceptionInfo(void *buffer);
s32 TRKDoNotifyStopped(s32 cmd) {
    s32 result;
    s32 replyBufID;
    TRKBuffer *buffer;
    s32 bufID;

    result = TRKGetFreeBuffer(&bufID, &buffer);

    if (result == 0) {
        result = TRKAppendBuffer1_ui8(buffer, cmd);

        if (result == 0) {
            if ((u8)cmd == 0x90) {
                TRKTargetAddStopInfo(buffer);
            } else {
                TRKTargetAddExceptionInfo(buffer);
            }
        }

        result = TRKRequestSend(buffer, &replyBufID, 2, 3, 1);

        if (result == 0) {
            TRKReleaseBuffer(replyBufID);
        }

        TRKReleaseBuffer(bufID);
    }

    return result;
}
