/* musyx/runtime/hw_dolphin.c: 0x80137968-0x80137DF8. MusyX, the sound library; file and function names from the public MusyX source (AxioDL/musyx), whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"

extern u32 OSGetTick(void);

#pragma push
extern u32 lbl_801FFE34;
extern u8 lbl_801FFE44;
void AIInitDMA(u32 arg0, u32 arg1);
static inline void h_80137968(u32 sz, u32 base) {
    lbl_801FFE44 = (lbl_801FFE44 + 1) % 4;
    AIInitDMA(base + 0x80000000 + lbl_801FFE44 * sz, sz);
}

#pragma scheduling off
void salCallback(void) {
    extern void (*lbl_801FFE20)(void);
    extern u32 lbl_801FFE24;
    extern u32 lbl_801FFE28;
    extern s32 lbl_801FFE2C;
    extern u32 lbl_801FFE30;
    int n = lbl_801FFE44 + 1;
    lbl_801FFE44 = n % 4;
    AIInitDMA(lbl_801FFE24 + 0x80000000 + lbl_801FFE44 * 0x280, 0x280);
    lbl_801FFE34 = OSGetTick();
    if (lbl_801FFE28 != 0) {
        if (lbl_801FFE30 == 0) {
            lbl_801FFE30 = 1;
            OSEnableInterrupts();
            lbl_801FFE20();
            OSDisableInterrupts();
            lbl_801FFE30 = 0;
        }
    } else {
        lbl_801FFE2C = 1;
    }
}

#pragma scheduling reset
#pragma pop

void dspInitCallback(void) {
    extern s32 lbl_801FFE28;
    extern s32 lbl_801FFE38;
    lbl_801FFE28 = 1;
    lbl_801FFE38 = 1;
}

extern int OSEnableInterrupts(void);
void dspResumeCallback(void) {
    extern int OSDisableInterrupts(void);
    extern void (*lbl_801FFE20)(void);
    extern volatile s32 lbl_801FFE28;
    extern volatile u32 lbl_801FFE2C;
    extern volatile u32 lbl_801FFE30;
    int en;
    lbl_801FFE28 = 1;
    if (lbl_801FFE2C != 0) {
        lbl_801FFE2C = 0;
        if (lbl_801FFE30 == 0) {
            lbl_801FFE30 = 1;
            en = OSEnableInterrupts();
            lbl_801FFE20();
            OSDisableInterrupts();
            lbl_801FFE30 = 0;
        }
    }
}

s32 salInitAi(s32 arg0, s32 arg1, s32 *arg2) {
    u32 salMalloc(s32);
    void *memset(void *, int, u32);
    void DCFlushRange(void *, u32);
    void AIRegisterDMACallback(void *, s32);
    void AIInitDMA(u32, s32);
    extern s32 lbl_801E19D8[];
    extern s32 lbl_801FFE20;
    extern u32 lbl_801FFE24;
    extern s32 lbl_801FFE28;
    extern s32 lbl_801FFE2C;
    extern s32 lbl_801FFE30;
    extern u8 lbl_801FFE44;
    u32 temp_r3;

    temp_r3 = salMalloc(0xA00);
    lbl_801FFE24 = temp_r3;
    if (temp_r3 != 0U) {
        memset((void *)lbl_801FFE24, 0, 0xA00);
        DCFlushRange((void *)lbl_801FFE24, 0xA00);
        lbl_801FFE20 = arg0;
        lbl_801FFE2C = 0;
        lbl_801FFE28 = 1;
        lbl_801FFE44 = 1;
        lbl_801FFE30 = 0;
        AIRegisterDMACallback(salCallback, lbl_801FFE28);
        AIInitDMA(lbl_801FFE24 + 0x80000000 + (lbl_801FFE44 * 0x280), 0x280);
        lbl_801E19D8[1] = 0x20;
        *arg2 = 0x7D00;
        return 1;
    }
    return 0;
}

void salStartAi(void) {
    M2C_UNK AIStartDMA();
    AIStartDMA();
}

s32 salAiGetDest(void) {
    extern s32 lbl_801FFE24;
    extern u8 lbl_801FFE44;
    return lbl_801FFE24 + ((u8) ((lbl_801FFE44 + 2) % 4) * 0x280);
}

#pragma push
typedef struct S80137 {
    u8 pad0[4];
    s32 f4;
    u8 pad8[4];
    void *fC;
    s32 f10;
    s32 f14;
    void *f18;
    s32 f1C;
    s32 f20;
    s16 f24;
    s16 f26;
    void *f28;
    void *f2C;
    s32 f30;
    s32 f34;
} S80137;
extern S80137 lbl_801F78A0;
extern u8 lbl_801A39A0[];
extern u16 lbl_801FF028;
void DSPInit(void *, void *, int, int, int);
void DSPAddTask(void *);
void hwEnableIrq(void);
void hwDisableIrq(void);
#pragma scheduling off
s32 salInitDsp(void) {
    extern u32 lbl_801FFE38;
    void *unused;
    s32 pad[2];
    s32 size = 0x2000;
    s16 w = 0x10;
    s16 h = 0x30;
    void *cb = dspInitCallback;
    lbl_801F78A0.fC = lbl_801A39A0;
    lbl_801F78A0.f10 = lbl_801FF028;
    lbl_801F78A0.f14 = 0;
    lbl_801F78A0.f18 = (u8 *)&lbl_801F78A0 + 0x60;
    lbl_801F78A0.f1C = size;
    lbl_801F78A0.f20 = 0;
    lbl_801F78A0.f24 = w;
    lbl_801F78A0.f26 = h;
    lbl_801F78A0.f28 = cb;
    lbl_801F78A0.f2C = dspResumeCallback;
    lbl_801F78A0.f30 = 0;
    lbl_801F78A0.f34 = 0;
    lbl_801F78A0.f4 = 0;
    DSPInit(unused, cb, h, w, size);
    DSPAddTask(&lbl_801F78A0);
    lbl_801FFE38 = 0;
    hwEnableIrq();
    while (lbl_801FFE38 == 0) {
    }
    hwDisableIrq();
    return 1;
}

#pragma scheduling reset
#pragma pop

void salCtrlDsp(s32 arg0) {
    M2C_UNK PPCSync();
    u32 DSPCheckMailToDSP();
    M2C_UNK DSPSendMailToDSP(s32);
    M2C_UNK salBuildCommandList(s32, s32);
    s32 salGetStartDelay();
    extern u16 lbl_801FFDAC;
    extern s32 lbl_801FFDB0;
    extern s32 lbl_801FFE28;
    s32 temp_r31;

    salBuildCommandList(arg0, salGetStartDelay());
    temp_r31 = lbl_801FFDB0;
    lbl_801FFE28 = 0;
    PPCSync();
    DSPSendMailToDSP(lbl_801FFDAC | 0xBABE0000);
    do {

    } while (DSPCheckMailToDSP() != 0U);
    DSPSendMailToDSP(temp_r31);
    do {

    } while (DSPCheckMailToDSP() != 0U);
}

u32 salGetStartDelay(void) {
    return ((OSGetTick() - lbl_801FFE34) * 8) / ((*(u32 *)0x800000F8 / 4) / 125000);
}

void hwInitIrq(void) {
    extern s32 OSDisableInterrupts();
    extern volatile s16 lbl_801FFE3C;
    extern volatile s32 lbl_801FFE40;
    s32 old = OSDisableInterrupts();
    lbl_801FFE40 = old;
    lbl_801FFE3C = 1;
}

void hwEnableIrq(void) {
    M2C_UNK OSRestoreInterrupts(s32);
    extern u16 lbl_801FFE3C;
    extern s32 lbl_801FFE40;
    u16 temp_r3;

    temp_r3 = lbl_801FFE3C - 1;
    lbl_801FFE3C = temp_r3;
    if (temp_r3 == 0) {
        OSRestoreInterrupts(lbl_801FFE40);
    }
}

void hwDisableIrq(void) {
    extern u16 lbl_801FFE3C;
    extern s32 lbl_801FFE40;
    extern s32 OSDisableInterrupts(void);
    u16 n = lbl_801FFE3C;
    lbl_801FFE3C = n + 1;
    if (n == 0) {
        lbl_801FFE40 = OSDisableInterrupts();
    }
}

void hwIRQEnterCritical(void) {
    M2C_UNK OSDisableInterrupts();
    OSDisableInterrupts();
}

void hwIRQLeaveCritical(void) {
    M2C_UNK OSEnableInterrupts();
    OSEnableInterrupts();
}
