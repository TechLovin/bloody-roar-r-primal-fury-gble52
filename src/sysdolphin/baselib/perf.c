/* 0x80157650-0x80157890. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/perf.h"
#include "dolphin/os.h"

HSD_PerfStat perfLastStat = { 0.0f };
HSD_PerfStat perfStat = { 0.0f };
static long long perfStartTime;

void HSD_PerfInitStat(void) {
    perfLastStat = perfStat;
    memset(&perfStat, 0, sizeof(perfStat));
}

void HSD_PerfSetStartTime(void) {
    perfStartTime = OSGetTime();
}

void HSD_PerfSetCPUTime(void) {
    extern float __cvt_sll_flt(long long);
    long long t = OSGetTime();
    perfStat.cpu_time = __cvt_sll_flt(t - perfStartTime) / (float)((*(unsigned int *)0x800000F8 / 4) / 60);
}

void HSD_PerfSetDrawTime(void) {
    extern float __cvt_sll_flt(long long);
    long long t = OSGetTime();
    perfStat.draw_time = __cvt_sll_flt(t - perfStartTime) / (float)((*(unsigned int *)0x800000F8 / 4) / 60);
}

void HSD_PerfSetTotalTime(void) {
    extern float __cvt_sll_flt(long long);
    long long t = OSGetTime();
    perfStat.total_time = __cvt_sll_flt(t - perfStartTime) / (float)((*(unsigned int *)0x800000F8 / 4) / 60);
}

void HSD_PerfCountEnvelopeBlending(int arg0) {
    if (arg0 >= 0x20) {
        __assert("perf.c", 0xA4, "n < 32");
    }
    perfStat.nb_envelope_blending[arg0]++;
}
