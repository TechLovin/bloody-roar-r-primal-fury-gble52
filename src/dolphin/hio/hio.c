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
extern Slot801D1120 lbl_801D1120[];
extern s32 MCCClose();
extern s32 MCCOpen(s32, s32, void *);
void callbackEventStream(s32, u32);
extern u8 lbl_801FFC08;
extern s32 lbl_801FFC0C;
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
    extern s32 lbl_801FEFA0;
    extern s32 lbl_801FFBF0;
    lbl_801FEFA0 = -1;
    lbl_801FFBF0 = 0;
    if (arg0 < 2) {
        EXISetExiCallback(arg0, 0);
    }
}
void ExiHandler(void) {
    extern M2C_UNK (*lbl_801FFBF4)();
    if (((M2C_UNK (*)()) lbl_801FFBF4) != NULL) {
        lbl_801FFBF4();
    }
}
extern volatile u32 __PIRegs[] : 0xCC003000;
void DbgHandler(u32 unused, void *arg1) {
    extern void (*lbl_801FFBF4)(void);
    u8 ctx[0x2C8];
    void OSClearContext(void *);
    void OSSetCurrentContext(void *);
    __PIRegs[0] = 0x1000;
    if (lbl_801FFBF4 != 0) {
        OSClearContext(ctx);
        OSSetCurrentContext(ctx);
        lbl_801FFBF4();
        OSClearContext(ctx);
        OSSetCurrentContext(arg1);
    }
}
void TxHandler(void) {
    M2C_UNK EXIDeselect(s32);
    M2C_UNK EXIUnlock(s32);
    extern s32 lbl_801FEFA0;
    extern M2C_UNK (*lbl_801FFBF8)();
    EXIDeselect(lbl_801FEFA0);
    EXIUnlock(lbl_801FEFA0);
    if (((M2C_UNK (*)()) lbl_801FFBF8) != NULL) {
        lbl_801FFBF8();
    }
}
void RxHandler(void) {
    M2C_UNK EXIDeselect(s32);
    M2C_UNK EXIUnlock(s32);
    extern s32 lbl_801FEFA0;
    extern M2C_UNK (*lbl_801FFBFC)();
    EXIDeselect(lbl_801FEFA0);
    EXIUnlock(lbl_801FEFA0);
    if (((M2C_UNK (*)()) lbl_801FFBFC) != NULL) {
        lbl_801FFBFC();
    }
}
s32 HIOEnumDevices(s32 (*arg0)(s32)) {
    extern s32 lbl_801FEFA0;
    extern s32 lbl_801FFBF0;
    s32 buf;
    s32 i;
    if (lbl_801FEFA0 != -1 || arg0 == 0) {
        return 0;
    }
    lbl_801FFBF0 = 0;
    for (i = 0; i <= 2; i++) {
        if (i < 2) {
            while (EXIProbeEx(i) == 0) {
            }
        }
        if (EXIGetID(i, lbl_801FFBF0, &buf) != 0 && buf == 0x1010000 && arg0(i) == 0) {
            return 1;
        }
    }
    return 1;
}
s32 HIOInit(s32 arg0, u32 arg1) {
    extern s32 lbl_801FEFA0;
    extern u32 lbl_801FFBF0;
    extern u32 lbl_801FFBF4;
    extern s32 lbl_801FFBF8;
    extern s32 lbl_801FFBFC;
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
        lbl_801FEFA0 = -1;
        lbl_801FFBF0 = 0;
        return 0;
    }
    if (lbl_801FEFA0 != -1) {
        return 1;
    }
    lbl_801FEFA0 = arg0;
    lbl_801FFBF4 = arg1;
    lbl_801FFBF8 = 0;
    lbl_801FFBFC = 0;
    if (arg0 < 2 && lbl_801FFBF0 == 0) {
        while (EXIProbeEx(lbl_801FEFA0) == 0) {
        }
        if (EXIAttach(lbl_801FEFA0, (u32)ExtHandler) == 0) {
            lbl_801FEFA0 = -1;
            lbl_801FFBF0 = 0;
            return 0;
        }
    }
    if (EXILock(lbl_801FEFA0, lbl_801FFBF0, 0) == 0) {
        EXIDetach(lbl_801FEFA0);
        lbl_801FEFA0 = -1;
        lbl_801FFBF0 = 0;
        return 0;
    }
    if (EXISelect(lbl_801FEFA0, lbl_801FFBF0, 0) == 0) {
        EXIUnlock(lbl_801FEFA0);
        EXIDetach(lbl_801FEFA0);
        lbl_801FEFA0 = -1;
        lbl_801FFBF0 = 0;
        return 0;
    }
    sp14 = 0;
    err = !EXIImm(lbl_801FEFA0, &sp14, 2, 1, 0);
    err |= !EXISync(lbl_801FEFA0);
    err |= !EXIImm(lbl_801FEFA0, &sp10, 4, 0, 0);
    err |= !EXISync(lbl_801FEFA0);
    err |= !EXIDeselect(lbl_801FEFA0);
    EXIUnlock(lbl_801FEFA0);
    if (err || sp10 + 0xFEFF0000 != 0) {
        if (arg0 < 2 && lbl_801FFBF0 == 0) {
            EXIDetach(lbl_801FEFA0);
        }
        EXIUnlock(lbl_801FEFA0);
        lbl_801FEFA0 = -1;
        lbl_801FFBF0 = 0;
        return 0;
    }
    if (lbl_801FFBF4 != 0) {
        if (arg0 < 2) {
            if (lbl_801FFBF0 == 0) {
                EXISetExiCallback(lbl_801FEFA0, (u32)ExiHandler);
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
    extern s32 lbl_801FEFA0;
    extern s32 lbl_801FFBF0;
    s32 cmd;
    s32 err;
    s32 EXIDeselect(s32);
    s32 EXIImm(s32, s32 *, s32, s32, s32);
    s32 EXISelect(s32, s32, s32);
    s32 EXISync(s32);
    void EXIUnlock(s32);
    if (lbl_801FEFA0 == -1 || __OSGetDIConfig() == 0xFF) {
        return 0;
    }
    if (!EXILock(lbl_801FEFA0, lbl_801FFBF0, 0)) {
        return 0;
    }
    if (!EXISelect(lbl_801FEFA0, lbl_801FFBF0, 4)) {
        EXIUnlock(lbl_801FEFA0);
        return 0;
    }
    cmd = 0x60000000;
    err = !EXIImm(lbl_801FEFA0, &cmd, 2, 1, 0);
    err |= !EXISync(lbl_801FEFA0);
    err |= !EXIImm(lbl_801FEFA0, arg0, 4, 0, 0);
    err |= !EXISync(lbl_801FEFA0);
    err |= !EXIDeselect(lbl_801FEFA0);
    EXIUnlock(lbl_801FEFA0);
    return !err;
}
s32 HIOWriteMailbox(u32 arg0) {
    extern s32 lbl_801FEFA0;
    extern s32 lbl_801FFBF0;
    s32 cmd;
    s32 err;
    s32 EXIDeselect(s32);
    s32 EXIImm(s32, s32 *, s32, s32, s32);
    s32 EXISelect(s32, s32, s32);
    s32 EXISync(s32);
    void EXIUnlock(s32);
    if (lbl_801FEFA0 == -1 || __OSGetDIConfig() == 0xFF) {
        return 0;
    }
    if (!EXILock(lbl_801FEFA0, lbl_801FFBF0, 0)) {
        return 0;
    }
    if (!EXISelect(lbl_801FEFA0, lbl_801FFBF0, 4)) {
        EXIUnlock(lbl_801FEFA0);
        return 0;
    }
    cmd = (arg0 & 0x1FFFFFFF) | 0xC0000000;
    err = !EXIImm(lbl_801FEFA0, &cmd, 4, 1, 0);
    err |= !EXISync(lbl_801FEFA0);
    err |= !EXIDeselect(lbl_801FEFA0);
    EXIUnlock(lbl_801FEFA0);
    return !err;
}
s32 HIORead(u32 arg0, s32 arg1, s32 arg2) {
    extern s32 lbl_801FEFA0;
    extern s32 lbl_801FFBF0;
    s32 cmd;
    s32 err;
    s32 EXIDeselect(s32);
    s32 EXIDma(s32, s32, s32, s32, s32);
    s32 EXIImm(s32, s32 *, s32, s32, s32);
    s32 EXISelect(s32, s32, s32);
    s32 EXISync(s32);
    void EXIUnlock(s32);
    if (lbl_801FEFA0 == -1 || __OSGetDIConfig() == 0xFF) {
        return 0;
    }
    if (!EXILock(lbl_801FEFA0, lbl_801FFBF0, 0)) {
        return 0;
    }
    if (!EXISelect(lbl_801FEFA0, lbl_801FFBF0, 4)) {
        EXIUnlock(lbl_801FEFA0);
        return 0;
    }
    cmd = ((arg0 << 8) & 0x01FFFC00) | 0x20000000;
    err = 0;
    err |= !EXIImm(lbl_801FEFA0, &cmd, 4, 1, 0);
    err |= !EXISync(lbl_801FEFA0);
    err |= !EXIDma(lbl_801FEFA0, arg1, arg2, 0, 0);
    err |= !EXISync(lbl_801FEFA0);
    err |= !EXIDeselect(lbl_801FEFA0);
    EXIUnlock(lbl_801FEFA0);
    return !err;
}
#pragma push
#pragma auto_inline on
#pragma inline_depth(2)
#pragma dont_inline on
s32 HIOWrite(s32 arg0, void *arg1, s32 arg2) {
    extern s32 lbl_801FEFA0;
    extern s32 lbl_801FFBF0;
    s32 cmd;
    s32 err;
    s32 EXIDeselect(s32);
    s32 EXIImm(s32, s32 *, s32, s32, s32);
    s32 EXIDma(s32, void *, s32, s32, s32);
    s32 EXISelect(s32, s32, s32);
    s32 EXISync(s32);
    void EXIUnlock(s32);
    if (lbl_801FEFA0 == -1 || __OSGetDIConfig() == 0xFF) {
        return 0;
    }
    if (!EXILock(lbl_801FEFA0, lbl_801FFBF0, 0)) {
        return 0;
    }
    if (!EXISelect(lbl_801FEFA0, lbl_801FFBF0, 4)) {
        EXIUnlock(lbl_801FEFA0);
        return 0;
    }
    cmd = ((arg0 << 8) & 0x01FFFC00) | 0xA0000000;
    err = !EXIImm(lbl_801FEFA0, &cmd, 4, 1, 0);
    err |= !EXISync(lbl_801FEFA0);
    err |= !EXIDma(lbl_801FEFA0, arg1, arg2, 1, 0);
    err |= !EXISync(lbl_801FEFA0);
    err |= !EXIDeselect(lbl_801FEFA0);
    EXIUnlock(lbl_801FEFA0);
    return !err;
}
#pragma pop
s32 HIOReadAsync(u32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 lbl_801FEFA0;
    extern s32 lbl_801FFBF0;
    extern s32 lbl_801FFBFC;
    extern void RxHandler();
    s32 cmd;
    s32 err;
    s32 EXIDma(s32, s32, s32, s32, void *);
    s32 EXIImm(s32, s32 *, s32, s32, s32);
    s32 EXISelect(s32, s32, s32);
    s32 EXISync(s32);
    void EXIUnlock(s32);
    if (lbl_801FEFA0 == -1 || __OSGetDIConfig() == 0xFF) {
        return 0;
    }
    lbl_801FFBFC = arg3;
    if (!EXILock(lbl_801FEFA0, lbl_801FFBF0, 0)) {
        return 0;
    }
    if (!EXISelect(lbl_801FEFA0, lbl_801FFBF0, 4)) {
        EXIUnlock(lbl_801FEFA0);
        return 0;
    }
    cmd = ((arg0 << 8) & 0x01FFFC00) | 0x20000000;
    err = !EXIImm(lbl_801FEFA0, &cmd, 4, 1, 0);
    err |= !EXISync(lbl_801FEFA0);
    err |= !EXIDma(lbl_801FEFA0, arg1, arg2, 0, RxHandler);
    return !err;
}
#pragma push
#pragma auto_inline on
#pragma inline_depth(2)
#pragma dont_inline on
s32 HIOWriteAsync(u32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 lbl_801FEFA0;
    extern s32 lbl_801FFBF0;
    extern s32 lbl_801FFBF8;
    extern void TxHandler();
    s32 cmd;
    s32 err;
    s32 EXIDma(s32, s32, s32, s32, void *);
    s32 EXIImm(s32, s32 *, s32, s32, s32);
    s32 EXISelect(s32, s32, s32);
    s32 EXISync(s32);
    void EXIUnlock(s32);
    if (lbl_801FEFA0 == -1 || __OSGetDIConfig() == 0xFF) {
        return 0;
    }
    lbl_801FFBF8 = arg3;
    if (!EXILock(lbl_801FEFA0, lbl_801FFBF0, 0)) {
        return 0;
    }
    if (!EXISelect(lbl_801FEFA0, lbl_801FFBF0, 4)) {
        EXIUnlock(lbl_801FEFA0);
        return 0;
    }
    cmd = ((arg0 << 8) & 0x01FFFC00) | 0xA0000000;
    err = !EXIImm(lbl_801FEFA0, &cmd, 4, 1, 0);
    err |= !EXISync(lbl_801FEFA0);
    err |= !EXIDma(lbl_801FEFA0, arg1, arg2, 1, TxHandler);
    return !err;
}
#pragma pop
s32 HIOReadStatus(s32 *arg0) {
    extern s32 lbl_801FEFA0;
    extern s32 lbl_801FFBF0;
    s32 cmd;
    s32 err;
    s32 EXIDeselect(s32);
    s32 EXIImm(s32, s32 *, s32, s32, s32);
    s32 EXISelect(s32, s32, s32);
    s32 EXISync(s32);
    void EXIUnlock(s32);
    if (lbl_801FEFA0 == -1 || __OSGetDIConfig() == 0xFF) {
        return 0;
    }
    if (!EXILock(lbl_801FEFA0, lbl_801FFBF0, 0)) {
        return 0;
    }
    if (!EXISelect(lbl_801FEFA0, lbl_801FFBF0, 4)) {
        EXIUnlock(lbl_801FEFA0);
        return 0;
    }
    cmd = 0x40000000;
    err = !EXIImm(lbl_801FEFA0, &cmd, 2, 1, 0);
    err |= !EXISync(lbl_801FEFA0);
    err |= !EXIImm(lbl_801FEFA0, arg0, 4, 0, 0);
    err |= !EXISync(lbl_801FEFA0);
    err |= !EXIDeselect(lbl_801FEFA0);
    EXIUnlock(lbl_801FEFA0);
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
extern s32 lbl_801FFC0C;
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