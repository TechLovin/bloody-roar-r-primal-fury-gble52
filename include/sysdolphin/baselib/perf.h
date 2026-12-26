#ifndef SYSDOLPHIN_BASELIB_PERF_H
#define SYSDOLPHIN_BASELIB_PERF_H

#include "common.h"

/* Times of a frame, in percent of it, and counts. */
typedef struct HSD_PerfStat {
    f32 cpu_time;
    f32 draw_time;
    f32 total_time;
    u32 nb_mtx_load;
    u32 nb_envelope_blending[32]; /* by number of joints */
} HSD_PerfStat;

extern HSD_PerfStat perfLastStat;
extern HSD_PerfStat perfStat;

void HSD_PerfInitStat(void);
void HSD_PerfSetStartTime(void);
void HSD_PerfSetCPUTime(void);
void HSD_PerfSetDrawTime(void);
void HSD_PerfSetTotalTime(void);
void HSD_PerfCountEnvelopeBlending(int arg0);

#endif
