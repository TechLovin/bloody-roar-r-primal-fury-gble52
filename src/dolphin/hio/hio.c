/* dolphin/hio/hio.c: 0x801125C4-0x801132A4. Dolphin SDK; file and function names from the SDK source in doldecomp/melee, whose compiled code matches (docs/library_functions.tsv). */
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
typedef struct Slot801D1120 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 pad3;
    s32 pad4;
    s32 pad8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Slot801D1120;
extern Slot801D1120 mccChannels[];
extern s32 MCCClose();
extern s32 MCCOpen(s32, s32, void *);
void callbackEventStream(s32, u32);
extern u8 mccLastError;
extern s32 mccInitialized;
extern u16 lbl_801FFC18;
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
void ExtHandler(s32 arg0) {
    extern s32 hioChannel;
    extern s32 hioDevice;
    hioChannel = -1;
    hioDevice = 0;
    if (arg0 < 2) {
        EXISetExiCallback(arg0, 0);
    }
}
void ExiHandler(void) {
    extern M2C_UNK (*hioExiCallback)();
    if (((M2C_UNK (*)()) hioExiCallback) != NULL) {
        hioExiCallback();
    }
}
extern volatile u32 __PIRegs[] : 0xCC003000;
void DbgHandler(u32 unused, void *arg1) {
    extern void (*hioExiCallback)(void);
    u8 ctx[0x2C8];
    void OSClearContext(void *);
    void OSSetCurrentContext(void *);
    __PIRegs[0] = 0x1000;
    if (hioExiCallback != 0) {
        OSClearContext(ctx);
        OSSetCurrentContext(ctx);
        hioExiCallback();
        OSClearContext(ctx);
        OSSetCurrentContext(arg1);
    }
}
void TxHandler(void) {
    M2C_UNK EXIDeselect(s32);
    M2C_UNK EXIUnlock(s32);
    extern s32 hioChannel;
    extern M2C_UNK (*hioTxCallback)();
    EXIDeselect(hioChannel);
    EXIUnlock(hioChannel);
    if (((M2C_UNK (*)()) hioTxCallback) != NULL) {
        hioTxCallback();
    }
}
void RxHandler(void) {
    M2C_UNK EXIDeselect(s32);
    M2C_UNK EXIUnlock(s32);
    extern s32 hioChannel;
    extern M2C_UNK (*hioRxCallback)();
    EXIDeselect(hioChannel);
    EXIUnlock(hioChannel);
    if (((M2C_UNK (*)()) hioRxCallback) != NULL) {
        hioRxCallback();
    }
}
s32 HIOEnumDevices(s32 (*arg0)(s32)) {
    extern s32 hioChannel;
    extern s32 hioDevice;
    s32 buf;
    s32 i;
    if (hioChannel != -1 || arg0 == 0) {
        return 0;
    }
    hioDevice = 0;
    for (i = 0; i <= 2; i++) {
        if (i < 2) {
            while (EXIProbeEx(i) == 0) {
            }
        }
        if (EXIGetID(i, hioDevice, &buf) != 0 && buf == 0x1010000 && arg0(i) == 0) {
            return 1;
        }
    }
    return 1;
}
s32 HIOInit(s32 arg0, u32 arg1) {
    extern s32 hioChannel;
    extern u32 hioDevice;
    extern u32 hioExiCallback;
    extern s32 hioTxCallback;
    extern s32 hioRxCallback;
    extern s32 EXIAttach(s32, u32);
    extern void EXIDetach(s32);
    extern void ExtHandler(void);
    extern void ExiHandler(void);
    extern void DbgHandler(void);
    extern void __OSSetInterruptHandler(s32, void *);
    extern void __OSUnmaskInterrupts(u32);
    s32 EXIImm(s32, s32 *, s32, s32, s32);
    s32 sp14;
    s32 sp10;
    s32 err;
    if (__OSGetDIConfig() == 0xFF) {
        hioChannel = -1;
        hioDevice = 0;
        return 0;
    }
    if (hioChannel != -1) {
        return 1;
    }
    hioChannel = arg0;
    hioExiCallback = arg1;
    hioTxCallback = 0;
    hioRxCallback = 0;
    if (arg0 < 2 && hioDevice == 0) {
        while (EXIProbeEx(hioChannel) == 0) {
        }
        if (EXIAttach(hioChannel, (u32)ExtHandler) == 0) {
            hioChannel = -1;
            hioDevice = 0;
            return 0;
        }
    }
    if (EXILock(hioChannel, hioDevice, 0) == 0) {
        EXIDetach(hioChannel);
        hioChannel = -1;
        hioDevice = 0;
        return 0;
    }
    if (EXISelect(hioChannel, hioDevice, 0) == 0) {
        EXIUnlock(hioChannel);
        EXIDetach(hioChannel);
        hioChannel = -1;
        hioDevice = 0;
        return 0;
    }
    sp14 = 0;
    err = !EXIImm(hioChannel, &sp14, 2, 1, 0);
    err |= !EXISync(hioChannel);
    err |= !EXIImm(hioChannel, &sp10, 4, 0, 0);
    err |= !EXISync(hioChannel);
    err |= !EXIDeselect(hioChannel);
    EXIUnlock(hioChannel);
    if (err || sp10 + 0xFEFF0000 != 0) {
        if (arg0 < 2 && hioDevice == 0) {
            EXIDetach(hioChannel);
        }
        EXIUnlock(hioChannel);
        hioChannel = -1;
        hioDevice = 0;
        return 0;
    }
    if (hioExiCallback != 0) {
        if (arg0 < 2) {
            if (hioDevice == 0) {
                EXISetExiCallback(hioChannel, (u32)ExiHandler);
            } else {
                EXISetExiCallback(2, (u32)ExiHandler);
            }
        } else {
            __OSSetInterruptHandler(0x19, DbgHandler);
            __OSUnmaskInterrupts(0x40);
        }
    }
    return 1;
}
s32 HIOReadMailbox(s32 *arg0) {
    extern s32 hioChannel;
    extern s32 hioDevice;
    s32 cmd;
    s32 err;
    s32 EXIDeselect(s32);
    s32 EXIImm(s32, s32 *, s32, s32, s32);
    s32 EXISelect(s32, s32, s32);
    s32 EXISync(s32);
    void EXIUnlock(s32);
    if (hioChannel == -1 || __OSGetDIConfig() == 0xFF) {
        return 0;
    }
    if (!EXILock(hioChannel, hioDevice, 0)) {
        return 0;
    }
    if (!EXISelect(hioChannel, hioDevice, 4)) {
        EXIUnlock(hioChannel);
        return 0;
    }
    cmd = 0x60000000;
    err = !EXIImm(hioChannel, &cmd, 2, 1, 0);
    err |= !EXISync(hioChannel);
    err |= !EXIImm(hioChannel, arg0, 4, 0, 0);
    err |= !EXISync(hioChannel);
    err |= !EXIDeselect(hioChannel);
    EXIUnlock(hioChannel);
    return !err;
}
s32 HIOWriteMailbox(u32 arg0) {
    extern s32 hioChannel;
    extern s32 hioDevice;
    s32 cmd;
    s32 err;
    s32 EXIDeselect(s32);
    s32 EXIImm(s32, s32 *, s32, s32, s32);
    s32 EXISelect(s32, s32, s32);
    s32 EXISync(s32);
    void EXIUnlock(s32);
    if (hioChannel == -1 || __OSGetDIConfig() == 0xFF) {
        return 0;
    }
    if (!EXILock(hioChannel, hioDevice, 0)) {
        return 0;
    }
    if (!EXISelect(hioChannel, hioDevice, 4)) {
        EXIUnlock(hioChannel);
        return 0;
    }
    cmd = (arg0 & 0x1FFFFFFF) | 0xC0000000;
    err = !EXIImm(hioChannel, &cmd, 4, 1, 0);
    err |= !EXISync(hioChannel);
    err |= !EXIDeselect(hioChannel);
    EXIUnlock(hioChannel);
    return !err;
}
s32 HIORead(u32 arg0, s32 arg1, s32 arg2) {
    extern s32 hioChannel;
    extern s32 hioDevice;
    s32 cmd;
    s32 err;
    s32 EXIDeselect(s32);
    s32 EXIDma(s32, s32, s32, s32, s32);
    s32 EXIImm(s32, s32 *, s32, s32, s32);
    s32 EXISelect(s32, s32, s32);
    s32 EXISync(s32);
    void EXIUnlock(s32);
    if (hioChannel == -1 || __OSGetDIConfig() == 0xFF) {
        return 0;
    }
    if (!EXILock(hioChannel, hioDevice, 0)) {
        return 0;
    }
    if (!EXISelect(hioChannel, hioDevice, 4)) {
        EXIUnlock(hioChannel);
        return 0;
    }
    cmd = ((arg0 << 8) & 0x01FFFC00) | 0x20000000;
    err = 0;
    err |= !EXIImm(hioChannel, &cmd, 4, 1, 0);
    err |= !EXISync(hioChannel);
    err |= !EXIDma(hioChannel, arg1, arg2, 0, 0);
    err |= !EXISync(hioChannel);
    err |= !EXIDeselect(hioChannel);
    EXIUnlock(hioChannel);
    return !err;
}
#pragma push
#pragma auto_inline on
#pragma inline_depth(2)
#pragma dont_inline on
s32 HIOWrite(s32 arg0, void *arg1, s32 arg2) {
    extern s32 hioChannel;
    extern s32 hioDevice;
    s32 cmd;
    s32 err;
    s32 EXIDeselect(s32);
    s32 EXIImm(s32, s32 *, s32, s32, s32);
    s32 EXIDma(s32, void *, s32, s32, s32);
    s32 EXISelect(s32, s32, s32);
    s32 EXISync(s32);
    void EXIUnlock(s32);
    if (hioChannel == -1 || __OSGetDIConfig() == 0xFF) {
        return 0;
    }
    if (!EXILock(hioChannel, hioDevice, 0)) {
        return 0;
    }
    if (!EXISelect(hioChannel, hioDevice, 4)) {
        EXIUnlock(hioChannel);
        return 0;
    }
    cmd = ((arg0 << 8) & 0x01FFFC00) | 0xA0000000;
    err = !EXIImm(hioChannel, &cmd, 4, 1, 0);
    err |= !EXISync(hioChannel);
    err |= !EXIDma(hioChannel, arg1, arg2, 1, 0);
    err |= !EXISync(hioChannel);
    err |= !EXIDeselect(hioChannel);
    EXIUnlock(hioChannel);
    return !err;
}
#pragma pop
s32 HIOReadAsync(u32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 hioChannel;
    extern s32 hioDevice;
    extern s32 hioRxCallback;
    extern void RxHandler();
    s32 cmd;
    s32 err;
    s32 EXIDma(s32, s32, s32, s32, void *);
    s32 EXIImm(s32, s32 *, s32, s32, s32);
    s32 EXISelect(s32, s32, s32);
    s32 EXISync(s32);
    void EXIUnlock(s32);
    if (hioChannel == -1 || __OSGetDIConfig() == 0xFF) {
        return 0;
    }
    hioRxCallback = arg3;
    if (!EXILock(hioChannel, hioDevice, 0)) {
        return 0;
    }
    if (!EXISelect(hioChannel, hioDevice, 4)) {
        EXIUnlock(hioChannel);
        return 0;
    }
    cmd = ((arg0 << 8) & 0x01FFFC00) | 0x20000000;
    err = !EXIImm(hioChannel, &cmd, 4, 1, 0);
    err |= !EXISync(hioChannel);
    err |= !EXIDma(hioChannel, arg1, arg2, 0, RxHandler);
    return !err;
}
#pragma push
#pragma auto_inline on
#pragma inline_depth(2)
#pragma dont_inline on
s32 HIOWriteAsync(u32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 hioChannel;
    extern s32 hioDevice;
    extern s32 hioTxCallback;
    extern void TxHandler();
    s32 cmd;
    s32 err;
    s32 EXIDma(s32, s32, s32, s32, void *);
    s32 EXIImm(s32, s32 *, s32, s32, s32);
    s32 EXISelect(s32, s32, s32);
    s32 EXISync(s32);
    void EXIUnlock(s32);
    if (hioChannel == -1 || __OSGetDIConfig() == 0xFF) {
        return 0;
    }
    hioTxCallback = arg3;
    if (!EXILock(hioChannel, hioDevice, 0)) {
        return 0;
    }
    if (!EXISelect(hioChannel, hioDevice, 4)) {
        EXIUnlock(hioChannel);
        return 0;
    }
    cmd = ((arg0 << 8) & 0x01FFFC00) | 0xA0000000;
    err = !EXIImm(hioChannel, &cmd, 4, 1, 0);
    err |= !EXISync(hioChannel);
    err |= !EXIDma(hioChannel, arg1, arg2, 1, TxHandler);
    return !err;
}
#pragma pop
s32 HIOReadStatus(s32 *arg0) {
    extern s32 hioChannel;
    extern s32 hioDevice;
    s32 cmd;
    s32 err;
    s32 EXIDeselect(s32);
    s32 EXIImm(s32, s32 *, s32, s32, s32);
    s32 EXISelect(s32, s32, s32);
    s32 EXISync(s32);
    void EXIUnlock(s32);
    if (hioChannel == -1 || __OSGetDIConfig() == 0xFF) {
        return 0;
    }
    if (!EXILock(hioChannel, hioDevice, 0)) {
        return 0;
    }
    if (!EXISelect(hioChannel, hioDevice, 4)) {
        EXIUnlock(hioChannel);
        return 0;
    }
    cmd = 0x40000000;
    err = !EXIImm(hioChannel, &cmd, 2, 1, 0);
    err |= !EXISync(hioChannel);
    err |= !EXIImm(hioChannel, arg0, 4, 0, 0);
    err |= !EXISync(hioChannel);
    err |= !EXIDeselect(hioChannel);
    EXIUnlock(hioChannel);
    return !err;
}
extern s32 MCCOpen(s32, s32, void *);
extern void *memset(void *, int, unsigned long);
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
extern s32 HIOEnumDevices();
extern s32 LoadChannelInfo(void *);
extern s32 NotifyCompulsorily(s32, s32, s32);
extern s32 MCCGetConnectionStatus(s32, s32 *);
extern s32 mccInitialized;
s32 MCCCheckAsyncDone(void);
#pragma push
#pragma auto_inline on
#pragma inline_depth(2)
#pragma dont_inline on
#pragma pop
#pragma push
#pragma auto_inline on
#pragma inline_depth(2)
#pragma dont_inline off
#pragma pop
#pragma push
#pragma auto_inline on
#pragma inline_depth(2)
#pragma dont_inline on
#pragma pop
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