/* 0x80178410-0x8017882C. Sound decoder of the HVQM4 player; GUESS: file name from the content, the original is unknown. Its data starts a new block, so it is its own file. */
#include "common.h"
#include "hvqm4/hvqm4_audio.h"

static s32 sAdpcmIndexTable[16] = {
    -1, -1, -1, -1, 2, 4, 6, 8, -1, -1, -1, -1, 2, 4, 6, 8,
};
static s32 sAdpcmStepTable[89] = {
    7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45,
    50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130, 143, 157, 173, 190, 209, 230, 253, 279, 307,
    337, 371, 408, 449, 494, 544, 598, 658, 724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066,
    2272, 2499, 2749, 3024, 3327, 3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899,
    15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767,
};

#define ADPCM_DECODE_NIBBLE(ST, NIB) \
    do { \
        index = (ST)->index; \
        pred = (ST)->pred; \
        step = sAdpcmStepTable[index]; \
        diff = step >> 3; \
        if ((NIB) & 1) diff += step >> 2; \
        if ((NIB) & 2) diff += step >> 1; \
        if ((NIB) & 4) diff += step; \
        if ((NIB) & 8) { \
            pred -= diff; \
            if (pred < -0x8000) pred = -0x8000; \
        } else { \
            pred += diff; \
            if (pred > 0x7FFF) pred = 0x7FFF; \
        } \
        index += sAdpcmIndexTable[NIB]; \
        if (index < 0) index = 0; \
        else if (index > 88) index = 88; \
        (ST)->pred = pred; \
        (ST)->index = index; \
    } while (0)

static inline s16 AdpcmDecodeHigh(AdpcmState *st, u8 code) {
    s32 step;
    s32 diff;
    s32 pred;
    s32 index;
    s16 sample;

    ADPCM_DECODE_NIBBLE(st, code >> 4);
    sample = pred;
    return sample;
}

static inline s16 AdpcmDecodeLow(AdpcmState *st, u8 code) {
    s32 step;
    s32 diff;
    s32 pred;
    s32 index;
    s16 sample;

    ADPCM_DECODE_NIBBLE(st, code & 0xF);
    sample = pred;
    return sample;
}

void hvqm4DecodeAudio(u8 *src, s16 *dst, s32 channels, u32 first, u32 count, AdpcmState *st) {
    s16 *buf;
    s16 *end;
    u8 code;

    if (src == NULL) return;
    buf = st->buf;
    end = st->end;
    if (channels == 2) {
        if (first == 1) {
            u8 a = src[0];
            u8 b = src[1];
            st[0].pred = (a << 8) | (b & 0x80);
            st[0].index = b & 0x7F;
            a = src[2];
            b = src[3];
            src += 4;
            st[1].pred = (a << 8) | (b & 0x80);
            st[1].index = b & 0x7F;
            dst[1] = st[0].pred;
            dst[0] = st[1].pred;
            dst += 2;
            if (dst >= end) dst = buf;
            count--;
        }
        while (count != 0) {
            code = *src;
            dst[1] = AdpcmDecodeHigh(&st[0], code);
            dst[0] = AdpcmDecodeLow(&st[1], code);
            src++;
            dst += 2;
            if (dst >= end) dst = buf;
            count--;
        }
        st[0].src = src;
        st[1].src = src;
        st[0].dst = dst;
        st[1].dst = dst;
        return;
    }
    if (first == 1) {
        u8 a = src[0];
        u8 b = src[1];
        src += 2;
        st->pred = (a << 8) | (b & 0x80);
        st->index = b & 0x7F;
        dst[0] = dst[1] = st->pred;
        dst += 2;
        if (dst >= end) dst = buf;
        count--;
    }
    while (count != 0) {
        /* The original passes the state pointer, not *src, as the code byte. */
        dst[0] = dst[1] = AdpcmDecodeHigh(st, (u32)st);
        dst += 2;
        if (dst >= end) dst = buf;
        dst[2] = dst[3] = AdpcmDecodeLow(st, (u32)st);
        src++;
        dst += 2;
        if (dst >= end) dst = buf;
        count -= 2;
    }
    st->src = src;
    st->dst = dst;
}
