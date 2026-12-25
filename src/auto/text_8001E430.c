/* 0x8001E430-0x80022F58. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern u32 HSD_Rand();

#define F5A4(t, o) (*(t *)(a + (o)))

extern void *memcpy(void *, const void *, unsigned long);
extern void *memcpy(void *, const void *, u32);
typedef struct S1FCFC { u8 pad0[0x120]; u32 actionFlags; u32 stateFlags; u8 pad128[0xC]; u32 effectFlags; u8 pad138[0xE0]; s32 rate; u8 pad21C[0x7C]; s32 downTime; u8 pad29C[0xD2]; u16 padHeld; u16 padPressed; u16 pad372; u16 pad374; u16 padRecent; } S1FCFC;
extern s32 chrNextAction, chrNextCommand, lbl_801FF520;
void chrSetForm(void *, s32);
void chrClearThrow(void *);
void chrClearJpAtk(void *);
void cmdClear(s16 *);
void fxSendBeastEnd();
void chrClearSpAtk(u8 *);

#define PF(o, t) (*(t *)(p + (o)))

#define G30_(o) (*(s32 *)((u8 *)&gameWork + (o)))

#define H30_(o) (*(u32 *)((u8 *)optionData + (o)))

#define P30_(o) (*(u32 *)(self + (o)))

#define Q30_(o) (*(u32 *)(q + (o)))

void fn_8002B078();
s32 sndRequest(s32, s32, s32, s32);
void optionsApply(u8 *arg0);
void saveDataInitHeader(void *arg0);
typedef struct GSt { s32 pad0[4]; s32 mode; u8 pad14[0x40]; s32 playerMax; } GSt;
extern GSt gameWork;
typedef struct LcgObj { s32 pad0[4]; s32 seed; } LcgObj;
typedef struct E64 { u8 pad[0x24]; s32 held; u8 pad2[0x18]; } E64;
void *scrCreate(s32 arg0, s32 arg1, s32 arg2);
extern s32 dbgPrintf(const char *, ...);
extern s16 optionData[];
extern s16 dbgOptions[];
s32 dbgPrintf(const char *fmt, ...);
void modelCopyPose(u8 *dst, u8 *src, s32 count);
void motCopy(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void colSetEnable(s32 a0, s32 arg1);
void cmdClearStates(s16 *p);
void fn_8001C1B8(void *, s32, s32);
void fn_8001C1B8(void *arg0, s32 arg1, s32 arg2);
s32 chrStartHyper(void *arg0, int arg1);
s32 chrStartHyper(void *, int);
void chrRequestForm(char *self, int arg);
void chrRequestForm(char *, int);
void chrSetForm(void *arg0, s32 arg1) {
    char *q;
    u8 *src;
    u8 *dst;
    s32 sel;
    char *self = arg0;
    char *a;
    sel = 0;
    src = (u8 *)P30_(0x108);
    dst = (u8 *)P30_(0x10C);
    if (arg1 >= 0) {
        P30_(0x20) = arg1;
    } else {
        u32 t = P30_(0x20) & 0xF0;
        if (t != 0) {
            P30_(0x20) = t | 1;
            P30_(0x818) = 4;
        } else {
            P30_(0x20) = t;
            P30_(0x818) = 1;
        }
    }
    if (!(P30_(0x128) & 0x810001)) {
        if (G30_(0x68C) != 0 && (H30_(0x54) & 0x1000) && G30_(0xC) != 6) {
            P30_(0x260) = 0x3BFF;
            P30_(0x818) = 4;
            P30_(0x20) = 0x11;
        }
        if (G30_(0x68C) != 0 && (H30_(0x54) & 0x2000) && G30_(0xC) != 6) {
            P30_(0x260) = 0x3BFF;
            P30_(0x818) = 8;
            P30_(0x20) = 0x11;
        }
    }
    if (P30_(0x20) & 0xF0) {
        if (P30_(0x818) & 1) {
            chrRequestForm(self, 0);
        }
    } else if (!(P30_(0x818) & 1)) {
        P30_(0x818) = 1;
    }
    if (P30_(0x818) & 1) {
        q = self + 0x44;
        sel = 0;
    }
    if (P30_(0x818) & 2) {
        q = self + 0x74;
        sel = 0x10;
    }
    if (P30_(0x818) & 4) {
        q = self + 0xA4;
        sel = 0x20;
    }
    if (P30_(0x818) & 8) {
        q = self + 0xD4;
        sel = 0x30;
    }
    P30_(0x20) = (P30_(0x20) & 0xF) | sel;
    P30_(0x104) = (u32)q;
    P30_(0x818) = (P30_(0x818) & 0xF) | Q30_(0);
    P30_(0x248) = 0x100 / (s32)Q30_(0x1C) + 1;
    P30_(0x81C) = Q30_(0x20);
    P30_(0x820) = Q30_(0x24);
    P30_(0x824) = Q30_(0x28);
    P30_(0x828) = Q30_(0x2C);
    if (G30_(0x68C) != 0 && (H30_(0x54) & 0x80)) {
        P30_(0x820) = (s32)(1.5 * (f64)(s32)Q30_(0x24));
    }
    if (G30_(0x68C) != 0 && (H30_(0x54) & 0x40) && (s32)P30_(0x820) > 1) {
        P30_(0x820) = (s32)(0.75 * (f64)(s32)Q30_(0x24));
    }
    if (!(P30_(0x20) & 0xF)) {
        q = self + 0x44;
    }
    if (Q30_(4) == 0) {
        q = self + 0x74;
    }
    if ((a = *(char **)(self + 0x14C)) != 0) {
        colSetEnable((s32)a, 0);
    }
    a = *(char **)(self + 0x150);
    if (a != 0) {
        colSetEnable((s32)a, 0);
    }
    P30_(0x108) = Q30_(4);
    P30_(0x14C) = Q30_(0x14);
    P30_(0x150) = Q30_(0x18);
    P30_(0x10C) = Q30_(0xC);
    *(u32 *)(*(u8 **)(*(u8 **)(self + 0x30) + 0x18) + 0x28) = P30_(0x104);
    *(u32 *)(*(u8 **)(*(u8 **)(self + 0x30) + 0x18) + 0x24) = Q30_(4);
    *(u32 *)(*(u8 **)(*(u8 **)(self + 0x30) + 0x18) + 0x20) = Q30_(0xC);
    a = *(char **)(self + 0x14C);
    if (a != 0) {
        colSetEnable((s32)a, 1);
    }
    a = *(char **)(self + 0x150);
    if (a != 0) {
        colSetEnable((s32)a, 1);
    }
    if (src != 0) {
        modelCopyPose((u8 *)P30_(0x108), src, 4);
        motCopy(P30_(0x10C), (s32)dst, 4, 8, 0x15);
    }
}

void chrEndBeast(u8 *p, s32 a, s32 b) {
    u32 f20;
    if (a < 0) {
        *(s32 *)(p + 0x818) = 1;
        chrSetForm(p, 0);
        if (*(s32 *)(p + 0x260) < 0x1E00) {
            *(s32 *)(p + 0x260) = 0x1E00;
        }
    } else {
        *(u32 *)(p + 0x134) &= 0xFFFF7FFF;
        f20 = *(u32 *)(p + 0x20);
        if ((f20 & 0xF0) && ((a & 0x10) || ((*(s32 *)((u8 *)&gameWork + 0x68C) == 0 || !(*(u32 *)((u8 *)optionData + 0x54) & 0x1000) || (*(u32 *)(p + 0x128) & 0x810001)) && (((s32)f20 / 16 != 3) || ((*(u32 *)(p + 0x128) & 0x810001) && !(*(u32 *)(p + 0x120) & 0x80000000)))))) {
            if (!(a & 2) && (f20 & 0xF)) {
                if (b == 0) {
                    sndRequest(0x300, 0x12A, 0x7F00, 0);
                } else {
                    sndRequest(0x300, 0x12B, 0x7F00, 0);
                }
            }
            if (!(a & 1) && (*(u32 *)(p + 0x20) & 0xF)) {
                fxSendBeastEnd(p, 0);
            }
            *(s32 *)(p + 0x244) = *(s32 *)(p + 0x240);
            if (!(a & 4)) {
                *(s32 *)(p + 0x260) = 0;
            }
            if (!(a & 0x20) && (*(u32 *)(p + 0x818) & 0x200000)) {
                fn_8001C1B8(p, -0x20, 0);
            }
            *(s32 *)(p + 0x818) = 1;
            *(s32 *)(p + 0x264) = 0;
            chrSetForm(p, 0);
            cmdClear((s16 *)p);
            chrClearSpAtk(p);
            chrClearThrow(p);
            chrClearJpAtk(p);
        }
    }
}

s32 chrCanAutoGuard(u8 *arg0) {
    extern s32 inputCheckGuard(void *, s32);
    extern void inputResetGuard(void *);
    extern s16 dbgOptions[];
    extern s32 chrAutoGuardCount;
    s32 r;
    u8 *p;
    s32 v;
    if (*(u32 *)(arg0 + 0x124) & 0x02000000) {
        return -1;
    }
    if (!(*(u32 *)(arg0 + 0x120) & 0x400000) && ((*(u32 *)(arg0 + 0x120) & 0x10000000) || (*(u32 *)(arg0 + 0x124) & 0x40000000))) {
        return -1;
    }
    chrAutoGuardCount++;
    r = inputCheckGuard(arg0, 0);
    if (r != 0) {
        p = *(u8 **)(arg0 + 0x38);
        if ((*(u32 *)(p + 0x120) & 0x80000000) &&
            (v = *(s32 *)(p + 0x270)) >= 0 &&
            v < dbgOptions[0x31] * *(s32 *)(p + 0x218) &&
            *(s32 *)(p + 0x274) <= 0 &&
            (*(f32 *)(arg0 + 0x1A4) < 35.0 || (*(u32 *)(p + 0x12C) & 0x02000000))) {
            if (!(*(u32 *)(arg0 + 0x120) & 0x400000) && r != 2) {
                inputResetGuard(arg0);
                return -1;
            }
            if (*(s32 *)(p + 0x27C) == 0) {
                return -1;
            }
            return 0;
        }
        inputResetGuard(arg0);
    }
    return -1;
}

void chrUpdateGuardFlags(u8 *arg0) {
    extern s32 lbl_801FF520;
    if (*(s32 *)((u8 *)&gameWork + 0x68C) != 0) {
        if (*(u32 *)((u8 *)optionData + 0x54) & 0x100) return;
    }
    if (!(*(u16 *)(arg0 + 0x36E) & 0x400)) return;
    if (*(u32 *)(arg0 + 0x128) & 0x01000000) return;
    if (!(*(u32 *)(arg0 + 0x124) & 0x1000)) return;
    if (*(u32 *)(arg0 + 0x124) & 0x400) return;
    if (*(u16 *)(arg0 + 0x36E) & 0x80) {
        if ((*(u32 *)(arg0 + 0x11C) & 1) || (lbl_801FF520 & 2)) {
            *(u32 *)(arg0 + 0x124) |= 2;
        }
        *(u32 *)(arg0 + 0x124) |= 1;
        return;
    }
    if (!(lbl_801FF520 & 1)) {
        *(u32 *)(arg0 + 0x124) |= 1;
    }
}

s32 chrChooseGuard(u8 *arg0) {
    s32 v;
    u8 *p;
    s32 *q;
    s32 r;
    chrUpdateGuardFlags(arg0);
    v = chrCanAutoGuard(arg0);
    if (v == 0) {
        *(u32 *)(arg0 + 0x134) &= ~0x20;
        *(s32 *)(arg0 + 0x2B8) = 0;
        if (*(u32 *)(*(u8 **)(arg0 + 0x38) + 0x134) & 0x800) {
            *(s32 *)(arg0 + 0x2B8) = *(s32 *)(arg0 + 0x2B8) + 1;
        }
        q = (s32 *)(*(u8 **)(arg0 + 0x38) + 0x13C);
        if (*q >= 0) {
            *q = -1;
        }
        p = *(u8 **)(arg0 + 0x38);
        if (*(s32 *)(p + 0x278) != 0) {
            *(u32 *)(arg0 + 0x134) |= 8;
        } else {
            r = *(s32 *)(p + 0x280);
            if (__abs(r) <= 0x2AAA || __abs(r) >= 0x5555) {
                *(u32 *)(arg0 + 0x134) &= ~8;
            }
        }
        if (*(u32 *)(arg0 + 0x120) & 0x800) {
            if (!*(f32 *)(arg0 + 0x1C0)) {
                *(f32 *)(arg0 + 0x1C0) = -0.048828125f;
            }
            v = 0x25;
        } else {
            v = 0x24;
        }
        if (!(*(u32 *)(arg0 + 0x20) & 0xF) && *(s32 *)(arg0 + 0x21C) != v) {
            *(s32 *)(arg0 + 0x264) += 0x168;
        }
    }
    return v;
}

s32 chrChooseThrow(u8 *p, s32 arg1) {
    if (PF(0x134, u32) & 0x400000) {
        PF(0x134, u32) &= ~0x400000;
        PF(0x134, u32) &= ~0x81000;
        PF(0x124, u32) &= ~0x2000004;
        chrNextCommand = PF(0x7DC, s16);
        PF(0x7DC, s16) = -1;
        PF(0x7E4, s16) = -1;
        chrClearSpAtk(p);
        cmdClear((s16 *)p);
        return chrNextCommand + 0x2090;
    }
    if (PF(0x134, u32) & 0x800000) {
        PF(0x2AC, s32) = 0;
        PF(0x2B0, s32) = 0;
        PF(0x134, u32) &= ~0x800000;
        PF(0x134, u32) &= ~0x81000;
        if (PF(0x134, u32) & 0x8000) {
            chrEndBeast(p, 0, 0);
        } else {
            chrClearSpAtk(p);
            cmdClear((s16 *)p);
        }
        fn_8001C1B8(p, -10, 0);
        return PF(0x7E6, s16) + 0x10E0;
    }
    if (PF(0x120, u32) & 0x40000000) {
        if (PF(0x134, u32) & 0x4000000) {
            PF(0x134, u32) &= ~0x4000000;
            PF(0x2A4, s32) = PF(0x218, s32) * 0x26;
            chrClearSpAtk(p);
            chrClearThrow(p);
            chrClearJpAtk(p);
            return 0x7F;
        }
        if (PF(0x134, u32) & 0x80000) {
            PF(0x134, u32) &= ~0x80000;
            chrNextAction = PF(0x22C, s32);
            return chrNextAction;
        }
        if (!(*(u32 *)(*(u8 **)(p + 0x38) + 0x120) & 0x100000) && (PF(0x124, u32) & 0x4000000)) {
            return -2;
        }
        PF(0x124, u32) &= ~0x4000000;
        return PF(0x21C, s32);
    }
    if (PF(0x120, u32) & 0x100000) {
        if (PF(0x2B0, s32) != 0) {
            PF(0x2B0, s32) -= 0x100;
            if (PF(0x2B0, s32) < 0) {
                PF(0x2B0, s32) = 0;
            }
        }
        if (PF(0x134, u32) & 0x4000000) {
            PF(0x134, u32) &= ~0x4000000;
            PF(0x2A4, s32) = PF(0x218, s32) * 0x26;
            chrClearSpAtk(p);
            chrClearThrow(p);
            chrClearJpAtk(p);
            return 0x7E;
        }
        if (PF(0x134, u32) & 0x80000) {
            PF(0x134, u32) &= ~0x80000;
            chrNextAction = PF(0x22C, s32);
            return chrNextAction;
        }
        if (PF(0x124, u32) & 0x4000000) {
            if (!(PF(0x130, u32) & 0x80000)) {
                PF(0x124, u32) &= ~0x4000000;
            } else {
                PF(0x120, u32) &= ~0x100000;
                return -2;
            }
        }
        return PF(0x21C, s32);
    }
    if (PF(0x818, u32) & 0x1000000) {
        if (PF(0x124, u32) & 0x4000000) {
            if (!(PF(0x130, u32) & 0x80000)) {
                PF(0x124, u32) &= ~0x4000000;
            } else {
                return -2;
            }
        }
    }
    return -2;
}

s32 chrChooseDamage(u8 *arg0, s32 arg1) {
    extern void hitSpeedUki(u8 *, u8 *);
    extern void hitSpeedKoro(u8 *, u8 *);
    extern void hitSpeedButt(u8 *, u8 *);
    extern void hitSpeedTata(u8 *, u8 *);
    extern s32 gaugeExists(void *);
    u32 *w = (u32 *)arg0;
    if (!(w[0x124 / 4] & 0x4000000)) {
        return -2;
    }
    w[0x124 / 4] &= ~0x4000000;
    w[0x134 / 4] &= 0xFFF7EFFF;
    w[0x220 / 4] = -1;
    fn_8002B078(arg0);
    if (w[0x134 / 4] & 0x8000) {
        chrEndBeast(arg0, 0, 0);
    } else {
        chrClearSpAtk(arg0);
    }
    fn_8001C1B8(arg0, -0x100, 0);
    if (w[0x130 / 4] & 0x200000) {
        if (w[0x120 / 4] & 0x20000) {
            chrNextAction = 0x69;
            return 0x69;
        }
        if (w[0x120 / 4] & 0x10000) {
            chrNextAction = 0x6A;
            return 0x6A;
        }
    }
    if (w[0] & 0x10) {
        w[0x124 / 4] &= ~0x200000;
        if (w[0x130 / 4] & 0x800) {
            w[0x130 / 4] |= 0x80000;
            hitSpeedUki((u8 *)w[0x38 / 4], arg0);
        } else if (w[0x130 / 4] & 0x100) {
            w[0x130 / 4] |= 0x80000;
            hitSpeedUki((u8 *)w[0x38 / 4], arg0);
        } else if (w[0x130 / 4] & 0x2000) {
            w[0x130 / 4] |= 0x80000;
            hitSpeedKoro((u8 *)w[0x38 / 4], arg0);
        } else if (w[0x130 / 4] & 0x400) {
            w[0x130 / 4] |= 0x80000;
            hitSpeedButt((u8 *)w[0x38 / 4], arg0);
        } else if (w[0x130 / 4] & 0x4000) {
            w[0x130 / 4] |= 0x80000;
            hitSpeedTata((u8 *)w[0x38 / 4], arg0);
        } else {
            if ((w[0x20 / 4] & 0xF0)
                && ((w[0] & 0x4000) || gaugeExists(arg0) == 0 || (s32)w[0x20 / 4] / 16 == 3)
                && (*(s32 *)((u8 *)&gameWork + 0x68C) == 0 || !(*(u32 *)((u8 *)optionData + 0x54) & 0x3000))) {
                chrEndBeast(arg0, 0x10, 0);
            }
            w[0x220 / 4] = -1;
            chrNextAction = 0x6C;
            return 0x6C;
        }
    }
    if (((w[0x130 / 4] & 0x200000) || ((w[0x130 / 4] & 0x80000) && (w[0x130 / 4] & 0x6D00)) || (w[0x130 / 4] & 0x400))
        && (w[0x20 / 4] & 0xF0) && gaugeExists(arg0) == 0) {
        chrEndBeast(arg0, 0, 0);
    }
    if (w[0x130 / 4] & 0x100000) {
        chrNextAction = 0x6B;
        return 0x6B;
    }
    if ((w[0x130 / 4] & 3) == 2 && !(*(u16 *)(arg0 + 0x37A) & 0x80)) {
        chrNextAction = 0x45;
    } else if (w[0x120 / 4] & 0x30) {
        if (w[0x130 / 4] & 0x10000) {
            chrNextAction = 0x44;
        } else if (w[0x130 / 4] & 0x60000) {
            chrNextAction = 0x43;
        }
    } else if (w[0x130 / 4] & 0x10000) {
        chrNextAction = 0x42;
    } else if (w[0x130 / 4] & 0x20000) {
        chrNextAction = 0x41;
    } else if (w[0x130 / 4] & 0x40000) {
        chrNextAction = 0x40;
    }
    if (w[0x130 / 4] & 0x100) {
        if (w[0x124 / 4] & 0x100000) {
            switch (w[0x130 / 4] & 0xC) {
            case 8: chrNextAction = 0x59; break;
            case 4: chrNextAction = 0x58; break;
            }
        } else {
            switch (w[0x130 / 4] & 0xC) {
            case 4: chrNextAction = 0x59; break;
            case 8: chrNextAction = 0x58; break;
            }
        }
    }
    if (w[0x130 / 4] & 0x200) {
        switch ((s32)(w[0x130 / 4] & 3)) {
        case 2: chrNextAction = 0x53; break;
        default: chrNextAction = 0x4F; break;
        }
    }
    if (w[0x130 / 4] & 0x400) {
        if (w[0x130 / 4] & 0x80000) {
            switch ((s32)(w[0x130 / 4] & 3)) {
            case 2: chrNextAction = 0x51; break;
            default: chrNextAction = 0x50; break;
            }
        } else {
            switch (w[0x130 / 4] & 0xC) {
            case 4: chrNextAction = 0x84; break;
            case 8: chrNextAction = 0x85; break;
            }
            switch (w[0x130 / 4] & 3) {
            case 1: chrNextAction = 0x88; break;
            case 2: chrNextAction = 0x89; break;
            }
        }
    }
    if (w[0x130 / 4] & 0x800) {
        if (w[0x130 / 4] & 0x80000) {
            chrNextAction = 0x5B;
        } else {
            switch ((s32)(w[0x130 / 4] & 3)) {
            case 2: chrNextAction = 0x82; break;
            default: chrNextAction = 0x80; break;
            }
        }
    }
    if (w[0x130 / 4] & 0x1000) {
        switch (w[0x130 / 4] & 0xC) {
        case 4: chrNextAction = 0x5F; break;
        case 8: chrNextAction = 0x5E; break;
        }
        if (w[0x124 / 4] & 0x100000) {
            chrNextAction = 0x53;
        }
    }
    if (w[0x130 / 4] & 0x2000) {
        if (w[0x130 / 4] & 0x80000) {
            switch (w[0x130 / 4] & 0xC) {
            case 4: chrNextAction = 0x55; break;
            case 8: chrNextAction = 0x56; break;
            }
            switch ((s32)(w[0x130 / 4] & 3)) {
            case 1: chrNextAction = 0x60; break;
            }
        } else {
            switch (w[0x130 / 4] & 0xC) {
            case 4: chrNextAction = 0x87; break;
            case 8: chrNextAction = 0x86; break;
            }
            switch (w[0x130 / 4] & 3) {
            case 1: chrNextAction = 0x8C; break;
            case 2: chrNextAction = 0x8D; break;
            }
        }
    }
    if (w[0x130 / 4] & 0x4000) {
        if (w[0x130 / 4] & 0x80000) {
            switch ((s32)(w[0x130 / 4] & 3)) {
            case 2: chrNextAction = 0x57; break;
            default: chrNextAction = 0x54; break;
            }
        } else {
            switch ((s32)(w[0x130 / 4] & 3)) {
            case 2: chrNextAction = 0x83; break;
            default: chrNextAction = 0x81; break;
            }
        }
    }
    return chrNextAction;
}

s32 chrChooseGuardReaction(u8 *a, s32 arg1) {
    extern s32 chrNextAction;
    extern s32 lbl_801FF520;
    extern s16 dbgOptions[];
    extern s32 chrStartHyper(void *, s32);
    extern s32 chrCanAutoGuard(void *);
    extern void chrUpdateGuardFlags(void *);
    extern s32 chrChooseGuard(void *);
    extern void cmdClear(void *);
    extern void chrClearSpAtk(void *);
    u8 *t;
    s32 r;
    if (!(F5A4(u32, 0x120) & 0x80000000)) {
        if (F5A4(u32, 0x124) & 0x02000000) {
            F5A4(s32, 0x21C) = 0x30;
            F5A4(s32, 0x220) = -1;
            F5A4(s32, 0x2A0) = 0;
            if (F5A4(u32, 0x120) & 0x800) {
                if (!F5A4(f32, 0x1C0)) {
                    F5A4(f32, 0x1C0) = -0.048828125f;
                }
                if (F5A4(u32, 0x124) & 4) {
                    chrNextAction = 0x34;
                } else {
                    chrNextAction = 0x33;
                }
            } else if (F5A4(u32, 0x124) & 4) {
                if (F5A4(u32, 0x120) & 0x10) {
                    chrNextAction = 0x38;
                } else if (F5A4(u32, 0x130) & 0x40000) {
                    chrNextAction = 0x36;
                } else {
                    chrNextAction = 0x37;
                }
            } else if (F5A4(u32, 0x120) & 0x10) {
                chrNextAction = 0x32;
            } else if (F5A4(u32, 0x130) & 0x40000) {
                chrNextAction = 0x30;
            } else {
                chrNextAction = 0x31;
            }
        } else if (F5A4(u32, 0x120) & 0x400000) {
            if (F5A4(s32, 0x238) >= F5A4(s32, 0x218) * 4) {
                if (F5A4(s32, 0x2B8) > 0 && chrCanAutoGuard(a) >= 0) {
                    F5A4(u32, 0x134) |= 0x20;
                }
                t = F5A4(u8 *, 0x38);
                if (*(u32 *)(t + 0x134) & 0x800) {
                    if ((F5A4(u32, 0x134) & 0x20) && *(s32 *)(t + 0x27C) != 0) {
                        F5A4(u32, 0x134) &= ~0x20;
                        if (*(s32 *)(F5A4(u8 *, 0x38) + 0x13C) >= 0) {
                            *(s32 *)(F5A4(u8 *, 0x38) + 0x13C) = -1;
                        }
                        if (!(F5A4(u32, 0x20) & 0xF)) {
                            F5A4(s32, 0x264) += 0x168;
                        }
                        F5A4(s32, 0x220) = -1;
                        chrNextAction = 0x24;
                        return 0x24;
                    }
                }
            }
            t = F5A4(u8 *, 0x38);
            if (*(u32 *)(t + 0x134) & 0x800) {
                if (F5A4(s32, 0x238) < dbgOptions[0x32] * F5A4(s32, 0x218) && F5A4(s32, 0x2B8) > 0 && *(s32 *)(t + 0x27C) != 0) {
                    F5A4(u32, 0x134) &= ~0x20;
                    if (*(s32 *)(F5A4(u8 *, 0x38) + 0x13C) >= 0) {
                        *(s32 *)(F5A4(u8 *, 0x38) + 0x13C) = -1;
                    }
                    F5A4(s32, 0x220) = -1;
                    chrNextAction = 0x24;
                    return 0x24;
                }
                F5A4(s32, 0x2B8) += 1;
            }
            if (F5A4(s32, 0x238) >= dbgOptions[0x32] * F5A4(s32, 0x218)) {
                F5A4(s32, 0x140) = 0;
            }
            if (F5A4(s32, 0x238) >= dbgOptions[0x33] * F5A4(s32, 0x218)) {
                if (!(F5A4(u32, 0x120) & 0x800)) {
                    chrUpdateGuardFlags(a);
                    if (lbl_801FF520 & 4) {
                        return 1;
                    }
                    if (lbl_801FF520 & 1) {
                        return 1;
                    }
                    if (lbl_801FF520 & 8) {
                        return 0xB;
                    }
                    if (lbl_801FF520 & 2) {
                        return 3;
                    }
                }
                return -2;
            }
            return -1;
        }
        F5A4(u32, 0x124) &= 0xFDFFFFFB;
        if (F5A4(s32, 0x238) > F5A4(s32, 0x218) * 2 && chrStartHyper(a, 0) != 0) {
            chrClearSpAtk(a);
            cmdClear(a);
            return 0xBE;
        }
        if ((F5A4(u32, 0x818) & 0x20) && F5A4(s32, 0x238) == F5A4(s32, 0x218) * 5) {
            if (F5A4(u32, 0x120) & 0x10) {
                chrNextAction = 0xB;
            } else {
                chrNextAction = 1;
            }
            return chrNextAction;
        }
        F5A4(s32, 0x2A0) += F5A4(s32, 0x218);
        if (F5A4(s32, 0x21C) != 0x35 && F5A4(s32, 0x21C) != 0x3F) {
            r = chrChooseGuard(a);
            if (r >= 0) {
                chrNextAction = r;
            }
            return chrNextAction;
        }
        if (F5A4(u32, 0x128) & 0x04000000) {
            F5A4(u32, 0x124) |= 1;
            return chrNextAction;
        }
        goto done;
    }
    F5A4(u32, 0x124) &= 0xFDFFFFFB;
    F5A4(u32, 0x124) |= 1;
done:
    return -2;
}

s32 chrChooseUki(u8 *p, s32 arg1) {
    u8 *t;
    f64 d;
    s32 v;
    if (!(PF(0x120, u32) & 0x800)) {
        return chrNextAction;
    }
    if (PF(0x1BC, f32) < -0.5 && (PF(0x120, u32) & 0x20000)) {
        t = *(u8 **)(*(u8 **)(p + 0x108) + 0x38);
        d = 4.0 + PF(0x154, f32);
        if (*(f32 *)(*(u8 **)(t + 0xC9C) + 0x60) < d || *(f32 *)(*(u8 **)(t + 0xEB8) + 0x60) < d) {
            if (PF(0x120, u32) & 0x4000000) {
                v = PF(0x22C, s32);
                chrNextAction = v;
                return v;
            }
            if (PF(0x21C, s32) != 0x5A) {
                chrNextAction = 0x5A;
                return 0x5A;
            }
        }
    }
    if (PF(0x2A0, s32) > 0) {
        PF(0x2A0, s32) = PF(0x2A0, s32) - PF(0x218, s32);
        if (PF(0x2A0, s32) < 0) {
            PF(0x2A0, s32) = 0;
        }
    }
    if (PF(0x124, u32) & 0x80000) {
        if ((PF(0x124, u32) & 0x1000000) && !(PF(0x128, u32) & 0x20000000)) {
            if (*(f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(p + 0x108) + 0x38) + 0x2C4) + 0x60) > 10.0 + PF(0x154, f32)) {
                if (PF(0x1C4, s32) == 0x800) {
                    chrNextAction = 0x61;
                } else {
                    chrNextAction = 0x62;
                }
            } else {
                chrNextAction = 0x8A;
            }
            return chrNextAction;
        }
        return -2;
    }
    if (PF(0x120, u32) & 0x4000000) {
        if ((PF(0x124, u32) & 0x1000000) && !(PF(0x128, u32) & 0x20000000) && (!(PF(0, u32) & 0x10) || !(PF(0, u32) & 0x4000))) {
            if (*(f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(p + 0x108) + 0x38) + 0x2C4) + 0x60) > 10.0 + PF(0x154, f32)) {
                if (PF(0x1C4, s32) == 0x800) {
                    chrNextAction = 0x61;
                } else {
                    chrNextAction = 0x62;
                }
            } else {
                chrNextAction = 0x8A;
            }
            return chrNextAction;
        }
    } else if (PF(0x21C, s32) != 0x22 && (0.0f != PF(0x1D4, f32) || __fabs(PF(0x1C8, f32)) >= 0.3125) && (PF(0x124, u32) & 0x1000000) && !(PF(0x128, u32) & 0x20000000)) {
        if (*(f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(p + 0x108) + 0x38) + 0x2C4) + 0x60) > 10.0 + PF(0x154, f32)) {
            if (PF(0x1C4, s32) == 0x800) {
                chrNextAction = 0x61;
            } else {
                chrNextAction = 0x62;
            }
        } else {
            chrNextAction = 0x8A;
        }
        return chrNextAction;
    }
    if (PF(0x2A0, s32) == 0 && !(PF(0x124, u32) & 0x80000)) {
        u16 h;
        s32 m;
        if (PF(0x298, s32) > 0) {
            PF(0x298, s32) = 0;
        }
        h = PF(0x370, u16);
        m = h & 0x270;
        if (m != 0) {
            if (*(f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(p + 0x108) + 0x38) + 0x2C4) + 0x60) < 9.0 + PF(0x154, f32)) {
                chrNextAction = 0x3E;
                return 0x3E;
            }
            if (lbl_801FF520 != 0 && (h & 0x200)) {
                PF(0x1BC, f32) = 0.390625f;
                chrNextAction = 0x3F;
                return 0x3F;
            }
            if (m != 0) {
                chrNextAction = 0x3D;
                return 0x3D;
            }
        }
    }
    return -2;
}

s32 chrChooseGetUp(S1FCFC *arg0, s32 arg1) {
    s32 var_r5;
    if (arg0->actionFlags & 0x08000000) {
        return chrNextAction;
    }
    arg0->stateFlags |= 0x8000;
    if (arg0->downTime > 0) {
        arg0->downTime = arg0->downTime - arg0->rate;
        if (arg0->downTime < 0) {
            arg0->downTime = 0;
        }
        if (arg0->padPressed & 0x7F) {
            if (arg0->downTime != 0) {
                arg0->downTime = arg0->downTime - arg0->rate;
            }
            if (arg0->downTime < 0) {
                arg0->downTime = 0;
            }
        }
        if ((arg0->downTime < 0xF00) && (arg0->padRecent & 0x20)) {
            arg0->effectFlags |= 0x10000;
        }
    } else if (arg0->downTime == 0) {
        var_r5 = lbl_801FF520;
        if (arg0->padHeld & 0x100) {
            var_r5 = lbl_801FF520 & ~0xC;
            if (lbl_801FF520 & 4) {
                var_r5 |= 8;
            }
            if (lbl_801FF520 & 8) {
                var_r5 |= 4;
            }
        }
        if (arg0->actionFlags & 0x20000) {
            if (arg0->effectFlags & 0x10000) {
                chrNextCommand = 0x1E;
            } else {
                switch (var_r5) {
                case 4: chrNextAction = 0x76; break;
                case 8: chrNextAction = 0x75; break;
                case 1: chrNextAction = 0x73; break;
                case 2: chrNextAction = 0x74; break;
                default: chrNextAction = 0x71; break;
                }
            }
        } else if (arg0->effectFlags & 0x10000) {
            chrNextCommand = 0x1F;
        } else {
            switch (var_r5) {
            case 4: chrNextAction = 0x7C; break;
            case 8: chrNextAction = 0x7B; break;
            case 1: chrNextAction = 0x79; break;
            case 2: chrNextAction = 0x7A; break;
            default: chrNextAction = 0x77; break;
            }
        }
    }
    return -2;
}

s32 chrChooseJump(u8 *arg0, s32 arg1) {
    extern s32 chrChooseGuard();
    u32 f = *(u32 *)(arg0 + 0x120);
    if (!(f & 0x40)) {
        switch (f & 0x2800) {
        case 0:
            *(u32 *)(arg0 + 0x124) |= 0x4000;
            break;
        case 0x2000:
            *(u32 *)(arg0 + 0x124) |= 0x4000;
            {
                s32 r = chrChooseGuard();
                if (r >= 0) return r;
            }
            break;
        case 0x800:
        case 0x2800:
            if (!(f & 0x4000)) {
                s32 r;
                *(u32 *)(arg0 + 0x124) |= 0x4000;
                r = chrChooseGuard();
                if (r >= 0) return r;
            }
            break;
        }
    }
    return -2;
}

s32 chrChooseSlant(u8 *arg0) {
    extern s32 chrChooseGuard();
    extern s32 lbl_801FF520;
    extern s32 chrNextAction;
    s32 r;
    u32 f;
    f32 z;
    u32 *fp = (u32 *)(arg0 + 0x124);
    u8 *p = arg0;
    *fp |= 0x10000000;
    *fp |= 0x4000;
    r = chrChooseGuard();
    if (r >= 0) return r;
    if (*(u16 *)(p + 0x370) & 0x200) return 1;
    f = *(u16 *)(p + 0x36E);
    if (!(f & 0x1800) && (!(f & 0x200) || !(f & 0x70))) return 1;
    if ((f & 0x200) && (f & 0x70) && !(lbl_801FF520 & 0xC)) {
        chrNextAction = 0x39;
        return 0x39;
    }
    *(s32 *)(p + 0x1D0) = ((*(s32 *)(p + 0x190) + *(s32 *)(p + 0x19C)) << 16) >> 16;
    *(f32 *)(p + 0x1D8) = z = 0.0f;
    *(f32 *)(p + 0x1D4) = z;
    if (lbl_801FF520 & 3) *(f32 *)(p + 0x1D4) = 0.15f;
    if (lbl_801FF520 & 2) *(s32 *)(p + 0x1D0) += 0x8000;
    if (lbl_801FF520 & 0x100) *(s32 *)(p + 0x1D0) += 0x8000;
    r = *(s32 *)(p + 0x21C);
    if (r == 0x1F && (*(u16 *)(p + 0x370) & 0x1000)) return 0x1E;
    if (r == 0x1E && (*(u16 *)(p + 0x370) & 0x800)) return 0x1F;
    return -2;
}

s32 chrChooseQuick(void *arg0, s32 arg1) {
    s32 chrChooseGuard();
    extern s32 chrNextAction;
    extern s32 lbl_801FF520;
    s32 temp_r3;
    s32 temp_r4;

    temp_r4 = M2C_FIELD(arg0, s32 *, 0x120);
    if (temp_r4 & 8) {
        if (temp_r4 & 2) {
            switch ((s32) lbl_801FF520) {           /* irregular */
            case 1:
                break;
            case 4:
                chrNextAction = 0x1A;
                break;
            case 5:
                chrNextAction = 0x1B;
                break;
            case 6:
                chrNextAction = 0x1C;
                break;
            default:
                chrNextAction = 6;
                break;
            }
            if (M2C_FIELD(arg0, s32 *, 0x124) & 0x01000000) {
                chrNextAction = 6;
            }
        }
        M2C_FIELD(arg0, s32 *, 0x124) = (s32) (M2C_FIELD(arg0, s32 *, 0x124) | 0x4000);
    } else if ((s32) lbl_801FF520 != 1) {
        M2C_FIELD(arg0, s32 *, 0x224) = 6;
    }
    if (M2C_FIELD(arg0, u16 *, 0x370) & 0x200) {
        chrNextAction = 0x3C;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x21C) == 6) {
        temp_r3 = chrChooseGuard();
        if (temp_r3 >= 0) {
            return temp_r3;
        }
    }
    return -2;
}

s32 chrChooseNeutral(u8 *arg0, s32 arg1) {
    extern s32 chrChooseGuard();
    extern s32 chrStartHyper();
    extern void chrRequestForm();
    extern s32 gaugeIsReady();
    extern void chrClearSpAtk();
    extern void cmdClear();
    extern s32 chrNextAction;
    extern s32 lbl_801FF520;
    extern s32 lbl_801FF528;
    u8 *p = arg0;
    s32 r;
    *(u32 *)(p + 0x124) |= 0x10000000;
    if (*(u32 *)(p + 0x128) & 1) {
        return -2;
    }
    if (*(f32 *)(p + 0x180) - *(f32 *)(p + 0x154) > 1.0 && !(*(u32 *)(p + 0x120) & 0x40101800)) {
        *(u32 *)(p + 0x124) &= ~0x10000000;
        *(s32 *)(p + 0x21C) = 0x22;
        *(s32 *)(p + 0x220) = -1;
        return chrNextAction;
    }
    chrNextAction = 1;
    if (*(s32 *)(p + 0x2A4) > 0) {
        return 1;
    }
    if (*(s32 *)(p + 0x298) > 0) {
        *(s32 *)(p + 0x298) = 0;
    }
    *(u32 *)(p + 0x124) |= 0x4000;
    r = chrChooseGuard(p);
    if (r >= 0) {
        return r;
    }
    if (*(u16 *)(p + 0x36E) & 0x200) {
        if (chrStartHyper(p, 0) != 0) {
            chrClearSpAtk(p);
            cmdClear(p);
            return 0xBE;
        }
        if ((*(u16 *)(p + 0x376) & 0x40) && !(*(u32 *)(p + 0x20) & 0xF0)) {
            if (gaugeIsReady(p, 0) != 0) {
                chrClearSpAtk(p);
                cmdClear(p);
                chrRequestForm(p, 4);
                return 0xBE;
            }
            return 0xBD;
        }
    }
    if (*(u16 *)(p + 0x36E) & 0x80) {
        u8 *o = *(u8 **)(p + 0x38);
        if (o != NULL && ((*(u32 *)(p + 0x11C) & 1) || (lbl_801FF520 & 2))) {
            if ((*(u32 *)(o + 0x120) & 0x80000000) && *(s32 *)(o + 0x270) < *(s32 *)(o + 0x218) * 10 && *(s32 *)(o + 0x274) <= 0) {
                if (*(f32 *)(o + 0x1A4) <= 2500.0) {
                    if (lbl_801FF520 & 8) {
                        chrNextAction = 0x3B;
                    } else if (*(u32 *)(o + 0x12C) & 0x100) {
                        chrNextAction = 0x39;
                    } else {
                        chrNextAction = 0x3A;
                    }
                    if (*(u16 *)(p + 0x36E) & 0x200) {
                        return chrNextAction;
                    }
                    goto skip;
                }
            }
            if (*(u16 *)(p + 0x36E) & 0x200) {
                *(s32 *)(p + 0x220) = -1;
                if (lbl_801FF520 & 8) {
                    chrNextAction = 0x3B;
                } else {
                    chrNextAction = 0x39;
                }
                return chrNextAction;
            }
        }
skip:
        if (!(lbl_801FF520 & 0xA)) {
            return -2;
        }
    }
    switch (lbl_801FF520) {
    case 1:
        chrNextAction = 2;
        break;
    case 2:
        if (*(u32 *)(p + 0x124) & 0x100000) {
            *(s32 *)(p + 0x220) = -1;
        }
        chrNextAction = 3;
        break;
    case 8:
        chrNextAction = 0xB;
        break;
    case 9:
        chrNextAction = 0xD;
        break;
    case 10:
        if (*(u32 *)(p + 0x124) & 0x100000) {
            *(s32 *)(p + 0x220) = -1;
        }
        chrNextAction = 0xE;
        break;
    }
    switch (lbl_801FF528) {
    case 1:
        chrNextAction = 4;
        *(s32 *)(p + 0x224) = 5;
        break;
    case 2:
        chrNextAction = 7;
        break;
    case 8:
        chrNextAction = 0x11;
        break;
    }
    if (lbl_801FF520 & 4) {
        switch (lbl_801FF520 & 3) {
        case 1:
            chrNextAction = 0x13;
            return 0x13;
        case 2:
            chrNextAction = 0x13;
            return 0x13;
        default:
            chrNextAction = 0x13;
            return 0x13;
        }
    }
    if (*(u16 *)(p + 0x36E) & 0x1000) {
        chrNextAction = 0x1E;
        return 0x1E;
    }
    if (*(u16 *)(p + 0x36E) & 0x800) {
        chrNextAction = 0x1F;
        return 0x1F;
    }
    return -2;
}

extern s32 lbl_801FF524;

/* Leaves stance 3 when the fighter is free to act; TRUE if it did. */
static inline s32 leaveStance3(u8 *p) {
    extern s32 gaugeExists(void *);
    s32 ret = 0;
    s32 stance;
    if (PF(0x128, u32) & 0x810001) {
        return ret;
    }
    if (gaugeExists(p) != 0) {
        return ret;
    }
    if (PF(0x120, u32) & 0x80000000) {
        return ret;
    }
    stance = PF(0x20, s32) / 16;
    if (stance == 3) {
        ret = 1;
        fn_8001C1B8(p, -0x20, 0);
        chrEndBeast(p, 0x10, 0);
    }
    return ret;
}

/* Starts the queued special attack; its action, or negative if there is none. */
static inline s32 startQueuedAttack(u8 *p) {
    extern s32 chrTakeCommand(u8 *);
    chrNextCommand = chrTakeCommand(p);
    return chrNextCommand;
}

int chrChooseAttack(char *p, int arg1) {
    extern s32 gaugeIsReady(void *, s32);
    s32 canAct = 0;
    s32 canChain = 0;
    s32 action;

    if ((PF(0x120, u32) & 0x80000000) && PF(0x274, s32) == PF(0x218, s32) && !(PF(0x12C, u32) & 2) && !(PF(0x134, u32) & 0x8000)) {
        canAct = 1;
        if (PF(0x12C, u32) & 0x80000000) {
            canChain = 1;
        }
        if (PF(0x818, u32) & 0x10) {
            canChain = 1;
        }
        if ((PF(0x818, u32) & 0x800) && !(PF(0x12C, u32) & 0x2000)) {
            canChain = 1;
        }
    }
    if (((PF(0x20, s32) & 0xF0) || (PF(0x818, u32) & 0x100)) && (PF(0x120, u32) & 0x80000000) && PF(0x274, s32) >= PF(0x218, s32)
        && !(PF(0x124, u32) & 0x80) && !(PF(0x120, u32) & 0x800) && (*(u32 *)(PF(0x38, u8 *) + 0x120) & 0x2000080)
        && !(PF(0x120, u32) & 0x1000000) && !(PF(0x12C, u32) & 2) && !(PF(0x134, u32) & 0x8000) && (PF(0x370, u16) & 4)) {
        fn_8001C1B8(p, -0x20, 0);
        chrNextAction = 0x21;
        return 0x21;
    }
    if (PF(0x120, u32) & 0x40000) {
        return -2;
    }
    if (PF(0x120, u32) & 0x40) {
        return -2;
    }
    if (PF(0x120, u32) & 0x8000) {
        return -2;
    }
    if ((PF(0x120, u32) & 0x80000) && !(PF(0x120, u32) & 0x80000000)) {
        return -2;
    }
    if ((PF(0x120, u32) & 0x200) && (PF(0x120, u32) & 8)) {
        return -2;
    }
    if (PF(0x120, u32) & 0x1000000) {
        return -2;
    }
    if (PF(0x120, u32) & 0x80000000) {
        if (canAct && chrStartHyper(p, 0) != 0) {
            chrClearSpAtk((u8 *)p);
            cmdClear((s16 *)p);
            return 0xBE;
        }
        if (canChain) {
            if (((PF(0x376, u16) & 0x270) == 0x70 || (PF(0x376, u16) & 0x270) == 0x260 || (PF(0x376, u16) & 0x270) == 0x250) && !(PF(0x20, s32) & 0xF0)) {
                chrClearSpAtk((u8 *)p);
                cmdClear((s16 *)p);
                if (gaugeIsReady(p, 0) != 0) {
                    chrRequestForm(p, 4);
                    return 0xBE;
                }
                return 0xBD;
            }
            if (PF(0x504, s16) >= 0 && (PF(0x500, u32) & 0x20)) {
                if (leaveStance3((u8 *)p)) {
                    return -2;
                }
                action = startQueuedAttack((u8 *)p);
                if (action >= 0) {
                    return action;
                }
            }
        }
        if (PF(0x7D2, s16) != PF(0x7D4, s16) && PF(0x274, s32) > 0 && PF(0x274, s32) >= ((s16 *)(p + 0x7B2))[PF(0x7D2, s16)]) {
            if (leaveStance3((u8 *)p)) {
                return -2;
            }
            chrNextCommand = ((s16 *)(p + 0x792))[PF(0x7D2, s16)];
            if (PF(0x7D2, s16) == PF(0x7D6, s16)) {
                PF(0x7D6, s16) = -1;
            }
            PF(0x7D2, s16) = (PF(0x7D2, s16) + 1) % 16;
            PF(0x220, s32) = -1;
            return chrNextCommand + 0x8090;
        }
        if (PF(0x270, s32) > 0 && !(PF(0x124, u32) & 0x40080) && (PF(0x12C, u32) & 0x40000000) && (PF(0x12C, u32) & 0x2000) && (PF(0x370, u16) & 0x200)) {
            if (PF(0x134, u32) & 0x8000) {
                chrEndBeast((u8 *)p, 0, 0);
            } else {
                cmdClear((s16 *)p);
                chrClearSpAtk((u8 *)p);
                chrClearThrow(p);
                chrClearJpAtk(p);
            }
            if (PF(0x120, u32) & 0x10) {
                fn_8002B078(p);
                fn_8001C1B8(p, -0x20, 0);
                PF(0x2A4, s32) = 0xA00;
                chrNextAction = 0xB;
            } else {
                fn_8002B078(p);
                fn_8001C1B8(p, -0x20, 0);
                PF(0x2A4, s32) = 0xA00;
                chrNextAction = 1;
            }
        }
    } else if (PF(0x120, u32) & 0x1000) {
        if (!(PF(0x120, u32) & 0x40)) {
            if (!(PF(0x120, u32) & 0x2800) && PF(0x504, s16) >= 0) {
                if (leaveStance3((u8 *)p)) {
                    return -2;
                }
                action = startQueuedAttack((u8 *)p);
                if (action >= 0) {
                    return action;
                }
            }
            if (PF(0x7E8, u32) & 0x20000) {
                if (!(PF(0x120, u32) & 0x2800)) {
                    chrNextCommand = PF(0x7EC, s16);
                    PF(0x7EC, s16) = -1;
                }
            } else if (PF(0x7E8, u32) & 0x40000) {
                if ((PF(0x120, u32) & 0x2800) == 0x2000) {
                    PF(0x7EC, s16) = -1;
                }
            } else if (PF(0x120, u32) & 0x800) {
                if (*(f32 *)(*(u8 **)(*(u8 **)(PF(0x108, u8 *) + 0x38) + 0x2C4) + 0x60) > PF(0x154, f32) + PF(0x7F0, f32)) {
                    chrNextCommand = PF(0x7EC, s16);
                    PF(0x7EC, s16) = -1;
                }
            }
            switch ((s32)(PF(0x120, u32) & 0x2800)) {
            case 0:
                break;
            case 0x2000:
                break;
            case 0x800:
            case 0x2800:
                if ((PF(0x376, u16) & 0x40) && gaugeIsReady(p, 0) != 0 && !(PF(0x20, s32) & 0xF0)) {
                    chrRequestForm(p, 4);
                    return 0xBE;
                }
                break;
            }
        }
    } else if (PF(0x120, u32) & 0x400) {
        if (PF(0x120, u32) & 8) {
            if (!(PF(0x120, u32) & 2) || !(lbl_801FF520 & 1)) {
                goto standing;
            }
            if (lbl_801FF524 & 0x10) {
                chrNextCommand = 7;
            } else if (lbl_801FF524 & 0x20) {
                chrNextCommand = 0x17;
            } else if (PF(0x376, u16) & 0x40) {
                if (!(PF(0x20, s32) & 0xF0)) {
                    if (gaugeIsReady(p, 0) != 0) {
                        chrRequestForm(p, 4);
                        chrNextCommand = 0x27;
                        return 0xB7;
                    }
                } else {
                    chrNextCommand = 0x27;
                }
            }
        } else if (PF(0x120, u32) & 2) {
            if (lbl_801FF524 & 0x10) {
                chrNextCommand = 6;
            } else if (lbl_801FF524 & 0x20) {
                chrNextCommand = 0x16;
            } else if (lbl_801FF524 & 0x40) {
                chrNextCommand = 0x26;
            }
        }
    } else if (PF(0x120, u32) & 0x20) {
        if (lbl_801FF524 & 0x10) {
            chrNextCommand = 0xA;
        } else if (lbl_801FF524 & 0x20) {
            chrNextCommand = 0x1A;
        } else if (lbl_801FF524 & 0x40) {
            chrNextCommand = 0x2A;
        }
    } else {
standing:
        if (PF(0x504, s16) >= 0) {
            if (leaveStance3((u8 *)p)) {
                return -2;
            }
            action = startQueuedAttack((u8 *)p);
            if (action >= 0) {
                return action;
            }
        }
        if (lbl_801FF520 & 8) {
            if (PF(0x124, u32) & 0x400000) {
                if (lbl_801FF524 & 0x10) {
                    chrNextCommand = 0xC;
                } else if (lbl_801FF524 & 0x20) {
                    chrNextCommand = 0x1C;
                } else if (lbl_801FF524 & 0x40) {
                    chrNextCommand = 0x2C;
                }
            } else if (lbl_801FF520 & 1) {
                if (lbl_801FF524 & 0x10) {
                    chrNextCommand = 4;
                } else if (lbl_801FF524 & 0x20) {
                    chrNextCommand = 0x14;
                } else if (lbl_801FF524 & 0x40) {
                    chrNextCommand = 0x24;
                }
            } else if (lbl_801FF520 & 2) {
                if (lbl_801FF524 & 0x10) {
                    chrNextCommand = 5;
                } else if (lbl_801FF524 & 0x20) {
                    chrNextCommand = 0x15;
                } else if (lbl_801FF524 & 0x40) {
                    chrNextCommand = 0x25;
                }
            } else {
                if (lbl_801FF524 & 0x10) {
                    chrNextCommand = 3;
                } else if (lbl_801FF524 & 0x20) {
                    chrNextCommand = 0x13;
                } else if (lbl_801FF524 & 0x40) {
                    chrNextCommand = 0x23;
                }
            }
            if ((PF(0x124, u32) & 0x800) && PF(0x1A4, f32) < 25.0 && (PF(0x376, u16) & 8)) {
                if (lbl_801FF524 & 0x10) {
                    chrNextCommand = 0x30;
                } else if (lbl_801FF524 & 0x20) {
                    chrNextCommand = 0x31;
                } else if (lbl_801FF524 & 0x40) {
                    chrNextCommand = 0x32;
                }
            }
        } else {
            if (PF(0x124, u32) & 0x400000) {
                if (lbl_801FF524 & 0x10) {
                    chrNextCommand = 0xB;
                } else if (lbl_801FF524 & 0x20) {
                    chrNextCommand = 0x1B;
                } else if (lbl_801FF524 & 0x40) {
                    chrNextCommand = 0x2B;
                }
            } else if (lbl_801FF520 & 1) {
                if (lbl_801FF524 & 0x10) {
                    chrNextCommand = 1;
                } else if (lbl_801FF524 & 0x20) {
                    chrNextCommand = 0x11;
                } else if (lbl_801FF524 & 0x40) {
                    chrNextCommand = 0x21;
                }
            } else if (lbl_801FF520 & 2) {
                if (lbl_801FF524 & 0x10) {
                    chrNextCommand = 2;
                } else if (lbl_801FF524 & 0x20) {
                    chrNextCommand = 0x12;
                } else if (lbl_801FF524 & 0x40) {
                    chrNextCommand = 0x22;
                }
            } else {
                if (lbl_801FF524 & 0x10) {
                    chrNextCommand = 0;
                } else if (lbl_801FF524 & 0x20) {
                    chrNextCommand = 0x10;
                } else if (lbl_801FF524 & 0x40) {
                    chrNextCommand = 0x20;
                }
            }
        }
        if (chrStartHyper(p, 0) != 0) {
            chrClearSpAtk((u8 *)p);
            cmdClear((s16 *)p);
            return 0xBE;
        }
        if ((PF(0x376, u16) & 0x40) && !(PF(0x20, s32) & 0xF0)) {
            chrClearSpAtk((u8 *)p);
            cmdClear((s16 *)p);
            if (gaugeIsReady(p, 0) != 0) {
                chrRequestForm(p, 4);
                return 0xBE;
            }
            return 0xBD;
        }
    }
    return -2;
}

extern s32 chrNextCommand;
extern void inputClear(void *);
extern s32 lbl_801FF524, lbl_801FF528, lbl_801FF52C;
s32 fn_80047FFC(s32);

static inline s32 checkPendingAttack(u8 *p) {
    extern s32 chrChooseGuard();
    s32 r;
    if (!(PF(0x134, u32) & 0x80000)) {
        return -2;
    }
    PF(0x134, u32) &= ~0x80000;
    if ((PF(0x120, u32) & 0x3000) == 0x3000) {
        PF(0x124, u32) |= 0x4000;
        r = chrChooseGuard(p);
        if (r >= 0) {
            return r;
        }
    }
    return PF(0x22C, s32);
}

static inline f32 getHeightAboveGround(u8 *p) {
    return PF(0x180, f32) - PF(0x154, f32);
}

static inline s32 getNextAction(void) {
    if (chrNextCommand >= 0) {
        return chrNextCommand + 0x90;
    }
    return chrNextAction;
}

s32 chrChooseAction(void *arg0, s32 arg1) {
    extern s32 chrChooseSlant();
    u8 *p = (u8 *)arg0;
    s32 r;
    u32 f;

    chrNextAction = -1;
    chrNextCommand = -1;
    if (PF(0, u32) & 8) {
        chrClearSpAtk(p);
        cmdClear((s16 *)p);
        chrClearJpAtk(p);
        inputClear(p);
    }
    lbl_801FF520 = PF(0x36E, u16) & 0xF;
    lbl_801FF528 = PF(0x378, u16) & 0xF;
    if (PF(0x20, u32) & 0xF0) {
        lbl_801FF524 = PF(0x376, u16) & 0x2F0;
        lbl_801FF52C = PF(0x370, u16) & 0x2F0;
    } else {
        lbl_801FF524 = PF(0x376, u16) & 0x2B0;
        lbl_801FF52C = PF(0x370, u16) & 0x2B0;
    }
    if (!(PF(0x20, u32) & 0xF0)) {
        lbl_801FF524 &= ~0x40;
        lbl_801FF52C &= ~0x40;
    }
    if (PF(0x2A4, s32) > 0) {
        PF(0x2A4, s32) -= PF(0x218, s32);
        if (PF(0x2A4, s32) < 0) {
            PF(0x2A4, s32) = 0;
        }
    }
    if (fn_80047FFC(0) != 0) {
        chrClearSpAtk(p);
        cmdClear((s16 *)p);
        chrClearJpAtk(p);
    }
    r = chrChooseThrow(p, 0);
    if (r >= -1) {
        return r;
    }
    r = chrChooseDamage(p, 0);
    if (r >= -1) {
        return r;
    }
    r = checkPendingAttack(p);
    if (r >= -1) {
        return r;
    }

    f = PF(0x120, u32);
    if ((f & 0x10000000) || (PF(0x124, u32) & 0x02000000)) {
        leaveStance3(p);
        r = chrChooseGuardReaction(p, 0);
        if (r >= -1) {
            return r;
        }
    } else if (f & 0x40000) {
        leaveStance3(p);
        if (chrStartHyper(p, 0) != 0) {
            chrClearSpAtk(p);
            cmdClear((s16 *)p);
            return 0xBE;
        }
    } else if (f & 0x40) {
        leaveStance3(p);
        if (chrStartHyper(p, 0) != 0) {
            chrClearSpAtk(p);
            cmdClear((s16 *)p);
            return 0xBE;
        }
    } else if (f & 0x06000000) {
        leaveStance3(p);
        if (PF(0x238, s32) > PF(0x218, s32) * 2 && chrStartHyper(p, 0) != 0) {
            chrClearSpAtk(p);
            cmdClear((s16 *)p);
            return 0xBE;
        }
        r = chrChooseUki(p, 0);
        if (r >= -1) {
            return r;
        }
    } else if ((f & 0x30000) && !(PF(0x128, u32) & 0x20)) {
        leaveStance3(p);
        if (PF(0x238, s32) > PF(0x218, s32) * 2 && chrStartHyper(p, 0) != 0) {
            chrClearSpAtk(p);
            cmdClear((s16 *)p);
            return 0xBE;
        }
        if (getHeightAboveGround(p) > 1.0 && !(PF(0x120, u32) & 0xC0101840)) {
            PF(0x124, u32) &= ~0x10000000;
            PF(0x21C, s32) = 0x22;
            PF(0x220, s32) = -1;
            return chrNextAction;
        }
        r = chrChooseGetUp((S1FCFC *)p, 0);
        if (r >= -1) {
            return r;
        }
    } else if (f & 0x100000) {
        leaveStance3(p);
    } else if (f & 0x8000) {
        leaveStance3(p);
        if (!(*(u32 *)(PF(0x38, u8 *) + 0x120) & 0x40000000)) {
            if (PF(0x238, s32) > PF(0x218, s32) * 2 && chrStartHyper(p, 0) != 0) {
                chrClearSpAtk(p);
                cmdClear((s16 *)p);
                return 0xBE;
            }
            if ((PF(0x818, u32) & 0x1000080) && (PF(0x120, u32) & 0x100) && PF(0x238, s32) == dbgOptions[0x34] * PF(0x218, s32)) {
                chrNextAction = 0x3E;
                return 0x3E;
            }
            if ((PF(0x818, u32) & 0x1000040) && (PF(0x120, u32) & 0x11) && PF(0x238, s32) == dbgOptions[0x34] * PF(0x218, s32)) {
                if (PF(0x120, u32) & 0x10) {
                    chrNextAction = chrNextAction = 0xB;
                } else {
                    chrNextAction = chrNextAction = 1;
                }
                return chrNextAction;
            }
        }
    } else if (f & 0x80000) {
        leaveStance3(p);
        if (!(PF(0x120, u32) & 0x80000000) && chrStartHyper(p, 0) != 0) {
            chrClearSpAtk(p);
            cmdClear((s16 *)p);
            return 0xBE;
        }
    } else if (!(f & 0x01000000) && !(f & 0x80000000)) {
        if (f & 0x1000) {
            if (!(f & 0x40)) {
                switch (f & 0x2800) {
                case 0:
                    break;
                case 0x2000:
                    break;
                case 0x800:
                case 0x2800:
                    if (PF(0x220, s32) != 0xBE && chrStartHyper(p, 0) != 0) {
                        chrClearSpAtk(p);
                        cmdClear((s16 *)p);
                        return 0xBE;
                    }
                    break;
                }
            }
            r = chrChooseJump(p, 0);
            if (r >= -1) {
                return r;
            }
        } else if (f & 0x200) {
            if (leaveStance3(p) != 0) {
                PF(0x220, s32) = -1;
            }
            if (chrStartHyper(p, 0) != 0) {
                chrClearSpAtk(p);
                cmdClear((s16 *)p);
                return 0xBE;
            }
            r = chrChooseSlant(p, 0);
            if (r >= -1) {
                return r;
            }
        } else if (f & 0x400) {
            if (chrStartHyper(p, 0) != 0) {
                chrClearSpAtk(p);
                cmdClear((s16 *)p);
                return 0xBE;
            }
            r = chrChooseQuick(p, 0);
            if (r >= -1) {
                return r;
            }
        } else if (f & 0x20) {
            if (chrStartHyper(p, 0) != 0) {
                chrClearSpAtk(p);
                cmdClear((s16 *)p);
                return 0xBE;
            }
            if (!(PF(0x36E, u16) & 8)) {
                chrNextAction = 1;
            }
        } else if (f & 0x200000) {
            return chrNextAction;
        } else {
            if (leaveStance3(p) != 0) {
                PF(0x220, s32) = -1;
            }
            r = chrChooseNeutral(p, 0);
            if (r >= -1) {
                return r;
            }
        }
    }

    if (getHeightAboveGround(p) > 1.0 && !(PF(0x120, u32) & 0xC0101840)) {
        PF(0x124, u32) &= ~0x10000000;
        PF(0x21C, s32) = 0x22;
        PF(0x220, s32) = -1;
        return chrNextAction;
    }
    if (PF(0x128, u32) & 0x10000) {
        return getNextAction();
    }
    if (PF(0x2A4, s32) > 0) {
        return chrNextAction;
    }
    r = chrChooseAttack((char *)p, 0);
    if (r >= -1) {
        return r;
    }
    return getNextAction();
}

typedef struct WinEntry {
    u16 count;
    u8 pad2[0x30];
} WinEntry;

typedef struct WinWork {
    u8 key[0x20];
    s32 dirty;
    s16 option[0x36];
    s16 rule[0x2E];
    u8 padEC[0x54C - 0xEC];
    WinEntry entries[18];
    u8 pad8D0[0x20];
    s32 unk8F0;
    s32 unk8F4;
    u8 pad8F8[0x954 - 0x8F8];
} WinWork;


WinWork saveData;

void saveDataClearDirty() {
    saveData.dirty = 0;
}

void fn_80021D74(void *unused, s32 unused2) {
    if (gameWork.mode == 2) {
        return;
    } else if (gameWork.mode >= 2) {
        return;
    } else if (gameWork.mode < 2) {
        return;
    }
}

void recordEndGame(void *arg0, s32 arg1) {
    u8 *s = (u8 *)&saveData;
    s16 *a = arg0;
    switch (gameWork.mode) {
    case 2:
        switch (arg1) {
        case 0:
            if (!(*(u32 *)((u8 *)&gameWork + 0x688) & 0x40)) {
                *(u32 *)((u8 *)&gameWork + 0x688) = 0;
            }
            return;
        case 1:
            if (!(*(u32 *)((u8 *)&gameWork + 0x688) & 0x40)) {
                *(u32 *)((u8 *)&gameWork + 0x688) = 0;
            }
            break;
        case 2:
            *(s32 *)(s + 0x904) += 1;
            *(s32 *)(s + 0x90C) += a[8];
            *(s32 *)(s + 0x908) += *(s32 *)(a + 10);
            *(s32 *)(s + 0x20) = 1;
            *(u32 *)((char *)optionData + 0x20) |= 1 << a[5];
            *(u32 *)((u8 *)&gameWork + 0x688) |= 1;
            if (a[5] == 5) {
                *(u32 *)((u8 *)&gameWork + 0x688) |= 0x20;
            }
            break;
        }
        if (a[8] == 1) {
            *(s32 *)(s + 0x8F8) += 1;
        } else if (a[8] < 6) {
            *(s32 *)(s + 0x8FC) += 1;
        } else {
            *(s32 *)(s + 0x900) += 1;
        }
        *(s32 *)(s + 0x20) = 1;
        break;
    case 5:
        switch (arg1) {
        case 0:
            if (!(*(u32 *)((u8 *)&gameWork + 0x688) & 0x40)) {
                *(u32 *)((u8 *)&gameWork + 0x688) = 0;
            }
            break;
        case 1:
        case 2:
            break;
        }
        break;
    case 6:
        switch (arg1) {
        case 0:
            if (!(*(u32 *)((u8 *)&gameWork + 0x688) & 0x40)) {
                *(u32 *)((u8 *)&gameWork + 0x688) = 0;
            }
            break;
        case 1:
            if (!(*(u32 *)((u8 *)&gameWork + 0x688) & 0x40)) {
                *(u32 *)((u8 *)&gameWork + 0x688) = 0;
            }
            break;
        case 2:
            break;
        }
        break;
    case 3:
    case 4:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        return;
    }
}

void recordAddWin(s32 *a, s32 b) {
    u16 *p = (u16 *)((u8 *)&saveData + 0x54c + *(s16 *)((u8 *)a + 0xA) * 0x32);
    switch (gameWork.mode) {
    case 0:
    case 1:
    case 4:
    case 7:
    case 8:
    case 9:
    case 13:
        return;
    case 2:
    case 3:
    case 5:
    case 6:
    case 10:
    case 11:
    case 12:
        if (b == 0) {
            p[4]++;
            p[5]++;
            p[7 + *(s32 *)(*(s32 *)(*(s32 *)((u8 *)a + 0x28) + 0x38) + 0x18)]++;
        } else {
            p[2]++;
            p[3]++;
        }
        p[1]++;
        if (p[6] < *(s32 *)((u8 *)a + 0x3c)) {
            p[6] = *(s32 *)((u8 *)a + 0x3c);
        }
        *(s32 *)((u8 *)&saveData + 0x20) = 1;
        break;
    }
}

void recordAddLoss(s32 *a, s32 b) {
    u16 *p = (u16 *)((u8 *)&saveData + 0x54c + *(s16 *)((u8 *)a + 0xA) * 0x32);
    switch (gameWork.mode) {
    case 0:
    case 1:
    case 4:
    case 7:
    case 8:
    case 9:
    case 13:
        return;
    case 2:
    case 3:
    case 5:
    case 6:
    case 10:
    case 11:
    case 12:
        if (b == 0) {
            p[5]++;
        } else {
            p[3]++;
        }
        *(s32 *)((u8 *)&saveData + 0x20) = 1;
        break;
    }
}

void recordAddUse(void *arg, s32 b) {
    s32 *a = arg;
    WinWork *g = (WinWork *)&saveData;
    u8 *s = (u8 *)&gameWork;
    int i;
    int sum;

    if (a[5] == 0) {
        return;
    }
    switch (*(s32 *)(s + 0x10)) {
    case 0:
    case 1:
    case 4:
    case 7:
    case 13:
        break;
    case 2:
    case 3:
    case 5:
    case 6:
    case 10:
    case 11:
    case 12:
        g->entries[*(s16 *)((u8 *)a + 0xA)].count++;
        g->dirty = 1;
        break;
    case 8:
    case 9:
        for (i = 0; i < *(s32 *)(s + 0x5C); i++) {
            g->entries[a[0x19 + i]].count++;
        }
        g->dirty = 1;
        break;
    }
    sum = 0;
    for (i = 1; i < 18; i++) {
        sum += g->entries[i].count;
    }
#define FL (*(u32 *)((u8 *)optionData + 0x24))
    if (!(FL & 4)) {
        if (sum > 0x32) {
            *(u32 *)((u8 *)&gameWork + 0x688) |= 2;
            *(u32 *)((u8 *)&gameWork + 0x688) |= 0x40;
        }
    } else if (!(FL & 8) && (FL & 4)) {
        if (sum > 0x64) {
            *(u32 *)((u8 *)&gameWork + 0x688) |= 4;
            *(u32 *)((u8 *)&gameWork + 0x688) |= 0x40;
        }
    } else if (!(FL & 1) && (FL & 8)) {
        if (sum > 0x96) {
            *(u32 *)((u8 *)&gameWork + 0x688) |= 8;
            *(u32 *)((u8 *)&gameWork + 0x688) |= 0x40;
        }
    } else if (!(FL & 2)) {
        if ((FL & 1) && sum > 0xC8) {
            *(u32 *)((u8 *)&gameWork + 0x688) |= 0x10;
            *(u32 *)((u8 *)&gameWork + 0x688) |= 0x40;
        }
    }
}

void recordAddTime(s32 arg0) {
    saveData.unk8F0++;
    switch (arg0) {
    case 0:
        break;
    case 1:
    case 2:
    default:
        saveData.unk8F4++;
        break;
    }
}

void *saveDataCollect(void) {
    memcpy(saveData.rule, optionData, sizeof(saveData.rule));
    memcpy(saveData.option, dbgOptions, sizeof(saveData.option));
    return &saveData;
}

/* Number of leading key bytes that agree with the stored (inverted) key. */
static inline int countKeyBytes(int i) {
    extern s8 *lbl_801FDE60;

    for (; i < 16; i++) {
        if (saveData.key[i] != ((lbl_801FDE60[i] ^ 0xFF) & 0xFF)) {
            break;
        }
    }
    return i;
}

void saveDataApply(void *arg0) {
    int i;

    memcpy(&saveData, arg0, sizeof(saveData));
    memcpy(optionData, saveData.rule, sizeof(saveData.rule));
    memcpy(dbgOptions, saveData.option, sizeof(saveData.option));
    i = 0;
    saveData.dirty = i;
    optionsApply((u8 *)optionData);
    saveDataInitHeader(dbgOptions);
    dbgOptions[0] = i;
    i = countKeyBytes(i);
    if (i == 16) {
        dbgOptions[0] = 1;
    }
    for (i = 0; i < 16; i++) {
        saveData.key[i] = 0;
    }
}

void cmdClearStates(s16 *p) {
    int i, j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 16; j++) {
            p[j * 5 + 0] = 0;
            p[j * 5 + 1] = 0;
            p[j * 5 + 2] = 0;
        }
        p += 0x50;
    }
}

void cmdClear(s16 *base) {
    s16 *p;
    int i, j;
    base[0x7D4 / 2] = 0;
    base[0x7D2 / 2] = 0;
    base[0x7D6 / 2] = -1;
    p = base;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 16; j++) {
            p[0x284 + j * 5 + 0] = 0;
            p[0x284 + j * 5 + 1] = 0;
            p[0x284 + j * 5 + 2] = 0;
        }
        p += 0x50;
    }
}

void cmdSetScript(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x788) = arg1;
}

typedef struct CmdState {
    s16 pos;
    s16 count;
    s16 input;
    s16 limit;
    s16 value;
} CmdState;

typedef struct CmdData {
    u8 pad0[0x5C];
    u32 base;
} CmdData;

typedef struct CmdVm {
    u8 pad0[0x10];
    CmdData *data;
} CmdVm;

typedef struct CmdOwner {
    u8 pad0[8];
    CmdVm vm;
} CmdOwner;

typedef struct CmdObj {
    u8 pad0[0x20];
    u32 form;
    u8 pad24[0xC];
    CmdOwner *script;
    u8 pad34[0xEC];
    u32 actionFlags;
    u32 stateFlags;
    u32 moveSetFlags;
    u8 pad12C[8];
    u32 effectFlags;
    u8 pad138[0xF8];
    s32 attack;
    u8 pad234[0x40];
    s32 attackAfter;
    u8 pad278[4];
    s32 attackPower;
    u8 pad280[0xEE];
    u16 padHeld;
    u16 padPressed;
    u8 pad372[4];
    u16 padRecent;
    u16 padRepeat;
    u16 padHolding;
    u8 pad37C[0x18C];
    CmdState cmd[64];
    u32 *cmdScript;
    u8 pad78C[4];
    s16 comboPower;
    s16 history[16];
    s16 values[16];
    s16 comboStep;
    s16 comboCount;
    s16 bufferedStep;
} CmdObj;


void cmdUpdate(void *arg0, int arg1) {
    extern s32 gaugeIsReady(void *, s32);
    u16 *p;
    s32 cur;
    s32 i;
    u16 mask;
    CmdState *st;
    s16 best;
    s16 value;
    u32 *script;
    s32 clear;
    CmdObj *obj = arg0;
    CmdVm *vm;
    s32 n;
    s32 k;
    u16 v;
    s16 input;

    st = obj->cmd;
    best = -1;
    value = 0;
    script = obj->cmdScript;
    clear = 0;
    if (script != NULL && !(obj->moveSetFlags & 0x40000)) {
        if (!(obj->stateFlags & 0x40) && obj->bufferedStep < 0) {
            obj->comboPower = 0;
            obj->comboStep = 0;
            obj->comboCount = 0;
        }
        obj->effectFlags &= ~0x03000000;
        input = obj->attack;
        if (obj->bufferedStep >= 0) {
            obj->effectFlags |= 0x01000000;
            input = obj->history[obj->bufferedStep];
        }
        cur = input;
        for (i = 0; i < 64; i++) {
            if (*script == 0) {
                break;
            }
            vm = &obj->script->vm;
            if (*script == 0) {
                p = NULL;
            } else {
                p = (u16 *)(vm->data->base + *script);
            }
        again:
            switch (p[st->pos]) {
            case 0:
                st->pos = 0;
                clear = 1;
                break;
            case 1:
                if (obj->actionFlags & 0x80000000) {
                    v = p[st->pos + 1];
                    if (v & 0x4000) {
                        n = (v & 0xFFF) + 1;
                        k = 1;
                    } else {
                        k = 0;
                        n = 1;
                    }
                    for (; k < n; k++) {
                        v = p[st->pos + 1 + k];
                        if ((!(v & 0x1000) || (obj->comboStep == obj->comboCount && !(obj->stateFlags & 0x40))) &&
                            cur == (v & 0xFFF)) {
                            st->input = v;
                            st->limit = -1;
                            st->value = 0;
                            st->pos += n + 1;
                            st->count = 0;
                            goto next;
                        }
                    }
                }
                st->pos = 0;
                break;
            case 2:
                if (obj->actionFlags & 0x80000000) {
                    if ((st->input & 0xFFF) != cur) {
                        st->pos = 0;
                        break;
                    }
                    if (st->input & 0x1000) {
                        if (obj->comboStep != obj->comboCount) {
                            st->pos = 0;
                            break;
                        }
                        if (obj->stateFlags & 0x40) {
                            st->pos = 0;
                            break;
                        }
                    }
                } else {
                    st->pos = 0;
                    break;
                }
                if (st->limit >= 0 && obj->bufferedStep < 0 && st->limit < obj->attackAfter) {
                    break;
                }
                obj->effectFlags |= 0x02000000;
                switch (p[st->pos + 2]) {
                case 0:
                case 1:
                    mask = obj->padHeld;
                    break;
                case 2:
                    mask = obj->padPressed;
                    break;
                case 3:
                    mask = obj->padRecent;
                    break;
                case 4:
                    mask = obj->padHolding;
                    break;
                case 5:
                    mask = obj->padRepeat;
                    break;
                case 6:
                    mask = (obj->padHeld & 0xF) | (obj->padPressed & 0x270);
                    break;
                case 7:
                    mask = (obj->padHeld & 0xF) | (obj->padPressed & 0x270);
                    if (mask & 0x200) {
                        break;
                    }
                    goto next;
                case 8:
                    mask = (obj->padHeld & 0xF) | (obj->padRecent & 0x270);
                    break;
                case 9:
                    mask = (obj->padHeld & 0x4F) | (obj->padPressed & 0x230);
                    break;
                }
                if (!(obj->form & 0xF0) && gaugeIsReady(obj, 0) == 0) {
                    mask &= ~0x40;
                }
                if ((mask & p[st->pos + 3]) != p[st->pos + 4]) {
                    break;
                }
                st->count++;
                if (st->count < p[st->pos + 1]) {
                    break;
                }
                st->pos += 5;
                st->count = 0;
                goto again;
            case 3:
                v = p[st->pos + 1];
                clear = 0;
                if ((s16)v & 0x2000) {
                    for (k = 0; k < obj->comboCount; k++) {
                        if (((s16)v & 0xFFF) == obj->history[k]) {
                            st->pos = 0;
                            goto next;
                        }
                    }
                }
                value = st->value;
                best = v & 0xFFF;
                st->input = best;
                st->limit = -1;
                st->value = 0;
                st->pos += 2;
                st->count = 0;
                if (p[st->pos] == 0) {
                    continue;
                }
                break;
            case 4:
                st->limit = p[st->pos + 1] << 8;
                st->value = p[st->pos + 2] << 8;
                st->pos += 3;
                st->count = 0;
                break;
            }
        next:
            script++;
            st++;
        }
        if (clear) {
            st = obj->cmd;
            for (i = 0; i < 64; i++, st++) {
                st->pos = 0;
            }
        }
        if (best >= 0) {
            if (!(obj->stateFlags & 0x40) && obj->bufferedStep < 0) {
                obj->comboPower = (s16)obj->attackPower;
            }
            obj->history[obj->comboCount] = best;
            obj->values[obj->comboCount] = value;
            obj->bufferedStep = obj->comboCount;
            obj->comboCount = (obj->comboCount + 1) % 16;
        }
    }
}

extern char lbl_8017D418[];
extern char lbl_8017D434[];
extern char lbl_801FDE70, lbl_801FDE74, lbl_801FDE7C, lbl_801FDE80;
void cmdDebugPrint(u8 *arg0, s32 unused) {
    s32 i;
    dbgPrintf(lbl_8017D418, *(s16 *)(arg0 + 0x7D2) + 1, *(s16 *)(arg0 + 0x7D4) + 1, *(s16 *)(arg0 + 0x790));
    dbgPrintf(lbl_8017D434, *(s16 *)(arg0 + 0x7D6));
    if (*(u32 *)(arg0 + 0x124) & 0x40) {
        dbgPrintf(&lbl_801FDE70);
        for (i = 0; i < *(s16 *)(arg0 + 0x7D4); i++) {
            dbgPrintf(&lbl_801FDE74, *(s16 *)(arg0 + 0x792 + i * 2));
        }
        dbgPrintf(&lbl_801FDE7C);
    }
    dbgPrintf(&lbl_801FDE80);
}

void *cpuCreate(s32 *arg0) {
    extern void assetMakePath(void *, s32, s32, s32, s32, void *);
    extern void *scrCreate(void *, s32, s32);
    extern u32 HSD_Rand();
    extern char lbl_801FDE88;
    f64 sp10[0x20];
    s32 *p;

    if (arg0[3] != 0) {
        return NULL;
    }
    if (!(arg0[0] & 4)) {
        arg0[0xF] = 0;
        assetMakePath(sp10, 1, arg0[6], 0, 0xA, &lbl_801FDE88);
        p = scrCreate(sp10, 0xB, 0);
        if (p == NULL) {
            return p;
        }
        ((s32 *)p[6])[0x1A] = (s32)arg0;
        arg0[0xF] = ((s32 *)p[6])[0x14];
        ((s32 *)arg0[0xF])[4] = (s32)HSD_Rand() >> 8;
    }
    if (arg0[4] != 0) {
        arg0[0] |= 2;
    }
    return (void *)arg0[0xF];
}

s32 chrGetPadHeld(void *arg0, s32 arg1) {
    extern E64 padStates[];
    void *temp_r4 = *(void **)((u8 *)arg0 + 0x3C);
    if (temp_r4 == NULL) {
        return padStates[*(s32 *)((u8 *)arg0 + 0x14)].held;
    }
    if (*(s32 *)((u8 *)arg0 + 0x10) == 0) {
        return *(s32 *)((u8 *)temp_r4 + 0x14);
    }
    if (*(s32 *)arg0 & 0x200000) {
        return 0;
    }
    return *(s32 *)((u8 *)temp_r4 + 0x14);
}

void fn_80022EEC(void *arg0, s32 unused) {

}

s32 lcgNext(LcgObj *arg0) {
    arg0->seed = arg0->seed * 0x41C64E6D + 0x3039;
    return (arg0->seed / 65536) & 0x7FFF;
}

s32 cpuRandRange(LcgObj *arg0, s32 arg1, s32 arg2) {
    arg0->seed = arg0->seed * 0x41C64E6D + 0x3039;
    return arg1 + ((u32)(((arg0->seed / 65536) & 0x7FFF) * (arg2 - arg1)) >> 15);
}
