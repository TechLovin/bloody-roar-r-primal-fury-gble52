/* TRK_MINNOW_DOLPHIN/Portable/msg.c: 0x800F1628-0x800F1650. Split from src/auto/text_800DE928.c by address (file boundaries from sabishii-bit's Gauntlet decomp). */
#include "common.h"
typedef struct TRKBuffer {
    /* 0x00 */ u32 mutex;
    /* 0x04 */ s32 isInUse;
    /* 0x08 */ u32 length;
    /* 0x0C */ u32 position;
    /* 0x10 */ u8 data[0x880];
} TRKBuffer;
s32 TRK_WriteUARTN(void *data, u32 length);
s32 TRKMessageSend(TRKBuffer *buf) {
    return TRK_WriteUARTN(buf->data, buf->length);
}
