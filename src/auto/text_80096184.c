/* 0x80096184-0x80096D34. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "dolphin/os.h"

u32 lbl_801AD420[624 + 1];
extern s32 lbl_801FEB88;
extern u32 *lbl_801FF690;

/* Mersenne Twister (MT19937), after Shawn Cokus' implementation */
#define MT_N 624
#define MT_M 397
#define MT_K 0x9908B0DFU
#define MT_HIBIT(u) ((u) & 0x80000000U)
#define MT_LOBIT(u) ((u) & 1U)
#define MT_LOBITS(u) ((u) & 0x7FFFFFFFU)
#define MT_MIXBITS(u, v) (MT_HIBIT(u) | MT_LOBITS(v))

u32 fn_80096184(void);

static inline u32 randomMT(void) {
    u32 y;

    if (--lbl_801FEB88 < 0) {
        return fn_80096184();
    }

    y = *lbl_801FF690++;
    y ^= (y >> 11);
    y ^= (y << 7) & 0x9D2C5680U;
    y ^= (y << 15) & 0xEFC60000U;
    return y ^ (y >> 18);
}

static inline void seedMT(u32 seed) {
    register u32 x = (seed | 1U) & 0xFFFFFFFFU;
    register u32 *s = lbl_801AD420;
    register int j;

    for (lbl_801FEB88 = 0, *s++ = x, j = MT_N; --j; *s++ = (x *= 69069U) & 0xFFFFFFFFU) {
    }
}

/* Portable version of the SDK's OSs16tof32 (a psq_l through GQR5 in the original) */
static inline void OSs16tof32(s16 *in, volatile f32 *out) {
    *out = *in;
}

u32 fn_80096184(void) {
    register u32 *p0 = lbl_801AD420;
    register u32 *p2 = lbl_801AD420 + 2;
    register u32 *pM = lbl_801AD420 + MT_M;
    register u32 s0, s1;
    register int j;

    if (lbl_801FEB88 < -1) {
        seedMT(4357U);
    }

    lbl_801FEB88 = MT_N - 1;
    lbl_801FF690 = lbl_801AD420 + 1;

    for (s0 = lbl_801AD420[0], s1 = lbl_801AD420[1], j = MT_N - MT_M + 1; --j; s0 = s1, s1 = *p2++) {
        *p0++ = *pM++ ^ (MT_MIXBITS(s0, s1) >> 1) ^ (MT_LOBIT(s1) ? MT_K : 0U);
    }

    for (pM = lbl_801AD420, j = MT_M; --j; s0 = s1, s1 = *p2++) {
        *p0++ = *pM++ ^ (MT_MIXBITS(s0, s1) >> 1) ^ (MT_LOBIT(s1) ? MT_K : 0U);
    }

    s1 = lbl_801AD420[0];
    *p0 = *pM ^ (MT_MIXBITS(s0, s1) >> 1) ^ (MT_LOBIT(s1) ? MT_K : 0U);
    s1 ^= (s1 >> 11);
    s1 ^= (s1 << 7) & 0x9D2C5680U;
    s1 ^= (s1 << 15) & 0xEFC60000U;
    return s1 ^ (s1 >> 18);
}

extern f32 sin(f32);
extern int rand(void);
extern s32 fn_8000B7E8(void);
extern s32 HSD_Rand(void);
extern f32 *lbl_801FF46C;

#pragma push
#pragma global_optimizer off
void fn_80096314(void) {
    s32 i;
    f32 sum;
    u32 start;
    volatile f32 v;
    s16 s;
    s16 *ps = &s; /* needs s in memory, where the original's psq_l reads it */
    s32 pad;      /* needs 4 more bytes of frame below s: s and v sit 4 too low without it */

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
        v = lbl_801FF46C[(u16)(i + 2) >> 2];
        sum += v;
    }
    start = OSTicksToMicroseconds(OSGetTick()) - start;

    sum = 0.0f;
    start = OSTicksToMicroseconds(OSGetTick());
    for (i = 0; i < 10000; i++) {
        v = lbl_801FF46C[(u16)(i + 2) >> 2];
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
            sum += fn_8000B7E8();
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

    /* OSInitFastCast() in the original */
    s = 0;
    sum = 0.0f;
    start = OSTicksToMicroseconds(OSGetTick());
    for (i = 0; i < 20000; i++) {
        OSs16tof32(ps, &v);
        s++;
        sum += v;
    }
    start = OSTicksToMicroseconds(OSGetTick()) - start;
    {
        s32 max = 0;
        s32 j;
        s32 min = 0;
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
        s32 max = 0;
        s32 j;
        s32 min = 0;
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
        f32 max = 0.0f;
        f32 min = 0.0f;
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
        f32 max = 0.0f;
        f32 min = 0.0f;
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
        f32 max = 0.0f;
        f32 min = 0.0f;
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
            r = fn_8000B7E8();
        }
        start = OSTicksToMicroseconds(OSGetTick()) - start;
    }
    {
        f32 r;
        s32 j;
        seedMT(1234);
        start = OSTicksToMicroseconds(OSGetTick());
        for (j = 0; j <= 100000; j++) {
            r = (s32)randomMT();
        }
        start = OSTicksToMicroseconds(OSGetTick()) - start;
    }
}
#pragma pop
