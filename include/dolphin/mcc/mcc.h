#ifndef DOLPHIN_MCC_MCC_H
#define DOLPHIN_MCC_MCC_H

#include <dolphin/types.h>
#include <dolphin/hio/hio.h>

/* MCC: up to 15 channels between the console and a program on the development PC. The channels share
 * a buffer in the USB adapter; each has a range of its 0x2000-byte blocks.
 * GUESS: the names of the constants and of the structs' fields describe what the code does with them. */

#define MCC_MAX_CHANNELS 16 /* channel 0 is the system's */
#define MCC_BLOCK_SIZE 0x2000

/* MCCGetLastError */
enum {
    MCC_ERROR_NONE = 0,
    MCC_ERROR_NOT_INITIALIZED = 1,
    MCC_ERROR_TIMEOUT = 2,
    MCC_ERROR_INIT = 4,
    MCC_ERROR_READ_MAILBOX = 5,
    MCC_ERROR_WRITE_MAILBOX = 6,
    MCC_ERROR_READ = 7,
    MCC_ERROR_WRITE = 8,
    MCC_ERROR_GET_STATUS = 9,
    MCC_ERROR_FLUSH_INFO = 0xA,
    MCC_ERROR_LOAD_INFO = 0xB,
    MCC_ERROR_NO_BLOCKS = 0xC,
    MCC_ERROR_ARGUMENT = 0xD,
    MCC_ERROR_CHANNEL = 0xE,
    MCC_ERROR_SIZE = 0xF,
    MCC_ERROR_OFFSET = 0x10,
    MCC_ERROR_ALREADY_OPEN = 0x11,
    MCC_ERROR_NOT_OPEN = 0x12,
    MCC_ERROR_LOCKED = 0x13,
    MCC_ERROR_BUSY = 0x15
};

/* MCCChannelInfo.connect: who has the channel open */
#define MCC_CONNECT_HOST 1
#define MCC_CONNECT_TARGET 2
#define MCC_CONNECT_BOTH (MCC_CONNECT_HOST | MCC_CONNECT_TARGET)

/* events of a channel, given to its callback; the bits of the event mask turn them off */
#define MCC_EVENT_CONNECT 1
#define MCC_EVENT_DISCONNECT 2
#define MCC_EVENT_READ 0x10
#define MCC_EVENT_WRITE 0x20
#define MCC_EVENT_READ_DONE 0x40
#define MCC_EVENT_WRITE_DONE 0x80
#define MCC_EVENT_USER 0x100 /* value: what the other side gave to MCCNotify */

/* mode of MCCRead and MCCWrite */
#define MCC_SYNC 0
#define MCC_ASYNC 1

typedef void (*MCCSystemCallback)(s32 event);
typedef void (*MCCCallback)(s32 chID, u32 event, u32 value);

/* as the adapter's buffer holds it, one word per channel */
typedef struct MCCChannelInfo {
    /* 0x0 */ u8 firstBlock;
    /* 0x1 */ u8 blockLength;
    /* 0x2 */ u8 connect;
    /* 0x3 */ u8 isLocked;
} MCCChannelInfo;

BOOL MCCStreamOpen(s32 chID, u8 blockLength);
BOOL MCCStreamClose(s32 chID);
BOOL MCCStreamWrite(s32 chID, void *data, u32 blocks);
u32 MCCStreamRead(s32 chID, void *data);
BOOL MCCInit(u32 exiChannel, u8 timeout, MCCSystemCallback callback);
void MCCExit(void);
BOOL MCCEnumDevices(HIOEnumCallback callback);
u8 MCCGetLastError(void);
BOOL MCCGetChannelInfo(s32 chID, MCCChannelInfo *info);
BOOL MCCGetConnectionStatus(s32 chID, s32 *connect);
BOOL MCCNotify(s32 chID, u32 value);
u32 MCCSetChannelEventMask(s32 chID, u32 eventMask);
BOOL MCCOpen(s32 chID, u8 blockLength, MCCCallback callback);
BOOL MCCClose(s32 chID);
BOOL MCCRead(s32 chID, u32 offset, void *data, s32 size, s32 mode);
BOOL MCCWrite(s32 chID, u32 offset, void *data, s32 size, s32 mode);
BOOL MCCCheckAsyncDone(void);

#endif
