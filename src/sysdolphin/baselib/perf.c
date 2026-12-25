/* 0x80157650-0x80157890. File name from an assert. */
#include "common.h"

extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
void __assert(void *, int, void *);
void HSD_PerfInitStat(void) {
    struct B90 { char b[0x90]; };
    extern struct B90 perfLastStat[];
    struct B90 *p = perfLastStat;
    *p = *(struct B90 *)((char *)p + 0x88 + 8);
    memset((char *)p + 0x90, 0, 0x90);
}

void HSD_PerfSetStartTime(void) {
    extern long long OSGetTime();
    extern long long perfStartTime;
    perfStartTime = OSGetTime();
}

void HSD_PerfSetCPUTime(void) {
    extern long long OSGetTime();
    extern float __cvt_sll_flt(long long);
    extern char perfStat[];
    extern long long perfStartTime;
    long long t = OSGetTime();
    *(float *)perfStat = __cvt_sll_flt(t - perfStartTime) / (float)((*(unsigned int *)0x800000F8 / 4) / 60);
}

void HSD_PerfSetDrawTime(void) {
    extern long long OSGetTime();
    extern float __cvt_sll_flt(long long);
    extern char perfStat[];
    extern long long perfStartTime;
    long long t = OSGetTime();
    *(float *)(perfStat + 4) = __cvt_sll_flt(t - perfStartTime) / (float)((*(unsigned int *)0x800000F8 / 4) / 60);
}

void HSD_PerfSetTotalTime(void) {
    extern long long OSGetTime();
    extern float __cvt_sll_flt(long long);
    extern char perfStat[];
    extern long long perfStartTime;
    long long t = OSGetTime();
    *(float *)(perfStat + 8) = __cvt_sll_flt(t - perfStartTime) / (float)((*(unsigned int *)0x800000F8 / 4) / 60);
}

void HSD_PerfCountEnvelopeBlending(int arg0) {
    extern char perfStat[];
    extern char lbl_801FF2D8;
    extern char lbl_801FF2E0;
    if (arg0 >= 0x20) {
        __assert(&lbl_801FF2D8, 0xA4, &lbl_801FF2E0);
    }
    ((int *)(perfStat + 0x10))[arg0]++;
}
