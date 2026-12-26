/* 0x80096184-0x80096D34. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_8000B108.h"
#include "auto/text_80096184.h"
#include "sysdolphin/baselib/random.h"
#include "dolphin/os.h"
#include "dolphin/os/OSFastCast.h"
#include "math.h"
#include "stdlib.h"

u32 mtState[624 + 1];

/* Mersenne Twister (MT19937), after Shawn Cokus' implementation */
#define MT_N 624
#define MT_M 397
#define MT_K 0x9908B0DFU
#define MT_HIBIT(u) ((u) & 0x80000000U)
#define MT_LOBIT(u) ((u) & 1U)
#define MT_LOBITS(u) ((u) & 0x7FFFFFFFU)
#define MT_MIXBITS(u, v) (MT_HIBIT(u) | MT_LOBITS(v))

static s32 mtLeft = -1;
static u32 *mtNext;

static inline u32 randomMT(void) {
    u32 y;

    if (--mtLeft < 0) {
        return reloadMT();
    }

    y = *mtNext++;
    y ^= (y >> 11);
    y ^= (y << 7) & 0x9D2C5680U;
    y ^= (y << 15) & 0xEFC60000U;
    return y ^ (y >> 18);
}

static inline void seedMT(u32 seed) {
    register u32 x = (seed | 1U) & 0xFFFFFFFFU;
    register u32 *s = mtState;
    register int j;

    for (mtLeft = 0, *s++ = x, j = MT_N; --j; *s++ = (x *= 69069U) & 0xFFFFFFFFU) {
    }
}

u32 reloadMT(void) {
    register u32 *p0 = mtState;
    register u32 *p2 = mtState + 2;
    register u32 *pM = mtState + MT_M;
    register u32 s0, s1;
    register int j;

    if (mtLeft < -1) {
        seedMT(4357U);
    }

    mtLeft = MT_N - 1;
    mtNext = mtState + 1;

    for (s0 = mtState[0], s1 = mtState[1], j = MT_N - MT_M + 1; --j; s0 = s1, s1 = *p2++) {
        *p0++ = *pM++ ^ (MT_MIXBITS(s0, s1) >> 1) ^ (MT_LOBIT(s1) ? MT_K : 0U);
    }

    for (pM = mtState, j = MT_M; --j; s0 = s1, s1 = *p2++) {
        *p0++ = *pM++ ^ (MT_MIXBITS(s0, s1) >> 1) ^ (MT_LOBIT(s1) ? MT_K : 0U);
    }

    s1 = mtState[0];
    *p0 = *pM ^ (MT_MIXBITS(s0, s1) >> 1) ^ (MT_LOBIT(s1) ? MT_K : 0U);
    s1 ^= (s1 >> 11);
    s1 ^= (s1 << 7) & 0x9D2C5680U;
    s1 ^= (s1 << 15) & 0xEFC60000U;
    return s1 ^ (s1 >> 18);
}

void viewSpeedTest(void) {
    s32 i;
    f32 sum;
    u32 start;
    volatile f32 v; /* open function (AGENTS.md 4.5) */
    s16 s;
    s32 pad; /* needs 4 more bytes of frame below s: s and v sit 4 too low without it */

    sum = 0.0f;
    start = OSTicksToMicroseconds(OSGetTick());
    for (i = 0; i < 5000; i++) {
        v = sin(i / 10000.0f);
        sum += v;
    }
    start = OSTicksToMicroseconds(OSGetTick()) - start;

    sum = 0.0f;
    start = OSTicksToMicroseconds(OSGetTick());
    for (i = 0; i < 10000; i++) {
        v = sin(i / 10000.0f);
        sum += v;
    }
    start = OSTicksToMicroseconds(OSGetTick()) - start;

    sum = 0.0f;
    start = OSTicksToMicroseconds(OSGetTick());
    for (i = 0; i < 5000; i++) {
        v = sinTable[((i + 2) >> 2) & 0x3FFF];
        sum += v;
    }
    start = OSTicksToMicroseconds(OSGetTick()) - start;

    sum = 0.0f;
    start = OSTicksToMicroseconds(OSGetTick());
    for (i = 0; i < 10000; i++) {
        v = sinTable[((i + 2) >> 2) & 0x3FFF];
        sum += v;
    }
    start = OSTicksToMicroseconds(OSGetTick()) - start;
    {
        s32 sum = 0;
        start = OSTicksToMicroseconds(OSGetTick());
        for (i = 0; i < 20000; i++) {
            sum += rand();
        }
        start = OSTicksToMicroseconds(OSGetTick()) - start;
    }
    {
        s32 sum = 0;
        start = OSTicksToMicroseconds(OSGetTick());
        for (i = 0; i < 20000; i++) {
            sum += randGet();
        }
        start = OSTicksToMicroseconds(OSGetTick()) - start;
    }
    {
        s32 sum = 0;
        start = OSTicksToMicroseconds(OSGetTick());
        for (i = 0; i < 20000; i++) {
            sum += HSD_Rand();
        }
        start = OSTicksToMicroseconds(OSGetTick()) - start;
    }

    sum = 0.0f;
    start = OSTicksToMicroseconds(OSGetTick());
    for (i = 0; i < 20000; i++) {
        v = i;
        sum += v;
    }
    start = OSTicksToMicroseconds(OSGetTick()) - start;

    OSInitFastCast();
    s = 0;
    sum = 0.0f;
    start = OSTicksToMicroseconds(OSGetTick());
    for (i = 0; i < 20000; i++) {
        OSs16tof32(&s, &v);
        sum += v;
        s++;
    }
    start = OSTicksToMicroseconds(OSGetTick()) - start;
    {
        s32 min = 0;
        s32 j;
        s32 max = 0;
        for (j = 0; j < 100000; j++) {
            s32 r = HSD_Rand();
            if (r < min) {
                min = r;
            }
            if (r > max) {
                max = r;
            }
        }
    }
    {
        s32 min = 0;
        s32 j;
        s32 max = 0;
        for (j = 0; j < 100000; j++) {
            s32 r = (HSD_Rand() & 0xFFFF) * 20000 / 65536 - 10000;
            if (r < min) {
                min = r;
            }
            if (r > max) {
                max = r;
            }
        }
    }
    {
        f32 min = 0.0f;
        f32 max = 0.0f;
        s32 j;
        for (j = 0; j < 100000; j++) {
            f32 r = HSD_Rand() / 65536.0f;
            if (r < min) {
                min = r;
            }
            if (r > max) {
                max = r;
            }
        }
    }
    {
        f32 min = 0.0f;
        f32 max = 0.0f;
        s32 j;
        for (j = 0; j < 100000; j++) {
            f32 r = (HSD_Rand() - 0x8000) / 32768.0f;
            if (r < min) {
                min = r;
            }
            if (r > max) {
                max = r;
            }
        }
    }
    {
        f32 min = 0.0f;
        f32 max = 0.0f;
        s32 j;
        for (j = 0; j < 100000; j++) {
            f32 r = -1.0f + 2.0f * HSD_Rand() / 65536.0f;
            if (r < min) {
                min = r;
            }
            if (r > max) {
                max = r;
            }
        }
    }
    {
        f32 r;
        s32 j;
        start = OSTicksToMicroseconds(OSGetTick());
        for (j = 0; j <= 100000; j++) {
            r = rand();
        }
        start = OSTicksToMicroseconds(OSGetTick()) - start;
    }
    {
        f32 r;
        s32 j;
        start = OSTicksToMicroseconds(OSGetTick());
        for (j = 0; j <= 100000; j++) {
            r = randGet();
        }
        start = OSTicksToMicroseconds(OSGetTick()) - start;
    }
    {
        f32 r;
        s32 j;
        seedMT(1234);
        start = OSTicksToMicroseconds(OSGetTick());
        for (j = 0; j <= 100000; j++) {
            r = randomMT();
        }
        start = OSTicksToMicroseconds(OSGetTick()) - start;
    }
}
