/* TRK_MINNOW_DOLPHIN/Portable/serpoll.c: 0x800F1E98-0x800F2060. Split from src/auto/text_800DE928.c by address (file boundaries from sabishii-bit's Gauntlet decomp). */
#include "common.h"
typedef struct TRKEvent {
    /* 0x00 */ u8 eventType;
    /* 0x04 */ u32 eventID;
    /* 0x08 */ s32 msgBufID;
} TRKEvent;
typedef struct TRKFramingState {
    /* 0x00 */ s32 msgBufID;
    /* 0x04 */ void *buffer;
    /* 0x08 */ u8 receiveState;
    /* 0x0C */ s32 isEscape;
    /* 0x10 */ u8 fcsType;
} TRKFramingState;
typedef struct TRKBuffer {
    /* 0x00 */ u32 mutex;
    /* 0x04 */ s32 isInUse;
    /* 0x08 */ u32 length;
    /* 0x0C */ u32 position;
    /* 0x10 */ u8 data[0x880];
} TRKBuffer;
void* gTRKInputPendingPtr;
TRKFramingState gTRKFramingState;
s32 TRKReadBuffer1_ui8(void *buffer, u8 *data);
s32 TRKPostEvent(TRKEvent *event);
void TRKGetInput(void);
void *TRKGetBuffer(s32 bufID);
void TRKReleaseBuffer(s32 bufID);
s32 TRKPostEvent(TRKEvent *event);
void TRKConstructEvent(void *arg0, s8 arg1);
s32 TRKInitializeSerialHandler(void);
s32 TRKTerminateSerialHandler(void);
s32 TRKGetFreeBuffer(s32 *bufID, TRKBuffer **outBuf);
void *TRKGetBuffer(s32 bufID);
void TRKReleaseBuffer(s32 bufID);
s32 TRKSetBufferPosition(void *arg0, u32 arg1);
s32 TRKReadBuffer1_ui8(void *buffer, u8 *data);
s32 TRKPollUART(void);
s32 TRK_ReadUARTN();
s32 TRKStandardACK(void *buffer, s32 command, s32 error);
s32 TRKTestForPacket(void) {
    s32 bytes;
    s32 batch;
    TRKBuffer *buf;
    s32 bufID;

    bytes = TRKPollUART();
    if (bytes > 0) {
        TRKGetFreeBuffer(&bufID, &buf);
        if (bytes > 0x880) {
            for (; bytes > 0; bytes -= batch) {
                batch = bytes > 0x880 ? 0x880 : bytes;
                TRK_ReadUARTN(buf->data, batch);
            }
            TRKStandardACK(buf, 0xFF, 6);
        } else if (TRK_ReadUARTN(buf->data, bytes) == 0) {
            buf->length = bytes;
            return bufID;
        }
    }
    if (bufID != -1) {
        TRKReleaseBuffer(bufID);
    }
    return -1;
}
void TRKProcessInput(s32 bufID);
s32 TRKSetBufferPosition(void *arg0, u32 arg1);
void TRKGetInput(void) {
    TRKBuffer *msgbuffer;
    s32 bufID;
    u8 command;

    bufID = TRKTestForPacket();

    if (bufID != -1) {
        msgbuffer = TRKGetBuffer(bufID);
        TRKSetBufferPosition(msgbuffer, 0);
        TRKReadBuffer1_ui8(msgbuffer, &command);
        if (command < 0x80) {
            TRKProcessInput(bufID);
        } else {
            TRKReleaseBuffer(bufID);
        }
    }
}
void TRKProcessInput(s32 bufID) {
    TRKEvent event;

    TRKConstructEvent(&event, 2);
    event.msgBufID = bufID;
    gTRKFramingState.msgBufID = -1;
    TRKPostEvent(&event);
}
s32 TRKInitializeSerialHandler(void) {
    gTRKFramingState.msgBufID = -1;
    gTRKFramingState.receiveState = 0;
    gTRKFramingState.isEscape = 0;
    return 0;
}
s32 TRKTerminateSerialHandler(void) {
    return 0;
}
