/* 0x80157650-0x80157890. File name from an assert. */
#include "common.h"

extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
void __assert(void *, int, void *);
void HSD_PerfInitStat(void) {
    struct B90 { char b[0x90]; };
    extern struct B90 lbl_801A7090[];
    struct B90 *p = lbl_801A7090;
    *p = *(struct B90 *)((char *)p + 0x88 + 8);
    memset((char *)p + 0x90, 0, 0x90);
}

void HSD_PerfSetStartTime(void) {
    extern long long OSGetTime();
    extern long long lbl_801FFFA0;
    lbl_801FFFA0 = OSGetTime();
}

void HSD_PerfSetCPUTime(void) {
    extern long long OSGetTime();
    extern float __cvt_sll_flt(long long);
    extern char lbl_801A7120[];
    extern long long lbl_801FFFA0;
    long long t = OSGetTime();
    *(float *)lbl_801A7120 = __cvt_sll_flt(t - lbl_801FFFA0) / (float)((*(unsigned int *)0x800000F8 / 4) / 60);
}

void HSD_PerfSetDrawTime(void) {
    extern long long OSGetTime();
    extern float __cvt_sll_flt(long long);
    extern char lbl_801A7120[];
    extern long long lbl_801FFFA0;
    long long t = OSGetTime();
    *(float *)(lbl_801A7120 + 4) = __cvt_sll_flt(t - lbl_801FFFA0) / (float)((*(unsigned int *)0x800000F8 / 4) / 60);
}

void HSD_PerfSetTotalTime(void) {
    extern long long OSGetTime();
    extern float __cvt_sll_flt(long long);
    extern char lbl_801A7120[];
    extern long long lbl_801FFFA0;
    long long t = OSGetTime();
    *(float *)(lbl_801A7120 + 8) = __cvt_sll_flt(t - lbl_801FFFA0) / (float)((*(unsigned int *)0x800000F8 / 4) / 60);
}

void HSD_PerfCountEnvelopeBlending(int arg0) {
    extern char lbl_801A7120[];
    extern char lbl_801FF2D8;
    extern char lbl_801FF2E0;
    if (arg0 >= 0x20) {
        __assert(&lbl_801FF2D8, 0xA4, &lbl_801FF2E0);
    }
    ((int *)(lbl_801A7120 + 0x10))[arg0]++;
}
