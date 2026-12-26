/* dolphin/os/OSTime.c: 0x800FDCA8-0x800FE0CC. Imported from Gauntlet Dark Legacy, source by sabishii-bit's decomp (dolphin/os/OSTime.c), names as in this project. */
#include <dolphin/os.h>
#include <__os.h>

/* clang-format off */
ASM s64 OSGetTime(void) {
#ifdef __MWERKS__
jump:
    nofralloc

    mftbu r3
    mftb r4

    // Check for possible carry from TBL to TBU
    mftbu r5
    cmpw r3, r5
    bne jump

    blr
#endif
}

ASM u32 OSGetTick(void) {
#ifdef __MWERKS__
    nofralloc

    mftb r3
    blr
#endif
}
/* clang-format on */

s64 __OSGetSystemTime(void) {
    int enabled;
    s64* timeAdjustAddr;
    s64 result;

    timeAdjustAddr = (s64*)0x800030D8;
    enabled = OSDisableInterrupts();

    result = OSGetTime() + *timeAdjustAddr;
    OSRestoreInterrupts(enabled);
    return result;
}

static s32 YearDays[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
static s32 LeapYearDays[12] = { 0, 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335 };

#define BIAS (2000 * 365 + (2000 + 3) / 4 - (2000 - 1) / 100 + (2000 - 1) / 400)

static inline BOOL IsLeapYear(s32 year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

static inline s32 GetLeapDays(s32 year) {
    if (year < 1) {
        return 0;
    }
    return (year + 3) / 4 - (year - 1) / 100 + (year - 1) / 400;
}

static void GetDates(s32 days, OSCalendarTime* td) {
    s32 year;
    s32 totalDays;
    s32* p_days;
    s32 month;

    ((void) 0); /* an ASSERT of the debug version (GUESS): with the empty statement MWCC does not expand the function */
    td->wday = (days + 6) % 7;

    for (year = days / 365; days < (totalDays = year * 365 + GetLeapDays(year)); year--) {
        ;
    }

    days -= totalDays;
    td->year = year;
    td->yday = days;

    p_days = IsLeapYear(year) ? LeapYearDays : YearDays;
    month = 12;
    while (days < p_days[--month]) {
        ;
    }
    td->mon = month;
    td->mday = days - p_days[month] + 1;
}

void OSTicksToCalendarTime(OSTime ticks, OSCalendarTime* td) {
    int days;
    int secs;
    OSTime d;

    d = ticks % OSSecondsToTicks(1);
    if (d < 0) {
        d += OSSecondsToTicks(1);
    }
    td->usec = (int)(OSTicksToMicroseconds(d) % 1000);
    td->msec = (int)(OSTicksToMilliseconds(d) % 1000);

    ticks -= d;
    days = (int)(OSTicksToSeconds(ticks) / 86400 + BIAS);
    secs = (int)(OSTicksToSeconds(ticks) % 86400);
    if (secs < 0) {
        days -= 1;
        secs += 86400;
    }

    GetDates(days, td);
    td->hour = secs / 60 / 60;
    td->min = secs / 60 % 60;
    td->sec = secs % 60;
}
