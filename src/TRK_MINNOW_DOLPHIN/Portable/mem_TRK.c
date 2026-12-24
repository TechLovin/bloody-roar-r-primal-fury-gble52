/* TRK_MINNOW_DOLPHIN/Portable/mem_TRK.c: 0x80003244-0x80003298 (.init). Startup code (file boundaries from sabishii-bit's Gauntlet decomp). */
#include "common.h"

typedef unsigned long size_t;

__declspec(section ".init") void* TRK_memcpy(void* dst, const void* src, size_t n);

__declspec(section ".init") void* TRK_memcpy(void* dst, const void* src, size_t n) {
    const unsigned char* s = (const unsigned char*)src - 1;
    unsigned char* d = (unsigned char*)dst - 1;

    n++;
    while (--n != 0)
        *++d = *++s;
    return dst;
}

void TRK_fill_mem(void* dst, int val, u32 n);

__declspec(section ".init") void* TRK_memset(void* dst, int val, size_t n) {
    TRK_fill_mem(dst, val, n);
    return dst;
}

void TRK_fill_mem(void* dst, int val, u32 n) {
    u32 v = (u8)val;
    u32 i;

    ((u8*)dst) = ((u8*)dst) - 1;

    if (n >= 32) {
        i = (~(u32)dst) & 3;

        if (i) {
            n -= i;

            do
                *++(((u8*)dst)) = v;
            while (--i);
        }

        if (v)
            v |= v << 24 | v << 16 | v << 8;

        ((u32*)dst) = ((u32*)(((u8*)dst) + 1)) - 1;

        i = n >> 5;

        if (i)
            do {
                *++(((u32*)dst)) = v;
                *++(((u32*)dst)) = v;
                *++(((u32*)dst)) = v;
                *++(((u32*)dst)) = v;
                *++(((u32*)dst)) = v;
                *++(((u32*)dst)) = v;
                *++(((u32*)dst)) = v;
                *++(((u32*)dst)) = v;
            } while (--i);

        i = (n & 31) >> 2;

        if (i)
            do
                *++(((u32*)dst)) = v;
            while (--i);

        ((u8*)dst) = ((u8*)(((u32*)dst) + 1)) - 1;

        n = n & 3;
    }

    if (n)
        do
            *++(((u8*)dst)) = v;
        while (--n);

    return;
}
