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
static inline s32 IsChannelOpened(s32 chID) {
    if (chID <= 0 || chID >= 0x10) {
        lbl_801FFC08 = 0xE;
    } else {
        if (lbl_801D1120[chID].unk2 & 2) {
            return 1;
        }
        return 0;
    }
    return 0;
}
void callbackEventStream(s32 arg0, u32 arg1) {
    Slot801D1120 *s = lbl_801D1120;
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
s32 MCCStreamOpen(s32 arg0, s32 arg1) {
    Slot801D1120 *s = lbl_801D1120;
    s32 ret = 0;
    if (MCCOpen(arg0, arg1, callbackEventStream) != 0) {
        s[arg0].unk14 = 0;
        ret = 1;
        s[arg0].unk10 = 0;
        s[arg0].unkC = 0;
    }
    return ret;
}
extern s32 MCCOpen(s32, s32, void *);
extern void *memset(void *, int, unsigned long);
s32 MCCStreamClose(s32 arg0) {
    Slot801D1120 *s = lbl_801D1120;
    s[arg0].unk14 = 0;
    return MCCClose(arg0);
}
s32 MCCStreamWrite(s32 arg0, u8 *arg1, u32 arg2) {
    extern s32 lbl_801FFC0C;
    extern s32 LoadChannelInfo(void *);
    extern s32 WaitAMinute(u32, s32 *, s32);
    extern s32 MCCNotify(s32, s32);
    extern s32 MCCGetChannelInfo(s32, u8 *);
    extern s32 MCCWrite(s32, s32, void *, s32, s32);
    u8 sp14[4];
    Slot801D1120 *base;
    Slot801D1120 *slot;
    u8 *p;
    u32 n;

    base = lbl_801D1120;
    if (lbl_801FFC0C == 0) {
        lbl_801FFC08 = 1;
    } else if (arg0 < 1 || arg0 >= 0x10) {
        lbl_801FFC08 = 0xE;
    } else if (LoadChannelInfo(base) == 0) {
        lbl_801FFC08 = 0xB;
    } else {
        n = arg2;
        if (base[arg0].unk14 != 1) {
            base[arg0].unk14 = 1;
        } else {
            MCCNotify(arg0, 0);
        }
        slot = &base[arg0];
        if (WaitAMinute(5, &slot->unk10, 1) == 0) {
            lbl_801FFC08 = 2;
        } else {
            p = 0;
            slot->unk10 = (s32)p;
            if (MCCGetChannelInfo(arg0, sp14) != 0) {
                *(u32 *)((u8 *)base + 0x180) = n;
                if (MCCWrite(arg0, 0, (u8 *)base + 0x180, 0x20, 0) != 0) {
                    base = (Slot801D1120 *)&slot->unkC;
                    if (WaitAMinute(5, &slot->unkC, 1) == 0) {
                        lbl_801FFC08 = 2;
                    } else {
                        slot->unkC = (s32)p;
                        p = arg1;
                        while (n != 0) {
                            if (MCCWrite(arg0, 0, p, sp14[1] << 13, 0) == 0) {
                                break;
                            }
                            if (WaitAMinute(5, (s32 *)base, 1) == 0) {
                                lbl_801FFC08 = 2;
                                break;
                            }
                            slot->unkC = 0;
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
    extern s32 lbl_801FFC0C;
    extern s32 LoadChannelInfo(void *);
    extern s32 WaitAMinute(u32, s32 *, s32);
    extern s32 MCCNotify(s32, s32);
    extern s32 MCCGetChannelInfo(s32, u8 *);
    extern s32 MCCRead(s32, s32, void *, s32, s32);
    u8 sp10[4];
    u8 *src = arg1;
    Slot801D1120 *slot;
    s32 *cp;
    s32 off;
    u32 n;
    u32 total;
    u8 *p;
    s32 sz;
    u32 *hdr = (u32 *)((u8 *)lbl_801D1120 + 0x180);

    if (lbl_801FFC0C == 0) {
        lbl_801FFC08 = 1;
    } else if (arg0 < 1 || arg0 >= 0x10) {
        lbl_801FFC08 = 0xE;
    } else if (LoadChannelInfo(lbl_801D1120) == 0) {
        lbl_801FFC08 = 0xB;
    } else {
        if (lbl_801D1120[arg0].unk14 != 1) {
            lbl_801D1120[arg0].unk14 = 1;
        } else {
            MCCNotify(arg0, 0);
        }
        slot = &lbl_801D1120[arg0];
        if (WaitAMinute(5, &slot->unk10, 1) == 0) {
            lbl_801FFC08 = 2;
        } else {
            off = 0;
            slot->unk10 = off;
            if (MCCGetChannelInfo(arg0, sp10) != 0) {
                cp = &slot->unkC;
                if (WaitAMinute(5, cp, 1) == 0) {
                    lbl_801FFC08 = 2;
                } else {
                    slot->unkC = off;
                    if (MCCRead(arg0, 0, hdr, 0x20, 0) != 0) {
                        n = *hdr;
                        p = src;
                        total = n;
                        while (n != 0) {
                            if (WaitAMinute(5, cp, 1) == 0) {
                                lbl_801FFC08 = 2;
                                break;
                            }
                            slot->unkC = 0;
                            if (n > sp10[1]) {
                                sz = sp10[1] << 13;
                            } else {
                                sz = n << 13;
                            }
                            if (MCCRead(arg0, 0, p, sz, 0) == 0) {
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
    extern s32 lbl_801FEFA8;
    extern s32 HIORead(s32, void *, s32);
    extern void DCInvalidateRange(void *, u32);
    struct { s32 a, b; s32 ret; } st;
    u8 *base = (u8 *)lbl_801D1120;
    u8 tries;

    st.ret = 0;
    if (lbl_801FEFA8 == 0) {
        st.ret = 1;
    } else {
        tries = 0;
        while ((st.ret = HIORead(0x700, base + 0x1E0, 0x40)) != 1) {
            if ((u8)--tries == 0) break;
        }
        if (st.ret != 0) {
            s32 *src;
            s32 *dst;
            u8 i;
            DCInvalidateRange(base + 0x1E0, 0x40);
            dst = arg0;
            src = (s32 *)(base + 0x1E0);
            for (i = 0; i < 0x10; i += 8) {
                dst[0] = src[0];
                dst[6] = src[1];
                dst[12] = src[2];
                dst[18] = src[3];
                dst[24] = src[4];
                dst[30] = src[5];
                dst[36] = src[6];
                dst[42] = src[7];
                src += 8;
                dst += 48;
            }
            SetChannelInfoDirty(0);
            return st.ret;
        }
    }
    return st.ret;
}
#pragma pop
s32 FlushChannelInfo(u32 *arg0) {
    volatile s32 sp10 = 0;
    volatile s32 sp8;
    u8 i;
    s32 r;
    u32 *dst = (u32 *)((u8 *)lbl_801D1120 + 0x1E0);
    u8 *base = (u8 *)lbl_801D1120;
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
    extern s32 lbl_801FEFA8;
    lbl_801FEFA8 = arg0;
}
void MakeMemoryMap(u8 *arg0) {
    u8 i;
    u8 j;
    memset(arg0, 0, 0x10);
    for (i = 0; i < 0x10; i++) {
        if (lbl_801D1120[i].unk2 != 0) {
            for (j = 0; j < lbl_801D1120[i].unk1; j++) {
                if (j + lbl_801D1120[i].unk0 < 0x10) {
                    arg0[j + lbl_801D1120[i].unk0] = i + 1;
                } else {
                    lbl_801FFC08 = 0xD;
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
    temp_r29 = (u32) *(u32 *)0x800000F8 >> 2U;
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
        lbl_801FFC08 = 6;
    } else {
        return 1;
    }
    return 0;
}
#pragma pop
s32 WaitAMinute(u32 arg0, s32 *arg1, s32 arg2) {
    s32 OSGetTick();
    u32 var_r0;
    u32 temp_r3;
    u32 temp_r31;
    s32 temp_r30;
    s32 temp_r29;

    temp_r30 = OSGetTick();
    temp_r29 = 0x80000000 - temp_r30;
    goto init;
loop:
    temp_r3 = OSGetTick() - temp_r30;
    if (temp_r3 & 0x80000000) {
        var_r0 = temp_r29 + OSGetTick();
    } else {
        var_r0 = temp_r3;
    }
    if (var_r0 / temp_r31 >= arg0) {
        return 0;
    }
    goto check;
init:
    temp_r31 = *(u32 *)0x800000F8 >> 2;
check:
    if (*arg1 != arg2) {
        goto loop;
    }
    return 1;
}
void MailboxCheck(void) {
    typedef void (*Fn80113D18Cb)(s32, s32, s32);
    extern void (*lbl_801FFC00)(s32);
    extern s32 lbl_801FFC04;
    extern s32 lbl_801FFC14;
    extern s32 lbl_801FEFA8;
    extern s32 lbl_801FFC10;
    extern s32 lbl_801FFC0C;
    Slot801D1120 *base = lbl_801D1120;
    u32 sp18;
    u32 unused[4];
    s32 temp_r30;
    s32 var_r29;
    u8 temp_r27;
    s32 var_r28;
    s32 var_r26;

    var_r28 = 0;
    sp18 = 0;
    if (HIOReadMailbox((s32 *)&sp18) == 0) {
        lbl_801FFC08 = 5;
        return;
    }
    var_r26 = (sp18 & 0x10000000) != 0;
    temp_r30 = (sp18 >> 24) & 0xF;
    temp_r27 = (sp18 >> 24) & 0xF;
    var_r29 = sp18 & 0xFFFFFF;
    if (temp_r30 == 0) {
        s32 go;
        var_r26 = 1;
        go = 1;
        switch (var_r29) {
        case 2:
            lbl_801FFC0C = 1;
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
                go = 0;
            }
            lbl_801FFC14 = 0;
            break;
        case 5:
            lbl_801FEFA8 = 1;
            break;
        default:
            if ((u32)var_r29 == 8) {
                go = 0;
            } else {
                var_r29 = 0;
            }
            break;
        }
        if (go != 0 && lbl_801FFC00 != NULL) {
            lbl_801FFC00(var_r29);
        }
    } else {
        if (LoadChannelInfo(base) == 0) {
            lbl_801FFC08 = 0xB;
            return;
        }
        if (temp_r30 <= 0 || temp_r30 >= 0x10) {
            lbl_801FFC08 = 0xE;
            var_r28 = 0;
        } else if (base[temp_r30].unk2 & 2) {
            var_r28 = 1;
        } else {
            var_r28 = 0;
        }
        if (var_r28 != 0) {
            if (var_r26 != 0) {
                Fn80113D18Cb cb = *(Fn80113D18Cb *)((u8 *)base + temp_r27 * 0x18 + 4);
                if (cb != NULL) {
                    cb(temp_r30, 0x100, var_r29);
                }
            } else {
                switch (var_r29) {
                case 1:
                case 2:
                case 4:
                case 8:
                case 0x10:
                case 0x20: {
                    Fn80113D18Cb cb = *(Fn80113D18Cb *)((u8 *)base + temp_r27 * 0x18 + 4);
                    if (cb != NULL) {
                        cb(temp_r30, var_r29, 0);
                    }
                    break;
                }
                case 0x40:
                case 0x80:
                    break;
                default: {
                    Fn80113D18Cb cb = *(Fn80113D18Cb *)((u8 *)base + temp_r27 * 0x18 + 4);
                    if (cb != NULL) {
                        cb(temp_r30, 0, 0);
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
    extern u16 lbl_801FFC18;
    lbl_801FFC18 &= 0xFFFF0FFF;
    lbl_801FFC18 |= 0x2000;
}
void MCCRxCallback(void) {
    extern u16 lbl_801FFC18;
    lbl_801FFC18 &= 0xFFFF0FFF;
    lbl_801FFC18 |= 0x2000;
}
s32 mccInitializeCheck(u8 arg0) {
    typedef struct B80113FF8 { u8 pad[0x1C0]; u8 b[0x20]; } B80113FF8;
    extern s32 HIORead(s32, void *, s32);
    extern void DCInvalidateRange(void *, s32);
    extern void DCFlushRange(void *, s32);
    extern s32 strcmp(void *, void *);
    extern void strcpy(void *, void *);
    extern s32 FlushChannelInfo(void *);
    extern s32 NotifyCompulsorily(s32, s32, s32);
    extern u32 OSGetTick(void);
    extern void *memset(void *, int, u32);
    extern char lbl_801A1520[], lbl_801A1540[];
    extern s32 lbl_801FEFA8, lbl_801FFC04, lbl_801FFC0C, lbl_801FFC10;
    extern void (*lbl_801FFC00)(s32);
    B80113FF8 *base = (B80113FF8 *)lbl_801D1120;
    s32 ok;
    s32 i;
    Slot801D1120 *p;
    u32 ticks, wrap, start, t;
    s32 done;

    ok = HIORead(0x600, base->b, 0x20);
    if (ok != 0) {
        DCInvalidateRange(base->b, 0x20);
        ok = strcmp(base->b, lbl_801A1540) == 0;
    }
    if (ok == 0) {
        if (lbl_801FFC0C != 0) {
            if (lbl_801FFC10 == 0) {
                lbl_801FEFA8 = 1;
                p = (Slot801D1120 *)base;
                for (i = 0; i < 16; i++, p++) {
                    p->unk0 = 0;
                    p->unk1 = 0;
                    p->unk2 = 0;
                    p->pad3 = 0;
                    p->pad8 = 0;
                    p->pad4 = 0;
                    p->unkC = 0;
                }
                if (FlushChannelInfo(base) == 0) {
                    lbl_801FFC08 = 0xA;
                    return 0;
                }
            }
            return 1;
        }
        strcpy(base->b, lbl_801A1520);
        DCFlushRange(base->b, 0x20);
        HIOWrite(0x600, base->b, 0x20);
        if (FlushChannelInfo(base) == 0) {
            lbl_801FFC08 = 0xA;
            goto fail;
        }
        if (arg0 != 0) {
            start = OSGetTick();
            wrap = 0x80000000 - start;
            done = 0;
            while (ticks = *(u32 *)0x800000F8 >> 2, lbl_801FFC04 != 1) {
                t = OSGetTick() - start;
                if (t & 0x80000000) {
                    t = wrap + OSGetTick();
                }
                if (t / ticks >= arg0) {
                    done = 1;
                    break;
                }
            }
            if (done) {
                memset(base->b, 0, 0x20);
                DCFlushRange(base->b, 0x20);
                HIOWrite(0x600, base->b, 0x20);
                lbl_801FFC08 = 2;
                return 0;
            }
        }
        return 1;
    }
    memset(base->b, 0, 0x20);
    DCFlushRange(base->b, 0x20);
    HIOWrite(0x600, base->b, 0x20);
    if (NotifyCompulsorily(0, 2, 0) == 0) {
        lbl_801FFC08 = 4;
        goto fail;
    }
    if (lbl_801FFC00 != NULL) {
        lbl_801FFC00(2);
    }
    lbl_801FFC0C = 1;
    lbl_801FFC10 = 1;
    return 1;
fail:
    return 0;
}
s32 MCCInit(u32 arg0, s32 arg1, s32 arg2) {
    typedef struct B { Slot801D1120 s[16]; u8 a[0x20]; u8 b[0x20]; } B;
    extern s32 mccInitializeCheck(s32);
    extern s32 HIOInit();
    extern void MCCExiCallback(void);
    extern s32 HIORead(s32, void *, s32);
    extern s32 HIOReadStatus(s32 *);
    extern void DCInvalidateRange(void *, u32);
    extern void DCFlushRange(void *, u32);
    extern u32 OSGetTick(void);
    extern s32 lbl_801FEFA8;
    extern s32 lbl_801FFC00;
    B *p = (B *)lbl_801D1120;
    volatile u8 buf[0x2c];
    s32 sp38;
    s32 sp34;
    u32 hz;
    u32 t0;
    u32 rem;
    u32 t;
    s32 i;

    if (lbl_801FFC0C != 0) {
        lbl_801FEFA8 = 1;
        return mccInitializeCheck(arg1);
    }
    if (arg0 > 2U) {
        lbl_801FFC08 = 4;
        return 0;
    }
    if (HIOInit(MCCExiCallback) == 0) {
        lbl_801FFC08 = 4;
        goto fail;
    }
    if (HIORead(0x680, p->b, 0x20) != 0) {
        DCInvalidateRange(p->b, 0x20);
    }
    if (HIORead(0x680, p->b, 0x20) != 0) {
        DCInvalidateRange(p->b, 0x20);
        p->b[0] = 1;
        DCFlushRange(p->b, 0x20);
        HIOWrite(0x680, p->b, 0x20);
    }
    sp38 = 0;
    sp34 = 0;
    if (HIOReadStatus(&sp34) != 0 && (sp34 & 1)) {
        HIOReadMailbox(&sp38);
    }
    t0 = OSGetTick();
    rem = 0x80000000 - t0;
    hz = (u32) *(u32 *)0x800000F8 >> 2U;
    do {
        t = OSGetTick() - t0;
        if (t & 0x80000000) {
            t = rem + OSGetTick();
        }
    } while (t / hz < 1U);
    if (NotifyCompulsorily(0, 1, 0) == 0) {
        lbl_801FFC08 = 4;
        goto fail;
    }
    lbl_801FFC00 = arg2;
    lbl_801FFC08 = 0;
    lbl_801FEFA8 = 1;
    for (i = 0; i < 2; i++) {
#define S(k) ((Slot801D1120 *)p)[k]
        S(0).unk0 = 0; S(0).unk1 = 0; S(0).unk2 = 0; S(0).pad3 = 0; S(0).pad8 = 0; S(0).pad4 = 0; S(0).unkC = 0;
        S(1).unk0 = 0; S(1).unk1 = 0; S(1).unk2 = 0; S(1).pad3 = 0; S(1).pad8 = 0; S(1).pad4 = 0; S(1).unkC = 0;
        S(2).unk0 = 0; S(2).unk1 = 0; S(2).unk2 = 0; S(2).pad3 = 0; S(2).pad8 = 0; S(2).pad4 = 0; S(2).unkC = 0;
        S(3).unk0 = 0; S(3).unk1 = 0; S(3).unk2 = 0; S(3).pad3 = 0; S(3).pad8 = 0; S(3).pad4 = 0; S(3).unkC = 0;
        S(4).unk0 = 0; S(4).unk1 = 0; S(4).unk2 = 0; S(4).pad3 = 0; S(4).pad8 = 0; S(4).pad4 = 0; S(4).unkC = 0;
        S(5).unk0 = 0; S(5).unk1 = 0; S(5).unk2 = 0; S(5).pad3 = 0; S(5).pad8 = 0; S(5).pad4 = 0; S(5).unkC = 0;
        S(6).unk0 = 0; S(6).unk1 = 0; S(6).unk2 = 0; S(6).pad3 = 0; S(6).pad8 = 0; S(6).pad4 = 0; S(6).unkC = 0;
        S(7).unk0 = 0; S(7).unk1 = 0; S(7).unk2 = 0; S(7).pad3 = 0; S(7).pad8 = 0; S(7).pad4 = 0; S(7).unkC = 0;
        p = (B *)((Slot801D1120 *)p + 8);
    }
    lbl_801FFC18 = 0;
    return mccInitializeCheck(arg1);
fail:
    return 0;
}
void MCCExit(void) {
    extern s32 lbl_801FFC0C;
    extern s32 lbl_801FFC10;
    u8 i;
    s32 pad[2];
    if (lbl_801FFC0C == 0) {
        lbl_801FFC08 = 1;
    } else {
        for (i = 1; i < 0x10; i++) {
            s32 ok;
            s32 n = i;
            if (n <= 0 || n >= 0x10) {
                lbl_801FFC08 = 0xE;
                ok = 0;
            } else if (*(u8 *)((u8 *)lbl_801D1120 + n * 0x18 + 2) & 2) {
                ok = 1;
            } else {
                ok = 0;
            }
            if (ok != 0) {
                MCCClose(n);
            }
        }
        lbl_801FFC08 = 0;
    }
    lbl_801FFC0C = 0;
    lbl_801FFC10 = 0;
}
extern s32 HIOEnumDevices();
s32 MCCEnumDevices(u32 arg0) {
    if (arg0 == 0) {
        lbl_801FFC08 = 0xD;
    }
    if (HIOEnumDevices() == 0) {
        lbl_801FFC08 = 0xD;
    } else {
        lbl_801FFC08 = 0;
        return 1;
    }
    return 0;
}
u8 MCCGetLastError(void) {
    extern u8 lbl_801FFC08;
    return lbl_801FFC08;
}
s32 MCCGetChannelInfo(s32 arg0, u32 arg1) {
    extern s32 lbl_801FFC0C;
    extern s32 LoadChannelInfo(void *);
    u8 buf[16];
    if (lbl_801FFC0C == 0) {
        lbl_801FFC08 = 1;
    } else if (arg0 <= 0 || arg0 >= 0x10) {
        lbl_801FFC08 = 0xE;
    } else if (arg1 == 0) {
        lbl_801FFC08 = 0xD;
    } else if (LoadChannelInfo(lbl_801D1120) == 0) {
        lbl_801FFC08 = 0xB;
    } else {
        memcpy((void *)arg1, (u8 *)lbl_801D1120 + arg0 * 0x18, 4);
        lbl_801FFC08 = 0;
        return 1;
    }
    return 0;
}
s32 MCCGetConnectionStatus(s32 arg0, s32 *arg1) {
    extern s32 lbl_801FFC0C;
    extern u16 lbl_801FFC18;
    extern s32 MCCGetChannelInfo(s32 id, u8 *buf);
    struct { u8 pad[8]; u8 buf[8]; } s;
    if (lbl_801FFC0C == 0) {
        lbl_801FFC08 = 1;
        return 0;
    }
    if (arg0 < 1 || arg0 >= 16) {
        lbl_801FFC08 = 0xE;
        return 0;
    }
    if (lbl_801FFC18 & 0x1000) {
        lbl_801FFC08 = 0x15;
        return 0;
    }
    if (arg1 == NULL) {
        lbl_801FFC08 = 0xD;
    } else if (MCCGetChannelInfo(arg0, s.buf) != 0) {
        *arg1 = s.buf[2];
        lbl_801FFC08 = 0;
        return 1;
    }
    return 0;
}
extern s32 LoadChannelInfo(void *);
extern s32 NotifyCompulsorily(s32, s32, s32);
extern s32 MCCGetConnectionStatus(s32, s32 *);
extern s32 lbl_801FFC0C;
s32 MCCNotify(s32 arg0, s32 arg1) {
    s32 sp1C;
    s32 pad[3];

    if (lbl_801FFC0C == 0) {
        lbl_801FFC08 = 1;
    } else if (arg0 <= 0 || arg0 >= 0x10) {
        lbl_801FFC08 = 0xE;
    } else if (LoadChannelInfo(lbl_801D1120) == 0) {
        lbl_801FFC08 = 0xB;
    } else if (MCCGetConnectionStatus(arg0, &sp1C) == 0) {
        lbl_801FFC08 = 9;
    } else if (sp1C != 3) {
        lbl_801FFC08 = 0x12;
    } else {
        arg1 |= 0x10000000;
        return NotifyCompulsorily(arg0, arg1, 0xA);
    }
    return 0;
}
s32 MCCSetChannelEventMask(s32 arg0, u16 arg1) {
    extern s32 lbl_801FFC0C;
    extern s32 LoadChannelInfo(void *);
    Slot801D1120 *base = lbl_801D1120;
    s32 ret = -1;
    s32 ok;
    s32 pad[4];
    if (lbl_801FFC0C == 0) {
        lbl_801FFC08 = 1;
    } else if (arg0 <= 0 || arg0 >= 0x10) {
        lbl_801FFC08 = 0xE;
    } else if (LoadChannelInfo(base) == 0) {
        lbl_801FFC08 = 0xB;
    } else {
        if (arg0 <= 0 || arg0 >= 0x10) {
            lbl_801FFC08 = 0xE;
            goto fail;
        }
        if (base[arg0].unk2 & 2) {
            ok = 1;
        } else {
fail:
            ok = 0;
        }
        if (ok == 0) {
            lbl_801FFC08 = 0x12;
        } else {
            Slot801D1120 *s = &base[arg0];
            ret = s->pad8;
            s->pad8 = arg1;
        }
    }
    return ret;
}
s32 MCCOpen(s32 arg0, s32 arg1, void *arg2) {
    Slot801D1120 *base = lbl_801D1120;
    s8 sp34;
    s32 pad[10];
    void (*cb)(s32, s32, s32);
    u32 id;

    if (lbl_801FFC0C == 0) {
        lbl_801FFC08 = 1;
        return 0;
    }
    if (arg0 < 1 || arg0 >= 0x10) {
        lbl_801FFC08 = 0xE;
        return 0;
    }
    if (lbl_801FFC18 & 0x1000) {
        lbl_801FFC08 = 0x15;
        return 0;
    }
    id = arg1 & 0xFF;
    if (id == 0) {
        lbl_801FFC08 = 0xF;
        return 0;
    }
    if (arg0 <= 0 || arg0 >= 0x10) {
        lbl_801FFC08 = 0xE;
    } else if (LoadChannelInfo(base) == 0) {
        lbl_801FFC08 = 0xB;
    } else if (base[arg0].unk2 == 0) {
        if (id > SearchFreeBlocks(1, &sp34)) {
            lbl_801FFC08 = 0xC;
        } else {
            base[arg0].unk0 = sp34;
            base[arg0].unk1 = arg1;
            base[arg0].unk2 = 2;
            base[arg0].pad3 = 0;
            base[arg0].pad8 = 0;
            base[arg0].pad4 = (s32)arg2;
            base[arg0].unkC = 0;
            if (FlushChannelInfo((u32 *)base) == 0) {
                lbl_801FFC08 = 0xA;
            } else {
                lbl_801FFC08 = 0;
                return 1;
            }
        }
    } else if (base[arg0].unk2 & 2) {
        lbl_801FFC08 = 0x11;
    } else if (id != base[arg0].unk1) {
        lbl_801FFC08 = 0xD;
    } else {
        base[arg0].unk2 = 3;
        base[arg0].pad4 = (s32)arg2;
        if (FlushChannelInfo((u32 *)base) == 0) {
            lbl_801FFC08 = 0xA;
        } else {
            if (!(base[arg0].pad8 & 1)) {
                NotifyCompulsorily(arg0, 1, 0xA);
                cb = (void (*)(s32, s32, s32))base[arg0].pad4;
                if (cb != 0) {
                    cb(arg0, 1, 0);
                }
            }
            lbl_801FFC08 = 0;
            return 1;
        }
    }
    return 0;
}
s32 MCCClose(s32 arg0) {
    extern s32 lbl_801FFC0C;
    extern u16 lbl_801FFC18;
    extern s32 LoadChannelInfo(void *);
    extern s32 FlushChannelInfo(void *);
    s32 pad[6];
    s32 ok;
    Slot801D1120 *s;
    s32 off;
    u8 *p;
    Slot801D1120 *base = lbl_801D1120;
    if (lbl_801FFC0C == 0) {
        lbl_801FFC08 = 1;
        return 0;
    }
    if (arg0 < 1 || arg0 >= 0x10) {
        lbl_801FFC08 = 0xE;
        return 0;
    }
    if (lbl_801FFC18 & 0x1000) {
        lbl_801FFC08 = 0x15;
        return 0;
    }
    if (LoadChannelInfo(base) == 0) {
        lbl_801FFC08 = 0xB;
    } else {
        if (arg0 <= 0 || arg0 >= 0x10) {
            lbl_801FFC08 = 0xE;
            goto fail;
        }
        if (base[arg0].unk2 & 2) {
            ok = 1;
        } else {
fail:
            ok = 0;
        }
        if (ok == 0) {
            lbl_801FFC08 = 0x12;
        } else {
            u8 *b2 = (u8 *)base + 2;
            off = arg0 * 0x18;
            p = b2 + off;
            *p &= ~2;
            if (*p == 0) {
                s = (Slot801D1120 *)((u8 *)base + off);
                ((u8 *)base)[off] = 0;
                s->unk1 = 0;
                b2[off] = 0;
                s->pad3 = 0;
                s->pad8 = 0;
                s->pad4 = 0;
                s->unkC = 0;
            }
            if (FlushChannelInfo(base) == 0) {
                lbl_801FFC08 = 0xA;
            } else {
                if (*p != 0) {
                    s = (Slot801D1120 *)((u8 *)base + off);
                    if (~s->pad8 & 2) {
                        void (*cb)(s32, s32, s32);
                        NotifyCompulsorily(arg0, 2, 0xA);
                        cb = (void (*)(s32, s32, s32))s->pad4;
                        if (cb != 0) {
                            cb(arg0, 2, 0);
                        }
                    }
                }
                lbl_801FFC08 = 0;
                return 1;
            }
        }
    }
    return 0;
}
s32 MCCCheckAsyncDone(void);
#pragma push
#pragma auto_inline on
#pragma inline_depth(2)
#pragma dont_inline on
s32 MCCRead(s32 arg0, s32 off, void *buf, s32 len, s32 mode) {
    s32 pad[12];
    s32 m = mode;
    Slot801D1120 *base = lbl_801D1120;
    s32 o;
    s32 ok;
    u32 lim;
    Slot801D1120 *e;
    if (lbl_801FFC0C == 0) {
        lbl_801FFC08 = 1;
        return 0;
    }
    if (arg0 < 1 || arg0 >= 0x10) {
        lbl_801FFC08 = 0xE;
        return 0;
    }
    if ((u32)m > 1) {
        lbl_801FFC08 = 0xD;
        return 0;
    }
    if ((off & 3) || ((s32)buf & 0x1F) || (len % 32 != 0)) {
        lbl_801FFC08 = 0xD;
        return 0;
    }
    if (lbl_801FFC18 & 0x1000) {
        lbl_801FFC08 = 0x15;
        return 0;
    }
    if (LoadChannelInfo(base) == 0) {
        lbl_801FFC08 = 0xB;
        goto fail;
    }
    if (arg0 <= 0 || arg0 >= 0x10) {
        lbl_801FFC08 = 0xE;
        ok = 0;
    } else if (base[arg0].unk2 & 2) {
        ok = 1;
    } else {
        ok = 0;
    }
    if (ok == 0) {
        lbl_801FFC08 = 0x12;
        goto fail;
    }
    o = arg0 * 0x18;
    e = (Slot801D1120 *)((u8 *)base + o);
    lim = e->unk1 << 13;
    if ((u32)off > lim) {
        lbl_801FFC08 = 0x10;
        goto fail;
    }
    if ((u32)(off + len) > lim) {
        lbl_801FFC08 = 0xF;
        goto fail;
    }
    if (m == 1) {
        if (MCCCheckAsyncDone() == 0) {
            lbl_801FFC08 = 0x15;
            goto fail;
        }
        m = 0;
        lbl_801FFC18 = 0;
        lbl_801FFC18 &= 0xFFFF0FFF;
        lbl_801FFC18 |= 0x1000;
        lbl_801FFC18 |= (u8)arg0;
        lbl_801FFC18 = lbl_801FFC18;
        if (HIOReadAsync(off + (*((u8 *)base + o) << 13), (s32)buf, len, (s32)MCCRxCallback) == 0) {
            lbl_801FFC08 = 7;
            goto fail;
        }
        DCInvalidateRange(buf, len);
        lbl_801FFC08 = m;
        return 1;
    }
    if (HIORead(off + (*((u8 *)base + o) << 13), (s32)buf, len) == 0) {
        lbl_801FFC08 = 7;
        goto fail;
    }
    DCInvalidateRange(buf, len);
    if (~e->pad8 & 0x10) {
        if (LoadChannelInfo(base) == 0) {
            lbl_801FFC08 = 0xB;
        } else {
            if (arg0 <= 0 || arg0 >= 0x10) {
                lbl_801FFC08 = 0xE;
                ok = 0;
            } else if (e->unk2 & 2) {
                ok = 1;
            } else {
                ok = 0;
            }
            if (ok == 0) {
                lbl_801FFC08 = 0x12;
            } else {
                NotifyCompulsorily(arg0, 0x10, 0xA);
            }
        }
    }
    if (~e->pad8 & 0x40) {
        void (*cb)(s32, s32, s32) = (void (*)(s32, s32, s32))((Slot801D1120 *)((u8 *)base + o))->pad4;
        if (cb != 0) {
            cb(arg0, 0x40, 0);
        }
    }
    lbl_801FFC08 = 0;
    return 1;
fail:
    return 0;
}
#pragma pop
#pragma push
#pragma auto_inline on
#pragma inline_depth(2)
#pragma dont_inline off
s32 MCCWrite(s32 arg0, u32 arg1, s32 arg2, s32 arg3, u32 arg4) {
    s32 pad[12];
    s32 ok;
    u32 limit;
    s32 off;
    Slot801D1120 *slot;
    Slot801D1120 *base = lbl_801D1120;
    s32 *flags;
    if (lbl_801FFC0C == 0) {
        lbl_801FFC08 = 1;
        return 0;
    }
    if (arg0 < 1 || arg0 >= 0x10) {
        lbl_801FFC08 = 0xE;
        return 0;
    }
    if (arg4 > 1) {
        lbl_801FFC08 = 0xD;
        return 0;
    }
    if ((arg1 & 3) || (arg2 & 0x1F) || (arg3 % 32) != 0) {
        lbl_801FFC08 = 0xD;
        return 0;
    }
    if (lbl_801FFC18 & 0x1000) {
        lbl_801FFC08 = 0x15;
        return 0;
    }
    if (LoadChannelInfo(base) == 0) {
        lbl_801FFC08 = 0xB;
        goto fail;
    }
    if (arg0 <= 0 || arg0 >= 0x10) {
        lbl_801FFC08 = 0xE;
        ok = 0;
    } else if (base[arg0].unk2 & 2) {
        ok = 1;
    } else {
        ok = 0;
    }
    if (ok == 0) {
        lbl_801FFC08 = 0x12;
        goto fail;
    }
    off = arg0 * 0x18;
    slot = (Slot801D1120 *)((u8 *)base + off);
    if (slot->pad3 == 1) {
        lbl_801FFC08 = 0x13;
        goto fail;
    }
    limit = slot->unk1 << 13;
    if (arg1 > limit) {
        lbl_801FFC08 = 0x10;
        goto fail;
    }
    if (arg1 + arg3 > limit) {
        lbl_801FFC08 = 0xF;
        goto fail;
    }
    if ((s32)arg4 == 1) {
        if (MCCCheckAsyncDone() == 0) {
            lbl_801FFC08 = 0x15;
            goto fail;
        }
        arg4 = 0;
        lbl_801FFC18 = 0;
        lbl_801FFC18 &= 0xFFFF0FFF;
        lbl_801FFC18 |= 0x1000;
        lbl_801FFC18 |= (u8)arg0;
        lbl_801FFC18 |= 0x100;
        DCFlushRange((void *)arg2, arg3);
        if (HIOWriteAsync(arg1 + (*(u8 *)((u8 *)base + off) << 13), arg2, arg3, (s32)MCCTxCallback) == 0) {
            lbl_801FFC08 = 8;
            goto fail;
        }
        lbl_801FFC08 = arg4;
        return 1;
    }
    DCFlushRange((void *)arg2, arg3);
    if (HIOWrite(arg1 + (*(u8 *)((u8 *)base + off) << 13), (void *)arg2, arg3) == 0) {
        lbl_801FFC08 = 8;
        goto fail;
    }
    flags = &slot->pad8;
    if (~*flags & 0x20) {
        if (LoadChannelInfo(base) == 0) {
            lbl_801FFC08 = 0xB;
        } else {
            if (arg0 <= 0 || arg0 >= 0x10) {
                lbl_801FFC08 = 0xE;
                ok = 0;
            } else if (slot->unk2 & 2) {
                ok = 1;
            } else {
                ok = 0;
            }
            if (ok == 0) {
                lbl_801FFC08 = 0x12;
            } else {
                NotifyCompulsorily(arg0, 0x20, 0xA);
            }
        }
    }
    if (~*flags & 0x80) {
        void (*cb)(s32, s32, s32) = (void (*)(s32, s32, s32))((Slot801D1120 *)((u8 *)base + off))->pad4;
        if (cb != 0) {
            cb(arg0, 0x80, 0);
        }
    }
    lbl_801FFC08 = 0;
    return 1;
fail:
    return 0;
}
#pragma pop
#pragma push
#pragma auto_inline on
#pragma inline_depth(2)
#pragma dont_inline on
s32 MCCCheckAsyncDone(void) {
    extern s32 lbl_801FFC0C;
    extern u16 lbl_801FFC18;
    extern s32 LoadChannelInfo(void *);
    Slot801D1120 *base = lbl_801D1120;
    u32 st;
    s32 pad[6];
    if (lbl_801FFC0C == 0) {
        lbl_801FFC08 = 1;
        return 0;
    }
    st = lbl_801FFC18 & 0xF000;
    if (st == 0x1000) {
        return 0;
    }
    if (st != 0 && st == 0x2000) {
        Slot801D1120 *s;
        s32 idx;
        u32 hi;
        u16 v;
        s32 ok;
        ok = 0;
        v = lbl_801FFC18;
        hi = lbl_801FFC18 & 0xF00;
        lbl_801FFC18 = ok;
        idx = (u8)v;
        if (hi == 0) {
            s = &base[idx];
            if (~s->pad8 & 0x10) {
                if (LoadChannelInfo(base) == 0) {
                    lbl_801FFC08 = 0xB;
                } else {
                    if (idx <= 0 || idx >= 0x10) {
                        lbl_801FFC08 = 0xE;
                    } else if (base[idx].unk2 & 2) {
                        ok = 1;
                    } else {
                        ok = 0;
                    }
                    if (ok == 0) {
                        lbl_801FFC08 = 0x12;
                    } else {
                        NotifyCompulsorily(idx, 0x10, 0xA);
                    }
                }
            }
            if (~s->pad8 & 0x40) {
                void (*cb)(s32, s32, s32) = (void (*)(s32, s32, s32))base[idx].pad4;
                if (cb != 0) {
                    cb(idx, 0x40, 0);
                }
            }
        } else {
            s = &base[idx];
            if (~s->pad8 & 0x20) {
                if (LoadChannelInfo(base) == 0) {
                    lbl_801FFC08 = 0xB;
                } else {
                    if (idx <= 0 || idx >= 0x10) {
                        lbl_801FFC08 = 0xE;
                    } else if (base[idx].unk2 & 2) {
                        ok = 1;
                    } else {
                        ok = 0;
                    }
                    if (ok == 0) {
                        lbl_801FFC08 = 0x12;
                    } else {
                        NotifyCompulsorily(idx, 0x20, 0xA);
                    }
                }
            }
            if (~s->pad8 & 0x80) {
                void (*cb)(s32, s32, s32) = (void (*)(s32, s32, s32))base[idx].pad4;
                if (cb != 0) {
                    cb(idx, 0x80, 0);
                }
            }
        }
    }
    return 1;
}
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