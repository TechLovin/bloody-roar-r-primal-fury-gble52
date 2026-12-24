/* dolphin/mcc/fio.c: 0x80115734-0x80116B30. Dolphin SDK; file and function names from the SDK source in doldecomp/melee, whose compiled code matches (docs/library_functions.tsv). */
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
extern volatile u32 __PIRegs[] : 0xCC003000;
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
void fioMccChannelEvent(s32 arg0, s32 arg1, u32 arg2) {
    extern s32 lbl_801FEFB4;
    extern s32 lbl_801FFC24;
    extern s32 lbl_801FFC28;
    extern s32 lbl_801FFC30;
    extern s32 lbl_801FFC3C;
    switch (arg1) {
    case 1:
        lbl_801FFC24 = arg0;
        break;
    case 2:
        lbl_801FFC24 = 0;
        break;
    case 0x100:
        switch (arg2 & 0xF00000) {
        case 0x200000:
            if ((arg2 & 0xFFFF) == 0x120) {
                lbl_801FFC28 = 1;
            }
            break;
        case 0xF00000:
            lbl_801FEFB4 = 1;
            if (lbl_801FFC3C != 0) {
                lbl_801FFC3C = 2;
            }
            break;
        }
        break;
    case 0x10:
        lbl_801FFC30 = 0x10;
        break;
    case 0x20:
        lbl_801FFC30 = 0x20;
        break;
    }
}
static inline void fioResetState(s32 channel, u8 blocks) {
    extern u8 lbl_801FEFB0;
    extern u8 lbl_801FEFB1;
    extern volatile s32 lbl_801FEFB4;
    extern s32 lbl_801FFC20;
    extern s32 lbl_801FFC24;
    extern s32 lbl_801FFC28;
    extern volatile s32 lbl_801FFC2C;
    extern u8 lbl_801FFC34;
    extern s32 lbl_801FFC38;
    extern s32 lbl_801FFC3C;
    extern s32 lbl_801FFC40;
    lbl_801FEFB4 = 1;
    lbl_801FFC24 = channel;
    lbl_801FFC20 = channel;
    lbl_801FEFB1 = blocks;
    lbl_801FEFB0 = blocks;
    lbl_801FFC28 = 0;
    lbl_801FFC2C = 0;
    lbl_801FFC34 = 0;
    lbl_801FFC3C = 0;
    lbl_801FFC40 = 0;
    lbl_801FFC38 = 0;
}
s32 FIOInit(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 MCCInit(s32, s32, s32);
    extern void fioMccChannelEvent(void);
    extern u8 lbl_801FEFB0;
    extern u8 lbl_801FEFB1;
    extern s32 lbl_801FEFB4;
    extern s32 lbl_801FFC20;
    extern s32 lbl_801FFC24;
    extern s32 lbl_801FFC28;
    extern s32 lbl_801FFC2C;
    extern u8 lbl_801FFC34;
    extern s32 lbl_801FFC38;
    extern s32 lbl_801FFC3C;
    extern s32 lbl_801FFC40;
    if (MCCInit(arg0, 0xA, 0) == 0) {
        lbl_801FFC34 = 0x87;
    } else if (MCCOpen(arg1, arg2, fioMccChannelEvent) == 0) {
        lbl_801FFC34 = 0x87;
    } else {
        lbl_801FFC24 = arg1;
        lbl_801FEFB4 = 1;
        lbl_801FFC20 = arg1;
        lbl_801FEFB1 = arg2;
        lbl_801FEFB0 = arg2;
        lbl_801FFC28 = 0;
        lbl_801FFC2C = 0;
        lbl_801FFC34 = 0;
        lbl_801FFC3C = 0;
        lbl_801FFC40 = 0;
        lbl_801FFC38 = 0;
        return 1;
    }
    return 0;
}
void FIOExit(void) {
    extern u8 lbl_801FEFB0;
    extern u8 lbl_801FEFB1;
    extern volatile s32 lbl_801FEFB4;
    extern s32 lbl_801FFC20;
    extern s32 lbl_801FFC24;
    extern s32 lbl_801FFC28;
    extern volatile s32 lbl_801FFC2C;
    extern u8 lbl_801FFC34;
    extern s32 lbl_801FFC38;
    extern s32 lbl_801FFC3C;
    extern s32 lbl_801FFC40;
    if (MCCClose(lbl_801FFC24) == 0) {
        lbl_801FFC34 = 0x87;
        return;
    }
    lbl_801FEFB4 = 1;
    lbl_801FFC24 = 0;
    lbl_801FFC20 = 0;
    lbl_801FEFB1 = 1;
    lbl_801FEFB0 = 1;
    lbl_801FFC28 = 0;
    lbl_801FFC2C = 0;
    lbl_801FFC34 = 0;
    lbl_801FFC3C = 0;
    lbl_801FFC40 = 0;
    lbl_801FFC38 = 0;
}
s32 FIOQuery(void) {
    extern s32 OSGetTick();
    extern void OSReport(const char *, ...);
    extern s32 MCCNotify(s32);
    extern char lbl_801A1560[];
    extern s32 lbl_801FFC24;
    extern s32 lbl_801FFC28;
    extern u8 lbl_801FFC34;
    s32 start;
    s32 ok;
    u32 hz;
    u32 t;

    if (lbl_801FFC24 != 0) {
        lbl_801FFC28 = 0;
        if (MCCNotify(0x100120) == 0) {
            lbl_801FFC34 = 0x87;
        } else {
            start = OSGetTick();
            while (hz = *(u32 *)0x800000F8 >> 2U, lbl_801FFC28 != 1) {
                t = OSGetTick() - start;
                if (t & 0x80000000) {
                    t = (0x80000000 - start) + OSGetTick();
                }
                if (t / hz >= 10U) {
                    OSReport(lbl_801A1560);
                    ok = 0;
                    goto done;
                }
            }
            ok = 1;
done:
            if (ok == 0) {
                lbl_801FFC34 = 0x88;
            } else {
                lbl_801FFC34 = 0;
                return 1;
            }
        }
    }
    start = OSGetTick();
    hz = *(u32 *)0x800000F8 >> 2U;
    do {
    } while ((OSGetTick() - start) / hz < 5U);
    return 0;
}
s32 FIOFopen(char *arg0, u32 arg1) {
    extern u8 lbl_801FFC34;
    extern s32 lbl_801FFC3C;
    extern s32 fioPacketSendPacket();
    extern u32 *fioPacketMakeHeader(s32, s32, s32);
    extern u32 *fioPacketReceiveResult(s32, s32);
    u32 *p;
    u32 *buf;
    if (arg0 == 0) {
        lbl_801FFC34 = 0xB0;
    } else if (arg1 & ~0xE03) {
        lbl_801FFC34 = 0xB0;
    } else if (lbl_801FFC3C != 0) {
        lbl_801FFC34 = 0xA1;
    } else {
        buf = fioPacketMakeHeader(0, strlen(arg0) + 5, 0);
        *buf = arg1;
        memcpy(buf + 1, arg0, strlen(arg0) + 1);
        if (fioPacketSendPacket(1, 0) != 0) {
            p = fioPacketReceiveResult(1, 1);
            if (p != 0) {
                if (*p != 0) {
                    lbl_801FFC34 = *p;
                } else {
                    lbl_801FFC34 = 0;
                    return p[1];
                }
            }
        }
    }
    return -1;
}
s32 FIOFclose(s32 arg0) {
    extern u8 lbl_801FFC34;
    extern s32 lbl_801FFC3C;
    extern s32 fioPacketSendPacket();
    extern s32 *fioPacketMakeHeader(s32, s32, s32);
    extern u32 *fioPacketReceiveResult(s32, s32);
    u32* p;
    if (arg0 == 0) {
        lbl_801FFC34 = 0xB0;
    } else if (arg0 == -1) {
        lbl_801FFC34 = 0xB0;
    } else if (lbl_801FFC3C != 0) {
        lbl_801FFC34 = 0xA1;
    } else {
        *fioPacketMakeHeader(2, 4, 0) = arg0;
        if (fioPacketSendPacket(1, 0) != 0) {
            p = fioPacketReceiveResult(3, 1);
            if (p != 0) {
                lbl_801FFC34 = *p;
                return 1;
            }
        }
    }
    return 0;
}
s32 FIOFread(s32 arg0, u32 arg1, u32 arg2) {
    extern u8 lbl_801FFC34;
    extern s32 lbl_801FFC3C;
    extern s32 fioPacketRead();
    volatile u32 sp18;
    u32 pad;
    s32 r;

    sp18 = arg2;
    if (arg0 == 0) {
        lbl_801FFC34 = 0xB0;
    } else if (arg0 == -1) {
        lbl_801FFC34 = 0xB0;
    } else if (arg1 == 0) {
        lbl_801FFC34 = 0xB0;
    } else if (arg2 == 0) {
        return 0;
    } else if (lbl_801FFC3C != 0) {
        lbl_801FFC34 = 0xA1;
    } else {
        r = fioPacketRead(arg0, arg1, sp18, 0);
        sp18 -= r;
        if (r < 0) {
            lbl_801FFC34 = 0x84;
            return -1;
        }
        lbl_801FFC34 = 0;
        return arg2 - sp18;
    }
    return -1;
}
s32 FIOFwrite(s32 arg0, u32 arg1, u32 arg2) {
    extern u8 lbl_801FFC34;
    extern s32 lbl_801FFC3C;
    extern s32 fioPacketWrite();
    volatile u32 sp18;
    u32 pad;
    s32 r;

    sp18 = arg2;
    if (arg0 == 0) {
        lbl_801FFC34 = 0xB0;
    } else if (arg0 == -1) {
        lbl_801FFC34 = 0xB0;
    } else if (arg1 == 0) {
        lbl_801FFC34 = 0xB0;
    } else if (arg2 == 0) {
        return 0;
    } else if (lbl_801FFC3C != 0) {
        lbl_801FFC34 = 0xA1;
    } else {
        r = fioPacketWrite(arg0, arg1, sp18, 0);
        sp18 -= r;
        if (r < 0) {
            lbl_801FFC34 = 0x83;
            return -1;
        }
        lbl_801FFC34 = 0;
        return arg2 - sp18;
    }
    return -1;
}
s32 FIOFstat(s32 arg0, void *arg1) {
    extern u8 lbl_801FFC34;
    extern s32 lbl_801FFC3C;
    extern s32 fioPacketSendPacket();
    extern s32 *fioPacketMakeHeader(s32, s32, s32);
    extern u32 *fioPacketReceiveResult(s32, s32);
    extern void *memcpy(void *, const void *, u32);
    u32 *p;

    if (arg0 == 0) {
        lbl_801FFC34 = 0xB0;
        goto end;
    }
    if (arg0 == -1) {
        lbl_801FFC34 = 0xB0;
        goto end;
    }
    if (arg1 == 0) {
        lbl_801FFC34 = 0xB0;
        goto end;
    }
    if (lbl_801FFC3C != 0) {
        lbl_801FFC34 = 0xA1;
        goto end;
    }
    *fioPacketMakeHeader(0xC, 4, 0) = arg0;
    if (fioPacketSendPacket(1, 0) != 0) {
        p = fioPacketReceiveResult(0xD, 1);
        if (p != 0) {
            if (arg1 != 0) {
                memcpy(arg1, p + 1, 0x24);
            }
            if (*p != 0) {
                lbl_801FFC34 = *p;
                goto end;
            }
            lbl_801FFC34 = 0;
            return 1;
        }
    }
end:
    return 0;
}
s32 FIOFindFirst(char *arg0, void *arg1) {
    extern u8 lbl_801FFC34;
    extern s32 lbl_801FFC3C;
    extern s32 fioPacketSendPacket();
    extern char *fioPacketMakeHeader(s32, s32, s32);
    extern u32 *fioPacketReceiveResult(s32, s32);
    extern int strlen(const char *);
    extern void *memcpy(void *, const void *, u32);
    extern char *strcpy(char *, const char *);
    u32 *r;
    if (arg0 == NULL) {
        lbl_801FFC34 = 0xB0;
    } else if (arg1 == NULL) {
        lbl_801FFC34 = 0xB0;
    } else if (lbl_801FFC3C != 0) {
        lbl_801FFC34 = 0xA1;
    } else {
        strcpy(fioPacketMakeHeader(0x10, strlen(arg0) + 1, 0), arg0);
        if (fioPacketSendPacket(1, 0) != 0) {
            r = fioPacketReceiveResult(0x11, 1);
            if (r != NULL) {
                if (arg1 != NULL) {
                    memcpy(arg1, r + 1, 0x124);
                }
                if (r[0] != 0) {
                    lbl_801FFC34 = r[0];
                } else {
                    lbl_801FFC34 = 0;
                    return 1;
                }
            }
        }
    }
    return 0;
}
s32 FIOFindNext(void *arg0) {
    extern u8 lbl_801FFC34;
    extern s32 lbl_801FFC3C;
    extern s32 fioPacketSendPacket();
    extern s32 *fioPacketMakeHeader();
    extern u32 *fioPacketReceiveResult();
    extern void *memcpy(void *, const void *, u32);
    u32 *r;
    if (arg0 == 0) {
        lbl_801FFC34 = 0xB0;
    } else if (lbl_801FFC3C != 0) {
        lbl_801FFC34 = 0xA1;
    } else {
        s32 *p = fioPacketMakeHeader(0x12, 4, 0);
        *p = 0;
        if (fioPacketSendPacket(1, 0) != 0) {
            r = fioPacketReceiveResult(0x13, 1);
            if (r != 0) {
                if (arg0 != 0) {
                    memcpy(arg0, r + 1, 0x124);
                }
                if (*r != 0) {
                    lbl_801FFC34 = *r;
                } else {
                    lbl_801FFC34 = 0;
                    return 1;
                }
            }
        }
    }
    return 0;
}
s32 FIOGetAsyncBufferSize(void) {
    extern u8 lbl_801FEFB1;
    extern s32 lbl_801FFC24;
    if ((s32) lbl_801FFC24 == 0) {
        return 0;
    }
    return (lbl_801FEFB1 << 0xD) - 0x18;
}
s32 FIOFwriteAsync(s32 arg0, u32 arg1, u32 arg2) {
    extern u8 lbl_801FFC34;
    extern s32 lbl_801FFC24;
    extern u8 lbl_801FEFB1;
    extern s32 lbl_801FFC38;
    extern s32 lbl_801FFC3C;
    extern s32 lbl_801FFC40;
    extern s32 fioPacketWrite();
    if (arg0 == 0) {
        lbl_801FFC34 = 0xB0;
    } else if (arg0 == -1) {
        lbl_801FFC34 = 0xB0;
    } else if (arg1 == 0) {
        lbl_801FFC34 = 0xB0;
    } else if (arg2 != 0) {
        u32 lim;
        if (lbl_801FFC24 == 0) {
            lim = 0;
        } else {
            lim = (lbl_801FEFB1 << 13) - 0x18;
        }
        if (arg2 > lim) {
            lbl_801FFC34 = 0xA0;
        } else if (lbl_801FFC3C != 0) {
            lbl_801FFC34 = 0xA1;
        } else {
            lbl_801FFC40 = arg1;
            lbl_801FFC3C = 1;
            lbl_801FFC38 = 0;
            if (fioPacketWrite(arg0, arg1, arg2, 1) >= 0) {
                return 1;
            }
        }
    }
    return 0;
}
s32 FIOCheckAsyncDone(s32 *arg0) {
    s32 fioPacketResultRead(s32, s32);
    s32 fioPacketResultWrite(s32, s32);
    extern s32 lbl_801FFC38;
    extern s32 lbl_801FFC3C;
    extern s32 lbl_801FFC40;
    extern s32 lbl_801FFC44;
    if ((s32) lbl_801FFC3C != 0) {
        if ((s32) lbl_801FFC38 != 0) {
            if (arg0 != NULL) {
                *arg0 = fioPacketResultRead(lbl_801FFC40, lbl_801FFC44);
            }
        } else if (arg0 != NULL) {
            *arg0 = fioPacketResultWrite(lbl_801FFC40, lbl_801FFC44);
        }
        lbl_801FFC3C = 0;
        return 1;
    }
    return 0;
}
char *fioPacketMakeHeader(s32 arg0, s32 arg1, s32 arg2) {
    extern char lbl_801D1340[];
    extern s32 lbl_801FFC48;
    u32 *p;
    u32 v;
    lbl_801FFC48 += 1;
    p = (u32 *)(lbl_801D1340 + 8);
    *(s32 *)(lbl_801D1340 + 8) = arg0;
    *(s32 *)(lbl_801D1340 + 0xC) = lbl_801FFC48;
    *(s32 *)(lbl_801D1340 + 0) = arg1 + 0x10;
    *(s16 *)(lbl_801D1340 + 4) = 0;
    *(s16 *)(lbl_801D1340 + 6) = 0x120;
    if (arg2 != 0) {
        v = p[0];
        p[0] = (((((v & 0xFFFF) << 8) & 0xFF00) | ((v & 0xFFFF) >> 8)) << 16) | ((((v >> 16) & 0xFF) << 8) | ((v >> 24) & 0xFF));
        v = p[1];
        p[1] = (((((v & 0xFFFF) << 8) & 0xFF00) | ((v & 0xFFFF) >> 8)) << 16) | ((((v >> 16) & 0xFF) << 8) | ((v >> 24) & 0xFF));
        v = *(u32 *)lbl_801D1340;
        *(u32 *)lbl_801D1340 = (((((v & 0xFFFF) << 8) & 0xFF00) | ((v & 0xFFFF) >> 8)) << 16) | ((((v >> 16) & 0xFF) << 8) | ((v >> 24) & 0xFF));
        __sthbrx(*(u16 *)(lbl_801D1340 + 6), lbl_801D1340 + 6, 0);
    }
    return (char *)(p + 2);
}
s32 fioPacketSendPacket(u8 arg0, char* arg1) {
    extern char lbl_801A1560[];
    extern char lbl_801D1340[];
    extern volatile s32 lbl_801FEFB4;
    extern s32 lbl_801FFC24;
    extern volatile s32 lbl_801FFC2C;
    extern u8 lbl_801FFC34;
    extern s32 MCCWrite();
    extern s32 MCCSetChannelEventMask();
    extern void OSReport(const char*, ...);
    extern void* memcpy(void*, const void*, unsigned long);
    char* str = lbl_801A1560;
    s32 temp;
    u8 i;

    temp = MCCSetChannelEventMask(lbl_801FFC24, 0xA0);
    while (lbl_801FFC2C != 0) {}
    while (lbl_801FEFB4 == 0) {}
    lbl_801FEFB4 = 0;
    lbl_801FFC2C = 1;
    for (i = 0; i < arg0; i++) {
        if (MCCWrite(lbl_801FFC24, (u8)i << 13, lbl_801D1340, 0x2000, 0) == 0) {
            lbl_801FFC34 = 0x83;
            MCCSetChannelEventMask(lbl_801FFC24, temp);
            OSReport(str + 0x90, str + 0xA4);
            return 0;
        }
        if (arg0 > 1) {
            memcpy(lbl_801D1340, arg1, 0x2000);
            arg1 += 0x2000;
        }
    }
    MCCSetChannelEventMask(lbl_801FFC24, temp);
    if (MCCNotify(lbl_801FFC24, 0xF00000) == 0) {
        lbl_801FFC34 = 0x87;
        OSReport(str + 0x90, str + 0xC4);
        return 0;
    }
    lbl_801FFC34 = 0;
    return 1;
}
extern s32 MCCRead(s32, s32, void *, s32, s32);
void fioPacketReceiveDone(void);
#pragma push
#pragma auto_inline on
#pragma inline_depth(2)
#pragma dont_inline on
void *fioPacketReceiveResult(u32 arg0, s32 arg1) {
    extern char lbl_801A1560[];
    extern char lbl_801D1340[];
    extern s32 lbl_801FEFB4;
    extern s32 lbl_801FFC24;
    extern u8 lbl_801FFC34;
    extern s32 lbl_801FFC48;
    extern s32 MCCSetChannelEventMask();
    s32 tick;
    s32 rem;
    s32 saved;
    u32 div;
    u32 *p;
    u32 *ret;
    s32 ok;
    u32 elapsed;

    tick = OSGetTick();
    rem = 0x80000000 - tick;
    while (div = *(u32 *)0x800000F8 >> 2, lbl_801FEFB4 != 1) {
        elapsed = OSGetTick() - tick;
        if (elapsed & 0x80000000) {
            elapsed = rem + OSGetTick();
        }
        if (elapsed / div >= 10) {
            OSReport(lbl_801A1560);
            ok = 0;
            goto done;
        }
    }
    ok = 1;
done:
    if (ok == 0) {
        lbl_801FFC34 = 0x88;
        goto fail;
    }
    saved = MCCSetChannelEventMask(lbl_801FFC24, 0x50);
    if (MCCRead(lbl_801FFC24, 0, lbl_801D1340, 0x2000, 0) == 0) {
        lbl_801FFC34 = 0x84;
        MCCSetChannelEventMask(lbl_801FFC24, saved);
        goto fail;
    }
    p = (u32 *)(lbl_801D1340 + 8);
    ret = p + 2;
    MCCSetChannelEventMask(lbl_801FFC24, saved);
    if (p[0] != arg0) {
        lbl_801FFC34 = 0x81;
        goto fail;
    }
    if (p[1] != lbl_801FFC48) {
        lbl_801FFC34 = 0x82;
        goto fail;
    }
    if (arg1 != 0) {
        fioPacketReceiveDone();
    }
    lbl_801FFC34 = 0;
    return ret;
fail:
    fioPacketReceiveDone();
    return 0;
}
#pragma pop
void fioPacketReceiveDone(void) {
    extern s32 lbl_801FFC2C;
    lbl_801FFC2C = 0;
}
s32 fioPacketRead(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 fioPacketSendPacket();
    extern s32 fioPacketResultRead(s32, s32);
    typedef struct { s32 a; s16 b; s16 c; s32 d; s32 e; s32 f; s32 g; } Hdr;
    extern Hdr lbl_801D1340;
    extern s32 lbl_801FFC30;
    extern s32 lbl_801FFC44;
    extern s32 lbl_801FFC48;
    s32 pad[15];
    lbl_801FFC48 += 1;
    lbl_801D1340.d = 4;
    lbl_801D1340.e = lbl_801FFC48;
    lbl_801D1340.a = 0x18;
    lbl_801D1340.b = 0;
    lbl_801D1340.c = 0x120;
    lbl_801D1340.f = arg0;
    lbl_801D1340.g = arg2;
    lbl_801FFC30 = 0;
    if (fioPacketSendPacket(1, 0) != 0) {
        if (arg3 == 0) {
            return fioPacketResultRead(arg1, arg2);
        }
        lbl_801FFC44 = arg2;
        return 0;
    }
    return -1;
}
s32 fioPacketWrite(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 fioPacketSendPacket();
    extern s32 fioPacketResultWrite(s32, s32);
    extern struct { s32 a; s16 b; s16 c; s32 d; s32 e; s32 f; s32 g; } lbl_801D1340;
    extern s32 lbl_801FFC30;
    extern s32 lbl_801FFC44;
    extern s32 lbl_801FFC48;
    s32 pad[14];
    pad[0] = 0;
    lbl_801FFC48 += 1;
    lbl_801D1340.d = 6;
    lbl_801D1340.e = lbl_801FFC48;
    lbl_801D1340.a = 0x1C;
    lbl_801D1340.b = 0;
    lbl_801D1340.c = 0x120;
    lbl_801D1340.f = arg0;
    lbl_801D1340.g = arg2;
    if (fioPacketSendPacket(1, 0) != 0) {
        lbl_801FFC30 = 0;
        if (arg3 == 0) {
            return fioPacketResultWrite(arg1, arg2);
        }
        lbl_801FFC44 = arg2;
        return 0;
    }
    return -1;
}
s32 fioPacketResultRead(s32 arg0, u32 arg1) {
    extern char lbl_801A1560[];
    extern u8 lbl_801FEFB0;
    extern s32 lbl_801FFC20;
    extern s32 lbl_801FFC24;
    extern s32 lbl_801FFC2C;
    extern s32 lbl_801FFC30;
    extern u8 lbl_801FFC34;
    extern void fioMccChannelEvent(void);
    extern s32 MCCRead(s32, s32, s32, s32, s32);
    extern s32 MCCSetChannelEventMask(s32, s32);
    extern s32 MCCClose(s32);
    extern void MCCGetConnectionStatus(s32, s32 *);
    extern s32 MCCStreamOpen(s32, u8);
    extern u32 MCCStreamRead(s32, s32);
    extern u8 MCCGetLastError(void);
    extern void sprintf(char *, char *, ...);
    extern s32 MCCStreamClose(s32);
    extern s32 MCCOpen(s32, u8, void *);
    extern u32 *fioPacketReceiveResult(s32, s32);
    extern void OSReport(char *, ...);
    s32 sp118;
    char sp14[0x104];
    s32 sp10;
    s32 ok = 1;
    s32 q = lbl_801FFC20;
    u8 b = lbl_801FEFB0;
    u32 blk = b << 13;
    u32 n = arg1 / blk;
    s32 rem = ((arg1 - n * blk) + 0x1F) & ~0x1F;
    char *strs = lbl_801A1560;
    s32 p = arg0;
    s32 t;
    u32 *r;
    u8 e;

    if (rem != 0) {
        while ((u32)lbl_801FFC30 != 0x20) {
        }
        MCCRead(q, 0, p, rem, 0);
        p += rem;
    }
    if (n != 0) {
        t = MCCSetChannelEventMask(q, 0);
        MCCSetChannelEventMask(q, t);
        if (MCCClose(q) == 0) {
            OSReport(strs + 0x90, strs + 0xE8);
            ok = 0;
        } else {
            do {
                MCCGetConnectionStatus(q, &sp118);
            } while (sp118 != 0);
            if (MCCStreamOpen(q, b) == 0) {
                OSReport(strs + 0x90, strs + 0x108);
                ok = 0;
            } else {
                do {
                    MCCGetConnectionStatus(q, &sp118);
                } while (sp118 != 3);
                if (n * b != MCCStreamRead(q, p)) {
                    e = MCCGetLastError();
                    sprintf(sp14, strs + 0x130, e);
                    OSReport(strs + 0x90, sp14);
                    ok = 0;
                }
                if (MCCStreamClose(q) == 0) {
                    OSReport(strs + 0x160);
                    ok = 0;
                } else {
                    do {
                        MCCGetConnectionStatus(q, &sp10);
                    } while (sp10 != 0);
                    if (MCCOpen(q, b, fioMccChannelEvent) == 0) {
                        OSReport(strs + 0x180);
                        ok = 0;
                    } else {
                        do {
                            MCCGetConnectionStatus(q, &sp10);
                        } while (sp10 != 3);
                    }
                }
            }
        }
        MCCSetChannelEventMask(lbl_801FFC24, t);
    }
    r = fioPacketReceiveResult(5, 0);
    if (r == 0) {
        ok = 0;
    } else {
        if (*r != 0) {
            lbl_801FFC34 = *r;
            ok = 0;
        } else {
            lbl_801FFC34 = 0;
        }
    }
    lbl_801FFC2C = 0;
    if (ok == 1) {
        return arg1;
    }
    return -1;
}
#pragma push
#pragma auto_inline on
#pragma inline_depth(2)
#pragma dont_inline on
s32 fioPacketResultWrite(s32 arg0, s32 arg1) {
    extern char lbl_801A1560[];
    extern u8 lbl_801FEFB0;
    extern s32 lbl_801FFC20;
    extern s32 lbl_801FFC24;
    extern u8 lbl_801FFC34;
    extern s32 MCCStreamWrite(s32, s32, u32);
    extern s32 MCCGetConnectionStatus(s32, s32 *);
    extern s32 MCCSetChannelEventMask();
    extern u32 *fioPacketReceiveResult(s32, s32);
    s32 sp18;
    s32 sp14;
    s32 sp10;
    u32 *p;
    char *str = lbl_801A1560;
    s32 a = lbl_801FFC20;
    s32 b = lbl_801FEFB0;
    u32 blocks = (u32)(arg1 + 0x1FFF) >> 13;
    s32 t;
    t = MCCSetChannelEventMask(a, 0);
    MCCSetChannelEventMask(a, t);
    if (MCCClose(a) == 0) {
        OSReport(str + 0x90, str + 0x198);
    } else {
        while (1) {
            MCCGetConnectionStatus(a, &sp18);
            if (sp18 != 0) continue;
            if (MCCStreamOpen(a, b) != 0) break;
            OSReport(str + 0x90, str + 0x1BC);
        }
        do {
            MCCGetConnectionStatus(a, &sp18);
        } while (sp18 != 3);
        if (MCCStreamWrite(a, arg0, blocks) == 0) {
            OSReport(str + 0x90, str + 0x1E4);
        }
        do {
            MCCGetConnectionStatus(a, &sp10);
        } while (sp10 == 3);
        if (MCCStreamClose(a) == 0) {
            OSReport(str + 0x160);
        } else {
            do {
                MCCGetConnectionStatus(a, &sp10);
            } while (sp10 == 0);
            if (MCCOpen(a, b, fioMccChannelEvent) == 0) {
                OSReport(str + 0x180);
            }
        }
    }
    MCCSetChannelEventMask(lbl_801FFC24, t);
    p = fioPacketReceiveResult(7, 1);
    if (p != 0) {
        if (*p != 0) {
            lbl_801FFC34 = *p;
        } else {
            lbl_801FFC34 = 0;
            return p[1];
        }
    }
    return -1;
}
#pragma pop