/* dolphin/mcc/mcc.c: 0x801132A4-0x80115734. Dolphin SDK; file and function names from the SDK source in doldecomp/melee, whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"
extern void *memset(void *, int, u32);
extern void SetChannelInfoDirty(s32);
extern s32 NotifyCompulsorily(s32, s32, s32);
extern s32 HIOWrite(s32, void *, s32);
extern void DCFlushRange(void *, u32);
extern s32 EXIDeselect(s32);
extern s32 EXILock(s32, u32, u32);
extern s32 EXIUnlock(s32);
extern u32 __OSUnmaskInterrupts(u32);
typedef struct OSCtx { u32 gpr[32]; u32 cr, lr, ctr, xer; double fpr[32]; u32 fpscr_pad, fpscr; u32 srr0, srr1; u16 mode, state; u32 gqr[8]; } OSCtx;
typedef struct MCCInfo {
    u8 firstBlock;
    u8 blockLength;
    u8 connect;
    u8 isLocked;
} MCCInfo;
typedef struct Slot801D1120 {
    union {
        struct {
            u8 unk0;
            u8 unk1;
            u8 unk2;
            u8 pad3;
        };
        MCCInfo info;
    };
    s32 pad4;
    s32 pad8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Slot801D1120;
static Slot801D1120 mccChannels[16];
static u32 lbl_801D12A0[8];
static u8 lbl_801D12C0[0x20];
static u8 lbl_801D12E0[0x20];
static s32 lbl_801D1300[16];
extern s32 MCCClose();
void callbackEventStream(s32, u32);
extern volatile u8 mccLastError;
extern s32 mccInitialized;
extern volatile u16 lbl_801FFC18;
s32 LoadChannelInfo(void *);
s32 FlushChannelInfo(u32 *);
u8 SearchFreeBlocks(s32, s8 *);
s32 NotifyCompulsorily(s32, s32, s32);
void OSReport(const char *, ...);
u32 __OSGetDIConfig(void);
extern void OSClearContext(OSCtx *);
extern void OSSetCurrentContext(void *);
extern u32 OSGetTick(void);
void DCInvalidateRange(void *addr, u32 nBytes);
void OSSetCurrentContext(void *ctx);
void OSClearContext(OSCtx *ctx);
void OSReport(const char *msg, ...);
void* __OSSetInterruptHandler(s16 type, void* handler);
u32 __OSUnmaskInterrupts(u32 mask);
s32 EXIImm(s32 chan, s32 addr, s32 len, s32 type, s32 cb);
extern s32 EXIImm(s32, s32, s32, s32, s32);
extern s32 EXISync(s32);
s32 EXIDma(s32 chan, u32 addr, s32 len, s32 type, u32 cb);
extern u32 __OSGetDIConfig(void);
s32 EXISync(s32 chan);
extern s32 EXIGetID(s32, s32, s32 *);
u32 EXISetExiCallback(s32 chan, u32 val);
extern s32 EXIGetID(s32, s32, s32 *);
s32 EXIProbeEx(s32 chan);
s32 EXIAttach(s32 chan, s32 cb);
s32 EXIDetach(s32 chan);
s32 EXISelect(s32 chan, u32 dev, s32 freq);
s32 EXIDeselect(s32 chan);
s32 EXILock(s32 chan, u32 dev, u32 cb);
s32 EXIUnlock(s32 chan);
s32 EXIGetID(s32 chan, s32 dev, s32 *id);
void cb(s32 arg0, s32 arg1);
extern void cb(s32, s32);
extern void* __OSSetInterruptHandler(s16, void*);
extern s32 strlen(char *);
extern volatile u32 __PIRegs[] : 0xCC003000;
typedef void (*MCCCallback)(s32 chID, s32 event, s32 value);
static inline s32 IsInitialized(void) {
    return mccInitialized;
}
static inline u32 SetChannelStatus(s32 chID, u32 status) {
    return mccChannels[chID].unk2 = status;
}
static inline MCCCallback SetChannelCallback(s32 chID, MCCCallback callback) {
    mccChannels[chID].pad4 = (s32)callback;
    return callback;
}
static inline u32 GetChannelStatus(s32 chID) {
    return mccChannels[chID].unk2;
}
static inline u8 *GetChannelField(u8 *field, s32 chID) {
    return field + chID * (s32)sizeof(Slot801D1120);
}
static inline s32 IsChannelOpened(s32 chID) {
    if (chID <= 0 || chID >= 0x10) {
        mccLastError = 0xE;
    } else {
        return (GetChannelStatus(chID) & 2) ? 1 : 0;
    }
    return 0;
}
static inline u32 GetChannelLength(s32 chID) {
    return mccChannels[chID].unk1;
}
static inline u32 GetChannelEventMask(s32 chID) {
    return mccChannels[chID].pad8;
}
static inline u32 SetChannelEventMask(s32 chID, u32 eventMask) {
    u32 oldMask = GetChannelEventMask(chID);
    mccChannels[chID].pad8 = eventMask;
    return oldMask;
}
static inline u32 IsEventEnabled(u32 eventMask, u32 event) {
    return ~eventMask & event;
}
static inline MCCCallback GetChannelCallback(s32 chID) {
    return (MCCCallback)mccChannels[chID].pad4;
}
static inline void SetChannelInfo(s32 chID, u32 firstBlock, u8 blockLength, u32 status, MCCCallback callback) {
    mccChannels[chID].unk0 = firstBlock;
    mccChannels[chID].unk1 = blockLength;
    SetChannelStatus(chID, status);
    mccChannels[chID].pad3 = 0;
    mccChannels[chID].pad8 = 0;
    SetChannelCallback(chID, callback);
    mccChannels[chID].unkC = 0;
}
static inline void SetChannelInfoI(int chID, u32 firstBlock, u8 blockLength, u32 status, MCCCallback callback) {
    mccChannels[chID].unk0 = firstBlock;
    mccChannels[chID].unk1 = blockLength;
    mccChannels[chID].unk2 = status;
    mccChannels[chID].pad3 = 0;
    mccChannels[chID].pad8 = 0;
    mccChannels[chID].pad4 = (s32)callback;
    mccChannels[chID].unkC = 0;
}
static inline void SetChannelInfoP(int chID, u32 firstBlock, u8 blockLength, u32 status, MCCCallback callback) {
    mccChannels[chID].unk0 = firstBlock;
    mccChannels[chID].unk1 = blockLength;
    *GetChannelField(&mccChannels[0].unk2, chID) = status;
    mccChannels[chID].pad3 = 0;
    mccChannels[chID].pad8 = 0;
    mccChannels[chID].pad4 = (s32)callback;
    mccChannels[chID].unkC = 0;
}
static inline void ClearChannelInfo(void) {
    int i;

    for (i = 0; i < 16; i++) {
        SetChannelInfoI(i, 0, 0, 0, NULL);
    }
}
void callbackEventStream(s32 arg0, u32 arg1) {
    Slot801D1120 *s = mccChannels;
    if (arg1 == 0x10) {
        s[arg0].unkC = 1;
    }
    if (arg1 == 0x20) {
        s[arg0].unkC = 1;
    }
    if (arg1 == 1) {
        s[arg0].unk10 = 1;
    }
    if (arg1 == 2) {
        s[arg0].unk10 = 1;
    }
    if (arg1 == 0x100) {
        s[arg0].unk10 = 1;
    }
}
s32 MCCStreamOpen(s32 arg0, u8 arg1) {
    extern s32 MCCOpen(s32, u8, void *);
    Slot801D1120 *s = mccChannels;
    s32 ret = 0;
    if (MCCOpen(arg0, arg1, callbackEventStream) != 0) {
        s[arg0].unk14 = 0;
        ret = 1;
        s[arg0].unk10 = 0;
        s[arg0].unkC = 0;
    }
    return ret;
}
extern void *memset(void *, int, unsigned long);
s32 MCCStreamClose(s32 arg0) {
    Slot801D1120 *s = mccChannels;
    s[arg0].unk14 = 0;
    return MCCClose(arg0);
}
s32 MCCStreamWrite(s32 arg0, u8 *arg1, u32 arg2) {
    extern s32 mccInitialized;
    extern s32 LoadChannelInfo(void *);
    extern s32 WaitAMinute(u32, s32 *, s32);
    extern s32 MCCNotify(s32, s32);
    extern s32 MCCGetChannelInfo(s32, u8 *);
    extern s32 MCCWrite(s32, s32, void *, s32, s32);
    u8 sp14[4];
    u8 *p;
    u32 n;

    if (mccInitialized == 0) {
        mccLastError = 1;
    } else if (arg0 < 1 || arg0 >= 0x10) {
        mccLastError = 0xE;
    } else if (LoadChannelInfo(mccChannels) == 0) {
        mccLastError = 0xB;
    } else {
        n = arg2;
        if (mccChannels[arg0].unk14 != 1) {
            mccChannels[arg0].unk14 = 1;
        } else {
            MCCNotify(arg0, 0);
        }
        if (WaitAMinute(5, &mccChannels[arg0].unk10, 1) == 0) {
            mccLastError = 2;
        } else {
            mccChannels[arg0].unk10 = 0;
            if (MCCGetChannelInfo(arg0, sp14) != 0) {
                lbl_801D12A0[0] = n;
                if (MCCWrite(arg0, 0, lbl_801D12A0, 0x20, 0) != 0) {
                    if (WaitAMinute(5, &mccChannels[arg0].unkC, 1) == 0) {
                        mccLastError = 2;
                    } else {
                        mccChannels[arg0].unkC = 0;
                        p = arg1;
                        while (n != 0) {
                            if (MCCWrite(arg0, 0, p, sp14[1] << 13, 0) == 0) {
                                break;
                            }
                            if (WaitAMinute(5, &mccChannels[arg0].unkC, 1) == 0) {
                                mccLastError = 2;
                                break;
                            }
                            mccChannels[arg0].unkC = 0;
                            p += sp14[1] << 13;
                            if (n > sp14[1]) {
                                n -= sp14[1];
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
    return 0;
}
s32 MCCStreamRead(s32 arg0, u8 *arg1) {
    extern s32 mccInitialized;
    extern s32 LoadChannelInfo(void *);
    extern s32 WaitAMinute(u32, s32 *, s32);
    extern s32 MCCNotify(s32, s32);
    extern s32 MCCGetChannelInfo(s32, u8 *);
    extern s32 MCCRead(s32, s32, void *, s32, s32);
    u8 *p;
    u32 total;
    u8 sp10[4];
    u32 n;
    s32 size;

    if (mccInitialized == 0) {
        mccLastError = 1;
    } else if (arg0 < 1 || arg0 >= 0x10) {
        mccLastError = 0xE;
    } else if (LoadChannelInfo(mccChannels) == 0) {
        mccLastError = 0xB;
    } else {
        if (mccChannels[arg0].unk14 != 1) {
            mccChannels[arg0].unk14 = 1;
        } else {
            MCCNotify(arg0, 0);
        }
        if (WaitAMinute(5, &mccChannels[arg0].unk10, 1) == 0) {
            mccLastError = 2;
        } else {
            mccChannels[arg0].unk10 = 0;
            if (MCCGetChannelInfo(arg0, sp10) != 0) {
                if (WaitAMinute(5, &mccChannels[arg0].unkC, 1) == 0) {
                    mccLastError = 2;
                } else {
                    mccChannels[arg0].unkC = 0;
                    if (MCCRead(arg0, 0, lbl_801D12A0, 0x20, 0) != 0) {
                        p = arg1;
                        total = n = lbl_801D12A0[0];
                        while (n != 0) {
                            if (WaitAMinute(5, &mccChannels[arg0].unkC, 1) == 0) {
                                mccLastError = 2;
                                break;
                            }
                            mccChannels[arg0].unkC = 0;
                            if (n > sp10[1]) {
                                size = sp10[1] << 13;
                            } else {
                                size = n << 13;
                            }
                            if (MCCRead(arg0, 0, p, size, 0) == 0) {
                                break;
                            }
                            p += sp10[1] << 13;
                            if (n > sp10[1]) {
                                n -= sp10[1];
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
#pragma push
#pragma auto_inline on
#pragma inline_depth(2)
#pragma dont_inline on
s32 LoadChannelInfo(void *arg0) {
    extern volatile s32 mccChannelInfoDirty;
    extern s32 HIORead(s32, void *, s32);
    extern void DCInvalidateRange(void *, u32);
    volatile s32 ret;
    Slot801D1120 *info = arg0;
    u8 *base = (u8 *)mccChannels;
    u8 tries;
    u8 i;

    ret = 0;
    if (mccChannelInfoDirty == 0) {
        ret = 1;
    } else {
        tries = 0;
        while ((ret = HIORead(0x700, base + 0x1E0, 0x40)) != 1) {
            if (--tries == 0) {
                break;
            }
        }
        if (ret != 0) {
            DCInvalidateRange(base + 0x1E0, 0x40);
            for (i = 0; i < 0x10; i++) {
                *(s32 *)&info[i] = ((s32 *)(base + 0x1E0))[i];
            }
            SetChannelInfoDirty(0);
        }
    }
    return ret;
}
#pragma pop
s32 FlushChannelInfo(u32 *arg0) {
    volatile s32 sp10 = 0;
    volatile s32 sp8;
    u8 i;
    s32 r;
    u32 *dst = (u32 *)((u8 *)mccChannels + 0x1E0);
    u8 *base = (u8 *)mccChannels;
    for (i = 0; i < 0x10; i += 8) {
        dst[0] = arg0[0];
        dst[1] = arg0[6];
        dst[2] = arg0[12];
        dst[3] = arg0[18];
        dst[4] = arg0[24];
        dst[5] = arg0[30];
        dst[6] = arg0[36];
        dst[7] = arg0[42];
        arg0 += 48;
        dst += 8;
    }
    DCFlushRange(base + 0x1E0, 0x40);
    goto first;
    do {
        if (--i == 0) break;
first:
        r = HIOWrite(0x700, base + 0x1E0, 0x40);
        sp10 = r;
    } while (r != 1);
    if (sp10 != 0) {
        SetChannelInfoDirty(1);
        sp10 = NotifyCompulsorily(0, 5, 0xA);
    }
    return sp10;
}
void SetChannelInfoDirty(s32 arg0) {
    extern volatile s32 mccChannelInfoDirty;
    mccChannelInfoDirty = arg0;
}
void MakeMemoryMap(u8 *arg0) {
    u8 i;
    u8 j;
    memset(arg0, 0, 0x10);
    for (i = 0; i < 0x10; i++) {
        if (mccChannels[i].unk2 != 0) {
            for (j = 0; j < mccChannels[i].unk1; j++) {
                if (j + mccChannels[i].unk0 < 0x10) {
                    arg0[j + mccChannels[i].unk0] = i + 1;
                } else {
                    mccLastError = 0xD;
                }
            }
        }
    }
    arg0[0] = 0xFF;
}
u8 SearchFreeBlocks(s32 arg0, s8 *arg1) {
    u8 buf[16];
    u8 lim;
    u8 *p;
    u8 i;
    s8 best;
    u8 run;
    MakeMemoryMap(buf);
    run = 0;
    best = 0;
    lim = (arg0 == 0) ? 0x10 : 0;
    p = buf;
    for (i = 0; i <= 0x10; p++, i++) {
        if (*p != 0 || i == 0x10) {
            if (run != 0) {
                if (arg0 == 0) {
                    if (lim > run) {
                        lim = run;
                        best = i - run;
                    }
                } else if (arg0 == 1) {
                    if (lim < run) {
                        lim = run;
                        best = i - run;
                    }
                } else if (arg0 == 2) {
                    lim += run;
                }
                run = 0;
            }
        } else {
            run++;
        }
    }
    if (arg1 != 0) {
        *arg1 = best;
    }
    return lim;
}
#pragma push
#pragma auto_inline on
#pragma inline_depth(2)
#pragma dont_inline on
extern u32 __OSBusClock : 0x800000F8;
s32 NotifyCompulsorily(s32 arg0, s32 arg1, s32 arg2) {
    u32 cmd;
    u32 temp_r29;
    s32 sp24;
    volatile u32 sp20;
    volatile u32 sp1C;
    volatile u32 sp18;
    volatile u32 sp14;

    sp24 = 0;
    sp20 = OSGetTick();
    cmd = arg0 << 0x18;
    cmd |= arg1 & 0x10000000;
    cmd |= arg1 & 0xFFFFFF;
    temp_r29 = __OSBusClock / 4;
    do {
        HIOReadStatus(&sp24);
        if (sp24 & 2) {
            sp1C = OSGetTick();
            sp18 = (sp20 < sp1C) ? (sp1C - sp20) : ((-1 - sp20) + sp1C);
            sp18 = sp18 / temp_r29;
            if (((u32)arg2 != 0U) && (sp18 <= (u32)arg2)) {
                continue;
            }
        }
        break;
    } while (1);
    if (HIOWriteMailbox(cmd) == 0) {
        mccLastError = 6;
    } else {
        return 1;
    }
    return 0;
}
#pragma pop
s32 WaitAMinute(u32 arg0, s32 *arg1, s32 arg2) {
    u32 start = OSGetTick();
    u32 elapsed;

    while (*arg1 != arg2) {
        elapsed = OSGetTick() - start;
        if (((elapsed & 0x80000000) ? (0x80000000 - start) + OSGetTick() : elapsed) / (__OSBusClock / 4) >= arg0) {
            return 0;
        }
    }
    return 1;
}
void MailboxCheck(void) {
    extern void (*volatile mccSystemCallback)(s32);
    extern s32 lbl_801FFC04;
    extern s32 lbl_801FFC14;
    extern s32 mccChannelInfoDirty;
    extern s32 lbl_801FFC10;
    extern s32 mccInitialized;
    u32 mail = 0;
    u8 channel;
    s32 notify;
    s32 chID;
    s32 value;

    if (HIOReadMailbox((s32 *)&mail) == 0) {
        mccLastError = 5;
        return;
    }
    notify = (mail & 0x10000000) != 0;
    channel = (mail >> 24) & 0xF;
    chID = channel;
    value = mail & 0xFFFFFF;
    if (chID == 0) {
        s32 call = 1;
        switch (value) {
        case 2:
            mccInitialized = 1;
            lbl_801FFC10 = 1;
            lbl_801FFC04 = 1;
            break;
        case 3:
            NotifyCompulsorily(0, 4, 0xA);
            break;
        case 1:
            lbl_801FFC10 = 0;
            break;
        case 4:
            if (lbl_801FFC14 == 0) {
                call = 0;
            }
            lbl_801FFC14 = 0;
            break;
        case 5:
            mccChannelInfoDirty = 1;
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
        if (LoadChannelInfo(mccChannels) == 0) {
            mccLastError = 0xB;
            return;
        }
        if (IsChannelOpened(chID)) {
            if (notify != 0) {
                MCCCallback callback = GetChannelCallback(channel);
                if (callback != NULL) {
                    callback(chID, 0x100, value);
                }
            } else {
                switch (value) {
                case 1:
                case 2:
                case 4:
                case 8:
                case 0x10:
                case 0x20: {
                    MCCCallback callback = GetChannelCallback(channel);
                    if (callback != NULL) {
                        callback(chID, value, 0);
                    }
                    break;
                }
                case 0x40:
                case 0x80:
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
    M2C_UNK MailboxCheck();
    MailboxCheck();
}
void MCCTxCallback(void) {
    lbl_801FFC18 &= 0xFFFF0FFF;
    lbl_801FFC18 |= 0x2000;
}
void MCCRxCallback(void) {
    lbl_801FFC18 &= 0xFFFF0FFF;
    lbl_801FFC18 |= 0x2000;
}
static inline u32 GetElapsedTicks(u32 start) {
    u32 elapsed = OSGetTick() - start;

    if (elapsed & 0x80000000) {
        elapsed = (0x80000000 - start) + OSGetTick();
    }
    return elapsed;
}
static inline s32 WaitForReply(u32 timeout) {
    extern s32 lbl_801FFC04;
    u32 start = OSGetTick();

    while (lbl_801FFC04 != 1) {
        if (GetElapsedTicks(start) / (__OSBusClock / 4) >= timeout) {
            return 0;
        }
    }
    return 1;
}
static inline s32 WriteInitCode(void) {
    DCFlushRange(lbl_801D12E0, 0x20);
    return HIOWrite(0x600, lbl_801D12E0, 0x20);
}
static inline s32 ClearInitCode(void) {
    memset(lbl_801D12E0, 0, 0x20);
    return WriteInitCode();
}
static inline s32 CheckInitCode(void) {
    extern s32 HIORead(s32, void *, s32);
    extern s32 strcmp(void *, void *);
    extern char lbl_801A1540[];
    s32 ok = HIORead(0x600, lbl_801D12E0, 0x20);

    if (ok != 0) {
        DCInvalidateRange(lbl_801D12E0, 0x20);
        ok = strcmp(lbl_801D12E0, lbl_801A1540) == 0;
    }
    return ok;
}
s32 mccInitializeCheck(u8 arg0) {
    extern void strcpy(void *, void *);
    extern char lbl_801A1520[];
    extern s32 lbl_801FFC10;
    extern void (*volatile mccSystemCallback)(s32);

    if (CheckInitCode() == 0) {
        if (mccInitialized != 0) {
            if (lbl_801FFC10 == 0) {
                SetChannelInfoDirty(1);
                ClearChannelInfo();
                if (FlushChannelInfo((u32 *)mccChannels) == 0) {
                    mccLastError = 0xA;
                    return 0;
                }
            }
            return 1;
        }
        strcpy(lbl_801D12E0, lbl_801A1520);
        WriteInitCode();
        if (FlushChannelInfo((u32 *)mccChannels) == 0) {
            mccLastError = 0xA;
        } else {
            if (arg0 != 0 && WaitForReply(arg0) == 0) {
                ClearInitCode();
                mccLastError = 2;
                return 0;
            }
            return 1;
        }
    } else {
        ClearInitCode();
        if (NotifyCompulsorily(0, 2, 0) == 0) {
            mccLastError = 4;
        } else {
            if (mccSystemCallback != NULL) {
                mccSystemCallback(2);
            }
            mccInitialized = 1;
            lbl_801FFC10 = 1;
            return 1;
        }
    }
    return 0;
}
static inline u32 GetElapsedSeconds(u32 start) {
    u32 elapsed = GetElapsedTicks(start);
    u32 seconds = elapsed / (__OSBusClock / 4);

    return seconds;
}
static inline void WaitSeconds(u32 sec) {
    u32 start = OSGetTick();

    while (GetElapsedTicks(start) / (__OSBusClock / 4) < sec) {
    }
}
static inline s32 FlushWrite(s32 addr, void *buf, s32 size) {
    DCFlushRange(buf, size);
    return HIOWrite(addr, buf, size);
}
static inline s32 ReadInitFlags(void) {
    extern s32 HIORead(s32, void *, s32);

    s32 ret = HIORead(0x680, lbl_801D12C0, 0x20);

    if (ret != 0) {
        DCInvalidateRange(lbl_801D12C0, 0x20);
    }
    return ret;
}
static inline s32 WriteInitFlags(void) {
    DCFlushRange(lbl_801D12C0, 0x20);
    return HIOWrite(0x680, lbl_801D12C0, 0x20);
}
static inline u32 IsMailArrived(u32 status) {
    return status & 1;
}
static inline void DrainMailbox(void) {
    s32 status;
    s32 mail;

    mail = 0;
    status = 0;
    if (HIOReadStatus(&status) != 0 && IsMailArrived(status)) {
        HIOReadMailbox(&mail);
    }
}
#pragma push
#pragma auto_inline on
#pragma inline_depth(4)
#pragma dont_inline off
s32 MCCInit(u32 arg0, u8 arg1, void (*arg2)(s32)) {
    extern s32 HIOInit(s32, void (*)(void));
    extern s32 HIORead(s32, void *, s32);
    extern void (*volatile mccSystemCallback)(s32);
    u32 start;
    u32 seconds;
    u32 timeout = 1;

    if (IsInitialized()) {
        SetChannelInfoDirty(1);
        return mccInitializeCheck(arg1);
    }
    if (arg0 > 2) {
        mccLastError = 4;
        return 0;
    }
    if (HIOInit(arg0, MCCExiCallback) == 0) {
        mccLastError = 4;
    } else {
        ReadInitFlags();
        if (HIORead(0x680, lbl_801D12C0, 0x20) != 0) {
            DCInvalidateRange(lbl_801D12C0, 0x20);
            lbl_801D12C0[0] = 1;
            WriteInitFlags();
        }
        DrainMailbox();
        start = OSGetTick();
        do {
            seconds = GetElapsedSeconds(start);
        } while (seconds < timeout);
        if (NotifyCompulsorily(0, 1, 0) == 0) {
            mccLastError = 4;
        } else {
            mccSystemCallback = arg2;
            mccLastError = 0;
            SetChannelInfoDirty(1);
            ClearChannelInfo();
            lbl_801FFC18 = 0;
            return mccInitializeCheck(arg1);
        }
    }
    return 0;
}
#pragma pop
void MCCExit(void) {
    extern s32 mccInitialized;
    extern s32 lbl_801FFC10;
    u8 i;
    s32 chID;
    if (mccInitialized == 0) {
        mccLastError = 1;
    } else {
        for (i = 1; i < 0x10; i++) {
            if (IsChannelOpened(chID = i)) {
                MCCClose(chID);
            }
        }
        mccLastError = 0;
    }
    mccInitialized = 0;
    lbl_801FFC10 = 0;
}
extern s32 HIOEnumDevices();
s32 MCCEnumDevices(u32 arg0) {
    if (arg0 == 0) {
        mccLastError = 0xD;
    }
    if (HIOEnumDevices() == 0) {
        mccLastError = 0xD;
    } else {
        mccLastError = 0;
        return 1;
    }
    return 0;
}
u8 MCCGetLastError(void) {
    return mccLastError;
}
s32 MCCGetChannelInfo(s32 arg0, u32 arg1) {
    extern s32 mccInitialized;
    extern s32 LoadChannelInfo(void *);
    u8 buf[16];
    if (mccInitialized == 0) {
        mccLastError = 1;
    } else if (arg0 <= 0 || arg0 >= 0x10) {
        mccLastError = 0xE;
    } else if (arg1 == 0) {
        mccLastError = 0xD;
    } else if (LoadChannelInfo(mccChannels) == 0) {
        mccLastError = 0xB;
    } else {
        memcpy((void *)arg1, (u8 *)mccChannels + arg0 * 0x18, 4);
        mccLastError = 0;
        return 1;
    }
    return 0;
}
s32 MCCGetConnectionStatus(s32 arg0, s32 *arg1) {
    extern s32 mccInitialized;
    extern s32 MCCGetChannelInfo(s32 id, u8 *buf);
    struct { u8 pad[8]; u8 buf[8]; } s;
    if (mccInitialized == 0) {
        mccLastError = 1;
        return 0;
    }
    if (arg0 < 1 || arg0 >= 16) {
        mccLastError = 0xE;
        return 0;
    }
    if (lbl_801FFC18 & 0x1000) {
        mccLastError = 0x15;
        return 0;
    }
    if (arg1 == NULL) {
        mccLastError = 0xD;
    } else if (MCCGetChannelInfo(arg0, s.buf) != 0) {
        *arg1 = s.buf[2];
        mccLastError = 0;
        return 1;
    }
    return 0;
}
extern s32 LoadChannelInfo(void *);
extern s32 NotifyCompulsorily(s32, s32, s32);
extern s32 MCCGetConnectionStatus(s32, s32 *);
extern s32 mccInitialized;
s32 MCCNotify(s32 arg0, s32 arg1) {
    s32 sp1C;
    s32 pad[3];

    if (mccInitialized == 0) {
        mccLastError = 1;
    } else if (arg0 <= 0 || arg0 >= 0x10) {
        mccLastError = 0xE;
    } else if (LoadChannelInfo(mccChannels) == 0) {
        mccLastError = 0xB;
    } else if (MCCGetConnectionStatus(arg0, &sp1C) == 0) {
        mccLastError = 9;
    } else if (sp1C != 3) {
        mccLastError = 0x12;
    } else {
        arg1 |= 0x10000000;
        return NotifyCompulsorily(arg0, arg1, 0xA);
    }
    return 0;
}
s32 MCCSetChannelEventMask(s32 arg0, u16 arg1) {
    s32 ret = -1;
    if (mccInitialized == 0) {
        mccLastError = 1;
    } else if (arg0 <= 0 || arg0 >= 0x10) {
        mccLastError = 0xE;
    } else if (LoadChannelInfo(mccChannels) == 0) {
        mccLastError = 0xB;
    } else if (!IsChannelOpened(arg0)) {
        mccLastError = 0x12;
    } else {
        ret = GetChannelEventMask(arg0);
        SetChannelEventMask(arg0, arg1);
    }
    return ret;
}
s32 MCCOpen(s32 arg0, u8 arg1, void *arg2) {
    u8 firstBlock;

    if (mccInitialized == 0) {
        mccLastError = 1;
        return 0;
    }
    if (arg0 < 1 || arg0 >= 0x10) {
        mccLastError = 0xE;
        return 0;
    }
    if (lbl_801FFC18 & 0x1000) {
        mccLastError = 0x15;
        return 0;
    }
    if (arg1 == 0) {
        mccLastError = 0xF;
        return 0;
    }
    if (arg0 <= 0 || arg0 >= 0x10) {
        mccLastError = 0xE;
    } else if (LoadChannelInfo(mccChannels) == 0) {
        mccLastError = 0xB;
    } else if (GetChannelStatus(arg0) == 0) {
        if (arg1 > SearchFreeBlocks(1, (s8 *)&firstBlock)) {
            mccLastError = 0xC;
        } else {
            SetChannelInfo(arg0, firstBlock, arg1, 2, (MCCCallback)arg2);
            if (FlushChannelInfo((u32 *)mccChannels) == 0) {
                mccLastError = 0xA;
            } else {
                mccLastError = 0;
                return 1;
            }
        }
    } else if (GetChannelStatus(arg0) & 2) {
        mccLastError = 0x11;
    } else if (arg1 != GetChannelLength(arg0)) {
        mccLastError = 0xD;
    } else {
        SetChannelStatus(arg0, 3);
        SetChannelCallback(arg0, (MCCCallback)arg2);
        if (FlushChannelInfo((u32 *)mccChannels) == 0) {
            mccLastError = 0xA;
        } else {
            if (IsEventEnabled(GetChannelEventMask(arg0), 1)) {
                NotifyCompulsorily(arg0, 1, 0xA);
                if (GetChannelCallback(arg0) != NULL) {
                    GetChannelCallback(arg0)(arg0, 1, 0);
                }
            }
            mccLastError = 0;
            return 1;
        }
    }
    return 0;
}
s32 MCCClose(s32 arg0) {
    if (mccInitialized == 0) {
        mccLastError = 1;
        return 0;
    }
    if (arg0 < 1 || arg0 >= 0x10) {
        mccLastError = 0xE;
        return 0;
    }
    if (lbl_801FFC18 & 0x1000) {
        mccLastError = 0x15;
        return 0;
    }
    if (LoadChannelInfo(mccChannels) == 0) {
        mccLastError = 0xB;
    } else if (!IsChannelOpened(arg0)) {
        mccLastError = 0x12;
    } else {
        u8 *status = GetChannelField(&mccChannels[0].unk2, arg0);

        *status &= ~2;
        if (*status == 0) {
            SetChannelInfoP(arg0, 0, 0, 0, NULL);
        }
        if (FlushChannelInfo((u32 *)mccChannels) == 0) {
            mccLastError = 0xA;
        } else {
            if (*status != 0 && IsEventEnabled(GetChannelEventMask(arg0), 2)) {
                NotifyCompulsorily(arg0, 2, 0xA);
                if (GetChannelCallback(arg0) != NULL) {
                    GetChannelCallback(arg0)(arg0, 2, 0);
                }
            }
            mccLastError = 0;
            return 1;
        }
    }
    return 0;
}
s32 MCCCheckAsyncDone(void);
static inline s32 NotifyChannelEvent(s32 chID, s32 event) {
    if (LoadChannelInfo(mccChannels) == 0) {
        mccLastError = 0xB;
    } else if (!IsChannelOpened(chID)) {
        mccLastError = 0x12;
    } else {
        return NotifyCompulsorily(chID, event, 0xA);
    }
    return 0;
}
static inline void FinishAsync(s32 chID, u32 dir) {
    MCCCallback callback;

    lbl_801FFC18 = 0;
    if (dir == 0) {
        if (~GetChannelEventMask(chID) & 0x10) {
            NotifyChannelEvent(chID, 0x10);
        }
        if (~GetChannelEventMask(chID) & 0x40) {
            callback = GetChannelCallback(chID);
            if (callback != NULL) {
                callback(chID, 0x40, 0);
            }
        }
    } else {
        if (~GetChannelEventMask(chID) & 0x20) {
            NotifyChannelEvent(chID, 0x20);
        }
        if (~GetChannelEventMask(chID) & 0x80) {
            callback = GetChannelCallback(chID);
            if (callback != NULL) {
                callback(chID, 0x80, 0);
            }
        }
    }
}
static inline u32 GetChannelFirstBlock(s32 chID) {
    return mccChannels[chID].unk0;
}
static inline u32 GetChannelOffset(s32 chID) {
    return GetChannelFirstBlock(chID) << 13;
}
static inline u32 GetChannelSize(s32 chID) {
    return GetChannelLength(chID) << 13;
}
static inline void SetAsyncStatus(s32 chID, u32 dir) {
    lbl_801FFC18 = 0;
    lbl_801FFC18 &= 0xFFFF0FFF;
    lbl_801FFC18 |= 0x1000;
    lbl_801FFC18 |= (u8)chID;
    lbl_801FFC18 |= dir;
}
#pragma push
#pragma auto_inline on
#pragma inline_depth(4)
#pragma dont_inline off
s32 MCCRead(s32 arg0, s32 off, void *buf, s32 len, s32 mode) {
    if (mccInitialized == 0) {
        mccLastError = 1;
        return 0;
    }
    if (arg0 < 1 || arg0 >= 0x10) {
        mccLastError = 0xE;
        return 0;
    }
    if ((u32)mode > 1) {
        mccLastError = 0xD;
        return 0;
    }
    if ((off & 3) || ((s32)buf & 0x1F) || (len % 32 != 0)) {
        mccLastError = 0xD;
        return 0;
    }
    if (lbl_801FFC18 & 0x1000) {
        mccLastError = 0x15;
        return 0;
    }
    if (LoadChannelInfo(mccChannels) == 0) {
        mccLastError = 0xB;
    } else if (!IsChannelOpened(arg0)) {
        mccLastError = 0x12;
    } else if ((u32)off > GetChannelSize(arg0)) {
        mccLastError = 0x10;
    } else if ((u32)(off + len) > GetChannelSize(arg0)) {
        mccLastError = 0xF;
    } else if (mode == 1) {
        if (MCCCheckAsyncDone() == 0) {
            mccLastError = 0x15;
        } else {
            SetAsyncStatus(arg0, 0);
            if (HIOReadAsync(off + GetChannelOffset(arg0), (s32)buf, len, (s32)MCCRxCallback) == 0) {
                mccLastError = 7;
            } else {
                DCInvalidateRange(buf, len);
                mccLastError = 0;
                return 1;
            }
        }
    } else if (HIORead(off + GetChannelOffset(arg0), (s32)buf, len) == 0) {
        mccLastError = 7;
    } else {
        DCInvalidateRange(buf, len);
        if (IsEventEnabled(GetChannelEventMask(arg0), 0x10)) {
            NotifyChannelEvent(arg0, 0x10);
        }
        if (IsEventEnabled(GetChannelEventMask(arg0), 0x40)) {
            if (GetChannelCallback(arg0) != NULL) {
                GetChannelCallback(arg0)(arg0, 0x40, 0);
            }
        }
        mccLastError = 0;
        return 1;
    }
    return 0;
}
#pragma pop
#pragma push
#pragma auto_inline on
#pragma inline_depth(4)
#pragma dont_inline off
s32 MCCWrite(s32 arg0, u32 arg1, s32 arg2, s32 arg3, u32 arg4) {
    if (mccInitialized == 0) {
        mccLastError = 1;
        return 0;
    }
    if (arg0 < 1 || arg0 >= 0x10) {
        mccLastError = 0xE;
        return 0;
    }
    if (arg4 > 1) {
        mccLastError = 0xD;
        return 0;
    }
    if ((arg1 & 3) || (arg2 & 0x1F) || (arg3 % 32 != 0)) {
        mccLastError = 0xD;
        return 0;
    }
    if (lbl_801FFC18 & 0x1000) {
        mccLastError = 0x15;
        return 0;
    }
    if (LoadChannelInfo(mccChannels) == 0) {
        mccLastError = 0xB;
    } else if (!IsChannelOpened(arg0)) {
        mccLastError = 0x12;
    } else if (mccChannels[arg0].pad3 == 1u) {
        mccLastError = 0x13;
    } else if (arg1 > GetChannelSize(arg0)) {
        mccLastError = 0x10;
    } else if (arg1 + arg3 > GetChannelSize(arg0)) {
        mccLastError = 0xF;
    } else if ((s32)arg4 == 1) {
        if (MCCCheckAsyncDone() == 0) {
            mccLastError = 0x15;
        } else {
            SetAsyncStatus(arg0, 0x100);
            DCFlushRange((void *)arg2, arg3);
            if (HIOWriteAsync(arg1 + GetChannelOffset(arg0), arg2, arg3, (s32)MCCTxCallback) == 0) {
                mccLastError = 8;
            } else {
                mccLastError = 0;
                return 1;
            }
        }
    } else {
        DCFlushRange((void *)arg2, arg3);
        if (HIOWrite(arg1 + GetChannelOffset(arg0), (void *)arg2, arg3) == 0) {
            mccLastError = 8;
        } else {
            if (IsEventEnabled(GetChannelEventMask(arg0), 0x20)) {
                NotifyChannelEvent(arg0, 0x20);
            }
            if (IsEventEnabled(GetChannelEventMask(arg0), 0x80)) {
                if (GetChannelCallback(arg0) != NULL) {
                    GetChannelCallback(arg0)(arg0, 0x80, 0);
                }
            }
            mccLastError = 0;
            return 1;
        }
    }
    return 0;
}
#pragma auto_inline on
#pragma inline_depth(4)
#pragma dont_inline off
s32 MCCCheckAsyncDone(void) {
    u32 st;

    if (mccInitialized == 0) {
        mccLastError = 1;
        return 0;
    }
    st = lbl_801FFC18 & 0xF000;
    if (st == 0x1000) {
        return 0;
    }
    if (st != 0 && st == 0x2000) {
        FinishAsync(lbl_801FFC18 & 0xFF, lbl_801FFC18 & 0xF00);
    }
    return 1;
}
extern s32 MCCRead(s32, s32, void *, s32, s32);
void fioPacketReceiveDone(void);
#pragma push
#pragma auto_inline on
#pragma inline_depth(2)
#pragma dont_inline on
#pragma pop
#pragma push
#pragma auto_inline on
#pragma inline_depth(2)
#pragma dont_inline on
#pragma pop