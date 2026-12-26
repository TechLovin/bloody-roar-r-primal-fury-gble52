/* dolphin/mcc/mcc.c: 0x801132A4-0x80115734. Dolphin SDK; file and function names from the SDK source in doldecomp/melee, whose compiled code matches (docs/library_functions.tsv). */
#include <dolphin/hio/hio.h>
#include <dolphin/mcc/mcc.h>
#include <dolphin/os.h>
#include <string.h>

/* where things are in the adapter's buffer */
#define MCC_ADDR_INIT_CODE 0x600
#define MCC_ADDR_INIT_FLAGS 0x680
#define MCC_ADDR_CHANNEL_INFO 0x700

/* a mail: the channel in bits 24-27, a value in the lower 24 bits. The value is one of MCCNotify's if
 * MCC_MAIL_USER is set, else an event: for channel 0 one of these, for the others MCC_EVENT_* */
#define MCC_MAIL_USER 0x10000000
#define MCC_SYSEVENT_INIT 1
#define MCC_SYSEVENT_INIT_DONE 2
#define MCC_SYSEVENT_PING 3
#define MCC_SYSEVENT_PONG 4
#define MCC_SYSEVENT_INFO_CHANGED 5

/* mccAsyncStatus: the channel in the low byte, and */
#define MCC_ASYNC_WRITE 0x100
#define MCC_ASYNC_BUSY 0x1000
#define MCC_ASYNC_DONE 0x2000

#define MCC_NOTIFY_TIMEOUT 10
#define MCC_STREAM_TIMEOUT 5

typedef struct MCCChannel {
    /* 0x00 */ MCCChannelInfo info;
    /* 0x04 */ MCCCallback callback;
    /* 0x08 */ u32 eventMask;
    /* 0x0C */ s32 ioDone; /* streams: the host has read or written */
    /* 0x10 */ s32 notified; /* streams: the host has opened, closed or notified */
    /* 0x14 */ s32 streaming; /* a stream was read or written since it was opened */
} MCCChannel; /* size: 0x18 */

/* written at MCC_ADDR_INIT_CODE by the side that starts first. Variables, not literals: CheckInitCode is
 * the first to use one, and would put its string first */
static char mccTargetCode[] = "HUDSON/USB2EXI/INITCODE/TARGET";
static char mccHostCode[] = "HUDSON/USB2EXI/INITCODE/HOST";

static MCCChannel mccChannels[MCC_MAX_CHANNELS];
static u32 mccStreamHeader[8] ATTRIBUTE_ALIGN(32); /* [0]: number of blocks that follow */
static u8 mccInitFlags[0x20] ATTRIBUTE_ALIGN(32);
static char mccInitCode[0x20] ATTRIBUTE_ALIGN(32);
static u32 mccChannelInfoBuf[MCC_MAX_CHANNELS] ATTRIBUTE_ALIGN(32); /* for HIO */

static volatile BOOL mccChannelInfoDirty = TRUE;

static MCCSystemCallback volatile mccSystemCallback;
static BOOL mccHostReplied;
static volatile u8 mccLastError;
static BOOL mccInitialized;
static BOOL mccHostReady;
static BOOL mccPingSent;
static volatile u16 mccAsyncStatus;

BOOL LoadChannelInfo(MCCChannel *channels);
BOOL FlushChannelInfo(MCCChannel *channels);
void SetChannelInfoDirty(BOOL dirty);
u8 SearchFreeBlocks(s32 mode, u8 *firstBlock);
BOOL NotifyCompulsorily(s32 chID, u32 value, u32 timeout);
BOOL WaitAMinute(u32 seconds, s32 *flag, s32 value);
static inline BOOL IsInitialized(void) {
    return mccInitialized;
}

static inline void SetChannelStatus(s32 chID, u32 status) {
    mccChannels[chID].info.connect = status;
}

static inline void SetChannelCallback(s32 chID, MCCCallback callback) {
    mccChannels[chID].callback = callback;
}

static inline u32 GetChannelStatus(s32 chID) {
    return mccChannels[chID].info.connect;
}

static inline u8 *GetChannelField(u8 *field, s32 chID) {
    return field + chID * (s32)sizeof(MCCChannel);
}

static inline BOOL IsChannelOpened(s32 chID) {
    if (chID <= 0 || chID >= MCC_MAX_CHANNELS) {
        mccLastError = MCC_ERROR_CHANNEL;
    } else {
        return (GetChannelStatus(chID) & MCC_CONNECT_TARGET) ? 1 : 0;
    }
    return FALSE;
}

static inline u32 GetChannelLength(s32 chID) {
    return mccChannels[chID].info.blockLength;
}

static inline u32 GetChannelEventMask(s32 chID) {
    return mccChannels[chID].eventMask;
}

static inline u32 SetChannelEventMask(s32 chID, u32 eventMask) {
    u32 oldMask = GetChannelEventMask(chID);
    mccChannels[chID].eventMask = eventMask;
    return oldMask;
}

static inline u32 IsEventEnabled(u32 eventMask, u32 event) {
    return ~eventMask & event;
}

static inline MCCCallback GetChannelCallback(s32 chID) {
    return mccChannels[chID].callback;
}

static inline void SetChannelInfo(s32 chID, u32 firstBlock, u8 blockLength, u32 status, MCCCallback callback) {
    mccChannels[chID].info.firstBlock = firstBlock;
    mccChannels[chID].info.blockLength = blockLength;
    mccChannels[chID].info.connect = status;
    mccChannels[chID].info.isLocked = 0;
    mccChannels[chID].eventMask = 0;
    mccChannels[chID].callback = callback;
    mccChannels[chID].ioDone = 0;
}

/* the same with an int: ClearChannelInfo needs its loop to count in that type */
static inline void SetChannelInfoI(int chID, u32 firstBlock, u8 blockLength, u32 status, MCCCallback callback) {
    mccChannels[chID].info.firstBlock = firstBlock;
    mccChannels[chID].info.blockLength = blockLength;
    mccChannels[chID].info.connect = status;
    mccChannels[chID].info.isLocked = 0;
    mccChannels[chID].eventMask = 0;
    mccChannels[chID].callback = callback;
    mccChannels[chID].ioDone = 0;
}

/* the same with connect addressed as in MCCClose, which keeps that address in a register */
static inline void SetChannelInfoP(int chID, u32 firstBlock, u8 blockLength, u32 status, MCCCallback callback) {
    mccChannels[chID].info.firstBlock = firstBlock;
    mccChannels[chID].info.blockLength = blockLength;
    *GetChannelField(&mccChannels[0].info.connect, chID) = status;
    mccChannels[chID].info.isLocked = 0;
    mccChannels[chID].eventMask = 0;
    mccChannels[chID].callback = callback;
    mccChannels[chID].ioDone = 0;
}

static inline void ClearChannelInfo(void) {
    int i;

    for (i = 0; i < MCC_MAX_CHANNELS; i++) {
        SetChannelInfoI(i, 0, 0, 0, NULL);
    }
}

void callbackEventStream(s32 chID, u32 event, u32 value) {
    MCCChannel *channels = mccChannels;

    if (event == MCC_EVENT_READ) {
        channels[chID].ioDone = 1;
    }
    if (event == MCC_EVENT_WRITE) {
        channels[chID].ioDone = 1;
    }
    if (event == MCC_EVENT_CONNECT) {
        channels[chID].notified = 1;
    }
    if (event == MCC_EVENT_DISCONNECT) {
        channels[chID].notified = 1;
    }
    if (event == MCC_EVENT_USER) {
        channels[chID].notified = 1;
    }
}

BOOL MCCStreamOpen(s32 chID, u8 blockLength) {
    MCCChannel *channels = mccChannels;
    BOOL ret = FALSE;

    if (MCCOpen(chID, blockLength, callbackEventStream)) {
        channels[chID].streaming = 0;
        ret = TRUE;
        channels[chID].notified = 0;
        channels[chID].ioDone = 0;
    }
    return ret;
}

BOOL MCCStreamClose(s32 chID) {
    MCCChannel *channels = mccChannels;

    channels[chID].streaming = 0;
    return MCCClose(chID);
}

BOOL MCCStreamWrite(s32 chID, void *data, u32 blocks) {
    MCCChannelInfo info;
    u8 *p;
    u32 n;

    if (!mccInitialized) {
        mccLastError = MCC_ERROR_NOT_INITIALIZED;
    } else if (chID < 1 || chID >= MCC_MAX_CHANNELS) {
        mccLastError = MCC_ERROR_CHANNEL;
    } else if (!LoadChannelInfo(mccChannels)) {
        mccLastError = MCC_ERROR_LOAD_INFO;
    } else {
        n = blocks;
        if (mccChannels[chID].streaming != 1) {
            mccChannels[chID].streaming = 1;
        } else {
            MCCNotify(chID, 0);
        }
        if (WaitAMinute(MCC_STREAM_TIMEOUT, &mccChannels[chID].notified, 1) == 0) {
            mccLastError = MCC_ERROR_TIMEOUT;
        } else {
            mccChannels[chID].notified = 0;
            if (MCCGetChannelInfo(chID, &info) != 0) {
                mccStreamHeader[0] = n;
                if (MCCWrite(chID, 0, mccStreamHeader, sizeof(mccStreamHeader), MCC_SYNC) != 0) {
                    if (WaitAMinute(MCC_STREAM_TIMEOUT, &mccChannels[chID].ioDone, 1) == 0) {
                        mccLastError = MCC_ERROR_TIMEOUT;
                    } else {
                        mccChannels[chID].ioDone = 0;
                        p = data;
                        while (n != 0) {
                            if (MCCWrite(chID, 0, p, info.blockLength * MCC_BLOCK_SIZE, MCC_SYNC) == 0) {
                                break;
                            }
                            if (WaitAMinute(MCC_STREAM_TIMEOUT, &mccChannels[chID].ioDone, 1) == 0) {
                                mccLastError = MCC_ERROR_TIMEOUT;
                                break;
                            }
                            mccChannels[chID].ioDone = 0;
                            p += info.blockLength * MCC_BLOCK_SIZE;
                            if (n > info.blockLength) {
                                n -= info.blockLength;
                            } else {
                                n = 0;
                                break;
                            }
                        }
                        return n == 0;
                    }
                }
            }
        }
    }
    return FALSE;
}

u32 MCCStreamRead(s32 chID, void *data) {
    u8 *p;
    u32 total;
    MCCChannelInfo info;
    u32 n;
    s32 size;

    if (!mccInitialized) {
        mccLastError = MCC_ERROR_NOT_INITIALIZED;
    } else if (chID < 1 || chID >= MCC_MAX_CHANNELS) {
        mccLastError = MCC_ERROR_CHANNEL;
    } else if (!LoadChannelInfo(mccChannels)) {
        mccLastError = MCC_ERROR_LOAD_INFO;
    } else {
        if (mccChannels[chID].streaming != 1) {
            mccChannels[chID].streaming = 1;
        } else {
            MCCNotify(chID, 0);
        }
        if (WaitAMinute(MCC_STREAM_TIMEOUT, &mccChannels[chID].notified, 1) == 0) {
            mccLastError = MCC_ERROR_TIMEOUT;
        } else {
            mccChannels[chID].notified = 0;
            if (MCCGetChannelInfo(chID, &info) != 0) {
                if (WaitAMinute(MCC_STREAM_TIMEOUT, &mccChannels[chID].ioDone, 1) == 0) {
                    mccLastError = MCC_ERROR_TIMEOUT;
                } else {
                    mccChannels[chID].ioDone = 0;
                    if (MCCRead(chID, 0, mccStreamHeader, sizeof(mccStreamHeader), MCC_SYNC) != 0) {
                        p = data;
                        total = n = mccStreamHeader[0];
                        while (n != 0) {
                            if (WaitAMinute(MCC_STREAM_TIMEOUT, &mccChannels[chID].ioDone, 1) == 0) {
                                mccLastError = MCC_ERROR_TIMEOUT;
                                break;
                            }
                            mccChannels[chID].ioDone = 0;
                            if (n > info.blockLength) {
                                size = info.blockLength * MCC_BLOCK_SIZE;
                            } else {
                                size = n * MCC_BLOCK_SIZE;
                            }
                            if (MCCRead(chID, 0, p, size, MCC_SYNC) == 0) {
                                break;
                            }
                            p += info.blockLength * MCC_BLOCK_SIZE;
                            if (n > info.blockLength) {
                                n -= info.blockLength;
                            } else {
                                n = 0;
                                break;
                            }
                        }
                        return total - n;
                    }
                }
            }
        }
    }
    return 0;
}

static inline void SetInfoWord(MCCChannel *channels, s32 chID, u32 word) {
    *(u32 *)&channels[chID].info = word;
}

BOOL LoadChannelInfo(MCCChannel *channels) {
    volatile BOOL ret;
    u8 tries;
    u8 i;

    ret = FALSE;
    if (mccChannelInfoDirty == FALSE) {
        ret = TRUE;
    } else {
        tries = 0;
        while ((ret = HIORead(MCC_ADDR_CHANNEL_INFO, mccChannelInfoBuf, sizeof(mccChannelInfoBuf))) != TRUE) {
            if (--tries == 0) {
                break;
            }
        }
        if (ret) {
            DCInvalidateRange(mccChannelInfoBuf, sizeof(mccChannelInfoBuf));
            for (i = 0; i < MCC_MAX_CHANNELS; i++) {
                SetInfoWord(channels, i, mccChannelInfoBuf[i]);
            }
            SetChannelInfoDirty(FALSE);
        }
    }
    return ret;
}

BOOL FlushChannelInfo(MCCChannel *channels) {
    volatile BOOL ret;
    u8 i;

    ret = FALSE;
    for (i = 0; i < MCC_MAX_CHANNELS; i++) {
        mccChannelInfoBuf[i] = *(u32 *)&channels[i].info;
    }
    DCFlushRange(mccChannelInfoBuf, sizeof(mccChannelInfoBuf));
    while ((ret = HIOWrite(MCC_ADDR_CHANNEL_INFO, mccChannelInfoBuf, sizeof(mccChannelInfoBuf))) != TRUE) {
        i--;
        if (i == 0) {
            break;
        }
    }
    if (ret) {
        SetChannelInfoDirty(TRUE);
        ret = NotifyCompulsorily(0, MCC_SYSEVENT_INFO_CHANGED, MCC_NOTIFY_TIMEOUT);
    }
    return ret;
}

void SetChannelInfoDirty(BOOL dirty) {
    mccChannelInfoDirty = dirty;
}

void MakeMemoryMap(u8 *map) {
    u8 i;
    u8 j;

    memset(map, 0, MCC_MAX_CHANNELS);
    for (i = 0; i < MCC_MAX_CHANNELS; i++) {
        if (mccChannels[i].info.connect != 0) {
            for (j = 0; j < mccChannels[i].info.blockLength; j++) {
                if (j + mccChannels[i].info.firstBlock < MCC_MAX_CHANNELS) {
                    map[j + mccChannels[i].info.firstBlock] = i + 1;
                } else {
                    mccLastError = MCC_ERROR_ARGUMENT;
                }
            }
        }
    }
    map[0] = 0xFF;
}

/* mode 0: the smallest gap, 1: the largest, 2: the sum of all. MakeMemoryMap marks block 0 as used */
u8 SearchFreeBlocks(s32 mode, u8 *firstBlock) {
    u8 buf[MCC_MAX_CHANNELS];
    u8 lim;
    u8 *p;
    u8 i;
    s8 best;
    u8 run;

    MakeMemoryMap(buf);
    run = 0;
    best = 0;
    lim = (mode == 0) ? MCC_MAX_CHANNELS : 0;
    p = buf;
    for (i = 0; i <= MCC_MAX_CHANNELS; p++, i++) {
        if (*p != 0 || i == MCC_MAX_CHANNELS) {
            if (run != 0) {
                if (mode == 0) {
                    if (lim > run) {
                        lim = run;
                        best = i - run;
                    }
                } else if (mode == 1) {
                    if (lim < run) {
                        lim = run;
                        best = i - run;
                    }
                } else if (mode == 2) {
                    lim += run;
                }
                run = 0;
            }
        } else {
            run++;
        }
    }
    if (firstBlock != NULL) {
        *firstBlock = best;
    }
    return lim;
}

BOOL NotifyCompulsorily(s32 chID, u32 value, u32 timeout) {
    u32 mail;
    u32 ticksPerSecond;
    u32 status;
    volatile u32 start;
    volatile u32 now;
    volatile u32 elapsed;
    volatile u32 pad;

    status = 0;
    start = OSGetTick();
    mail = chID << 24;
    mail |= value & MCC_MAIL_USER;
    mail |= value & 0xFFFFFF;
    ticksPerSecond = OS_TIMER_CLOCK;
    do {
        HIOReadStatus(&status);
        if (status & HIO_STATUS_TX) {
            now = OSGetTick();
            elapsed = (start < now) ? (now - start) : ((-1 - start) + now);
            elapsed = elapsed / ticksPerSecond;
            if ((timeout != 0) && (elapsed <= timeout)) {
                continue;
            }
        }
        break;
    } while (1);
    if (HIOWriteMailbox(mail) == 0) {
        mccLastError = MCC_ERROR_WRITE_MAILBOX;
    } else {
        return TRUE;
    }
    return FALSE;
}

BOOL WaitAMinute(u32 seconds, s32 *flag, s32 value) {
    u32 start = OSGetTick();
    u32 elapsed;

    while (*flag != value) {
        elapsed = OSGetTick() - start;
        if (((elapsed & 0x80000000) ? (0x80000000 - start) + OSGetTick() : elapsed) / OS_TIMER_CLOCK >= seconds) {
            return FALSE;
        }
    }
    return TRUE;
}

void MailboxCheck(void) {
    u32 mail = 0;
    u8 channel;
    s32 notify;
    s32 chID;
    s32 value;

    if (HIOReadMailbox(&mail) == 0) {
        mccLastError = MCC_ERROR_READ_MAILBOX;
        return;
    }
    notify = (mail & MCC_MAIL_USER) != 0;
    channel = (mail >> 24) & 0xF;
    chID = channel;
    value = mail & 0xFFFFFF;
    if (chID == 0) {
        s32 call = 1;
        switch (value) {
        case MCC_SYSEVENT_INIT_DONE:
            mccInitialized = TRUE;
            mccHostReady = TRUE;
            mccHostReplied = TRUE;
            break;
        case MCC_SYSEVENT_PING:
            NotifyCompulsorily(0, MCC_SYSEVENT_PONG, MCC_NOTIFY_TIMEOUT);
            break;
        case MCC_SYSEVENT_INIT:
            mccHostReady = FALSE;
            break;
        case MCC_SYSEVENT_PONG:
            if (mccPingSent == 0) {
                call = 0;
            }
            mccPingSent = FALSE;
            break;
        case MCC_SYSEVENT_INFO_CHANGED:
            mccChannelInfoDirty = TRUE;
            break;
        default:
            if ((u32)value == 8) {
                call = 0;
            } else {
                value = 0;
            }
            break;
        }
        if (call != 0 && mccSystemCallback != NULL) {
            mccSystemCallback(value);
        }
    } else {
        if (!LoadChannelInfo(mccChannels)) {
            mccLastError = MCC_ERROR_LOAD_INFO;
            return;
        }
        if (IsChannelOpened(chID)) {
            if (notify != 0) {
                MCCCallback callback = GetChannelCallback(channel);
                if (callback != NULL) {
                    callback(chID, MCC_EVENT_USER, value);
                }
            } else {
                switch (value) {
                case MCC_EVENT_CONNECT:
                case MCC_EVENT_DISCONNECT:
                case 4:
                case 8:
                case MCC_EVENT_READ:
                case MCC_EVENT_WRITE: {
                    MCCCallback callback = GetChannelCallback(channel);
                    if (callback != NULL) {
                        callback(chID, value, 0);
                    }
                    break;
                }
                case MCC_EVENT_READ_DONE:
                case MCC_EVENT_WRITE_DONE:
                    break;
                default: {
                    MCCCallback callback = GetChannelCallback(channel);
                    if (callback != NULL) {
                        callback(chID, 0, 0);
                    }
                    break;
                }
                }
            }
        }
    }
}

void MCCExiCallback(void) {
    MailboxCheck();
}

void MCCTxCallback(void) {
    mccAsyncStatus &= ~0xF000;
    mccAsyncStatus |= MCC_ASYNC_DONE;
}

void MCCRxCallback(void) {
    mccAsyncStatus &= ~0xF000;
    mccAsyncStatus |= MCC_ASYNC_DONE;
}

static inline u32 GetElapsedTicks(u32 start) {
    u32 elapsed = OSGetTick() - start;

    if (elapsed & 0x80000000) {
        elapsed = (0x80000000 - start) + OSGetTick();
    }
    return elapsed;
}

static inline BOOL WaitForReply(u32 timeout) {
    u32 start = OSGetTick();

    while (mccHostReplied != 1) {
        if (GetElapsedTicks(start) / OS_TIMER_CLOCK >= timeout) {
            return FALSE;
        }
    }
    return TRUE;
}

static inline BOOL WriteInitCode(void) {
    DCFlushRange(mccInitCode, sizeof(mccInitCode));
    return HIOWrite(MCC_ADDR_INIT_CODE, mccInitCode, sizeof(mccInitCode));
}

static inline BOOL ClearInitCode(void) {
    memset(mccInitCode, 0, sizeof(mccInitCode));
    return WriteInitCode();
}

static inline BOOL CheckInitCode(void) {
    s32 ok = HIORead(MCC_ADDR_INIT_CODE, mccInitCode, sizeof(mccInitCode));

    if (ok != 0) {
        DCInvalidateRange(mccInitCode, sizeof(mccInitCode));
        ok = strcmp(mccInitCode, mccHostCode) == 0;
    }
    return ok;
}

BOOL mccInitializeCheck(u8 timeout) {
    if (CheckInitCode() == 0) {
        if (mccInitialized != 0) {
            if (mccHostReady == 0) {
                SetChannelInfoDirty(TRUE);
                ClearChannelInfo();
                if (!FlushChannelInfo(mccChannels)) {
                    mccLastError = MCC_ERROR_FLUSH_INFO;
                    return FALSE;
                }
            }
            return TRUE;
        }
        strcpy(mccInitCode, mccTargetCode);
        WriteInitCode();
        if (!FlushChannelInfo(mccChannels)) {
            mccLastError = MCC_ERROR_FLUSH_INFO;
        } else {
            if (timeout != 0 && WaitForReply(timeout) == 0) {
                ClearInitCode();
                mccLastError = MCC_ERROR_TIMEOUT;
                return FALSE;
            }
            return TRUE;
        }
    } else {
        ClearInitCode();
        if (NotifyCompulsorily(0, MCC_SYSEVENT_INIT_DONE, 0) == 0) {
            mccLastError = MCC_ERROR_INIT;
        } else {
            if (mccSystemCallback != NULL) {
                mccSystemCallback(MCC_SYSEVENT_INIT_DONE);
            }
            mccInitialized = TRUE;
            mccHostReady = TRUE;
            return TRUE;
        }
    }
    return FALSE;
}

static inline u32 GetElapsedSeconds(u32 start) {
    u32 elapsed = GetElapsedTicks(start);
    u32 seconds = elapsed / OS_TIMER_CLOCK;

    return seconds;
}

static inline BOOL ReadInitFlags(void) {
    s32 ret = HIORead(MCC_ADDR_INIT_FLAGS, mccInitFlags, sizeof(mccInitFlags));

    if (ret != 0) {
        DCInvalidateRange(mccInitFlags, sizeof(mccInitFlags));
    }
    return ret;
}

static inline BOOL WriteInitFlags(void) {
    DCFlushRange(mccInitFlags, sizeof(mccInitFlags));
    return HIOWrite(MCC_ADDR_INIT_FLAGS, mccInitFlags, sizeof(mccInitFlags));
}

static inline u32 IsMailArrived(u32 status) {
    return status & HIO_STATUS_RX;
}

static inline void DrainMailbox(void) {
    u32 status;
    u32 mail;

    mail = 0;
    status = 0;
    if (HIOReadStatus(&status) != 0 && IsMailArrived(status)) {
        HIOReadMailbox(&mail);
    }
}

BOOL MCCInit(u32 exiChannel, u8 timeout, MCCSystemCallback callback) {
    u32 start;
    u32 seconds;
    u32 settle = 1;

    if (IsInitialized()) {
        SetChannelInfoDirty(TRUE);
        return mccInitializeCheck(timeout);
    }
    if (exiChannel > 2) {
        mccLastError = MCC_ERROR_INIT;
        return FALSE;
    }
    if (HIOInit(exiChannel, MCCExiCallback) == 0) {
        mccLastError = MCC_ERROR_INIT;
    } else {
        ReadInitFlags();
        if (HIORead(MCC_ADDR_INIT_FLAGS, mccInitFlags, sizeof(mccInitFlags)) != 0) {
            DCInvalidateRange(mccInitFlags, sizeof(mccInitFlags));
            mccInitFlags[0] = 1;
            WriteInitFlags();
        }
        DrainMailbox();
        start = OSGetTick();
        do {
            seconds = GetElapsedSeconds(start);
        } while (seconds < settle);
        if (NotifyCompulsorily(0, MCC_SYSEVENT_INIT, 0) == 0) {
            mccLastError = MCC_ERROR_INIT;
        } else {
            mccSystemCallback = callback;
            mccLastError = MCC_ERROR_NONE;
            SetChannelInfoDirty(TRUE);
            ClearChannelInfo();
            mccAsyncStatus = 0;
            return mccInitializeCheck(timeout);
        }
    }
    return FALSE;
}

void MCCExit(void) {
    u8 i;
    s32 chID;

    if (!mccInitialized) {
        mccLastError = MCC_ERROR_NOT_INITIALIZED;
    } else {
        for (i = 1; i < MCC_MAX_CHANNELS; i++) {
            if (IsChannelOpened(chID = i)) {
                MCCClose(chID);
            }
        }
        mccLastError = MCC_ERROR_NONE;
    }
    mccInitialized = FALSE;
    mccHostReady = FALSE;
}

BOOL MCCEnumDevices(HIOEnumCallback callback) {
    if (callback == NULL) {
        mccLastError = MCC_ERROR_ARGUMENT;
    }
    if (HIOEnumDevices(callback) == 0) {
        mccLastError = MCC_ERROR_ARGUMENT;
    } else {
        mccLastError = MCC_ERROR_NONE;
        return TRUE;
    }
    return FALSE;
}

u8 MCCGetLastError(void) {
    return mccLastError;
}

BOOL MCCGetChannelInfo(s32 chID, MCCChannelInfo *info) {
    u8 pad[16]; /* needs 16 more bytes of frame here; cause unknown */

    if (!mccInitialized) {
        mccLastError = MCC_ERROR_NOT_INITIALIZED;
    } else if (chID <= 0 || chID >= MCC_MAX_CHANNELS) {
        mccLastError = MCC_ERROR_CHANNEL;
    } else if (info == NULL) {
        mccLastError = MCC_ERROR_ARGUMENT;
    } else if (!LoadChannelInfo(mccChannels)) {
        mccLastError = MCC_ERROR_LOAD_INFO;
    } else {
        memcpy(info, &mccChannels[chID].info, sizeof(MCCChannelInfo));
        mccLastError = MCC_ERROR_NONE;
        return TRUE;
    }
    return FALSE;
}

BOOL MCCGetConnectionStatus(s32 chID, s32 *connect) {
    MCCChannelInfo info;
    s32 pad[2]; /* needs 8 more bytes of frame here; cause unknown */

    if (!mccInitialized) {
        mccLastError = MCC_ERROR_NOT_INITIALIZED;
        return FALSE;
    }
    if (chID < 1 || chID >= MCC_MAX_CHANNELS) {
        mccLastError = MCC_ERROR_CHANNEL;
        return FALSE;
    }
    if (mccAsyncStatus & MCC_ASYNC_BUSY) {
        mccLastError = MCC_ERROR_BUSY;
        return FALSE;
    }
    if (connect == NULL) {
        mccLastError = MCC_ERROR_ARGUMENT;
    } else if (MCCGetChannelInfo(chID, &info) != 0) {
        *connect = info.connect;
        mccLastError = MCC_ERROR_NONE;
        return TRUE;
    }
    return FALSE;
}

BOOL MCCNotify(s32 chID, u32 value) {
    s32 connect;
    s32 pad[3]; /* needs 12 more bytes of frame here; cause unknown */

    if (!mccInitialized) {
        mccLastError = MCC_ERROR_NOT_INITIALIZED;
    } else if (chID <= 0 || chID >= MCC_MAX_CHANNELS) {
        mccLastError = MCC_ERROR_CHANNEL;
    } else if (!LoadChannelInfo(mccChannels)) {
        mccLastError = MCC_ERROR_LOAD_INFO;
    } else if (MCCGetConnectionStatus(chID, &connect) == 0) {
        mccLastError = MCC_ERROR_GET_STATUS;
    } else if (connect != MCC_CONNECT_BOTH) {
        mccLastError = MCC_ERROR_NOT_OPEN;
    } else {
        value |= MCC_MAIL_USER;
        return NotifyCompulsorily(chID, value, MCC_NOTIFY_TIMEOUT);
    }
    return FALSE;
}

u32 MCCSetChannelEventMask(s32 chID, u32 eventMask) {
    u32 ret = -1;

    if (!mccInitialized) {
        mccLastError = MCC_ERROR_NOT_INITIALIZED;
    } else if (chID <= 0 || chID >= MCC_MAX_CHANNELS) {
        mccLastError = MCC_ERROR_CHANNEL;
    } else if (!LoadChannelInfo(mccChannels)) {
        mccLastError = MCC_ERROR_LOAD_INFO;
    } else if (!IsChannelOpened(chID)) {
        mccLastError = MCC_ERROR_NOT_OPEN;
    } else {
        ret = GetChannelEventMask(chID);
        SetChannelEventMask(chID, (u16)eventMask);
    }
    return ret;
}

BOOL MCCOpen(s32 chID, u8 blockLength, MCCCallback callback) {
    u8 firstBlock;

    if (!mccInitialized) {
        mccLastError = MCC_ERROR_NOT_INITIALIZED;
        return FALSE;
    }
    if (chID < 1 || chID >= MCC_MAX_CHANNELS) {
        mccLastError = MCC_ERROR_CHANNEL;
        return FALSE;
    }
    if (mccAsyncStatus & MCC_ASYNC_BUSY) {
        mccLastError = MCC_ERROR_BUSY;
        return FALSE;
    }
    if (blockLength == 0) {
        mccLastError = MCC_ERROR_SIZE;
        return FALSE;
    }
    if (chID <= 0 || chID >= MCC_MAX_CHANNELS) {
        mccLastError = MCC_ERROR_CHANNEL;
    } else if (!LoadChannelInfo(mccChannels)) {
        mccLastError = MCC_ERROR_LOAD_INFO;
    } else if (GetChannelStatus(chID) == 0) {
        if (blockLength > SearchFreeBlocks(1, &firstBlock)) {
            mccLastError = MCC_ERROR_NO_BLOCKS;
        } else {
            SetChannelInfo(chID, firstBlock, blockLength, MCC_CONNECT_TARGET, callback);
            if (!FlushChannelInfo(mccChannels)) {
                mccLastError = MCC_ERROR_FLUSH_INFO;
            } else {
                mccLastError = MCC_ERROR_NONE;
                return TRUE;
            }
        }
    } else if (GetChannelStatus(chID) & MCC_CONNECT_TARGET) {
        mccLastError = MCC_ERROR_ALREADY_OPEN;
    } else if (blockLength != GetChannelLength(chID)) {
        mccLastError = MCC_ERROR_ARGUMENT;
    } else {
        SetChannelStatus(chID, MCC_CONNECT_BOTH);
        SetChannelCallback(chID, callback);
        if (!FlushChannelInfo(mccChannels)) {
            mccLastError = MCC_ERROR_FLUSH_INFO;
        } else {
            if (IsEventEnabled(GetChannelEventMask(chID), MCC_EVENT_CONNECT)) {
                NotifyCompulsorily(chID, MCC_EVENT_CONNECT, MCC_NOTIFY_TIMEOUT);
                if (GetChannelCallback(chID) != NULL) {
                    GetChannelCallback(chID)(chID, MCC_EVENT_CONNECT, 0);
                }
            }
            mccLastError = MCC_ERROR_NONE;
            return TRUE;
        }
    }
    return FALSE;
}

BOOL MCCClose(s32 chID) {
    if (!mccInitialized) {
        mccLastError = MCC_ERROR_NOT_INITIALIZED;
        return FALSE;
    }
    if (chID < 1 || chID >= MCC_MAX_CHANNELS) {
        mccLastError = MCC_ERROR_CHANNEL;
        return FALSE;
    }
    if (mccAsyncStatus & MCC_ASYNC_BUSY) {
        mccLastError = MCC_ERROR_BUSY;
        return FALSE;
    }
    if (!LoadChannelInfo(mccChannels)) {
        mccLastError = MCC_ERROR_LOAD_INFO;
    } else if (!IsChannelOpened(chID)) {
        mccLastError = MCC_ERROR_NOT_OPEN;
    } else {
        u8 *connect = GetChannelField(&mccChannels[0].info.connect, chID);

        *connect &= ~MCC_CONNECT_TARGET;
        if (*connect == 0) {
            SetChannelInfoP(chID, 0, 0, 0, NULL);
        }
        if (!FlushChannelInfo(mccChannels)) {
            mccLastError = MCC_ERROR_FLUSH_INFO;
        } else {
            if (*connect != 0 && IsEventEnabled(GetChannelEventMask(chID), MCC_EVENT_DISCONNECT)) {
                NotifyCompulsorily(chID, MCC_EVENT_DISCONNECT, MCC_NOTIFY_TIMEOUT);
                if (GetChannelCallback(chID) != NULL) {
                    GetChannelCallback(chID)(chID, MCC_EVENT_DISCONNECT, 0);
                }
            }
            mccLastError = MCC_ERROR_NONE;
            return TRUE;
        }
    }
    return FALSE;
}

static inline BOOL NotifyChannelEvent(s32 chID, s32 event) {
    if (!LoadChannelInfo(mccChannels)) {
        mccLastError = MCC_ERROR_LOAD_INFO;
    } else if (!IsChannelOpened(chID)) {
        mccLastError = MCC_ERROR_NOT_OPEN;
    } else {
        return NotifyCompulsorily(chID, event, MCC_NOTIFY_TIMEOUT);
    }
    return FALSE;
}

static inline void FinishAsync(s32 chID, u32 dir) {
    MCCCallback callback;

    mccAsyncStatus = 0;
    if (dir == 0) {
        if (~GetChannelEventMask(chID) & MCC_EVENT_READ) {
            NotifyChannelEvent(chID, MCC_EVENT_READ);
        }
        if (~GetChannelEventMask(chID) & MCC_EVENT_READ_DONE) {
            callback = GetChannelCallback(chID);
            if (callback != NULL) {
                callback(chID, MCC_EVENT_READ_DONE, 0);
            }
        }
    } else {
        if (~GetChannelEventMask(chID) & MCC_EVENT_WRITE) {
            NotifyChannelEvent(chID, MCC_EVENT_WRITE);
        }
        if (~GetChannelEventMask(chID) & MCC_EVENT_WRITE_DONE) {
            callback = GetChannelCallback(chID);
            if (callback != NULL) {
                callback(chID, MCC_EVENT_WRITE_DONE, 0);
            }
        }
    }
}

static inline u32 GetChannelFirstBlock(s32 chID) {
    return mccChannels[chID].info.firstBlock;
}

static inline u32 GetChannelOffset(s32 chID) {
    return GetChannelFirstBlock(chID) * MCC_BLOCK_SIZE;
}

static inline u32 GetChannelSize(s32 chID) {
    return GetChannelLength(chID) * MCC_BLOCK_SIZE;
}

static inline void SetAsyncStatus(s32 chID, u32 dir) {
    mccAsyncStatus = 0;
    mccAsyncStatus &= ~0xF000;
    mccAsyncStatus |= MCC_ASYNC_BUSY;
    mccAsyncStatus |= (u8)chID;
    mccAsyncStatus |= dir;
}

BOOL MCCRead(s32 chID, u32 offset, void *data, s32 size, s32 mode) {
    if (!mccInitialized) {
        mccLastError = MCC_ERROR_NOT_INITIALIZED;
        return FALSE;
    }
    if (chID < 1 || chID >= MCC_MAX_CHANNELS) {
        mccLastError = MCC_ERROR_CHANNEL;
        return FALSE;
    }
    if (!(mode == MCC_SYNC || mode == MCC_ASYNC)) {
        mccLastError = MCC_ERROR_ARGUMENT;
        return FALSE;
    }
    if ((offset & 3) || ((u32)data & 0x1F) || (size % 32 != 0)) {
        mccLastError = MCC_ERROR_ARGUMENT;
        return FALSE;
    }
    if (mccAsyncStatus & MCC_ASYNC_BUSY) {
        mccLastError = MCC_ERROR_BUSY;
        return FALSE;
    }
    if (!LoadChannelInfo(mccChannels)) {
        mccLastError = MCC_ERROR_LOAD_INFO;
    } else if (!IsChannelOpened(chID)) {
        mccLastError = MCC_ERROR_NOT_OPEN;
    } else if (offset > GetChannelSize(chID)) {
        mccLastError = MCC_ERROR_OFFSET;
    } else if (offset + size > GetChannelSize(chID)) {
        mccLastError = MCC_ERROR_SIZE;
    } else if (mode == MCC_ASYNC) {
        if (MCCCheckAsyncDone() == 0) {
            mccLastError = MCC_ERROR_BUSY;
        } else {
            SetAsyncStatus(chID, 0);
            if (HIOReadAsync(offset + GetChannelOffset(chID), data, size, MCCRxCallback) == 0) {
                mccLastError = MCC_ERROR_READ;
            } else {
                DCInvalidateRange(data, size);
                mccLastError = MCC_ERROR_NONE;
                return TRUE;
            }
        }
    } else if (HIORead(offset + GetChannelOffset(chID), data, size) == 0) {
        mccLastError = MCC_ERROR_READ;
    } else {
        DCInvalidateRange(data, size);
        if (IsEventEnabled(GetChannelEventMask(chID), MCC_EVENT_READ)) {
            NotifyChannelEvent(chID, MCC_EVENT_READ);
        }
        if (IsEventEnabled(GetChannelEventMask(chID), MCC_EVENT_READ_DONE)) {
            if (GetChannelCallback(chID) != NULL) {
                GetChannelCallback(chID)(chID, MCC_EVENT_READ_DONE, 0);
            }
        }
        mccLastError = MCC_ERROR_NONE;
        return TRUE;
    }
    return FALSE;
}

BOOL MCCWrite(s32 chID, u32 offset, void *data, s32 size, s32 mode) {
    if (!mccInitialized) {
        mccLastError = MCC_ERROR_NOT_INITIALIZED;
        return FALSE;
    }
    if (chID < 1 || chID >= MCC_MAX_CHANNELS) {
        mccLastError = MCC_ERROR_CHANNEL;
        return FALSE;
    }
    if (!(mode == MCC_SYNC || mode == MCC_ASYNC)) {
        mccLastError = MCC_ERROR_ARGUMENT;
        return FALSE;
    }
    if ((offset & 3) || ((u32)data & 0x1F) || (size % 32 != 0)) {
        mccLastError = MCC_ERROR_ARGUMENT;
        return FALSE;
    }
    if (mccAsyncStatus & MCC_ASYNC_BUSY) {
        mccLastError = MCC_ERROR_BUSY;
        return FALSE;
    }
    if (!LoadChannelInfo(mccChannels)) {
        mccLastError = MCC_ERROR_LOAD_INFO;
    } else if (!IsChannelOpened(chID)) {
        mccLastError = MCC_ERROR_NOT_OPEN;
    } else if (mccChannels[chID].info.isLocked == 1) {
        mccLastError = MCC_ERROR_LOCKED;
    } else if (offset > GetChannelSize(chID)) {
        mccLastError = MCC_ERROR_OFFSET;
    } else if (offset + size > GetChannelSize(chID)) {
        mccLastError = MCC_ERROR_SIZE;
    } else if (mode == MCC_ASYNC) {
        if (MCCCheckAsyncDone() == 0) {
            mccLastError = MCC_ERROR_BUSY;
        } else {
            SetAsyncStatus(chID, MCC_ASYNC_WRITE);
            DCFlushRange(data, size);
            if (HIOWriteAsync(offset + GetChannelOffset(chID), data, size, MCCTxCallback) == 0) {
                mccLastError = MCC_ERROR_WRITE;
            } else {
                mccLastError = MCC_ERROR_NONE;
                return TRUE;
            }
        }
    } else {
        DCFlushRange(data, size);
        if (HIOWrite(offset + GetChannelOffset(chID), data, size) == 0) {
            mccLastError = MCC_ERROR_WRITE;
        } else {
            if (IsEventEnabled(GetChannelEventMask(chID), MCC_EVENT_WRITE)) {
                NotifyChannelEvent(chID, MCC_EVENT_WRITE);
            }
            if (IsEventEnabled(GetChannelEventMask(chID), MCC_EVENT_WRITE_DONE)) {
                if (GetChannelCallback(chID) != NULL) {
                    GetChannelCallback(chID)(chID, MCC_EVENT_WRITE_DONE, 0);
                }
            }
            mccLastError = MCC_ERROR_NONE;
            return TRUE;
        }
    }
    return FALSE;
}

BOOL MCCCheckAsyncDone(void) {
    u32 state;

    if (!mccInitialized) {
        mccLastError = MCC_ERROR_NOT_INITIALIZED;
        return FALSE;
    }
    state = mccAsyncStatus & 0xF000;
    if (state == MCC_ASYNC_BUSY) {
        return FALSE;
    }
    if (state != 0 && state == MCC_ASYNC_DONE) {
        FinishAsync(mccAsyncStatus & 0xFF, mccAsyncStatus & 0xF00);
    }
    return TRUE;
}
