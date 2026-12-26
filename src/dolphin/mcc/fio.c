/* dolphin/mcc/fio.c: 0x80115734-0x80116B30. Dolphin SDK; file and function names from the SDK source in doldecomp/melee, whose compiled code matches (docs/library_functions.tsv). */
#include <dolphin/mcc/fio.h>
#include <dolphin/mcc/mcc.h>
#include <dolphin/os.h>
#include <stdio.h>
#include <string.h>

/* the value of MCCNotify: one of these, and FIO_PROTOCOL for the query and its reply */
#define FIO_NOTIFY_QUERY 0x100000
#define FIO_NOTIFY_QUERY_REPLY 0x200000
#define FIO_NOTIFY_PACKET 0xF00000

#define FIO_PROTOCOL 0x120 /* the version, as it seems */

#define FIO_CMD_OPEN 0
#define FIO_CMD_CLOSE 2
#define FIO_CMD_READ 4
#define FIO_CMD_WRITE 6
#define FIO_CMD_STAT 0xC
#define FIO_CMD_FIND_FIRST 0x10
#define FIO_CMD_FIND_NEXT 0x12
#define FIO_REPLY(cmd) ((cmd) + 1)

#define FIO_HEADER_SIZE 0x18

typedef struct FIOPacketHeader {
    /* 0x0 */ u32 length;
    /* 0x4 */ u16 result;
    /* 0x6 */ u16 protocol;
} FIOPacketHeader; /* size: 0x8 */

typedef struct FIOCommandHeader {
    /* 0x0 */ u32 code; /* FIO_CMD_* */
    /* 0x4 */ u32 serial;
} FIOCommandHeader; /* size: 0x8 */

/* a header, a command and its arguments; the reply's arguments begin with an error code */
static u32 fioPacket[MCC_BLOCK_SIZE / 4];

static u8 fioStreamBlocks = 1;
static u8 fioChannelBlocks = 1;
static volatile BOOL fioPacketReady = TRUE; /* the PC has answered */

static s32 fioStreamChannel;
static s32 fioChannel;
static BOOL fioQueryReplied;
static volatile BOOL fioPacketBusy;
static volatile u32 fioLastEvent; /* MCC_EVENT_READ or MCC_EVENT_WRITE */
static u8 fioLastError;
static BOOL fioAsyncIsRead;
static s32 fioAsyncState; /* 0: none, 1: started, 2: the PC has answered */
static void *fioAsyncBuffer;
static s32 fioAsyncSize;
static u32 fioSerial;

s32 fioPacketRead(s32 file, void *data, s32 size, BOOL async);
s32 fioPacketWrite(s32 file, void *data, s32 size, BOOL async);
s32 fioPacketResultRead(void *data, u32 size);
s32 fioPacketResultWrite(void *data, u32 size);
void *fioPacketMakeHeader(u32 code, s32 size, BOOL swap);
BOOL fioPacketSendPacket(u8 blocks, char *next);
void *fioPacketReceiveResult(u32 code, BOOL done);
void fioPacketReceiveDone(void);

static inline u16 fioSwap16(s32 n) {
    return ((n & 0xFF) << 8) | ((n & 0xFF00) >> 8);
}

static inline u32 fioSwap32(u32 n) {
    return fioSwap16(n >> 16) | (fioSwap16(n) << 16);
}

void fioMccChannelEvent(s32 chID, u32 event, u32 value) {
    switch (event) {
    case MCC_EVENT_CONNECT:
        fioChannel = chID;
        break;
    case MCC_EVENT_DISCONNECT:
        fioChannel = 0;
        break;
    case MCC_EVENT_USER:
        switch (value & 0xF00000) {
        case FIO_NOTIFY_QUERY_REPLY:
            if ((value & 0xFFFF) == FIO_PROTOCOL) {
                fioQueryReplied = TRUE;
            }
            break;
        case FIO_NOTIFY_PACKET:
            fioPacketReady = TRUE;
            if (fioAsyncState != 0) {
                fioAsyncState = 2;
            }
            break;
        }
        break;
    case MCC_EVENT_READ:
        fioLastEvent = MCC_EVENT_READ;
        break;
    case MCC_EVENT_WRITE:
        fioLastEvent = MCC_EVENT_WRITE;
        break;
    }
}

BOOL FIOInit(u32 exiChannel, s32 chID, u8 blockLength) {
    if (MCCInit(exiChannel, 10, NULL) == 0) {
        fioLastError = FIO_ERROR_MCC;
    } else if (MCCOpen(chID, blockLength, fioMccChannelEvent) == 0) {
        fioLastError = FIO_ERROR_MCC;
    } else {
        fioChannel = chID;
        fioStreamChannel = chID;
        fioChannelBlocks = blockLength;
        fioStreamBlocks = blockLength;
        fioQueryReplied = FALSE;
        fioPacketReady = TRUE;
        fioPacketBusy = FALSE;
        fioLastError = FIO_ERROR_NONE;
        fioAsyncState = 0;
        fioAsyncBuffer = NULL;
        fioAsyncIsRead = FALSE;
        return TRUE;
    }
    return FALSE;
}

void FIOExit(void) {
    if (MCCClose(fioChannel) == 0) {
        fioLastError = FIO_ERROR_MCC;
        return;
    }
    fioChannel = 0;
    fioPacketReady = TRUE;
    fioStreamChannel = 0;
    fioChannelBlocks = 1;
    fioStreamBlocks = 1;
    fioQueryReplied = FALSE;
    fioPacketBusy = FALSE;
    fioLastError = FIO_ERROR_NONE;
    fioAsyncState = 0;
    fioAsyncBuffer = NULL;
    fioAsyncIsRead = FALSE;
}

static inline BOOL fioWaitQueryReply(u32 sec) {
    u32 start = OSGetTick();
    u32 elapsed;

    while (fioQueryReplied != TRUE) {
        elapsed = OSGetTick() - start;
        if (((elapsed & 0x80000000) ? (0x80000000 - start) + OSGetTick() : elapsed) / OS_TIMER_CLOCK >= sec) {
            OSReport("Error:Time is over.\n");
            return FALSE;
        }
    }
    return TRUE;
}

static inline BOOL fioWaitPacketReady(u32 sec) {
    u32 start = OSGetTick();
    u32 elapsed;

    while (fioPacketReady != TRUE) {
        elapsed = OSGetTick() - start;
        if (((elapsed & 0x80000000) ? (0x80000000 - start) + OSGetTick() : elapsed) / OS_TIMER_CLOCK >= sec) {
            OSReport("Error:Time is over.\n");
            return FALSE;
        }
    }
    return TRUE;
}

BOOL FIOQuery(void) {
    u32 start;

    if (fioChannel != 0) {
        fioQueryReplied = FALSE;
        if (MCCNotify(fioChannel, FIO_NOTIFY_QUERY | FIO_PROTOCOL) == 0) {
            fioLastError = FIO_ERROR_MCC;
        } else if (fioWaitQueryReply(10) == 0) {
            fioLastError = FIO_ERROR_TIMEOUT;
        } else {
            fioLastError = FIO_ERROR_NONE;
            return TRUE;
        }
    }
    start = OSGetTick();
    while ((OSGetTick() - start) / OS_TIMER_CLOCK < 5) {
    }
    return FALSE;
}

/* GUESS: the linker dropped this function, but its strings are in the original. */
void fioPrintChannels(void) {
    MCCChannelInfo info;
    char *lock;
    char *connect;
    s32 i;

    for (i = 0; i < MCC_MAX_CHANNELS; i++) {
        MCCGetChannelInfo(i, &info);
        lock = info.isLocked ? "LOCKED" : "UNLOCKED";
        switch (info.connect) {
        case 0:
            connect = "DISCONNECT";
            break;
        case MCC_CONNECT_HOST:
            connect = "HOST_OPEN";
            break;
        case MCC_CONNECT_TARGET:
            connect = "TARGET_OPEN";
            break;
        case MCC_CONNECT_BOTH:
            connect = "CONNECTED";
            break;
        }
        OSReport("%2d: FirstBlock:%02d,BlockLength:%02d,Connect:%s,Lock:%s.\n", i, info.firstBlock, info.blockLength, connect, lock);
    }
}

s32 FIOFopen(const char *path, u32 mode) {
    u32 *p;
    u32 *buf;

    if (path == NULL) {
        fioLastError = FIO_ERROR_ARGUMENT;
    } else if (mode & ~0xE03) {
        fioLastError = FIO_ERROR_ARGUMENT;
    } else if (fioAsyncState != 0) {
        fioLastError = FIO_ERROR_ASYNC_BUSY;
    } else {
        buf = fioPacketMakeHeader(FIO_CMD_OPEN, strlen(path) + 5, FALSE);
        *buf = mode;
        memcpy(buf + 1, path, strlen(path) + 1);
        if (fioPacketSendPacket(1, NULL) != 0) {
            p = fioPacketReceiveResult(FIO_REPLY(FIO_CMD_OPEN), TRUE);
            if (p != NULL) {
                if (*p != 0) {
                    fioLastError = *p;
                } else {
                    fioLastError = FIO_ERROR_NONE;
                    return p[1];
                }
            }
        }
    }
    return -1;
}

BOOL FIOFclose(s32 file) {
    u32 *p;

    if (file == 0) {
        fioLastError = FIO_ERROR_ARGUMENT;
    } else if (file == -1) {
        fioLastError = FIO_ERROR_ARGUMENT;
    } else if (fioAsyncState != 0) {
        fioLastError = FIO_ERROR_ASYNC_BUSY;
    } else {
        *(s32 *)fioPacketMakeHeader(FIO_CMD_CLOSE, 4, FALSE) = file;
        if (fioPacketSendPacket(1, NULL) != 0) {
            p = fioPacketReceiveResult(FIO_REPLY(FIO_CMD_CLOSE), TRUE);
            if (p != NULL) {
                fioLastError = *p;
                return TRUE;
            }
        }
    }
    return FALSE;
}

static inline s32 fioGetAsyncState(void) {
    return fioAsyncState;
}

s32 FIOFread(s32 file, void *data, u32 size) {
    char *dest = data;
    volatile s32 remain = size;
    s32 r;

    if (file == 0) {
        fioLastError = FIO_ERROR_ARGUMENT;
    } else if (file == -1) {
        fioLastError = FIO_ERROR_ARGUMENT;
    } else if (dest == NULL) {
        fioLastError = FIO_ERROR_ARGUMENT;
    } else if (size == 0) {
        return 0;
    } else if (fioGetAsyncState() != 0) {
        fioLastError = FIO_ERROR_ASYNC_BUSY;
    } else {
        r = fioPacketRead(file, dest, remain, FALSE);
        remain -= r;
        if (r < 0) {
            fioLastError = FIO_ERROR_READ;
            return -1;
        }
        fioLastError = FIO_ERROR_NONE;
        return size - remain;
    }
    return -1;
}

s32 FIOFwrite(s32 file, void *data, u32 size) {
    volatile u32 remain;
    s32 r;

    remain = size;
    if (file == 0) {
        fioLastError = FIO_ERROR_ARGUMENT;
    } else if (file == -1) {
        fioLastError = FIO_ERROR_ARGUMENT;
    } else if (data == NULL) {
        fioLastError = FIO_ERROR_ARGUMENT;
    } else if (size == 0) {
        return 0;
    } else if (fioGetAsyncState() != 0) {
        fioLastError = FIO_ERROR_ASYNC_BUSY;
    } else {
        r = fioPacketWrite(file, data, remain, FALSE);
        remain -= r;
        if (r < 0) {
            fioLastError = FIO_ERROR_WRITE;
            return -1;
        }
        fioLastError = FIO_ERROR_NONE;
        return size - remain;
    }
    return -1;
}

BOOL FIOFstat(s32 file, FIOStat *stat) {
    u32 *p;

    if (file == 0) {
        fioLastError = FIO_ERROR_ARGUMENT;
        goto end;
    }
    if (file == -1) {
        fioLastError = FIO_ERROR_ARGUMENT;
        goto end;
    }
    if (stat == NULL) {
        fioLastError = FIO_ERROR_ARGUMENT;
        goto end;
    }
    if (fioAsyncState != 0) {
        fioLastError = FIO_ERROR_ASYNC_BUSY;
        goto end;
    }
    *(s32 *)fioPacketMakeHeader(FIO_CMD_STAT, 4, FALSE) = file;
    if (fioPacketSendPacket(1, NULL) != 0) {
        p = fioPacketReceiveResult(FIO_REPLY(FIO_CMD_STAT), TRUE);
        if (p != NULL) {
            if (stat != NULL) {
                memcpy(stat, p + 1, sizeof(FIOStat));
            }
            if (*p != 0) {
                fioLastError = *p;
                goto end;
            }
            fioLastError = FIO_ERROR_NONE;
            return TRUE;
        }
    }
end:
    return FALSE;
}

BOOL FIOFindFirst(const char *path, FIOFindData *data) {
    u32 *r;

    if (path == NULL) {
        fioLastError = FIO_ERROR_ARGUMENT;
    } else if (data == NULL) {
        fioLastError = FIO_ERROR_ARGUMENT;
    } else if (fioAsyncState != 0) {
        fioLastError = FIO_ERROR_ASYNC_BUSY;
    } else {
        strcpy(fioPacketMakeHeader(FIO_CMD_FIND_FIRST, strlen(path) + 1, FALSE), path);
        if (fioPacketSendPacket(1, NULL) != 0) {
            r = fioPacketReceiveResult(FIO_REPLY(FIO_CMD_FIND_FIRST), TRUE);
            if (r != NULL) {
                if (data != NULL) {
                    memcpy(data, r + 1, sizeof(FIOFindData));
                }
                if (r[0] != 0) {
                    fioLastError = r[0];
                } else {
                    fioLastError = FIO_ERROR_NONE;
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}

BOOL FIOFindNext(FIOFindData *data) {
    u32 *r;

    if (data == NULL) {
        fioLastError = FIO_ERROR_ARGUMENT;
    } else if (fioAsyncState != 0) {
        fioLastError = FIO_ERROR_ASYNC_BUSY;
    } else {
        s32 *p = fioPacketMakeHeader(FIO_CMD_FIND_NEXT, 4, FALSE);
        *p = 0;
        if (fioPacketSendPacket(1, NULL) != 0) {
            r = fioPacketReceiveResult(FIO_REPLY(FIO_CMD_FIND_NEXT), TRUE);
            if (r != NULL) {
                if (data != NULL) {
                    memcpy(data, r + 1, sizeof(FIOFindData));
                }
                if (*r != 0) {
                    fioLastError = *r;
                } else {
                    fioLastError = FIO_ERROR_NONE;
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}

u32 FIOGetAsyncBufferSize(void) {
    if (fioChannel == 0) {
        return 0;
    }
    return fioChannelBlocks * MCC_BLOCK_SIZE - FIO_HEADER_SIZE;
}

BOOL FIOFwriteAsync(s32 file, void *data, u32 size) {
    if (file == 0) {
        fioLastError = FIO_ERROR_ARGUMENT;
    } else if (file == -1) {
        fioLastError = FIO_ERROR_ARGUMENT;
    } else if (data == NULL) {
        fioLastError = FIO_ERROR_ARGUMENT;
    } else if (size != 0) {
        u32 lim;
        if (fioChannel == 0) {
            lim = 0;
        } else {
            lim = fioChannelBlocks * MCC_BLOCK_SIZE - FIO_HEADER_SIZE;
        }
        if (size > lim) {
            fioLastError = FIO_ERROR_ASYNC_SIZE;
        } else if (fioAsyncState != 0) {
            fioLastError = FIO_ERROR_ASYNC_BUSY;
        } else {
            fioAsyncBuffer = data;
            fioAsyncState = 1;
            fioAsyncIsRead = FALSE;
            if (fioPacketWrite(file, data, size, TRUE) >= 0) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

BOOL FIOCheckAsyncDone(s32 *result) {
    if (fioAsyncState != 0) {
        if (fioAsyncIsRead) {
            if (result != NULL) {
                *result = fioPacketResultRead(fioAsyncBuffer, fioAsyncSize);
            }
        } else if (result != NULL) {
            *result = fioPacketResultWrite(fioAsyncBuffer, fioAsyncSize);
        }
        fioAsyncState = 0;
        return TRUE;
    }
    return FALSE;
}

void *fioPacketMakeHeader(u32 code, s32 size, BOOL swap) {
    FIOPacketHeader *packet = (FIOPacketHeader *)fioPacket;
    FIOCommandHeader *command = (FIOCommandHeader *)(packet + 1);
    char *data = (char *)(command + 1);

    fioSerial++;
    command->code = code;
    command->serial = fioSerial;
    packet->length = size + 0x10;
    packet->result = 0;
    packet->protocol = FIO_PROTOCOL;
    if (swap) {
        command->code = fioSwap32(command->code);
        command->serial = fioSwap32(command->serial);
        packet->length = fioSwap32(packet->length);
        packet->protocol = fioSwap16(packet->protocol);
    }
    return data;
}

BOOL fioPacketSendPacket(u8 blocks, char *next) {
    s32 mask;
    u8 i;

    mask = MCCSetChannelEventMask(fioChannel, MCC_EVENT_WRITE | MCC_EVENT_WRITE_DONE);
    while (fioPacketBusy) {
    }
    while (!fioPacketReady) {
    }
    fioPacketReady = FALSE;
    fioPacketBusy = TRUE;
    for (i = 0; i < blocks; i++) {
        if (MCCWrite(fioChannel, (u8)i * MCC_BLOCK_SIZE /* needs the cast: a second counter without it */, fioPacket, sizeof(fioPacket), MCC_SYNC) == 0) {
            fioLastError = FIO_ERROR_WRITE;
            MCCSetChannelEventMask(fioChannel, mask);
            OSReport("[fio] Error: %s\n", "fioPacketSendPacket.MCCWrite.NG");
            return FALSE;
        }
        if (blocks > 1) {
            memcpy(fioPacket, next, sizeof(fioPacket));
            next += sizeof(fioPacket);
        }
    }
    MCCSetChannelEventMask(fioChannel, mask);
    if (MCCNotify(fioChannel, FIO_NOTIFY_PACKET) == 0) {
        fioLastError = FIO_ERROR_MCC;
        OSReport("[fio] Error: %s\n", "fioPacketSendPacket.MCCNotify.NG");
        return FALSE;
    }
    fioLastError = FIO_ERROR_NONE;
    return TRUE;
}

void *fioPacketReceiveResult(u32 code, BOOL done) {
    s32 mask;
    FIOPacketHeader *packet;
    FIOCommandHeader *command;
    char *data;

    if (fioWaitPacketReady(10) == 0) {
        fioLastError = FIO_ERROR_TIMEOUT;
    } else {
        mask = MCCSetChannelEventMask(fioChannel, MCC_EVENT_READ | MCC_EVENT_READ_DONE);
        if (MCCRead(fioChannel, 0, fioPacket, sizeof(fioPacket), MCC_SYNC) == 0) {
            fioLastError = FIO_ERROR_READ;
            MCCSetChannelEventMask(fioChannel, mask);
        } else {
            packet = (FIOPacketHeader *)fioPacket;
            command = (FIOCommandHeader *)(packet + 1);
            data = (char *)(command + 1);
            MCCSetChannelEventMask(fioChannel, mask);
            if (command->code != code) {
                fioLastError = FIO_ERROR_REPLY;
            } else if (command->serial != fioSerial) {
                fioLastError = FIO_ERROR_SERIAL;
            } else {
                if (done) {
                    fioPacketReceiveDone();
                }
                fioLastError = FIO_ERROR_NONE;
                return data;
            }
        }
    }
    fioPacketReceiveDone();
    return NULL;
}

void fioPacketReceiveDone(void) {
    fioPacketBusy = FALSE;
}

s32 fioPacketRead(s32 file, void *data, s32 size, BOOL async) {
    s32 *args;

    args = fioPacketMakeHeader(FIO_CMD_READ, 8, FALSE);
    args[0] = file;
    args[1] = size;
    fioLastEvent = 0;
    if (fioPacketSendPacket(1, NULL) != 0) {
        if (!async) {
            return fioPacketResultRead(data, size);
        }
        fioAsyncSize = size;
        return 0;
    }
    return -1;
}

s32 fioPacketWrite(s32 file, void *data, s32 size, BOOL async) {
    s32 *args;

    args = fioPacketMakeHeader(FIO_CMD_WRITE, 0xC, FALSE);
    args[0] = file;
    args[1] = size;
    if (fioPacketSendPacket(1, NULL) != 0) {
        fioLastEvent = 0;
        if (!async) {
            return fioPacketResultWrite(data, size);
        }
        fioAsyncSize = size;
        return 0;
    }
    return -1;
}

s32 fioPacketResultRead(void *data, u32 size) {
    s32 connect;
    char message[0x104];
    s32 connect2;
    s32 ok = 1;
    s32 chID = fioStreamChannel;
    u8 blockLength = fioStreamBlocks;
    u32 blk = blockLength * MCC_BLOCK_SIZE;
    u32 n = size / blk;
    s32 rem = ((size - n * blk) + 0x1F) & ~0x1F;
    u8 *p = data;
    s32 t;
    u32 *r;
    u8 e;

    if (rem != 0) {
        while (fioLastEvent != MCC_EVENT_WRITE) {
        }
        MCCRead(chID, 0, p, rem, MCC_SYNC);
        p += rem;
    }
    if (n != 0) {
        t = MCCSetChannelEventMask(chID, 0);
        MCCSetChannelEventMask(chID, t);
        if (MCCClose(chID) == 0) {
            OSReport("[fio] Error: %s\n", "fioPacketResultRead.MCCClose.NG");
            ok = 0;
        } else {
            do {
                MCCGetConnectionStatus(chID, &connect);
            } while (connect != 0);
            if (MCCStreamOpen(chID, blockLength) == 0) {
                OSReport("[fio] Error: %s\n", "fioPacketResultRead.MCCStreamOpen.NG");
                ok = 0;
            } else {
                do {
                    MCCGetConnectionStatus(chID, &connect);
                } while (connect != MCC_CONNECT_BOTH);
                if (n * blockLength != MCCStreamRead(chID, p)) {
                    e = MCCGetLastError();
                    sprintf(message, "fioPacketResultRead.MCCStreamRead.NG(Err:%d)", e);
                    OSReport("[fio] Error: %s\n", message);
                    ok = 0;
                }
                if (MCCStreamClose(chID) == 0) {
                    OSReport("MCCStream:MCCStreamClose.NG\n");
                    ok = 0;
                } else {
                    do {
                        MCCGetConnectionStatus(chID, &connect2);
                    } while (connect2 != 0);
                    if (MCCOpen(chID, blockLength, fioMccChannelEvent) == 0) {
                        OSReport("MCCStream:MCCOpen.NG\n");
                        ok = 0;
                    } else {
                        do {
                            MCCGetConnectionStatus(chID, &connect2);
                        } while (connect2 != MCC_CONNECT_BOTH);
                    }
                }
            }
        }
        MCCSetChannelEventMask(fioChannel, t);
    }
    r = fioPacketReceiveResult(FIO_REPLY(FIO_CMD_READ), FALSE);
    if (r == NULL) {
        ok = 0;
    } else {
        if (*r != 0) {
            fioLastError = *r;
            ok = 0;
        } else {
            fioLastError = FIO_ERROR_NONE;
        }
    }
    fioPacketBusy = FALSE;
    if (ok == 1) {
        return size;
    }
    return -1;
}

s32 fioPacketResultWrite(void *data, u32 size) {
    s32 connect;
    s32 pad; /* needs 4 more bytes of frame here; cause unknown */
    s32 connect2;
    u32 *p;
    s32 chID = fioStreamChannel;
    s32 blockLength = fioStreamBlocks;
    u32 blocks = (size + MCC_BLOCK_SIZE - 1) / MCC_BLOCK_SIZE;
    s32 t;

    t = MCCSetChannelEventMask(chID, 0);
    MCCSetChannelEventMask(chID, t);
    if (MCCClose(chID) == 0) {
        OSReport("[fio] Error: %s\n", "fioPacketResultWrite.MCCClose.NG");
    } else {
        while (1) {
            MCCGetConnectionStatus(chID, &connect);
            if (connect != 0) continue;
            if (MCCStreamOpen(chID, blockLength) != 0) break;
            OSReport("[fio] Error: %s\n", "fioPacketResultWrite.MCCStreamOpen.NG");
        }
        do {
            MCCGetConnectionStatus(chID, &connect);
        } while (connect != MCC_CONNECT_BOTH);
        if (MCCStreamWrite(chID, data, blocks) == 0) {
            OSReport("[fio] Error: %s\n", "fioPacketResultWrite.MCCStreamWrite.NG");
        }
        do {
            MCCGetConnectionStatus(chID, &connect2);
        } while (connect2 == MCC_CONNECT_BOTH);
        if (MCCStreamClose(chID) == 0) {
            OSReport("MCCStream:MCCStreamClose.NG\n");
        } else {
            do {
                MCCGetConnectionStatus(chID, &connect2);
            } while (connect2 == 0);
            if (MCCOpen(chID, blockLength, fioMccChannelEvent) == 0) {
                OSReport("MCCStream:MCCOpen.NG\n");
            }
        }
    }
    MCCSetChannelEventMask(fioChannel, t);
    p = fioPacketReceiveResult(FIO_REPLY(FIO_CMD_WRITE), TRUE);
    if (p != NULL) {
        if (*p != 0) {
            fioLastError = *p;
        } else {
            fioLastError = FIO_ERROR_NONE;
            return p[1];
        }
    }
    return -1;
}
